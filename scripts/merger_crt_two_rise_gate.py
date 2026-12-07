#!/usr/bin/env python3
"""Exact decoder and scaled-ray certificates for two equal rises, cap 28."""
import json


def decode(d, cutoff):
    """Follow z=-x-1, with x a negative shortcut iterate."""
    z, e, clock = 3**d, 0, 0
    seen = set()
    while z and e <= cutoff and z not in seen:
        seen.add(z)
        if z % 2:
            z, e = (z-1)//2, e+1
        else:
            z = 3*z//2
        clock += 1
    kind = "zero" if z == 0 else "cap" if e > cutoff else "cycle"
    return dict(d=d, kind=kind, clock=clock, evens=e, last=z,
                k=e-d-1 if kind == "zero" else None)


def ray(H, cap):
    """All necessary first-F depths; arbitrary reverse G count."""
    nodes = 0
    max_depth = max(0, 3*(cap-1))
    for j in range(max_depth+1):
        stack = [(H*3**j, 2**j, 0, 0)]
        while stack:
            z, den, e, q = stack.pop()
            nodes += 1
            if q > j and 2**(e+q-j) < 3**(q-j):
                raise ArithmeticError(("contracting ray", H, j, e, q, z, den))
            if e < cap:
                if den > 1:
                    stack.append((z-den//2, den//2, e+1, q))
                else:
                    stack.append((2*z-1, 1, e+1, q))
            if (not j or e) and z % 3 == 0:
                if den > 1:
                    stack.append((z//3, den//2, e, q+1))
                else:
                    stack.append((2*z//3, 1, e, q+1))
    return dict(H=H, cap=cap, max_depth=max_depth, nodes=nodes)


def main():
    E = 28
    rows = [decode(d, E-1) for d in range(E-2)]
    possible = [(r["d"], r["k"], r["evens"]) for r in rows
                if r["kind"] == "zero" and r["evens"] < E and r["k"] >= 1]
    if possible != [(6, 6, 13), (7, 6, 14)]:
        raise ArithmeticError(("unexpected two-cut candidates", possible))
    data = dict(E=E, decoded=rows, candidates=possible,
                rays=[ray(64, 14), ray(128, 14)])
    print(json.dumps(data, separators=(",", ":")))


if __name__ == "__main__":
    main()
