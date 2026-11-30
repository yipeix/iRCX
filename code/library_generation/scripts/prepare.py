"""Frozen paired-field table from deterministic process-only geometry."""

import hashlib
import json
import os
import subprocess
import time
from pathlib import Path
from finite_sampling import sample_finite, SAMPLE_SEED, VALIDATION_SEED
from field_quality import rejection_reasons

W = Path(__file__).resolve().parents[1]


def sha(p):
    with Path(p).open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def package(process, coefficients, output, count=128):
    if output.exists():
        raise ValueError("refusing to replace a frozen library")
    expected = sample_finite(process, SAMPLE_SEED, count)
    rows = coefficients.read_text().splitlines()
    if [r.split("\t")[0] for r in rows] != expected:
        raise ValueError("not the predetermined process-only sequence")
    valid = []
    rejected = []
    bases = Path(str(coefficients) + ".base").read_text().splitlines()
    absolute = Path(str(coefficients) + ".absolute").read_text().splitlines()
    if len(rows) != len(bases) or len(rows) != len(absolute):
        raise ValueError("incomplete paired field outputs")
    for row, br, ar in zip(rows, bases, absolute):
        key, cv = row.split("\t")
        bk, bv = br.split("\t")
        ak, av = ar.split("\t")
        if key != bk or key != ak:
            raise ValueError("paired field keys differ")
        c = None if cv.strip() == "F" else list(map(float, cv.split()))
        reasons = rejection_reasons(list(map(float, bv.split())), list(map(float, av.split())), c)
        if reasons:
            rejected.append(dict(key=key, reasons=reasons))
        else:
            valid.append(row)
    quarantine = dict(
        planned=len(rows),
        accepted=len(valid),
        rejected=len(rejected),
        tolerance_relative_to_baseline_total=0.01,
        criteria=[
            "failed/nonphysical solve",
            "raw total decreases >1%",
            "stored total decreases >1%",
            "clipping changes coefficients by >1% of baseline total",
        ],
        exclusions=rejected,
        interpolation_errors_used=False,
        target_designs_used=False,
    )
    output.with_suffix(".quarantine.json").write_text(json.dumps(quarantine, indent=2) + "\n")
    if len(rejected) > len(rows) * 0.0001:
        raise ValueError("more than 0.01% of field samples failed numerical consistency")
    rows = valid
    with output.open("x") as f:
        f.write(f'IRCX_FINITE_TABLE_V1\n{process["window"]} {len(process["layers"])}\n')

        def nums(xs):
            return " ".join(format(float(v), ".17g") for v in xs)

        for l in process["layers"]:
            f.write(
                l["name"]
                + " "
                + nums(l[k] for k in ["width", "wmin", "smin", "bottom", "top"])
                + " "
                + str(len(l["etch"]))
                + "\n"
            )
            for e in l["etch"]:
                f.write(f'{len(e["width"])} {len(e["gap"])}\n')
                f.write(
                    nums(e["width"])
                    + "\n"
                    + nums(e["gap"])
                    + "\n"
                    + nums(v for row in e["values"] for v in row)
                    + "\n"
                )
        f.write(str(len(rows)) + "\n" + "\n".join(rows) + "\nEND\n")
