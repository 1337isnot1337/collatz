#!/usr/bin/env python3
"""Exact two-clock-later selector for the protected 927 parent."""
import json


def inverse_census(n, start, delta, stride, even, odd, prefix="", cap=10):
    queue = [(start, delta, even, 0, prefix)]
    hits, exceptions = [], []
    nodes = 0
    while queue:
        x, d, e, q, word = queue.pop()
        nodes += 1
        if (x < n and d > stride) or (x >= n and d < stride):
            exceptions.append([x, d, word])
        if d < stride or (d == stride and x < n):
            hits.append((e, q, word, x, d))
            continue
        if e < cap:
            queue.append((2*x, 2*d, e+1, q, word+"E"))
        if q < odd and x % 3 == 2:
            queue.append(((2*x-1)//3, 2*d//3, e, q+1, word+"O"))
    return min(hits) if hits else None, nodes, exceptions


def main():
    # Only the old clock-10 misses, refined to binary precision 16.
    old = {233478, 269199, 308565, 420102, 520704}
    rows = []
    stride = 65536*3**12
    for j in range(16):
        nodes, direct = 0, 0
        hits = []
        r = 927+4096*j
        r += 65536*((198-r)*pow(65536, -1, 729)%729)
        for i in range(729):
            n = r+65536*729*i
            if n % 3**12 in old or n % 3**11 == 13320:
                continue
            y, d, p = n, stride, 0
            for a in range(1, 17):
                if y % 2:
                    y, d, p = (3*y+1)//2, 3*d//2, p+1
                else:
                    y, d = y//2, d//2
                if (y < n) != (d < stride):
                    raise ArithmeticError((a, n, y, d))
                if y < n:
                    direct += 1
                    break
                if a < 13:
                    continue
                if a-p < 4:
                    raise ArithmeticError((a,p))
                w, nn, errs = inverse_census(n, y, d, stride, 0, p+12, cap=11)
                nodes += nn
                if errs:
                    raise ArithmeticError((a, n, errs))
                if w:
                    hits.append([i, a, n, *w])
                    break
        rows.append({"binary_child":j,"direct_descent":direct,
                     "searched_nodes":nodes,"smaller_merger":hits})
    print(json.dumps({"max_clock":16,"incoming_even_cap":11,
                      "ternary_precision":12,"rows":rows}, indent=2))


if __name__ == "__main__":
    main()
