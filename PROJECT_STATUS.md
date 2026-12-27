# Project status — v0.2
**Last reviewed:** 2026-12-27 IST

**Public project:** [Hari5681/SolarGuard-AI](https://github.com/Hari5681/SolarGuard-AI)

**Brand:** SolarGuard AI
**Proposed academic title:** Environment-Aware Edge-Based Photovoltaic Fault Diagnosis and Performance Monitoring Using ESP32
The prior research concerns photovoltaic fault diagnosis, not a street-light controller.
Academic title and advanced AI wording remain subject to guide approval and evidence.

| Stage | State | Evidence / next action |
|---|---|---|
| Research audit and starter source | Available | Original archive reviewed; summaries retained |
| Six-pin SPI OLED | REPORTED WORKING | GND, 3V3, GPIO18/23/16/17; no external CS |
| Board identity | UNKNOWN | Exact ESP32 board/variant needed |
| LDR/buzzer | PENDING | Identify modules and capture safe independent test evidence |
| Amplifier/speaker | BLOCKED | Model, rating and required components unknown; prior no sound |
| PV, load, voltage/current/temperature sensing | PROPOSED | Obtain ratings and safe calibration plan |
| Diagnostic core | HOST-TESTED (synthetic) | See host test evidence; no live measurements |
| Expected-power model | HOST-TESTED scaffolding only | Fit only after real healthy measurements |
| ML classifier | PROPOSED | No measured training dataset or deployed model |
| Dashboard | PROTOTYPE | Local CSV viewer only; no live telemetry |
| Arduino compilation and upload | UNVERIFIED | Record actual ESP32 model, core, library versions, and error |
| Performance / final demonstration | PENDING | No measured fault accuracy, cost or latency |

## Resume here
Do not redo the research audit, ZIP extraction, or change reported OLED wiring.
Use the existing OLED result. The next physical bottleneck is identifying the
ESP32, LDR, buzzer, amplifier/speaker and PV/load ratings; then test only those
unverified components. Capture the OLED photo/log when convenient as evidence
rather than treating an already-reported success as a fresh task.

## Publication
This is the sanitized public copy; the original archive retains the four private
PDFs and original technical conversation references. No personal chat URLs or
private raw data are published. No blanket claim of academic novelty.

## Latest design direction — Option C selected
The user selected multiple panels with automatic robotic cleaning for suspected cleanable soiling and manual fault reporting for other/unresolved faults. See [Option C design proposal](00_Project_Master/OPTION_C_ROBOTIC_MAINTENANCE.md). All robot/multi-panel hardware and validation are pending; the existing single-panel baseline remains the first implementation gate.

### Confirmed functional requirement: three panels and charging home
Three panels and an automatically targeted cleaning robot with return-to-dock/charging behavior selected by user. The proposed rail-guided carriage, two-controller split and safe dock plan are still unvalidated. See the Option C design proposal. Do not treat autonomous charging, battery, motor, position, or cleaning as working yet.

### Three independent units and central control station
User confirmed PV monitoring, robot, and smart warehouse with live display, dashboard, panel and robot health, alarms and charging. See [three-unit design](00_Project_Master/THREE_UNIT_CONTROL_STATION.md). Three separate ESP32 nodes recommended; existing OLED remains reported working. Severity-based immediate alarm plus proposed configurable >3 distinct warning-event count; confirm threshold intent. No implementation/hardware verification yet.

### Consolidated design-review recommendation
User has a display and wants web dashboard first; defer optional TFT. Read [design freeze recommendation](00_Project_Master/DESIGN_FREEZE_RECOMMENDATION.md) for consolidated three-unit scope, literature overlap, optical witness candidate, quality/energy gates, priority exclusions, validation and procurement prerequisites. This is a recommended functional freeze, not final rated hardware or new measured results.

### Latest scope revision: numbered panels + camera verification
User selected camera-based AI as additional evidence before maintenance decisions and rejected a permanently fixed robot. See [multimodal verification](00_Project_Master/MULTIMODAL_CAMERA_VERIFICATION.md). Camera and image model are requested, not built; actual mobile/floatable robot meaning and supported mechanical path need clarification. Earlier fixed rail concept is superseded as a choice, not approved. Auto-clean remains gated if visual evidence unavailable or uncertain.

### Confirmed UI and camera priorities
Mobile app/dashboard, web operations dashboard and offline physical display are in core; reuse existing OLED. Fixed camera first, robot-mounted camera optional only if time remains. Shared local responsive web installable app proposed to reduce duplicated code. No new implementation or tests yet.

### Consolidated functional scope — 2026-12-27
Use [final functional scope](00_Project_Master/FINAL_FUNCTIONAL_SCOPE.md) as the current priority register (core, enhancements, exclusions and validation). Three units and fixed-camera-first workflow remain the agreed direction. Wheeled adjacent-aisle robot and single shared responsive UI are recommendations; mobility design, dimensions, budget, ratings, model and numerical thresholds remain open. No new testing or implementation. Next gate: resolve these inputs and safely validate monitoring before building autonomous mechanics.
