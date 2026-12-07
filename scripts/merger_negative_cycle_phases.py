#!/usr/bin/env python3
"""Replay equal-clock neighboring starts furnished by negative-cycle phases."""
import json
from merger_deficit_two_sieve import offset, trace, has_dyadic_companion


def replay(D, cycle, repeats, phase, v, W):
    if not cycle.startswith(phase) or trace(-D-1, cycle)[-1] != -D-1:
        raise ArithmeticError(("wrong negative cycle", D, cycle, phase))
    negative = trace(-D-1, phase)[-1]
    delta = -negative-1
    pre = cycle*repeats+phase
    K, k, L = len(pre),pre.count("E"),len(v)
    a, B = v.count("O"),offset(v)
    if len(W) != L or W.count("O") != a+k or offset(W)-B != delta*3**(a+k):
        raise ArithmeticError(("wrong affine offset", D, delta, v, W))
    if has_dyadic_companion(v):
        raise ArithmeticError(("earlier equal offset", v))
    M = 2**L
    u = (-B*pow(3**(K+a),-1,M)) % M
    n = 2**K*u-1
    orig = "O"*K+v
    a_path, b_path = trace(n,orig), trace(n-D,pre+W)
    if n <= D or a_path[-1] != b_path[-1] or min(a_path) < n:
        raise ArithmeticError(("invalid positive witness", n, D))
    q = 0
    for t,c in enumerate(orig,1):
        q += c == "O"
        if 3**q < 2**t:
            raise ArithmeticError(("nonuniform original height", n, t))
    return dict(D=D, delta=delta, K=K, k=k, u=u, n=n, visitor=n-D,
                target=a_path[-1], clock=K+L, v=v, W=W,
                B=B, B_alternate=offset(W))


if __name__ == "__main__":
    rows = [replay(4,"OOE",2,"O","EOEOEOEEOOEE","EEOEOOOEOOEO"),
            replay(4,"OOE",3,"O","EOEOEOEOEEEE","EOEOOEEOOEOO"),
            replay(16,"OOOOEOOOEEE",2,"","EOEEEOEEOEEOEEEEEE","EOEEOEEOOOOOOOEOOO")]
    print(json.dumps(rows,separators=(",",":")))
