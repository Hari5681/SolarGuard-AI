# SolarGuard AI — Chief Architect Baseline Audit
Date: 2026-12-27 IST
Status: DESK AUDIT / NO NEW HARDWARE TEST / NO NEW IMPLEMENTATION

## Evidence consulted
Repository main branch: README.md, AGENTS.md, AI_HANDOVER.md, PROJECT_STATUS.md, G0-G9 ROADMAP, FINAL_FUNCTIONAL_SCOPE, INTERFACE_CONTRACT, INTEGRATION_AND_ACCEPTANCE, 30-line proposed BOM, hardware_inventory.csv, pin_map.csv, host_test_result.txt, workstream READMEs and research analysis; existing project discussion context. Recent latest commit at audit: 58357dbc52d7c6403ffc1023b5117685f94cac6e (Phase 01 G0 inventory reconciliation). This file records an audit, not a test completion.

## Source of truth and confidence
The repository is the authoritative *documented* record; physical test claims require dated evidence. Distinguish USER-REPORTED, HOST-TESTED-SYNTHETIC, PROPOSED, VERIFIED-MEASURED, BLOCKED and UNKNOWN. Prior 29 C++ synthetic tests and 5 Python tests remain retained evidence; no regression run during this audit. OLED six-pin SPI wiring is user-reported working. No live calibrated three-channel telemetry, trained camera model, robot motion/docking/charge, or integrated live dashboard is verified.

## Five-unit snapshot
1. Panels: G0 board/panel/load/sensor ratings still need reconciliation; independently calibrate one channel (G1), then replicate three; fixed camera/ROI, measured image and performance evidence (G2).
2. Robot: proposed independent wheeled robot, no fixed rails and no RC controller dependency. Historical RC car is OWNED/REPORTED and should be retained as a possible donor or comparison, not assumed chosen. Latest project chat proposes custom four-wheel chassis; mechanical geometry, motor and battery review required (G0/G3).
3. Warehouse: OLED wiring user-reported; buzzer unverified. Software hub/queue and mock OLED UI can proceed without robot/panels (G4); dock/charger waits for battery/motion design (G5).
4. Software: synthetic host diagnosis tests and offline CSV viewer exist; real app, authenticated API, live telemetry, PWA, camera AI inference and storage not verified. Develop simulator clearly labeled, mock protocol tests independent of hardware.
5. Integration: G6-G7 not started; no complete system or physical metrics.

## Contradictions and decisions
- RC car reuse is a documented previous candidate; newer user plan specifies a CUSTOM four-wheel chassis, not RC. Mark custom as current design intent and RC-car as reusable spare only; freeze final CAD/BOM after footprint, steering, torque and payload assessment, not via memory assumptions.
- Existing OLED pins 18,23,16,17 belong to warehouse prototype; never allocate 17 to its button. GPIOs for panel, robot, and dock are not final until each ESP32 variant is identified. Reusing pin numbers on separate nodes is valid.
- 3 INA219 breakouts on one I2C bus require three validated distinct addresses and appropriate voltage, bus and shunt ranges. DS18B20 channels require unique ROM mapping, pull-up, and thermal mounting. Reference mini PV cell and LDR are not interchangeable absolute irradiance meters without calibration.
- Diagnostic "AI" is not proven by an untrained rules engine. Visual RGB cannot identify internal defects or hotspots. Do not dispatch cleaning from electrical power loss alone.
- Independent local controllers perform safety interlocks; cloud/local vision only makes proposals. Wi-Fi outage is different from loss of internet.
- The proposed warning buzzer count >3 distinct active warnings is not a confirmed threshold. One critical alert immediately independent of count.
- 30-item proposed BOM and rough INR estimate are not an owned inventory or a vendor-verified cart. Keep purchases staged and avoid duplicate RC-related parts or extra displays.
- Battery-powered autonomous docking/charging remains blocked until pack chemistry/charger compatibility, contact protection and motor-charge mutual exclusion are validated.

## Unifying control and dependency
Canonical panel IDs SG-P01/SG-P02/SG-P03; nodes SG-PANEL, SG-ROBOT, SG-HUB, SG-VISION, SG-DOCK. Versioned envelope and event/job messages defined in INTERFACE_CONTRACT.md v0.1 (proposed, not implemented); exact transport choice still open. Hub uniquely owns queue, faults and maintenance tickets. Robot has local motion veto; charger has charging veto. No duplicate dispatch for repeated telemetry, stale events or reboot. The job state machine, quality and validation rules are authoritative in contract and acceptance documentation.

### Parallel work now
- Panel: inventory/photo reconciliation, safe calibration circuit design, one-channel firmware.
- Robot: custom 4-wheel mechanical CAD and dummy-floor motion design with force, footprint, power calculations; stop architecture before motors are ordered.
- Warehouse/software: host simulator, typed schema validation, local event store, alarm dedup and dashboard mocks, offline/stale indications.
- Research: construct competing-solutions comparison and preregister held-out comparative test metrics.

### Sequential gates
G0 exact inventory, panels, mechanics, supplies and budget; G1 measured 1 then 3 panels; G2 synchronized clean baseline + fixed camera validation; G3 robot dummy-floor safe targeting and cleaning; G4 mock hub/dashboard; G5 validated protected charge and dock; G6 closed loop supervised cleaning; G7 failure/interlock cases; G8 evaluation; G9 report/viva. G3 and G4 can advance in parallel with G1, but final electrical/mechanical joins cannot.

## Recommended immediate execution order
1. Record revised user choice: custom four-wheel chassis, RC car not final platform. Make an approval decision for supported-floor aisle and robot reach; do not mount wheels on panel glass.
2. Reconcile real stock and ratings against hardware_inventory.csv and PROPOSED_BOM.csv; check latest panel Phase 01 commit and avoid duplicate purchases. Confirm panel dimensions, load and power sources.
3. Freeze a small versioned protocol fixture set (valid, stale, duplicate, unsafe, missing camera, reconnect), with safe defaults and named schema versions.
4. Implement one independently measured PV channel and inspect actual unverified buzzer/LDR only, keeping OLED mapping intact.
5. Design robot full-sweep cleaning coverage and stop/dummy-surface validation; decide on appropriate driver by actual motor stall current and battery/charger pack.
6. Build and test synthetic hub/dashboard and camera ROI dataset methodology in parallel; retain metrics by session and sensor/image/fusion baselines.
7. Gate all live commands behind physical safety and record each passed test in test_log.csv with firmware/config revision.

## Research positioning
A multi-modal fault and cleaning policy is NOT globally novel. Existing literature includes Teta et al. (2024, IEEE Access, DOI 10.1109/ACCESS.2024.3520490), reviews of robot cleaning/soiling (2025-26), and 2026 electro-visual gate work. Aim for defensible contribution: local low-cost three-panel implementation, calibrated environment-conditioned expected power, explicit abstention, unique bounded work orders, measured correct-target/dock/recovery, offline-safe failures, and a controlled baseline comparison. Novelty claims require an expanded cited literature matrix and physical evidence.

## Authoritative continuity
Do not overwrite the historical roadmap, status, or earlier tests. This audit is an additive record. For each independently changed workstream, append actual dated results with provenance and update PROJECT_STATUS.md and AI_HANDOVER.md only when verified state or approved design changes. Other conversations are not automatically synchronized.
