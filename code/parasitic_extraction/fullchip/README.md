# Standalone extraction boundary

`ircx_extract --config CONFIG.json --layout LAYOUT.jsonl` initializes the
process, reads an integer-coordinate layout, runs the adopted topology and
parasitic algorithms and writes a SPEF. Failure produces a nonzero exit status.
Configuration paths are resolved relative to the process working directory;
the paper runner writes absolute input paths. `reproduce.sh` is the supported
entry point for the frozen paper configuration.

## LEF/DEF reader

`tools/read_layout.py --openroad /path/openroad --job JOB.json` invokes OpenROAD
with `-no_init -exit -python tools/odb_export.py`. The job is:

```json
{"lefs": ["/absolute/technology.lef", "/absolute/cells.lef"],
 "def": "/absolute/design.def", "output": "/absolute/new-layout.jsonl"}
```

The LEF order matters. OpenROAD must have Python/OpenDB enabled. Geometry is
written only after a successful complete import; an existing output is refused.
The independent reader preserves the source DEF NETS order. It does not include
phantom signal nets created by OpenDB for isolated PINS absent from NETS.
The real reader regression runs before every paper reproduction.

## JSON-lines schema 1

Every nonempty line is a JSON object; distances are integer DEF database units.
The first record is `type: header`, `schema: 1`, with `design`, positive
`dbu_per_micron`, `die: [x0,y0,x1,y1]`, `layers`, `ports` and `instances`.

- Layer: `id` (unique positive integer), `name`, `kind` (`routing` or `cut`).
  Routing layers also have `width`, `horizontal` (boolean), and
  `tracks: [x_start,x_step,x_count,y_start,y_step,y_count]`.
  ID zero is reserved for substrate. The reader assigns routing IDs before cut
  IDs, retaining technology order within each group.
- Port: `[name,"I"|"O"|"B"]`. Instance: `[instance_name,cell_name]`.
- Net: `type: net`, `name`, `segments`, `patches`, `vias`, `pins`.
- Segment: `[layer,x_start,y_start,x_end,y_end,x0,y0,x1,y1]`. The first four
  coordinates are the sorted Manhattan centerline; the final four are its
  physical rectangle including endpoint extensions.
- Patch: `[layer,x0,y0,x1,y1]`.
- Via: `name`, `point: [x,y]`, and `top`, `cut`, `bottom`, each a
  `[layer,x0,y0,x1,y1]` array in absolute coordinates.
- Pin: `name`, booleans `driver`, `input`, `output`, and `rectangles`, an array
  of `[layer,x0,y0,x1,y1]`. Instance terminals use `instance:pin` names.
- Special wire: `type: special`, `name`, `segments`; the adopted model uses
  special-wire rectangles as context and retains its original special-via
  treatment.
- Final record: `type: end`, `nets: N`, where N counts regular net records.

Inverted rectangles, unknown layer IDs, diagonal wires, duplicate net names,
a missing terminator or extra records after the terminator are rejected.
Signal vias currently require one rectangle on each of their top/cut/bottom
layers; the reader rejects multirectangle variants explicitly. Input is intended
for the documented rectangular, Manhattan extraction model.

`tests/fullchip_check.py` provides a complete small interchange/config example
using a synthetic process and lookup table. That table is a software fixture,
not a physical field-solver measurement.

## Adopted source and changes

`core/` preserves the adopted V1 extraction algorithms. Source hashes and
transformations are in `provenance/fullchip_source_files.json`. The independent
entry point and JSON-lines reader replace the former database adapter. Logging
uses a small local facade; the output vendor is the personal project author.
SPEF writes check flush/close failures. These integration changes do not add a
new capacitance model. Numerical compatibility is checked against the complete
original SPEFs; no aggregate metric is used to hide a network mismatch.
