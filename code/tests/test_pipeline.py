"""Public workflow must fail early and never publish a partial table directory."""

import importlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "library_generation"))


class PipelineTests(unittest.TestCase):
    def test_stale_build_is_rejected(self):
        api = importlib.import_module("pipeline")
        with tempfile.TemporaryDirectory() as t:
            build = Path(t)
            (build / "build-info.json").write_text(json.dumps({"compiled_source_sha256": "old"}))
            with self.assertRaisesRegex(ValueError, "build.sh"):
                api.validate_build(build)

    def test_backend_configuration_resolves_relative_paths(self):
        api = importlib.import_module("pipeline")
        with tempfile.TemporaryDirectory(prefix="captab config ") as t:
            path = Path(t)
            binary = path / "my solver"
            binary.write_text("#!/bin/sh\nexit 1\n")
            binary.chmod(0o755)
            config = path / "backend.json"
            config.write_text(json.dumps({"backend": "fastercap", "executable": "./my solver"}))
            actual = api.load_backend(config, path / "cases")
            self.assertEqual(actual["executable"], str(binary))
            self.assertEqual(len(actual["executable_sha256"]), 64)

    def test_invalid_or_unavailable_backend_is_rejected(self):
        api = importlib.import_module("pipeline")
        with tempfile.TemporaryDirectory() as t:
            path = Path(t) / "backend.json"
            for backend in ["mock", "fastercap"]:
                path.write_text(json.dumps({"backend": backend, "executable": "./missing"}))
                with self.subTest(backend=backend), self.assertRaises(ValueError):
                    api.load_backend(path, Path(t) / "cases")

    def test_partial_or_nonfinite_base_coefficients_rejected(self):
        api = importlib.import_module("pipeline")
        with tempfile.TemporaryDirectory() as t:
            path = Path(t) / "coefficients.table"
            for values in ["F", "nan", "-0.1", "0.1 0.2"]:
                path.write_text("M1 SUBSTRATE - 1000000 100000 0 0\t" + values + "\n")
                with self.subTest(values=values), self.assertRaises(ValueError):
                    api.check_base_coefficients(path)

    def test_public_entry_points_exist_and_describe_required_inputs(self):
        for script in ["build.sh", "run.sh"]:
            self.assertTrue((ROOT / script).is_file(), script)
            result = subprocess.run(
                ["bash", str(ROOT / script), "--help"], capture_output=True, text=True
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn("--build-dir", result.stdout)


if __name__ == "__main__":
    unittest.main()
