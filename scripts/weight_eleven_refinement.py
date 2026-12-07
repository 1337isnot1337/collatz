#!/usr/bin/env python3
"""Refine the twelve weight-eleven least-counterexample parents at depth 18."""
import argparse
import json

FLOOR = 1 << 71
PARENTS = (27,31,47,71,91,103,167,327,1051,1095,2075,2119)
P3 = [3**q for q in range(23)]

def step(n):
    return (3*n+1)//2 if n&1 else n//2

def inverse(v, n, a, q):
    # Every slope-safe path with r <= q has b <= a.
    todo = [(v,0,0)]
    while todo:
        w,b,r = todo.pop()
        if w<n and (1<<b)*P3[q-r] <= 1<<a:
            return True
        if b<a:
            todo.append((2*w,b+1,r))
            if r<q and w%3==2:
                todo.append(((2*w-1)//3,b+1,r+1))
    return False

def classify(y, cap):
    n = FLOOR + y
    x,q = n,0
    for a in range(1,cap+1):
        q += x&1
        x = step(x)
        if x<n and P3[q] < 1<<a:
            return ("descent",a)
        if inverse(x,n,a,q):
            return ("merger",a)
    return ("none",0)

def refine(children, cap):
    res={}
    for r, ys in children.items():
        row=dict(descent=0,merger=0,none=[],depth={},weight_exclusions=[])
        for y in ys:
            k,a=classify(y,cap)
            if k=="none":
                row[k].append(y)
                if y.bit_count()>=11: row["weight_exclusions"].append(y)
            else:
                row[k]+=1
                row["depth"][a]=row["depth"].get(a,0)+1
        res[r]=row
    return res

ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument("--depth22",action="store_true")
args=ap.parse_args()
d18=refine({r:range(r,1<<18,4096) for r in PARENTS},18)
if args.depth22:
    children={r:[y for lower in d18[r]["none"]
                 for y in range(lower,1<<22,1<<18)] for r in (27,71)}
    print(json.dumps(refine(children,22),sort_keys=True))
else:
    print(json.dumps(d18,sort_keys=True))
