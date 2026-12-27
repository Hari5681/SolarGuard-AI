# Phase 03 execution baseline — 2026-12-27

Status: **design proposal / no new hardware tests**. Reviewed `PROJECT_STATUS.md`, `AI_HANDOVER.md`, warehouse README/HARDWARE/SOFTWARE, dashboard CSV viewer, interface contract v0.1, and integration gates.

## Existing evidence
- One six-pin SPI OLED reported working on an ESP32: GND=GND, VCC=3V3, SCK=GPIO18, MOSI=GPIO23, RES=GPIO16, DC=GPIO17; no exposed CS. Do not repeat the already reported successful test or repurpose GPIO17.
- Buzzer available, test incomplete; sound amplifier/speaker unresolved and unnecessary for minimum viable station.
- `06_IoT_Dashboard/index.html` is a working *code artifact* for offline local CSV viewing, not a validated live telemetry UI.
- No evidence of production warehouse ESP32 firmware, local event database/API, live dashboard, dock feedback, safe charging, or integrated end-to-end hardware tests.
- Latest user Phase 02 scope specifies custom four-wheel chassis **without RC car**. Historical master documents still reference an RC candidate and must be reconciled with Phase 02 before mechanical BOM freeze.

## First incomplete warehouse gate: G4 synthetic hub replay
Implement a **local-only** mock/replay warehouse gateway that accepts the documented envelope v0.1, persists unique events, provides status/alerts with explicit stale/unknown states, and exposes read-only dashboard data. Use synthetic fixture labels, never measured/AI-verified claims. This is independent of battery, motor, and charger purchases.

## Minimal implementation order
1. Agree frozen envelope fields and canonical IDs with Phase 01 and 02, keeping `00_Project_Master/INTERFACE_CONTRACT.md` authoritative. Add compatibility tests before breaking changes.
2. Run local `Python 3 + stdlib sqlite3/http.server` gateway on laptop. Bind to loopback by default; expose on trusted LAN only after authentication and explicit configuration. The warehouse ESP32 does **not** host SQLite or vision inference. Persistent event IDs, unique (node_id,boot_id,seq), timestamps and provenance required.
3. Expose per-panel SG-P01/02/03 values (V/A/W/°C/Wh), freshness/quality, AI ROI/evidence results, robot position-valid/battery state, queue/history, faults and unresolved manual-maintenance tickets. Missing values are null, not zero. Derive health only from calibrated data; never label mock data as physical measurements.
4. Responsive browser/PWA shell reuses one backend for mobile and desktop; no extra native app or TFT purchase now. Keep offline local LAN distinct from internet-independent autonomous operation.
5. ESP32 warehouse firmware drives OLED/buzzer/status LEDs only after board/pin/type verification. A hub outage must show stale status; local critical alarm/physical interlocks must work independently.
6. Docking/charging G5 only after motor/pack chemistry, nominal/max voltage, connector polarity, charger selection, enclosure, alignment, latch/contact detection and independent protection design are frozen. Never make an ESP32 output the only barrier against overcharge or movement under charge.
7. Supervised G6 panel -> image -> safe job -> robot -> dock -> post-clean verification -> resolved/manual ticket. Link immutable evidence and record comparable conditions for before/after claims.

## Proposed alert policy for review
- One critical condition: immediate independent visual/audible alarm, stop/inhibit per source hardware safety; do not wait for cloud, camera, or event count.
- Noncritical warning alarm candidate: **four or more distinct active unresolved warning fault IDs** across nodes (because historical contract says >3). This remains a *proposal*, not approved threshold.
- Dedupe exact repeated observations; acknowledge or mute does not resolve. New critical conditions re-alert. Stale telemetry is unknown, not healthy.

## Shared protocol handling
Accepted envelope v0.1: schema_version, message_type, node_id, boot_id, seq, source_time_utc nullable, time_quality, source_uptime_ms, quality, reason_codes, optional panel_id. Hub stamps received_at_utc; dedupe per (node_id,boot_id,seq) and faults by stable fault/event IDs. Reject invalid schema/unknown node/panel IDs/NaNs; do not auto-dispatch based on incomplete or contradictory evidence. Commands are disabled in the first software increment; status API is read-only. Reboot, sequence reset with changed boot_id, lost messages, and replay tested before enabled controls.

## Required evidence to close gates
G4: test output showing identity validation, deduplication, stale quality, idempotence, replay, critical and multi-warning alarm semantics, server restart persistence, read-only UI and WAN-disconnected LAN access.
G5: protected rated pack+charger data sheets, polarity and electrical isolation, mechanical alignment/motion-lock proof, failure-injection records (no live battery experiments without review).
No G4 or G5 pass recorded here.

## Hardware decision checklist (do not purchase yet)
- Identify whether existing ESP32 is assigned to Phase 03 or another unit; record exact variant and available power.
- Reuse OLED wiring; assess buzzer polarity/current and available LEDs with separate GPIOs only after pin conflict audit.
- Warehouse laptop/local Wi-Fi/router can be reused; phone connects to local network.
- Determine custom robot envelope/weight/charging-pack specs and robust dock approach geometry before contacts or charging module selection.
- Prefer charger provided for selected protected pack with suitable independent BMS/charger termination and thermal safeguards; no unsafe generic TP4056 recommendation for unknown chemistry/cell count.

## Next actionable task
Implement *and host-test* a mock event gateway and read-only API on the development laptop, then integrate the existing CSV viewer as a fallback. This plan is documentation only; tests, integrations and firmware remain pending.
