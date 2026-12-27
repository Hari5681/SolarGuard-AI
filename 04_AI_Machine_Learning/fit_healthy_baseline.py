"""Fit a bounded healthy-power reference from measured, independently labeled runs.

The fitted model is a calibration candidate, not an approved device model.
Validation runs are explicitly supplied and never used to fit coefficients.
"""
import argparse
import csv
import json
import math
from pathlib import Path

import numpy as np

REQUIRED = {
    "source", "label", "sensor_valid", "load_expected_connected", "run_id",
    "load_id", "calibration_id", "light_rel", "panel_temp_c", "voltage_v",
    "current_a",
}
TRUE = {"1", "true"}


def read_healthy_rows(path, label):
    """Filter real healthy samples and require consistent load/calibration."""
    rows, identity = [], set()
    with path.open(newline="", encoding="utf-8-sig") as stream:
        reader = csv.DictReader(stream)
        missing = REQUIRED - set(reader.fieldnames or [])
        if missing:
            raise ValueError("Missing CSV fields: " + ", ".join(sorted(missing)))
        for row in reader:
            if row["source"] != "measured" or row["label"] != label:
                continue
            if any((row.get(key) or "").strip().lower() not in TRUE
                   for key in ("sensor_valid", "load_expected_connected")):
                continue
            ids = tuple((row.get(key) or "").strip()
                        for key in ("run_id", "load_id", "calibration_id"))
            if not all(ids):
                continue
            try:
                light, temperature, voltage, current = (
                    float(row[key]) for key in
                    ("light_rel", "panel_temp_c", "voltage_v", "current_a")
                )
            except (ValueError, TypeError):
                continue
            power = voltage * current
            if not all(map(math.isfinite, (light, temperature, voltage, current, power))):
                continue
            if not 0 <= light <= 1 or voltage < 0 or current < 0:
                continue
            rows.append((ids[0], light, temperature, power))
            identity.add(ids[1:])
    if len(identity) != 1:
        raise ValueError("Need measured healthy data with one load and calibration ID")
    return rows, next(iter(identity))


def design(light, temperature, center):
    # A small interpretable response surface (intercept, light, light × delta-T).
    return np.column_stack((np.ones_like(light), light, light * (temperature - center)))


def fit_reference(points):
    """Fit training points [relative light, temperature C, watts]."""
    array = np.asarray(points, dtype=float)
    if array.ndim != 2 or array.shape[1] != 3 or len(array) < 6 or not np.isfinite(array).all():
        raise ValueError("Need at least six finite healthy training samples")
    light, temperature, power = array.T
    if ((light < 0) | (light > 1) | (power < 0)).any():
        raise ValueError("Training samples outside supported ranges")
    center = float(np.mean(temperature))
    matrix = design(light, temperature, center)
    coefficients, _, rank, _ = np.linalg.lstsq(matrix, power, rcond=None)
    if rank < matrix.shape[1]:
        raise ValueError("Insufficient independent light/temperature variation")
    if not np.isfinite(coefficients).all():
        raise ValueError("Unstable fit")
    return {
        "model": "light_temperature_interaction_v1",
        "features": ["intercept", "light_rel", "light_rel*(temp_c-temp_center_c)"],
        "temp_center_c": center,
        "coefficients": coefficients.tolist(),
        "light_range": [float(light.min()), float(light.max())],
        "temperature_range_c": [float(temperature.min()), float(temperature.max())],
    }


def predict_reference(model, light, temperature):
    """Return None outside the training bounds or for a nonpositive prediction."""
    if not math.isfinite(light) or not math.isfinite(temperature):
        return None
    if not (model["light_range"][0] <= light <= model["light_range"][1]
            and model["temperature_range_c"][0] <= temperature <= model["temperature_range_c"][1]):
        return None
    a, b, c = model["coefficients"]
    power = a + b * light + c * light * (temperature - model["temp_center_c"])
    return power if math.isfinite(power) and power > 0 else None


def fit_and_validate(rows, validation_runs):
    all_runs = {row[0] for row in rows}
    validation_runs = set(validation_runs)
    train_runs = all_runs - validation_runs
    if not validation_runs or validation_runs - all_runs or len(train_runs) < 2:
        raise ValueError("Select known validation run IDs, leaving at least two training runs")
    train = [row[1:] for row in rows if row[0] in train_runs]
    validation = [row[1:] for row in rows if row[0] in validation_runs]
    model = fit_reference(train)
    errors = []
    for light, temperature, actual in validation:
        predicted = predict_reference(model, light, temperature)
        if predicted is not None:
            errors.append(predicted - actual)
    if not errors:
        raise ValueError("No validation samples within calibrated prediction domain")
    model.update({
        "training_runs": sorted(train_runs),
        "validation_runs": sorted(validation_runs),
        "validation_samples": len(validation),
        "validation_covered_samples": len(errors),
        "validation_coverage": len(errors) / len(validation),
        "validation_mae_w": float(np.mean(np.abs(errors))),
        "validation_rmse_w": float(np.sqrt(np.mean(np.square(errors)))),
        "deployment_approved": False,
        "note": "Bounding box is not proof of interpolation validity; review residuals "
                "by condition and validate prospectively before device use.",
    })
    return model


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", type=Path)
    parser.add_argument("--validation-run", action="append", required=True)
    parser.add_argument("--healthy-label", default="healthy")
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    try:
        rows, (load, calibration) = read_healthy_rows(args.csv, args.healthy_label)
        model = fit_and_validate(rows, args.validation_run)
        model.update({"load_id": load, "calibration_id": calibration})
        # Exclusive creation avoids silently overwriting calibration records.
        with args.out.open("x", encoding="utf-8") as stream:
            json.dump(model, stream, indent=2, allow_nan=False)
            stream.write("\n")
    except (ValueError, OSError) as error:
        parser.exit(2, f"Cannot fit reference: {error}\n")
    print("Saved a candidate calibration and held-out healthy error; deployment not approved.")


if __name__ == "__main__":
    main()
