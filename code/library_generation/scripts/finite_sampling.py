"""Technology-only finite parallel sections. No design or reference input."""

import math
import random
from sampling import sample_sections, width_bounds

SAMPLE_SEED = 2026103001
VALIDATION_SEED = 2026103002


def sample_finite(process, seed, count):
    rng = random.Random(seed + 17)
    layers = process["layers"]
    names = [l["name"] for l in layers]
    result = set()
    for key in sample_sections(process, seed, count):
        f = key.split()
        m = names.index(f[0])
        lo = names.index(f[1]) if f[1] != "SUBSTRATE" else -1
        hi = names.index(f[2]) if f[2] != "-" else len(names)
        master_width = float(f[4]) / float(f[3])
        for n in (m - 1, m + 1):
            if not (lo < n < hi and 0 <= n < len(names)):
                continue
            layer = layers[n]
            wlo, whi = width_bounds(layer)
            width = (
                layer["width"]
                if rng.random() < 0.65
                else math.exp(rng.uniform(math.log(wlo), math.log(whi)))
            )
            touching = (master_width + width) / 2
            height = max(
                layers[n]["bottom"] - layers[m]["top"], layers[m]["bottom"] - layers[n]["top"]
            )
            # Include aligned, overlapping, and displaced conductors; log spacing resolves fringe fields.
            choice = rng.random()
            if choice < 0.15:
                offset = 0.0
            elif choice < 0.50:
                offset = rng.uniform(-touching, touching)
            else:
                gap = math.expm1(rng.uniform(0, math.log1p(process["window"] / height))) * height
                offset = (touching + gap) * rng.choice((-1, 1))
            a, b = (offset - width / 2) * 1e6, (offset + width / 2) * 1e6
            result.add(f"{key} | {names[n]} 1000000 {a:.12g} {b:.12g}")
    return sorted(result)
