# Integration, verification and acceptance
Planning only. All thresholds/ranges are approved from actual ratings/calibration, baseline and safety review before evaluation; no fabricated measured results. Existing [test plan](../07_Testing_Results/TEST_PLAN.md) stays valid for initial bench work.

## Sequential gates (parallel preparation permitted)
| Gate | Deliverable | Exit condition |
|---|---|---|
| G0 | Exact component inventory, 3 matching panel nameplates/dimensions, supported geometry, budget, battery/charger design concept | Confirm domain and safety; no guessing/purchasing on unresolved ratings |
| G1 | Panel: one known load and calibrated V/I/T/light, then 3 independent channels | Independent meter/reference error documented; panel mapping verified; reported OLED not repeated without reason |
| G2 | Panel: synchronized replay + healthy baseline + fixed camera setup | Validated ROI/quality and environmental classification; held-out data plan; unsafe/no evidence → no dispatch |
| G3 | Robot: dummy-surface chassis, local stop, navigation and brushing fixture | Correct target on supported path; fault/stop tests pass under supervision before real panels |
| G4 | Warehouse: local hub, fault registry, UI, OLED/buzzer, mock jobs | Simulated messages render, dedup and alert tests; internet vs local link outage tested |
| G5 | Joint robot/warehouse: rated charger and dock proof | Independent motion/charge interlock, correct docking feedback and low-battery behavior; safe local reset |
| G6 | Joint: supervised closed-loop panel event → clean → dock → verify or manual ticket | Exact panel, no duplicate dispatch, event trace reconstructable; actual measured recovery only under comparable conditions |
| G7 | Independent failure tests; bounded automatic operation | No automatic job for ambiguity; stop/inhibit in safety scenarios; user/guide approve unsupervised scope only after verified gates |
| G8 | Advanced features and research evaluation | Actual measurements vs prior baseline, reproducible results, documented limitations; stretch only if benefit and time |
| G9 | Report, demo, viva, handover | Guide-approved title, diagrams and evidence-backed metrics; no claimed industrial certification or world-first |

## Failure and functional test matrix
| Case | Expected response |
|---|---|
| Normal panels, comparable calibrated illumination | Log normal within model domain; no robot |
| Cloud/low light and normal expected loss | Defer/low light, no false dispatch |
| Removable visible soiling, persistent normalized loss | Valid camera + sensor + safety check → unique supervised job initially |
| Shadow or visible damage, unknown internal/electrical cause | Manual inspection, inhibit inappropriate cleaning |
| Glare, camera missing, wrong ROI, contradictory evidence | Unknown; no auto dispatch |
| Sensor stale, invalid, disconnected, load mismatch, out-of-domain | Unknown/error; no auto dispatch |
| Multiple panel requests/repeated events | Deduplicate, queue, exact IDs, no simultaneous conflicting job |
| Wrong target or lost position | Local stop; reconcile and manual help |
| Obstacle, emergency stop, timeout, stall | Local safe stop; record critical event; no automatic restart |
| Low reserve / failed dock / charge mismatch | Prevent new work; execute only verified safe-return policy or stop; charge disabled if unsafe |
| Duplicate/delayed/expired job, hub/robot reboot | No second execution; reconcile state; fresh authorization after safety reset |
| Internet lost vs local Wi-Fi/link lost | Local operation without WAN; no fresh peer data → stale display/stop/alert safeguards |
| More than 3 unique active warnings (proposed default) | Audible warning; each occurrence deduped; 1 critical event independently immediate |
| Ack/mute | Alert may mute; unresolved remains visible; critical interlock remains |
| Recovery under non-comparable light/load | Unknown; re-evaluate safely or manual ticket |
| Measured no improvement after allowed clean | Stop retries; unresolved manual ticket |
| Power loss/full event storage | Safe outputs; stale/unknown; bounded storage and explicit missing records |

Test only safe, low-voltage conditions under appropriate supervision; do not deliberately short/overheat panels, damage them or test unsupported glass/roof motion. Electrical/charger hardware design requires actual ratings and suitable protection.

## Evaluation protocol
1. Preserve source data privately; export reviewed sanitized summaries and blank templates. Label independently of model; split by event/session/condition, not sequential frames. Keep calibration, training, threshold tuning and final independent test sets separated. Use identical labeled sessions for sensor-only, image-only and fusion; report class precision/recall/F1, false dispatches, missed faults, abstention/coverage, latency and sample count/uncertainty.
2. Compare time-scheduled cleaning, persistent-power threshold cleaning and evidence-gated selective policy on matched sessions or clearly marked replay. For actual trials maintain one clean reference, randomly rotate experimental roles when suitable, same loads and geometry, compare valid paired intervals after robot shadow clears. Use per-panel P=V×I and normalized residual only in validated domain. Report recovery and uncertainty, not guaranteed efficiency.
3. Track mission correct-panel, completion, stop and docking successes/attempts, response time, repeated warnings, link recovery. Do not hide failures or incomplete tests.
4. Track energy using actual valid P×dt in Wh with gaps explicitly excluded; robot/dock energy separately measured with non-overlapping accounting boundary. Recovered energy over declared interval minus extra system/robot energy, not just instantaneous power difference. Cost benefit only with defined assumptions and measured inputs. 
5. Record firmware/model/config versions, run ID, test conditions, reference meter calibration and actual result. Acceptance targets selected and written before held-out trials. Existing 29 host C++ synthetic checks + 5 Python baseline tests are retained as baseline, not newly rerun or hardware/field performance.

## Completion criterion
A feature is done only when its code/docs, relevant test and evidence are recorded; if hardware is unavailable, label it simulated/blocked rather than passed. Confirm cross-unit interface changes in all workstreams and append to changelog. Integration lead is the current project owner; no separate persistent agent or automatic synchronization assumed.
