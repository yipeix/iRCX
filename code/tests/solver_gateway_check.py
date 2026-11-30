"""Exercise the compiled gateway with protocol fixtures, never field measurements."""

import json
import math
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def main():
    driver = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="captab gateway with spaces ") as t:
        work = Path(t)
        provider = work / "protocol fixture provider"
        provider.write_text(
            "#!/usr/bin/env python3\nimport json,sys\nfrom pathlib import Path\n"
            "request=json.loads(Path(sys.argv[1]).read_text())\n"
            "assert request['observed_count']==2 and len(request['conductors'])==3\n"
            "Path(sys.argv[2]).write_text(json.dumps({'schema':1,'capacitance_unit':'fF/um',"
            "'converged':True,'maxwell_row':[.2,-.03]}))\n"
        )
        provider.chmod(0o755)
        config = work / "config with spaces.json"
        config.write_text(
            json.dumps(
                {"backend": "private", "executable": str(provider), "work_dir": str(work / "cases")}
            )
        )
        requests = work / "request.samples"
        requests.write_text("M1 SUBSTRATE M2 1000000 100000 0 1 200000 300000\n")
        output = work / "coefficients.table"
        env = {
            **os.environ,
            "CAPTAB_SOLVER_CONFIG": str(config),
            "CAPTAB_SOLVER_ADAPTER": str(ROOT / "library_generation/solve.py"),
            "CAPTAB_PYTHON": sys.executable,
        }
        command = [
            str(driver),
            str(ROOT / "library_generation/examples/synthetic.itf"),
            str(requests),
            str(output),
            "1",
            "1",
        ]
        subprocess.run(command, env=env, check=True)
        values = list(map(float, output.read_text().split("\t")[1].split()))
        if len(values) != 2 or not all(
            math.isclose(a, b, rel_tol=1e-12) for a, b in zip(values, [0.17, 0.03])
        ):
            raise AssertionError(f"Maxwell conversion differs: {values}")
        provider.write_text("#!/bin/sh\nexit 42\n")
        subprocess.run(command, env=env, check=True)
        if output.read_text().split("\t")[1].strip() != "F":
            raise AssertionError("failed provider produced numerical labels")
        if not list((work / "cases").glob("*/failure.json")):
            raise AssertionError("missing retained failure record")
        provider.write_text(
            "#!/usr/bin/env python3\nimport json,sys\nfrom pathlib import Path\n"
            "n=json.loads(Path(sys.argv[1]).read_text())['observed_count']\n"
            "row=[.1]+[-.100000005/(n-1)]*(n-1) if n>1 else [.1]\n"
            "Path(sys.argv[2]).write_text(json.dumps({'schema':1,'capacitance_unit':'fF/um',"
            "'converged':True,'maxwell_row':row}))\n"
        )
        fallback_output = work / "fallback.captab"
        fallback = subprocess.run(
            [
                str(Path(sys.argv[2]).resolve()),
                "--itf",
                str(ROOT / "library_generation/examples/synthetic.itf"),
                "--out",
                str(fallback_output),
                "--family",
                "grid",
                "--ratios",
                "1",
                "--widths",
                "1",
                "--dummy",
                "-1",
                "--etch",
                "0",
                "--scaled",
                "0",
                "--physical-scale",
                "1",
                "--threads",
                "2",
                "--width-map",
                str(ROOT / "library_generation/examples/nominal_widths.map"),
            ],
            env=env,
            capture_output=True,
            text=True,
        )
        if fallback.returncode == 0 or fallback_output.exists():
            raise AssertionError("fallback published a negative reduced ground coefficient")
    print("Gateway protocol, units, grounded context, paths with spaces and failure checks passed")


if __name__ == "__main__":
    main()
