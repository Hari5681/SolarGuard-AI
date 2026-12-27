# Phase 02 physical acceptance plan
Statuses below are not passes; no reported robot trial yet. Record operator/date, board/driver models, photo/video/log, observed result and evidence ID on actual trial.

| ID | Check | Status |
|---|---|---|
| R01 | Panel/floor geometry + COM, track, wheelbase | BLOCKED dimensions |
| R02 | Full 3-panel dummy witness-grid microfiber coverage incl corners | NOT TESTED |
| R03 | Pad lift/retract force, end-switch, no scratches | NOT TESTED |
| R04 | Motor individual direction, wheel-off-ground stall/current driver thermal limits | NOT TESTED |
| R05 | Encoder + line tracking, variable room light, no false target marker | NOT TESTED |
| R06 | MPU6050 tilt calibration, drift and vibration | NOT TESTED |
| R07 | NC physical E-stop cuts motor AND tool actuator movement independent of ESP32 | NOT TESTED |
| R08 | Bumper, obstruction and sensor disconnected -> safe stop | NOT TESTED |
| R09 | Link loss / stale command / reboot -> safe stop, no auto resume | NOT TESTED |
| R10 | Duplicate, wrong target, unconfirmed P01–P03 ID -> no cleaning | NOT TESTED |
| R11 | Battery low reserve: reject departure, fault and no unproved return | NOT TESTED |
| R12 | Repeated supervised dock approach with charging power disabled | NOT TESTED |
| R13 | Matched protected pack, charger and independent motor-charge interlock | NOT TESTED |
| R14 | Per-target cleaning, one bounded pass max, no other panel cleaned | NOT TESTED |

No charging trial until a safety review of actual pack/charger and physical interlocks. Never use an exposed energized dock or assume ESP32 alone is a safety cutoff.
