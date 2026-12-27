# Draft abstract (proposal, not results)
SolarGuard AI proposes a low-cost ESP32-based photovoltaic condition-monitoring demonstrator that uses electrical, surface temperature and relative illumination measurements to identify sustained deviations from an experimentally calibrated healthy power baseline. Unlike basic fixed-threshold monitoring, the proposed design accounts for environmental variation and known load state, distinguishes invalid readings and low-light conditions from performance loss, and communicates interpretable warning reasons locally. A session-separated evaluation will compare fixed thresholds, an environment-aware rule engine and an optional compact machine-learning classifier using accuracy, macro-F1, event recall, false alarms, detection latency, memory and cost. An optional dashboard and trend-based maintenance warning will extend local monitoring after validation. The prototype targets isolated low-voltage demonstration environments; no measured performance or industrial protection claims are made.
## Explain to Madam
Our project monitors a small solar panel like a health monitor. A cloud may reduce power normally, so an ordinary low-power alarm may be wrong. We measure voltage, current, temperature and reference light, estimate what healthy output should be under comparable conditions, and alert only when a persistent discrepancy appears. We will compare this approach with fixed thresholds and test offline operation. After collecting real examples, we plan to train a small model and test whether it improves diagnosis.
## Viva
- Existing? Yes, embedded PV fault detection, IoT and ML are established. Our contribution is measured improvement in this constrained setup, not world-first.
- Why ESP32? Existing controller with local computation and potential Wi-Fi; exact model still to confirm.
- Why light sensor? Distinguish expected illumination changes from loss, with calibration limitations.
- Why temperature? Affects output and can support thermal concern; single sensor is not thermal imaging.
- AI vs rule? Rules are deterministic; trained classifier learns from labeled data. Current starter is rules, no model trained.
- Why not MobileNet? Published desktop evaluation uses grid-converter data and higher complexity; small tabular model fits our measurements better.
- Accuracy? No physical results yet. IEEE reported 97.36%/91.67% on its separate dataset.
- How demonstrate? Normal, whole-panel low light, brief partial shade, rated load switch, simulated sensor error, offline alert, charts; safe conditions only.
