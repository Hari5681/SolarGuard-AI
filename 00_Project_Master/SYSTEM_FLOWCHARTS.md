# SolarGuard AI — system flowcharts (proposed architecture)
These Mermaid diagrams render on GitHub. They describe control logic, not implemented or proven hardware. See [shared contract](INTERFACE_CONTRACT.md) for IDs, message rules and safety ownership.

## 1. Whole system
```mermaid
flowchart LR
  subgraph P["01 — Panel intelligence"]
    P1["SG-P01 V/I/T"]
    P2["SG-P02 V/I/T"]
    P3["SG-P03 V/I/T"]
    L["Reference light + load state"]
    C["Fixed RGB camera"]
    D["Quality, baseline and fusion"]
    P1 --> D
    P2 --> D
    P3 --> D
    L --> D
    C --> D
  end
  subgraph W["03 — Smart warehouse"]
    H["Local hub and unique fault registry"]
    Q["Job queue and recovery coordinator"]
    U["Web/mobile + OLED + buzzer"]
    K["Dock status / charger"]
    H --> Q
    H --> U
    K --> H
  end
  subgraph R["02 — Autonomous robot"]
    V["Independent safety veto"]
    N["Navigation + panel identity"]
    B["Soft dry cleaning"]
    S["Robot status / return"]
    V --> N
    N --> B
    B --> S
  end
  D -->|"Evidence event"| H
  Q -->|"Authorized job"| V
  S -->|"Ack, outcome, telemetry"| H
  S -->|"Dock handshake"| K
  Q -->|"Fresh post-clean observation"| D
  D -->|"Recovery evidence"| H
```

## 2. Detection, AI and uncertainty
```mermaid
flowchart TD
  A["Acquire V/I/T/light/load/time"] --> B{"Quality and calibration valid?"}
  B -->|No| U["Unknown or sensor alert; no dispatch"]
  B -->|Yes| C{"Enough light and stable comparison?"}
  C -->|No| L["Environmental state / defer"]
  C -->|Yes| D["Expected power minus actual power"]
  D --> E{"Persistent abnormal loss?"}
  E -->|No| H["Healthy within model limits / log"]
  E -->|Yes| F["Fresh fixed-camera capture of identified panel"]
  F --> G{"Correct ROI and usable image?"}
  G -->|No| U
  G -->|Yes| I["Classify visible cue + quality + model version"]
  I --> J{"Valid soiling evidence and no conflicting warning?"}
  J -->|No| M["Manual inspection ticket or defer"]
  J -->|Yes| K["Cleanable candidate; send evidence to hub"]
  A --> T{"Independent safety/thermal concern?"}
  T -->|Yes| X["Critical issue; inhibit cleaning"]
```
RGB can indicate visible surface conditions, not internal electrical faults or hotspot locations; image/model confidence alone cannot authorize movement.

## 3. Job scheduler
```mermaid
flowchart TD
  A["Receive panel event"] --> B{"New unique valid unresolved fault?"}
  B -->|No| C["Update existing event; no duplicate"]
  B -->|Yes| D{"Cleanable; fresh evidence; auto allowed?"}
  D -->|No| M["Manual ticket / hold"]
  D -->|Yes| E["Queue by severity, validity, benefit and reserve"]
  E --> F{"Robot available and job preflight valid?"}
  F -->|No| G{"Evidence still valid before expiry?"}
  G -->|Yes| E
  G -->|No| M
  F -->|Yes| H["Send unique job with target and expiry"]
  H --> I{"Robot acknowledges exact job?"}
  I -->|No| J["Reconcile; never issue duplicate execution"]
  I -->|Yes| K["Track active job"]
  K --> L{"Result received?"}
  L -->|Failed or unknown| M
  L -->|Completed| N["Request comparable post-clean observation"]
  N --> O{"Valid measured recovery?"}
  O -->|Yes| P["Resolve and record evidence"]
  O -->|No| M
```

## 4. Robot local state machine
```mermaid
stateDiagram-v2
  [*] --> SafeIdle
  SafeIdle --> Preflight: valid fresh job
  Preflight --> Navigate: interlocks and reserve pass
  Preflight --> SafeStop: invalid or unsafe
  Navigate --> ConfirmTarget: arrival
  ConfirmTarget --> Clean: identity and local checks pass
  ConfirmTarget --> SafeStop: wrong or unknown target
  Clean --> Return: bounded pass complete
  Return --> DockConfirm: dock approach
  DockConfirm --> Charging: physical confirmation and charge interlock
  Charging --> SafeIdle: charge ended and ready
  Navigate --> SafeStop: obstruction or link loss or timeout
  Clean --> SafeStop: emergency or position lost
  Return --> SafeStop: unsafe path or insufficient reserve
  DockConfirm --> SafeStop: docking failed
  Charging --> SafeStop: charging anomaly
  SafeStop --> SafeIdle: fault handled and explicit safe reset
```
No motor command while charge path enabled. An unsafe state never transitions directly back to cleaning; on power cycle reconcile old job IDs.

## 5. Warehouse and alarm handling
```mermaid
flowchart TD
  A["Local telemetry and events"] --> B["Validate schema, IDs, age, dedup"]
  B --> C["Update registry and event history"]
  C --> D{"Any critical active fault?"}
  D -->|Yes| E["Immediate buzzer and inhibit unsafe jobs"]
  D -->|No| F{"More than configured count of unique warnings?"}
  F -->|Yes| G["Warning buzzer pattern"]
  F -->|No| H["Normal or warning display"]
  E --> U["OLED and local web/mobile"]
  G --> U
  H --> U
  U --> J["Acknowledge / mute per policy"]
  J --> K["Keep event unresolved until evidence clears"]
  K --> C
  B --> S["Mark missing data stale / unknown"]
  S --> U
```

## 6. Hardware/software integration and offline operation
```mermaid
flowchart LR
  A["Unit hardware tests"] --> B["Calibrated device interface"]
  C["Shared typed contract + replay"] --> D["Software unit tests"]
  B --> E["Hardware-in-loop per unit"]
  D --> E
  E --> F["Local network with three units"]
  F --> G["Supervised end-to-end job"]
  G --> H["Independent safety / outage validation"]
  H --> I["Bounded automatic mode"]
  I --> J["Held-out comparative experiment"]
  F --> K["WAN unavailable: local control/display still works"]
  K --> H
```
A local Wi-Fi outage is distinct from internet outage: stale peer data, no new automatic jobs; robot local safe stop and station alert remain independent. Final network transport choice and pin mapping await implementation gates.
