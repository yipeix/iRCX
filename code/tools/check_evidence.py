#!/usr/bin/env python3
"""Recompute paper aggregates from released summaries; no field/EDA rerun is implied."""
import csv
import json
import math
from pathlib import Path
import re
import statistics as stats

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "evidence"
METHODS = ("openrcx", "ircx")
DESIGNS = (
    "s713",
    "s1238",
    "s1488",
    "s5378",
    "s9234",
    "s13207",
    "s15850",
    "s35932",
    "s38417",
    "s38584",
)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def load(name):
    return json.loads((DATA / name).read_text(encoding="utf-8"))


def csv_rows(name):
    with (DATA / name).open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream))


def qor_deltas(rows):
    """Recompute signed WNS/TNS/NVP differences from archived native observations."""
    fields = [
        f"{check}_{metric}" for check in ("setup", "hold") for metric in ("wns_ps", "tns_ps", "nvp")
    ]
    records = {}
    for row in rows:
        key = row["design"], row["method"]
        require(key not in records and key[1] in (*METHODS, "reference"), "invalid QoR population")
        records[key] = {field: float(row[field]) for field in fields}
        require(all(math.isfinite(v) for v in records[key].values()), "nonfinite native QoR")
    result = {}
    for design in {k[0] for k in records}:
        require(
            all((design, m) in records for m in (*METHODS, "reference")),
            "missing native QoR observation",
        )
        for method in METHODS:
            result[(design, method)] = {
                f: records[(design, method)][f] - records[(design, "reference")][f] for f in fields
            }
    return result


def published_cells(name):
    result = []
    for line in (DATA / "paper_tables" / name).read_text(encoding="utf-8").splitlines():
        if "&" not in line or line.startswith("%"):
            continue
        cells = [
            re.sub(r"\\textbf\{([^}]+)\}", r"\1", cell).strip().rstrip("\\").strip()
            for cell in line.split("&")
        ]
        result.append(cells)
    return result


def published_rows(name):
    return {cells[0]: cells[1:] for cells in published_cells(name)}


def check_wide_tables(caps, totals, endpoints, timing, narrow_timing):
    """Check the OpenRCX and iRCX metrics in the manuscript's wide tables."""
    cap_map = {(r["design"], r["method"], r["component"]): r for r in caps}
    total_map = {(r["design"], r["method"]): r for r in totals}
    endpoint_map = {(r["design"], r["method"], r["check"]): r for r in endpoints}
    cap_table = published_rows("capacitance_accuracy_wide.tex")
    for design in (*DESIGNS, "Average"):
        cases = DESIGNS if design == "Average" else (design,)
        row_cells = cap_table[design]
        expected_nets = (
            "--" if design == "Average" else f'{int(total_map[(design, "ircx")]["matched_nets"]):,}'
        )
        require(row_cells[0] == expected_nets, "wide capacitance nets differ: " + design)
        expected_total = []
        for method in METHODS:
            for metric, digits in [("total_mae_percent", 2), ("total_p95_percent", 1)]:
                value = stats.fmean(float(total_map[(case, method)][metric]) for case in cases)
                expected_total.append(f"{value:.{digits}f}")
        require(row_cells[3:7] == expected_total, "wide capacitance table differs: " + design)
        for offset, (component, digits) in [(9, ("ground", 2)), (15, ("coupling", 3))]:
            expected_comp = []
            for method in METHODS:
                rows = [cap_map[(case, method, component)] for case in cases]
                for metric in ("mae", "std"):
                    value = stats.fmean(float(row[metric]) for row in rows)
                    expected_comp.append(f"{value:.{digits}f}")
            require(
                row_cells[offset : offset + 4] == expected_comp,
                "wide capacitance table differs: " + design,
            )

    timing_table = published_rows("timing_validation_wide.tex")
    for design in DESIGNS:
        row_cells = timing_table[design]
        require(row_cells[:2] == narrow_timing[design][:2], "wide timing table differs: " + design)
        for offset, check in [(4, "max"), (10, "min")]:
            expected_check = []
            for method in METHODS:
                row = endpoint_map[(design, method, check)]
                for metric, digits in [("mae_ps", 2), ("max_abs_ps", 1)]:
                    expected_check.append(f"{float(row[metric]):.{digits}f}")
            require(
                row_cells[offset : offset + 4] == expected_check,
                "wide timing table differs: " + design,
            )

    summary_rows = [
        row
        for row in published_cells("timing_validation_wide.tex")
        if len(row) == 9 and row[1] in {"OpenRCX", "iRCX"}
    ]
    expected_rows = []
    for check, label, prefix in [("max", "Setup", "setup"), ("min", "Hold", "hold")]:
        for method, method_label in [("openrcx", "OpenRCX"), ("ircx", "iRCX")]:
            values = [expected_rows_label if False else "", method_label]
            rows = [endpoint_map[(case, method, check)] for case in DESIGNS]
            for metric, digits in [("mae_ps", 2), ("rmse_ps", 2), ("max_abs_ps", 2), ("r2", 4)]:
                value = stats.fmean(float(row[metric]) for row in rows)
                values.append(f"{value:.{digits}f}")
            for metric in ("wns_ps", "tns_ps", "nvp"):
                value = stats.fmean(
                    abs(float(row[f"{prefix}_{metric}"]))
                    for row in timing
                    if row["method"] == method
                )
                values.append(f"{value:.2f}")
            expected_rows.append(values)
    require(
        [r[1:] for r in summary_rows] == [r[1:] for r in expected_rows],
        "wide timing aggregate table differs",
    )


def check():
    caps = csv_rows("capacitance_details.csv")
    totals = csv_rows("total_capacitance_accuracy.csv")
    timing = csv_rows("timing_details.csv")
    native_timing = qor_deltas(csv_rows("timing_observations.csv"))
    require(len(native_timing) == len(timing), "native QoR design population differs")
    for row in timing:
        for field, value in native_timing[(row["design"], row["method"])].items():
            require(
                math.isclose(value, float(row[field]), rel_tol=1e-10, abs_tol=1e-8),
                "native QoR difference differs: " + row["design"] + "/" + field,
            )
    endpoints = csv_rows("endpoint_slack_accuracy.csv")
    for rows, per_design in [(caps, 4), (totals, 2), (timing, 2), (endpoints, 4)]:
        require(len(rows) == len(DESIGNS) * per_design, "unexpected summary population size")
        require({row["design"] for row in rows} == set(DESIGNS), "missing or added design")
        require({row["method"] for row in rows} == set(METHODS), "unexpected method")
    cap_map = {(r["design"], r["method"], r["component"]): r for r in caps}
    end_map = {(r["design"], r["method"], r["check"]): r for r in endpoints}
    require(len(cap_map) == len(caps) and len(end_map) == len(endpoints), "duplicate summary row")
    summary = {"displayed_iscas": {}, "native_ordered_pairs": {}}
    for method in METHODS:
        g = [r for r in caps if r["method"] == method and r["component"] == "ground"]
        c = [r for r in caps if r["method"] == method and r["component"] == "coupling"]
        t = [r for r in totals if r["method"] == method]
        s = [r for r in timing if r["method"] == method]
        require(len(g) == len(c) == len(t) == len(s) == 10, "missing method rows")
        nets = sum(int(r["count"]) for r in g)
        require(
            nets == sum(int(r["matched_nets"]) for r in t) == 22643,
            "ground/total population mismatch",
        )
        summary["matched_nets_per_method"] = nets
        summary["native_ordered_pairs"][method] = sum(int(r["count"]) for r in c)
        summary["displayed_iscas"][method] = dict(
            ground_mae_percent=f'{stats.fmean(float(r["mae"]) for r in g):.2f}',
            total_mae_percent=f'{stats.fmean(float(r["total_mae_percent"]) for r in t):.2f}',
            setup_wns_ps=f'{stats.fmean(abs(float(r["setup_wns_ps"])) for r in s):.2f}',
        )
        for check in ("max", "min"):
            count = sum(
                int(r["endpoints"])
                for r in endpoints
                if r["method"] == method and r["check"] == check
            )
            require(count == 6461, "endpoint population changed")

    table = published_rows("capacitance_accuracy_two.tex")
    for design in (*DESIGNS, "Average"):
        expected = []
        for component, digits in [("ground", 2), ("coupling", 3)]:
            for method in METHODS:
                for metric in ("mae", "std"):
                    value = (
                        stats.fmean(
                            float(cap_map[(case, method, component)][metric]) for case in DESIGNS
                        )
                        if design == "Average"
                        else float(cap_map[(design, method, component)][metric])
                    )
                    expected.append(f"{value:.{digits}f}")
        require(table[design] == expected, "capacitance table differs: " + design)
    timing_table = published_rows("timing_validation_two.tex")
    for case in DESIGNS:
        expected = [
            f'{float(end_map[(case, method, check)]["mae_ps"]):.2f}'
            for check in ("max", "min")
            for method in METHODS
        ]
        require(timing_table[case][2:] == expected, "timing table differs: " + case)
        require(
            int(timing_table[case][1].replace(",", ""))
            == int(end_map[(case, "ircx", "max")]["endpoints"]),
            "published endpoint count differs",
        )
    check_wide_tables(caps, totals, endpoints, timing, timing_table)

    cost = load("characterization.json")
    single = [r for r in cost["rows"] if r["threads"] == 1]
    require(len(single) == 2, "expected two sampled cost populations")
    summary["valid_configurations"] = sum(r["valid_entries"] for r in single)
    summary["requested_configurations"] = sum(r["generated_entries"] for r in single)
    summary["projected_cpu_hours"] = sum(
        r["batch_cpu_s"] / r["sampled_entries"] * r["generated_entries"] / 3600 for r in single
    )
    require(
        summary["valid_configurations"] == cost["valid_entries"] == 1084524,
        "valid library count differs",
    )
    require(
        summary["requested_configurations"] == cost["generated_entries"] == 1084842,
        "requested count differs",
    )
    require(
        math.isclose(
            summary["projected_cpu_hours"], cost["projection"]["1"]["cpu_h"], rel_tol=1e-12
        ),
        "cost projection differs",
    )
    require(
        sum(r["generated_entries"] * r["solves_per_entry"] for r in single)
        == cost["nominal_field_solves"],
        "solve accounting differs",
    )

    larger = load("large_designs.json")
    summary["larger_designs"] = {}
    for case in ("nvdla", "ariane", "blackparrot"):
        methods = larger[case]["methods"]
        require(
            methods["ircx"]["ground"]["count"] == methods["openrcx"]["ground"]["count"],
            "larger populations differ",
        )
        summary["larger_designs"][case] = {
            method: {
                metric + "_mae_percent": f'{methods[method][metric]["mae"]:.2f}'
                for metric in ("ground", "total")
            }
            for method in METHODS
        }

    ablations = load("pattern_ablation.json")
    ablation_table = published_rows("pattern_ablation.tex")
    for variant, label in [
        ("rank1", "One neighbor per side"),
        ("nofinite", "No adjacent-layer wire"),
        ("noetch", "No etch adjustment"),
        ("nopatch", "Patches not merged"),
    ]:
        values = ablations[variant]
        for which in ("variant", "adopted"):
            expected = []
            for metric in ("ground", "total"):
                value = stats.fmean(
                    values["iscas"]["cases"][case][which][metric]["mae"] for case in DESIGNS
                )
                require(
                    math.isclose(
                        value,
                        values["iscas"]["design_average"][which][metric]["mae"],
                        rel_tol=1e-12,
                    ),
                    "ablation aggregate differs",
                )
                expected.append(f"{value:.2f}")
            for case in ("nvdla", "ariane"):
                expected.extend(
                    f'{values["large"][case][which][metric]["mae"]:.2f}'
                    for metric in ("ground", "total")
                )
            require(
                ablation_table[label if which == "variant" else "Full model"] == expected,
                "published ablation differs: " + variant,
            )

    common = load("common_pairs.json")
    require(
        sum(v["common_ordered_pairs"] for v in common["cases"].values())
        == common["common_ordered_pairs"]
        == 383318,
        "common-pair population differs",
    )
    coordinates = load("coordinates.json")
    require(
        coordinates["valid"] == 20650 and coordinates["requested"] == 20661,
        "local validation population differs",
    )
    coordinate_table = published_rows("representation_validation_focus.tex")
    for key, label in [
        ("raw_curvature", r"Without $\log\eta$"),
        ("kernel_coordinate", r"With $\log\eta$"),
    ]:
        values = coordinates["statistics"][key]
        expected = [
            values["ground"]["mae"],
            values["added_coupling"]["mae"],
            values["sum"]["mae"],
            values["sum"]["std"],
            values["sum"]["p95"],
        ]
        require(
            coordinate_table[label] == [f"{value:.2f}" for value in expected],
            "coordinate table differs",
        )
    dimension = load("dimension.json")
    require(len(dimension["rows"]) == 12, "controlled 3-D population differs")
    summary["fixture_3d_wall_seconds"] = [row["wall_s"] for row in dimension["primary"]]
    summary["fixture_2d_wall_median_seconds"] = stats.median(dimension["fdm_repeated_wall_s"])
    summary["checked_paper_tables"] = [
        "capacitance",
        "endpoint timing",
        "current wide capacitance and timing tables",
        "four pattern ablations",
        "local geometry interpolation",
    ]
    summary["scope"] = (
        "Recomputed from released per-design/per-experiment summaries; no solver or full-chip rerun."
    )
    return summary


if __name__ == "__main__":
    print(json.dumps(check(), indent=2))
