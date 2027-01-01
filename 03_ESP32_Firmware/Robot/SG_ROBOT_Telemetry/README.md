# SG-ROBOT Phase 02 Telemetry Firmware

Connects the confirmed SolarGuard AI Phase 02 bench hardware (`SG-ROBOT`) to the
local authenticated SolarGuard LAN device gateway (`POST /api/v1/ingest`, envelope v0.1).

**Physical motor control remains hard-disabled** (`SG_MOTOR_CONTROL_ENABLED false`;
compile-time `#error` prevents enabling until TB6612FNG and hardware safety interlocks
are verified).

## Confirmed Wiring
| Component | ESP32 GPIO | Notes |
|---|---|---|
| MPU6050 SDA | GPIO22 | I2C data (100 kHz, 50 ms timeout) |
| MPU6050 SCL | GPIO21 | I2C clock |
| Green LED | GPIO25 | Local status indicator (configurable polarity) |
| Buzzer | GPIO26 | Local alert output (configurable polarity) |
| HC-SR04 TRIG | GPIO27 | 10 us trigger pulse |
| HC-SR04 ECHO | GPIO33 | **Must use voltage divider (5 V to 3.3 V)** |

## Local Configuration (No Secrets in Git)
1. Copy `config.local.h.example` to `config.local.h` (excluded by `.gitignore`).
2. Set `SG_WIFI_SSID`, `SG_WIFI_PASSWORD`, `SG_GATEWAY_URL`, and the `sgd_...` token
   enrolled for `node_id="SG-ROBOT"`, `data_origin="device"` via
   `POST /api/v1/devices/enroll` on the backend.
3. Prefer TLS (`SG_USE_TLS true`) with a pinned `SG_TLS_CA_CERT`. Only use
   `SG_USE_TLS false` + `SG_ALLOW_INSECURE_HTTP true` on an isolated lab hotspot.

## Alert Behavior (Works Offline)
- **Healthy:** Green LED solid ON, buzzer OFF (`state: "bench_standby"`).
- **Obstacle (`distance_cm <= 20 cm`):** Fast LED blink + rapid beep (`state: "obstacle_hold"`).
- **Excessive tilt (`|roll|` or `|pitch| >= 25 deg`):** Slow LED blink + pulse tone (`state: "tilt_hold"`).
- **Sensor fault / disconnect:** Double-blink LED + periodic double-chirp (`state: "sensor_fault"`,
  `quality: "invalid"`, unavailable measurements emitted strictly as JSON `null`, never `0`).

## Flashing (Arduino IDE)
1. Open `SG_ROBOT_Telemetry.ino` in Arduino IDE with the **esp32** board package installed.
2. Select your ESP32 board and USB COM port. No extra third-party libraries are needed.
3. Verify/Compile, then Upload and open Serial Monitor at `115200` baud.

## Host Unit Test
```bash
g++ -std=c++11 -Wall -Wextra -Werror -pedantic \
  03_ESP32_Firmware/Robot/SG_ROBOT_Telemetry/tests/test_telemetry_logic.cpp \
  -o /tmp/test_telemetry_logic && /tmp/test_telemetry_logic
```
