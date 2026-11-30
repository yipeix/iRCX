import importlib.util
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))


class QualityTests(unittest.TestCase):
    def test_stored_correction_is_checked_even_when_raw_total_increases(self):
        self.assertIsNotNone(
            importlib.util.find_spec("field_quality"), "field consistency guard missing"
        )
        from field_quality import rejection_reasons

        # Raw total 1.05 > 1; clipped stored total .8 < 1. This must be rejected.
        reasons = rejection_reasons([0.5, 0.5], [0.75, 0.1, 0.2], [1.0, 0.2, 0.2])
        self.assertIn("stored_total_decrease", reasons)
        self.assertIn("large_clipping_change", reasons)

    def test_small_mesh_noise_allowed_and_failed_solve_rejected(self):
        self.assertIsNotNone(
            importlib.util.find_spec("field_quality"), "field consistency guard missing"
        )
        from field_quality import rejection_reasons

        self.assertEqual(rejection_reasons([1.0], [0.8, 0.3], [0.8, 0.3]), [])
        self.assertEqual(rejection_reasons([1.0], [0.8, 0.198], [0.8, 0.198]), [])
        self.assertIn("solver_failure", rejection_reasons([1.0], [], None))
        self.assertIn("raw_total_decrease", rejection_reasons([1.0], [0.5, 0.2], [0.5, 0.2]))


if __name__ == "__main__":
    unittest.main()
