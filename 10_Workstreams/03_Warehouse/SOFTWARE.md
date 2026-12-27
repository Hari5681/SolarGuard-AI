# 03 — Smart Warehouse — software plan
**PROPOSED.** Implement incrementally after dependencies. Existing starter code retained; synthetic and measured evidence remain distinct.
- Reuse [existing CSV viewer](../../06_IoT_Dashboard/README.md), move toward one local responsive web/installable mobile UI backed by one hub. Keep essential controls local, authenticated, no unrestricted public commands.
- Shared schema validation and authoritative state: three panel cards with V/I/P/T, expected power, quality/age, image evidence; robot/dock state; fault table and manual ticket; event/history and job timeline. Health indicator only within validated model; no fake live readings.
- Deduplicate fault IDs; acknowledge/mute != resolve. Critical audible alarm immediate; proposed threshold >3 unique active noncritical warnings needs user confirmation. Show offline/stale clearly. 
- Prioritized single queue, cleanable/fresh/safety preflight, expiry and acknowledgements, reconcile on loss/reset; verify before resolution, persistent failure manual escalation. Cancel and stop cannot bypass interlocks. 
- Local cache/audit with bounded storage, exports, before/after comparison, measured energy accounting, issue filtering, eventual reconnect sync; offline WAN and LAN behavior separately. One backend/API for both mobile and web.
- Advanced: reports/trends, maintenance scheduling, energy/cost with measured inputs, self-checks and alerts. Optional authenticated remote notifications or larger display only after core.
- Tests: mocked events/robot, dedupe, critical and multi-warning alert, UI mobile/offline, role control and expiry, restart reconciliation, export provenance and end-to-end supervised scenario.
