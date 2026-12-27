# Phase 01 — Battery-powered ESP32 decision (2026-12-27)
**Status: USER-SELECTED FEATURE; DESIGN PROPOSED; WIRING NOT APPROVED; NO PHYSICAL TEST.**

User now requires battery-powered ESP32 in Phase 01. Retain three independent monitored solar modules, LDR/reference PV, three INA219 candidate channels, three DS18B20s and existing Zebronics webcam. Existing user-shown blue USB-C board has B+/B- and OUT+/OUT- and resembles a TP4056 single-cell charger with protection IC; exact charger setting, protection, and board identity unverified.

## Minimal conditional power BOM
- Existing ESP32 dev board x1 (variant/power entry unknown); existing charger board x1 (verify markings and current setting).
- Protected rechargeable 1S lithium-ion pack x1 **only after** chemistry/cell max charge current, manufacturer compatibility and protection checks; physically protected battery holder/enclosure and strain relief; no salvaged unknown cell.
- Verified single-cell battery-to-stable-5V boost converter x1 (unless a reviewed integrated battery power-management solution replaces charger + regulator). Sized for ESP32 Wi-Fi transients and connected sensors; output verified with meter before connection.
- Appropriate on/off switch, DC-rated protection/fuse and insulated, strain-relieved wiring; small enclosure.
- Battery voltage measurement front end only if required for display; scale to ADC input without exceeding safe range. Battery percentage is not directly available from voltage: mark estimated/unknown until characterized, optional dedicated fuel gauge later.

## Safe architecture and gating
A regulated USB input may feed the TP4056 candidate for charging a compatible single cell; protected battery output may feed a suitable regulated 5V power stage, then ESP32 via an approved power input. **Do not supply raw 1S battery directly to 3V3 or 5V ESP32 input.** The shown TP4056-style module does not establish simultaneous charger/load power-path suitability. Prefer independent battery-powered operation and charging with ESP32 off for first safe build; if operating while charging is required, select validated true power-path management, not wiring chargers and loads ad hoc. Never power the ESP32 from laptop USB and external 5V at the same time unless board power-source isolation is explicitly verified.

## Solar and visitor USB are separate decisions
Do not directly connect photovoltaic panel to USB-C TP4056 input. A solar-rated front end / charger and a validated energy architecture are needed. Do not parallel P01-P03 or divert their currents into a shared battery without redefining each monitoring circuit, sensor shunt/load, calibration and fault baseline. Visitor phone port needs separately protected current-limited regulated 5V and validated available energy; not automatically fulfilled by the ESP32 boost converter. No live-solar claim without independent solar-input and USB-output measurement. Validate first with dummy load, not visitors' devices.

## Still needed before exact procurement / wiring
Exact ESP32 dev board variant and power input; battery type, printed voltage/capacity and protection; charger reverse-side IC markings and Rprog charge setting; actual panel Voc/Isc/Vmp/Imp; which parts are physically on hand. Do not buy battery or select charging current based on speculative capacity. After verification: bench-test regulator 5V under load, charge only matched battery under supervision, test battery-only ESP32 runtime and brownout, then instrument solar charge branch separately.
