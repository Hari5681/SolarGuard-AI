# 01 — Panel Intelligence — software plan
**PROPOSED.** Implement incrementally after dependencies. Existing starter code retained; synthetic and measured evidence remain distinct.
- Reuse [firmware](../../03_ESP32_Firmware/README.md) diagnostic core and test sketches, [ML baseline](../../04_AI_Machine_Learning/README.md) and [dataset templates](../../05_Datasets/README.md); no duplicate code.
- Implement per-panel identity, calibrated V/I/P/T/light/load/time quality, stale detection, independent fault flags, persistent normalized loss/hysteresis. Healthy reference trained only on real comparable sessions; out-of-domain output unknown.
- Local host fixed-camera pipeline: panel ROI mapping and ID, focus/glare/obstruction quality, actual labeled data, reproducible preprocessing/training, compact classifier and model version; evaluate sensor-only, image-only, fusion on held-out sessions. No AI claim before model deployed/tested.
- Publish panel.telemetry/anomaly and vision.inspect.result as specified; gate cleanable candidate on persistent loss AND usable credible soiling evidence AND no conflict/critical warning. No motion or job creation directly. 
- After job, reacquire comparable post-clean measurements and view after brush/shadow cleared. Record verification result and uncertainty.
- Advanced after core: drift/health indicator, trend warning, lightweight model inference if useful, optional optical witness/close-up. 
- Tests: replay invalid/normal/cloud/soiling/shade/conflict/missing, ID mapping, event persistence and duplicate handling, grouped held-out metrics and real hardware data. Existing 29 C++/5 Python baseline not repeated without justified change.
