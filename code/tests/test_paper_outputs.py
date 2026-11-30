"""A changed RC value or connection must invalidate a frozen paper output."""

import importlib.util
from pathlib import Path
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class PaperOutputTests(unittest.TestCase):
    def setUp(self):
        path = ROOT / "tools/paper_outputs.py"
        self.assertTrue(path.is_file(), "paper output verifier is missing")
        spec = importlib.util.spec_from_file_location("paper_outputs", path)
        self.module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(self.module)
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.path = Path(self.tmp.name) / "test.spef"
        self.source = (
            '*SPEF "IEEE 1481-1998"\n*DATE "original"\n*VENDOR "author"\n'
            "*C_UNIT 1 FF\n*R_UNIT 1 OHM\n*NAME_MAP\n*1 a\\/b\n"
            "*D_NET *1 2.5\n*CONN\n*P IN I\n*P OUT O\n*CAP\n"
            "1 IN 1.5\n2 OUT 1\n*RES\n1 IN OUT 3 // $w=0.1\n*END\n"
        )

    def fingerprint(self, source):
        self.path.write_text(source)
        return self.module.spef_identity(self.path)

    def test_metadata_and_equivalent_name_escaping_do_not_change_rc_identity(self):
        original = self.fingerprint(self.source)
        changed = self.source.replace('"original"', '"new date"').replace('"author"', '"personal"')
        changed = changed.replace("a\\/b", "a/b")
        self.assertEqual(original, self.fingerprint(changed))
        self.assertEqual(original["nets"], 1)
        self.assertEqual(original["resistors"], 1)

    def test_values_connections_and_units_are_part_of_identity(self):
        original = self.fingerprint(self.source)["sha256"]
        for before, after in [
            ("OUT 1", "OUT 1.1"),
            ("OUT 3", "OUT 4"),
            ("IN OUT 3", "IN NEW 3"),
            ("1 FF", "1 PF"),
        ]:
            with self.subTest(change=after):
                self.assertNotEqual(
                    original, self.fingerprint(self.source.replace(before, after))["sha256"]
                )

    def test_truncation_and_nonfinite_output_are_rejected(self):
        for source in [self.source.replace("*END\n", ""), self.source.replace("2.5", "nan")]:
            with self.subTest(source=source), self.assertRaises(ValueError):
                self.fingerprint(source)


if __name__ == "__main__":
    unittest.main()
