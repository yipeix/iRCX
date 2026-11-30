"""Ensure the public aggregate data lead to the actual headline values."""

from pathlib import Path
import importlib.util
import json
import subprocess
import sys
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]


class EvidenceTests(unittest.TestCase):
    def test_native_qor_differences_require_all_three_observations(self):
        spec = importlib.util.spec_from_file_location(
            "check_evidence", ROOT / "tools/check_evidence.py"
        )
        checker = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(checker)
        fields = [
            f"{check}_{metric}"
            for check in ("setup", "hold")
            for metric in ("wns_ps", "tns_ps", "nvp")
        ]
        rows = [
            {"design": "tiny", "method": method, **dict(zip(fields, values))}
            for method, values in (
                ("reference", [-10, -20, 2, -3, -8, 4]),
                ("ircx", [-8, -24, 3, -2, -5, 2]),
                ("openrcx", [-14, -30, 4, -4, -10, 6]),
            )
        ]
        result = checker.qor_deltas(rows)
        self.assertEqual([result[("tiny", "ircx")][k] for k in fields], [2, -4, 1, 1, 3, -2])
        self.assertEqual([result[("tiny", "openrcx")][k] for k in fields], [-4, -10, 2, -1, -2, 2])
        with self.assertRaises(ValueError):
            checker.qor_deltas(rows[1:])

    def test_paper_metrics_are_recomputed_from_packaged_data(self):
        script = ROOT / "tools/check_evidence.py"
        self.assertTrue(script.is_file(), "portable evidence checker is missing")
        result = subprocess.run(
            [sys.executable, "-B", str(script)], cwd="/tmp", capture_output=True, text=True
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        data = json.loads(result.stdout)
        self.assertEqual(data["matched_nets_per_method"], 22643)
        self.assertEqual(data["valid_configurations"], 1084524)
        self.assertEqual(data["native_ordered_pairs"], {"ircx": 592786, "openrcx": 383336})
        self.assertEqual(
            data["displayed_iscas"]["ircx"],
            {"ground_mae_percent": "13.13", "total_mae_percent": "7.61", "setup_wns_ps": "4.52"},
        )
        self.assertEqual(
            data["displayed_iscas"]["openrcx"],
            {"ground_mae_percent": "13.66", "total_mae_percent": "11.52", "setup_wns_ps": "10.47"},
        )
        self.assertAlmostEqual(data["projected_cpu_hours"], 52.91676658333334, places=8)
        self.assertIn("current wide capacitance and timing tables", data["checked_paper_tables"])

    def test_current_wide_table_metric_changes_are_detected(self):
        spec = importlib.util.spec_from_file_location(
            "check_evidence", ROOT / "tools/check_evidence.py"
        )
        checker = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(checker)
        original = checker.published_rows
        for filename, index in [
            ("capacitance_accuracy_wide.tex", 3),
            ("timing_validation_wide.tex", 4),
        ]:

            def altered(name):
                rows = original(name)
                if name == filename:
                    rows["s713"][index] = "9999.05"
                return rows

            with self.subTest(filename=filename), mock.patch.object(
                checker, "published_rows", side_effect=altered
            ):
                with self.assertRaisesRegex(ValueError, "wide"):
                    checker.check()


if __name__ == "__main__":
    unittest.main()
