"""A 10-um centerline plus two 0.05-um ends gives 2.02 fF at 0.2 fF/um.

The table is a software fixture, not a field-solver measurement.
"""

import json
import math
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def main():
    executable = Path(sys.argv[1]).resolve()
    if not executable.is_file():
        raise AssertionError("standalone full-chip executable is missing")
    with tempfile.TemporaryDirectory(prefix="paper extraction with spaces ") as tmp:
        root = Path(tmp)
        (root / "process.itf").write_text(
            "TECHNOLOGY = SYNTHETIC\nBACKGROUND_ER = 1\nHALF_NODE_SCALE_FACTOR = 1\n"
            "DIELECTRIC top { THICKNESS = 1 ER = 1 }\n"
            "CONDUCTOR M1 { THICKNESS = 0.1 WMIN = 0.1 SMIN = 0.1 RPSQ = 1 }\n"
            "DIELECTRIC bottom { THICKNESS = 1 ER = 1 }\n"
        )
        (root / "mapping.map").write_text("M1 M1\n")
        (root / "legacy.captab").write_text("A M1 OVER SUBSTRATE\n1 0 0.1\n")
        (root / "patterns.captab").write_text(
            "IRCX_CAP_TABLE_V1\n8 1\nM1 0.1 0.1 0.1 1 1.1 0\n1\n"
            "M1 SUBSTRATE - 1000000 100000 0 0\t0.2\nEND\n"
        )
        (root / "grid.captab").write_text("P M1 SUBSTRATE - 0.1\n-1 -1 0.2 0 0\n")
        header = {
            "type": "header",
            "schema": 1,
            "design": "tiny",
            "dbu_per_micron": 1000,
            "die": [0, 0, 20000, 20000],
            "layers": [
                {
                    "id": 1,
                    "name": "M1",
                    "kind": "routing",
                    "width": 100,
                    "horizontal": True,
                    "tracks": [0, 100, 201, 0, 100, 201],
                }
            ],
            "ports": [["IN", "I"], ["OUT", "O"]],
            "instances": [],
        }
        net = {
            "type": "net",
            "name": "signal",
            "pins": [
                {
                    "name": "IN",
                    "driver": True,
                    "input": True,
                    "output": False,
                    "rectangles": [[1, 950, 950, 1050, 1050]],
                },
                {
                    "name": "OUT",
                    "driver": False,
                    "input": False,
                    "output": True,
                    "rectangles": [[1, 10950, 950, 11050, 1050]],
                },
            ],
            "segments": [[1, 1000, 1000, 11000, 1000, 950, 950, 11050, 1050]],
            "patches": [],
            "vias": [],
        }
        layout = root / "layout.jsonl"
        layout.write_text(
            "\n".join(map(json.dumps, [header, net, {"type": "end", "nets": 1}])) + "\n"
        )
        config = {
            "thread_num": 2,
            "output": "output",
            "report_geometry": True,
            "mapping_file": "mapping.map",
            "corners": [
                {
                    "name": "typical",
                    "temperature": [25],
                    "itf_file": "process.itf",
                    "captab_file": "legacy.captab",
                }
            ],
        }
        (root / "config.json").write_text(json.dumps(config))
        env = {k: v for k, v in os.environ.items() if not k.startswith(("IRCX_", "OMP_"))}
        env.update(
            IRCX_MULTI_MODE="prebuilt",
            IRCX_MULTI_RANK="3",
            IRCX_INTERPOLATION="linear",
            IRCX_CROSS_CONTEXT="pixel",
            IRCX_PATTERN_ASSEMBLY="reciprocal_physical_ground",
            IRCX_PATTERN_TABLE=str(root / "patterns.captab"),
            IRCX_PATTERN_GRID=str(root / "grid.captab"),
            OMP_NUM_THREADS="2",
        )
        result = subprocess.run(
            [str(executable), "--config", str(root / "config.json"), "--layout", str(layout)],
            cwd=root,
            env=env,
            capture_output=True,
            text=True,
        )
        if result.returncode:
            raise AssertionError(result.stdout + result.stderr)
        output = root / "output/tiny_typical_25C.spef"
        text = output.read_text()
        unit = re.search(r"\*C_UNIT\s+(\S+)\s+(\S+)", text)
        factor = float(unit[1]) * {"PF": 1000, "FF": 1}[unit[2]]
        totals = re.findall(r"^\*D_NET\s+\S+\s+(\S+)", text, re.M)
        assert len(totals) == 1 and math.isclose(
            float(totals[0]) * factor, 2.02, rel_tol=1e-7
        ), totals
        assert "*CONN" in text and "*RES" in text and "*CAP" in text
        # A full filesystem must produce a failing exit status, even for buffered writes.
        if Path("/dev/full").exists():
            output.unlink()
            output.symlink_to("/dev/full")
            failed_write = subprocess.run(
                [str(executable), "--config", str(root / "config.json"), "--layout", str(layout)],
                cwd=root,
                env=env,
                capture_output=True,
            )
            assert failed_write.returncode != 0, "failed SPEF write was reported as success"
        # A truncated layout must not publish a new result.
        layout.write_text(json.dumps(header) + "\n" + json.dumps(net) + "\n")
        config["output"] = "truncated-output"
        (root / "config.json").write_text(json.dumps(config))
        failed = subprocess.run(
            [str(executable), "--config", str(root / "config.json"), "--layout", str(layout)],
            cwd=root,
            env=env,
            capture_output=True,
        )
        assert (
            failed.returncode != 0
            and not (root / "truncated-output/tiny_typical_25C.spef").exists()
        )
    print("Standalone extraction, table units, I/O and truncated-input rejection passed")


if __name__ == "__main__":
    main()
