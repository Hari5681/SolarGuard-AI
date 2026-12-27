# Architecture and algorithm
**Current three-unit diagrams:** [SYSTEM_FLOWCHARTS.md](../00_Project_Master/SYSTEM_FLOWCHARTS.md), [FINAL_FUNCTIONAL_SCOPE.md](../00_Project_Master/FINAL_FUNCTIONAL_SCOPE.md), [INTERFACE_CONTRACT.md](../00_Project_Master/INTERFACE_CONTRACT.md). The original one-panel diagram below is the bench-stage baseline rather than final system architecture.

## Initial monitoring architecture (historical)
```mermaid
flowchart LR
 PV[Isolated PV module] --> L[Known rated DC load]
 PV --> VI[Voltage/current interface]
 REF[Unshaded reference light] --> E[ESP32 acquisition]
 T[Panel surface temperature] --> E
 VI --> E
 E --> Q[Quality gate and time window]
 Q --> M[Healthy expected-power model]
 Q --> R[Actual P = V × I]
 M --> D[Residual + independent warning flags]
 R --> D
 D --> O[OLED / suitable buzzer driver]
 D --> C[Local CSV / serial logging]
 C -. optional .-> W[Wi-Fi gateway / dashboard]
 D -. validated optional ML .-> A[Compact classifier or abstain]
```
1. Read synchronized samples at proposed 1 Hz, validate finite ranges, timestamp, sensor presence, clipping, load state. Missing/invalid → sensor error; unknown load → unknown; inadequate illumination → low light, not fault.
2. Estimate expected power Pexp = f(light_ref, temp, load_id), fit only healthy records. For a genuine fixed resistive load, learn response rather than assuming linear STC scaling. Power Pact = V×I (measurement point defined).
3. Residual r = (Pexp−Pact)/Pexp only above calibrated floor. Do not divide by zero. Performance ratio is not lifetime health; display ratio as indicative under comparable conditions. Power loss = max(0,Pexp−Pact), energy loss ≈ sum(loss×dt)/3600 Wh with gaps excluded, not a guaranteed recovery.
4. Persist abnormal residual for N consecutive samples; clear with separate hysteresis threshold. Keep independent temperature and open-load candidates; only infer load disconnection if expected load connected and current near zero, voltage near known open-circuit behavior. Avoid confusing intentional load-off with fault. Return ambiguous or unknown instead of falsely distinguishing soiling, shade, degradation, sensor drift.
5. Optional ML on quality-valid windows, trained by session with measured labels. Compact shallow decision tree/logistic classifier; evaluate on laptop, export with fixed preprocessing, verify numerical parity and resource use. Rules still gate unsafe/missing inputs.
6. Local display/status and alert deduplication; network asynchronous, no blocking diagnosis; use authenticated transport for remote use, never embed secrets. Store session/sequence and explicit timestamp quality; show stale dashboard state on disconnect.
## Fault observability
| Condition | Evidence | Interpretation/limitation |
|---|---|---|
| Low light | low unshaded ref light | normal environmental state unless other independent error |
| Loss candidate | sustained high residual | check shade, dirt, load, wiring; not specific |
| Partial shading | known controlled shade label + loss | supervised only; overlap with soiling |
| Soiling candidate | persistent loss, clean reference, cleaning before/after | no proof from single LDR |
| Thermal concern | surface probe beyond measured/spec limit | does not localize hotspot |
| Load disconnected | intended load on, verified near-zero current and Voc-like voltage | not confirmed without load state |
| Sensor error | missing/out-of-range/inconsistent | investigate instruments, not panel fault |
| Mixed/unknown | multiple flags or unfamiliar signature | keep flags, abstain on cause |
## Future innovation
Trend monitoring with rolling normalized residual and repeatability across comparable days; call it maintenance warning, not failure prediction unless prospective lead-time measured. Two co-planar references (clean and exposed) may estimate soiling impact if matched/calibrated. Optional per-module IDs require per-module sensors. Thermal camera cost/complexity deferred. Never trigger real automated disconnect without rated hardware and qualified design/testing.
