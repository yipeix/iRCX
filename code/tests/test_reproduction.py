"""Reproduction must stop on changed process inputs and failed subprocesses."""

import hashlib
import importlib.util
from pathlib import Path
import sys
import tempfile
import subprocess
import time
import unittest

ROOT = Path(__file__).resolve().parents[1]


class ReproductionTests(unittest.TestCase):
    def setUp(self):
        path = ROOT / "tools/reproduce.py"
        self.assertTrue(path.is_file(), "one-command reproduction runner is missing")
        sys.path.insert(0, str(ROOT / "tools"))
        spec = importlib.util.spec_from_file_location("reproduce", path)
        self.api = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(self.api)
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def test_process_files_are_found_by_content_and_mismatches_fail(self):
        digest = hashlib.sha256(b"original process\n").hexdigest()
        catalog = {
            "files": {digest: {"name": "process.itf", "bytes": 17}},
            "cases": {"tiny": {"lefs": [digest], "itf": digest, "mapping": digest}},
        }
        with self.assertRaisesRegex(ValueError, "process.itf"):
            self.api.resolve_process([self.root], catalog, ["tiny"])
        (self.root / "process.itf").write_bytes(b"original process\n")
        resolved = self.api.resolve_process([self.root], catalog, ["tiny"])
        self.assertEqual(resolved[digest], str((self.root / "process.itf").resolve()))
        (self.root / "process.itf").write_bytes(b"modified process\n")
        with self.assertRaisesRegex(ValueError, "process.itf"):
            self.api.resolve_process([self.root], catalog, ["tiny"])

    def test_failure_is_not_published_as_success_and_log_is_retained(self):
        log = self.root / "stage.log"
        with self.assertRaises(RuntimeError):
            self.api.run_stage(
                [sys.executable, "-c", "print('solver failed'); raise SystemExit(7)"],
                log,
                self.root,
                None,
                30,
            )
        self.assertIn("solver failed", log.read_text())

    def test_existing_output_is_preserved(self):
        output = self.root / "old output"
        output.mkdir()
        sentinel = output / "result.json"
        sentinel.write_text("previous result")
        with self.assertRaises(FileExistsError):
            self.api.new_output(output, ROOT)
        self.assertEqual(sentinel.read_text(), "previous result")
        with self.assertRaises(ValueError):
            self.api.new_output(ROOT / "new-output", ROOT)

    def test_timeout_stops_descendant_tools_before_they_can_write(self):
        marker = self.root / "late-output.txt"
        child = f"import time; from pathlib import Path; time.sleep(0.6); Path({str(marker)!r}).write_text('orphan')"
        wrapper = f"import subprocess,sys,time; subprocess.Popen([sys.executable,'-c',{child!r}]); time.sleep(10)"
        with self.assertRaises(subprocess.TimeoutExpired):
            self.api.run_stage(
                [sys.executable, "-c", wrapper], self.root / "timeout.log", self.root, None, 0.2
            )
        time.sleep(0.8)
        self.assertFalse(marker.exists(), "timed-out descendant continued writing")


if __name__ == "__main__":
    unittest.main()
