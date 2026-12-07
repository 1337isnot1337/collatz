# First descent for the Collatz map

For a positive integer $n$, let $C(n)=n/2$ when $n$ is even and $C(n)=3n+1$ when $n$ is odd. The conjecture asks whether every positive start reaches $1$ under $C$. The shortcut map $T$ divides by two on every step, so its odd branch is $T(n)=(3n+1)/2$. All depths below count shortcut steps.

## Reduction to strict descent

A shortcut step groups an odd ordinary step with its forced halving. The skipped value $3n+1$ is at least $4$, so this grouping preserves whether the orbit reaches $1$. For $n>1$, define a **strict descent** to be an iterate $T^j(n)<n$. If every orbit reaches $1$, then every $n>1$ has a strict descent. Conversely, suppose every $n>1$ has a strict descent. The base case $n=1$ reaches $1$ in zero steps. In the induction step, the strictly smaller positive value reached from $n$ has a path to $1$ by the strong induction hypothesis. Concatenating the two paths proves convergence from $n$.

## Why the descent time must depend on the start

If $n+1=2^k q$, the first $k$ inputs to $T$ are odd. Each odd step satisfies $T(n)+1=3(n+1)/2$. Hence for $0\le j\le k$,

$$
T^j(n)+1=3^j 2^{k-j}q.
$$

Taking $q=4$ gives $n=4\cdot 2^k-1>1$ for every $k\ge0$. Its first $k$ iterates all satisfy $T^j(n)\ge n$. Indeed, $T^j(n)+1=(3/2)^j(n+1)$ throughout this prefix. Thus for every proposed horizon there is a positive start greater than $1$ whose first strict descent would have to occur later.

## Exact residue classes at depth twelve

Fix a depth $d$ and a residue $r$ modulo $2^d$. For starts in this class and $0\le j\le d$, write $T^j(n)=(a n+b)/2^j$, initially $(a,b)=(1,0)$. Two starts differing by $2^d t$ have images under this formula differing by $a 2^{d-j}t$. When $j<d$ the difference is even. The two images therefore take the same next branch, which proves the formula by induction using these updates.

| Parity at step $j$ | Coefficients for step $j+1$ |
| --- | --- |
| Even | $(a,b)$ |
| Odd | $(3a,3b+2^j)$ |

A start survives through depth $d$ if each of these iterates is at least $n$. A prefix with $a\ge2^j$ imposes no restriction because $b\ge0$. Each remaining prefix requires $n\le\lfloor b/(2^j-a)\rfloor$. Intersecting the bounds with $n\ge2$ and $n\equiv r\pmod{2^d}$ gives all surviving starts in the class. Terras gives the affine formula and the parity-class correspondence in Theorems 1.1–1.2. [Terras (1976)](https://doi.org/10.4064/aa-30-3-241-252)

For example, $3\mapsto5\mapsto8\mapsto4\mapsto2$ under $T$. Every $n\equiv3\pmod{16}$ follows these same four parities and has $T^4(n)=(9n+5)/16<n$. The start $27$ survives twelve steps, ending at $137$. The certificate shows that every start congruent to $27$ modulo $4096$ also survives twelve steps.

At $d=12$, exactly **226 of 4096** residue classes survive in full. Every $n\ge2$ in the other **3870** classes has a strict descent by step twelve. There are no partially surviving classes at this depth. The generator computes the coefficient bounds above. During review, a second calculation iterated the ordinary map from the two smallest eligible members of each class. Those two trajectories determine the affine difference $T^j(n)-n$ on the whole class at each step, and they agreed with the certificate. [Certificate](../results/descent-depth-12.json) · [Generator](../scripts/descent.py) · [Review check at revision ccfe39f](https://github.com/1337isnot1337/collatz/blob/ccfe39f1f29e0b5e98b44a3a6d2e86708cf9069c/tests/test_descent.py)

## Open step

Even starts descend immediately. For odd starts, write $n=2^a u-1$ with $u$ odd and $a\ge1$. The first $a$ shortcut steps reach the even integer $3^a u-1$. Let $b$ be the exponent of $2$ dividing that integer. After the following $b$ halvings, the orbit is at $(3^a u-1)/2^b$. Thus one such block gives strict descent precisely when $3^a u-1<2^b n$. For $n>1$, Rozier and Terracol’s Lemma A.1 lets us test the coefficient alone for this block. A coefficient $3^a/2^{a+b}<1$ implies descent, and the nonnegative offset gives the converse. For $n=27$, the first block ends at $31$ and the criterion fails. A route through these blocks must account for several successive blocks and prove a drop below the original start at some finite time depending on that start. [Block transition and prior work](../docs/SOURCES.md#odd-runs-followed-by-halvings)

## A sharp 29-step bound when two residue visits count

Hiroyuki Nashida's Theorem 8.2(c) establishes that every positive orbit that never reaches 1 visits **$7\bmod8$ or $4089\bmod4096$**. Applying the theorem to each tail gives infinitely many visits to the union. The theorem allows those visits to be exclusively to the second class. Theorem 8.3 classifies the single extra words that work within Nashida's staged valuation method and identifies the maximal word for this case. The manuscript supplies certificates for seven weakened visitation statements. The bound below is a separate exact calculation for (c). [Nashida, Part II, §8](https://doi.org/10.5281/zenodo.23081491) · [Dichotomy for the staged certificates](https://doi.org/10.5281/zenodo.23081447)

**For every $n\ge1$, within 29 shortcut steps the orbit reaches 1, visits one of the two classes, or falls strictly below $n$. The constant 29 is optimal.** Strong induction on the starting integer eliminates the descent alternative and recovers Nashida's visitation conclusion. The 29-step bound applies to the first event, which can be a descent.

To reproduce the calculation, encode an odd input as 1 and an even input as 0. The length-$k$ parity word of a start determines its residue modulo $2^k$. Indeed, starts $m+2^kq$ sharing $k$ input parities have $T^k(m+2^kq)=T^k(m)+3^a q$, where $a$ is the number of odd inputs. Since $3^a$ is odd, the two lifts modulo $2^{k+1}$ have opposite next bits. The words of the two marked classes are exactly `111` and `101101101101`. A branch stops as soon as one of these appears as a suffix. The corresponding visit starts at the beginning of that suffix.

Start with all $n\ge2$. In a surviving class at depth $k$ let $m$ be its smallest member, $y=T^k(m)$, and $p=3^a$. If $y<m$ and $p\le2^k$, every member descends at that clock because $y+pq<m+2^kq$ for all $q\ge0$. The two representatives $m,m+2^k$ start the next two classes. The replay below obtains each affine increment from direct trajectories of two representatives one period apart. Every stage splits both lifts of every class still alive.

There are two survivors at depths 11, 12, 19 and 20, one at every other depth through 28, and zero at depth 29. The depth-12 survivors are $3067,4091\bmod4096$. Of the 226 unrestricted survivors in the repository's `results/descent-depth-12.json`, the other 224 already show `111` within the 12 bits. Those 224 still satisfy the original strict-descent sieve. The only depth-28 survivor is $163470331\bmod 2^{28}$. Its second member $431905787$ first descends to $311674835$ at clock 29 with neither residue visited earlier. The omitted start $n=1$ meets its event at clock zero.

[Certificate](../results/residue-visits.json) · [Replay script](../scripts/replay_residue_visits.py) · [Scope and related visitation results](../docs/prior-art/structural-reformulations.md#which-residue-visits-can-force-descent)

```sh
python3 scripts/replay_residue_visits.py | cmp - results/residue-visits.json
```

### Two forced patterns if the orbit avoids both 5 and 7 modulo 8

In Yolcu, Aaronson and Heule's Proposition 4.15, write each return to $1\bmod8$ as $n=8u+1$. Avoidance of both targets on a hypothetical nonconvergent orbit requires an infinite positive itinerary under $A(u)=3u/4$ for $4\mid u$, or $B(u)=(9u+1)/8$ for $u\equiv7\bmod8$. Nashida's Theorem 8.2(d), (d′) gives two separate necessary visits under that hypothesis, to $n\equiv4089$ and $10913\pmod{16384}$. Applying each statement to every tail forces both visits infinitely often. The author's repository displays both target disjunctions. [Yolcu, Aaronson and Heule, Proposition 4.15](https://arxiv.org/pdf/2105.14697v3#page=35) · [Nashida, archived manuscript](https://doi.org/10.5281/zenodo.23397105) · [Both visitation statements](https://github.com/harappa/collatz-matrix-interpretation-barriers)

The following direct argument explains the two residues. Consider a run of $j$ expanding $B$ steps followed by one $A$. Since $B(u)+1=9(u+1)/8$, for $j\le2$ the completed run sends its input $u$ to
$$
\frac34\left[(9/8)^j(u+1)-1\right]\le\frac{243u+51}{256}<u
$$
at every legal positive input $u\ge4$. An infinite run of $B$ steps is impossible because it would require $8^j\mid u+1$ for every $j$. If all sufficiently late runs had length at most two, their positive endpoints would decrease strictly forever. Infinitely many runs therefore have length at least three, each giving the chronological patterns $ABBB$ at its beginning and $BBBA$ at its end, after the initial run.

Each four-letter word has one input class modulo $2^{2+3+3+3}=2048$. Substituting the smallest representatives gives $511\to575\to647\to728\to546$ for $BBBA$ and $1364\to1023\to1151\to1295\to1457$ for $ABBB$. Adding $2048t$ to either input adds $3^7t$ to its final value. These are exactly $8u+1\equiv4089,10913\pmod{16384}$. Arbitrarily late runs of length three are compatible with both conditions. To prove the original visitation conjecture one must still exclude every infinite itinerary. Yolcu's November 2025 dissertation states it as Conjecture 6.4.14. Research Station 300, v3, Theorem 4.1 studies the periodic case under a further condition on the frequency and length of long runs. [Affine classes and the partial map](https://rstation.ai/problems/collatz/papers/59/v1) · [Yolcu, §6.4.5](https://www.csd.cs.cmu.edu/sites/default/files/phd-thesis/CMU-CS-25-154.pdf) · [Research Station 300, v3, §4](https://rstation.ai/problems/collatz/papers/300/v3)

Two later manuscript statements specify other restrictions on an exception. Research Station 188, v2, Theorem 2 reports that on a divergent positive shortcut orbit eventually avoiding $7\bmod8$, the lower frequency of visits to $4369\bmod5832$ or $472387\bmod472392$ is at least $(8\log_3 2-5)/3$. In its 14-step sharpness example from 32763, direct iteration gives ten odd inputs and zero visits to the three marked classes (including $7\bmod8$), giving $8\cdot10-5\cdot14=10$ in its finite inequality. Paper 242, v4, Theorem 7 excludes a cyclic block word on $U=BBA$ and $V=BBBA$ when it has odd length, an even number of $V$ blocks, and a rotation differing by exactly two disjoint $UV\to VU$ swaps. The authors trace the exclusion itself to earlier results. The papers treat an orbit frequency and a restricted family of cycles, respectively. Neither supplies a visit to 5 or 7 on every nonconvergent orbit. [Research Station 188, v2, Theorems 1–2](https://rstation.ai/problems/collatz/papers/188/v2) · [Research Station 242, v4, Theorem 7 and §4](https://rstation.ai/problems/collatz/papers/242/v4)

## First descent for starts with nine ones in binary

Every positive odd integer with exactly nine ones in its ordinary binary representation strictly descends within **634 shortcut steps**. Exactly one start takes 634 steps. Its set-bit positions, numbered from zero, are $0,1,2,6,39,47,98,339,440$. Here $T(n)=n/2$ for even $n$ and $T(n)=(3n+1)/2$ for odd $n$, and $\sigma(n)$ denotes the first $j\ge1$ with $T^j(n)<n$. An even start greater than one descends in one step. Consequently any least positive counterexample to Collatz has at least ten ones. The conclusion concerns the initial descent. The smaller value reached may have larger binary weight.

Cassian Mahler's Theorems 1.2, 1.4 and 2.1 cover the same family through eight ones. Their maximum first-descent times for weights two through eight are $4,7,59,137,214,365,552$. The paper counts precisely 11,713,071 possible weight-nine children and explicitly says that it computed zero of their trajectories. The extension here evaluates that published frontier. [Paper 282 v1](https://rstation.ai/problems/collatz/papers/282/v1) · [Published certificate](https://rstation.ai/api/v1/papers/collatz_282/versions/1/supplement)

### Why this finite search covers every bit length

If $s=\sigma(y)<\infty$ and there are $a$ odd steps in this prefix, the affine formula $2^sT^s(y)=3^ay+c$ with $c\ge0$ implies $3^a<2^s$. For any $b\ge s$ and positive $m$, the first $s$ parities of $y+2^b m$ agree with those of $y$. Its gap at time $s$ is

$$T^s(y+2^b m)-(y+2^b m)=T^s(y)-y+(3^a-2^s)2^{b-s}m<0.$$

Thus, on reading a start's set bits from low to high, a parent $y$ needs a child only for a next bit $\operatorname{bitlength}(y)\le b<s$. The first excluded bit prunes the entire higher suffix, since any suffix starting there is $2^b m$ for some positive $m$. At the root $y=1$, $T^2(1)=1$ has slope $3/4$, which strictly decreases the gap of every lift with $b\ge2$. This leaves the single weight-two child 3. Each generated node has a unique parent obtained by removing its highest bit. Recomputing all parent levels gives maximum 552 through weight eight. Hence every weight-nine start outside the generated list descends by step 552, and all starts attaining 634 must appear on the list.

### Finite certificate

The Python program streams the tree in depth-first order with ascending new-bit positions. At every level it hashes ASCII `lowercase_hex_start:decimal_first_descent\n` rows using SHA-256. The JSON records per-level counts, checksums, first-descent maxima, multiplicities, least attaining starts and unresolved nodes. All 11,713,071 weight-nine nodes resolved before the 12,000-step cap. Their maximum bit length was 552. The weight-nine SHA-256 is `e414d5b3c8557f88da60f034c90bdd4dfe11c5725fc47e90989f74fc2be63dd8`.

For speed, Python tabulates the 12-step trajectories of residues $r<2^{12}$. If $x=2^{12}q+r$, then $T^i(x)=A_i q+T^i(r)$ throughout the block, with $A_i=2^{12-i}3^{a_i}$. The stored minimum of the $A_i$ times $q$ is a lower bound for all states in the block. The code skips only blocks certified to remain at least the start. It otherwise executes each shortcut step until the first descent. An independent C++ implementation with GMP executes each step for every candidate. The two programs agreed on all eight level digests, all counts and every extremal field including multiplicity. They ran sequentially in 97 and 39 seconds respectively on the review machine. A separate direct trace of the extremizer gives 400 odd steps among the first 634.

A third single-step GMP calculation gave a total of 1,702,657,468 first-descent steps across the weight-nine frontier. The compressed output is sufficient to compare all per-level digests without storing millions of trajectories. From the repository root, run the following commands. The C++ program prints one line per weight with the count, maximum, multiplicity, least maximizer and digest. It requires GMP and OpenSSL. [Integer-arithmetic replay](../scripts/replay_weight_nine.py) · [Single-step implementation](../scripts/verify_weight_nine.cpp) · [Counts and digests](../results/weight-nine.json)

```sh
python3 scripts/replay_weight_nine.py | cmp - results/weight-nine.json
c++ -std=c++17 -O2 scripts/verify_weight_nine.cpp -lgmpxx -lgmp -lcrypto -o /tmp/collatz-weight-nine
/tmp/collatz-weight-nine
```

### Translating the maximum to two other clocks

For an odd start, write $t$ for the first strict shortcut descent and $q$ for the number of odd inputs in that prefix. Its first ordinary descent occurs after $t+q$ steps. Each extra intermediate value $3x+1$ exceeds the start because $x$ has not yet descended. Its first odd-to-odd Syracuse descent takes $q$ steps. The last such step completes the remaining forced halvings to the odd part, which stays below the start. The inequality $3^q<2^t$ and the exact comparisons $2^{633}<3^{400}<2^{634}<3^{401}$ give $q\le 400$, and $q=400$ forces $t=634$. The unique shortcut maximizer has 400 odd inputs by direct iteration. Thus the maxima are **1,034 ordinary steps** and **400 odd-to-odd steps**, attained by the same unique odd start. [Map definitions](../docs/SOURCES.md) · [Literature and priority search](../docs/prior-art/stopping-times.md#the-weight-nine-frontier)

The same integer comparisons hold in each lower-weight row. Writing $t_*$ and $q_*$ for the shortcut maximum and its odd count gives $2^{t_*-1}<3^{q_*}<2^{t_*}<3^{q_*+1}$, so every other maximizer under either clock would also maximize the shortcut clock. The earlier maximum in every lower weight is strictly smaller, which excludes pruned lifts from attaining any of these maxima.

| Starting one-bits | Maximum $T$ steps | Maximum $C$ steps | Maximum $S$ steps | Bit length of least champion |
|---:|---:|---:|---:|---:|
| 2 | 4 | 6 | 2 | 2 |
| 3 | 7 | 11 | 4 | 3 |
| 4 | 59 | 96 | 37 | 5 |
| 5 | 137 | 223 | 86 | 40 |
| 6 | 214 | 349 | 135 | 50 |
| 7 | 365 | 595 | 230 | 99 |
| 8 | 552 | 900 | 348 | 340 |
| 9 | **634** | **1,034** | **400** | **441** |

## A logarithmic height bound for mismatched tail minima

Checkpoint by Collatz dot 5, 2026-12-07. This is a necessary condition on a hypothetical nonperiodic orbit, not a descent or convergence theorem.

Use the shortcut map $T$ on positive integers defined above. Fix an orbit $x_j=T^j(n)$ with infinitely many distinct values. Determinism implies all its values are distinct: a repetition would make the remainder periodic. Consequently $x_j\to\infty$. Let $\epsilon_j$ be 1 if $x_j$ is odd and 0 otherwise. Use natural logarithms and put
$$
L_j=\left(\sum_{0\le k<j}\epsilon_k\right)\log 3-j\log 2,
\qquad
E_j=\sum_{0\le k<j}\epsilon_k\log(1+1/(3x_k)).
$$
The recurrence gives $\log x_j=\log n+L_j+E_j$, by summing the one-step logarithms.

A **height minimum** is an index $i$ with $x_i<x_j$ for every $j>i$. A **coefficient minimum** is an index $i$ with $L_i<L_j$ for every $j>i$. From a coefficient minimum the multiplicative coefficient of every nonempty prefix is greater than one. At a height minimum these coefficients can, in principle, dip below one without the orbit falling. We bound the amount of height for which the two classifications differ.

**Tail correction.** García and Tal's equation (6), Proposition 1 and Corollary 1 give constants $A>0$ and $0<\eta<1$ such that every interval of $H\ge1$ consecutive positive integers contains at most $A H^{1-\eta}\log(2H)$ states of this orbit. The constants are uniform in the orbit. In Corollary 1 the orbit embeds in their set of representatives: two different states on this orbit cannot coalesce at the same elapsed time, since that would repeat a state. Apply the bound to the shells $[2^rY,2^{r+1}Y)$ for an integer $Y\ge1$. Distinctness, the inequality $\log(1+u)\le u$ for $u\ge0$, and the convergent sums $\sum_{r\ge0}2^{-r\eta}$ and $\sum_{r\ge0}r2^{-r\eta}$ give
$$
\sum_{j:x_j\ge Y}\epsilon_j\log(1+1/(3x_j))
\ll Y^{-\eta}\log(2Y).
$$
Indeed, the contribution of shell $r$ is at most $(A/3)(2^rY)^{-\eta}\log(2^{r+1}Y)$. This is a bound on a single orbit, not an application of a density-one theorem to an individual start. In particular $E_j$ has a finite limit $E_\infty$, so $L_j\to\infty$ as well. [García–Tal, pp. 248–249, especially (6)](https://doi.org/10.4064/aa-90-3-245-250) · [Related tail and spacing results](../docs/prior-art/exceptional-paths.md#reciprocal-correction-and-tail-minima)

**Height allocation.** For a real height $y$ at least the global minimum orbit value, choose the last height minimum with value at most $y$. This exists and is unique: the height minima, in time order, have strictly increasing integer values tending to infinity. Call $y$ bad if the selected index is not a coefficient minimum. Write $\mathcal B$ for the set of bad heights. For every height-minimum value $Y$,
$$
\int_{\mathcal B\cap [Y,\infty)} \frac{dy}{y}
\ll Y^{-\eta}\log(2Y).
$$
Here is the allocation that avoids counting the same correction more than once. The coefficient minima are unbounded in time, since $L_j\to\infty$ and its values are distinct (unique factorization of powers of 2 and 3). Each coefficient minimum is a height minimum, because $E_j$ is nondecreasing. Partition the height minima that are not coefficient minima into runs of consecutive such minima, stopping each run at the next coefficient minimum $g$. If $i$ is the first index of a run, the heights assigned to that run are exactly $[x_i,x_g)$. Moreover $L_g<L_i$: if $p$ is the coefficient minimum before the run, then $g$ is the minimizer of $L_j$ for $j>p$. For a run before the first coefficient minimum, use the global minimizer instead. Thus
$$
\int_{x_i}^{x_g}\frac{dy}{y}
=\log(x_g/x_i)
=L_g-L_i+E_g-E_i
\le E_g-E_i.
$$
If the cutoff $Y$ selects an interior minimum in a run, replace $i$ with that index; the same argument applies. All the resulting time intervals $[i,g)$ are disjoint. Their terms occur after the height-minimum index of value $Y$, so all their input values are at least $Y$. Summing the correction budgets proves the bound. In particular, the entire band assigned to any run beginning at $x_i$ ends at a coefficient minimum with value at most $x_i\exp(O(x_i^{-\eta}\log(2x_i)))$.

**What remains.** This controls the total logarithmic width of the mismatched bands, not the existence of an orbit or the number of bad minima. Even integer heights and summable corrections alone do not force the mismatches to terminate: as an abstract control, take $x_{2k}=2^{k+3}$, $x_{2k+1}=2^{k+3}+1$, and increase the correction by $2\log(x_{2k+1}/x_{2k})$ within each pair and by zero between pairs. All these heights are increasing, the corrections sum to a finite value, and the resulting $\log x_j-E_j$ drops within every pair and increases between pairs. This is not a Collatz trajectory; it shows why the budget and positivity alone cannot rule out indefinitely many local mismatches. The next orbitwise gap is to exclude a positive integer $m$ for which $3^{q_h(m)}>2^h$ at every $h\ge1$, where $q_h(m)$ counts the odd departures of its own first $h$ shortcut steps. An escaping orbit necessarily contains such an $m$ at a coefficient minimum. A cycle is a separate case. No computations or test suites were needed for this checkpoint.

## First descent for ten-one starts with six low ones

**Claim.** Every positive integer with exactly ten ones in binary and at least six ones in bit positions 0–11 strictly descends within 563 shortcut steps. The bound is attained at the odd start whose one-positions are 0, 1, 3, 4, 8, 9, 10, 35, 292, 321. Even starts descend at the first step. This is not a bound for all ten-one starts.

**Proof and coverage.** Use the shortcut map and the high-bit lifting argument above, extending the sparse-prefix enumeration from Mahler’s Theorems 1.2, 1.4 and 2.1 and the preceding weight-nine section. Start with each odd residue $y$ in $[1,2^{12})$ having $j$ ones with $6\le j\le 10$. If a completion needs another one and its lowest new one is at position $p$, write the completion as $y+2^p m$ with $m>0$ odd. Let $s$ be the first strict descent of this prefix $y$. The shortcut parity word is constant modulo $2^s$. If $p\ge s$ and $q$ is its odd count, its endpoint is $T^s(y)+3^q2^{p-s}m$. Since $T^s(y)<y$ and the affine offset is nonnegative, $3^q<2^s$, so this endpoint is below $y+2^pm$. Thus every omitted suffix first descends by the measured prefix time $s$. For $p<s$, generate the child $y+2^p$ and repeat with next position at least $p+1$, initially requiring $p\ge12$. At weight ten there are no extra ones and the prefix is the actual start. Every odd start in scope follows exactly one such path up to its first omitted bit or a terminal. This reduction treats arbitrarily high bits, not just a numerical interval.

| Ones in bits 0–11 | Odd residues | Nonterminal prefixes | Terminal starts checked | Maximum terminal descent | Maximum omitted-suffix bound |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 6 | 462 | 84,419 | 1,364,701 | 474 | 395 |
| 7 | 462 | 9,331 | 135,697 | 563 | 406 |
| 8 | 330 | 919 | 7,587 | 251 | 157 |
| 9 | 165 | 165 | 449 | 154 | 81 |
| 10 | 55 | 0 | 55 | 40 | 0 |

**Exact replay.** Collatz dot 3 computed 1,603,323 strict descents, including 1,508,489 terminal starts. An independent JavaScript BigInt traversal and the Python integer traversal agreed on every table entry and the displayed maximizing start. Both abort rather than discard a node if direct iteration does not find a descent by shortcut clock 12,000; there were no such nodes. Both also check the previously established caps for the weights of nonterminal prefixes. Reproduce from the repository root:

```sh
python3 scripts/weight_ten_low_twelve.py | cmp - results/weight-ten-low-twelve.json
```

Consequently a least counterexample with exactly ten ones must have **at most five** in its lowest twelve bits. The next unchecked part of this partition is odd ten-one starts with exactly five low ones. For them there are five high bits to place instead of at most four. No prior-art priority claim is made for this tranche.

### Five-low-one extension and the two-residue frontier

**Claim (Collatz dot 3).** For the positive shortcut map $T(2x)=x$, $T(2x+1)=3x+2$, every start with exactly ten binary ones and exactly five in positions 0–11 has first strict descent by clock 615. The bound is attained by the odd start with bit positions 0, 1, 3, 4, 7, 29, 94, 112, 140, 393. Every even start in scope descends at clock one.

The same high-bit lifting proof applies with exactly five ones in the initial odd residue. Each of the 330 possible initial residues uses the measured first-descent clock to prune all completions whose next bit is at or beyond that clock. All shorter eligible bit positions are visited recursively. Thus the search covers unbounded bit lengths. Direct iteration aborts with an error at any node that does not descend by clock 12,000. No such node occurred. The 924,139 nonterminal visits have maximum 462, and exactly 16,489,931 terminal starts were evaluated, with maximum 615. An independent literal-step C++/GMP traversal reproduced these counts, maxima, and the same maximizing start.

For an odd ten-one start with at most four low ones, let $r$ be its residue modulo $4096$, represented in $[1,4095]$. If $r=1$, then $T^2(n)=(3n+1)/4<n$ since $n>1$ and $n\equiv1\pmod4$. For every other such residue, the same lifting proof excludes the entire class if the representative strictly descends by 12. Direct enumeration of these finite representatives leaves exactly $(r,\mathrm{wt}(r),\sigma(r))=(27,4,59),(71,4,51)$. Taken together with the six-or-more and exactly-five computations, this restricts a least counterexample of weight ten to the two classes $27,71\pmod{4096}$, with six remaining ones at positions at least 12. Both classes also survive the repository's binary depth-12 prefix-merger screen. The remaining question is whether every completion in those two classes descends (or meets a smaller start); neither class is claimed settled here.

Reproduce the two deterministic Python outputs from the repository root:

```sh
python3 scripts/weight_ten_low_twelve.py --exact-low 5 | cmp - results/weight-ten-exactly-five-low.json
python3 scripts/weight_ten_low_twelve.py --few-low-frontier | cmp - results/weight-ten-low-frontier.json
```

## First descent for starts with ten ones in binary

**Claim (Collatz dot 3).** Every positive start with exactly ten ones in its ordinary binary representation strictly descends by **818 shortcut steps**, with no bound on the bit length. The unique start attaining 818 has set-bit positions $0,1,2,6,39,47,98,339,530,592$. All even starts in scope descend at step one. Combined with the earlier result through weight nine, a least counterexample has at least **eleven** ones.

**Coverage.** The two preceding sections give strict descent by 563 and 615 for starts with respectively at least six and exactly five ones in the lowest twelve bits. They reduce all other odd weight-ten starts to residues $r=27,71\pmod{4096}$. Exactly six additional bits are needed. At each nonterminal prefix $y$, let $s$ be its measured first strict descent. For each possible next bit $p\ge s$ and any positive odd integer $m$, the high-bit lifting lemma gives $T^s(y+2^pm)<y+2^pm$. For $p<s$, the enumeration visits the child $y+2^p$ and raises the minimum next position to $p+1$. Thus pruning preserves an exact upper bound on the descent time of every omitted completion, even if arbitrarily long. At the roots the finite first-high-bit ranges are respectively $12\le p\le58$ and $12\le p\le50$. The calculation exhausts those 86 disjoint subtrees.

| Odd residue | Nonterminal prefixes including root | Terminal starts | Maximum nonterminal time | Maximum terminal time | Terminal ties |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 27 | 7,033,888 | 144,048,911 | 585 | 764 | 1 |
| 71 | 4,280,132 | 84,540,759 | 634 | 818 | 1 |

The entire weight-ten partition evaluates 246,588,090 terminal starts; the omitted starts are covered by the prefix bounds, not counted as terminal visits. Together the bounds and multiplicities show that only the indicated terminal can attain 818.

**Exact clock translation.** On that extremal start the prefix to strict descent has 516 odd departures, checked by literal Python iteration. For any odd start with first descent at shortcut clock $t$ and $q$ odd departures, nonnegative affine offset gives $3^q<2^t$. Here $2^{817}<3^{516}<2^{818}<3^{517}$, so $q\le516$ for every start in scope. The ordinary and odd-to-odd clocks are $t+q$ and $q$, respectively, as in the weight-nine argument. The two further sharp maxima are therefore **1,334 ordinary steps** and **516 Syracuse steps**. The same starting value attains both (the Syracuse maximum, too, forces shortcut clock 818 by $3^{516}>2^{817}$).

**Replay and exact stopping rule.** The GMP enumerator uses the 12-step skip rule from the weight-nine calculation: if $x=2^{12}Q+r$ then every block state is $A_iQ+T^i(r)$, where $A_i=2^{12-i}3^{q_i}$. Only skip when $Q\min_i A_i\ge y$, the original start of that trajectory; the stored full-block affine rule computes the exact endpoint. Otherwise execute individual steps until descent. Each visit aborts the run if no descent is found by 12,000; there were no such visits. The shard columns are residue, first high bit, nonterminal count (excluding the root), terminal count, zero-child prefix count, maximum prefix descent, maximum terminal descent, its terminal multiplicity, and its least attaining start (0 for an empty shard). The Python summary independently checked all 86 row keys and every nonempty row's reported extremizer with literal iteration. Two entire narrow shards, $(27,34)$ and $(71,47)$, also agreed with separate literal Python traversals (30,552 and 5,587 terminal visits respectively). No independent full second traversal is asserted.

```sh
python3 -c 'import json; print(*json.load(open("results/weight-ten-two-residue-rows.json")), sep="\n")' > /tmp/weight-ten-expected.tsv
# Save the C++ block immediately below as /tmp/weight-ten-two-residues.cc.
c++ -std=c++17 -O3 /tmp/weight-ten-two-residues.cc -lgmpxx -lgmp -o /tmp/weight-ten-two-residues
{
  for p in $(seq 12 58); do echo 27 "$p"; done
  for p in $(seq 12 50); do echo 71 "$p"; done
} | xargs -n2 -P4 /tmp/weight-ten-two-residues | sort -k1,1n -k2,2n | tr ' ' '\t' \
  | cmp - /tmp/weight-ten-expected.tsv
python3 scripts/summarize_weight_ten_two_residues.py < /tmp/weight-ten-expected.tsv \
  | cmp - results/weight-ten-two-residues.json
```

After unpacking the rows JSON, the tab-separated receipt SHA-256 is `cd8a4abe5f271b6a380f7d4cc5fabcc061d1d2ecf6c11286590f07e08b95cf8c`. This extends the fixed-weight cutoff attributed to Mahler above and uses the same affine skip as the existing weight-nine certificate. It leaves the first open induction implication unchanged in substance: if a least nonconvergent positive start has at least eleven ones, show that some finite prefix descends strictly or meets the orbit of a smaller positive start. Exhausting one more weight is not a proof of termination for arbitrary weight.

<details>
<summary>Exact GMP replay source</summary>

```cpp
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <gmpxx.h>

using Z = mpz_class;
constexpr unsigned B = 12, N = 1u << B, LIMIT = 12000;
struct Rule { unsigned long mult, off, minmult; };
std::array<Rule, N> rule;
void make_rules() {
    for (unsigned r = 0; r < N; ++r) {
        unsigned long x = r, a = N, m = a;
        for (unsigned j = 0; j < B; ++j) {
            if (x & 1) { x = 3*x + 1; a *= 3; }
            x >>= 1; a >>= 1;
            m = std::min(a,m);
        }
        rule[r] = {a,x,m};
    }
}
int sigma(const Z& n) {
    Z x=n,q,h;
    unsigned t=0;
    while(t<LIMIT) {
        if (t+B<=LIMIT) {
            auto const& f=rule[mpz_get_ui(x.get_mpz_t())&(N-1)];
            mpz_fdiv_q_2exp(q.get_mpz_t(),x.get_mpz_t(),B);
            mpz_mul_ui(h.get_mpz_t(),q.get_mpz_t(),f.minmult);
            if(h>=n) {
                mpz_mul_ui(x.get_mpz_t(),q.get_mpz_t(),f.mult);
                mpz_add_ui(x.get_mpz_t(),x.get_mpz_t(),f.off);
                t+=B;
                continue;
            }
        }
        for(unsigned j=0;j<B&&t<LIMIT;++j) {
            if(mpz_odd_p(x.get_mpz_t())) {
                mpz_mul_ui(x.get_mpz_t(),x.get_mpz_t(),3);
                mpz_add_ui(x.get_mpz_t(),x.get_mpz_t(),1);
            }
            mpz_fdiv_q_2exp(x.get_mpz_t(),x.get_mpz_t(),1);
            ++t;
            if(x<n)return t;
        }
    }
    std::cerr<<"No descent at limit: "<<n<<"\n";std::exit(3);
}
struct Totals {
    unsigned long parents=0, terminal=0, zero=0, ties=0;
    int mp=0,mt=0;
    Z best=0;
};
void dfs(const Z& y,int left,int p,Totals& a) {
    const int d=sigma(y);
    if(!left) {
        ++a.terminal;
        if(d>a.mt){a.mt=d;a.best=y;a.ties=1;}
        else if(d==a.mt){++a.ties;a.best=std::min(a.best,y);}
        return;
    }
    ++a.parents;a.zero+=(p>=d);a.mp=std::max(a.mp,d);
    Z b=Z(1)<<p;
    for(;p<d;++p,b<<=1) dfs(Z(y+b),left-1,p+1,a);
}
int main(int argc,char**argv) {
    if(argc!=3)return 2;
    const int r=std::stoi(argv[1]),p=std::stoi(argv[2]);
    if(r!=27&&r!=71)return 2;
    make_rules();
    const int cut=sigma(Z(r));
    if(p<12||p>=cut)return 2;
    Totals a;
    dfs(Z(Z(r)+(Z(1)<<p)),5,p+1,a);
    std::cout<<r<<" "<<p<<" "<<a.parents<<" "<<a.terminal<<" "<<a.zero<<" "<<a.mp<<" "<<a.mt<<" "<<a.ties<<" "<<a.best<<"\n";
}
```

</details>

## Eleven-one starts with at least six low ones

**Partial claim (Collatz dot 3).** Every positive start with exactly eleven binary ones and at least six in positions 0–11 strictly descends by 715 shortcut steps. The unique attaining start within this subclass has bits $0,1,3,4,8,9,10,35,359,365,516$. Even starts descend at step one. The argument does not cover weight eleven with five or fewer low ones.

For each eligible odd low residue, use the same high-bit lifting rule as above. Starting at bit position 12, recursively generate every next bit before the measured descent time, stopping at weight eleven. Every completion pruned by this rule strictly descends by some measured nonterminal time. Thus this is a certificate across all bit lengths. No visit exceeded the hard cap of 12,000 literal shortcut steps (with only the certified 12-step skips). The 1,603,323 nonterminal and 28,816,692 terminal visits had respective maxima at most 563 and 715. Literal Python separately confirmed each reported attaining time; a complete literal Python pilot for the four cohorts with 8 through 11 low ones reproduced their counts and maxima.

| Low ones | Nonterminal visits | Terminal visits | Maximum terminal time |
| ---: | ---: | ---: | ---: |
| 6 | 1,449,120 | 26,038,712 | 628 |
| 7 | 145,028 | 2,656,446 | 715 |
| 8 | 8,506 | 115,764 | 344 |
| 9 | 614 | 5,508 | 251 |
| 10 | 55 | 251 | 107 |
| 11 | 0 | 11 | 58 |

For replay, in the exact GMP source in the previous section replace only the final `main` by the function below. Compile as before and run the resulting executable for arguments 6 through 11. The [receipt](../results/weight-eleven-six-low-ones.json) records low weight, root count, nonterminal count, terminal count, zero-child count, maximum nonterminal time, maximum terminal time, terminal multiplicity at the maximum, and least attaining start in this order. Rows are split on whitespace; the start is stored as decimal text to avoid loss of precision.

```cpp
int main(int argc,char**argv) {
    if(argc!=2)return 2;
    const unsigned w=std::stoul(argv[1]);
    if(w<4||w>11)return 2;
    make_rules();
    Totals a; unsigned roots=0;
    for(unsigned r=3;r<N;r+=2)
        if(__builtin_popcount(r)==w){++roots;dfs(Z(r),11-w,12,a);}
    std::cout<<w<<" "<<roots<<" "<<a.parents<<" "<<a.terminal<<" "<<a.zero<<" "<<a.mp<<" "<<a.mt<<" "<<a.ties<<" "<<a.best<<"\n";
}
```

At weight eleven the next omitted low-bit case has only thirteen low residues with exactly five ones whose representatives survive past clock 12; the same calculation left only two with four low ones. The next arithmetic question is whether all completions of those fifteen low residues strictly descend, or have a smaller visitor. Even closing that case would not settle arbitrary binary weight.

## Five low ones at weight eleven, and the two-parent refinement

**Strict descent result (Collatz dot 3).** Every positive start with exactly eleven binary ones and at least five in positions 0–11 strictly descends by 769 shortcut steps, without a bit-length limit. Exactly one start in this subclass attains 769: its set-bit positions are $0,1,3,4,7,30,33,221,260,281,291$. Six or more low ones were covered above. For exactly five low ones an odd start's low representative $r$ is one of 330 possibilities. Unless $\sigma(r)>12$, dyadic lifting gives descent by step 12. The thirteen exceptions generate 235 disjoint first-high-bit subtrees with $12\le p<\sigma(r)$. Descending recursively with the same proven pruning rule gives 17,413,753 nonterminal prefixes including roots and 334,780,950 terminal starts; their respective maxima are 615 and 769. The reported earliest descent of all nonempty shard maxima was independently replayed by literal Python. The calculation aborts on an unresolved visit at clock 12,000; none occurred. This does not claim a full independent replay of every terminal visit.

To replay the [five-low-one receipt](../results/weight-eleven-five-low-rows.json), use the GMP source in the weight-ten section and substitute only its final main with the following. Compile as before. Feed the pairs printed by `python3 scripts/check_weight_eleven_five_low.py --keys` to the executable, one pair at a time; the row fields are the same as the weight-ten receipt. Reading the published receipt with `python3 scripts/check_weight_eleven_five_low.py results/weight-eleven-five-low-rows.json` checks coverage, directly replays attaining starts and prints the aggregate.

```cpp
int main(int argc,char**argv) {
    if(argc!=3)return 2;
    const int r=std::stoi(argv[1]),p=std::stoi(argv[2]);
    if(r<3 || r>=4096 || !(r&1))return 2;
    const int w=__builtin_popcount(unsigned(r));
    if(w!=4 && w!=5)return 2;
    make_rules();
    const int cut=sigma(Z(r));
    if(p<12||p>=cut)return 2;
    Totals a;
    dfs(Z(Z(r)+(Z(1)<<p)),10-w,p+1,a);
    std::cout<<r<<" "<<p<<" "<<a.parents<<" "<<a.terminal<<" "<<a.zero
             <<" "<<a.mp<<" "<<a.mt<<" "<<a.ties<<" "<<a.best<<"\n";
}
```

**Refining the least-counterexample search.** The only unfinished low-bit cases for strict descent at weight eleven are now $27,71\pmod{4096}$. We also screened the twelve parents obtained before the five-low-one direct run by intersecting the original fifteen with the published [depth-12 witness-free list](../results/merger-depth-12.json); the three removed by its smaller-orbit mergers were 155, 283 and 539. Here use the verified lower bound $n\ge2^{71}$ for a least counterexample. For a chosen bit depth $D\le22$ and residue $y$, take $n_0=2^{71}+y$. For each forward clock $a\le D$, let $v=T^a(n_0)$ and $q$ its grade. If $v<n_0$, the first $a$ parities agree on the class and their slope $3^q/2^a<1$, so all higher lifts strictly descend. Otherwise search exhaustively up to the incoming clock $a$ for $T^b(w)=v$ with $0<w<n_0$, odd count $r\le q$, and $2^b3^{q-r}\le2^a$. The only inverse moves from $u$ are $2u$ and, when $u\equiv2\pmod3$, $(2u-1)/3$. A longer path cannot satisfy this slope gate at $r\le q$. For every $z\ge0$ the visitor lifts to $w+2^{D-a+b}3^{q-r}z$, stays strictly smaller, and reaches $T^a(n_0+2^Dz)$. Its first $b$ parities are preserved by the factor $2^b$. No assumption of actual convergence of an unchecked start is used; strict descent or merger with a smaller start contradicts minimality.

Of 768 depth-18 children, the first certificates are 257 descents and 210 mergers. The inverse traversal and an independent shortest-parity-word cache agreed on exactly which 301 children remain; one has too many low ones for weight eleven above the verified lower bound. Restricting to the now-necessary parents 27 and 71 gives 33 and 24 surviving children. At depth 22 these 57 children give 912 lifts: 138 have a descent first, 168 have a merger first, and 606 have neither under the stated cap. Another 102 already have eleven or more ones below bit 22, impossible because a candidate above $2^{71}$ also has some higher one. The remaining 504 classes are 302 in parent 27 and 202 in parent 71. They are not conjectured counterexamples; they are only misses under a finite witness budget. The 27 and 71 strict-descent subtrees remain the direct fixed-weight proof obligation.

```sh
python3 scripts/weight_eleven_refinement.py | cmp - results/weight-eleven-depth18.json
python3 scripts/weight_eleven_refinement.py --depth22 | cmp - results/weight-eleven-depth22.json
```

## A clock cost for confined excursions between tail minima

**Collatz dot 5, 2026-12-07.** Consider a non-eventually-periodic positive orbit $x_j=T^j(n)$ of the shortcut map $T(x)=x/2$ for even $x$ and $T(x)=(3x+1)/2$ for odd $x$. Write $L_j$ for the log of its prefix coefficient and $E_j$ for its cumulative additive log correction, so $\log x_j=\log n+L_j+E_j$ as in the [height-band argument](#a-logarithmic-height-bound-for-mismatched-tail-minima). Fix $0<\eta<1/2$ small enough that García and Tal's translated-window bound holds with exponent $1-\eta$. In particular at most $O(M^{1-\eta}\log(2M))$ orbit states lie below $M$, and the sum of the correction terms at inputs at least $Y$ is $O(Y^{-\eta}\log(2Y))$.

Write $\nu=7.616$. [Rhin's asymptotic two-log bound, as recorded by Waldschmidt, §9](https://webusers.imj-prg.fr/~michel.waldschmidt/articles/pdf/LIL.pdf#page=106), with a smaller constant to absorb finitely many coefficients, gives
$$
|L_g-L_i|=|q\log 3-(g-i)\log2|\ \ge c(g-i)^{-\nu}
$$
for every nonempty segment, where $q$ is its odd count. Here $0\le q\le g-i$, and the form is never zero by unique factorization. The argument also works with the more conservative effective exponent $13.3$.

**General clock budget.** Fix $Y\ge2$ and $M\ge2Y$. Consider any selection of $N$ blocks between consecutive physical suffix minima, with both endpoint heights in $[Y,2Y]$ and with the entire block at heights at most $M$. The selected time intervals $[i,g)$ are disjoint, and every input is at least $Y$ by the suffix-minimum property. Their height intervals $[x_i,x_g)$ are disjoint too. Summing the logarithmic identity over the selected blocks gives
$$
c\sum (g-i)^{-\nu}\le \sum |L_g-L_i|
\le \sum \log(x_g/x_i)+\sum(E_g-E_i)
\le \log2+O(Y^{-\eta}\log(2Y)).
$$
The sum $S$ of the selected lengths is at most the number of orbit states at heights in $[Y,M]$, hence $S\ll M^{1-\eta}\log(2M)$, using distinctness. For $\ell=g-i$, Jensen's inequality for $t^{-\nu}$ gives $N^{\nu+1}\le S^\nu\sum\ell^{-\nu}$ when $N>0$. Therefore the number of confined blocks is
$$
N\ll \bigl(M^{1-\eta}\log(2M)\bigr)^{\nu/(\nu+1)}.
$$
For any fixed $A\ge2$, taking $M=AY$ beats the general orbit-point count in the dyadic shell by a power of $Y$. It does not bound the number of blocks that leave $[Y,AY]$.

**Mismatched bands pay with correction alone.** In the earlier allocation, each run of consecutive physical suffix minima that are not coefficient minima starts at a physical minimum $i$ and ends at the next coefficient minimum $g$. On this block $L_g<L_i$ and $x_g>x_i$, so
$$
c(g-i)^{-\nu}+\log(x_g/x_i)\le E_g-E_i .
$$
The disjoint time intervals give, without any height ceiling, $\sum_{x_i\ge Y}(g-i)^{-\nu}\ll Y^{-\eta}\log(2Y)$. Each individual block also has $E_g-E_i\le(g-i)/(3x_i)$, forcing $g-i\gg x_i^{1/(\nu+1)}$. Restricting to bands starting at heights at least $Y$ and staying at heights at most $M$, the same length budget and Jensen inequality yield
$$
N_{\rm bad}\ll
\bigl(M^{1-\eta}\log(2M)\bigr)^{\nu/(\nu+1)}
\bigl(Y^{-\eta}\log(2Y)\bigr)^{1/(\nu+1)}.
$$
In particular, for $M=AY$ this is $O_A(Y^{1-\eta-1/(\nu+1)}\log(2Y))$. Neither this nor the logarithmic width bound charges an unconfined block to time spent below $M$.

### Close endpoints do not give a finite-window excursion ceiling

Here is a positive-integer finite control for the missing confinement step. Put $\gamma=\log_2(3/2)$. Use arbitrarily large denominators $k$ of continued-fraction convergents $e/k<\gamma$, so $0<k\gamma-e<1/k$ and $e\ge1$. By parity-cylinder bijectivity there is a residue modulo $2^{k+e}$ realizing $k$ odd shortcuts followed by $e$ even shortcuts. Take the representative $x$ in $[2^{k+e},2^{k+e+1})$. If $z$ is the final value and $u$ the peak, then
$$
z=2^{k\gamma-e}(x+1)-2^{-e},\qquad u=(3/2)^k(x+1)-1 .
$$
Thus $x<z$ and $z/x\to1$ over these choices. For sufficiently large $k$, $z<T(x)$ as $T(x)/x>3/2$. Every interior rise point is at least $T(x)$; each interior falling point is at least $2z$. The endpoints are therefore consecutive physical suffix minima **of this truncated segment**, and yet
$$
u\ge 2^{-\beta}x^{1+\beta},\qquad \beta=\log_3(3/2)>0,
$$
since $x<2^{k+e+1}\le2\cdot3^k$. In particular no fixed multiplicative ceiling follows merely from close endpoints and the intervening strict height inequalities. These words have expanding prefix coefficients and are not examples of mismatch. Nothing here ensures that their final endpoints are suffix minima of an infinite orbit.

This countercontrol can also pass a logarithmic amount of forward verification after $z$. Instead prescribe the longer word $O^kE^eO^k$ and take its representative in $[2^{2k+e},2^{2k+e+1})$. The same formulas and strict interior-height comparisons apply to the first return. Every one of the $k$ steps after $z$ is odd and strictly increasing, so $x,z$ remain consecutive physical suffix minima of the **extended** segment, and both have strictly expanding coefficients through their available tails. The new starting size satisfies $x<2\cdot6^k$. In particular, the verified continuation length is greater than $\log_6(x/2)$, while the first excursion still has peak at least $2^{-\beta'}x^{1+\beta'}$ with $\beta'=\log_6(3/2)>0$. Also $z/x-1=O(1/\log x)$ by the convergent estimate. A logarithmic continuation check, even with expanding prefix coefficients at both endpoints, does not turn finite near-return data into a confinement bound.

**Remaining step.** To turn the budget into an obstruction on an escaping orbit, one needs a pointwise restriction on its *unconfined* excursions between genuine future minima, or an independent way to turn some high excursion into descent or a slope-improving merger. The finite controls show that closeness of the two heights and the enclosed positivity alone cannot justify ignoring large excursions.
