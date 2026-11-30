"""Catch disclosure through extension tricks, archives, symlinks and extra files."""

import importlib.util
from pathlib import Path
import sys
import subprocess
import tempfile
import unittest
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))


class ReleaseBoundaryTests(unittest.TestCase):
    def scanner(self):
        self.assertIsNotNone(importlib.util.find_spec("release"), "release scanner is missing")
        from release import scan_tree

        return scan_tree

    def test_rejects_compiled_content_even_when_renamed(self):
        scan = self.scanner()
        for name in ("readme.txt", "chip.spef"):
            for payload in (
                b"\x7fELFhidden",
                b"!<arch>\nhidden",
                b"MZhidden",
                b"\xcf\xfa\xed\xfehidden",
                b"*SPEF " + b"a" * (2 << 20) + b"\0hidden",
            ):
                with self.subTest(name=name, payload=payload[:16]), tempfile.TemporaryDirectory() as t:
                    (Path(t) / name).write_bytes(payload)
                    with self.assertRaises(ValueError):
                        scan(Path(t))

    def test_spef_release_preserves_exact_baseline_bytes(self):
        self.scanner()
        from release import archive, make_manifest

        baseline = (
            b'*SPEF "IEEE 1481-1998"\n*DESIGN "chip"\n'
            b'*C_UNIT 1 PF\n*R_UNIT 1 OHM\n'
            b'*D_NET net 0.25\n*CONN\n*P out O\n'
            b'*CAP\n1 out 0.25\n*RES\n*END\n'
        )
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "release"
            root.mkdir()
            (root / "chip.spef").write_bytes(baseline)
            make_manifest(root)
            output = Path(tmp) / "release.zip"
            archive(root, output)
            with zipfile.ZipFile(output) as bundle:
                self.assertEqual(bundle.read("ircx-paper-code/chip.spef"), baseline)

    def test_rejects_solver_source_archives_and_libraries(self):
        scan = self.scanner()
        for name in (
            "FDM2D.cpp",
            "fdm_private.hpp",
            "libfdm.a",
            "plugin.so.1",
            "old.zip",
            "cache.pyc",
        ):
            with self.subTest(name=name), tempfile.TemporaryDirectory() as t:
                (Path(t) / name).write_text("contents", encoding="utf-8")
                with self.assertRaises(ValueError):
                    scan(Path(t))

    def test_rejects_symlink_without_following_it(self):
        scan = self.scanner()
        with tempfile.TemporaryDirectory() as t:
            (Path(t) / "outside").symlink_to("/tmp", target_is_directory=True)
            with self.assertRaises(ValueError):
                scan(Path(t))

    def test_accepts_utf8_text_and_declaration_interface(self):
        scan = self.scanner()
        with tempfile.TemporaryDirectory() as t:
            root = Path(t)
            (root / "README.md").write_text("公开接口和采样代码\n", encoding="utf-8")
            self.assertEqual(scan(root), ["README.md"])

    def test_manifest_rejects_modified_or_additional_files(self):
        self.scanner()
        from release import make_manifest, verify_manifest

        with tempfile.TemporaryDirectory() as t:
            root = Path(t)
            f = root / "README.md"
            f.write_text("original\n", encoding="utf-8")
            make_manifest(root)
            verify_manifest(root)
            f.write_text("changed\n", encoding="utf-8")
            with self.assertRaises(ValueError):
                verify_manifest(root)
            f.write_text("original\n", encoding="utf-8")
            (root / "unexpected.txt").write_text("new\n", encoding="utf-8")
            with self.assertRaises(ValueError):
                verify_manifest(root)

    @unittest.skipUnless(sys.platform == "linux", "Linux memory-limit verification")
    def test_large_def_scan_and_zip_do_not_load_the_whole_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "release"
            root.mkdir()
            with (root / "chip.def").open("wb") as stream:
                for _ in range(80):
                    stream.write(b"x" * (1 << 20))
            script = (
                "import resource,sys; from pathlib import Path; "
                "resource.setrlimit(resource.RLIMIT_AS,(75<<20,75<<20)); "
                f"sys.path.insert(0,{str(ROOT / 'tools')!r}); "
                "from release import make_manifest,archive; "
                "root=Path(sys.argv[1]); make_manifest(root); archive(root,Path(sys.argv[2]))"
            )
            result = subprocess.run(
                [sys.executable, "-B", "-c", script, str(root), str(Path(tmp) / "release.zip")],
                capture_output=True,
                text=True,
            )
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_late_binary_content_in_def_is_rejected(self):
        scan = self.scanner()
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "chip.def").write_bytes(b"a" * (2 << 20) + b"\x00ELF")
            with self.assertRaises(ValueError):
                scan(root)


if __name__ == "__main__":
    unittest.main()
