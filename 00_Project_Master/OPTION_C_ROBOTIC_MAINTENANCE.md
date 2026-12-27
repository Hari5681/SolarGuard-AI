# Option C — multi-panel PV diagnostics and selective robotic maintenance

Status: User selected Option C and requested multiple panels, automatic robotic cleaning for cleanable issues, and manual reporting of other issues. Detailed architecture, bill of materials, budget, panel ratings, and verification criteria remain proposed. This is not built or validated.

## Research context
- IEEE ICIRCA 2026 (DOI 10.1109/ICIRCA69024.2026.11570457): integrated robotic cleaning, fault detection and web dashboard; directly overlapping prior work.
- Ecoppia commercial solutions (https://www.ecoppia.com/solutions/): autonomous utility-scale robotic cleaning and analytics.
- Energies 2026, 19(23), 5698 (https://www.mdpi.com/1996-1073/19/23/5698): simulation-based condition-driven waterless cleaning, post-clean verification and maintenance escalation.
- Applied Energy 2020 (https://www.sciencedirect.com/science/article/pii/S0306261920301549): machine-learning detection of cleaning interventions.

No world-first claim. Proposed research contribution: experimentally compare selective per-panel cleaning against fixed-interval cleaning on a small, independently measured PV testbed; quantify avoided unnecessary passes, normalized recovery, net energy including robot usage, and correct manual escalations.

## Proposed prototype
- Prefer three matching small DC modules: two independently monitored test panels and one regularly maintained reference under comparable orientation/illumination (two modules minimum: one test and one reference). Use independent rated loads for experiments rather than an uncharacterized series array.
- Measure each test module voltage/current/temperature and a calibrated common illumination reference. Separate motor and logic power; log actuator energy separately. Existing OLED wiring remains unchanged.
- Proposed rail-guided carriage on a tabletop frame with a manufacturer-compatible soft cleaning element, independent end-stop switches, position feedback and emergency stop. Verify mechanical travel on a dummy surface before any panel contact; avoid rooftops, mains, abrasive or wet cleaning, damaged/hot panels, deliberate shorts/heating, and unsupported glass loads.
- Controller sends a panel-specific clean request only after persistent loss and independent soiling evidence under valid, stable measurements. Cleaning is inhibited if measurements conflict, a physical/electrical issue is suspected, the robot is unavailable or a safety interlock is open.
- Robot may execute one bounded pass and return to dock. Stop and report obstruction, timeout, end-stop/position failure. Verify recovery after brush shadow is removed and light, temperature and load are comparable. If post-clean recovery is inadequate or measurement quality poor, stop and request manual inspection; no unlimited automatic retries.
- Report panel ID, time/quality, normalized loss, reason code, action, verification evidence, available history and appropriate inspection request. Never claim a definite crack, hotspot location, or electrical fault from inadequate sensors.

## Research comparison and stage gates
1. Reuse existing single-panel sensing/diagnosis baseline and component evidence.
2. Add independently calibrated module channels, reference and synchronized records; compare panels only within valid conditions.
3. Build and bench-test carriage separately with dummy surface and independent safe-stop tests.
4. Integrate a state machine: observe, suspect, validate, clean-or-escalate, verify, recover/escalate. Start in supervised/manual approval mode; automatic operation only after interlock verification.
5. Compare fixed cleaning schedule, threshold-triggered cleaning, and evidence-gated selective cleaning on matched sessions. Report false cleaning triggers, manual escalation misses, post-clean normalized recovery, energy used per pass, net benefit over a declared period, response time and uncertainty. No fabricated data or borrowed accuracy.
6. Train/validate compact ML only after independent labeled physical sessions. Retain rule-based safety/actuator veto separate from any classifier. Test network outage.

## Open decisions
Number and rating of available panels, panel dimensions, matching reference availability, budget, prototype frame/materials, robot configuration, power/driver/limit switch ratings, temperature/optical sensor choices, actual board identity, guide approval and academic title. No purchasing or wiring decisions yet.
