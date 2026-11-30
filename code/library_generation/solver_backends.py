"""External solver adapters. All returned entries have units fF/um.

SPDX-License-Identifier: BSD-3-Clause
Copyright (c) 2026 Yipei Xu
"""

import math
import re
from solver_geometry import validate_section, write_raphael, write_fastercap


def validate_maxwell(row, count):
    if len(row) != count or not all(math.isfinite(x) for x in row):
        raise ValueError("missing, nonfinite or incorrectly sized Maxwell row")
    if row[0] <= 0 or any(x > 0 for x in row[1:]):
        raise ValueError("nonphysical Maxwell diagonal or mutual sign")
    if sum(row) < -5e-6 * sum(abs(x) for x in row):
        raise ValueError("negative reference-ground capacitance")
    return row


def _screen_matrix(matrix, diagnostics=None):
    n = len(matrix)
    if any(len(row) != n or not all(math.isfinite(x) for x in row) for row in matrix):
        raise ValueError("incomplete or nonfinite capacitance matrix")
    # Only the target row enters characterization, as in the original solver
    # contract. Preserve defects in other computed rows as diagnostics, not
    # as target labels or replacements for measured target coefficients.
    validate_maxwell(matrix[0], n)
    auxiliary = []
    for i in range(1, n):
        try:
            validate_maxwell([matrix[i][i]] + [matrix[i][j] for j in range(n) if j != i], n)
        except ValueError:
            auxiliary.append(i)
    if diagnostics is not None:
        diagnostics["accepted_quantity"] = "target Maxwell row only"
        diagnostics["auxiliary_nonphysical_rows"] = auxiliary


def parse_raphael(text, count, diagnostics=None):
    blocks = list(
        re.finditer(r"\*\*\* CAPACITANCE \[Farad / \(([^)]+)\)\] CALCULATION[^\n]*\n", text)
    )
    if not blocks:
        raise ValueError("Raphael did not report a capacitance matrix")
    block = blocks[-1]
    unit = block[1].replace(" ", "")
    if unit not in {"1e-06*m", "1e-6*m", "1.0e-06*m"}:
        raise ValueError("unexpected Raphael output unit: " + unit)
    lines = [line.split() for line in text[block.end() :].splitlines() if line.strip()]
    if not lines:
        raise ValueError("incomplete Raphael matrix")
    names = [f"w{i}" for i in range(count)]
    header = lines[0]
    if len(header) != count or set(header) != set(names):
        raise ValueError("Raphael matrix columns do not match the requested conductors")
    rows = {}
    for fields in lines[1 : count + 1]:
        if len(fields) != count + 1 or fields[0] not in names or fields[0] in rows:
            raise ValueError("incomplete or duplicate Raphael matrix row")
        rows[fields[0]] = [float(x) * 1e15 for x in fields[1:]]
    if set(rows) != set(names):
        raise ValueError("incomplete Raphael matrix")
    matrix = [[rows[name][header.index(column)] for column in names] for name in names]
    _screen_matrix(matrix, diagnostics)
    return matrix[0]


def parse_fastercap(text, count, accuracy, diagnostics=None):
    matches = list(re.finditer(r"(?m)^Dimension\s+(\d+)\s+x\s+(\d+)\s*$", text))
    if not matches:
        raise ValueError("FasterCap did not report a matrix")
    last = matches[-1]
    if int(last[1]) != count or int(last[2]) != count:
        raise ValueError("FasterCap matrix dimension differs; check reference conductor")
    lines = text[last.end() :].strip().splitlines()
    rows, names = [], []
    for line in lines[:count]:
        fields = line.split()
        if len(fields) != count + 1:
            raise ValueError("incomplete FasterCap final matrix")
        name = re.search(r"(?:^|_)w(\d+)$", fields[0])
        if name is None:
            raise ValueError("unrecognized FasterCap conductor name: " + fields[0])
        names.append(int(name[1]))
        rows.append([float(x) * 1e9 for x in fields[1:]])
    if sorted(names) != list(range(count)):
        raise ValueError("FasterCap matrix conductor identities differ")
    remaining = "\n".join(lines[count:])
    changes = re.findall(r"Weighted Frobenius[^\n]*:\s*([-+\deE.]+)", remaining)
    if (
        not changes
        or not math.isfinite(float(changes[-1]))
        or not 0 <= float(changes[-1]) <= accuracy
    ):
        raise ValueError("FasterCap final iteration did not reach the requested tolerance")
    matrix = [[rows[names.index(i)][names.index(j)] for j in range(count)] for i in range(count)]
    _screen_matrix(matrix, diagnostics)
    return matrix[0]
