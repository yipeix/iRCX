"""End-to-end software contract using explicitly synthetic protocol values."""

import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "library_generation"))
from source_identity import source_identity


def main():
    binaries = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="captab pipeline with spaces ") as t:
        work = Path(t)
        build = work / "build"
        (build / "library_generation").mkdir(parents=True)
        for name in ["process_dump", "base_characterize", "paired_characterize"]:
            (build / "library_generation" / name).symlink_to(binaries / name)
        (build / "build-info.json").write_text(
            json.dumps(
                {
                    "compiled_source_sha256": source_identity(ROOT, True)["sha256"],
                    "protocol_test_only": True,
                }
            )
        )
        provider = work / "protocol fixture provider"
        provider.write_text(
            "#!/usr/bin/env python3\nimport json,sys\nfrom pathlib import Path\n"
            "n=json.loads(Path(sys.argv[1]).read_text())['observed_count']\n"
            "Path(sys.argv[2]).write_text(json.dumps({'schema':1,'capacitance_unit':'fF/um',"
            "'converged':True,'maxwell_row':[.2+.01*(n-1)]+[-.01]*(n-1)}))\n"
        )
        provider.chmod(0o755)
        config = work / "provider.json"
        config.write_text(json.dumps({"backend": "private", "executable": str(provider)}))
        command = [
            "bash",
            str(ROOT / "run.sh"),
            "--build-dir",
            str(build),
            "--itf",
            str(ROOT / "library_generation/examples/synthetic.itf"),
            "--width-map",
            str(ROOT / "library_generation/examples/nominal_widths.map"),
            "--solver-config",
            str(config),
            "--samples-per-family",
            "1",
            "--validation-count",
            "1",
            "--threads",
            "2",
        ]
        output = work / "successful run"
        result = subprocess.run([*command, "--output", str(output)], capture_output=True, text=True)
        if result.returncode:
            raise AssertionError(result.stdout + result.stderr)
        record = json.loads((output / "run.json").read_text())
        if record["status"] != "complete" or record["paper_results_reproduced"]:
            raise AssertionError(record)
        for name, digest in record["libraries"].items():
            if hashlib.sha256((output / "library" / name).read_bytes()).hexdigest() != digest:
                raise AssertionError("library digest differs")
        if set(record["libraries"]) != {"patterns.captab", "finite.captab"}:
            raise AssertionError("expected both tables")
        repeated = subprocess.run([*command, "--output", str(output)], capture_output=True)
        if repeated.returncode == 0:
            raise AssertionError("existing output was overwritten")
        provider.write_text("#!/bin/sh\nexit 42\n")
        failed = work / "failed run"
        result = subprocess.run([*command, "--output", str(failed)], capture_output=True)
        if result.returncode == 0 or (failed / "library").exists():
            raise AssertionError("failed field solves published a library")
        if json.loads((failed / "run.json").read_text())["status"] != "failed":
            raise AssertionError("failure status was not retained")
    print("Pipeline success, hashes, overwrite protection and failure publication checks passed")


if __name__ == "__main__":
    main()
