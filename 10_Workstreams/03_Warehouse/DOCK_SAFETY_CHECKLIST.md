# Warehouse G5 docking and charging safety gates

**Status:** Proposed checklist only. No battery, charger, contact, or interlock proof.

## Pre-design inputs
- Confirm four-wheel custom Phase 02 chassis envelope, turning radius, brush retraction height, loaded weight, minimum ground clearance and docking approach.
- Confirm pack chemistry, series cell count, capacity, rated/max charge voltage/current, protection/BMS, manufacturer-approved charger and connectors. Do not choose charger by nominal voltage alone.
- Confirm supply voltage, ground/earthing arrangement, polarity, fuse/current limiting, isolation strategy, cable routing and touch-safe contacts from actual specifications.

## Docking sequence
1. Robot requests dock with safe energy reserve; queue stops new cleaning jobs.
2. Robot retracts cleaning mechanism, approaches at validated low speed along an independently tested guide/marker.
3. Physical alignment feature + position/contact feedback jointly confirm dock; no charger activation on position guess alone.
4. Robot independently disables motor power and proves immobility; hardware charger enable is gated by physical charging interlock and pack/charger protections (software alone insufficient).
5. Verify connector polarity, contact integrity, charger and battery temperatures/voltage/current through suitable rated circuitry; enable only matched charge system.
6. Report `dock.status` and `robot.status` with explicit measured/unknown fields. Hub displays state; it does not override safety.
7. On undervoltage, overcurrent, polarity fault, uncertain contact, movement, communications fault, charger fault, overtemperature or E-stop, charging permission drops as required by validated independent protection. Disable motion before and throughout charge.
8. On departure, disable charger first, prove contacts de-energized or disconnected, verify disengagement, then independently authorize motion.

## Engineering validation (supervised, progressively)
- Mechanical mock-only dry docking; alignment tolerance and repeatability.
- Unpowered continuity/polarity test; no exposed conductors or accidental shorts.
- Power-limited dummy-load test by qualified supervisor; log source/charger ratings.
- Protected battery/charger manufacturer-approved charge test after documented review, with supervised stop/fault checks.
- Negative tests: partial/misaligned contacts, disconnected charger, stuck feedback, motion request during charging, loss of network, reboot, emergency stop. No deliberate battery abuse, shorting, overheating or bypassing protection.
- Log run ID, model/serial labels, charger and pack specs, tester, measurements, outcomes and photos outside public repository as appropriate.

**Gate must remain blocked until actual electrical and mechanical specifications are confirmed.**
