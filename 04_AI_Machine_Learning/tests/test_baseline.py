"""Synthetic mathematical unit tests. These fixtures are not training evidence."""
import math
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from fit_healthy_baseline import fit_and_validate, fit_reference, predict_reference, read_healthy_rows


def fixture():
    return [(light, temp, 3 * light - .01 * light * (temp - 25))
            for light in (.3, .6, .9) for temp in (20, 30)]


class BaselineTests(unittest.TestCase):
    def test_known_function_and_domain(self):
        model = fit_reference(fixture())
        self.assertAlmostEqual(predict_reference(model, .6, 25), 1.8)
        self.assertIsNone(predict_reference(model, .95, 25))
        self.assertIsNone(predict_reference(model, .6, 32))
        self.assertIsNone(predict_reference(model, math.nan, 25))

    def test_rank_guard(self):
        with self.assertRaises(ValueError):
            fit_reference([(.5, 25, 1)] * 8)

    def test_group_split_and_validation_metrics(self):
        rows = [(run, *point) for run in ("train-a", "train-b") for point in fixture()]
        rows += [("validation", .6, 25, 2.8), ("validation", .99, 25, 3)]
        model = fit_and_validate(rows, ["validation"])
        self.assertEqual(model["training_runs"], ["train-a", "train-b"])
        self.assertEqual(model["validation_runs"], ["validation"])
        self.assertAlmostEqual(model["validation_mae_w"], 1)
        self.assertEqual(model["validation_coverage"], .5)
        self.assertFalse(model["deployment_approved"])

    def test_requires_real_labeled_data(self):
        source = Path(__file__).resolve().parents[2] / "05_Datasets/templates/samples.csv"
        with self.assertRaises(ValueError):
            read_healthy_rows(source, "healthy")

    def test_rejects_missing_schema(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "invalid.csv"
            path.write_text("run_id,label\n1,healthy\n")
            with self.assertRaisesRegex(ValueError, "Missing CSV fields"):
                read_healthy_rows(path, "healthy")


if __name__ == "__main__":
    unittest.main()
