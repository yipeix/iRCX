"""Check that the real LEF/DEF reader preserves physical geometry and pin orientation."""

import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
LEF = """VERSION 5.8 ;
BUSBITCHARS "[]" ;
DIVIDERCHAR "/" ;
UNITS
  DATABASE MICRONS 1000 ;
END UNITS
MANUFACTURINGGRID 0.001 ;
LAYER M1
 TYPE ROUTING ; DIRECTION HORIZONTAL ; PITCH 0.2 ; WIDTH 0.1 ; SPACING 0.1 ;
END M1
LAYER V1
 TYPE CUT ; SPACING 0.1 ;
END V1
LAYER M2
 TYPE ROUTING ; DIRECTION VERTICAL ; PITCH 0.2 ; WIDTH 0.1 ; SPACING 0.1 ;
END M2
VIA V12 DEFAULT
 LAYER M1 ; RECT -0.1 -0.05 0.1 0.05 ;
 LAYER V1 ; RECT -0.025 -0.025 0.025 0.025 ;
 LAYER M2 ; RECT -0.05 -0.1 0.05 0.1 ;
END V12
MACRO BUF
 CLASS BLOCK ; ORIGIN 0 0 ; SIZE 2 BY 2 ; SYMMETRY X Y R90 ;
 PIN A
  DIRECTION INPUT ; USE SIGNAL ;
  PORT LAYER M1 ; RECT 0.1 0.2 0.3 0.6 ; END
 END A
END BUF
END LIBRARY
"""
DEF = """VERSION 5.8 ;
DIVIDERCHAR "/" ; BUSBITCHARS "[]" ;
DESIGN tiny ; UNITS DISTANCE MICRONS 1000 ;
DIEAREA ( 0 0 ) ( 20000 20000 ) ;
TRACKS X 0 DO 101 STEP 200 LAYER M1 M2 ;
TRACKS Y 100 DO 100 STEP 200 LAYER M1 M2 ;
COMPONENTS 1 ;
- u BUF + PLACED ( 5000 5000 ) FS ;
END COMPONENTS
PINS 2 ;
- IN + NET signal + DIRECTION INPUT + USE SIGNAL
  + LAYER M1 ( -50 -50 ) ( 50 50 ) + PLACED ( 1000 1000 ) N ;
- UNUSED + NET absent + DIRECTION INPUT + USE SIGNAL
  + LAYER M1 ( -50 -50 ) ( 50 50 ) + PLACED ( 1000 2000 ) N ;
END PINS
SPECIALNETS 1 ;
- VSS + USE GROUND + ROUTED M2 200 ( 15000 0 ) ( * 20000 ) ;
END SPECIALNETS
NETS 1 ;
- signal ( PIN IN ) ( u A )
  + ROUTED M1 ( 1000 1000 0 ) ( 3000 * 100 )
    NEW M1 ( 3000 1000 ) V12
    NEW M2 ( 3000 4000 ) ( * 1000 )
    NEW M1 ( 3000 1000 ) RECT ( -150 -100 150 100 ) ;
END NETS
END DESIGN
"""


def main():
    reader = ROOT / "tools/read_layout.py"
    assert reader.is_file(), "independent LEF/DEF reader is missing"
    with tempfile.TemporaryDirectory(prefix="layout reader with spaces ") as tmp:
        root = Path(tmp)
        (root / "tiny.lef").write_text(LEF)
        (root / "tiny.def").write_text(DEF)
        job = root / "job.json"
        output = root / "layout.jsonl"
        job.write_text(
            json.dumps(
                {
                    "lefs": [str(root / "tiny.lef")],
                    "def": str(root / "tiny.def"),
                    "output": str(output),
                }
            )
        )
        command = [sys.executable, "-B", str(reader), "--openroad", sys.argv[1], "--job", str(job)]
        result = subprocess.run(command, capture_output=True, text=True)
        assert result.returncode == 0, result.stdout + result.stderr
        records = [json.loads(line) for line in output.read_text().splitlines()]
        header = records[0]
        assert header["dbu_per_micron"] == 1000 and header["die"] == [0, 0, 20000, 20000]
        assert header["layers"][0]["tracks"] == [0, 200, 101, 100, 200, 100]
        assert header["ports"] == [["IN", "I"]]
        net = next(r for r in records if r["type"] == "net")
        assert net["name"] == "signal"
        assert [1, 1000, 1000, 3000, 1000, 1000, 950, 3100, 1050] in net["segments"]
        assert [2, 3000, 1000, 3000, 4000, 2950, 950, 3050, 4050] in net["segments"]
        assert net["patches"] == [[1, 2850, 900, 3150, 1100]]
        assert net["vias"][0]["bottom"] == [1, 2900, 950, 3100, 1050]
        assert net["vias"][0]["cut"] == [3, 2975, 975, 3025, 1025]
        assert net["vias"][0]["top"] == [2, 2950, 900, 3050, 1100]
        pins = {p["name"]: p for p in net["pins"]}
        assert pins["IN"]["driver"] and pins["IN"]["rectangles"] == [[1, 950, 950, 1050, 1050]]
        assert not pins["u:A"]["driver"]
        assert pins["u:A"]["rectangles"] == [[1, 5100, 6400, 5300, 6800]]
        special = next(r for r in records if r["type"] == "special")
        assert special["segments"] == [
            [2, 15000, 0, 15000, 20000, 14900, 0, 15100, 20000]
        ], special["segments"]
        assert records[-1] == {"type": "end", "nets": 1}
        previous = output.read_bytes()
        repeated = subprocess.run(command, capture_output=True)
        assert repeated.returncode != 0 and output.read_bytes() == previous
        # An NDR continues across a via even when the wire decoder emits no new RULE.
        ndr = """NONDEFAULTRULE WIDE
 LAYER M1 WIDTH 0.2 ; SPACING 0.1 ; END M1
 LAYER M2 WIDTH 0.3 ; SPACING 0.1 ; END M2
 USEVIA V12 ;
END WIDE
"""
        (root / "tiny.lef").write_text(LEF.replace("MACRO BUF", ndr + "MACRO BUF"))
        route = DEF[: DEF.index("  + ROUTED M1")]
        route += "  + NONDEFAULTRULE WIDE\n  + ROUTED M1 ( 1000 1000 ) ( 3000 * ) V12 ( * 4000 ) ;\nEND NETS\nEND DESIGN\n"
        (root / "tiny.def").write_text(route)
        output.unlink()
        result = subprocess.run(command, capture_output=True, text=True)
        assert result.returncode == 0, result.stdout + result.stderr
        net = next(
            json.loads(line)
            for line in output.read_text().splitlines()
            if json.loads(line)["type"] == "net"
        )
        assert [1, 1000, 1000, 3000, 1000, 900, 900, 3100, 1100] in net["segments"]
        assert [2, 3000, 1000, 3000, 4000, 2850, 850, 3150, 4150] in net["segments"], net[
            "segments"
        ]
    print("LEF/DEF route extensions, patches, vias, mirrored pins and no-overwrite passed")


if __name__ == "__main__":
    main()
