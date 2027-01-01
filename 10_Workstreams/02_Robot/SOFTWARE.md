# Phase 02 robot software implementation gates
Status: **design/prototype only**. Shared message contract is ../../00_Project_Master/INTERFACE_CONTRACT.md v0.1. Robot controls local safety; warehouse controls queue; panel+camera only propose a cleaning event.

1. Pure host-testable safety gate: reject invalid SG-P01–SG-P03 target, expired/unauthenticated/duplicate jobs, inadequate reserve, stale link, unsafe tilt, obstacle/bumper, lost position and non-retracted pad. Never accept a cleaning decision solely from AI text.
2. USB-only independent sensor tests: MPU6050, line, unique marker, bumper and obstacle sensing. Calibrate, log failing cases; no motor power yet.
3. Rated motor bench: wheel-off-ground first, individual driver/current checks, hardwired E-stop, tool-upper-limit interlock, fuse and brownout.
4. Fixed test floor: start dock -> follow aisle line -> verify physically unique P01/P02/P03 ID -> approach -> bounded cleaning on exact-size dummy -> retract -> return to dock with charge electrically disabled.
5. Controlled communication: warehouse-issued job_id and expiry, valid target config rev and evidence authorization; durable dedupe and idempotent ACKs. Link timeout must inhibit movement; return on outage is not assumed safe.
6. Battery and docking with pack-specific cutoff, measured reserve, mechanical alignment, charger motion-exclusion and battery protection. No improvised lithium charging. Low-voltage return only after actual energy model and reliable localization are validated.

Safety transition diagram:
```
IDLE -> PREFLIGHT -> NAVIGATE -> VERIFY_TARGET -> CLEAN_BOUNDED
 |        |             |                |               |
 +--------+-------------+----------------+---------------+--> LATCHED_SAFE_STOP
 CLEAN_BOUNDED -> RETRACT -> RETURN -> DOCK_ALIGN -> DOCKED (not charge permission)
```
Every turn/reposition is with head raised. Independent latching physical stop disables drive and tool actuator even on processor failure. No restart of an interrupted pass after reboot. MPU6050 measures motion/tilt but not absolute location; line sensor plus unique IDs and wheel encoder feedback needed.

[Robot prototype core](../../03_ESP32_Firmware/Robot/SafetyCore.h) and [host tests](../../03_ESP32_Firmware/Robot/tests/test_safety.cpp) are pure decision logic only, not real motor firmware.

Phase 02 sensor telemetry firmware (`SG-ROBOT`, MPU6050 on GPIO22/21, HC-SR04 on GPIO27/33 via voltage divider, Green LED GPIO25, Buzzer GPIO26, **motors disabled**) is staged at [SG_ROBOT_Telemetry](../../03_ESP32_Firmware/Robot/SG_ROBOT_Telemetry/README.md) with host-testable evaluation/serialization in `telemetry_logic.h`. Servo, line, dock, pack, and physical motor integrations remain unimplemented pending TB6612FNG arrival and safety verification.
