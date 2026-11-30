"""Pure, deterministic geometry sampling with no target-design inputs."""

from dataclasses import dataclass
import math
import random


@dataclass(eq=True)
class Section:
    master: str
    lower: str
    upper: str
    width: float
    left: list
    right: list


def parse_key(key):
    f = key.split()
    if len(f) < 7:
        raise ValueError("incomplete geometry key")
    dbu, width = map(float, f[3:5])
    nl, nr = map(int, f[5:7])
    if not (math.isfinite(dbu) and dbu > 0 and math.isfinite(width) and width > 0):
        raise ValueError("invalid geometry scale or width")
    if not (0 <= nl <= 3 and 0 <= nr <= 3) or len(f) != 7 + 2 * (nl + nr):
        raise ValueError("invalid neighbor count")
    bounds = [float(v) / dbu for v in f[7:]]
    if not all(math.isfinite(v) for v in bounds):
        raise ValueError("nonfinite boundary")
    sides = [
        list(zip(bounds[: 2 * nl : 2], bounds[1 : 2 * nl : 2])),
        list(zip(bounds[2 * nl :: 2], bounds[2 * nl + 1 :: 2])),
    ]
    width /= dbu
    for side, wires in enumerate(sides):
        edge = (-0.5 if side == 0 else 0.5) * width
        for a, b in wires:
            if a >= b or (b >= edge if side == 0 else a <= edge):
                raise ValueError("touching, overlapping or unordered neighbors")
            edge = a if side == 0 else b
    return Section(f[0], f[1], f[2], width, *sides)


def make_key(section):
    scale = 1000000
    fields = [
        section.master,
        section.lower,
        section.upper,
        str(scale),
        f"{section.width*scale:.12g}",
        str(len(section.left)),
        str(len(section.right)),
    ]
    fields += [f"{x*scale:.12g}" for a, b in section.left + section.right for x in (a, b)]
    return " ".join(fields)


def width_bounds(layer):
    return 0.5 * min(layer["wmin"], layer["width"]), max(8.0, 4 * layer["width"])


def validate_process(process):
    layers = process["layers"]
    if not layers or not math.isfinite(process["window"]) or process["window"] <= 0:
        raise ValueError("invalid process/window")
    names = set()
    for layer in layers:
        if layer["name"] in names:
            raise ValueError("duplicate layer")
        names.add(layer["name"])
        for k in ("width", "wmin", "smin"):
            if not math.isfinite(layer[k]) or layer[k] <= 0:
                raise ValueError("invalid technology dimension")
        if not math.isfinite(layer["bottom"]) or not layer["top"] > layer["bottom"]:
            raise ValueError("invalid layer height")


def sample_sections(process, seed, count):
    validate_process(process)
    if count < 1:
        raise ValueError("positive sample count required")
    rng = random.Random(seed)
    names = [layer["name"] for layer in process["layers"]]
    window = process["window"]
    result = set()

    def logdraw(a, b):
        return math.exp(rng.uniform(math.log(a), math.log(b)))

    for m, layer in enumerate(process["layers"]):
        wlo, whi = width_bounds(layer)
        glo = 0.25 * layer["smin"]
        if glo >= window:
            raise ValueError("minimum spacing exceeds the window")
        for lower in ["SUBSTRATE"] + names[:m]:
            for upper in ["-"] + names[m + 1 :]:
                for nl in range(4):
                    for nr in range(4):
                        for sample in range(count):
                            nominal = sample % 2 == 0

                            def draw_width():
                                if nominal or rng.random() < 0.2:
                                    return layer["width"]
                                return logdraw(wlo, whi)

                            width = draw_width()
                            sides = []
                            for side, n in enumerate((nl, nr)):
                                for attempt in range(10000):
                                    wires = []
                                    offset = 0.0
                                    for j in range(n):
                                        gap = logdraw(glo, window)
                                        w = draw_width()
                                        offset += gap
                                        if offset > window:
                                            break
                                        near = width / 2 + offset
                                        wires.append(
                                            (-near - w, -near) if side == 0 else (near, near + w)
                                        )
                                        offset += w
                                    if len(wires) == n:
                                        sides.append(wires)
                                        break
                                else:
                                    raise ValueError(
                                        "sampling domain cannot support requested count"
                                    )
                            s = Section(names[m], lower, upper, width, *sides)
                            key = make_key(s)
                            parse_key(key)
                            result.add(key)
    return sorted(result)
