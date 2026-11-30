"""Paper input integrity must be checked before extraction starts."""

import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class PaperDataTests(unittest.TestCase):
    def api(self):
        script = ROOT / "tools/paper_data.py"
        self.assertTrue(script.is_file(), "paper dataset verifier is missing")
        spec = importlib.util.spec_from_file_location("paper_data", script)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        return module

    def fixture(self, root):
        data = b"VERSION 5.8 ;\nDESIGN tiny ;\nEND DESIGN\n"
        (root / "tiny.def").write_bytes(data)
        manifest = {
            "schema": 1,
            "files": {
                "tiny.def": {
                    "bytes": len(data),
                    "sha256": hashlib.sha256(data).hexdigest(),
                    "role": "def",
                }
            },
        }
        (root / "manifest.json").write_text(json.dumps(manifest))
        return manifest

    def test_changed_input_is_rejected(self):
        api = self.api()
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.fixture(root)
            self.assertEqual(api.verify_data(root)["verified_files"], 1)
            (root / "tiny.def").write_text("corrupted design\n")
            with self.assertRaisesRegex(ValueError, "tiny.def"):
                api.verify_data(root)

    def test_missing_input_is_rejected(self):
        api = self.api()
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.fixture(root)
            (root / "tiny.def").unlink()
            with self.assertRaisesRegex(ValueError, "tiny.def"):
                api.verify_data(root)

    def test_manifest_cannot_escape_dataset_or_follow_symlink(self):
        api = self.api()
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "data"
            root.mkdir()
            manifest = self.fixture(root)
            entry = manifest["files"]["tiny.def"]
            (root / "link.def").symlink_to(root / "tiny.def")
            for name in ("../tiny.def", str(root / "tiny.def"), "link.def"):
                with self.subTest(name=name):
                    manifest["files"] = {name: entry}
                    (root / "manifest.json").write_text(json.dumps(manifest))
                    with self.assertRaises(ValueError):
                        api.verify_data(root)


if __name__ == "__main__":
    unittest.main()
