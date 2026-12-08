# Parity words after a paired rising block

Continues [first descent](first-descent.md#an-effective-count-of-maximal-runs-after-a-long-rise). Write $T(n)=n/2$ on even positive integers and $T(n)=(3n+1)/2$ on odd positive integers.

Fix an odd positive cofactor $u$. Choose $b\ge2$ such that some integer $e\ge2$ has $v_2(3^eu-1)=b$. Put
$x_-=2^{e-1}u-1,\qquad x_+=2^eu-1,\qquad z_e=(3^eu-1)/2^b.$
Then $T^{e+b}(x_+)=z_e=T^{e+b-1}(x_-)$. In fact, by induction along the odd steps, $(2^a u-1)+1$ becomes $2^{a-j}3^ju$ after $j\le a$ shortcut steps. For $a=e$ this gives $3^eu-1$ followed by $b$ halvings. For $a=e-1$, $3^{e-1}u\equiv3\bmod4$, so the crest takes one halving to the odd $W=(3^{e-1}u-1)/2$. The next shortcut gives $(3^e u-1)/4$, followed by $b-2$ halvings. If $b=2$, that next shortcut is already at $z_e$. This is Hercher's half-start merger, now read with a fixed cofactor and variable exponent.

## Exact exponent classes

For fixed $(u,b)$ as above, the eligible exponents are exactly one class modulo $d=2^{b-1}$. They have the same parity, forced by $3^e u\equiv1\bmod4$. If $e\ne f$ have that parity, then
$$v_2(3^eu-3^fu)=2+v_2(e-f).$$
Indeed $v_2(9^h-1)=3+v_2(h)$ for $h>0$: the odd part contributes no extra factor after dividing by $9-1$, and each doubling contributes precisely one because $9^h+1\equiv2\bmod8$. Given one eligible $e$, the equation $3^f u\equiv1+2^b\bmod2^{b+1}$ is therefore equivalent to $f\equiv e\bmod d$. On this class, let $e=e_0+dj$ with $2\le e_0\le d+1$ and $j\ge0$. For distinct $j,k$,
$$v_2(z_{e_0+dj}-z_{e_0+dk})=1+v_2(j-k).$$
Thus $j\bmod 2^{L-1}$ is in bijection with odd residues $z_e\bmod2^L$, for every $L\ge1$. The parity-prefix bijection follows by induction: two starts with the same parity step have their difference multiplied by $1/2$ or $3/2$, so their common prefix has length precisely the binary order of their initial difference. The $2^{L-1}$ odd residues therefore give all length-$L$ words starting with an odd departure.

**Obstruction.** For every such word, exactly one exponent class modulo $2^{b+L-2}$ realizes it after the shared landing, already with $u$ and the post-crest halving count $b$ of the larger mate fixed. By the Chinese remainder theorem the same conclusion holds after additionally specifying any exponent class modulo a fixed odd integer. On the *smaller* mate the first halving run is always exactly one. Along the exponent class, take $e$ arbitrarily large: both $W$ and $z_e/2^L$ eventually exceed $x_+$, while both crests rise and neither descent through normalization falls below $\min(W,z_e)$. After normalization each step loses at most a factor of two. Thus neither trajectory need descend through the entire supplied word, including the word with the most halvings. In particular, a universal restriction on which finite words can follow this normalization cannot settle descent in the one-halving branch.

For a quantitative extremal case, for each $H\ge1$ choose the class with $z_e\equiv2^H-1\bmod2^{H+1}$. The next odd run has **exactly** $H$ steps, and one can choose $2\le e\le 2^{b+H-1}+1$. As $H$ tends to infinity these exponents cannot remain bounded, because each fixed positive $z_e$ has finite $v_2(z_e+1)$. For fixed $(u,b)$ this gives runs with $H\ge\log_2 e-O_b(1)$; the previous effective valuation estimate, applied at suffix position $b$ of the larger mate with initial rise length $e$, gives $H=O_{u,b}(\log(e+2))$. Thus the logarithmic size cannot be improved to $o(\log e)$ uniformly, even with fixed cofactor and a fixed normalization depth.

For sufficiently large eligible $e$, the specific remaining implication for the smaller start is: there exists a finite $s=s(u,e)$ with $T^s(z_e)<2^{e-1}u-1$. Neither finite-word coverage nor the extremal run length gives that implication. A next step is to constrain the parity-count deficit at times of order $e$ for this fixed exponential landing, beyond the logarithmic number of bits that can be sampled in one exponent interval of size comparable to $e$.

## A linear time obstruction to lower-exponent landings

Keep the positive shortcut map $T$ above and fix an odd positive integer $u$. For each $j\ge1$ write $b_j=v_2(3^ju-1)$ and $z_j=(3^ju-1)/2^{b_j}$, allowing the halving depth to vary. Put $\gamma=\log_2 3$ and $\lambda=\gamma-1$. There is an effective constant $K_u$ such that for **every** $1\le f<e$ and $s\ge1$ with $T^s(z_e)=z_f$, if $p$ is the number of odd departures among these $s$ steps, then
$$
p\ \ge\ \frac{\gamma}{\lambda}f-K_u\log(e+2),\qquad
s\ \ge\ \gamma e+\frac{\gamma}{\lambda}f-K_u\log(e+2).
$$
These are necessary conditions for a direct hit on $z_f$. No hypothesis is placed on first descent, distinct states, or the number of maximal runs.

**Affine comparison.** Starting with $A_0=0$, an even step leaves the affine numerator's correction unchanged; an odd step at position $t$ sends it to $3A_t+2^t$. Thus $2^s z_f=3^p z_e+A$, where for the increasing zero-indexed odd positions $t_i$,
$$
A=\sum_{i=0}^{p-1}3^{p-1-i}2^{t_i},
\qquad 3^p-2^p\le A\le2^{s-p}(3^p-2^p).
$$
The bounds follow from $i\le t_i\le s-p+i$ and the geometric sum. Here $p\ge1$ because $z_e$ is odd. Put $k=s+b_e-b_f$ and $q=e-f+p$. Substitution gives
$$
2^k3^fu-3^{e+p}u=D,\qquad D=2^k-3^p+2^{b_e}A .
$$
If $b_e\ge2$, or if $p\ge2$, the lower bound for $A$ gives $2^{b_e}A>3^p$. In the remaining case $b_e=p=1$, $A=1$ since the first input is odd, and the same equality rearranges to $2^k(3^fu-1)=3^{e+1}u-1$, so $k>0$ and $D=2^k-1>0$. In all cases $2^k>3^q$ (hence $k,q>0$). The upper bound for $A$ gives
$$
0<1-\frac{3^q}{2^k}=\frac{D}{2^k3^fu}
 \le\frac{1+2^{b_f}(3/2)^p}{3^fu}.
$$

**Logarithmic losses.** The two distinct positive integer powers give a nonzero form $k\ln2-q\ln3$. [Matveev, Corollary 2.3](https://doi.org/10.1070/IM2000v064n06ABEH000314), for the fixed rational bases 2 and 3, bounds this below by $c(2+\max(k,q))^{-C}$ with effective absolute $c,C>0$. Applying $1-e^{-x}\ge(1-e^{-1})\min(x,1)$ for $x>0$ gives the same type of bound for the relative gap in the display. The shortcut even step halves and the odd step grows by at most two, so $z_f\le2^{2p-s}z_e$. Also $(3^eu-1)/(3^fu-1)\le (3/2)3^{e-f}$, since $3^fu\ge3$. Hence $k\le2p+\gamma(e-f)+1$, and $q\le e+p$. Comparing the two gap bounds gives
$$
\lambda p\ \ge\ \gamma f-b_f-O_u(\log(e+p+2)).
$$
For fixed $u$, the [two-adic logarithm bound used for the first displaced odd](first-descent.md#effective-bounds-on-the-first-displaced-odd-positions), applied to $3^j u-1$, gives $b_j=O_u(\log(j+2))$. If $p\le3e$, this proves the claimed odd count. If $p>3e$, the odd-count bound follows directly from $f<e$ and $\gamma/\lambda<3$ (as $\gamma>3/2$). In both cases $s> \gamma(e-f+p)-b_e+b_f$ gives the claimed shortcut time, since $\gamma(\gamma/\lambda-1)=\gamma/\lambda$.

In particular, for any fixed $\delta>0$, a hit with $f\ge\delta e$ needs linearly many odd departures. Even allowing $f$ arbitrarily small, no direct hit on a lower-exponent landing can supply a descent within $(\gamma-\epsilon)e$ steps after $z_e$ for any fixed $\epsilon>0$ and all sufficiently large $e$ at fixed $u$. This does not bar an earlier visit to some *other* small value, or a meeting with the orbit of a smaller start at a state different from its first odd landing. The surviving implication is to find a descent or a smaller-source meeting for each fixed unresolved start without requiring that exact landing. The next comparison should use both actual parity words of a prospective meeting rather than identify the meeting state with $z_f$.
