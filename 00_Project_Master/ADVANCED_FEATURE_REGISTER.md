# Advanced feature register — implementation priorities
**Status:** PLANNED unless explicitly listed as existing evidence. Priorities: M = required demonstration; A = advanced planned after prerequisites; S = stretch only after core works. Keeping a feature in the plan does not authorize expensive purchasing or unsafe operation.

| ID | Feature and purpose | Owner | Priority | Evidence / gate |
|---|---|---|---|---|
| P01 | Three immutable panel IDs; independent V/I/P/T & shared light reference | Panel | M | Calibrated channels, known loads; compare under comparable conditions |
| P02 | Time/quality gate; saturation, stale, missing, sensor drift detection | Panel | M | Invalid replay never triggers cleaning |
| P03 | Environmental expected-power residual + persistence/hysteresis | Panel | M | Existing synthetic core; fit held-out healthy sessions |
| P04 | Fixed RGB camera with per-panel ROI/frame marker validation | Panel | M | Correct ID + view quality at actual geometry; no panel shadow |
| P05 | Sensor-triggered visual AI analysis; local laptop inference | Panel | M | Independent measured labels, grouped held-out sessions, image quality |
| P06 | Explainable fusion and abstain on conflict/unknown | Panel | M | Sensor-only vs image-only vs fusion; low-confidence no dispatch |
| P07 | Relative performance/health indication, missing data explicitly unknown | Panel | A | Baseline and uncertainty; no unvalidated lifespan claims |
| P08 | Condition trend/drift/early maintenance warning | Panel | A | Repeated actual longitudinal sessions; no predictive failure claim without validation |
| P09 | Lightweight classifier and optional verified ESP32 inference | Panel | A | Measured held-out performance; resource/parity tests; CPU placement based on results |
| P10 | Independent optical witness/close-up if fixed camera cannot see fine dust | Panel | S | Calibrate real geometry; no extra hardware by default |
| R01 | Single rail-less mobile robot targeting exact panel | Robot | M | Mobile geometry/traction and proof on dummy surface; wheeled supported-aisle proposed |
| R02 | Soft dry cleaning, bounded pass, motor current/obstruction or other validated stall detection | Robot | M | Panel manufacturer's surface suitability; no unsupported glass loading |
| R03 | Position validation / panel marker / docking landmarks | Robot | M | Correct target, lost-position safe policy; no GPS |
| R04 | Local emergency stop, edge/obstacle, movement/communication timeout, watchdog, restart lock | Robot | M | Independent veto, fail-safe bench tests |
| R05 | Battery/energy reserve and safe return/dock/charge handshake | Robot + Warehouse | M | Rated battery/charger match, physical interlock and charge confirmation |
| R06 | Adaptive job/route efficiency and selective cleaning | Robot + Warehouse | A | Compare scheduled/threshold/fusion policies; one job at a time |
| R07 | Energy and wear tracking, maintenance reminders | Robot | A | Measure power/time or valid bound; do not invent SOC/brush wear |
| R08 | Robot-mounted close-up camera | Robot + Panel | S | User explicitly deferred; only if core and benefit verified |
| W01 | Local OLED/buzzer/status lamps, local event cache | Warehouse | M | Existing OLED reported only; alert logic and offline behavior test |
| W02 | Local responsive web + installable mobile dashboard, shared UI/data | Warehouse | M | Status and history without internet, stale banners, mobile layout |
| W03 | Unique fault/event IDs, severity, ack vs clear, manual maintenance report | Warehouse | M | Fault dedup; immediate critical alarm, proposed 4+ active warning threshold pending final semantics |
| W04 | Single prioritized queue, job ID/expiry/ack, replay/duplicate guard, recovery verification | Warehouse | M | Idempotence, failed/unknown/manual; no infinite retries |
| W05 | Authenticated controls; manual/supervised/auto modes, cancel/physical stop | Warehouse | M | Unauthorized commands rejected; no bypass of safety |
| W06 | Before/after evidence views, raw measured data, audit and CSV/report exports | Warehouse | A | Reconstruct example event; no fabricated values |
| W07 | Measured energy benefit, estimated loss separately marked; cost/cleaning metrics | Warehouse | A | Log panel/robot/dock/controller energy consistently; report measurement gaps |
| W08 | Store-and-forward, bounded storage, offline/reconnect recovery, self-diagnostics | Warehouse | A | Power loss, lost links, stale, full storage; no duplicate missions |
| W09 | Maintenance prioritization, cross-panel anomaly trends, alert filtering | Warehouse | A | User-meaningful rules; test against false alarms |
| W10 | Authenticated remote sync/alerts, larger TFT if existing screen insufficient | Warehouse | S | Not essential for local demonstration; only after proven core |
| X01 | Hardware-independent replay, regression tests, versioned schemas, evidence provenance | All | M | Automated checks plus independent physical log |
| X02 | Matched experiment: fixed schedule, threshold, evidence-gated selective policy | All | A | Independent sessions; accuracy, false dispatch, latency, mission success, net energy |
| X03 | Secure config, least privilege, no secrets/real private data in Git | All | M | Check config and logging, local access policy |

## Deliberate exclusions
Permanently fixed rail robot (rejected), multi-robot fleet, GPS for tabletop, drone/hovering unless separately approved/feasible, rooftop operation, water/abrasive cleaning, automatic electrical repair, solar tracking, unneeded separate native mobile application/backend, cloud-dependent interlocks, expensive thermal/EL hardware without explicit justified scope, unvalidated live retraining, or an unsupported "world-first" claim. RGB cannot prove internal cracks/hotspots/wiring faults. Good AI does not substitute for data quality or independent interlocks.

## Why this is a strong project
Existing PV monitoring, visual detection, cleaning and docks are prior art. The differentiator to evaluate is the **closed-loop system with correct-panel evidence, conservative abstention, selective cleaning, recovery measurement and manual escalation**. Existing [literature analysis](../01_Research_Papers/RESEARCH_ANALYSIS.md) and [prior design study](DESIGN_FREEZE_RECOMMENDATION.md) are retained. Compare policies under the same conditions; do not report published results as ours.
