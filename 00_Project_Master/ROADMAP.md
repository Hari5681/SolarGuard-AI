# Execution roadmap — v0.3
Current gated plan for all three workstreams (see [integration and acceptance](INTEGRATION_AND_ACCEPTANCE.md)). This file is a plan, not passed evidence.

| Stage | Work | Exit gate |
|---|---|---|
| G0 | All: exact component inventory, panel dimensions/ratings, geometry, budget, battery/charger concept | Confirm inputs; no guess purchases/wiring |
| G1 | Panel: one calibrated load/channel then three | Safe independent meter and mapping evidence |
| G2 | Panel: synchronized data, healthy baseline, fixed camera, quality gate | Valid ROI, environmental checks, held-out plan |
| G3 | Robot: controlled dummy-surface hardware, local stop, navigation, brush mechanism and state machine | Correct target, stop/fault tests pass on dummy surface |
| G4 | Warehouse: local hub, registry, queue, mock jobs, OLED/buzzer, responsive app/web | Replay, alert dedup, offline UI and link-loss tests |
| G5 | Robot + warehouse: safe rated charger, dock and interlocks | Charge and motion mutual exclusion, safe docking |
| G6 | Joint: supervised actual panel event, bounded clean, dock and verify/manual ticket | Traceable exact ID, comparable recovery, no duplicate dispatch |
| G7 | Joint: independent safety/failure tests before bounded automatic mode | Safe refusal, stop, restart and outage behaviors |
| G8 | All: advanced features and comparative evaluation; stretch only if justified | Measured held-out results vs baselines; preserve failure evidence |
| G9 | Report/demo/viva | Guide approval, traceable measurements and limitations |

Build status: G0 open. Prior host logic tests and reported OLED are retained. Run relevant regression for changed scope; no repeated bring-up absent justification. Hardware design and simulation can proceed independently where inputs permit, but integrated actuation is gated.

## Historical initial monitoring roadmap (retained)
| Stage | Deliverable | Gate |
|---|---|---|
| 0 | Source review and master repository | complete as desk research |
| 1 | Board ID, PV/load specs, OLED/buzzer/LDR tests | capture actual logs |
| 2 | V/I/T/light interface, wiring diagram, calibration | check meter range and tolerances |
| 3 | Stable synchronized CSV acquisition | no missing timestamps/invalid units |
| 4 | Healthy baseline across light and temperature | test separate session; quantify residual error |
| 5 | Residual classifier, environmental gate, health score and offline alert | event tests, compare fixed threshold |
| 6 | Dataset and small-model training | held-out session evaluation and reproducibility |
| 7 | Device inference and optional Wi-Fi | parity, measured flash/RAM and latency, offline test |
| 8 | Optional early warning and dual reference | demonstrated trend usefulness, no invented RUL |
| 9 | Report/demo/presentation/viva | metrics backed by raw files and constraints |
