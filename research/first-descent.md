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
