# AI handover — SolarGuard AI
Version 0.3 | 2026-12-27 | Read this before modifying anything.

## User intent
Final-year ECE project: improve existing real-time PV fault diagnosis, produce a practical advanced embedded implementation with measurable innovation, and retain every project-related decision and test in portable files. No fabricated results. Proposed brand SolarGuard AI; older title: Advanced Embedded System for Real-Time Fault Detection and Diagnosis in Photovoltaic Modules. Recommended academic title: **Environment-Aware Edge-Based Photovoltaic Fault Diagnosis and Performance Monitoring Using ESP32**. Add “AI-enabled” only upon trained model deployment; add “predictive” only with validated forecasting.

## Current verified/reported state
- User reports working 0.96-inch six-pin SPI OLED: GND→GND, VCC→3V3, SCL/SCK→GPIO18, SDA/MOSI→GPIO23, RES→GPIO16, DC→GPIO17; no external CS. SSD1306 128×64 software SPI example worked; actual controller not independently identified.
- ESP32 available; exact board/variant unknown. GPIO17 must remain reserved; proposed other pins are NOT verified.
- LDR and buzzer available; exact module/polarity and final working test unknown. Speaker red/black reported as “403watts” (interpreted provisionally as 4Ω 3W; verify label), amplifier available (LM386 suggested previously, model unknown). No capacitor reported; speaker audio failed. Do not drive a low-impedance speaker from GPIO. No lamp assumed.
- Arduino IDE setup/compilation issues were reported; no confirmed fix or upload. Earlier setup script exists in user history, not run here.
- Solar panel rating, sensor models, load and supply not confirmed. No calibrated measurements, real labels, trained model, latency/accuracy metrics, or finished live dashboard.

## Evidence sources and conclusions
Earlier shared chats were reviewed in the original archive; technical continuity is summarized in 09_Project_Updates/PRIOR_WORK.md. Private links and PDFs are omitted from the public repo. IAR11-001 (2026, pp. 5–8) proposes SVM/CNN, sensor monitoring and wireless/edge processing; prototype photograph and plots do not establish numerical accuracy. Teta et al. IEEE Access (2024), DOI 10.1109/ACCESS.2024.3520490, reports 97.36% clean and 91.67% noisy on GPVS-Faults, not our hardware. Authors explicitly identify mixed faults and online diagnosis as future work (printed pp. 194800–194801). Two supplied copies are byte-identical; archived once. Prior study guide is AI-generated explanatory material, based on Arduino UNO recommendations; do not mix its pins with ESP32. Link directory is pointers, not five full articles.

## Architecture and priorities
P0: safe USB-powered controller plus separate small isolated DC PV/load branch; identify board, PV specs, current/voltage measurement breakout and surface temperature sensor; preserve OLED. Calibrate light reference and known fixed load, log voltage/current/temperature/light.
P1: expected power baseline fitted only to healthy data (same load), residual with quality gating and temporal persistence; explain reasons, report ambiguous/unknown, low light, sensor errors separately. Local OLED and optional buzzer; no mains or deliberate short/hotspot testing.
P2: train compact ML using independent labeled sessions, compare fixed threshold vs normalized rule vs small tree/logistic model. Export only when held-out results and on-device inference are verified. Local diagnosis must work without network.
P3: optional dual light reference (clean and panel-adjacent), trend warning, module IDs, mobile dashboard, audio via appropriate module; optional multi-panel/thermal imaging only after MVP. Not a safety protection device.
Core question: Does environment compensation reduce false alarms at comparable recall on the same held-out physical runs?

## Where to work
Read PROJECT_MASTER, research analysis, pin map, test plan, and newest changelog. Update files on every meaningful project turn: exact evidence, new choices, code versions and open risks. Append dated entry; adjust master and this handover if facts change. Raw data immutable; processed data reproducible. Keep test evidence and measured claims linked to run IDs. Never treat suggestions or synthetic demo outputs as physical results. Do not save unrelated chats or passwords.

## Next action
Ask user for front/back ESP32 photo or exact board model, PV nameplate, sensor/amp labels and photos, load type and available budget. Keep the existing reported OLED success; capture a photo/log if available or retest only when a change or specific evidence need justifies it. Test unverified buzzer/LDR individually. Identify safe sensor wiring before integrated firmware. Current repo contains a portable synthetic rule prototype, strengthened host tests, and expected-power fitting scaffolding; not complete sensor integration.

## To another AI
Open the latest public GitHub repository, read AGENTS.md and PROJECT_STATUS.md, and inspect relevant records. Use the original private archive only for authorized source-paper access. Continue from latest dated entry. Explain uncertainty, avoid changing confirmed OLED wiring without evidence, and don't claim automatic syncing across AI platforms.

## v0.2 continuity and validation
The public repository is the shared engineering baseline: [Hari5681/SolarGuard-AI](https://github.com/Hari5681/SolarGuard-AI). Follow AGENTS.md and PROJECT_STATUS.md; do not repeat source audits or completed component work without a new reason. The portable rule engine passed 29 synthetic C++ checks; the measured-only calibration scaffold passed five Python unit tests. No real fit, classifier training or ESP32 upload was performed. Reference source PDFs and raw/private records stay outside public Git.

## Latest user decision — Option C
Expand toward multiple independently monitored PV modules, selective robotic cleaning for suspected removable soiling, and manual inspection reports for faults the robot cannot resolve. Preserve the original staged baseline; see 00_Project_Master/OPTION_C_ROBOTIC_MAINTENANCE.md for research overlap, proposed gates and open decisions. No new hardware is verified.

## Three-panel + home dock decision
User confirmed three panels and automatic targeted cleaning/return to charging garage. Record the full job cycle and safety/charge interlocks in OPTION_C_ROBOTIC_MAINTENANCE.md; preserve existing OLED mapping and finish verified sensor baseline first. Exact motor, battery, charger, PV sizes, budget and dock remain open. No solar direct charging or unsupervised experimental charging.

## Latest design: three-unit control station
User selected solar monitoring, autonomous robot, and central warehouse/control station with dashboard/display, whole-system health and buzzer for difficult/multiple faults. Read 00_Project_Master/THREE_UNIT_CONTROL_STATION.md. Centralizes telemetry/queue/history, not physical safety; critical alarms immediate, proposed multiple-warning count >3 configurable and not yet confirmed. Keep previous verified pin mapping and evidence. Hardware/design details remain proposed.

## Consolidated design review
Read 00_Project_Master/DESIGN_FREEZE_RECOMMENDATION.md before procurement or integration. User already has working display; local web dashboard for detailed UI; TFT deferred. Prioritize validated independent soiling evidence plus quality gates, bounded selective cleaning, independent safety, recovery and energy accounting, deduplicated manual reports. Avoid scope creep and unsupported novelty or performance.

## Latest camera and mobility revision
Read 00_Project_Master/MULTIMODAL_CAMERA_VERIFICATION.md. User wants numbered panels and AI camera confirmation of sensor-triggered issues before robot action. Fixed rails rejected; robot mobility needs clarification. Recommend one panel-facing camera and laptop local vision initially, preserve independent stop/charge safety, and handle uncertain images via manual inspection. No image or navigation tests performed.

## Interface/camera confirmation
User confirmed app/dashboard, offline physical display and fixed camera first; robot-mounted camera only if time remains. Recommend shared local responsive web/app UI and existing OLED with explicit stale/offline data and no unsafe remote commands. Keep old component evidence; no new tests or implementation.

## Latest functional scope decision register
Read [FINAL_FUNCTIONAL_SCOPE.md](00_Project_Master/FINAL_FUNCTIONAL_SCOPE.md) before planning: this consolidates essential features, optional additions, rejected features, safety and evaluation. User-confirmed three-unit architecture, fixed camera first, robot camera optional, rail-less intent, targeted automatic cleaning and manual repair. Recommended free-moving wheeled supported-aisle solution is NOT confirmed; clarify only this and actual hardware inputs when needed. Reuse prior tests and preserve reported evidence; no new build or test performed.

## Latest execution hub (read before earlier historical scope)
User requested three dedicated chats and hardware/software plans with all useful advanced features retained as gated work. [START_HERE.md](00_Project_Master/START_HERE.md) contains exact startup prompts plus links to the three workstreams, flowcharts, contract and acceptance. Main is canonical; no chat is presumed to remember updates automatically. Review latest commit, project status, unit status and changelog; resume the first incomplete gate. Canonical IDs SG-P01–SG-P03; P01–P03 are short display labels. Proposed expanded academic title is in README (guide/evidence pending). Keep the one-panel original design as first calibrated bench stage, not final scope. No new physical tests, no implemented robot/dashboard/AI claims; no repeated OLED test. Begin by confirming PV dimensions/ratings, ESP32 board and parts, budget, robot movement/geometry, battery/charging; work only on safe simulation/plans until relevant hardware inputs arrive.

## Costed hardware proposal
The latest reference purchase plan is [COMPONENT_SELECTION_AND_BUDGET.md](02_Hardware/COMPONENT_SELECTION_AND_BUDGET.md) with [PROPOSED_BOM.csv](02_Hardware/PROPOSED_BOM.csv). Do not turn its conditional candidate models, quantities and estimate into confirmed user inventory. Existing panel labels, dimensions, budget and mobility still unconfirmed; no purchase or new hardware test. Keep existing OLED evidence, use one new ESP32 for panel and one for robot only if existing ESP32 takes warehouse, select loads and current sensors from actual panel ratings, motor driver from stall/voltage rating, approved protected battery and matched charger only after motor load and dock decision. Passive gentle brush moved by chassis is a suggested simplification, not selected or proven design. Reconcile user replies and update BOM before ordering.

## RC car reuse candidate — 2026-12-27
User reports owning an RC car. Model, condition, dimensions, steering architecture, motor type/rating, controller, batterypack/charger and brush capacity are UNKNOWN. Evaluate ownership first, not an automatic replacement decision. Hold chassis, wheels, drive motors, driver, battery and charger orders until photos/labels and independent supervised compatibility checks. Use only a supported aisle; no unsupported glass travel. Existing motor/steering configuration may differ from differential drive; if suitable retain chassis, wheels and drive/steering and redesign navigation accordingly. If unsuitable, return to proposed 2WD reference. Do not connect an ESP32 directly to motors, rework an unknown battery or modify charging. Existing RC hardware is reported, not tested; cost savings not yet confirmed. Capture top/underside, brand/model, battery and charger labels and controller/drive details without unsafe disassembly.

## RC car model candidate — 2026-12-27
User shared a reference image and search result matching **Funskool / Veva Toys RC Rock X (product code 9439200, 1:18 marketed scale)**. Manufacturer page https://funskoolindia.com/product/rc-rock-x/ lists nominal shell dimensions 22 x 11.5 x 11.5 cm, metal shell, large tyres, shock absorber, supplied remote and USB-C cable; advertised runtime/range are vendor claims, not actual robot performance. Retail reference https://toycra.com/products/veva-toys-rc-rock-x-1-18-scale. Actual user car variant/label and internal electronics remain unverified. Candidate may be used as a supported-aisle rover if steering accuracy/turning clearance, motor current, brush force/payload, traction, local stopping and position feedback pass supervised dummy-surface tests. Original steering may not be differential drive, so do not assume 2WD control or encoder compatibility. Suspension and larger wheels can shift brush contact; use a compliant arm only after geometry validation. Need actual exterior/underside, accessible battery/charger label, and remote/steering behavior. Keep drivetrain and battery/charger purchases held; protect original charging interface and use only manufacturer-compatible solution after design validation. No new physical tests or purchases.
