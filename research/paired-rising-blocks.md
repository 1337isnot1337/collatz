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
