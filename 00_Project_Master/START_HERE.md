# SolarGuard AI — execution hub (v0.3)
**Updated 2026-12-27 IST | Functional direction approved; implementation gates remain open.**

## Working model: three chats, one repository
SolarGuard AI is a three-panel, evidence-gated PV monitoring and targeted robotic maintenance prototype. One independent mobile cleaning robot returns to the warehouse/control and charging station. Non-cleanable/uncertain issues create manual tickets. Fixed camera AI is core; robot-mounted camera is stretch. Local display and one shared responsive web/mobile app are core. The user asked to retain all advanced features as planned work, not mark them implemented.

Read these in order at the start of every new session:
1. [AGENTS.md](../AGENTS.md), [PROJECT_STATUS.md](../PROJECT_STATUS.md), [AI_HANDOVER.md](../AI_HANDOVER.md)
2. [Final functional scope](FINAL_FUNCTIONAL_SCOPE.md), [feature register](ADVANCED_FEATURE_REGISTER.md), [execution roadmap](ROADMAP.md)
3. [Architecture and flowcharts](SYSTEM_FLOWCHARTS.md), [shared interfaces](INTERFACE_CONTRACT.md), [integration/verification](INTEGRATION_AND_ACCEPTANCE.md)
4. Your unit's workstream below; latest [changelog](../09_Project_Updates/CHANGELOG.md), existing code and tests.

| Chat name | Workstream | Responsible for |
|---|---|---|
| SolarGuard 01 — Panel Intelligence | [Panel](../10_Workstreams/01_Panels/README.md) | Measurement, calibration, fixed camera, model/fusion, evidence |
| SolarGuard 02 — Autonomous Robot | [Robot](../10_Workstreams/02_Robot/README.md) | Mobility & cleaning, safety, navigation, robot-side docking |
| SolarGuard 03 — Smart Warehouse | [Warehouse](../10_Workstreams/03_Warehouse/README.md) | Dock station, hub, alerts, job coordinator, display and web/mobile |
| Shared | [Interfaces](INTERFACE_CONTRACT.md), [Integration](INTEGRATION_AND_ACCEPTANCE.md) | Versioned messages, assumptions, integration and final verification |

Each unit owns a hardware and software plan, not separate disconnected chats. A single central contract prevents duplicate code. Preserve current folders and starter source; workstream documents reference them. When there is validated new code, place it by ownership in the existing relevant code folder or the appropriate unit folder, and link it rather than copying files.

## Resume protocol
- Open the repository and check actual branch head; don't assume a previous chat's local state. Read status, latest changes, workstream and relevant test logs. Keep hardware status explicit.
- Select first incomplete task not blocked by missing information. Ask only questions affecting its test. No repeat of reported OLED bring-up unless board/wiring/software changes or reproducibility needs new evidence.
- Work in a small scoped branch if concurrent implementation (suggested names feature/panels-*, feature/robot-*, feature/warehouse-*); never force-push. Merge with review; check base branch before updating shared files. One authoritative main branch and one versioned interface.
- Conclude with files changed, result, what remains, verified evidence reference, dependencies, next action. Update unit status, project status, handover and append-only changelog. Do not put private logs, secrets or unpublished sensitive data in public Git. Do not claim synthetic tests as measurements.

## Startup prompts
Copy the matching prompt into a **new chat in the same final-year project**.
- Panel: "Continue SolarGuard AI — Panel Intelligence from https://github.com/Hari5681/SolarGuard-AI. Read main's AGENTS.md, PROJECT_STATUS.md, AI_HANDOVER.md, 00_Project_Master/START_HERE.md and 10_Workstreams/01_Panels/README.md plus linked hardware/software and interface. Resume first incomplete task; do not repeat completed work; log evidence and update the repo."
- Robot: "Continue SolarGuard AI — Autonomous Robot from https://github.com/Hari5681/SolarGuard-AI. Read main's AGENTS.md, PROJECT_STATUS.md, AI_HANDOVER.md, 00_Project_Master/START_HERE.md and 10_Workstreams/02_Robot/README.md plus linked hardware/software and interface. Resume first incomplete task; do not repeat completed work; log evidence and update the repo."
- Warehouse: "Continue SolarGuard AI — Smart Warehouse from https://github.com/Hari5681/SolarGuard-AI. Read main's AGENTS.md, PROJECT_STATUS.md, AI_HANDOVER.md, 00_Project_Master/START_HERE.md and 10_Workstreams/03_Warehouse/README.md plus linked hardware/software and interface. Resume first incomplete task; do not repeat completed work; log evidence and update the repo."

Git is the durable source of truth; a new chat must read it explicitly. Automatic cross-chat synchronization or creation of new chats is not established. If GitHub access is unavailable, supply the latest relevant files or repo snapshot.

## First gate
Photograph/identify the exact ESP32 and remaining parts; obtain actual specifications and dimensions of all 3 PV panels, available budget, panel mounting geometry, intended mobility, and battery/charger requirements before wiring/purchasing. In parallel, plan test fixtures, typed interface, replay and local dashboard without touching hazardous hardware. Current reported working OLED mapping is recorded. Previous 29 C++ synthetic checks and 5 Python baseline tests remain existing evidence only.

## Procurement reference
Before purchasing, check [component selection and price planning](../02_Hardware/COMPONENT_SELECTION_AND_BUDGET.md) and [CSV BOM](../02_Hardware/PROPOSED_BOM.csv); proposed values and gated parts only, no purchase approval. Confirm existing panel labels/dimensions, budget, available parts and robot geometry, then finalize actual items. Do not repeat reported OLED test or buy duplicates.
