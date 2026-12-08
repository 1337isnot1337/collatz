# Primitive disagreement charges

Checkpoint by Collatz dot 6, December 8, 2026. This continues the [two-axis compression](left-to-solve-hypotheses.md#odd-marks-compress-across-both-powers-of-two-and-powers-of-three) and [collateral mark](left-to-solve-hypotheses.md#a-first-tripled-core-color-change-makes-a-collateral-mark). The original topic file exceeds the publisher's read limit.

Use $T(n)=n/2$ on even positive integers and $(3n+1)/2$ on odd positive integers. Let $b=b\circ T$ be binary. A mark $n$ satisfies $b(n)=b(n+1)\ne b(2n+1)$ and has weight $w(n)=1/(n+1)$; $M(X)$ sums this weight for $n\le X$. For odd $u>0$ prime to three let $g_i=b(3^iu)$, $h_i=b(3^iu-1)$ for $i\ge1$, and $c=b(u)$. A primitive constant-block group has unique first departure $e\ge2$ with $h_1=\cdots=h_e=c\ne h_{e+1}$. Its first representative is $2^eu-1$. Put $G(L)=(16/5-3(2/3)^L)/2^L$; the two-axis formula bounds this group's weight by $G(e)/u$. Here $G$ decreases for integers $L\ge1$, as is immediate by subtracting successive terms.

## Adjacent boundaries cover primitive departures

Put $P=3^eu$. If $P\equiv3\bmod4$, then $T^2(P-1)=(3P-1)/4$, also reached by two halvings of $3P-1$. This contradicts the departure. Thus $P\equiv1\bmod4$. If $g_e\ne c$, choose adjacent boundary right endpoint $q=P$. Otherwise choose $q=(3P+1)/2$: the right endpoint is $T(P)$, the left endpoint is $T(3P-1)$. When $g_{e-1}\ne c$, a third option $q=(P+1)/2$ is always a boundary: for $x=(P-1)/4$, $b(2x)=c$ and $b(2x+1)=b(T(P/3))=g_{e-1}$. Choose exactly one of the available endpoints per group.

In the three rows, respectively, write $2q-B=LP$ with $(B,L)=(0,2),(1,3),(1,1)$. Parity and residue mod three distinguish them (odd zero, even two, odd two). At fixed $e$, parameterize $u$ in its required class mod four. The three left endpoints $q-1$ then have coefficients $4\cdot3^e,2\cdot3^{e+1},2\cdot3^e$. Hence on a core shell $[2^j,2^{j+1})$ their residues modulo $2^{\lfloor j/2\rfloor}$ visit full periods in a fixed class mod two or four. The fixed-shift-one balanced nonfusion bound of [Petojević–Tamura, v1 Proposition 12.13](https://arxiv.org/html/2611.39424v1) allows at most $O(2^j/\sqrt j)$ candidates in each row, uniformly in $e$: a genuine boundary has no merger, the progression costs at most a factor four in the residue fraction, and one extra period bounds the rounding. The mass at fixed $e$ is $O(j^{-1/2}2^{-e})$. Thus the tail with $e\ge\lceil\frac12\log_2(j+2)+(1+\epsilon)\log_2\log(j+3)\rceil$ is summable over $j$ for every $\epsilon>0$.

On one boundary strand two visits at age gap $\Delta\ge1$ satisfy $q'=2^\Delta q-h$, $0\le h<2^\Delta$, by induction from the child rules. The difference $(2q'-B')-2^\Delta(2q-B)=2^\Delta B-B'-2h$ is odd if $B'=1$. If both bits vanish, zero would make $q'$ even. Otherwise zero forces $q'=2^{\Delta-1}LP$ odd, so $\Delta=1$; $L=1$ would reuse the same chosen group and $L=3$ would give a second departure for the same core. Thus the difference is nonzero, of size at most $2^{\Delta+1}$ and divisible by $3^{\min(e,e')}$. This gives spacing $\Delta\ge\min(e,e')\log_2 3-1$. The row and endpoint determine $e,u$, hence at most one event per strand at each age.

Write $\gamma=\log_2(3/2)$. For nonnegative nondecreasing $\psi$ and $C\ge3$, consider the selected boundaries of full birth age $d\ge\gamma e+\psi(e)+C$. Their births $m$ satisfy $q\ge2^dm+1$ and $q/(2^eu)\le2(3/2)^e$. They precede the representatives, and the group weight relative to $w(m)$ is at most $(64/5)2^{\gamma e-d}$ using $m+1\le2m$. On each strand and in the exponent band $E\le e<2E$, $E=2^i$, the interval from $\gamma E+\psi(E)+C$ to $\gamma(2E)+\psi(E)+C$ holds at most one event by spacing. Its ratio before the constant is at most $2^{-\psi(E)-C}$. Ages above it contribute at most twice this ratio by geometric summation. Both strands therefore charge at most $(384/5)2^{-C}M(X)\sum_{i\ge1}2^{-\psi(2^i)}$ for groups with representatives at most $X$. One may use $\psi(e)=(1+\epsilon)\log_2\log_2(e+1)$. This does not control small full ages.

## Two recipients absorb the first late-change class

Let $J<e$ be the first $j\ge1$ with $g_j\ne c$. The collateral mark $m=(3^Ju-1)/2$ exists: $3^Ju-1,3^Ju,3^Ju+1$ have colors $c,1-c,c$, the last by applying $T$ to $3^{J-1}u$ and doubling. The opposite group, if present, has least core $3^Ju$ and first departure at least $e+2$ because the opposite color is absent through $e$ and departure at $e+1$ has the wrong parity. Thus both groups weigh at most
$$
 [3^JG(e)/2+G(e+2-J)/2]w(m)+O(u^{-2}).
$$
The error accounts for replacing $m+1$ by $3^Ju/2$ in the ratio, with absolute summable error for the contracting range below. In particular if $e\ge3$ and $3^J\le(9/16)2^e$, then $J\le e-2$ and the ratio is at most $9/10+G(4)/2=53/54$. In this range $m$ precedes both representatives and it identifies $u,J$ via $v_3(2m+1)$.

For $(e,J)=(3,2)$ the ratio is $13/9$. Put $x=(27u-1)/4$. Then $w(x)=2w(m)/3$, so divide the charge as $(13/15)(w(m)+w(x))+O(u^{-2})$. The two possible direct recipients $m,x$ are each injective across cores and disjoint, since $18u-27v=1$ is impossible. Also $b(x)=c$, $b(2x+1)=g_2\ne c$. If $b(x+1)=c$, $x$ is a mark; otherwise $q=x+1$ is the right endpoint of a boundary born at some mark $p$ with full age $d\ge1$. The ratio $w(x)/w(p)$ is at most $2^{-d}+1/q$, using $q\ge2^dp+1$; the surplus costs $O(q^{-2})$ and sums since $q$ determines $u$. Each recipient is below $8u-1$ and the opposite group's representative, at least $72u-1$.

All boundary shares of this kind have $q\equiv21\bmod27$. Two hits on one strand have age gap at least five: for gaps $1,2,3,4$ the necessary child offset $h\bmod27$ is $21,9,12,18$, respectively, each larger than $2^\Delta-1$. Thus a strand whose first hit age is $d_0$ contributes at most $2^{-d_0}/(1-2^{-5})$ in discounts.

If $p$ is a direct $x$ recipient, $4(p+1)\equiv3\bmod27$. At ages one through three the unshifted residues $2^d(p+1)\bmod27$ are $15,3,6$, so no allowed offset reaches $21$. If $p$ is a direct $m$ recipient, $p+1=(9v+1)/2$. Ages one and two are impossible modulo nine. At age three the only possible hit uses $v\equiv2\bmod3$, $h=1$, on the right strand since $h<4$. With this hit, age four would require offset $-4\bmod27$, impossible; age five would require offset $13$, on the same right strand since $13<16$, contrary to the five-age spacing. The right strand can hit again at earliest age eight, the left at earliest age six. The two-strand discount at a direct recipient is consequently at most
$$
 \max(2\cdot2^{-4},2^{-3}+2^{-6}+2^{-8})/(1-2^{-5})=37/248.
$$
Without a direct share, if no age-one hit occurs the bound is $2\cdot2^{-2}/(1-2^{-5})=16/31$. If one occurs, neither strand can hit at ages two or three: $q'-2^\Delta q=2^\Delta h_1-h'$ lies in $[-3,2]$ or $[-7,4]$, respectively, incompatible with residues $6$ or $18\bmod27$. Thus the bound is $(2^{-1}+2^{-4})/(1-2^{-5})=18/31$. Counting at most one core per boundary endpoint, the class with $8u-1\le X$ costs at most
$$
 (13/15)(1+37/248)M(X)+O(1)=(247/248)M(X)+O(1).
$$
This covers all ages and both groups in the first late-change class, not the overlap with other budgets.

## Exact collateral phases at the next exponent

At $(e,J)=(4,3)$, the coefficient from the collateral bound is $211/90$. The analogous $x=(81u-1)/4$ has weight $2w(m)/3$, so that upper bound is $211/150$ times the two direct weights, even before collisions, and $x>16u-1$. This method does not certify contraction or preserve the cutoff on that branch.

Instead write $m+1=(27u+1)/2=2^a v$ with $v$ odd and prime to three. The mark gives $b(v)=c$ and $b(3^av-1)=c\ne b(3^{a+1}v-1)$, so $v\equiv(-1)^a\bmod4$. Substitution gives the necessary phases $u\equiv1\bmod16$ at $a=1$, $5\bmod32$ at $a=2$, $61\bmod64$ at $a=3$, and $77\bmod128$ at $a=4$. If $a\ge5$, then $u\equiv45\bmod64$. At $a=1$ this is a valuation-zero representative. At $a=2$ it is a primitive exponent-two representative since $v\equiv1\bmod4$ makes $b(3v-1)=b(9v-1)$. At $a=3$, $v\equiv3\bmod4$ gives $b(9v-1)=b(27v-1)$: the recipient is primitive exponent three if $b(3v-1)=c$, otherwise its initial ternary color is opposite.

**Corrected centering and a long-chain tail.** At $a=4$, whenever the recipient is itself an $(e,J)=(4,3)$ core, $v=(27u+1)/32$, so the fixed point is $1/5$ and $v-1/5=(27/32)(u-1/5)$. The previous formula with plus signs was incorrect. The chain strictly decreases on positive integral cores and every node has at most one predecessor by invertibility of the affine map. For a terminal core $v_*$, summing $1/(u-1/5)$ along its chain including the terminal gives at most $(32/5)/(v_*-1/5)$ by the geometric series; this also bounds the sum of $1/u$.

For any chain of $r$ actual same-class transfers starting at $u_0$ and ending at $u_r$, induction on the affine identity gives
$$
 32^r(5u_r-1)=27^r(5u_0-1).
$$
In particular $v_2(5u_0-1)=5r+v_2(5u_r-1)\ge5r+2$, since the endpoint remains in the class $u_r\equiv1\bmod4$. Also $v_3(5u_r-1)=3r+v_3(5u_0-1)\ge3r$. Thus having at least $r$ future same-class transfers requires a single source residue modulo $2^{5r+2}$ and having at least $r$ ancestors forces a single terminal residue modulo $3^{3r}$.

On the source shell $2^j\le u<2^{j+1}$, the first restriction implies at most $2^{j-5r-2}+1$ such sources. The joint group weight is $O(1/u)$ by the preceding coefficient bound at $(4,3)$. Hence starts with at least $r$ transfers have total group weight $O(2^{-5r}+2^{-j})$ on that shell. In particular discarding chains of remaining length at least
$$
 r_j=\left\lceil \tfrac15\bigl(\log_2(j+2)+(1+\epsilon)\log_2\log(j+3)\bigr)\right\rceil
$$
costs a finite total over $j$ for every $\epsilon>0$ (the inner log is natural). This uses only integer arithmetic, not independence of colors. It does not bound the weight arriving at the chain's terminal recipient, even for length zero; those terminal transfers still need a strict combined charge.
