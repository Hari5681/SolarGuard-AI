#pragma once
// Portable C++11 telemetry evaluation and v0.1 JSON serialization for SG-ROBOT.
// No Arduino dependencies so this header can be host-tested with g++/clang++.
#include <cmath>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace sg_robot_telemetry {

struct Config {
  float obstacle_threshold_cm;
  float tilt_threshold_deg;
  float min_distance_cm;
  float max_distance_cm;
};

struct SensorReading {
  bool mpu_present;
  bool mpu6050_ok;
  float roll_deg;
  float pitch_deg;
  bool hcsr04_timed_out;
  bool hcsr04_ok;
  float distance_cm;
};

struct Evaluation {
  bool mpu_present;
  bool mpu6050_ok;
  bool hcsr04_ok;
  bool hcsr04_timed_out;
  bool hcsr04_out_of_range;
  bool obstacle_known;
  bool obstacle;
  bool tilt_known;
  bool tilt_warning;
  bool sensor_fault;
  float roll_deg;
  float pitch_deg;
  float distance_cm;
  const char* state;
  const char* quality;
};

inline Evaluation evaluateSensors(const SensorReading& r, const Config& cfg) {
  Evaluation ev;
  ev.mpu_present = r.mpu_present;
  ev.mpu6050_ok = r.mpu6050_ok && std::isfinite(r.roll_deg) && std::isfinite(r.pitch_deg) &&
                  r.roll_deg >= -180.0f && r.roll_deg <= 180.0f &&
                  r.pitch_deg >= -180.0f && r.pitch_deg <= 180.0f;
  ev.roll_deg = ev.mpu6050_ok ? r.roll_deg : NAN;
  ev.pitch_deg = ev.mpu6050_ok ? r.pitch_deg : NAN;

  ev.hcsr04_timed_out = r.hcsr04_timed_out;
  ev.hcsr04_out_of_range = false;
  if (r.hcsr04_ok && std::isfinite(r.distance_cm)) {
    if (r.distance_cm >= cfg.min_distance_cm && r.distance_cm <= cfg.max_distance_cm) {
      ev.hcsr04_ok = true;
      ev.distance_cm = r.distance_cm;
    } else {
      ev.hcsr04_ok = false;
      ev.hcsr04_out_of_range = true;
      ev.distance_cm = NAN;
    }
  } else {
    ev.hcsr04_ok = false;
    ev.distance_cm = NAN;
  }

  ev.obstacle_known = ev.hcsr04_ok;
  ev.obstacle = ev.hcsr04_ok && (ev.distance_cm <= cfg.obstacle_threshold_cm);

  ev.tilt_known = ev.mpu6050_ok;
  ev.tilt_warning = ev.mpu6050_ok && (std::fabs(ev.roll_deg) >= cfg.tilt_threshold_deg ||
                                       std::fabs(ev.pitch_deg) >= cfg.tilt_threshold_deg);

  ev.sensor_fault = !(ev.mpu6050_ok && ev.hcsr04_ok);
  ev.quality = ev.sensor_fault ? "invalid" : "valid";

  if (ev.sensor_fault) {
    ev.state = "sensor_fault";
  } else if (ev.tilt_warning) {
    ev.state = "tilt_hold";
  } else if (ev.obstacle) {
    ev.state = "obstacle_hold";
  } else {
    ev.state = "bench_standby";
  }
  return ev;
}

inline bool appendFmt(char* out, size_t cap, size_t* pos, const char* fmt, ...) {
  if (*pos >= cap) return false;
  va_list args;
  va_start(args, fmt);
  int n = vsnprintf(out + *pos, cap - *pos, fmt, args);
  va_end(args);
  if (n < 0 || static_cast<size_t>(n) >= cap - *pos) return false;
  *pos += static_cast<size_t>(n);
  return true;
}

inline bool appendNullableFloat(char* out, size_t cap, size_t* pos, bool valid, float value) {
  if (!valid || !std::isfinite(value)) {
    return appendFmt(out, cap, pos, "null");
  }
  return appendFmt(out, cap, pos, "%.2f", static_cast<double>(value));
}

inline bool appendNullableBool(char* out, size_t cap, size_t* pos, bool known, bool value) {
  if (!known) {
    return appendFmt(out, cap, pos, "null");
  }
  return appendFmt(out, cap, pos, value ? "true" : "false");
}

inline bool appendReasonCode(char* out, size_t cap, size_t* pos, bool* first, const char* code) {
  if (!appendFmt(out, cap, pos, "%s\"%s\"", (*first) ? "" : ",", code)) return false;
  *first = false;
  return true;
}

// Formats a canonical SolarGuard v0.1 robot.status message for node SG-ROBOT.
// Unavailable values are always emitted as JSON null, never 0.
// motor_control_enabled is unconditionally false (TB6612FNG not installed).
inline bool formatTelemetryJson(
    char* out,
    size_t cap,
    const char* boot_id,
    uint64_t seq,
    const char* source_time_utc,  // NULL when unsynced
    uint64_t source_uptime_ms,
    const Evaluation& ev,
    bool led_green_on,
    bool buzzer_active) {
  if (!out || cap < 256 || !boot_id || boot_id[0] == '\0') return false;
  size_t pos = 0;
  const bool synced = (source_time_utc != NULL && source_time_utc[0] != '\0');

  if (!appendFmt(
          out, cap, &pos,
          "{\"schema_version\":\"0.1\",\"message_type\":\"robot.status\","
          "\"node_id\":\"SG-ROBOT\",\"boot_id\":\"%s\",\"seq\":%llu,",
          boot_id, static_cast<unsigned long long>(seq))) {
    return false;
  }

  if (synced) {
    if (!appendFmt(out, cap, &pos, "\"source_time_utc\":\"%s\",\"time_quality\":\"synced\",", source_time_utc)) {
      return false;
    }
  } else {
    if (!appendFmt(out, cap, &pos, "\"source_time_utc\":null,\"time_quality\":\"unsynced\",")) {
      return false;
    }
  }

  if (!appendFmt(
          out, cap, &pos,
          "\"source_uptime_ms\":%llu,\"quality\":\"%s\",\"reason_codes\":[",
          static_cast<unsigned long long>(source_uptime_ms), ev.quality)) {
    return false;
  }

  bool first = true;
  if (!ev.mpu6050_ok) {
    if (!appendReasonCode(out, cap, &pos, &first, ev.mpu_present ? "MPU6050_FAULT" : "MPU6050_DISCONNECTED")) {
      return false;
    }
  }
  if (!ev.hcsr04_ok) {
    const char* code = ev.hcsr04_timed_out ? "HCSR04_TIMEOUT"
                       : (ev.hcsr04_out_of_range ? "HCSR04_OUT_OF_RANGE" : "HCSR04_FAULT");
    if (!appendReasonCode(out, cap, &pos, &first, code)) return false;
  }
  if (ev.obstacle_known && ev.obstacle) {
    if (!appendReasonCode(out, cap, &pos, &first, "OBSTACLE_DETECTED")) return false;
  }
  if (ev.tilt_known && ev.tilt_warning) {
    if (!appendReasonCode(out, cap, &pos, &first, "EXCESSIVE_TILT")) return false;
  }
  if (!appendReasonCode(out, cap, &pos, &first, "MOTORS_DISABLED")) return false;

  if (!appendFmt(
          out, cap, &pos,
          "],\"data_origin\":\"device\",\"state\":\"%s\","
          "\"target_panel\":null,\"battery_soc\":null,\"position_valid\":false,"
          "\"obstacle\":",
          ev.state)) {
    return false;
  }
  if (!appendNullableBool(out, cap, &pos, ev.obstacle_known, ev.obstacle)) return false;
  if (!appendFmt(out, cap, &pos, ",\"obstacle_warning\":")) return false;
  if (!appendNullableBool(out, cap, &pos, ev.obstacle_known, ev.obstacle)) return false;
  if (!appendFmt(out, cap, &pos, ",\"tilt_warning\":")) return false;
  if (!appendNullableBool(out, cap, &pos, ev.tilt_known, ev.tilt_warning)) return false;

  if (!appendFmt(
          out, cap, &pos,
          ",\"stop_active\":true,\"sensor_fault\":%s,\"mpu6050_ok\":%s,\"hcsr04_ok\":%s,"
          "\"distance_cm\":",
          ev.sensor_fault ? "true" : "false",
          ev.mpu6050_ok ? "true" : "false",
          ev.hcsr04_ok ? "true" : "false")) {
    return false;
  }
  if (!appendNullableFloat(out, cap, &pos, ev.hcsr04_ok, ev.distance_cm)) return false;
  if (!appendFmt(out, cap, &pos, ",\"roll_deg\":")) return false;
  if (!appendNullableFloat(out, cap, &pos, ev.mpu6050_ok, ev.roll_deg)) return false;
  if (!appendFmt(out, cap, &pos, ",\"pitch_deg\":")) return false;
  if (!appendNullableFloat(out, cap, &pos, ev.mpu6050_ok, ev.pitch_deg)) return false;

  return appendFmt(
      out, cap, &pos,
      ",\"led_green_on\":%s,\"buzzer_active\":%s,\"motor_control_enabled\":false}",
      led_green_on ? "true" : "false",
      buzzer_active ? "true" : "false");
}

}  // namespace sg_robot_telemetry
