"""Build isolated compiler variants and record per-trial and summary timings."""

import argparse
import csv
import io
import json
import os
from pathlib import Path
import platform
import statistics
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent
FLAGS = ["-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-fno-lto"]
SIZES = (1024, 8192, 65536, 262144, 1048576)


def run(compiler, trials, target_ms):
    rows = []
    with tempfile.TemporaryDirectory() as directory:
        build = Path(directory)
        objs = []
        for source, level in (("baseline", "O2"), ("optimized", "O0"),
                              ("optimized", "O2"), ("optimized", "O3")):
            obj = build / f"{source}_{level}.o"
            defines = ["-DINVENTORY_LIBRARY"]
            if source == "optimized" and level != "O2":
                defines += [f"-Doptimized_{name}=optimized_{name}_{level}"
                            for name in ("build", "total", "free")]
            subprocess.run(
                [compiler, *FLAGS, f"-{level}", *defines, "-c", str(ROOT / f"{source}.c"),
                 "-o", str(obj)], check=True)
            objs.append(str(obj))
        binary = build / "benchmark"
        subprocess.run([compiler, *FLAGS, "-O2", str(ROOT / "final_benchmark.c"),
                        *objs, "-o", str(binary)], check=True)
        for n in SIZES:
            for layout in ("ordered", "shuffled"):
                print(f"Measuring {n:,} {layout} records", flush=True)
                output = subprocess.check_output(
                    [str(binary), str(n), layout, str(trials), str(target_ms)], text=True)
                rows.extend(csv.DictReader(io.StringIO(output)))
    return rows


def write_csv(path, rows):
    with path.open("w", newline="") as file:
        writer = csv.DictWriter(file, fieldnames=list(rows[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default="gcc")
    parser.add_argument("--trials", type=int, default=20)
    parser.add_argument("--target-ms", type=int, default=5)
    parser.add_argument("--output", type=Path, default=ROOT / "results" / "final")
    args = parser.parse_args()
    if args.trials < 4 or args.target_ms < 1:
        parser.error("use at least four trials and a positive calibration target")
    rows = run(args.cc, args.trials, args.target_ms)
    observations = {}
    for row in rows:
        key = tuple(row[k] for k in ("workload", "n", "layout", "variant"))
        observations.setdefault(key, []).append(
            1000 * float(row["batch_seconds"]) / int(row["repetitions"]))

    summary = []
    for (workload, n, layout, variant), values in observations.items():
        q1, _, q3 = statistics.quantiles(values, n=4, method="inclusive")
        summary.append(dict(workload=workload, n=n, layout=layout, variant=variant,
                            trials=len(values), median_ms=f"{statistics.median(values):.9f}",
                            iqr_ms=f"{q3-q1:.9f}"))
    args.output.mkdir(parents=True, exist_ok=True)
    write_csv(args.output / "raw_trials.csv", rows)
    write_csv(args.output / "summary.csv", summary)
    cpuinfo = Path("/proc/cpuinfo")
    cpu = next((line.split(":", 1)[1].strip() for line in cpuinfo.read_text().splitlines()
                if line.startswith("model name")), platform.processor()) if cpuinfo.exists() else platform.processor()
    metadata = dict(architecture=platform.machine(), os=platform.platform(), cpu=cpu,
                    compiler=subprocess.check_output([args.cc, "--version"], text=True).splitlines()[0],
                    flags=FLAGS, trials=args.trials, calibration_ms=args.target_ms, seed=42,
                    affinity=sorted(os.sched_getaffinity(0)) if hasattr(os, "sched_getaffinity") else None)
    (args.output / "environment.json").write_text(json.dumps(metadata, indent=2) + "\n")


if __name__ == "__main__":
    main()
