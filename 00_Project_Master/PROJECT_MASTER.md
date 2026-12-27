# Master engineering specification — current and baseline
**Current scope (v0.3):** the authoritative final architecture is three numbered PV panels with independent measurements, fixed-camera AI verification, rail-less mobile cleaning robot (exact mobility unresolved), warehouse/dock with local OLED/buzzer and shared web/mobile dashboard, targeted cleaning and manual fault escalation. [Functional scope](FINAL_FUNCTIONAL_SCOPE.md), [feature register](ADVANCED_FEATURE_REGISTER.md), [flowcharts](SYSTEM_FLOWCHARTS.md), [shared contract](INTERFACE_CONTRACT.md), [stage gates](ROADMAP.md) and [execution hub](START_HERE.md) supersede conflicting historical scope. No grid connection or automatic electrical repair. The original single-panel plan below is retained as **first calibrated bench milestone**; optional ML references there concern initial baseline, while fixed-camera evidence and validated visual AI are now planned core.

---

## Original single-panel baseline (historical, retained)
## Problem and objective
PV output falls with clouds, temperature, load changes and faults; fixed low-power alarms confuse these effects. Build a low-cost, explainable edge monitor for an isolated small PV module. Distinguish genuine loss candidates from expected low-light conditions, communicate reasons, and quantify improvement against a simple baseline.

## Scope
Single low-voltage module with a characterized fixed load, USB-powered ESP32 and local reference illumination. No grid connection, optimizer, MPPT, automatic isolation or safety certification in MVP. This is a demonstrator, not an industrial diagnostic product. A nameplate wattage is not a valid prediction at an arbitrary resistive load. A temperature sensor cannot locate a hotspot; a single LDR cannot identify soiling uniquely.

## Requirements and acceptance
| ID | Requirement | Acceptance evidence | Status |
|---|---|---|---|
| R01 | OLED working on reported pin mapping | bench photo & serial log | reported |
| R02 | Validated V/I/T/light acquisition | calibration record & uncertainty | pending |
| R03 | Explainable quality-aware detection | labeled normal/fault sessions and local decisions | pending physical validation; synthetic core host-tested |
| R04 | Low-light and sensor error not misclassified | independent low-light and missing-sensor tests | pending |
| R05 | Offline operation | disconnect Wi-Fi and retain local detection | pending |
| R06 | Compare baseline and improved model | same test sessions, accuracy, macro-F1, false alarm and latency | pending |
| R07 | Portable records | manifest, change log, handover, reproducible dataset | packaged |
| R08 | Dashboard | local CSV replay prototype; live data later | partial |
| R09 | ML on device | frozen model, flash/RAM/latency, parity with host | pending |
| R10 | Early warning | persistent normalized-loss trend, then prospective validation | optional |

## Targets (not results)
Aim for recall ≥90%, macro-F1 ≥0.90 and false-alarm rate ≤5% on held-out events; no universal target guarantee. Report uncertainty and class counts. At 1 Hz sampling and 3 consecutive abnormal samples, decision may take ~2–3 seconds plus processing after onset; target ≤4 s median for sustained losses, revise from actual measurements. Classification tasks differ from IEEE grid-connected study, so compare internally rather than claim 97% superiority. Measure cost, flash/RAM, response, and offline uptime on actual device.

## Decisions
- Physically interpretable residual + quality gate is preferred to directly porting MobileNet and stacking.
- Start with known load; reference light sensor ideally receives unshaded illumination in same plane as panel. LDR ADC is relative intensity, never W/m² without reference calibration.
- Separate detection from diagnosis; output possible cause or unknown with evidence, not certain diagnosis.
- Refuse unsafe fault injection; use software replay for short/overtemperature and mixed cases.
- Local analysis independent from network; network outages visible and data gaps flagged.
- No claim of world-first invention. Contribution is testable improvements on low-cost prototype.

## Risks
| Risk | Mitigation |
|---|---|
| Wrong ESP32 variant or flash pin conflict | identify board and check pinout before wiring |
| Electrical overvoltage/current | validate sensor ranges, DC rated load and wiring, limit source; never connect PV to GPIO |
| LDR drift/clouds/geometry | calibration and independent reference; optional reference PV cell |
| Speaker overload/no sound | verify amplifier, power, input coupling and speaker load rating; defer |
| Tiny dataset and leakage | grouped train/validation/test by sessions, no adjacent windows split |
| Overambitious project | complete P0–P1 before ML, voice, thermal camera or multi-panel |
| False diagnosis | abstain when features ambiguous, quality flags and manual inspection |
