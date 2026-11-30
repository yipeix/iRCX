"""Package a process-only field-solver table, without any target-layout interface."""

import argparse, hashlib, json, math, time
from pathlib import Path
from sampling import sample_sections

SAMPLE_SEED = 2026102601


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def package(process_path, coefficients_path, output, samples_per_family=128):
    process = json.loads(process_path.read_text())
    # Enforce process-derived keys instead of trusting a table filename.
    expected = sample_sections(process, SAMPLE_SEED, samples_per_family)
    lines = coefficients_path.read_text().splitlines()
    keys = [line.split("\t", 1)[0] for line in lines]
    if keys != expected:
        raise ValueError("coefficients must cover the predetermined process-only sample sequence")
    for line in lines:
        key, values = line.split("\t")
        fields = key.split()
        caps = list(map(float, values.split()))
        if (
            len(caps) != 1 + int(fields[5]) + int(fields[6])
            or not all(math.isfinite(v) and v >= 0 for v in caps)
            or sum(caps) <= 0
        ):
            raise ValueError("requires finite, physical, complete characterized coefficients")
    count = len(lines)
    if output.exists():
        raise ValueError("refusing to replace a frozen library")
    with output.open("x") as f:
        f.write(
            "IRCX_CAP_TABLE_V1\n"
            + str(process["window"])
            + " "
            + str(len(process["layers"]))
            + "\n"
        )

        def numbers(a):
            return " ".join(format(float(v), ".17g") for v in a)

        for l in process["layers"]:
            f.write(
                l["name"]
                + " "
                + numbers(l[k] for k in ["width", "wmin", "smin", "bottom", "top"])
                + " "
                + str(len(l.get("etch", [])))
                + "\n"
            )
            for e in l.get("etch", []):
                f.write(str(len(e["width"])) + " " + str(len(e["gap"])) + "\n")
                f.write(
                    numbers(e["width"])
                    + "\n"
                    + numbers(e["gap"])
                    + "\n"
                    + numbers(v for row in e["values"] for v in row)
                    + "\n"
                )
        f.write(str(count) + "\n")
        for line in lines:
            f.write(line + "\n")
        f.write("END\n")
    manifest = dict(
        format="IRCX_CAP_TABLE_V1",
        rows=count,
        process=str(process_path),
        process_sha256=sha(process_path),
        coefficients=str(coefficients_path),
        coefficients_sha256=sha(coefficients_path),
        library=str(output),
        library_sha256=sha(output),
        target_designs_used=False,
        reference_capacitances_used=False,
        neural_network_used=False,
        interpolation=dict(
            method="bounded local affine log-coefficient interpolation",
            neighbors=64,
            ridge=1e-4,
            distance_power=3,
        ),
        samples_per_family=samples_per_family,
        sample_seed=SAMPLE_SEED,
        prepared_at=time.time(),
    )
    output.with_suffix(".json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(count, manifest["library_sha256"])


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("process", type=Path)
    p.add_argument("coefficients", type=Path)
    p.add_argument("output", type=Path)
    p.add_argument("--samples-per-family", type=int, default=128)
    a = p.parse_args()
    package(a.process, a.coefficients, a.output, a.samples_per_family)
