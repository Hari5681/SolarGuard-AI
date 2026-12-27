# 01 — Panel Intelligence — hardware plan
**PROPOSED.** No final ratings/pin allocations; all purchases and wiring are gated.
- Inventory all three PV modules; record manufacturer/nameplate, Voc, Isc, Vmp, Imp, dimensions, mounting tilt, cable/connector condition and allowable cleaning method. Matching modules preferred for valid comparison.
- Select DC-rated load and measurement ranges/protection from actual label and meter, no provisional sensor chosen as final. Use independent loads and channel IDs; never connect unidentified PV or motor loads to GPIO. 
- Calibrate V/I/T with appropriate reference meter/probe; record error and conditions. One shared light reference in comparable plane with no material shadow; LDR is relative index until calibrated. Keep one test reference clean and rotate roles during controlled trials.
- Fixed RGB view of numbered non-active frame tags; inspect resolution, glare, timing, occlusion, camera placement. Avoid casting shadow; if dust not discernible, abstain or add validated close-up/witness later. Ordinary RGB is not thermal.
- Reuse reported ESP32 and OLED facts; exact board variant and safe pins still unknown, OLED belongs warehouse UI concept but actual wiring is unchanged. Check camera power/host connection. 
- Deliverables: inventory, panel/channel/ROI mapping, safe circuit & calibration procedure after specs, measurement logs, validation of real three channels and images.
- Tests: calibrated channel comparison, stable acquisition, status on disconnect, correct ROI and camera quality, low light and reference validity.
