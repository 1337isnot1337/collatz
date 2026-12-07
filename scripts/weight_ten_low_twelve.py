#!/usr/bin/env python3
"""First descents for ten-one starts with at least six ones below bit 12."""
import json

W, LOW, MIN, LIMIT = 10, 12, 6, 12000
M = (0, 2, 4, 7, 59, 137, 214, 365, 552, 634)
stats = {}
best = (0, 0)
calls = 0

def sigma(n):
    x = n
    for t in range(1, LIMIT + 1):
        x = (3*x+1)//2 if x & 1 else x//2
        if x < n:
            return t
    raise RuntimeError(("no descent at cap", n, LIMIT))

def visit(y, j, p, row):
    global best, calls
    s = sigma(y)
    calls += 1
    if j == W:
        row["terminal"] += 1
        row["maxTerminal"] = max(row["maxTerminal"], s)
        if s > best[0]:
            best = (s, y)
        return
    if s > M[j]:
        raise RuntimeError(("published cap exceeded", y, j, s))
    row["parents"] += 1
    row["zeroChild"] += p >= s
    row["prunedBound"] = max(row["prunedBound"], s)
    for k in range(p, s):
        visit(y+(1<<k), j+1, k+1, row)

for i in range(1, 1<<LOW, 2):
    j = i.bit_count()
    if MIN <= j <= W:
        row = stats.setdefault(j, dict(lowClasses=0, parents=0, terminal=0,
                                       zeroChild=0, prunedBound=0, maxTerminal=0))
        row["lowClasses"] += 1
        visit(i, j, LOW, row)

print(json.dumps(dict(c=stats, best=[best[0], str(best[1])], calls=calls),
                 sort_keys=True))
