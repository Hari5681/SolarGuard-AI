# 03 — Smart Warehouse — hardware plan
**PROPOSED.** No final ratings/pin allocations; all purchases and wiring are gated.
- Reuse existing six-pin reported OLED: GND/GND, VCC/3V3, SCK/GPIO18, MOSI/GPIO23, RES/GPIO16, DC/GPIO17, no exposed CS. Actual board/controller to verify only as needed; no new pin allocation without board identification.
- Identify existing buzzer type/rating; suitable driver and local audible test after specs. Report unresolved amplifier/speaker test separately; not required if buzzer adequate. Status indicators, stop/ack buttons and enclosure only after safe circuit plan.
- Warehouse dock frame supports robot approach; alignment/contacts or chosen charging method based on protected battery and compatible certified/rated charger; charging and motion interlock verified independently. No mains modification or experimental charger shortcuts.
- Local host/controller/router or access point; station OLED summary without Internet. Existing laptop may host dashboard/vision initially; avoid unnecessary TFT, compute or separate native app.
- Deliverables: station wiring after ratings, dock geometry/feedback, alarm and interlock plan, offline display proof and charging validation.

## Reference bill of materials (2026-12-27)
Read [component selection and budget](../../02_Hardware/COMPONENT_SELECTION_AND_BUDGET.md) and [proposed CSV BOM](../../02_Hardware/PROPOSED_BOM.csv). This is a reference costed design, not selected/purchased hardware. The user has not yet confirmed existing panel labels/dimensions, final budget or rail-less robot geometry. Follow staged procurement gates (A panel, B mobility, C protected pack and dock). Reuse reported inventory; no new physical tests or pin changes.
