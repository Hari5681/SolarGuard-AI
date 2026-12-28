# SolarGuard AI — Phase 02 Autonomous Cleaning Robot
**Decision confirmed 2026-12-27:** custom independent four-wheel wheeled chassis, no RC car, no fixed rails. This supersedes historic RC Rock X evaluation and the old 2WD BOM, which remain as historical planning records only. **Design chosen; hardware not assembled or validated.**

Robot owns: floor navigation to SG-P01/P02/P03; local physical stop; inertial/line/obstacle/marker feedback; retractable microfiber cleaning; power reserve and safe docking movement. Phase 01 owns panel faults and fixed-camera evidence. Phase 03 warehouse owns job authorization, records and dock charging. The physical robot independently vetoes unsafe movement.

Documents: [mechanical/coverage](MECHANICAL_DESIGN.md), [custom BOM and preliminary wiring](HARDWARE.md), [software gates](SOFTWARE.md), [test plan](TEST_PLAN.md), [shared interface](../../00_Project_Master/INTERFACE_CONTRACT.md). No repeated OLED work or RC retrofit testing.

**Next unfinished gate G0:** record each PV panel's active W/L, mounting angle, frame and near/far reach, floor/aisle path and clearance, plus owned motor/MPU6050/controller labels. Prove full brush reach and COM stability before selecting geared motors, H-bridges, actuator, pack and charger. No robot hardware trial/compile result currently verified.
