"""LEF/DEF-to-layout adapter, executed inside OpenROAD (not system Python).

The interchange contains integer DBU coordinates. No RC calculation happens here.
"""

import json
import os
from pathlib import Path
import re


def def_net_names(path):
    """Retain declaration order and exclude nets implicitly created by isolated PINS."""
    names = []
    expected = None
    body = False
    terminator = re.compile(r'"(?:\\.|[^"\\])*"|#[^\n]*|;')
    with open(path, encoding="utf-8") as stream:
        for line in stream:
            if expected is None:
                match = re.match(r"\s*NETS\s+(\d+)\s*;", line)
                if not match:
                    continue
                expected = int(match[1])
                line = line[match.end() :]
            while line.strip():
                if body:
                    end = next(
                        (m.end() for m in terminator.finditer(line) if m.group() == ";"), None
                    )
                    if end is None:
                        break
                    line = line[end:]
                    body = False
                else:
                    if re.match(r"\s*END\s+NETS\b", line):
                        if len(names) != expected or len(set(names)) != expected:
                            raise ValueError("DEF NETS declaration count differs or names repeat")
                        return names
                    match = re.match(r"\s*-\s+((?:\\.|[^\s])+)", line)
                    if not match:
                        if line.lstrip().startswith("#"):
                            break
                        raise ValueError("cannot locate a DEF net declaration")
                    names.append(match[1].replace("\\", ""))
                    line = line[match.end() :]
                    body = True
    raise ValueError("missing or truncated DEF NETS section")


def rect(box):
    return [box.xMin(), box.yMin(), box.xMax(), box.yMax()]


def transform_rectangle(box, origin, orientation):
    """Orthogonal LEF macro coordinates to absolute DEF coordinates."""
    transforms = {
        "R0": lambda x, y: (x, y),
        "R90": lambda x, y: (-y, x),
        "R180": lambda x, y: (-x, -y),
        "R270": lambda x, y: (y, -x),
        "MX": lambda x, y: (x, -y),
        "MY": lambda x, y: (-x, y),
        "MXR90": lambda x, y: (y, x),
        "MYR90": lambda x, y: (-y, -x),
    }
    transform = transforms[orientation]
    a = transform(box[0], box[1])
    b = transform(box[2], box[3])
    return [
        min(a[0], b[0]) + origin[0],
        min(a[1], b[1]) + origin[1],
        max(a[0], b[0]) + origin[0],
        max(a[1], b[1]) + origin[1],
    ]


def pin_record(pin, ids, instance=False):
    direction = pin.getIoType()
    boxes = []
    if instance:
        inst = pin.getInst()
        name = inst.getName() + ":" + pin.getMTerm().getName()
        for port in pin.getMTerm().getMPins():
            for box in port.getGeometry():
                layer = box.getTechLayer()
                if layer and layer.getName() in ids:
                    boxes.append(
                        [
                            ids[layer.getName()],
                            *transform_rectangle(rect(box), inst.getOrigin(), inst.getOrient()),
                        ]
                    )
    else:
        name = pin.getName()
        for port in pin.getBPins():
            for box in port.getBoxes():
                layer = box.getTechLayer()
                if layer and layer.getName() in ids:
                    boxes.append([ids[layer.getName()], *rect(box)])
    return {
        "name": name,
        "driver": False,
        "input": direction in ("INPUT", "INOUT", "FEEDTHRU"),
        "output": direction in ("OUTPUT", "INOUT", "FEEDTHRU"),
        "rectangles": boxes,
    }


def net_pins(net, ids):
    # Adopted rule: first instance output, then input/inout port, then first pin.
    ports = [pin_record(p, ids) for p in net.getBTerms()]
    instances = [pin_record(p, ids, True) for p in reversed(list(net.getITerms()))]
    all_pins = ports + instances
    choices = (
        [p for p in instances if p["output"] and not p["input"]]
        + [p for p in ports if p["input"] and not p["output"]]
        + [p for p in ports if p["input"] and p["output"]]
        + all_pins
    )
    if not choices:
        return []
    driver = choices[0]
    driver["driver"] = True
    return [driver] + [p for p in all_pins if p is not driver]


def wire_rectangle(a, b, width):
    half = width // 2
    if a[1] == b[1]:
        lo, hi = sorted((a, b), key=lambda p: p[0])
        return [
            lo[0] - (half if lo[2] is None else lo[2]),
            lo[1] - half,
            hi[0] + (half if hi[2] is None else hi[2]),
            lo[1] - half + width,
        ]
    if a[0] == b[0]:
        lo, hi = sorted((a, b), key=lambda p: p[1])
        return [
            lo[0] - half,
            lo[1] - (half if lo[2] is None else lo[2]),
            lo[0] - half + width,
            hi[1] + (half if hi[2] is None else hi[2]),
        ]
    raise ValueError("non-Manhattan routing is not supported")


def wires(net, ids, odb):
    result = {"segments": [], "vias": [], "patches": []}
    wire = net.getWire()
    if wire is None:
        return result
    decoder = odb.dbWireDecoder()
    decoder.begin(wire)
    point = None
    layer = None
    width = None
    active_ndr = None
    while True:
        op = decoder.next()
        if op == decoder.END_DECODE:
            break
        if op in (decoder.PATH, decoder.JUNCTION, decoder.SHORT, decoder.VWIRE):
            layer = decoder.getLayer()
            active_ndr = net.getNonDefaultRule()
            rule = active_ndr.getLayerRule(layer) if active_ndr else None
            width = rule.getWidth() if rule else layer.getWidth()
            point = None
        elif op == decoder.RULE:
            rule = decoder.getRule()
            active_ndr = rule.getNonDefaultRule()
            width = rule.getWidth()
        elif op in (decoder.POINT, decoder.POINT_EXT):
            value = list(
                decoder.getPoint_ext() if op == decoder.POINT_EXT else [*decoder.getPoint(), None]
            )
            if point is not None and point[:2] != value[:2]:
                low, high = sorted((point, value), key=lambda p: p[:2])
                result["segments"].append(
                    [
                        ids[layer.getName()],
                        *low[:2],
                        *high[:2],
                        *wire_rectangle(point, value, width),
                    ]
                )
            point = value
        elif op in (decoder.VIA, decoder.TECH_VIA):
            if point is None:
                raise ValueError("via has no anchor point")
            via = decoder.getVia() if op == decoder.VIA else decoder.getTechVia()
            shapes = {}
            for box in via.getBoxes():
                name = box.getTechLayer().getName()
                shapes.setdefault(name, []).append(
                    [
                        ids[name],
                        box.xMin() + point[0],
                        box.yMin() + point[1],
                        box.xMax() + point[0],
                        box.yMax() + point[1],
                    ]
                )
            top = via.getTopLayer().getName()
            bottom = via.getBottomLayer().getName()
            cuts = [name for name in shapes if name not in (top, bottom)]
            if len(cuts) != 1 or any(len(boxes) != 1 for boxes in shapes.values()):
                raise ValueError(f"via {via.getName()} needs exactly one rectangle per layer")
            result["vias"].append(
                {
                    "name": via.getName(),
                    "point": point[:2],
                    "top": shapes[top][0],
                    "bottom": shapes[bottom][0],
                    "cut": shapes[cuts[0]][0],
                }
            )
            layer = decoder.getLayer()
            rule = active_ndr.getLayerRule(layer) if active_ndr else None
            width = rule.getWidth() if rule else layer.getWidth()
        elif op == decoder.RECT:
            if point is None:
                raise ValueError("patch has no anchor point")
            # Some OpenROAD Python builds do not expose the int& outputs of getRect.
            # getData/getJunctionId are public APIs; RECT stores four consecutive deltas.
            index = decoder.getJunctionId()
            delta = [wire.getData(index + i) for i in range(4)]
            result["patches"].append(
                [
                    ids[layer.getName()],
                    point[0] + delta[0],
                    point[1] + delta[1],
                    point[0] + delta[2],
                    point[1] + delta[3],
                ]
            )
        elif op not in (decoder.ITERM, decoder.BTERM):
            raise ValueError(f"unsupported wire opcode: {op}")
    return result


def special_segments(net, ids, odb):
    segments = []
    for wire in net.getSWires():
        for box in wire.getWires():
            if box.isVia():
                continue
            layer = box.getTechLayer()
            if not layer or layer.getName() not in ids:
                continue
            x0, y0, x1, y1 = rect(box)
            direction = box.getDirection()
            if direction == odb.dbSBox.HORIZONTAL:
                points = [x0, (y0 + y1) // 2, x1, (y0 + y1) // 2]
            elif direction == odb.dbSBox.VERTICAL:
                points = [(x0 + x1) // 2, y0, (x0 + x1) // 2, y1]
            else:
                raise ValueError("special wire must have a Manhattan centerline")
            segments.append([ids[layer.getName()], *points, x0, y0, x1, y1])
    return segments


def export(job):
    import odb

    database = odb.dbDatabase.create()
    for path in job["lefs"]:
        odb.read_lef(database, path)
    odb.read_def(database.getTech(), job["def"])
    block = database.getChip().getBlock()
    regular_names = def_net_names(job["def"])
    regular_set = set(regular_names)
    layer_list = [
        layer
        for kind in ("ROUTING", "CUT")
        for layer in database.getTech().getLayers()
        if layer.getType() == kind
    ]
    ids = {layer.getName(): i + 1 for i, layer in enumerate(layer_list)}
    layers = []
    for layer in layer_list:
        row = {"id": ids[layer.getName()], "name": layer.getName(), "kind": layer.getType().lower()}
        if layer.getType() == "ROUTING":
            tracks = [0] * 6
            grid = block.findTrackGrid(layer)
            if grid:
                for axis, offset in (("X", 0), ("Y", 3)):
                    count = getattr(grid, "getNumGridPatterns" + axis)()
                    if count:
                        start, number, step = getattr(grid, "getGridPattern" + axis)(count - 1)
                        tracks[offset : offset + 3] = [start, step, number]
            row.update(
                width=layer.getWidth(),
                horizontal=layer.getDirection() == "HORIZONTAL",
                tracks=tracks,
            )
        layers.append(row)
    header = {
        "type": "header",
        "schema": 1,
        "design": block.getName(),
        "dbu_per_micron": block.getDbUnitsPerMicron(),
        "die": rect(block.getDieArea()),
        "layers": layers,
        "instances": [[i.getName(), i.getMaster().getName()] for i in block.getInsts()],
        "ports": [
            [p.getName(), {"INPUT": "I", "OUTPUT": "O"}.get(p.getIoType(), "B")]
            for p in block.getBTerms()
            if p.getNet() and p.getNet().getName() in regular_set
        ],
    }
    output = Path(job["output"])
    if output.exists() or output.is_symlink():
        raise FileExistsError(output)
    temporary = output.with_name(output.name + ".incomplete")
    with temporary.open("x", encoding="utf-8") as stream:

        def write(record):
            stream.write(json.dumps(record, separators=(",", ":")) + "\n")

        write(header)
        count = 0
        for net in block.getNets():
            if net.isSpecial():
                segments = special_segments(net, ids, odb)
                if segments:
                    write({"type": "special", "segments": segments})
        for name in regular_names:
            net = block.findNet(name)
            if net is None or net.isSpecial():
                raise ValueError(f"DEF regular net missing in OpenDB: {name}")
            record = {"type": "net", "name": name, "pins": net_pins(net, ids)}
            record.update(wires(net, ids, odb))
            write(record)
            count += 1
        write({"type": "end", "nets": count})
    # Hard-link publication is atomic and fails rather than overwriting an existing result.
    os.link(temporary, output)
    temporary.unlink()
    print(f"Exported {count} regular nets to {output}")


if __name__ == "__main__":
    export(json.loads(Path(os.environ["IRCX_LAYOUT_JOB"]).read_text()))
