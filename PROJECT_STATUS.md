# Project status — v0.3
**Last reviewed:** 2026-12-27 IST

**Public project:** [Hari5681/SolarGuard-AI](https://github.com/Hari5681/SolarGuard-AI)

**Brand:** SolarGuard AI
**Proposed academic target title (guide approval pending):** SolarGuard AI: Intelligent Photovoltaic Monitoring, Visual Fault Verification and Autonomous Selective Cleaning
**Earlier initial monitoring title:** Environment-Aware Edge-Based Photovoltaic Fault Diagnosis and Performance Monitoring Using ESP32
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

## v0.3 execution readiness — current authority
User requested advanced features be retained in the plan, three dedicated chats and clear hardware/software workstreams. Read [start hub](00_Project_Master/START_HERE.md), [feature register](00_Project_Master/ADVANCED_FEATURE_REGISTER.md), [system diagrams](00_Project_Master/SYSTEM_FLOWCHARTS.md), [interface](00_Project_Master/INTERFACE_CONTRACT.md) and [acceptance](00_Project_Master/INTEGRATION_AND_ACCEPTANCE.md).

| Unit | Hardware | Software | Next gate |
|---|---|---|---|
| [Panel](10_Workstreams/01_Panels/README.md) | Board/panel/load/sensor identification and calibration pending | Reuse synthetic diagnosis/healthy-reference starters; fixed RGB and fusion planned | G0/G1 |
| [Robot](10_Workstreams/02_Robot/README.md) | Mobility, geometry, components, battery and charger not confirmed | Local safe motion/job state machine planned | G0/G3 |
| [Warehouse](10_Workstreams/03_Warehouse/README.md) | OLED reported working, buzzer/dock pending | Existing offline CSV viewer; local hub/app/queue planned | G0/G4 |

No new physical test, firmware upload or trained model. G0 remains open: panel specs/dimensions, board labels, budget, actual parts, supported mobility and battery/charger choice. All advanced features have mandatory/advanced/stretch tiers; do not order deferred hardware or claim automatic operation. New title is proposed, not approved. Preserve benchmark evidence and start with the panel monitoring gate while robot/warehouse preparation can proceed independently.

## Reference procurement plan — 2026-12-27
[Component selection and budget](02_Hardware/COMPONENT_SELECTION_AND_BUDGET.md) and [30-item CSV BOM](02_Hardware/PROPOSED_BOM.csv) added. Recommended if panels not owned: three matching 6 V nominal ~2–3 W low-voltage mini panels, three ESP32 nodes (reuse existing one), individual INA219/DS18B20 candidates, shared relative/calibrated reference, fixed USB webcam and supported rail-less 2WD robot with passive compliant brush; matched protected battery/charger, local warehouse. Full planning estimate ₹11,095–₹18,840 before 10% reserve, assuming existing ESP32/OLED/LDR/buzzer and laptop. Prices/ratings/geometry not final; no purchase or new tests. First action confirm panel labels/stock, exact board, budget, robot geometry, then procure by staged gates.

## RC car reuse candidate — 2026-12-27
User reports owning an RC car. Model, condition, dimensions, steering architecture, motor type/rating, controller, batterypack/charger and brush capacity are UNKNOWN. Evaluate ownership first, not an automatic replacement decision. Hold chassis, wheels, drive motors, driver, battery and charger orders until photos/labels and independent supervised compatibility checks. Use only a supported aisle; no unsupported glass travel. Existing motor/steering configuration may differ from differential drive; if suitable retain chassis, wheels and drive/steering and redesign navigation accordingly. If unsuitable, return to proposed 2WD reference. Do not connect an ESP32 directly to motors, rework an unknown battery or modify charging. Existing RC hardware is reported, not tested; cost savings not yet confirmed. Capture top/underside, brand/model, battery and charger labels and controller/drive details without unsafe disassembly.

## RC car model candidate — 2026-12-27
User shared a reference image and search result matching **Funskool / Veva Toys RC Rock X (product code 9439200, 1:18 marketed scale)**. Manufacturer page https://funskoolindia.com/product/rc-rock-x/ lists nominal shell dimensions 22 x 11.5 x 11.5 cm, metal shell, large tyres, shock absorber, supplied remote and USB-C cable; advertised runtime/range are vendor claims, not actual robot performance. Retail reference https://toycra.com/products/veva-toys-rc-rock-x-1-18-scale. Actual user car variant/label and internal electronics remain unverified. Candidate may be used as a supported-aisle rover if steering accuracy/turning clearance, motor current, brush force/payload, traction, local stopping and position feedback pass supervised dummy-surface tests. Original steering may not be differential drive, so do not assume 2WD control or encoder compatibility. Suspension and larger wheels can shift brush contact; use a compliant arm only after geometry validation. Need actual exterior/underside, accessible battery/charger label, and remote/steering behavior. Keep drivetrain and battery/charger purchases held; protect original charging interface and use only manufacturer-compatible solution after design validation. No new physical tests or purchases.
