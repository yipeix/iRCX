"""Reject nonphysical field labels; never filter by interpolation or target error."""

import math


def rejection_reasons(base, absolute, correction, tolerance=0.01):
    if correction is None or not base or not absolute:
        return ["solver_failure"]
    if len(absolute) != len(base) + 1 or len(correction) != len(absolute):
        raise ValueError("field output dimensions differ")
    if not all(math.isfinite(v) and v >= 0 for v in base + absolute + correction):
        return ["invalid_coefficient"]
    total = sum(base)
    if total <= 0:
        return ["invalid_baseline_total"]
    actual = [b * r for b, r in zip(base, correction)] + [correction[-1]]
    reasons = []
    if sum(absolute) < (1 - tolerance) * total:
        reasons.append("raw_total_decrease")
    if sum(actual) < (1 - tolerance) * total:
        reasons.append("stored_total_decrease")
    if sum(abs(a - c) for a, c in zip(absolute, actual)) > tolerance * total:
        reasons.append("large_clipping_change")
    return reasons
