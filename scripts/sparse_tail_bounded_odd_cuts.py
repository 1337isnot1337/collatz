#!/usr/bin/env python3
"""Earliest transportable bounded-odd smaller visits on sparse-tail roots."""
import argparse
import itertools
import json
from pathlib import Path

from incoming_clock_floor import row as clock_row


def word_gates(max_odd):
    gates=[]
    for r in range(1,max_odd+1):
        A=3**r
        for b in range(r,A.bit_length()):
            D=1<<b
            for tail in itertools.combinations(range(1,b),r-1):
                odds={0,*tail}
                C=0
                for i in range(b):
                    if i in odds:
                        C=3*C+(1<<i)
                gates.append((r,b,A,D,C,C*pow(D,-1,A)%A))
    return gates


def cut(u,first,cap,gates,max_odd):
    x,q=u,0
    firsts={}
    for a in range(1,cap+1):
        odd=x&1
        q+=odd
        x=(3*x+1)//2 if odd else x//2
        if x<u:
            positions=[max(first,a)]
            witnesses=[]
            for r in range(1,max_odd+1):
                w=firsts.get(r)
                if w is None or w[0]>=positions[-1]:
                    positions.append(positions[-1])
                else:
                    positions.append(max(first,w[0]))
                    witnesses.append(w)
            return (u,a,positions,witnesses)
        for r,b,A,D,C,residue in gates:
            if r not in firsts and r<=q and x%A==residue:
                m=(D*x-C)//A
                if 0<m<u and D*3**(q-r)<=1<<a:
                    firsts[r]=(a,b,r,q,m,x)
    raise RuntimeError(f"no descent by cap for {u}")


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--input",default="results/weight-twelve-depth38.json")
    p.add_argument("--first",type=int,default=38)
    p.add_argument("--retained-weight",type=int,default=7)
    p.add_argument("--max-odd",type=int,default=6)
    p.add_argument("--cap",type=int,default=2000)
    args=p.parse_args()
    roots=sorted(u for row in json.loads(Path(args.input).read_text()).values()
                 for u in row["none"] if u.bit_count()==args.retained_weight)
    floor=max(clock_row(r,0)["trimmed_floor"] for r in range(1,args.max_odd+1))
    if not roots or len(set(roots))!=len(roots) or any(
            not (floor<=u<1<<args.first and u&1) for u in roots):
        raise RuntimeError("input below the proved incoming slope floor")
    gates=word_gates(args.max_odd)
    rows=[cut(u,args.first,args.cap,gates,args.max_odd) for u in roots]
    savings=[sum(row[2][r-1]-row[2][r] for row in rows)
             for r in range(1,args.max_odd+1)]
    gains=[sum(row[2][r-1]>row[2][r] for row in rows)
           for r in range(1,args.max_odd+1)]
    print(json.dumps(dict(cap=args.cap,first=args.first,roots=len(roots),
          min_root=min(roots),floor=floor,gates=len(gates),max_odd=args.max_odd,
          extra_slots=savings,improved=gains,rows=rows),separators=(",",":")))


if __name__=="__main__":
    main()
