# ML plan and optional training starter
Rules are not AI. First fit expected-power surface from clean healthy sessions (with same load) and validate on held-out healthy sessions. Use regression or interpolation, inspect residuals by light/temp. Freeze before producing expected_power_w for test records. Then label safe experiments independently, not using rules as truth.
`train_tree.py` reads measured CSV only, requires one consistent load/calibration, finite quality-valid features and at least two classes. Compares a shallow tree with a majority baseline via grouped held-out sessions; it fails if a class is absent from either partition. This is a starter, not final evaluation; reserve validation separately for tuned parameters. Store outputs in a new directory. No pretrained model included, no simulated accuracy. A tree may learn test artifacts or lighting, so inspect feature importance and use more distinct runs. For event-based evaluation aggregate by event ID and compute independent metrics per test plan. Optional export of tree text for inspection; no firmware export/inference performed.
Install locally using Python virtual environment and `python -m pip install -r requirements.txt` if you choose. Run:
```
python train_tree.py ../05_Datasets/raw/samples.csv --out experiment_001
```

## Healthy reference — new calibration candidate
Once physical measurements exist, record healthy samples with `label=healthy`
(or explicitly pass another independent healthy label) and source=measured.
Provide separate healthy validation runs chosen before fitting:

```bash
python fit_healthy_baseline.py ../05_Datasets/raw/samples.csv --validation-run healthy-validation-01 --out healthy_reference_001.json
```

The low-complexity light/temperature response surface uses training runs only,
requires variation in both measured inputs, rejects out-of-range predictions,
and reports held-out healthy error and coverage. A bounding box does not guarantee
reliable interpolation; inspect residuals and validate further before exporting
coefficients. No fitted reference or tree is included. Do not pass the validation
runs into later threshold tuning or classification evaluation without an independent
final holdout. Store calibration outputs privately until reviewed.
