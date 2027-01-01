/*
 * SolarGuard AI — Phase 02 SG-ROBOT Telemetry Firmware
 *
 * Confirmed working Phase 02 hardware:
 *   MPU6050 SDA  -> GPIO22
 *   MPU6050 SCL  -> GPIO21
 *   Green LED    -> GPIO25
 *   Buzzer       -> GPIO26
 *   HC-SR04 TRIG -> GPIO27
 *   HC-SR04 ECHO -> GPIO33 (through voltage divider)
 *
 * Physical motor control (TB6612FNG) has NOT arrived and MUST remain disabled.
 * Copy config.local.h.example -> config.local.h (gitignored) before compiling.
 * No third-party Arduino libraries are required (uses built-in ESP32 core APIs).
 */
#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <esp_system.h>
#include <math.h>
#include <time.h>

#include "telemetry_logic.h"

#if __has_include("config.local.h")
#include "config.local.h"
#else
#error "Missing config.local.h. Copy config.local.h.example to config.local.h and set local Wi-Fi/token."
#endif

#if SG_MOTOR_CONTROL_ENABLED
#error "Physical motor control MUST remain disabled in Phase 02 telemetry firmware."
#endif

#if !SG_USE_TLS && !SG_ALLOW_INSECURE_HTTP
#error "Set SG_USE_TLS true with SG_TLS_CA_CERT, or explicitly opt in to lab-only HTTP with SG_ALLOW_INSECURE_HTTP true."
#endif

namespace {

constexpr uint8_t MPU_ADDR_PRIMARY = 0x68;
constexpr uint8_t MPU_ADDR_ALT = 0x69;
constexpr uint8_t MPU_REG_PWR_MGMT_1 = 0x6B;
constexpr uint8_t MPU_REG_ACCEL_CONFIG = 0x1C;
constexpr uint8_t MPU_REG_ACCEL_XOUT_H = 0x3B;
constexpr uint8_t MPU_REG_WHO_AM_I = 0x75;
constexpr float ACCEL_LSB_PER_G = 16384.0f;
constexpr float RAD_TO_DEG_F = 57.2957795f;
constexpr unsigned long HCSR04_TIMEOUT_US = 30000UL;
constexpr unsigned long WIFI_RETRY_MIN_MS = 2000UL;
constexpr unsigned long WIFI_RETRY_MAX_MS = 30000UL;
constexpr size_t JSON_BUF_SIZE = 1024;

const sg_robot_telemetry::Config TELEM_CFG = {
    SG_OBSTACLE_THRESHOLD_CM,
    SG_TILT_THRESHOLD_DEG,
    SG_MIN_DISTANCE_CM,
    SG_MAX_DISTANCE_CM,
};

uint8_t g_mpuAddr = 0;
char g_bootId[32] = {0};
uint64_t g_seq = 0;
unsigned long g_lastSampleMs = 0;
unsigned long g_lastTelemetryMs = 0;
unsigned long g_lastWifiAttemptMs = 0;
unsigned long g_wifiBackoffMs = WIFI_RETRY_MIN_MS;
bool g_ntpStarted = false;
bool g_ledState = false;
bool g_buzzerState = false;
sg_robot_telemetry::Evaluation g_lastEval;

void writeOutput(uint8_t pin, bool on, bool activeHigh) {
  digitalWrite(pin, (on == activeHigh) ? HIGH : LOW);
}

void setAlertOutputs(bool greenOn, bool buzzerOn) {
  g_ledState = greenOn;
  g_buzzerState = buzzerOn;
  writeOutput(SG_PIN_LED_GREEN, greenOn, SG_LED_ACTIVE_HIGH);
  writeOutput(SG_PIN_BUZZER, buzzerOn, SG_BUZZER_ACTIVE_HIGH);
}

bool readRegister(uint8_t addr, uint8_t reg, uint8_t* val) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(static_cast<uint8_t>(addr), static_cast<size_t>(1), true) != 1) return false;
  *val = Wire.read();
  return true;
}

bool writeRegister(uint8_t addr, uint8_t reg, uint8_t val) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission(true) == 0;
}

bool isSupportedWhoAmI(uint8_t who) {
  // Authentic MPU6050 reports 0x68; common compatible silicon may report 0x70/0x72/0x98.
  return who == 0x68 || who == 0x70 || who == 0x72 || who == 0x98;
}

bool initMpu6050() {
  const uint8_t candidates[2] = {MPU_ADDR_PRIMARY, MPU_ADDR_ALT};
  for (size_t i = 0; i < 2; ++i) {
    uint8_t who = 0;
    if (!readRegister(candidates[i], MPU_REG_WHO_AM_I, &who)) continue;
    if (!isSupportedWhoAmI(who)) continue;
    if (!writeRegister(candidates[i], MPU_REG_PWR_MGMT_1, 0x00)) continue;
    delay(10);
    if (!writeRegister(candidates[i], MPU_REG_ACCEL_CONFIG, 0x00)) continue;
    g_mpuAddr = candidates[i];
    return true;
  }
  g_mpuAddr = 0;
  return false;
}

void readMpu6050(sg_robot_telemetry::SensorReading* out) {
  out->mpu_present = false;
  out->mpu6050_ok = false;
  out->roll_deg = NAN;
  out->pitch_deg = NAN;

  if (g_mpuAddr == 0 && !initMpu6050()) {
    return;
  }

  // Confirm device still ACKs on I2C bus to detect mid-run disconnection.
  uint8_t who = 0;
  if (!readRegister(g_mpuAddr, MPU_REG_WHO_AM_I, &who) || !isSupportedWhoAmI(who)) {
    g_mpuAddr = 0;
    return;
  }
  out->mpu_present = true;

  Wire.beginTransmission(g_mpuAddr);
  Wire.write(MPU_REG_ACCEL_XOUT_H);
  if (Wire.endTransmission(false) != 0) {
    out->mpu_present = false;
    g_mpuAddr = 0;
    return;
  }
  if (Wire.requestFrom(static_cast<uint8_t>(g_mpuAddr), static_cast<size_t>(6), true) != 6) {
    return;
  }

  const uint8_t xH = static_cast<uint8_t>(Wire.read());
  const uint8_t xL = static_cast<uint8_t>(Wire.read());
  const uint8_t yH = static_cast<uint8_t>(Wire.read());
  const uint8_t yL = static_cast<uint8_t>(Wire.read());
  const uint8_t zH = static_cast<uint8_t>(Wire.read());
  const uint8_t zL = static_cast<uint8_t>(Wire.read());
  const int16_t rawX = static_cast<int16_t>((static_cast<uint16_t>(xH) << 8) | xL);
  const int16_t rawY = static_cast<int16_t>((static_cast<uint16_t>(yH) << 8) | yL);
  const int16_t rawZ = static_cast<int16_t>((static_cast<uint16_t>(zH) << 8) | zL);

  const float ax = static_cast<float>(rawX) / ACCEL_LSB_PER_G;
  const float ay = static_cast<float>(rawY) / ACCEL_LSB_PER_G;
  const float az = static_cast<float>(rawZ) / ACCEL_LSB_PER_G;
  const float gMag = sqrtf(ax * ax + ay * ay + az * az);

  // Reject saturated, stuck-zero, or non-physical acceleration reads as a sensor fault.
  if (!isfinite(gMag) || gMag < 0.30f || gMag > 3.00f) {
    return;
  }

  const float roll = atan2f(ay, az) * RAD_TO_DEG_F - SG_ROLL_OFFSET_DEG;
  const float pitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * RAD_TO_DEG_F - SG_PITCH_OFFSET_DEG;
  if (!isfinite(roll) || !isfinite(pitch)) {
    return;
  }

  out->mpu6050_ok = true;
  out->roll_deg = roll;
  out->pitch_deg = pitch;
}

void readHcSr04(sg_robot_telemetry::SensorReading* out) {
  out->hcsr04_timed_out = false;
  out->hcsr04_ok = false;
  out->distance_cm = NAN;

  digitalWrite(SG_PIN_HCSR04_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(SG_PIN_HCSR04_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(SG_PIN_HCSR04_TRIG, LOW);

  const unsigned long durationUs = pulseIn(SG_PIN_HCSR04_ECHO, HIGH, HCSR04_TIMEOUT_US);
  if (durationUs == 0) {
    out->hcsr04_timed_out = true;
    return;
  }
  const float cm = static_cast<float>(durationUs) * 0.0343f * 0.5f;
  if (!isfinite(cm)) {
    return;
  }
  out->hcsr04_ok = true;
  out->distance_cm = cm;
}

// Preserves local LED + buzzer alerting independently of Wi-Fi/backend availability.
void updateLocalAlerts(const sg_robot_telemetry::Evaluation& ev, unsigned long nowMs) {
  bool greenOn = true;
  bool buzzerOn = false;

  if (ev.sensor_fault) {
    const unsigned long phase = nowMs % 3000UL;
    greenOn = (phase < 150UL) || (phase >= 300UL && phase < 450UL);
    buzzerOn = (phase < 100UL) || (phase >= 220UL && phase < 320UL);
  } else if (ev.tilt_warning) {
    const unsigned long phase = nowMs % 650UL;
    greenOn = phase < 325UL;
    buzzerOn = phase < 500UL;
  } else if (ev.obstacle) {
    const unsigned long phase = nowMs % 400UL;
    greenOn = phase < 200UL;
    buzzerOn = phase < 200UL;
  } else {
    // Healthy normal state: solid green LED, buzzer silent.
    greenOn = true;
    buzzerOn = false;
  }
  setAlertOutputs(greenOn, buzzerOn);
}

void generateBootId() {
  const uint32_t hi = esp_random();
  const uint32_t lo = esp_random();
  snprintf(g_bootId, sizeof(g_bootId), "sg-robot-%08lx%08lx",
           static_cast<unsigned long>(hi), static_cast<unsigned long>(lo));
}

void maintainWifi(unsigned long nowMs) {
  if (WiFi.status() == WL_CONNECTED) {
    g_wifiBackoffMs = WIFI_RETRY_MIN_MS;
#if SG_ENABLE_NTP
    if (!g_ntpStarted) {
      configTime(0, 0, SG_NTP_SERVER_1, SG_NTP_SERVER_2);
      g_ntpStarted = true;
    }
#endif
    return;
  }
  if (nowMs - g_lastWifiAttemptMs < g_wifiBackoffMs) return;
  g_lastWifiAttemptMs = nowMs;
  Serial.printf("[SG-ROBOT] Wi-Fi reconnecting (backoff=%lums)\n", g_wifiBackoffMs);
  WiFi.disconnect(false, false);
  WiFi.begin(SG_WIFI_SSID, SG_WIFI_PASSWORD);
  const unsigned long next = g_wifiBackoffMs * 2UL;
  g_wifiBackoffMs = (next > WIFI_RETRY_MAX_MS) ? WIFI_RETRY_MAX_MS : next;
}

const char* currentUtcIsoOrNull(char* buf, size_t cap) {
#if !SG_ENABLE_NTP
  (void)buf;
  (void)cap;
  return nullptr;
#else
  time_t nowSec = 0;
  time(&nowSec);
  struct tm utcTm;
  if (!gmtime_r(&nowSec, &utcTm) || utcTm.tm_year < 124) {
    // Clock unsynced (year < 2024): emit explicit null/unsynced rather than fake epoch time.
    return nullptr;
  }
  const size_t n = strftime(buf, cap, "%Y-%m-%dT%H:%M:%SZ", &utcTm);
  return (n > 0) ? buf : nullptr;
#endif
}

void sendTelemetry(const sg_robot_telemetry::Evaluation& ev, unsigned long nowMs) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[SG-ROBOT] Telemetry skipped: Wi-Fi disconnected (local alerts active)");
    return;
  }

  char timeBuf[28] = {0};
  const char* timeUtc = currentUtcIsoOrNull(timeBuf, sizeof(timeBuf));
  char payload[JSON_BUF_SIZE] = {0};
  const uint64_t seq = g_seq++;

  const bool formatted = sg_robot_telemetry::formatTelemetryJson(
      payload, sizeof(payload), g_bootId, seq, timeUtc,
      static_cast<uint64_t>(nowMs), ev, g_ledState, g_buzzerState);
  if (!formatted) {
    Serial.println("[SG-ROBOT] ERROR: Telemetry JSON buffer overflow");
    return;
  }

  HTTPClient http;
  http.setTimeout(SG_HTTP_TIMEOUT_MS);
  http.setReuse(false);

  bool begun = false;
#if SG_USE_TLS
  WiFiClientSecure tlsClient;
  tlsClient.setCACert(SG_TLS_CA_CERT);
  begun = http.begin(tlsClient, SG_GATEWAY_URL);
#else
  WiFiClient plainClient;
  begun = http.begin(plainClient, SG_GATEWAY_URL);
#endif
  if (!begun) {
    Serial.println("[SG-ROBOT] ERROR: HTTP begin failed");
    return;
  }

  http.addHeader("Content-Type", "application/json");
  // Never print SG_DEVICE_TOKEN or SG_WIFI_PASSWORD to Serial.
  String authHeader = "Bearer ";
  authHeader += SG_DEVICE_TOKEN;
  http.addHeader("Authorization", authHeader);

  const int status = http.POST(reinterpret_cast<uint8_t*>(payload), strlen(payload));
  http.end();

  Serial.printf("[SG-ROBOT] seq=%llu state=%s quality=%s http=%d rssi=%d\n",
                static_cast<unsigned long long>(seq), ev.state, ev.quality,
                status, static_cast<int>(WiFi.RSSI()));
}

void logSample(const sg_robot_telemetry::Evaluation& ev) {
  char distStr[16] = "UNAVAIL";
  char rollStr[16] = "UNAVAIL";
  char pitchStr[16] = "UNAVAIL";
  if (ev.hcsr04_ok) snprintf(distStr, sizeof(distStr), "%.1fcm", ev.distance_cm);
  if (ev.mpu6050_ok) {
    snprintf(rollStr, sizeof(rollStr), "%.1fdeg", ev.roll_deg);
    snprintf(pitchStr, sizeof(pitchStr), "%.1fdeg", ev.pitch_deg);
  }
  Serial.printf("[SG-ROBOT] dist=%s roll=%s pitch=%s obs=%s tilt=%s fault=%s motors=DISABLED\n",
                distStr, rollStr, pitchStr,
                ev.obstacle_known ? (ev.obstacle ? "WARN" : "clear") : "UNAVAIL",
                ev.tilt_known ? (ev.tilt_warning ? "WARN" : "safe") : "UNAVAIL",
                ev.sensor_fault ? "YES" : "no");
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(SG_PIN_LED_GREEN, OUTPUT);
  pinMode(SG_PIN_BUZZER, OUTPUT);
  pinMode(SG_PIN_HCSR04_TRIG, OUTPUT);
  pinMode(SG_PIN_HCSR04_ECHO, INPUT);
  digitalWrite(SG_PIN_HCSR04_TRIG, LOW);
  setAlertOutputs(false, false);

  Wire.begin(SG_PIN_MPU_SDA, SG_PIN_MPU_SCL, 100000UL);
  Wire.setTimeOut(50);

  generateBootId();
  const bool mpuOk = initMpu6050();
  Serial.printf("[SG-ROBOT] Boot id=%s mpu6050=%s motors=DISABLED\n",
                g_bootId, mpuOk ? "detected" : "missing");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(SG_WIFI_SSID, SG_WIFI_PASSWORD);
  g_lastWifiAttemptMs = millis();

  sg_robot_telemetry::SensorReading empty = {false, false, NAN, NAN, false, false, NAN};
  g_lastEval = sg_robot_telemetry::evaluateSensors(empty, TELEM_CFG);
}

void loop() {
  const unsigned long nowMs = millis();
  maintainWifi(nowMs);

  if (nowMs - g_lastSampleMs >= SG_SAMPLE_INTERVAL_MS) {
    g_lastSampleMs = nowMs;
    sg_robot_telemetry::SensorReading reading;
    readMpu6050(&reading);
    readHcSr04(&reading);
    g_lastEval = sg_robot_telemetry::evaluateSensors(reading, TELEM_CFG);
    logSample(g_lastEval);
  }

  updateLocalAlerts(g_lastEval, nowMs);

  if (nowMs - g_lastTelemetryMs >= SG_TELEMETRY_INTERVAL_MS) {
    g_lastTelemetryMs = nowMs;
    sendTelemetry(g_lastEval, nowMs);
  }

  delay(20);
}
