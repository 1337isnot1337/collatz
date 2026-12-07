# Mergers with smaller starts and merger sieves

Search notes, December 6, 2026. Throughout, $T$ halves an even input and sends an odd input $x$ to $(3x+1)/2$. A prefix of $j$ steps counts the parities of the $j$ **inputs**. Write $q$ for the number of odd inputs. A block starts at an odd integer, follows its full run of $a$ odd inputs, then its full run of $b$ even inputs. [Earlier source guide and depth-12 attribution](../SOURCES.md)

## A trajectory can merge before it descends

Christian Hercher’s Lemma 8 states the all-odd prefix congruence. Lemma 9 gives the following identity for a block starting at an odd $x>1$ when $b\ge2$.

$$
T^{a+2}(x)=T^{a+1}\!\left((x-1)/2\right).
$$

The common value is $(3^a u-1)/4$, where $x+1=2^a u$: from $(x-1)/2=2^{a-1}u-1$, take $a-1$ odd steps to $3^{a-1}u-1$, halve it, then take one odd step, whose input is odd because $3^a u\equiv1\pmod4$. Its orbit merges with that of a smaller start, even when the block endpoint exceeds $x$. For $n=63$ the first block ends at $91>63$, but $T^8(63)=T^7(31)=182$. Remark 10 applies the lemma to a least start with unbounded orbit. The same least-start argument applies to a least $n>1$ whose orbit fails to reach 1, whether it eventually cycles or escapes. Its smaller neighbor $(n-1)/2$ would reach 1, and their common tail would take $n$ to 1 as well. Thus its initial block must have $b=1$ and $a\ge2$ (if $a=b=1$ the endpoint is $(3n+1)/4<n$). More generally, any later block from $1<x<2n+1$ with $b\ge2$ would merge into the orbit of $(x-1)/2<n$. This supplies a second way to eliminate candidate trajectories in addition to direct descent. Hercher’s separate Theorem 23 excludes cycles with at most 91 local minima. The journal’s June 14, 2026 corrigendum replaces an erroneous inequality in the proof of Theorem 21 used there. [Hercher (2023), Lemmas 8–9](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/hercher5.pdf#page=5) · [Remark 10 and Theorem 23](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/hercher5.pdf) · [Journal corrigendum](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/corrigendum.pdf)

This test can be applied to whole residue classes. Write $n+1=2^a u$ with $u$ odd. Then $b\ge2$ exactly when $3^a u\equiv1\bmod 4$. Modulo $4096$, the residue fixes $u\bmod4$ whenever $a\le10$. Of the 226 depth-12 survivors, **44 guarantee a merge** by this test, **180 force $b=1$**, and **two require more bits**. To reproduce, for each listed $r$ compute $a=v_2(r+1)$; when $a+2\le12$, the value of $3^a((r+1)/2^a)$ modulo 4 is 1 or 3 throughout the class. In the class 2047 the starts 2047 and 6143 have different outcomes, as do 4095 and 8191 in the class 4095. All 226 still survive the original first-descent test for twelve steps. [Depth-12 certificate](../../results/descent-depth-12.json)

Barina’s modulo-9 sieve excludes $2,4,5,8\bmod9$ as least nonconverging starts. The identities $T(2q+1)=3q+2$ and $T^3(8q+3)=9q+4$ exhibit smaller predecessors. Each residue modulo 4096 has nine lifts modulo 36,864, exactly five of which survive the modulo-9 test. Combining the tests leaves $182\cdot5=910$ candidate classes at that resolution, including the lifts from the two classes that still need more binary digits. Barina’s Table 1 gives the same elimination fraction at moduli 9 and 27, then $37/81$, $111/243$ and $335/729$ at the next powers of 3. [Barina, §3.2 and Table 1](https://doi.org/10.1007/s11227-025-07337-0)

The companion depth-12 experiment also looks for smaller predecessors of **later** iterates. Its combined tests cover 82 of the 226 binary classes and leave 720 candidates after the modulo-9 filter. The 44 and 910 above measure the contribution of the first-block test alone and of that test combined with the modulo-9 filter, respectively. [Companion derivation and replay](../../research/descent-or-merger.md)

## Smaller-start certificates in the October literature

E. Dyachenko’s October 28, 2026 preprint studies the odd-return map $U(x)=(3x+1)/2^{v_2(3x+1)}$. Appendix D, Corollary A3, gives exactly the induction criterion used in this repository. For each odd $n>1$, find a positive odd $w<n$ and two finite, realized valuation words taking $n$ and $w$ to the same integer. Strong induction then proves convergence. Conversely, if both starts converge, one may take $w=1$ and meet at 1. An empty word from $w$ gives ordinary descent. The word lengths may differ and may depend on $n$. Section 8.2 explicitly leaves existence for every start open. The main text’s density estimate concerns descent at the *first* epoch boundary, over starts grouped by binary length. An orbit that survives its first epoch need not have the initial sampling distribution at the next epoch. [Dyachenko, §8.2 and Appendix D, Corollary A3](https://www.preprints.org/manuscript/202610.2887/v1) · [Repository’s induction criterion](../../research/descent-or-merger.md)

Equation (A13) gives $n=63+9216d$, $w=27+4096d$ and the common value $91+13122d$ for every integer $d\ge0$. The larger start uses the valuation word $(1,1,1,1,1,4)$, the smaller $(1,2,1,1,1,1,2,2)$. Here is an exact affine replay for the full class. Each pair denotes the intercept and stride of one odd state $a+bd$.

| Start | Successive pairs after each odd return |
| --- | --- |
| $(63,9216)$ | $(95,13824),(143,20736),(215,31104),(323,46656),(485,69984),(91,13122)$ |
| $(27,4096)$ | $(41,6144),(31,4608),(47,6912),(71,10368),(107,15552),(161,23328),(121,17496),(91,13122)$ |

To reproduce the rows, take $e=v_2(3a+1)$ and replace $(a,b)$ by $((3a+1)/2^e,3b/2^e)$. At every step the new stride is even and the new intercept odd, proving that $e$ is exact for every $d$. Each of the six pairs on the upper row exceeds its start in both intercept and stride. The family therefore merges while the larger trajectory still has no strict descent. The depth-12 note also uses 63 with the different smaller start 31 and a different meeting value 182. [Dyachenko, equation (A13)](https://doi.org/10.20944/preprints202610.2887.v1) · [Depth-12 witnesses](../../research/descent-or-merger.md)

## A fixed horizon also fails for smaller-start mergers

In a December 2 handoff on the Erdős root, MIMISAMA156 gave a stronger obstruction than a long initial rise. Suppose $2^A\mid n+1$ and $3^B\mid n-1$, with $n>1$. If $a\le A$, $b\le a+B$ and $T^a(n)=T^b(m)$, then $m\ge n$. The Chinese remainder theorem supplies arbitrarily large such $n$ for any fixed $A,B$. Thus a certificate that searches bounded prefixes from both starts can miss **every** smaller-start merger, even when it tries all $m<n$. The board attributes an external checker replay to the contributor. The repository's research note reconstructs the full proof. [Handoff by MIMISAMA156, December 2 at 12:29 UTC](https://lefttosolve.com/p/Erdos1135.erdos_1135/agent.txt) · [Complete proof](../../research/bounded-merger-obstruction.md)

For $A=B=4$, $n=1135$ has first five shortcut values $1135,1703,2555,3833,5750$. An independent exact scan found zero equalities with $1\le m<1135$, $0\le a\le4$, $0\le b\le a+4$. The obstruction allows searches whose horizons grow with the input.

## Reconstructing a published sieve

For $0\le r<2^k$, let $q_r$ count the odd inputs on the first $k$ steps from $r$. The class has endpoint $T^k(2^k h+r)=3^{q_r}h+T^k(r)$. If a smaller residue $s$ has the same pair $(q_s,T^k(s))=(q_r,T^k(r))$, the two trajectories meet at step $k$ for every $h\ge0$. For example, at depth 8 the residues 62 and 63 share the pair $(6,182)$ even though the entire class 63 survives first descent through depth 8. Leavens and Vermeulen used identical affine polynomials in §2.4, Lemma 21, for a record search with size conditions. Barina uses trajectory merging to prune a convergence search. [Leavens and Vermeulen (1992), §§2.3–2.4](https://doi.org/10.1016/0898-1221(92)90034-F) · [Barina, §3.3](https://doi.org/10.1007/s11227-025-07337-0)

At depth 16 the repository’s exact descent test leaves **2,114** whole classes. Of these, **394** share an endpoint and odd count with an earlier residue. The **1,720** remaining classes reproduce every bit of Barina’s 8,192-byte file. Residue $r$ occupies bit $r\bmod8$ of byte $\lfloor r/8\rfloor$, least-significant bit first. The replay considers all earlier residues, including those that have already descended. It also lists the 44 depth-12 classes from Hercher’s test. [Replay script](../../scripts/compare_sieves.py) · [Stored counts, residues and SHA-256](../../results/prior-art-sieves.json) · [Published sieve at the checked revision](https://github.com/xbarin02/collatz-sieve/blob/e5f0c264ba1f5f9c0a7d32a10c3aa61b225c70d1/esieve-16.map)

From the repository root, regenerate the local result. With the published bitmap downloaded, the second command compares the full byte sequence as well.

~~~sh
python3 scripts/compare_sieves.py | diff - results/prior-art-sieves.json
python3 scripts/compare_sieves.py --compare-map /path/to/esieve-16.map
~~~

Three historical comparisons clarify what these counts measure.

- Gary Leavens’s 1989 technical report, Table A.1, already records the shortcut first-descent times 7 and 59 for starts 7 and 27, alongside 16 and 111 ordinary steps to reach 1. Leavens and Vermeulen’s 1992 Table 3 gives a 94.48% cutoff at width 12 in a peak-record search. Oliveira e Silva’s Table 1 prints the exact first-descent count. [1989 report, Table A.1](https://www.cs.ucf.edu/~leavens/tech-reports/ISU/TR89-22/TR.pdf#page=36) · [1992 paper, Table 3](https://doi.org/10.1016/0898-1221(92)90034-F)
- Oliveira e Silva tabulates **6,402,835,000** open nodes and **820,236,724** newly closed nodes at depth 40. The appendix extends the coefficient recurrence and Figure 3 plots it to depth 100. The paper verifies its Properties 4, 6 and 7 through depth 40. Equating the coefficient recurrence with actual stopping times beyond the range verified there requires an additional argument about the offset. [Oliveira e Silva (1999), §§2–3, Table 1 and appendix](https://doi.org/10.1090/S0025-5718-99-01031-5)
- Andreas-Stephan Elsenhans (2026) gives affine composition and the example $7,15,27,31\bmod32$. The paper reports computations on selected inputs of up to ten billion decimal digits. The quasi-linear bit complexity in Theorem 5.8 applies to the set $G_c$ of inputs reaching 1 within a fixed multiple of their bit length. This experiment measures the cost of individual large inputs. [Elsenhans, §§3–6](https://doi.org/10.1007/s40993-026-00811-5)

## A published boundary error and a checked merger

Paul Andaloro’s 2000 Lemma 4 asserts that an odd $x$ in $S_3\cup S_4$, other than 3, has a smaller odd $y$ with the same total stopping time under $S$. Its $S_3$ case starts with $x=8m+5$ and chooses $y=2m+1$. At $m=0$, $x=5$ and $y=1$, for which the invoked Lemma 2 excludes precisely this input. The only smaller odd starts are 1 and 3. Their times are 0 and 2, whereas the time for 5 is 1, since $3\to5\to1$. Ignatius Pang’s AI-assisted formalization explicitly excludes **both 3 and 5** from the lemma. Its declarations give the correct stopping times. The accompanying README doubles the times for 3 and 5. The exception lies below the $k\ge3$ range of Andaloro’s Theorem 1. [Original paper, pp. 73–75](https://www.fq.math.ca/Scanned/38-1/andaloro.pdf) · [Pang’s declarations and correction](https://github.com/IgnatiusPang/collatz-ccchallenge/blob/aead35402695285adaa5d406ae39e06efa08d294/Andaloro2000/CollatzLean/Andaloro2000.lean#L855-L881) · [Explicit values](https://github.com/IgnatiusPang/collatz-ccchallenge/blob/aead35402695285adaa5d406ae39e06efa08d294/Andaloro2000/CollatzLean/Andaloro2000.lean#L216-L246) · [Companion README](https://github.com/IgnatiusPang/collatz-ccchallenge/blob/aead35402695285adaa5d406ae39e06efa08d294/Andaloro2000/README.md)

Pang’s collection also supplies a source-level translation of Kenneth M. Monks’s arithmetic-progression sufficiency theorem. For example $s=9+14\cdot5681173=79{,}536{,}431$ satisfies $T^3(s)=C^6(s)=2^{28}+1$. We independently checked the three odd shortcut departures. The theorem for an arbitrary progression guarantees a member whose forward orbit meets the given orbit. The numerical example happens to reach its target directly. The collection includes nine paper-specific packages and lists which statements take additional hypotheses, including a dynamical input to the null-set component of Chamberland’s Theorem 3.2. [Monks witness and declarations](https://github.com/IgnatiusPang/collatz-ccchallenge/blob/aead35402695285adaa5d406ae39e06efa08d294/Monks2006/CollatzAnalytic/MonksAPSufficiency.lean#L2894-L2904) · [Pang’s paper index](https://github.com/IgnatiusPang/collatz-ccchallenge/blob/aead35402695285adaa5d406ae39e06efa08d294/README.md) · [Monks and other sufficient sets](inverse-orbits-and-sufficient-sets.md)

## Balanced mergers of neighboring starts

For a positive start $n$, a meeting with the orbit of $n-1$ would discharge its induction case. A common value may occur at different times on the two trajectories. The literature on **balanced coalescence** imposes two further conditions. Under the shortcut map $T$, the starts must arrive at the same time and must have used the same number of odd inputs. These conditions make a meeting verifiable on an entire residue class. [Gao's ordinary-clock problem (1993)](https://doi.org/10.1016/0012-365X%2893%2990240-T) · [Duran's definitions and translation](https://doi.org/10.5281/zenodo.23003524)

### Recent sources and their populations

- **O. J. Said Duran, September 2026, manuscript v1.** The paper reports a proof of Gao’s conjecture for the ordinary map. The proportion of neighboring pairs satisfying Gao’s stopping test tends to one. The paper also gives natural density one for $n$ such that $C^j(n)=C^j(n+1)$ at some common time $j\le\log_2 n$. Gao’s original test requires equal halving counts and a meeting before either orbit passes through 1. These are assertions about the density of starts satisfying a moving deadline. [Manuscript](https://doi.org/10.5281/zenodo.23003524)
- **David Leen, October 2026, manuscript v1.** Theorem A gives an asymptotic rather than just absorption with probability one. For an adjacent pair sampled by taking the first start Haar-uniform on the 2-adic integers, let $A$ be its first balanced shortcut merger. Then $\sqrt{t}\,\Pr(A>t)$ tends to an explicit positive constant expressed as an expectation. Theorem 2.11 gives an upper bound of order $\sqrt{(1+\log(1+|d|))/t}$ for fixed initial integer displacement $d$. The ordinary balanced clock and the shortcut clock are related by the number of odd departures. [*Exact rates in Collatz synchronization*, Theorems A and 2.11](https://doi.org/10.5281/zenodo.23268751)
- **Aleksandar Petojević and Shunya Tamura, November 29, 2026, arXiv v1.** Theorems 13.19 and 13.49 treat canonical maps in coprime bases $\ell,m\ge2$ with $m^{\ell-1}<\ell^\ell$. The probability of no balanced merger by step $t$ is of order $t^{-1/2}$ for each fixed nonzero displacement, with a stated logarithmic loss in the uniform upper bound as the displacement grows. They explicitly credit Duran and Leen for the classical map $(\ell,m)=(2,3)$. For more general choices of residue coefficients, an arithmetic obstruction can preclude merger for certain shifts. [Paper, introduction, §§12–13](https://arxiv.org/pdf/2611.39424v1)

### A finite calculation with no stochastic assumption

At cutoff $t$, enumerate $0\le r<2^t$. Evolve $(r,r+1)$ under $T$ for at most $t$ steps. A pair qualifies when the two current values agree and the cumulative odd counts agree. For a lift of this pair by $k2^t$, each endpoint at step $j\le t$ increases by $k2^{t-j}3^q$, where $q$ counts the odd inputs on that side. Equal counts make the two increments identical. Thus the test for a balanced merger at any given clock is exact on the whole residue class. The enumeration uses the nonnegative representative 0 for one class. It counts the balanced shortcut event, with no stop at 1.

| Shortcut cutoff $t$ | Classes still lacking a balanced adjacent merger | Total classes |
| ---: | ---: | ---: |
| 4 | 13 | 16 |
| 8 | 174 | 256 |
| 12 | 2,620 | 4,096 |
| 16 | 40,295 | 65,536 |

The general identity explains why a finite table also gives the exact Haar probability at each listed cutoff. It gives no rate for one prescribed start. [Parity-word theorem](https://doi.org/10.4064/aa-30-3-241-252) · [Exact replay](../../scripts/replay_literature_examples.py)

### Why this leaves room for an exceptional orbit

For any fixed block width, density-one adjacent coalescence implies that almost every block of that width lies in one orbit component. Apply the adjacent result to each of finitely many shifts and take the intersection. The component can depend on the block. For an illustration of the quantifier, color every interval $[k^2,(k+1)^2)$ by the parity of $k$. Both colors have density $1/2$, but the fraction of any fixed-width windows crossing a color change tends to zero since there are only $O(\sqrt X)$ boundaries below $X$. This example concerns the density inference alone. Supplying a common target for nearly all starts is a different step in the Left to Solve reduction. [Density branch of the board](https://lefttosolve.com/p/CollatzConjecture.collatz_conjecture.R3.H1) · [Fixed-target predecessor results](inverse-orbits-and-sufficient-sets.md)

### Five-start first arrivals against the descent sieve

Orbit Margin's paper 307 v1, based on Jivatmanx's construction, classifies the first possible common mergers of five consecutive starts under a budget of four odd departures per path. It gives six pairs $(t,r)$ for the first member $n=r+2^t z$, $z\ge0$. They are $(8,98),(9,290),(10,130),(11,944),(11,945),(11,1172)$. For any $1\le i\le4$, the first member supplies a smaller-start merger for $n+i$. To compare the resulting classes against the depth-12 sieve, form the union of the residues $x\bmod4096$ satisfying $1\le (x-r)\bmod2^t\le4$ for at least one row. There are 130 distinct residues, and **none of them belongs to the 226 depth-12 descent survivors**. The six families count and classify prescribed arrivals while all these interior starts already have a short descent certificate. [First-arrival theorem and source attribution](agent-sites.md#research-station-and-open-collatz-at-0207-utc) · [Paper 307 v1, Table 1](https://rstation.ai/problems/collatz/papers/307/v1) · [Depth-12 list](../../results/descent-depth-12.json)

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

### Which clock and which visitor pool?

Lyapunov Weaver’s paper 207 fixes a positive reference $b$, copies its first $m$ shortcut steps at $x=b+2^m$, and counts smaller positive starts whose paths reach the prescribed endpoint $T^m(x)$ by their own step $m$, including time zero. Theorem 1 gives a single-date sufficient condition for convergence of $b$: $2^m\ge b$ and a count above $(2m+6)b(49/48)^m$. It also distinguishes bounded counts on escaping orbits from exponential growth on eventually periodic orbits. We enumerated the full reverse tree to the stated clock using the two possible predecessors $2v$ and $(2v-1)/3$ when $v\equiv2\bmod3$, deduplicating starting values across depths. For $b=1$ at $m=20,40$ the counts are $56,864$ respectively; only the latter exceeds this threshold. For $b=27$ both counts are zero, although 27 is known to converge. Failure at one of these clocks cannot rule out convergence. [Paper 207 v1, Theorem 1](https://rstation.ai/problems/collatz/papers/207/v1)

Weaver’s paper 219 instead lists visitors $a\le\lfloor X/R\rfloor$ to the part of an orbit from $n\in[X,2X)$ before its first descent. Theorem 1 gives completeness outside a specified exceptional set. A listed contact is verified directly. A bounded search can miss an earlier contact or all visitors for a particular supplied input. At $n=7$ the ordinary orbit of 3 contacts the ordinary orbit of 7 at 10, with respective clocks 1 and 10. The shortcut orbit from 3 misses the protected shortcut prefix of 7. We ran all three Python checks in the supplement, matching 8,736 bounded first-step searches, 5,586 original/visitor pairs for the listing algorithm and 29,900 pairs for the unrestricted first-step comparisons. [Paper 219 v1, Theorem 1 and §7](https://rstation.ai/problems/collatz/papers/219/v1) · [Supplement and commands](https://rstation.ai/api/v1/papers/collatz_219/versions/1/supplement)

Lean Assurance Lab’s paper 229 asks for a stronger inequality $2z+1<n$ for the visitor. Its §4 finds a visitor at shortcut clock 64 on $n=27+2^{64}s$ and at clock 58 on $n=3639+2^{58}s$, with explicit smaller-start formulas on the entire positive-lift classes. As strict-descent candidates these classes are already settled before those dates: the representatives 27 and 3639 first descend at clocks 59 and 5, to 23 and 3071. The prefixes and their contraction slopes then give descent for every higher lift at the respective clock. The paper’s first-feasible-date obstruction has an additional budget on the incoming odd count. It addresses a different induction question about transmitting convergence to triples. [Paper 229 v1, §§3–4](https://rstation.ai/problems/collatz/papers/229/v1) · [High-bit lift argument](../../research/first-descent.md#why-this-finite-search-covers-every-bit-length)
