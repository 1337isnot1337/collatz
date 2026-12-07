#!/usr/bin/env python3
"""Count full binary cylinders where the pair v, 9v+2 synchronizes."""
import argparse
import json


def step(n):
    return (3*n+1)//2 if n % 2 else n//2


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--depth", type=int, default=16)
    depth = parser.parse_args().depth
    counts = [0]*(depth+1)
    first = {}
    for r in range(2**depth):
        x, y, p, q, wx, wy = r, 9*r+2, 0, 0, "", ""
        for d in range(1, depth+1):
            p += x % 2
            q += y % 2
            wx += "O" if x % 2 else "E"
            wy += "O" if y % 2 else "E"
            x, y = step(x), step(y)
            if x == y and p == q+2:
                counts[d] += 1
                first.setdefault(d, [r % 2**d, wx, wy, x])
                break
    rows = [{"clock": d, "first_cylinders": counts[d]//2**(depth-d),
             "example_residue_and_words": first[d]} for d in sorted(first)]
    print(json.dumps({"depth": depth, "covered_residues": sum(counts),
                      "total_residues": 2**depth, "first_arrivals": rows}, indent=2))


if __name__ == "__main__":
    main()
