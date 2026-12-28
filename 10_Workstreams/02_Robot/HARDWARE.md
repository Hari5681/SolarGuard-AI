# Phase 02 custom 4-wheel BOM gate (not purchase-approved)
**Selected architecture:** separate custom four-wheel rigid chassis, supported floor travel, no RC car, no permanently fixed rails. All exact part ratings and purchase counts subject to geometry and inventory review. Do not overwrite the historical 2WD reference BOM silently.

| Candidate | Qty | Selection / compatibility gate |
|---|---:|---|
| Custom chassis, plate, motor mounts, screws | 1 set | Dimensions and payload from site survey |
| Tires, matching wheels and hubs | 4 | Grip, diameter, shaft attachment, scrub clearance |
| Brushed geared motors with encoders | 4 preferred | All stall/nominal current, torque, RPM, output shaft and wheel geometry known |
| Dual-channel H-bridge motor drivers | 2 if 4 independently controlled motors | Each channel must support motor **stall** and operating current, supply and heat |
| Robot ESP32 | 1 allocated | Existing available board may belong to Phase 01/03; verify actual model |
| MPU6050 | 1 owned per user | Reuse; verify I2C breakout logic and module supply |
| 3+ reflective floor sensors | 1 assembly | Logic-level compatible and tested under site illumination |
| Distinct floor panel-ID markers/sensing | 3+ | Physical identity check independent of marker counting |
| Front distance obstacle sensor | 1 candidate | ToF/ultrasonic per surface/light range; bumper independently |
| Bumper switches | at least 2 | Fail-safe local stop feedback |
| Retractable replaceable microfiber head, mounts and lift | 1 assembly | Effective complete coverage and pad force/range measured first |
| Upper and lower actuator end-switches | 2 | Travel limit confirmation; do not rely only on servo angles |
| NC latching emergency stop and correctly rated fuse/power cutoff | 1 set | Physically disables motor and cleaning-actuator energy |
| Protected pack + manufacturer-matched charging device | 1 set | Select after measured mission energy/current, pack protections, dock review |
| Matched DC regulators, divider/pack monitor, harness | 1 set | Compatible logic voltage, supply protection, noise/grounding |
| Dock alignment sensor/guide and independent charge/motion interlock | 1 set | Phase 03 interface; charging disabled until tested |

**No purchase authorization** for motors, drivers, pack, charger or lift until W/L/tilt, aisle access, load torque and actual part labels are known. A TB6612FNG has 2 output channels and is not automatically adequate for 4 motors. L298N may waste battery power and still needs motor ratings. Motors must never be wired directly to an ESP32. Drivers and actuators use an appropriate separately fused supply; robot ESP32 + sensors have stable regulation; common signal reference only where appropriate. E-stop is hardwired and independently tested; software status alone cannot make a circuit safe.

**Provisional classic ESP32 pin candidates, NOT a verified wiring diagram:** I2C SDA 21/SCL 22; line sensors input 34/35/32 (GPIO34/35 need external bias if used digital); motor groups PWM/DIR candidate 25/26 and 27/14. These two groups do not allocate four independent encoders, standby and four H-bridge channel signals. Final wiring is blocked on real ESP32, module/driver models and power ratings. Keep working OLED on its separate controller unchanged.
