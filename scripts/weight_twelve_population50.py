#!/usr/bin/env python3
"""Lift short-tail and hybrid descent receipts to a low-bit population constraint."""
import argparse
import json
from math import comb
from pathlib import Path
from subprocess import check_output


def load(name):
    return json.loads((Path("results")/name).read_text())


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--worker",required=True)
    p.add_argument("--depth58-short",action="store_true")
    a=p.parse_args()
    first=58 if a.depth58_short else 50
    depth=f"weight-twelve-depth{first}"
    mask=load(depth+".json")
    short=load(depth+"-up-to-four-high.json")
    roots={u:12-u.bit_count() for row in mask.values() for u in row["none"]
           if 2<=12-u.bit_count()<=4}
    short_bound=max(node["bound"] for row in short["parents"].values() for node in row.values())
    clock=short_bound
    if not a.depth58_short:
        cuts=load("weight-twelve-depth50-five-high-cuts.json")
        five=load("weight-twelve-depth50-five-high.json")
        five_bound=max(five["descendant_clock_bound"],max(row[1] for row in cuts["rows"]))
        expected_five={u for row in mask.values() for u in row["none"] if u.bit_count()==7}
        if {row[0] for row in cuts["rows"]}!=expected_five or len(expected_five)!=five["roots"]:
            raise ValueError("five-high receipt/mask mismatch")
        roots.update((u,5) for u in expected_five)
        six_bound=0
        for tag in ("51","53-56","58-59"):
            block=load(f"weight-twelve-depth50-six-clock{tag}.json")
            for u,j,prefixes,literal,skipped,bound,m,w,cuts in block["roots"]:
                if u in roots or u.bit_count()!=6:
                    raise ValueError("six-high receipt overlaps or has wrong weight")
                roots[u]=6
                six_bound=max(six_bound,j,bound)
        clock=max(short_bound,five_bound,six_bound)
    data="".join(f"{u} {k}\n" for u,k in sorted(roots.items()))
    out=check_output([a.worker,str(first),str(clock)],input=data,text=True)
    rs=[list(map(int,line.split())) for line in out.splitlines()]
    if [(j[0],j[1]) for j in rs]!=sorted(roots.items()):
        raise ValueError("below-floor receipt/mask mismatch")
    rows={}
    for k in range(2,5 if a.depth58_short else 7):
        selected=[r for r in rs if r[1]==k]
        if any(count!=comb(71-first,k) for _,_,count,_,_ in selected):
            raise ValueError("wrong below-floor branch count")
        max_j=max(r[3] for r in selected)
        witness=min(r[4] for r in selected if r[3]==max_j)
        rows[k]=dict(roots=len(selected),below_floor_count=sum(r[2] for r in selected),
                     below_floor_clock=max_j,below_floor_witness=witness)
    print(json.dumps(dict(first=first,population_clock=clock,rows=rows),indent=2,sort_keys=True))


if __name__=="__main__":
    main()
