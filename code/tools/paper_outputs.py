#!/usr/bin/env python3
"""Verify complete SPEF outputs against the adopted paper run, without solver code.

Identity excludes only DATE/VENDOR metadata and the name backslash escapes stripped
by the original paper analysis. Every RC value, unit, connection and remaining line
is included. This is stricter than a comparison of aggregate capacitance metrics.
"""

import argparse
import hashlib
import json
import math
from pathlib import Path


def spef_identity(path):
    digest = hashlib.sha256()
    nets = resistors = capacitors = 0
    in_net = False
    section = None
    unit_seen = False

    def value(token):
        result = float(token)
        if not math.isfinite(result) or result < 0:
            raise ValueError(f"invalid nonnegative SPEF value: {token}")
        return result

    with Path(path).open(encoding="utf-8") as stream:
        for line in stream:
            fields = line.split()
            if fields and fields[0] in ("*DATE", "*VENDOR"):
                continue
            digest.update((line.rstrip("\r\n").replace("\\", "") + "\n").encode())
            if not fields or fields[0].startswith("//"):
                continue
            if "//" in fields:
                fields = fields[: fields.index("//")]
            tag = fields[0]
            if tag == "*C_UNIT":
                if value(fields[1]) == 0 or fields[2].upper() not in ("FF", "PF"):
                    raise ValueError("unsupported SPEF capacitance unit")
                unit_seen = True
            elif tag == "*D_NET":
                if in_net or not unit_seen:
                    raise ValueError("nested net or missing SPEF units")
                value(fields[2])
                nets += 1
                in_net = True
                section = None
            elif tag == "*END":
                if not in_net:
                    raise ValueError("SPEF END outside a net")
                in_net = False
                section = None
            elif tag in ("*CAP", "*RES", "*CONN"):
                if not in_net:
                    raise ValueError("SPEF section outside a net")
                section = tag
            elif in_net and section in ("*CAP", "*RES") and not tag.startswith("*"):
                if (section == "*RES" and len(fields) != 4) or (
                    section == "*CAP" and len(fields) not in (3, 4)
                ):
                    raise ValueError("invalid SPEF RC record")
                value(fields[-1])
                resistors += section == "*RES"
                capacitors += section == "*CAP"
    if in_net or not nets:
        raise ValueError("truncated or empty SPEF")
    return {
        "sha256": digest.hexdigest(),
        "nets": nets,
        "resistors": resistors,
        "capacitance_records": capacitors,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("spef", type=Path)
    parser.add_argument("--expected", type=Path)
    parser.add_argument("--case")
    args = parser.parse_args()
    result = spef_identity(args.spef)
    if args.expected:
        expected = json.loads(args.expected.read_text())["cases"][args.case]["spef_identity"]
        if result != expected:
            raise ValueError(f"paper SPEF differs: actual={result}, expected={expected}")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
