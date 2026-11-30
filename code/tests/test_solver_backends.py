"""Physical interface checks using small synthetic geometries and solver logs."""

import importlib
import math
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "library_generation"))


class SolverBackendTests(unittest.TestCase):
    def test_auxiliary_rows_are_diagnosed_and_never_used_as_target_labels(self):
        text = (
            "Dimension 3 x 3\n"
            "g1_w0 3e-10 -1e-10 -1e-10\n"
            "g2_w1 -1e-10 3e-10 1e-18\n"
            "g3_w2 -1e-10 1e-18 3e-10\n"
            "Weighted Frobenius norm of the difference: 0.001\n"
        )
        diagnostics = {}
        row = self.api().parse_fastercap(text, 3, 0.01, diagnostics)
        self.assertEqual(row, [0.3, -0.1, -0.1])
        self.assertEqual(diagnostics["auxiliary_nonphysical_rows"], [1, 2])
        with self.assertRaises(ValueError):
            self.api().parse_fastercap(
                text.replace("3e-10 -1e-10 -1e-10", "3e-10 1e-18 -1e-10"), 3, 0.01
            )

    def test_equal_material_interfaces_do_not_create_degenerate_segments(self):
        section = {
            "schema": 1,
            "length_unit": "um",
            "conductors": [[-0.05, 0.2, 0.05, 0.3], [-50, 0.5, 50, 0.6]],
            "observed_count": 1,
            "dielectrics": [[0, 0.5000000149, 1], [0.5000000149, 1, 1]],
        }
        with tempfile.TemporaryDirectory() as t:
            self.api().write_fastercap(section, Path(t), {})
            for p in Path(t).glob("*.txt"):
                for line in p.read_text().splitlines():
                    if line.startswith("S "):
                        x0, z0, x1, z1 = map(float, line.split()[2:])
                        self.assertGreater(math.hypot(x1 - x0, z1 - z0), 1e-6)

    def api(self):
        return importlib.import_module("solver_backends")

    def section(self):
        return {
            "schema": 1,
            "length_unit": "um",
            "dielectrics": [[0, 1, 3.9]],
            "conductors": [[-0.1, 0.2, 0.1, 0.3], [0.3, 0.2, 0.5, 0.3]],
        }

    def test_raphael_has_explicit_ground_units_and_selected_matrix(self):
        api = self.api()
        with tempfile.TemporaryDirectory() as directory:
            deck = api.write_raphael(self.section(), Path(directory), {})
            text = deck.read_text()
            self.assertIn("UNIT=1e-6", text)
            self.assertIn("NAME=ground", text)
            self.assertIn("CAPACITANCE w0; w1;", text)
            self.assertIn("DIEL=3.9", text)

    def test_fastercap_reference_is_last_and_geometry_is_2d(self):
        api = self.api()
        with tempfile.TemporaryDirectory() as directory:
            deck = api.write_fastercap(self.section(), Path(directory), {})
            lines = deck.read_text().splitlines()
            self.assertIn("2D", lines[0])
            conductors = [line for line in lines if line.startswith("C ")]
            self.assertIn("ground", conductors[-1])
            self.assertTrue(any(line.startswith("D ") for line in lines))
            for path in Path(directory).glob("*.txt"):
                for line in path.read_text().splitlines()[1:]:
                    self.assertEqual(line.split()[0], "S")
                    self.assertEqual(len(line.split()), 6)

    def test_unobserved_context_planes_join_reference(self):
        section = self.section()
        section["observed_count"] = 1
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            raphael = self.api().write_raphael(section, root, {}).read_text()
            self.assertIn("CAPACITANCE w0;\n", raphael)
            fastercap = self.api().write_fastercap(section, root, {}).read_text()
            conductors = [row for row in fastercap.splitlines() if row.startswith("C ")]
            # Only the target and the common reference remain as matrix groups.
            self.assertEqual(sum(not row.endswith(" +") for row in conductors), 2)

    def test_overlap_and_invalid_dielectric_rejected(self):
        api = self.api()
        section = self.section()
        section["conductors"][1] = [0, 0.2, 0.3, 0.3]
        with self.assertRaises(ValueError):
            api.validate_section(section)

    def test_fastercap_long_plane_faces_are_bounded(self):
        # A 120-um ground represented by a few long panels gave a converged but
        # nonphysical 2-D matrix. This checks the input discretization remedy.
        with tempfile.TemporaryDirectory() as directory:
            self.api().write_fastercap(self.section(), Path(directory), {"max_segment_length": 0.5})
            lengths = []
            for path in Path(directory).glob("*.txt"):
                for row in path.read_text().splitlines()[1:]:
                    x0, z0, x1, z1 = map(float, row.split()[2:])
                    lengths.append(math.hypot(x1 - x0, z1 - z0))
            self.assertLessEqual(max(lengths), 0.5 * (1 + 1e-12))
        section = self.section()
        section["dielectrics"][0][2] = math.nan
        with self.assertRaises(ValueError):
            self.api().validate_section(section)

    def test_units_and_order_for_raphael_matrix(self):
        log = """*** CAPACITANCE [Farad / (1e-06*m)] CALCULATION: (C)(V)=(Q)
             w1 w0
        w1 2e-16 -3e-17
        w0 -3e-17 1e-16
==> SPICE Models
"""
        result = self.api().parse_raphael(log, 2)
        self.assertAlmostEqual(result[0], 0.1)
        self.assertAlmostEqual(result[1], -0.03)
        with self.assertRaises(ValueError):
            self.api().parse_raphael(log.replace("1e-06*m", "1e-03*m"), 2)

    def test_fastercap_requires_final_convergence_and_converts_f_per_m(self):
        log = """Capacitance matrix is:
Dimension 2 x 2
g1_w0 1e-10 -3e-11
g2_w1 -3e-11 2e-10
Weighted Frobenius norm of the difference between capacitance (auto option): 0.004
"""
        result = self.api().parse_fastercap(log, 2, 0.01)
        self.assertAlmostEqual(result[0], 0.1)
        self.assertAlmostEqual(result[1], -0.03)
        for bad in [
            log.replace("0.004", "0.02"),
            log.split("Weighted")[0],
            log + "Dimension 2 x 2\ng1_w0 1e-10 -3e-11\n",
        ]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                self.api().parse_fastercap(bad, 2, 0.01)

    def test_nonphysical_coefficients_never_become_library_labels(self):
        for row in [[-1, -0.1], [1, 0.01], [1, -2], [math.nan, -0.1]]:
            with self.subTest(row=row), self.assertRaises(ValueError):
                self.api().validate_maxwell(row, 2)


if __name__ == "__main__":
    unittest.main()
