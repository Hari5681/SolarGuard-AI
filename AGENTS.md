# SolarGuard AI — project working agreement

## Resume, don't restart
This repository is the shared engineering memory for the final-year ECE project.
Before changing anything, inspect the current Git branch and history, then read:
1. `PROJECT_STATUS.md` and `AI_HANDOVER.md`
2. `00_Project_Master/START_HERE.md`, `00_Project_Master/FINAL_FUNCTIONAL_SCOPE.md`, `00_Project_Master/ADVANCED_FEATURE_REGISTER.md`, `00_Project_Master/INTERFACE_CONTRACT.md` and `00_Project_Master/ROADMAP.md`
3. `09_Project_Updates/CHANGELOG.md`, the hardware pin map, and applicable tests.

Continue from the first genuinely unfinished gate. Reuse existing code and
confirmed decisions. Don't ask for known facts or repeat completed tests unless
a hardware, code, or calibration change warrants it. Record the reason for any
retest. Check for remote changes before editing; never force-push or silently
replace unreviewed user work.

## Engineering standard
- Write readable, modular code with meaningful names, small functions, and comments
  explaining *why* rather than restating syntax. Keep device and host logic separated.
- Prefer feasible, measurable improvements over feature lists or invented novelty.
  Review applicable literature before claiming originality. No world-first claim
  without defensible evidence.
- Maintain explicit evidence states: REPORTED, SOURCE, PROPOSED, UNKNOWN, HOST-TESTED,
  SYNTHETIC, MEASURED. Never promote compile success to a hardware pass.
- Keep the reported OLED mapping unchanged unless new evidence supports a correction.
  Confirm exact board and component ratings before changing wiring or connecting PV.
- Separate replay fixtures from physical datasets. No generated measurements,
  fake accuracy, artificial timestamps, or labels derived from the model's prediction.
- Run relevant reproducible checks; document failures, skipped checks, limitations,
  and the exact next step. No hardware compilation claims without an actual build.

## Public repository and project continuity
Only publish sanitized project source, original research notes and blank templates.
No credentials, private chat links, personal identifiers, copyrighted PDF copies,
or private raw evidence. Keep original papers and unsanitized logs outside Git;
publish actual measurement data only after review and permission.
Use GitHub as the source of truth for the public project; local ZIPs are snapshots.
At each meaningful change, update the affected record, status, handover and dated
changelog. Preserve raw logs and earlier test evidence; record corrections instead
of rewriting history. Never imply background synchronization across chats.

## Three workstreams and shared integration (v0.3)
Start by reading the matching 10_Workstreams/01_Panels, 02_Robot, or 03_Warehouse README and its hardware/software plan. Read shared interfaces and integration acceptance before cross-unit changes. Use canonical panel IDs SG-P01–SG-P03. Panel creates evidence; warehouse coordinates and owns jobs/faults; robot/charge safety has local veto. Never duplicate implementation across chats. A new chat explicitly retrieves latest Git content using the startup prompt; no guaranteed automatic cross-chat memory or synchronization. If working concurrently, use small scoped branches and reviewed merges; update shared interface, status and changelog coherently. Advanced features are planned, gated by evidence, and not implementation claims.
