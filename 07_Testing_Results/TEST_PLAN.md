# Verification and validation
| ID | Test | Method | Pass condition |
|---|---|---|---|
| T01 | OLED | report photo and serial with exact firmware | clear display, correct pins |
| T02 | LDR | safe 3.3 V readings in light/dark | stable trend, no clipping, calibrated polarity |
| T03 | Buzzer | identify type, verify driver | audible controlled alert without overload |
| T04 | V/I/T | compare reference meter/probe | tolerances agreed before trial; record error |
| T05 | Normal | repeated separate illumination sessions | reasonable baseline fit and no sustained false alarm |
| T06 | Whole-panel low light | reduce illumination including reference safely | low-light flag, no false loss alarm |
| T07 | Local shade | brief card shading under safe supervision, remove promptly | persistent loss candidate at adequate ref light |
| T08 | Load disconnection | rated switch with safe values, log intended state | correct state or cautious unknown |
| T09 | Sensor invalid | software injection of NaN/stale/out-of-range | sensor error, no confident diagnosis |
| T10 | Mixed | replay independent temp/loss flags (synthetic) | both flags and ambiguous cause |
| T11 | Network | disconnect Wi-Fi after live integration | local decisions continue, dashboard stale |
| T12 | Latency | record physical onset and local alert timestamps | event latency distribution and missed events |
| T13 | ML | independent grouped holdout | compare fixed threshold/rules/ML on same data |
| T14 | Resource | device build and repeated inference | record flash, free heap, latency, resets |
| T15 | Long trend | repeat healthy/controlled losses over multiple days | evaluate drift and maintenance warning usefulness |
Do not inject short circuits or heat the panel. Simulations clearly tagged; do not mix into real test metrics. Record condition, reference light, load, sensor firmware/calibration, run ID, ambient conditions, source label and onset time. Avoid pretending multiple adjacent samples are independent experiments. Aim for multiple independent sessions/class across varying conditions; report actual counts, confidence, gaps, abstentions and false alarms per healthy event and monitoring hour.
## Baseline comparison
B0 fixed power threshold; B1 quality gated expected-power residual; B2 optional learned model. Train/tune only on train/validation groups, freeze then run same held-out sessions. Score macro-F1, balanced accuracy, per-class recall, false alarm rate (false alarm healthy events / total healthy events), latency for detected events plus missed event count, coverage if abstain. Report a confusion matrix and actual hardware cost. Paper results with different inputs/classes cannot be directly compared.

## Three-unit system extension
The original T01–T15 remain initial bench tests. [Integration and acceptance](../00_Project_Master/INTEGRATION_AND_ACCEPTANCE.md) extends them for three numbered panels, fixed-camera quality and target ID, held-out sensor-only/image-only/fusion, real supervised cleaning and recovery, robot safety/docking/charging, unique faults and jobs, offline/stale display, authenticated control and reboot recovery. No new tests passed or rerun by this planning change.
