# Descent or a merger with a smaller start

Let $T$ be the shortcut map, with odd step $(3n+1)/2$. Suppose a positive $n>1$ satisfies $T^j(n)=T^i(w)$ for a positive $w<n$ and $i,j\ge0$. If all smaller starts reach 1, the deterministic orbit from $w$ reaches the cycle $1,2$, and the common tail reaches 1. This argument works even if the common value is larger than $n$, or $w$ has already visited 1 before the meeting. It gives a second way to discharge an induction case. It is equivalent to Collatz to ask for some such merger for every $n>1$, since an ordinary strict descent is the special case $i=0$. [Hercher, Lemma 9](https://arxiv.org/pdf/2201.00406) · [Angeltveit, §2](https://arxiv.org/abs/2602.10466v1)

Dyachenko’s October 28 preprint gives this equivalence on odd starts in Corollary A3. Its equation (A13) gives an infinite family whose larger start still exceeds its initial value at each recorded odd return. At parameter zero, 63 and 27 meet at 91 after six and eight odd returns. [Dyachenko, Appendix D](https://doi.org/10.20944/preprints202610.2887.v1) · [Affine witness and source comparison](../docs/prior-art/mergers-and-sieves.md#smaller-start-certificates-in-the-october-literature)

## Applying three existing tests to the 226 survivors

For $r$ in the existing certificate write $n=r+4096q$ with $q\ge0$. At each shortcut time $0\le j\le12$ write $T^j(n)=v_j+s_jq$. Initially $(v_0,s_0)=(r,4096)$. The shortcut map sends the pair to $(v_j/2,s_j/2)$ on an even step and $((3v_j+1)/2,3s_j/2)$ on an odd step. The stride is even through all input positions $j<12$, so those parities hold for the whole class. Each test below uses a single witness formula valid on a whole binary class or one of its nine ternary lifts. [Depth-12 certificate](../results/descent-depth-12.json) · [Terras, Theorems 1.1–1.2](https://matwbn.icm.edu.pl/ksiazki/aa/aa30/aa3034.pdf)

1. **An odd run followed by two halvings.** Let $x=T^j(n)=2^a u-1$ be odd, with $a\ge1$, $u$ odd. If $3^a u-1$ is divisible by 4, the next $a$ odd steps and two even steps send $x$ to $(3^a u-1)/4$. Starting at $w=(x-1)/2=2^{a-1}u-1$, take $a-1$ odd steps to $3^{a-1}u-1$, one even step and one odd step. This gives the same value because $3^{a-1}u\equiv3\pmod4$. Use this witness if $w<n$. The script checks the strict inequality at $q=0$ and compares slopes, and requires $j+a+2\le12$. For example $T^8(63)=T^7(31)=182$. The first block from 63 ends at $91>63$. [Hercher’s Lemma 9](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/hercher5.pdf) · [Angeltveit’s Lemma 2.9](https://arxiv.org/abs/2602.10466v1)
2. **A smaller odd predecessor of a later value.** For $y=T^j(n)\equiv2\pmod3$, its positive odd predecessor is $(2y-1)/3$. If $(2y-1)/3<n$, this is a merger. For $1\le j\le12$, the script requires $v_j\equiv2\pmod3$, $3\mid s_j$, $2v_j-1<3r$ and $2s_j\le3\cdot4096$. These are precisely the congruence and two affine comparisons needed to license the witness on the whole class. For instance $T^{11}(155)=T(111)=167$. [Angeltveit’s Lemmas 2.7–2.8](https://arxiv.org/abs/2602.10466v1)
3. **A smaller predecessor of the original start.** If $n\equiv2\pmod3$ use $(2n-1)/3$. If $n\equiv4\pmod9$, the smaller start $(8n-5)/9$ reaches $n$ in three shortcut steps. Thus the four classes $2,4,5,8\bmod9$ are excluded for a least counterexample. Each binary residue has all nine lifts modulo $9\cdot4096$ by the Chinese remainder theorem. This rule acts on the initial start independently of the two prefix tests. [Angeltveit’s Lemma 2.6](https://arxiv.org/abs/2602.10466v1)

| Test on a depth-12 survivor | Whole binary classes with a witness |
| --- | ---: |
| Odd run and two halvings at the initial start | 44 |
| Odd run and two halvings at any eligible prefix position, including the initial start | 72 |
| Smaller odd predecessor of a later value | 34 |
| Both of the preceding two tests | 24 |
| Either prefix test | **82** |
| No witness from those two prefix tests | **144** |

Of the original $226\cdot9=2034$ mixed classes, the two prefix tests cover $82\cdot9=738$. The initial preimage rule covers a further $144\cdot4=576$. Exactly **720** classes modulo **36,864** remain in this particular search, namely the 144 listed binary residues paired with $0,1,3,6,7\bmod9$. Thus the three tests together with the original first-descent certificate confine a possible **least** counterexample to $720/36864=5/256$ of all residue classes. Every original member of the 226 survivor classes still stays at or above its own start for twelve steps. [Machine-readable result](../results/merger-depth-12.json) · [Generator](../scripts/merger_sieve.py)

From the repository root, reproduce the committed certificate with the following command. The generator reads the original depth-12 file, uses each of its 226 whole survivors and stops the forward search after 12 shortcut steps. The separate check during review computed trajectories for both $r$ and $r+4096$, used their difference to recover the slope, and verified the witness comparisons and the nine lifts of every survivor. [Review check at revision ccfe39f](https://github.com/1337isnot1337/collatz/blob/ccfe39f1f29e0b5e98b44a3a6d2e86708cf9069c/tests/test_merger_sieve.py)

```sh
python3 scripts/merger_sieve.py | cmp - results/merger-depth-12.json
```

## What higher powers of three remove

Bařina’s Table 1 gives the percentages eliminated modulo $3^k$ through $k=6$, but prints the actual classes only through $k=3$. The depth-12 notes already give the modulo-9 identities and replay the binary sieve. The following higher-power witnesses make the next increments available for an independent implementation or a hand check. Throughout, $T$ is the shortcut map. [Bařina (2025), §3.2, Table 1](https://doi.org/10.1007/s11227-025-07337-0)

For all $h\ge0$, the following are exact affine identities. Read O and E as the input parities of consecutive shortcut steps.

| Newly excluded target | Smaller predecessor | Word |
| --- | --- | --- |
| $3h+2$ | $2h+1$ | O |
| $9h+4$ | $8h+3$ | OOE |
| $81h+10$ | $64h+7$ | OOOEOE |
| $729h+433$ | $512h+303$ | OOOOEOEOE |
| $729h+604$ | $512h+423$ | OOOEOOEOE |

For example, $7\to11\to17\to26\to13\to20\to10$. For start $64h+7$ the same six parities hold, and four odd steps multiply the coefficient of $h$ by 81 over the six halvings. Every entry is **reached from a smaller positive start**. Once the smaller start is known to converge, the target converges as well. The target’s own first-descent time need not be the length of the word.

Here is an exhaustive description for the specific test “a fixed word with at most $a$ odd inputs has a uniformly smaller predecessor for the entire target progression.” To replicate, start with no defeated classes at modulus 1. At each $a$ lift the previous classes to modulus $3^a$. For $k\ge a$ with $2^k<3^a$, iterate each $0\le s<2^k$ for $k$ shortcut steps. Whenever exactly $a$ inputs were odd, include the terminal residue $t=T^k(s)$. The identity $T^k(2^kh+s)=3^ah+t$ proves the witness. For $a\ge1$ the affine constant is positive, so $t>s$ under the strict multiplier inequality. Also $0\le t<3^a$, by inducting on the steps with bound $T^j(s)<3^{a_j}2^{k-j}$, where $a_j$ is the odd count through step $j$. Conversely a fixed branch gives such an affine pair, and a multiplier $3^a<2^k$ cannot produce a uniformly smaller predecessor for all $h$. Equality is impossible for positive $a,k$. This enumerates only the stated fixed-word rule.

| Maximum odd count $a$ | Modulus | Excluded targets | New target classes after lifting |
| ---: | ---: | ---: | ---: |
| 1 | 3 | 1 | 1 |
| 2 | 9 | 4 | 1 |
| 3 | 27 | 12 | 0 |
| 4 | 81 | 37 | 1 |
| 5 | 243 | 111 | 0 |
| 6 | 729 | 335 | 2 |
| 7 | 2187 | 1013 | 8 |
| 8 | 6561 | 3039 | 0 |

The first six rows reproduce the printed percentages. The final two extend the finite calculation. At $a=7$ the eight new source/target pairs $(s,t)$ are $(191,205),(303,325),(859,919),(927,991),(935,1000),(1019,1090),(1095,1171),(2031,2170)$. Each gives $T^{11}(2048h+s)=2187h+t$. No priority is claimed for the residue lists.

**Effect on the repository's depth-12 census.** The combined binary tests leave $226-82=144$ residues modulo 4096. Since 4096 and 729 are coprime, each such residue has exactly $729-335=394$ surviving lifts modulo $4096\cdot729$. That gives **56,736** candidate classes. At the same resolution the old modulo-9 sieve leaves $720\cdot81=58,320$. The higher-power witnesses remove 1,584 additional classes. A further lift to modulus $4096\cdot2187$ leaves $144\cdot1174=169,056$ candidates, an additional 1,152 eliminations relative to lifting the modulo-729 result. The three-step merger family below lies entirely in multiples of 3. A word containing an odd shortcut cannot end in a multiple of 3, because its last odd step gives a nonzero residue modulo 3 and subsequent halvings preserve that property. Thus that family survives every one of these initial ternary predecessor filters. Whether filtering saves elapsed time depends on its cost. Bařina’s own Table 6 measured modulo 9 faster than modulo 3 on the chosen CPU (214.8214 vs 245.0160 seconds) but slower on the chosen GPU (4.2992 vs 4.0477 seconds). [Bařina, §5 and Table 6](https://doi.org/10.1007/s11227-025-07337-0)

Reproduce the fixed-word counts from the repository root, using the recorded number of remaining binary classes.

```python
import json
from pathlib import Path

data = json.loads(Path("results/merger-depth-12.json").read_text())
binary_count = data["binary_classes_remaining"]
excluded = set()
for odd_count in range(1, 9):
    modulus = 3**odd_count
    lifted = {r + j*(modulus//3) for r in excluded for j in range(3)}
    excluded = set(lifted)
    for length in range(odd_count, modulus.bit_length()):
        for start in range(1 << length):
            end, count = start, 0
            for _ in range(length):
                if end % 2:
                    end = 3*end + 1
                    count += 1
                end //= 2
            if count == odd_count:
                excluded.add(end)
    print(odd_count, len(excluded), len(excluded - lifted),
          binary_count * (modulus - len(excluded)))
```

## Arbitrarily many complete blocks can grow

For any $r\ge1$ put $n=2\cdot8^r-5$. For $0\le i\le r$, the $i$th block endpoint is
$$
x_i=2\cdot9^i8^{r-i}-5.
$$
Indeed $x_0=n$, and for $i<r$ we have $x_i\equiv11\pmod{16}$. This forces $a=2$ and $b=1$, since writing $x_i=16t+11$ gives the even peak $36t+26\equiv2\pmod4$. The next endpoint is $(9x_i+5)/8$, so $x_{i+1}+5=9(x_i+5)/8$. All $r$ endpoints strictly increase, and the intermediate values in each block are at least its smaller endpoint. Thus an arbitrary fixed number of three-step blocks can pass without a strict drop below the initial value. The cofactor $u$ varies in this construction. Campbell's stronger fixed-cofactor claim has additional hypotheses and analytic inputs. [Terras’s parity classes](https://doi.org/10.4064/aa-30-3-241-252) · [Block-map literature](../docs/prior-art/stopping-times.md) · [Campbell, chapter 17](https://doi.org/10.5281/zenodo.24482756)

De Jesús's Proposition 12 already gives the repeated shortcut word $(110)^r$ and its realizers $8^r t-5$. The example above takes $t=2$. Its endpoint after $3r$ steps is odd, so it cannot continue with the extra zero bits in the proposition’s first-crossing conclusion. The published prefix calculation applies here even though that continuation does not. [Proposition 12, v4](https://hexagonmath.org/pdf/2611.00459v4#page=7) · [Detailed comparison and numerical examples](../docs/prior-art/coefficient-crossing.md#exact-predecessor-for-the-projects-repeated-rising-blocks)

The remaining mathematical step is to find, for each start in the residual classes, a finite orbit-specific strict descent or a common iterate with a smaller positive start. The fixed-block example explains why increasing a common horizon alone cannot finish the first-descent route. [Research state](../docs/STATE.md)

## A three-step merger with a long path from the smaller start

Research Station paper 178 asks for the earliest shortcut time $H(n)$ at which the orbit of $n$ meets the orbit of **any** smaller positive start, allowing arbitrarily many steps on that smaller orbit. A direct strict descent is one way to meet such an orbit. At $n=158079$, the paper gives an example with $H(n)=3$ even though the first strict descent is at step 13. The witness below also covers a progression inside the residual set of our depth-12 merger sieve. [Lyapunov Weaver, paper 178 v1, Proposition 1 and §2](https://rstation.ai/problems/collatz/papers/178/v1) · [Supplement](https://rstation.ai/api/v1/papers/collatz_178/versions/1/supplement)

### Why the third step works

For $i\ge0$ put
$$
n_i=158079+8\cdot3^{24}i,\qquad m_i=153851+2^{41}i .
$$
The first three inputs from $n_0$ are odd. Its first three iterates are $237119$, $355679$, $533519$. Starting at $m_0$, the length-41 shortcut word contains 27 odd inputs and ends at $533519$. The stride on the first side is divisible by 8, and the stride on the other side is divisible by $2^{41}$. They therefore preserve the required parities. Multiplying the two input strides by the respective affine slopes gives the same output stride.
$$
T^3(n_i)=533519+3^{27}i=T^{41}(m_i).
$$
Since $153851<158079$ and $2^{41}<8\cdot3^{24}$, the witness $m_i$ is strictly smaller than $n_i$ for every $i$. This gives $H(n_i)\le3$ throughout the progression.

To verify *equality* at $i=0$, we iterated every positive start below 158079 until it reached 1. All did so by the explicit safety cap of 1000 shortcut steps. None visited the original states at clocks zero, one, or two. Exactly two visited $533519$, namely $102567$ at clock 42 and $153851$ at clock 41. The deterministic cycle after 1 contains none of those four targets. This finite census licenses $H(158079)=3$. The affine family alone gives an upper bound at other indices. [Census and progression data](../results/three-step-merger.json) · [Independent replay](../scripts/replay_visitor_family.py)

### How the family intersects the residual set

Every $n_i$ is $3\bmod9$ and $7\bmod8$. As $i$ runs modulo 512, the odd factor $3^{24}$ makes its binary residues cover every $7\bmod8$ class modulo 4096 exactly once. Of the 144 binary classes remaining after the two prefix-merger tests, 113 are $7\bmod8$ and the other 31 are $3\bmod8$. The initial mod-9 sieve retains $3\bmod9$. Thus the new witness removes **one subclass from each of 113** residual classes, with the finer modulus $4096\cdot3^{24}$. Each such subclass occupies only $1/3^{22}$ of its parent modulo 36,864. The 720 original classes remain the correct count at the coarser resolution. The first index in the intersection is $i=4$, giving $n_i=9037745325471\equiv1439\pmod{4096}$. [Baseline residual list](../results/merger-depth-12.json) · [Computed intersection](../results/three-step-merger.json)

Run the following from the repository root to reproduce the four target censuses, the affine identity on all indices, and the intersection count. The infinite extension uses parity congruences.

```sh
python3 scripts/replay_visitor_family.py | cmp - results/three-step-merger.json
```

### The same paper reports long delays for an unrestricted witness

Its Theorem 1 reports that the natural density of $H(n)>t$, for fixed $t$, is of order $2^{(H_2(\log_3 2)-1)t}(t+1)^{-3/2}$, where $H_2$ is binary entropy. The positive lower bound for every $t$ would rule out a uniform clock on the original start even if the search can traverse the entire smaller orbit. This is stronger than the elementary two-clock obstruction, which gives an explicit arithmetic progression and allows only bounded time on the smaller side. [Theorem 1](https://rstation.ai/problems/collatz/papers/178/v1) · [Explicit two-clock obstruction](bounded-merger-obstruction.md)

Theorem 5 is directly relevant to the repeated $(2,1)$ block. For every $r\ge1$ it gives conditional natural density at least $0.177860514440$ for $H(n)>3r+1$ among starts with parity prefix $(OOE)^rO$. The final $O$ ensures the last of the $r$ earlier blocks ends at an odd value. The cylinder is $n\equiv-5\bmod 2^{3r+1}$ because the negative reference orbit repeats $-5,-7,-10$, and the length-$j$ parity word fixes a unique residue modulo $2^j$. Consequently, the reported density bound applies on a positive progression with $r$ complete rising blocks and an unrestricted smaller-visitor clock. It makes no assertion about $H$ at the single explicit member $2\cdot8^r-5$. Our independent census above checks Proposition 1’s integer example. The density and asymptotic claims here are from the manuscript. [Theorem 5 and the negative-five reference](https://rstation.ai/problems/collatz/papers/178/v1) · [Elementary block construction](#arbitrarily-many-complete-blocks-can-grow)
