# SolarGuard AI | Final-year ECE project
**Public planning baseline v0.3 — 2026-12-27 (IST).** No new physical build or trained model in this revision.

Three independently monitored PV panels, fixed-camera verification, one mobile robot for evidence-gated selective surface cleaning, and a local smart warehouse/dock with alerts, web/mobile dashboard and post-clean verification. Non-cleanable and uncertain problems are reported for manual maintenance. Academic title pending guide approval: **SolarGuard AI: Intelligent Photovoltaic Monitoring, Visual Fault Verification and Autonomous Selective Cleaning** (proposed target title; qualify AI/automation until demonstrated).

## Start here
1. [Execution hub and new-chat prompts](00_Project_Master/START_HERE.md) — three chats, one repository.
2. [Status](PROJECT_STATUS.md), [AI handover](AI_HANDOVER.md), [working agreement](AGENTS.md).
3. [Functional scope](00_Project_Master/FINAL_FUNCTIONAL_SCOPE.md), [advanced feature register](00_Project_Master/ADVANCED_FEATURE_REGISTER.md), [system flowcharts](00_Project_Master/SYSTEM_FLOWCHARTS.md), [interface contract](00_Project_Master/INTERFACE_CONTRACT.md).
4. [Roadmap](00_Project_Master/ROADMAP.md) and [integration/acceptance](00_Project_Master/INTEGRATION_AND_ACCEPTANCE.md).
5. [Panel workstream](10_Workstreams/01_Panels/README.md) / [robot workstream](10_Workstreams/02_Robot/README.md) / [warehouse workstream](10_Workstreams/03_Warehouse/README.md), each with individual hardware and software plans.
6. [Research analysis](01_Research_Papers/RESEARCH_ANALYSIS.md) and [change log](09_Project_Updates/CHANGELOG.md).

## Code, hardware and evidence
- [02_Hardware](02_Hardware): inventory, pin map, safe bench/calibration guides, [proposed BOM and budget](02_Hardware/COMPONENT_SELECTION_AND_BUDGET.md), [CSV BOM](02_Hardware/PROPOSED_BOM.csv).
- [03_ESP32_Firmware](03_ESP32_Firmware): existing OLED starter, component tests, synthetic diagnostic engine and host tests. Do not duplicate.
- [04_AI_Machine_Learning](04_AI_Machine_Learning): healthy reference/model starter; no trained measured model yet.
- [05_Datasets](05_Datasets): schema, blank templates; no real measurements supplied.
- [06_IoT_Dashboard](06_IoT_Dashboard): existing offline CSV viewer; not live telemetry.
- [07_Testing_Results](07_Testing_Results): test plan, baseline host evidence, blank results.
- [08_Documentation](08_Documentation): initial architecture, abstract/viva and related documentation.
- [09_Project_Updates](09_Project_Updates): technical history and append-only adjustments.
- [10_Workstreams](10_Workstreams): three unit-specific continuity records, hardware/software plans.

Only the six-pin SPI OLED mapping is user-reported working; actual board and components pending. Earlier 29 host C++ synthetic checks and 5 Python baseline tests are evidence for starter logic only. No physical robot, integrated three-panel system or trained model claimed.

## Git and Windows
Clone or use a single current local checkout. If using the existing non-destructive Windows setup script, review it first; open PowerShell in the project folder.
```powershell
powershell -NoProfile -File .\Setup_Project.ps1
powershell -NoProfile -File .\Setup_Project.ps1 -Action Verify
```
Avoid overwriting active work with ZIPs. Never put secrets, raw private records or original copyrighted papers in the public repo. Check branch head/diff before changes; use reviewed scoped branches for simultaneous code work. Existing host test commands in [firmware README](03_ESP32_Firmware/README.md). 

## Evidence labels
REPORTED = user described a test; not independently repeated. SOURCE = documented publication. PROPOSED = design choice not validated. UNKNOWN = missing evidence. HOST-TESTED = code test, not PV performance. SYNTHETIC = artificial example. MEASURED = saved raw observations and test IDs.
