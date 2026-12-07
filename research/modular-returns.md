# How often does a shortcut orbit return modulo a power of two?

Let $T(n)$ be $n/2$ for even $n$ and $(3n+1)/2$ for odd $n$. Fix a time $p\ge1$ and a binary precision $k\ge1$. Exactly $2^p$ classes modulo $2^{p+k}$ satisfy $T^p(n)\equiv n\pmod{2^k}$, one for every chronological input-parity word of length $p$. Thus the starts returning at this specified time have natural density $2^{-k}$. They may also have returned earlier. This count follows from Terras's affine formula and parity bijection. Laarhoven and de Weger's Theorem 2.1 gives an equivalent description using overlapping binary windows in the De Bruijn graph. [Terras, Theorems 1.1–1.2](https://doi.org/10.4064/aa-30-3-241-252) · [Laarhoven and de Weger, Theorem 2.1](https://doi.org/10.1016/j.indag.2013.03.003)

## One returning class per word

For a word $w$ with $s$ odd inputs, write $T^p(n)=(3^sn+B_w)/2^p$ on its unique class modulo $2^p$. A return at time $p$ forces

$$
(2^p-3^s)n\equiv B_w\pmod{2^{p+k}}.
$$

The coefficient is odd, so this congruence has exactly one solution class. Reducing modulo $2^p$ gives $3^sn+B_w\equiv0$. This congruence also has a unique class, and every actual realization of $w$ belongs to it. Thus the solution at precision $p+k$ really follows $w$ and returns. The $2^p$ words are disjoint. Equivalently, in parity coordinates a return identifies positions $i$ and $p+i$ for $0\le i<k$. A length-$(p+k)$ string with those identifications is determined by its first $p$ bits, even when the windows overlap. [Affine iterate and finite parity words](https://matwbn.icm.edu.pl/ksiazki/aa/aa30/aa3034.pdf) · [Modular graph isomorphism](https://arxiv.org/abs/1209.3495)

Taking all precisions for a fixed word gives the rational point $B_w/(2^p-3^s)$ in the 2-adic integers. Actual positive-integer closure requires this number to be a positive integer. For $p=k=3$, direct iteration of all 64 residues gives $0,13,26,52,54,57,59,63$ as returning starts. The zero class also contains positive starts. [Lagarias, Theorem 2.1](https://doi.org/10.4064/aa-56-1-33-53) · [Computed classes by word](../results/modular-returns.json)

## A positive start can follow the same circuit for arbitrarily many laps

Kraft and Monks give the rational cycle $1/5\to4/5\to2/5\to1/5$. In the graph modulo 8 it reads $5\to4\to2\to5$, since division by 5 is multiplication by its inverse modulo 8. The positive integer start 13 makes one complete lap, $13\to20\to10\to5$. Its next value is 8, which leaves the circuit. On the word $100$ the three-step return is $F(n)=(3n+1)/8$, so $F(n)-1/5=(3/8)(n-1/5)$. [Kraft and Monks, Example 8](https://monks.scranton.edu/files/pubs/KraftMonks.pdf#page=4) · [Parity words and rational cycles](https://arxiv.org/abs/1209.3495)

For any $h\ge1$, the positive starts making at least $h$ such laps from the vertex 5 are **exactly** those with $5n\equiv1\pmod{2^{3h+3}}$. Sufficiency follows by following the rational cycle from the same initial residue: each shortcut step loses at most one bit of agreement, leaving at least three bits after $3h$ steps. Conversely the residue circuit fixes the word $(100)^h$. The last vertex requires $5F^h(n)-1$ to be divisible by 8. The identity $5F^h(n)-1=3^h(5n-1)/8^h$ yields the necessary congruence. Each finite set contains infinitely many positive integers. Its intersection over $h$ contains none, since $5n-1$ would have to vanish. This distinguishes a circuit present at every finite resolution from a periodic positive trajectory.

Monks, Monks, Monks and Monks also study a different graph map between successive resolutions. Their folding map takes adjacent exclusive-or differences of a chronological parity window. At precision two the residues $0,1,2,3$ have windows $00,10,01,11$. The loop at 0 modulo 2 has inverse image consisting of loops at 0 and 3 modulo 4. The loop at 1 has inverse image the two-cycle $1\to2\to1$. For a target word of least period $p$, choosing the first input bit determines the rest from the adjacent differences. After one lap that bit is toggled precisely when the target word has odd weight. An even weight gives two complementary periodic word lifts of period $p$, and an odd weight gives one periodic orbit of period $2p$. These are folds of parity windows. The congruences in the preceding paragraphs use ordinary reduction of the integer residues. [Monks et al., §7.2, Lemmas 7.4–7.5](https://arxiv.org/pdf/1204.3904v2#page=32)

The replay enumerates every representative for $1\le p,k\le7$, counts by chronological word, and checks the least positive representatives for one through eight specified laps. Run it from the repository root. [Replay](../scripts/replay_modular_returns.py) · [Output](../results/modular-returns.json)

~~~sh
python3 scripts/replay_modular_returns.py | cmp - results/modular-returns.json
~~~
