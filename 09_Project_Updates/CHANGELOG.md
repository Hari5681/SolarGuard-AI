# Append-only project updates
## 2026-12-27 | v0.1 | repository initialization
- Reviewed both shared conversations in browser and five PDFs (four unique, one duplicate).
- Adopted provisional name SolarGuard AI and environment-aware fault-diagnosis scope.
- Preserved user-reported OLED wiring; other pins speculative pending board confirmation.
- Documented limitations of existing research and proposed staged evaluation.
- Added starter code, synthetic demo, blank dataset and results templates, and Windows maintenance script.
- No real measurement, firmware upload or performance benchmark claimed.

## 2026-12-27 | v0.2 | GitHub public baseline and project continuity
- Reused the existing v0.1 archive as the baseline; retained the photovoltaic diagnosis scope and proposed research-aligned title, pending guide approval.
- Added AGENTS.md and PROJECT_STATUS.md, consolidated portable AI handover and resume instructions, and documented status gates.
- Preserved reported OLED mapping and marked all unverified pin allocations appropriately; do not repeat completed bring-up without a reason.
- Improved diagnostic state code and numeric guards while preserving its interface.
- Added measured-only healthy-reference fitting scaffold with explicit held-out runs, bounded prediction, error and coverage reporting.
- Host verification: 29 C++ checks and five Python unit tests passed. Both scripts reject empty data. No Arduino build, training on real samples, or new hardware test.
- Public publication excludes the four original PDFs and private chat links; technical summaries and blank records retained. The original private ZIP remains unchanged.
- Next gate: identify board, LDR and buzzer, PV/reference/load and amplifier/speaker ratings; capture tests of unverified hardware.

## Option C design discussion — proposed extension
- User selected multiple panels, robotic cleaning for cleanable problems and manual reporting for other problems.
- Located closely related published research including ICIRCA 2026 and condition-based robotic cleaning simulation; no world-first claim.
- Recorded selective cleaning, post-action verification, bounded and independently interlocked actuation, energy benefit and escalation experiments as proposed architecture; panel count, budget and parts remain open.
- No code or hardware changes; prior OLED and host tests preserved.

## Three-panel / home-dock refinement
- User confirmed three panels, automatic selected-panel travel, cleaning, return to home and recharge.
- Recorded proposed shared rail carriage, tool lift, positioning, separate robot safety/charging control and recovery verification. Added prior-art references for automatic docking/charging.
- No new physical verification, code or hardware purchase. Panel dimensions/ratings, budget, actuators and approved charging system pending.

## Three-unit control station design discussion
- User confirmed distinct solar monitoring unit, autonomous cleaning robot and smart warehouse with complete display/dashboard, health, charging and buzzer.
- Recorded recommended node responsibilities, local telemetry/job IDs, stale-data handling, dashboard views, control modes and severity/deduplicated alarm policy. Multiple-warning default candidate >3 distinct unresolved warnings, pending confirmation; critical alert never waits for a count.
- No physical or software implementation changes; previous tests preserved. Budget, board/PV ratings, displays and charger remain pending.

## Consolidated design review / functional freeze recommendation
- User confirmed existing display; use local dashboard first, optional TFT deferred.
- Reviewed closely overlapping advanced technology and documented explicit keep/defer/remove decisions, three-node functions, independent soiling witness candidate, evidence and safety gates, energy accounting, validation baselines and component prerequisites.
- No new code, hardware verification or purchasing; ratings, model selection, budget and guide approval pending.

## Multimodal inspection and mobility revision
- User requested numbered panels and sensor-triggered camera AI verification before maintenance, and rejected a permanently fixed robot (exact mobile/floatable design pending clarification).
- Added camera placement and per-panel ID/ROI mapping, image quality gates, sensor/vision fusion with unknown/manual escalation, before/after verification, dashboard evidence fields and matched sensor-only/vision-only/fusion experiments. Prior art documents visual and electrical validation already exists.
- Preserved all prior completed evidence and independent safety veto. No new hardware, image model, mobility or test results.

## Confirmed app / display / fixed-camera priority
- User confirmed app/dashboard and offline physical display, fixed camera first; robot-mounted camera optional if time remains.
- Proposed shared responsive local web/installable mobile UI to avoid duplicate engineering, explicit offline/stale data and authenticated commands. Existing OLED preserved; no additional TFT required now. No hardware or code changes.

## Consolidated functional scope and build gates
- Recorded current must-have, recommended, optional and excluded features for the three-unit system in `00_Project_Master/FINAL_FUNCTIONAL_SCOPE.md`.
- Proposed supported-aisle wheeled mobility, safe fault routing, uncertainty gate, unique fault count, bounded cleaning and comparable recovery measurement; pending mechanical design and numerical thresholds.
- Recorded independent labeled sensor-only/image-only/fusion comparisons and mission/dock/safety verification. No new test results or implementation; prior evidence retained.

## 2026-12-27 | v0.3 | Three-workstream execution plan
- User requested retain advanced features, improve flowcharts, separate three dedicated chats and hardware/software work for each. Added execution hub/prompts, priority register, six Mermaid flows, shared protocol proposal, integration acceptance matrix and nine workstream docs. Main remains canonical.
- Clarified old one-panel scope is initial calibrated bench milestone, not final architecture; linked current three-unit scope. Proposed expanded academic title pending guide/evidence. Canonical SG-P01–SG-P03 IDs.
- All advanced features are planned and appropriately gated; mobility, ratings, battery/charge design, budget, component choices and thresholds still open. Prior evidence unchanged; no new implementation, hardware tests, firmware uploads, trained model, or measured accuracy. Next G0, then one calibrated monitoring channel; simulated software work can begin in parallel.

## 2026-12-27 | Reference hardware purchasing plan
- Added 30-line costed conditional BOM and component selection/compatibility rationale with observed Indian vendor examples and data-sheet sources, three workstream links and handover. Recommended 6 V ~2–3 W reference panels only if not already owned; three independently managed ESP32 nodes and local laptop vision; passive compliant cleaning head on supported rail-less wheeled chassis proposed, not confirmed. Full estimate ₹11,095–₹18,840, no purchases or test results. Proceed through panel/motor/battery and dock gates after actual hardware identity, dimensions, budget and mobility confirmed. Retain prior evidence unchanged.

## RC car inventory update
- User reported owning an RC car. Added conditional reuse candidate and temporarily hold robot drivetrain/power purchase recommendations pending identification and compatibility. No purchase or test and no change to functional scope; the existing costed new-build BOM is a fallback, not a final budget.

## RC Rock X model reference
- Linked user-provided reference to Funskool Veva RC Rock X (9439200) candidate; manufacturer listing identifies nominal dimensions and included remote/cable. Internal drivetrain, power ratings, turning radius and payload remain unknown. No physical test or final purchase decision; continue conditional reuse assessment.

## 2026-12-27 | Chief architect five-unit audit
- Audited latest repository baseline and visible five-unit discussion context. Recorded additive unified architecture review in `00_Project_Master/ARCHITECT_AUDIT_2026-12-27.md`.
- Reconciled proposed custom four-wheel chassis as newest user design intent against historical RC-car reuse candidate (candidate retained, not final purchase).
- Preserved existing 29 C++ synthetic and five Python test records and reported OLED mapping. No new physical measurements, firmware upload, robot test, trained image AI or integrated live application demonstrated.
- Kept G0-G9 gates, `INTERFACE_CONTRACT.md` v0.1 and existing ownership boundaries; recorded priority procurement and charger interlock blockers.
- External 2025-26 cleaning/fusion literature reinforces no unsupported novelty claims. Next: confirm physical inventory/geometry, prepare one calibrated channel and independent simulated hub tests.
