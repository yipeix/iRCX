"""Check the paper's denominators, full native populations and common-pair merge."""

import importlib.util
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class NativeAnalysisTests(unittest.TestCase):
    def setUp(self):
        path = ROOT / "tools/analyze_paper.py"
        self.assertTrue(path.is_file(), "native population analysis is missing")
        sys.path.insert(0, str(ROOT / "tools"))
        spec = importlib.util.spec_from_file_location("analyze_paper", path)
        self.api = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(self.api)
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def test_ground_uses_reference_ground_and_native_pair_rows_are_all_retained(self):
        (self.root / "ircx.nets.csv").write_text(
            "net_id,reference_total_ff,reference_ground_ff,test_total_ff,test_ground_ff,native_total_error_percent\n"
            "0,10,5,11,6,10\n1,20,10,16,8,-20\n"
        )
        (self.root / "ircx.pairs.csv").write_text(
            "victim_id,aggressor_id,error_percent\n0,1,0.5\n1,0,-1.5\n"
        )
        result = self.api.method_metrics(self.root, "ircx")
        self.assertEqual(result["ground"]["mean"], 0)
        self.assertEqual(result["ground"]["mae"], 20)
        self.assertEqual(result["ground"]["std"], 20)
        self.assertEqual(result["total"]["mean"], -5)
        self.assertEqual(result["total"]["mae"], 15)
        self.assertEqual(result["coupling"]["count"], 2)
        self.assertEqual(result["coupling"]["mean"], -0.5)
        self.assertEqual(result["coupling"]["mae"], 1)

    def test_common_pair_merge_is_separate_from_native_population(self):
        for method, rows in [("ircx", "0,1,2\n1,0,-8\n"), ("openrcx", "0,1,-4\n2,0,7\n")]:
            (self.root / (method + ".pairs.csv")).write_text(
                "victim_id,aggressor_id,error_percent\n" + rows
            )
        result = self.api.common_metrics(self.root)
        self.assertEqual(result["common_ordered_pairs"], 1)
        self.assertEqual(result["methods"]["ircx"]["paper_mae_percent"], 2)
        self.assertEqual(result["methods"]["openrcx"]["paper_mae_percent"], 4)
        with (self.root / "ircx.pairs.csv").open("a") as f:
            f.write("0,1,3\n")
        with self.assertRaises(ValueError):
            self.api.common_metrics(self.root)

    def test_native_summary_accepts_only_the_report_quantization_bound(self):
        # Each observation and the separate summary are rounded to 0.001 pp.
        self.api.equal_native_summary(-0.461, -0.462, "quantized mean")
        with self.assertRaises(ValueError):
            self.api.equal_native_summary(-0.460, -0.462, "changed mean")
        with self.assertRaises(ValueError):
            self.api.equal(9.0, 9.001, "unquantized ground error")


if __name__ == "__main__":
    unittest.main()
