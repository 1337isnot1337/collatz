#!/usr/bin/env python3
"""Replay an affine mixed-prefix exit outside the 927 restart ladder."""
import json

from merger_927_even_obstruction import (first_below_shift, largest_contraction,
                                         signed_caps)

START = 180500631575004063
REVERSE = "OEOOOOOOOOOOOOOOOOOOOOOOOOOOOOOEOEEEEEOOEOOEOOOEOOOEOOOEOOOOO"


def step(x):
    return (3*x+1)//2 if x % 2 else x//2


def main():
    n, a, H = START, 42, 28
    y, p, B, C, D = n, 0, 0, 1, 1
    original = ""
    for _ in range(a):
        odd = y % 2
        original += "O" if odd else "E"
        if odd:
            B, C, p = 3*B+D, 3*C, p+1
        y = step(y)
        D *= 2
    m = y
    for letter in REVERSE:
        if letter == "O":
            if m % 3 != 2:
                raise SystemExit("illegal odd inverse")
            m = (2*m-1)//3
        else:
            m *= 2
    b, q = len(REVERSE), REVERSE.count("O")
    Hs = []
    v = (y-2)//9
    for k in range(1, H//2+1):
        x, z, r, s = v, y, 0, 0
        for d in range(1, 17):
            r, s, x, z = r+x%2, s+z%2, step(x), step(z)
            if x == z and r == s+2*k:
                Hs.append([k, d])
                break
        if k < H//2:
            if v % 9 != 2:
                raise SystemExit("bad ladder rung")
            v = (v-2)//9
    cap = 11
    miss, nodes = first_below_shift(y, n, cap, signed_caps(cap))
    q0 = 0
    while (y+1)*2**(cap+q0) >= 2*3**q0:
        q0 += 1
    precision = q0-p
    largest = largest_contraction(-(a-p), cap-(a-p))
    # Any contracting return has height at most largest*(n+B/C).
    print(json.dumps({"start": n, "original_clock": a, "original_odds": p,
                      "original_word": original, "site": y,
                      "smaller_source": m, "incoming_clock": b,
                      "incoming_odds": q, "incoming_evens": b-q,
                      "reverse_word": REVERSE, "ladder_hits_by_16": Hs,
                      "minimum_even_at_site": b-q if miss is None else None,
                      "lower_budget_nodes": nodes,
                      "required_ternary_precision_for_minimum": precision,
                      "transport_gap_suffices": largest*(n*C+B) < n*C}, indent=2))


if __name__ == "__main__":
    main()
