# Phase 01 lean BOM and procurement decisions — 2026-12-27
Status: DESIGN REVIEW, NOT PHYSICAL TEST / NOT PURCHASE AUTHORIZATION.

## Decision
Preserve three independently monitored panels, shared ESP32 sensing, laptop camera verification and warehouse event handoff. Optimize purchased parts by reusing reported stock and delaying optional features. Reference 02_Hardware/PROPOSED_BOM.csv remains a historical *reference*, not a purchase order. This scoped note supersedes expensive Phase 01 add-ons for execution, without changing shared protocol.

## Minimal core
| Component | Qty | Status / gate |
|---|---:|---|
| PV modules P01/P02/P03 | 3 | Physical count, Voc/Isc/Vmp/Imp, dimensions and safe surface are UNKNOWN |
| ESP32 development board | 1 for initial panel-node prototype | REPORTED owned, exact variant/ownership assignment to warehouse needs reconciliation; later separate nodes may need boards |
| INA219 compatible address-selectable breakout | 3 | Ownership not confirmed; verify three independently addressable modules, rated shunts and panel maxima |
| DS18B20 probe | 3 | Ownership not confirmed; single 1-Wire bus with unique ROM-to-panel mapping |
| 4.7 kOhm approx 1/4 W pull-up | 1 if absent on breakouts | Shared 1-Wire externally powered bus; test rise time for actual cable topology |
| LDR + suitable divider resistor | 1 + ~10 kOhm if appropriate | LDR REPORTED; 3.3 V ADC1 reference is relative, not W/m² |
| Reference mini PV cell | 1 optional owned candidate | USER-REPORTED, ratings/interface unverified; defer separate procurement until needed; never wire raw voltage to GPIO |
| Known rated independent DC loads | 3 | Calculate resistance/power only after actual PV data, attach safely away from plastic |
| Zebronics Zeb-Crystal Clear USB webcam | 1 | REPORTED owned, 0.3 MP per listing, ability to detect removable soiling UNKNOWN; test ROI and glare before upgrades |
| Existing laptop and USB power | 1 | Reuse, not hardware performance tested |
| Multimeter, insulated low-voltage hookup wires, terminal connectors, protection, breadboard for logic only | as-needed | Borrow/reuse and size to real current and load temperature |

Software: measured V/I, computed P/valid-interval energy, per-panel temperature/health, relative light, persistent anomaly and quality gating, fixed-camera inspection (trained AI not yet available), manual maintenance/cleaning *request* to warehouse only. A fixed resistor does NOT measure PV max-power production.

## Removed from immediate Phase 01 buy list
New 1080p camera, camera tripod (try clip), second local display, extra buzzers/LEDs, speaker/LM386, TFT, extra ESP32 for **first panel bench test**, I2C multiplexer when addresses are available, three separate DS18B20 pullups, bulk assorted resistor kit unless cheaper than required values, extra reference solar cell, large final enclosure before board geometry. These are DEFERRED where future evidence warrants them rather than categorically impossible.

## Exhibition USB solar charger: separate, conditional extension
User wants a real USB port so a visitor can plug a phone into solar-assisted stored energy. Existing user-shown USB-C board resembles TP4056 *single-cell Li-ion charger* with B+/B- and OUT+/OUT-; model/protection/load sharing, charge rate and temperature provisions unverified. Its USB-C is an INPUT, not 5V phone OUTPUT. Do not connect solar PV to TP4056 input directly or connect USB phone to battery outputs.
Minimum later branch (only if proven compatible): correctly rated solar charger / power-path, manufacturer-approved protected battery and matching charging profile, stable current-limited 5 V output with appropriate connector, enclosure/strain relief, input/output measurement if claiming energy flow, tested operation with dummy load then supervised visitors. Do not combine all three PV channels ad hoc: independent loads and characterization would be corrupted. Avoid powering panel ESP32 from battery initially. An existing certified solar power bank with a supported solar input is an alternative when product specs prove compatible; otherwise simply demo solar power measurement without phone charging.

## Gate and risk
1. Confirm panel, board, INA219, DS18B20 and battery/charger printed specs and actually owned quantities (no duplicates).
2. Validate one safely rated P01 sensor/load channel, then scale to three.
3. Test existing 0.3MP webcam on actual panel ROIs; quality rejection essential for fine dust.
4. Decide whether separate phone-charging branch is feasible based on PV power, safe charger/battery specs and measurement instrument. Do not promise 5V phone charge from uncertain 2–3 W PV modules.
5. Build inexpensive base only after real panel/frame dimensions; use existing camera clip, small insulated electronics compartment, cable strain relief, heat-safe mounts.

No wiring, compilation, physical testing or purchases took place during this review.
