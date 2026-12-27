# 02 — Autonomous Robot — software plan
**PROPOSED.** Implement incrementally after dependencies. Existing starter code retained; synthetic and measured evidence remain distinct.
- Build local nonblocking finite state machine: safe idle → preflight → navigate → confirm target → bounded clean → return → dock confirm → charge/idle or safe stop. Position validation, local interlocks, watchdog and timeout always override commands.
- Use shared target registry and job IDs; reject invalid/stale/duplicate or unknown targets, insufficient reserve, obstruction or charging. Persist job execution state and report outcome; no direct unsafe retry or resumption after reset.
- Implement dock handshake with warehouse and safe verified return policy; failed dock or unknown position stops/reports, not blindly navigate. Explicit charge confirmation; battery SOC only if validated, otherwise voltage/unknown.
- Publish robot.status, job.ack/result, fault reason, measured energy/time if available. Local controls remain safe on loss of hub/Internet.
- Advanced after core: path/energy efficiency, job-aware reserve, wear/maintenance reminders. Robot-mounted camera stretch only as user decided.
- Tests: replay job state machine; duplicates/reboot/expiry; lost link/target, stop, obstruction, low reserve, failed docking, interlock, measured mission/dock success. Demonstrate dummy then approved PV substrate.
