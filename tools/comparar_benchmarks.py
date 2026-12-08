"""Compare matching benchmark scenarios (seconds and reported quality fields)."""
import csv
from pathlib import Path
import sys


def index(path, family):
    with path.open(newline="", encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    if family == "A":
        rows = [r for r in rows if r["profile"] == "exact"]
        keys = [(r["op"], "", r["n"], "") for r in rows]
    else:
        keys = [(r["operation"], r["m"], r["n"], r["p"]) for r in rows]
    if len(set(keys)) != len(keys):
        raise ValueError(f"Duplicate benchmark scenario: {path}")
    return dict(zip(keys, rows))


def main(out):
    for family in "ABC":
        a = index(out / f"benchmark_{family}_base.csv", family)
        b = index(out / f"benchmark_{family}_optA.csv", family)
        if set(a) != set(b):
            raise ValueError(f"Different paired scenarios in {family}")
        path = out / f"paired_{family}.csv"
        with path.open("w", newline="", encoding="utf-8") as f:
            writer = csv.writer(f)
            writer.writerow(["family", "operation", "m", "n", "p", "base_s", "opt_s", "base_p95_s", "opt_p95_s", "speedup", "quality_fields_equal"])
            for key, x in a.items():
                y = b[key]
                bt, ot = float(x["median_s"]), float(y["median_s"])
                if ot <= 0 or bt < 0:
                    raise ValueError(f"Invalid timing: {key}")
                ignored = {"median_s", "p95_s"}
                equal = all(x[k] == y[k] for k in x if k not in ignored)
                writer.writerow([family, *key, bt, ot, x["p95_s"], y["p95_s"], bt / ot, equal])
        print(f"{family}: {len(a)} pares; {path}")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
