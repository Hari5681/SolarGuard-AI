#include "../telemetry_logic.h"
#include <cassert>
#include <cstring>
#include <math.h>

using namespace sg_robot_telemetry;

int main() {
  Config cfg = {20.0f, 25.0f, 2.0f, 400.0f};
  char buf[1024];

  // Healthy normal reading
  SensorReading ok = {true, true, 1.5f, -2.0f, false, true, 55.25f};
  Evaluation evOk = evaluateSensors(ok, cfg);
  assert(!evOk.sensor_fault);
  assert(evOk.obstacle_known && !evOk.obstacle);
  assert(evOk.tilt_known && !evOk.tilt_warning);
  assert(strcmp(evOk.state, "bench_standby") == 0);
  assert(strcmp(evOk.quality, "valid") == 0);
  assert(formatTelemetryJson(buf, sizeof(buf), "sg-robot-001", 0, NULL, 1500, evOk, true, false));
  assert(strstr(buf, "\"node_id\":\"SG-ROBOT\"") != NULL);
  assert(strstr(buf, "\"data_origin\":\"device\"") != NULL);
  assert(strstr(buf, "\"time_quality\":\"unsynced\"") != NULL);
  assert(strstr(buf, "\"source_time_utc\":null") != NULL);
  assert(strstr(buf, "\"motor_control_enabled\":false") != NULL);
  assert(strstr(buf, "\"distance_cm\":55.25") != NULL);

  // Obstacle detected
  SensorReading obs = {true, true, 0.0f, 0.0f, false, true, 12.0f};
  Evaluation evObs = evaluateSensors(obs, cfg);
  assert(evObs.obstacle_known && evObs.obstacle);
  assert(strcmp(evObs.state, "obstacle_hold") == 0);
  assert(formatTelemetryJson(buf, sizeof(buf), "sg-robot-001", 1, "2026-12-31T10:00:00Z", 2500, evObs, false, true));
  assert(strstr(buf, "OBSTACLE_DETECTED") != NULL);
  assert(strstr(buf, "\"time_quality\":\"synced\"") != NULL);

  // Excessive tilt
  SensorReading tilt = {true, true, 32.5f, 1.0f, false, true, 80.0f};
  Evaluation evTilt = evaluateSensors(tilt, cfg);
  assert(evTilt.tilt_known && evTilt.tilt_warning);
  assert(strcmp(evTilt.state, "tilt_hold") == 0);
  assert(formatTelemetryJson(buf, sizeof(buf), "sg-robot-001", 2, NULL, 3500, evTilt, true, true));
  assert(strstr(buf, "EXCESSIVE_TILT") != NULL);

  // Disconnected sensors emit null (never 0) and quality=invalid
  SensorReading disc = {false, false, 0.0f, 0.0f, true, false, 0.0f};
  Evaluation evDisc = evaluateSensors(disc, cfg);
  assert(evDisc.sensor_fault);
  assert(!evDisc.mpu6050_ok && !evDisc.hcsr04_ok);
  assert(strcmp(evDisc.quality, "invalid") == 0);
  assert(formatTelemetryJson(buf, sizeof(buf), "sg-robot-001", 3, NULL, 4500, evDisc, false, false));
  assert(strstr(buf, "\"distance_cm\":null") != NULL);
  assert(strstr(buf, "\"roll_deg\":null") != NULL);
  assert(strstr(buf, "\"pitch_deg\":null") != NULL);
  assert(strstr(buf, "\"obstacle\":null") != NULL);
  assert(strstr(buf, "\"tilt_warning\":null") != NULL);
  assert(strstr(buf, "MPU6050_DISCONNECTED") != NULL);
  assert(strstr(buf, "HCSR04_TIMEOUT") != NULL);

  // NaN / out-of-range rejected cleanly
  SensorReading bad = {true, true, NAN, 10.0f, false, true, 450.0f};
  Evaluation evBad = evaluateSensors(bad, cfg);
  assert(evBad.sensor_fault && !evBad.mpu6050_ok && !evBad.hcsr04_ok);
  assert(evBad.hcsr04_out_of_range);
  assert(formatTelemetryJson(buf, sizeof(buf), "sg-robot-001", 4, NULL, 5500, evBad, false, false));
  assert(strstr(buf, "MPU6050_FAULT") != NULL);
  assert(strstr(buf, "HCSR04_OUT_OF_RANGE") != NULL);

  // Small buffer fails cleanly without overflow
  char tiny[64];
  assert(!formatTelemetryJson(tiny, sizeof(tiny), "sg-robot-001", 5, NULL, 6500, evOk, true, false));
  return 0;
}
