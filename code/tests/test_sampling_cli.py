"""A relocated process-only CLI must produce the frozen families and preserve outputs."""

import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class SamplingCLITests(unittest.TestCase):
    def test_paper_validation_requires_all_three_exclusion_sets(self):
        script = ROOT / "library_generation/paper_validation.py"
        self.assertTrue(script.is_file(), "current-paper validation sampler is missing")
        with tempfile.TemporaryDirectory(prefix="ircx validation ") as t:
            directory = Path(t)
            excludes = []
            for name in ("train.table", "old-validation.table", "controls.table"):
                p = directory / name
                p.write_text("")
                excludes.append(str(p))
            command = [
                sys.executable,
                "-B",
                str(script),
                "--process",
                str(ROOT / "library_generation/examples/process.json"),
                "--exclude",
                *excludes,
            ]
            first, second = directory / "first.samples", directory / "second.samples"
            result = subprocess.run(
                command + ["--output", str(first)], capture_output=True, text=True
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            lines = first.read_text().splitlines()
            self.assertGreater(len(lines), 32)
            Path(excludes[1]).write_text(lines[0] + "\t0.1\n")
            result = subprocess.run(
                command + ["--output", str(second)], capture_output=True, text=True
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(second.read_text().splitlines(), lines[1:])
            report = json.loads(second.with_suffix(".json").read_text())
            self.assertEqual(report["seed"], 2026110302)
            self.assertEqual(report["excluded"], 1)

    def test_process_export_preserves_etch_values_and_nominal_width(self):
        with tempfile.TemporaryDirectory(prefix="ircx process ") as t:
            directory = Path(t)
            dump = directory / "process.txt"
            dump.write_text(
                "IRCX_PROCESS_V1\nL M1 0.1 0.2 0.3 0.4\nE M1 2 2 0.1 0.5 0.2 1.0 0.001 0.002 0.003 0.004\n"
            )
            widths = directory / "widths.txt"
            widths.write_text("M1 0.15\n")
            output = directory / "process.json"
            result = subprocess.run(
                [
                    sys.executable,
                    "-B",
                    str(ROOT / "library_generation/generate.py"),
                    "process-json",
                    "--dump",
                    str(dump),
                    "--width-map",
                    str(widths),
                    "--output",
                    str(output),
                ],
                capture_output=True,
                text=True,
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            layer = json.loads(output.read_text())["layers"][0]
            self.assertEqual(layer["width"], 0.15)
            self.assertEqual(layer["wmin"], 0.1)
            self.assertEqual(
                layer["etch"],
                [
                    {
                        "width": [0.1, 0.5],
                        "gap": [0.2, 1.0],
                        "values": [[0.001, 0.002], [0.003, 0.004]],
                    }
                ],
            )

    def test_sample_families_are_portable_and_output_cannot_be_overwritten(self):
        cli = ROOT / "library_generation/generate.py"
        self.assertTrue(cli.is_file(), "portable sampling CLI is missing")
        with tempfile.TemporaryDirectory(prefix="ircx samples ") as t:
            directory = Path(t)
            process = directory / "process.json"
            process.write_text(
                json.dumps(
                    {
                        "window": 8.0,
                        "layers": [
                            {
                                "name": "M1",
                                "width": 0.1,
                                "wmin": 0.1,
                                "smin": 0.1,
                                "bottom": 0.2,
                                "top": 0.3,
                                "etch": [],
                            },
                            {
                                "name": "M2",
                                "width": 0.1,
                                "wmin": 0.1,
                                "smin": 0.1,
                                "bottom": 0.5,
                                "top": 0.6,
                                "etch": [],
                            },
                        ],
                    }
                )
            )
            out = directory / "samples with spaces"
            command = [
                sys.executable,
                "-B",
                str(cli),
                "sample",
                "--process",
                str(process),
                "--output",
                str(out),
                "--count",
                "1",
                "--validation-count",
                "1",
            ]
            result = subprocess.run(command, cwd=directory, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            base = (out / "base.samples").read_text().splitlines()
            finite = (out / "finite.samples").read_text().splitlines()
            # Two layers, four base vertical contexts x sixteen neighbor counts.
            self.assertEqual(len(base), 64)
            # Only the two unblocked adjacent-layer contexts admit a parallel wire.
            self.assertEqual(len(finite), 32)
            self.assertEqual(base, sorted(set(base)))
            validation = (out / "base.validation.samples").read_text().splitlines()
            self.assertFalse(set(base) & set(validation))
            before = (out / "base.samples").read_bytes()
            result = subprocess.run(command, cwd=directory, capture_output=True, text=True)
            self.assertNotEqual(result.returncode, 0)
            self.assertEqual((out / "base.samples").read_bytes(), before)


if __name__ == "__main__":
    unittest.main()
