#!/usr/bin/env python3
"""Resolve the depth-22 weight-eleven residuals one sparse high-bit layer at a time."""
import argparse
import hashlib
import json
from pathlib import Path


def stopping_time(n, cap):
    x = n
    for j in range(1, cap + 1):
        x = (3*x + 1)//2 if x & 1 else x//2
        if x < n:
            return j
    raise RuntimeError(f"unresolved within {cap} shortcut steps: {n}")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--input", default="results/weight-eleven-depth22.json")
    p.add_argument("--cap", type=int, default=2000)
    p.add_argument("--only-high", type=int, choices=range(1, 8))
    args = p.parse_args()
    inp = Path(args.input).read_bytes()
    parents = json.loads(inp)
    floor = 1 << 71
    out = {}
    for parent, row in sorted(parents.items()):
        out[parent] = {}
        for missing in ((args.only_high,) if args.only_high else (1, 2, 3)):
            stat = dict(prefixes=0, completed=0, below_floor=0, seeds=0,
                        bound=0, literal_max=0, literal_witness=None)
            out[parent][missing] = stat

            def visit(n, left, lo):
                j = stopping_time(n, args.cap)
                stat["bound"] = max(j, stat["bound"])
                if not left:
                    stat["completed"] += 1
                    if j > stat["literal_max"] or (
                        j == stat["literal_max"] and n < stat["literal_witness"]
                    ):
                        stat["literal_max"] = j
                        stat["literal_witness"] = n
                    return
                stat["prefixes"] += 1
                # Adding the next one at p >= j preserves strict descent by j.
                for bit in range(lo, j):
                    child = n + (1 << bit)
                    if left == 1 and child < floor:
                        stat["below_floor"] += 1
                    else:
                        visit(child, left - 1, bit + 1)

            for y in sorted(row["none"]):
                if y.bit_count() == 11 - missing:
                    stat["seeds"] += 1
                    visit(y, missing, 22)

    result = dict(cap=args.cap, floor=floor, input_sha256=hashlib.sha256(inp).hexdigest(),
                  parents=out)
    print(json.dumps(result, indent=2, sort_keys=True))


if __name__ == "__main__":
    main()
