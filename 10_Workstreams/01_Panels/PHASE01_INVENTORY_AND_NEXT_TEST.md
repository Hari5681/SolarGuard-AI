# Phase 01 — Inventory reconciliation and next incomplete task
**Review date:** 2026-12-27 (IST)
**Evidence status:** Repository audit + prior user-reported hardware only. No new physical bench results.

## Scope
SG-P01, SG-P02, SG-P03 are three independently loaded and measured modules. Panel node owns sensing and anomaly evidence. Laptop/fixed camera performs visual verification. Hub/warehouse owns maintenance event/job queue. Panel unit never directly commands robot motors or battery charging.

## Current inventory: do not interpret proposed BOM as purchased
| Item | Need for Phase 01 | Evidence | Decision |
|---|---:|---|---|
| ESP32 dev board | 1 panel node | REPORTED available, model unknown; existing board planned for warehouse in BOM | Verify actual variant and which unit receives it before assigning GPIO or buying more |
| OLED 6-pin SPI | not essential to panel sensing; 1 owned | REPORTED WORKING: 3V3/GND, 18 SCK, 23 MOSI, 16 reset, 17 DC | Preserve; no repeat test unless configuration changes |
| LDR | 1 shared environment sensor | REPORTED available, no conclusively logged ADC result | Identify bare LDR/module and validate safe 3.3 V divider output |
| Reference mini PV cell | 1 | Earlier conversation indicates user said already owned, but exact label/ratings and electrical interface absent from repository | Reconcile as USER-REPORTED-POSSIBLE, do not buy duplicate; never wire directly to ESP32 ADC without scaling |
| Solar modules | 3 | UNKNOWN: three units, labels, sizes, connections and voltage/current ratings unverified | Photograph/read each panel nameplate or record actual multimeter-safe characteristics with instructor |
| INA219 breakouts | 3 | PROPOSED only in current repository; actual ownership not established | Verify module photos, shunt rating and address-jumper support; allow three unique I2C addresses; do not purchase before stock check |
| DS18B20 probes | 3 | PROPOSED only; ownership not established | Confirm exact 3 units and probe/package type, pull-up provisions; map ROM IDs to panel IDs |
| Rated DC loads | 3 independent | UNKNOWN | Select per-module load resistance and wattage only after actual panel V/I ratings |
| Fixed USB/laptop camera | 1 | PROPOSED, availability/ROI performance unknown | Borrow/use existing first, validate view of all panel IDs and usable soiling evidence |
| Multimeter, cables, protections, mount | as rated | UNKNOWN | Borrow/reuse; verify low-voltage suitability, polarity, shunt and continuous load heating |

## First incomplete task — Phase 01 Gate G0
**Identify actual panel/controller/sensor hardware and create a safe channel-1 measurement plan.** Before wiring any solar source: document exact ESP32 variant, physical presence/ratings/dimensions of SG-P01–P03, three INA219 boards and their allowable bus-current/shunt/address configurations, three DS18B20 probes, known-rated load, and reference solar cell electrical characteristics. LDR test can proceed independently at 3.3 V once variant and circuit are verified; no need to repeat successful OLED test.

### Minimal acceptance record
- [ ] ESP32 front/back photo, chip marking, board profile (and IDE upload status, only if relevant).
- [ ] P01, P02, P03 physical count, dimensions and Vmp/Imp/Voc/Isc/nameplates or explicit UNKNOWN fields.
- [ ] INA219 count, board markings, shunt values and attainable three distinct I2C addresses.
- [ ] DS18B20 count/probe type; plan ROM-to-panel assignment.
- [ ] Reference solar cell photo/rating and measured safe ADC scaling plan; distinguish LDR relative units from irradiance W/m².
- [ ] Proposed rated DC load/protection checked against *actual* module maximums.
- [ ] Record date, evidence location, firmware revision and tester in test log.
- [ ] Only then single-channel P01 INA219 + DS18B20 calibration and known-load run, with comparison to reference instruments.
- [ ] Replicate P01 validated design to P02/P03, verify channel isolation and independent energy accumulators.

## Conditional pin plan, not electrically verified
Use 02_Hardware/pin_map.csv as current source. On a **classic ESP32** only: I2C SDA GPIO21, SCL GPIO22, 1-Wire GPIO27 with suitable 3.3 V pull-up, LDR divider ADC1 GPIO34. Three INA219s share SDA/SCL but **must** have unique supported 7-bit I2C addresses; no assumed factory addressing. Three DS18B20s may share 1-Wire GPIO27 but must be bound by unique ROM ID. Do not reuse OLED GPIO17 for button. Reference PV requires a rated sensing front end and an allocated input after board and voltage checks.

## Measurement definition and engineering caveats
For each panel measure V and I at the operating load and compute P = V * I. Integrate real valid intervals E_Wh += P_W * delta_time_seconds / 3600, with gap/outlier handling, unique panel state and timestamp quality; energy is **delivered-to-load**, not an estimate of PV maximum available energy. A fixed resistor does not measure maximum power point. Independent panels require independent loads and current-sense circuits; INA219 shunt must be in **series**, never across PV terminals. Do not connect a panel directly to GPIO, and never assume the 26 V IC limit guarantees breakout/shunt suitability. Avoid live rewiring, intentional shorts, unsafe hot spots or unsuitable loads.

## Camera and maintenance decision (planned, not tested)
Sensor anomaly -> stable conditions and persistence -> hub requests image -> camera ROI ID/time/focus/glare quality -> tentative class -> fusion. A visible shadow or unknown image is not authorization to clean. Only corroborated, safe removable soiling can create a **request** to warehouse; warehouse owns deduplicated job decision, robot holds local physical safety veto. Otherwise create manual inspection record. Benchmark sensor-only, vision-only and fusion on separate real test sessions; no trained model or accuracy claim exists yet.

## Communication
Reuse the canonical `00_Project_Master/INTERFACE_CONTRACT.md` schema (SG-P01–SG-P03, panel.telemetry, panel.anomaly, vision.inspect.result, fault.record, job.request). Local Wi-Fi transport remains undecided until host/node testing. Never make controls dependent on live network.

## No-repeat rule and next update
Existing six-pin SPI OLED worked by report: do not re-test without cause. Existing synthetic diagnostic host tests are not physical validation. No purchase is justified solely by BOM listing. After Gate G0, move to P01 safe single-channel bring-up, not directly to integrated firmware. This file is a *planning/audit artifact*, not proof hardware has been wired or tested.
