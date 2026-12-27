# Shared interface contract v0.1 — proposed, pending implementation
One contract for the panel, robot and warehouse chats; update by coordinated review. The examples are synthetic, not measured; no pins, exact communication library, credentials or final thresholds fixed. Recommended initial path: local Wi-Fi and a lightweight hub broker/API; choose **one** transport after confirming boards/host. Laptop local vision/hub is acceptable. ESP32 safety functions do not wait for the laptop or network.

## Canonical identity and message envelope
Panel IDs `SG-P01`, `SG-P02`, `SG-P03` (P01–P03 are informal display names only); node IDs `SG-PANEL`, `SG-ROBOT`, `SG-HUB`, `SG-VISION`, `SG-DOCK`. Unique job/event IDs persist across reboot. Bind sensor channel, frame marker, camera ROI and physical target to one registry; a configuration revision identifies changes. Every message includes:
- schema_version (e.g. "0.1"), message_type, node_id, boot_id, seq (unique monotonic per boot), source_time_utc (nullable ISO 8601), time_quality (synced/unsynced), source_uptime_ms, received timestamp stamped by hub; panel_id if applicable. Dedupe per node/boot/seq; reject incompatible schema, unknown IDs, invalid numbers and stale events.
- quality: valid/invalid/stale/unknown (with reason_codes); use null for unavailable values, never silently zero. Freshness limits and calibration versions must be configured from validation; expiry checks use monotonic clocks with known receipt age. Critical safety checks are local and independent of clock sync.
- evidence reference IDs link observations to events (local file or record IDs, not private photos in public repository). Save actual test run/calibration/firmware versions.

| Type | Producer → consumer | Payload beyond envelope |
|---|---|---|
| panel.telemetry | panel → hub/vision | load_id/state; voltage_v, current_a, power_w, panel_temp_c, reference_light_value + unit (relative index until calibrated), expected_power_w, relative_performance, residual, calibration_id, sample_quality |
| panel.anomaly | panel → hub/vision | event_id, persistence evidence, flags, suspected category (not confirmed); panel identity/config revision |
| vision.inspect.request | hub → vision | request_id, event_id, panel_id, max age / expiry, config rev |
| vision.inspect.result | vision → hub | request/event IDs, panel_id, image_time, ROI ID/identity check, quality, class (visible_soiling/shade/obstruction/visible_damage/apparently_clean/unknown), score nullable (not probability unless calibrated), model version, evidence ID |
| fault.record | hub → UI | fault ID, event/condition key, source, panel_id nullable, evidence links, class, severity, state, action, first/last seen, ack and resolution timestamps |
| job.request | hub → robot | job_id, source fault IDs, panel_id, target config rev, mode, expiry, bounded pass count and proposed motion profile ID (validated only) |
| job.ack | robot → hub | job_id, accepted/rejected/duplicate/expired, reason, interlock status |
| robot.status | robot → hub | current job, state, target, position_valid, battery_voltage_v, SOC nullable until calibrated, energy_wh if measured, obstacle/stop flags, local fault codes |
| job.result | robot → hub | job_id, completed/failed/cancelled/unknown, cleaning and return/dock outcome (separate), duration, measured energy nullable, reason, outcome version |
| dock.status | dock/robot → hub | dock contact confirmation, motion disabled, charge allowed, charger status, measured voltage/current if available, local fault |
| verification.result | panel/vision → hub | job/event IDs, pre/post evidence, comparable conditions and quality, power recovery and uncertainty, visible evidence; recovered/not_recovered/unknown |
| heartbeat/config.status | all → hub | identity, firmware/config rev, availability, capabilities, self-check status |

## Semantics and priority
- Hub owns authoritative job queue/active event registry; panel/vision owns observations; robot owns actual motion/position/interlocks; charger owns charge permission; each can independently veto. AI proposes class/evidence, never direct motor or charging command.
- Fault states open/acknowledged/resolved; severity info/warning/critical; no automatic resolution from ack/mute or missing data. Count unique open/acknowledged unresolved warning events by fault IDs, not repeated samples. Critical immediate independent alarm; warning threshold candidate >3, pending user semantics.
- Job lifecycle queued → requested → accepted → running → return/docking → outcome → verification → resolved/escalated. Robot state is separate from hub job lifecycle. Stale/no ACK is unknown, reconcile exact job ID before any retry. Persist accepted/executed job IDs across resets, use bounded idempotent retry for data, not duplicate cleaning. No auto resume after unsafe stop/reset; require local safe reset and fresh authorization. Critical fault/stop inhibits new jobs.
- Authenticated commands, role/permissions and read-only fallback; no public unauthenticated command endpoint. Physical stop has priority. Expired request, invalid target, lost position, low reserve, obstacle or charge enabled veto motion. No exact motor/charger values until tested.
- Offline internet: local system remains functional. Network partition: dashboard marks stale, no new auto jobs; robot uses validated local safe stop rather than depending on hub; station reports loss. Local cache bounded, timestamp quality tracked, no silent data loss; restore state before accepting a new job.
- Panel configuration, load identity, sensor calibration, camera ROI, motor profile and battery/charger decisions are versioned separately. No breaking interface change without updating all unit plans, tests and changelog.

## Synthetic example (illustrates shape only)
```json
{
  "schema_version":"0.1",
  "message_type":"vision.inspect.result",
  "node_id":"SG-VISION",
  "boot_id":"demo-boot",
  "seq":1,
  "source_time_utc":null,
  "time_quality":"unsynced",
  "source_uptime_ms":1200,
  "panel_id":"SG-P02",
  "quality":"unknown",
  "reason_codes":["IMAGE_GLARE"],
  "event_id":"demo-event",
  "request_id":"demo-request",
  "class":"unknown",
  "score":null,
  "model_version":null
}
```
Expected result: no automatic job. A real model result needs valid time, identity, evidence, other gates and independent safety checks.
