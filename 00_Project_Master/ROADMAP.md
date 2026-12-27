# Stage gates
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
