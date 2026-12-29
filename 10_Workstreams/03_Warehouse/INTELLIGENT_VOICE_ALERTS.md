# Phase 03 — Intelligent offline voice alerts (2026-12-29)

**Status:** architecture selected and local Python alert prototype host-tested separately; **not** installed on project laptop, integrated into the current hub, connected to ESP32, or hardware-proven. Existing dashboard status is not evidence of real-time voice alert function.

## Evidence and inventory
- User reports existing ESP32-D0WD-V3, 0.96-inch six-pin SPI OLED *working* with 3V3, GND, SCK GPIO18, MOSI GPIO23, RESET GPIO16, DC GPIO17, no external CS.
- Existing RGB LED and buzzer mentioned; actual RGB polarity, resistor/driver and buzzer electrical type not confirmed. GPIO25 buzzer candidate from pin map is *not* a confirmed safe connection.
- Existing speaker with two wires and LM386 amplifier board reported, previous speaker/audio test unsuccessful; possible 4 ohm 3 watt interpretation unverified and no coupling capacitors on hand.
- Existing Windows laptop with standard audio output preferred; no additional I2S DAC, DFPlayer or speaker purchase justified yet.
- No verified live PV telemetry, trained computer-vision classifier or real robot cleaning/recovery/charging hardware test.
- The shared [interface contract](../../00_Project_Master/INTERFACE_CONTRACT.md) v0.1 is authoritative for the event envelope. Use canonical SG-P01/02/03 and authenticated source identities. Do not invent new transport or independent duplicate diagnosis engine.

## Implementation architecture
Phase 01 panel and vision evidence -> authenticated local hub -> durable normalized fault/event registry -> bounded **priority voice queue** and a state event fanout -> (A) Windows offline TTS output via local SAPI5/pyttsx3, (B) warehouse ESP32 serial/local Wi-Fi status for OLED, RGB and buzzer, (C) shared web/mobile dashboard and history. Phase 02 robot gets **only** existing gated job.request actions. Text-to-speech messages must never be interpreted as robot commands.

Centralize one event ID and monotonic sequence per source/boot. Reject duplicate event IDs and repeated event samples; cooldown per event class and panel. Persist alerts, acknowledgements, timestamps and voice delivery status separately. Maintain priority: independent critical hardware stop/alarm > communication loss > maintenance > warning > robot progression > routine normal. Acknowledgement and user voice mute must never suppress safety interlocks or critical visual warning; allow speech mute but keep buzzer policy separately controllable subject to safety.

Normal: green / no buzzer; announce only on verified transition to *all* panels healthy.
Reduced performance: yellow / short beep; only valid performance baseline and quality, not simple cloudy weather.
Confirmed dust: yellow blinking / short beep; require correctly mapped high-quality ROI and approved model/evidence gates; announcement 'cleaning requested' only if an authorized job was actually queued.
Critical: red blinking / emergency alarm; only validated critical events independent from AI uncertainty; LOW_SUNLIGHT is never critical by itself.
Cleaning: blue / silent buzzer; announce only when robot status actually reaches cleaning for correct panel.
Manual repair: purple / intermittent; deduplicated maintenance ticket.
Success: green / confirmation beep; only after sensor comparison, post-clean evidence and actual verified recovery.
Communication loss: white blinking / warning beep; monotonic heartbeat timeout and connectivity source identification; *stale* data must not be rendered green.

## Dynamic TTS recommendation
Use laptop Windows offline speech first, e.g. `pyttsx3` (SAPI5 driver). Speech engine must run in a single bounded worker, not the request handler; critical output should preempt pending noncritical messages, but visual/buzzer alarms must be immediate regardless. Store a bounded local queue, cap utterance length, whitelist panel IDs/condition/action; never speak arbitrary raw remote text.

ESP32 standalone synthesized TTS is technically feasible with specialized engines but not selected: classic ESP32 has 8-bit DAC on GPIO25/26, poor quality for direct loudspeaker and clashes with proposed buzzer GPIO25. Existing LM386 hardware compatibility and output coupling are unresolved; audio streaming/dac paths introduce latency and GPIO conflicts. Prefer laptop's verified sound card; test existing amplifier only after examining board and safely supplying input/power.

## Bench wiring gate
OLED mapping unchanged. Candidate classic ESP32 PWM RGB pins GPIO32, GPIO33, GPIO27 and buffered buzzer GPIO25 **only after** checking cross-unit pin conflicts, RGB common terminal, current-limiting resistors, driver and supply. Never drive the user's low impedance speaker from GPIO. No charging, docking, motor commands or physical actuation for voice tests.

## Tests performed outside repo
A self-contained Python alert prototype (not committed here) passed 12 host-only Python unittest cases on **2026-12-29**: exact duplicate event rejection, cooldown, low light not critical, unverified vision exclusion, invalid sample exclusion, muted-critical visual/buzzer preservation, verified recovery gate, normal full-panel gate, robot state gate, invalid target rejection, volume validation and restart persistence of event IDs in SQLite. These do not demonstrate offline Windows TTS, ESP32 outputs, cross-phase integration, persistent cooldown or critical speech preemption. The prototype is separately downloadable in the ChatGPT conversation and must be reviewed before merging into the main backend.

## G4 continuation
1. Integrate normalized events into existing shared gateway after authenticating source/validating v0.1 envelope; don't create an unrelated production API.
2. Add persistent priority speech worker and acknowledgement/history; run mocked integration tests for each of eight modes, queue preemption, cooldown across restart and no duplicate robot job.
3. Test Windows offline voice using actual laptop sound path and internet disconnected.
4. Verify RGB/buzzer/LM386 hardware labels then add ESP32 firmware based on *available* GPIO and driver circuit. Retain SPI OLED pins.
5. Record screenshot/log/sound evidence from hardware bench and offline network-partition tests. Update project status, workstream and interface contract when implementation actually progresses.

**Not complete:** real live telemetry, audio output verification, physical RGB/buzzer tests, ESP32 voice playback, robot actuation, charging, production dashboard integration.
