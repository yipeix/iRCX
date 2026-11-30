"""The packaging gate must reject target-conditioned or incomplete sample sets."""

import json, tempfile, unittest, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from sampling import sample_sections
from pack import package


class PreparationTest(unittest.TestCase):
    def test_invalid_coefficients_do_not_leave_a_table(self):
        process = dict(
            window=8.0,
            layers=[dict(name="M1", width=0.1, wmin=0.1, smin=0.1, bottom=0.2, top=0.3, etch=[])],
        )
        with tempfile.TemporaryDirectory() as t:
            d = Path(t)
            p = d / "process.json"
            p.write_text(json.dumps(process))
            rows = sample_sections(process, 2026102601, 1)
            table = d / "samples.table"
            output = d / "bad.captab"
            for value in ["nan", "-0.1", "F"]:
                table.write_text("".join(k + "\t" + value + "\n" for k in rows))
                with self.assertRaises(ValueError):
                    package(p, table, output, 1)
                self.assertFalse(output.exists(), "an invalid library must not remain on disk")

    def test_process_only_rows_accepted_and_foreign_rows_rejected(self):
        process = dict(
            window=8.0,
            layers=[dict(name="M1", width=0.1, wmin=0.1, smin=0.1, bottom=0.0, top=0.1, etch=[])],
        )
        with tempfile.TemporaryDirectory() as t:
            d = Path(t)
            p = d / "process.json"
            p.write_text(json.dumps(process))
            rows = sample_sections(process, 2026102601, 1)
            table = d / "samples.table"
            table.write_text(
                "".join(
                    k + "\t" + " ".join([".1"] * (1 + int(k.split()[5]) + int(k.split()[6]))) + "\n"
                    for k in rows
                )
            )
            package(p, table, d / "valid.captab", 1)
            self.assertTrue((d / "valid.captab").exists())
            table.write_text("M1 SUBSTRATE - 1000 123 0 0\t.1\n")
            with self.assertRaisesRegex(ValueError, "predetermined"):
                package(p, table, d / "bad.captab", 1)
            self.assertFalse((d / "bad.captab").exists())


if __name__ == "__main__":
    unittest.main()
