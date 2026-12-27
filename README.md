# SolarGuard AI | Final-year ECE project
**Public repository baseline v0.2 — 2026-12-27 (IST).**

Proposed academic title: **Environment-Aware Edge-Based Photovoltaic Fault Diagnosis and Performance Monitoring Using ESP32**. Guide approval is pending.

A low-voltage photovoltaic monitoring and fault-diagnosis demonstrator, designed to distinguish environmental variation from abnormal performance using calibrated measurements, explainable local decisions and optional trained edge classification.

## Start here
1. Read [PROJECT_STATUS.md](PROJECT_STATUS.md), [AI_HANDOVER.md](AI_HANDOVER.md) and [AGENTS.md](AGENTS.md) to resume from the last completed stage.
2. Read [Master specification](00_Project_Master/PROJECT_MASTER.md) and [research analysis](01_Research_Papers/RESEARCH_ANALYSIS.md).
3. Identify exact hardware using [inventory](02_Hardware/hardware_inventory.csv) and [pin map](02_Hardware/pin_map.csv). Only the six-pin OLED wiring is reported working by the user.
4. Follow [hardware bring-up](02_Hardware/BENCH_GUIDE.md); do not connect an unidentified PV panel or speaker directly to GPIO.
5. Use the [host test command](03_ESP32_Firmware/README.md) for code changes. The OLED already worked by user report; preserve this result. Retest only when needed for new evidence or a hardware/software change. The diagnostic demo is synthetic, not a live sensor sketch.
6. Collect actual data, calibrate, compare methods, and maintain the test and update logs.

## Layout
- 00_Project_Master: requirements, decisions, roadmap, handover protocol
- 01_Research_Papers: source provenance and research comparison; original PDFs retained privately
- 02_Hardware: inventory, reported wiring, proposed allocation, safe bring-up
- 03_ESP32_Firmware: OLED starter, rule engine and synthetic demo
- 04_AI_Machine_Learning: analysis and optional real-data training starter
- 05_Datasets: schema, blank template; no real datasets supplied
- 06_IoT_Dashboard: offline CSV viewer prototype; not live IoT
- 07_Testing_Results: experiment plan and empty result records
- 08_Documentation: architecture, abstract, guide explanation, viva
- 09_Project_Updates: sanitized technical history and append-only updates
- AGENTS.md, PROJECT_STATUS.md and AI_HANDOVER.md: continuity and engineering standards
- Setup_Project.ps1: non-destructive Windows maintenance

## GitHub and Windows
Clone or download the public repo (or extract a private ZIP snapshot). Open PowerShell in the project folder. Run:
```powershell
powershell -NoProfile -File .\Setup_Project.ps1
powershell -NoProfile -File .\Setup_Project.ps1 -Action Verify
```
If execution policy blocks a trusted local script, inspect the file and use a process-scoped execution policy only if you choose. No admin access or software installation is needed. The script can also extract the package to a new destination (see its help/comments). Keep one working folder and use Git history for updates; review the diff and commit intentional changes. Never overwrite a working tree with a newer ZIP. The public repository excludes original PDFs, private chat links and raw logs.

## Evidence labels
REPORTED = user described a test; not independently repeated. SOURCE = documented in a supplied publication. PROPOSED = design choice not yet validated. UNKNOWN = missing evidence. HOST-TESTED = deterministic code test, not PV performance. SYNTHETIC = artificial example. MEASURED = only after saving raw observations and test identifiers.
