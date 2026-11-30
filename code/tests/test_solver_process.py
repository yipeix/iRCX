"""Process-boundary failures must not become physical labels."""

import importlib
import json
from pathlib import Path
import sys
import tempfile
import time
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "library_generation"))
api = importlib.import_module("solve")


class SolverProcessTests(unittest.TestCase):
    def test_raphael_retry_rejects_output_left_by_failed_attempt(self):
        # Protocol fixture only: no Raphael installation or physical solve.
        with tempfile.TemporaryDirectory(prefix="captab raphael retry ") as t:
            root = Path(t)
            section = {"schema": 1, "length_unit": "um", "conductors": [[-0.1, 0.2, 0.1, 0.3]]}
            config = {
                "backend": "raphael",
                "executable": str(Path(sys.executable).resolve()),
                "work_dir": str(root / "cases"),
                "options": {"grid_points": 10000, "max_refinements": 1},
            }

            def failed_attempt(command, directory, timeout):
                (directory / "result.out").write_text(
                    "*** CAPACITANCE [Farad / (1e-06*m)] CALCULATION: (C)(V)=(Q)\n"
                    "w0\nw0 1e-16\n==> SPICE Models\n"
                )
                if directory.name == "grid_20000":
                    raise RuntimeError("fixture failed after writing output")
                return 0.0

            with mock.patch.object(api, "run_command", side_effect=failed_attempt):
                with self.assertRaisesRegex(RuntimeError, "fixture failed"):
                    api.solve(section, config)
            self.assertFalse(list((root / "cases").glob("*/result.json")))
            with mock.patch.object(api, "run_command", return_value=0.0):
                with self.assertRaisesRegex(ValueError, "produced no result.out"):
                    api.solve(section, config)
            self.assertFalse(list((root / "cases").glob("*/result.json")))

    def test_timeout_and_excessive_log_are_bounded(self):
        with tempfile.TemporaryDirectory(prefix="captab process ") as t:
            root = Path(t)
            started = time.monotonic()
            with self.assertRaisesRegex(RuntimeError, "timed out"):
                api.run_command([sys.executable, "-c", "import time; time.sleep(30)"], root, 0.1)
            self.assertLess(time.monotonic() - started, 5)
            with self.assertRaisesRegex(RuntimeError, "log exceeded"):
                api.run_command(
                    [
                        sys.executable,
                        "-c",
                        "import sys,time; sys.stdout.write('x'*20000000); sys.stdout.flush(); time.sleep(30)",
                    ],
                    root,
                    3,
                )

    def test_provider_signs_convergence_and_cache(self):
        with tempfile.TemporaryDirectory(prefix="captab provider ") as t:
            root = Path(t)
            provider = root / "test provider"
            fixture = root / "fixture.json"
            provider.write_text(
                "#!/usr/bin/env python3\nimport sys\nfrom pathlib import Path\n"
                "r=Path(sys.argv[1]); r.with_name('called').open('a').write('1')\n"
                f"Path(sys.argv[2]).write_text(Path({str(fixture)!r}).read_text())\n"
            )
            provider.chmod(0o755)
            section = {"schema": 1, "length_unit": "um", "conductors": [[-0.1, 0.2, 0.1, 0.3]]}
            config = {
                "backend": "private",
                "executable": str(provider),
                "work_dir": str(root / "cases"),
            }
            for response in [
                {
                    "schema": 1,
                    "capacitance_unit": "fF/um",
                    "converged": False,
                    "maxwell_row": [0.1],
                },
                {
                    "schema": 1,
                    "capacitance_unit": "fF/um",
                    "converged": True,
                    "maxwell_row": [-0.1],
                },
            ]:
                fixture.write_text(json.dumps(response))
                with self.assertRaises(ValueError):
                    api.solve(section, config)
                self.assertFalse(list((root / "cases").glob("*/result.json")))
            fixture.write_text(
                json.dumps(
                    {
                        "schema": 1,
                        "capacitance_unit": "fF/um",
                        "converged": True,
                        "maxwell_row": [0.1],
                    }
                )
            )
            self.assertEqual(api.solve(section, config), [0.1])
            calls = next((root / "cases").glob("*/called"))
            before = calls.read_text()
            self.assertEqual(api.solve(section, config), [0.1])
            self.assertEqual(calls.read_text(), before)


if __name__ == "__main__":
    unittest.main()
