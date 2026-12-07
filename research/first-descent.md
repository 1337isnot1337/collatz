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
