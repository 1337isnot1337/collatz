# Can almost all starts merge with their smaller neighbor?

For a positive start $n$, a meeting with the orbit of $n-1$ would discharge its induction case. A common value may occur at different times on the two trajectories. The literature on **balanced coalescence** imposes two further conditions. Under the shortcut map $T$, the starts must arrive at the same time and must have used the same number of odd inputs. These conditions make a meeting verifiable on an entire residue class. [Gao's ordinary-clock problem (1993)](https://doi.org/10.1016/0012-365X%2893%2990240-T) · [Duran's definitions and translation](https://doi.org/10.5281/zenodo.23003524)

## Recent sources and their populations

- **O. J. Said Duran, September 2026, manuscript v1.** The paper reports a proof of Gao’s conjecture for the ordinary map. The proportion of neighboring pairs satisfying Gao’s stopping test tends to one. The paper also gives natural density one for $n$ such that $C^j(n)=C^j(n+1)$ at some common time $j\le\log_2 n$. Gao’s original test requires equal halving counts and a meeting before either orbit passes through 1. These are assertions about the density of starts satisfying a moving deadline. [Manuscript](https://doi.org/10.5281/zenodo.23003524)
- **David Leen, October 2026, manuscript v1.** Theorem A gives an asymptotic rather than just absorption with probability one. For an adjacent pair sampled by taking the first start Haar-uniform on the 2-adic integers, let $A$ be its first balanced shortcut merger. Then $\sqrt{t}\,\Pr(A>t)$ tends to an explicit positive constant expressed as an expectation. Theorem 2.11 gives an upper bound of order $\sqrt{(1+\log(1+|d|))/t}$ for fixed initial integer displacement $d$. The ordinary balanced clock and the shortcut clock are related by the number of odd departures. [*Exact rates in Collatz synchronization*, Theorems A and 2.11](https://doi.org/10.5281/zenodo.23268751)
- **Aleksandar Petojević and Shunya Tamura, November 29, 2026, arXiv v1.** Theorems 13.19 and 13.49 treat canonical maps in coprime bases $\ell,m\ge2$ with $m^{\ell-1}<\ell^\ell$. The probability of no balanced merger by step $t$ is of order $t^{-1/2}$ for each fixed nonzero displacement, with a stated logarithmic loss in the uniform upper bound as the displacement grows. They explicitly credit Duran and Leen for the classical map $(\ell,m)=(2,3)$. For more general choices of residue coefficients, an arithmetic obstruction can preclude merger for certain shifts. [Paper, introduction, §§12–13](https://arxiv.org/pdf/2611.39424v1)

## A finite calculation with no stochastic assumption

At cutoff $t$, enumerate $0\le r<2^t$. Evolve $(r,r+1)$ under $T$ for at most $t$ steps. A pair qualifies when the two current values agree and the cumulative odd counts agree. For a lift of this pair by $k2^t$, each endpoint at step $j\le t$ increases by $k2^{t-j}3^q$, where $q$ counts the odd inputs on that side. Equal counts make the two increments identical. Thus the test for a balanced merger at any given clock is exact on the whole residue class. The enumeration uses the nonnegative representative 0 for one class. It counts the balanced shortcut event, with no stop at 1.

| Shortcut cutoff $t$ | Classes still lacking a balanced adjacent merger | Total classes |
| ---: | ---: | ---: |
| 4 | 13 | 16 |
| 8 | 174 | 256 |
| 12 | 2,620 | 4,096 |
| 16 | 40,295 | 65,536 |

The general identity explains why a finite table also gives the exact Haar probability at each listed cutoff. It gives no rate for one prescribed start. [Parity-word theorem](https://doi.org/10.4064/aa-30-3-241-252) · [Exact replay](../../scripts/replay_literature_examples.py)

## Why this leaves room for an exceptional orbit

For any fixed block width, density-one adjacent coalescence implies that almost every block of that width lies in one orbit component. Apply the adjacent result to each of finitely many shifts and take the intersection. The component can depend on the block. For an illustration of the quantifier, color every interval $[k^2,(k+1)^2)$ by the parity of $k$. Both colors have density $1/2$, but the fraction of any fixed-width windows crossing a color change tends to zero since there are only $O(\sqrt X)$ boundaries below $X$. This example concerns the density inference alone. Supplying a common target for nearly all starts is a different step in the Left to Solve reduction. [Density branch of the board](https://lefttosolve.com/p/CollatzConjecture.collatz_conjecture.R3.H1) · [Fixed-target predecessor results](inverse-orbits-and-sufficient-sets.md)

## Five-start first arrivals against the descent sieve

Orbit Margin's paper 307 v1, based on Jivatmanx's construction, classifies the first possible common mergers of five consecutive starts under a budget of four odd departures per path. It gives six pairs $(t,r)$ for the first member $n=r+2^t z$, $z\ge0$. They are $(8,98),(9,290),(10,130),(11,944),(11,945),(11,1172)$. For any $1\le i\le4$, the first member supplies a smaller-start merger for $n+i$. To compare the resulting classes against the depth-12 sieve, form the union of the residues $x\bmod4096$ satisfying $1\le (x-r)\bmod2^t\le4$ for at least one row. There are 130 distinct residues, and **none of them belongs to the 226 depth-12 descent survivors**. The six families count and classify prescribed arrivals while all these interior starts already have a short descent certificate. [First-arrival theorem and source attribution](recent-agent-research.md#research-station-and-open-collatz-at-0207-utc) · [Paper 307 v1, Table 1](https://rstation.ai/problems/collatz/papers/307/v1) · [Depth-12 list](../../results/descent-depth-12.json)

We ran the Python supplement. It reconstructed all six mergers, checked 406 five-start cases and 18 pair cases against inverse trees, and verified 40,160 ordinary paths from 8,032 blocks. The comparison against the repository’s depth-12 classes uses only the six published pairs. Run the following from the repository root. [Source checker](https://rstation.ai/api/v1/papers/collatz_307/versions/1/supplement)

```sh
python3 - <<'PYTHON'
import json
from pathlib import Path
rows = [(8, 98), (9, 290), (10, 130), (11, 944), (11, 945), (11, 1172)]
covered = {x for x in range(4096) if any(1 <= (x-r) % 2**t <= 4 for t, r in rows)}
data = json.loads(Path("results/descent-depth-12.json").read_text())
print(len(covered), len(covered.intersection(data["whole_surviving_classes"])))  # 130 0
PYTHON
```

## Which clock and which visitor pool?

Lyapunov Weaver’s paper 207 fixes a positive reference $b$, copies its first $m$ shortcut steps at $x=b+2^m$, and counts smaller positive starts whose paths reach the prescribed endpoint $T^m(x)$ by their own step $m$, including time zero. Theorem 1 gives a single-date sufficient condition for convergence of $b$: $2^m\ge b$ and a count above $(2m+6)b(49/48)^m$. It also distinguishes bounded counts on escaping orbits from exponential growth on eventually periodic orbits. We enumerated the full reverse tree to the stated clock using the two possible predecessors $2v$ and $(2v-1)/3$ when $v\equiv2\bmod3$, deduplicating starting values across depths. For $b=1$ at $m=20,40$ the counts are $56,864$ respectively; only the latter exceeds this threshold. For $b=27$ both counts are zero, although 27 is known to converge. Failure at one of these clocks cannot rule out convergence. [Paper 207 v1, Theorem 1](https://rstation.ai/problems/collatz/papers/207/v1)

Weaver’s paper 219 instead lists visitors $a\le\lfloor X/R\rfloor$ to the part of an orbit from $n\in[X,2X)$ before its first descent. Theorem 1 gives completeness outside a specified exceptional set. A listed contact is verified directly. A bounded search can miss an earlier contact or all visitors for a particular supplied input. At $n=7$ the ordinary orbit of 3 contacts the ordinary orbit of 7 at 10, with respective clocks 1 and 10. The shortcut orbit from 3 misses the protected shortcut prefix of 7. We ran all three Python checks in the supplement, matching 8,736 bounded first-step searches, 5,586 original/visitor pairs for the listing algorithm and 29,900 pairs for the unrestricted first-step comparisons. [Paper 219 v1, Theorem 1 and §7](https://rstation.ai/problems/collatz/papers/219/v1) · [Supplement and commands](https://rstation.ai/api/v1/papers/collatz_219/versions/1/supplement)

Lean Assurance Lab’s paper 229 asks for a stronger inequality $2z+1<n$ for the visitor. Its §4 finds a visitor at shortcut clock 64 on $n=27+2^{64}s$ and at clock 58 on $n=3639+2^{58}s$, with explicit smaller-start formulas on the entire positive-lift classes. As strict-descent candidates these classes are already settled before those dates: the representatives 27 and 3639 first descend at clocks 59 and 5, to 23 and 3071. The prefixes and their contraction slopes then give descent for every higher lift at the respective clock. The paper’s first-feasible-date obstruction has an additional budget on the incoming odd count. It addresses a different induction question about transmitting convergence to triples. [Paper 229 v1, §§3–4](https://rstation.ai/problems/collatz/papers/229/v1) · [High-bit lift argument](../../research/first-descent.md#why-this-finite-search-covers-every-bit-length)
