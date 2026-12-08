#!/usr/bin/env python3
"""Match Python and GMP depth-62 classifications, persisting each completed parent."""
import argparse
from concurrent.futures import ProcessPoolExecutor
import hashlib
import json
from pathlib import Path
from subprocess import check_output

D = Path("results")
def load(tag):
    return json.loads((D / ("weight-twelve-"+tag+".json")).read_text())

# Reuse the Python classifier, not the CLI. The independent executable below
# implements the same integer predicates in GMP without using Python results.
src = Path(__file__).with_name("weight_eleven_refinement.py")
prefix, marker, _ = src.read_text().partition("\nap=argparse.ArgumentParser")
if not marker:
    raise RuntimeError("cannot locate Python classifier")
exec(compile(prefix, str(src), "exec"))

def run(task):
    k,u,worker,cache,version=task
    path=Path(cache)/f"{u}.json"
    if path.is_file():
        v,key,results=json.loads(path.read_text())
        if v==version and key==u and len(results)==16:
            return k,u,results
    ys=[u+(i<<58) for i in range(16)]
    args="".join(f"{y}\n" for y in ys)
    raw=check_output([worker,"62"],input=args,text=True).splitlines()
    c=[classify(y,62) for y in ys]
    if raw!=[f"{x} {j}" for x,j in c]:
        raise ValueError(f"refinement mismatch at parent {u}")
    tmp=path.with_suffix(".pending")
    tmp.write_text(json.dumps([version,u,c]))
    tmp.replace(path)
    return k,u,c

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--worker",required=True)
    p.add_argument("--cache",required=True)
    p.add_argument("--jobs",type=int,default=3)
    a=p.parse_args()
    Path(a.cache).mkdir(parents=True,exist_ok=True)
    files=("depth58","depth50-six-clock70-73","depth54-six-clock56-59","depth54-six-clock61-65")
    mask,old,direct,more=map(load,files)
    c50={r[0] for r in old["roots"]}
    c54={r[0] for d in (direct,more) for r in d["roots"]}
    h=hashlib.sha256(Path(a.worker).read_bytes()+prefix.encode()+Path(__file__).read_bytes())
    for f in files:
        h.update((D / ("weight-twelve-"+f+".json")).read_bytes())
    version=h.hexdigest()
    rows={int(k):dict(descent=0,merger=0,none=[],depth={},weight_exclusions=[]) for k in mask}
    todo=[(int(k),u,a.worker,a.cache,version) for k,row in sorted(mask.items(),key=lambda r:int(r[0]))
          for u in row["none"] if u.bit_count()<=6 and u%(1<<50) not in c50 and u%(1<<54) not in c54]
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for k,u,group in pool.map(run,todo):
            rec=rows[k]
            for i,(status,j) in enumerate(group):
                if status=="none":
                    y=u+(i<<58)
                    rec["none"].append(y)
                    if y.bit_count()>=11:rec["weight_exclusions"].append(y)
                else:
                    rec[status]+=1
                    rec["depth"][j]=rec["depth"].get(j,0)+1
    print(json.dumps(rows,sort_keys=True))

if __name__=="__main__":
    main()
