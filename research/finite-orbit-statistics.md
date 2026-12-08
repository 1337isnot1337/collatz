# Quantitative statistics on one positive shortcut orbit

This continues the [entropy height bound](first-descent.md#entropy-loss-in-a-narrow-height-interval-on-one-orbit) and the [fixed-modulus residue law](first-descent.md#joint-mantissa-and-residue-law-at-the-entropy-exponent), using a growing observation clock rather than a density statement over starts.

## A growing modulus at the entropy height floor

Let $T$ on positive integers send even $x$ to $x/2$ and odd $x$ to $(3x+1)/2$. Take one actual distinct-state segment $x_t=T^t(x_0)$ long enough to include times $0,\ldots,N+L-1$, where $M_N=\max_{t<N}x_t$ and $L=\lceil\log_2(M_N+1)\rceil$. Let $\theta=\log_3 2$, $h=H_2(\theta)$ (binary entropy), and $Q_L$ be the empirical distribution of the length-$L$ departure words from times $0,\dots,N-1$. Write $P_L$ for the independent Bernoulli$(\theta)$ law on these words, and $D_L=D(Q_L\|P_L)$ with natural logs. For every integer $m\ge2$ prime to six, put
$$
 \mathcal R_{N,m}=\frac1N\sum_{t=0}^{N-1}\delta_{x_t\bmod m}.
$$
There is an absolute constant $C$ such that
$$
 \|\mathcal R_{N,m}-U_m\|_{\rm TV}\le
 C\left(\frac LN+\sqrt{\frac{\log(2m)\,[D_L+\log(2m)]}{L}}\right),
$$
where $U_m$ is uniform modulo $m$. The constant does not depend on the chosen start or the modulus. Also
$$
 D_L=hL\log 2-\log N+O(L^2/N).
$$
In particular, along any such sequence with $M_N\le C_0 N^{1/h}(\log(2N))^A$ for fixed $A,C_0$, the residue law is asymptotically uniform for every varying modulus $m_N$ prime to six with $\log m_N=o(\sqrt{\log N})$.

**Deterministic entropy budget.** Distinct starts below $2^L$ give distinct $L$-words by the finite parity bijection, so $Q_L$ has entropy $\log N$. For each $0\le r<L$, the sum of centered parity bits at times $r,\ldots,N+r-1$ equals the corresponding difference of log heights divided by $\log3$, minus the logarithmic odd corrections divided by $\log3$. The log heights there are $O(L)$, using the growth bound $T(x)+1\le(3/2)(x+1)$ if one endpoint is beyond time $N-1$. The [distinct-segment reciprocal bound](first-descent.md#short-bridges-between-rising-low-landings-synchronize-their-clocks) makes the whole correction $O(1)$. Summing over $r$ shows the $Q_L$ mean number of ones differs from $\theta L$ by $O(L^2/N)$. The displayed entropy formula follows because the negative log probability of a Bernoulli word is affine in its odd count.

**The auxiliary affine walk has a logarithmic contraction clock.** Let $P=(1-\theta)U_A+\theta U_O$ be its operator on functions with the uniform measure, where $A(r)=r/2$ and $O(r)=(3r+1)/2$ are permutations modulo $m$ and $U_A f=f\circ A$, $U_O f=f\circ O$. The paired Fourier contraction used here is known for this walk: compare [rStation 260 v1](https://rstation.ai/problems/collatz/papers/260/v1) and [paper 262, Proposition 4](https://rstation.ai/problems/collatz/papers/262). For clarity the following argument also gives the exact scale needed in the transfer.

Group independent bits into pairs and condition on the pair weights $K_j\in\{0,1,2\}$. A pair has slope $3^{K_j}/4$; when $K_j=1$ its two equally likely offsets differ by $1/4$. For a nonzero Fourier frequency $k$, the factor from that choice has absolute value $|\cos(\pi u_j/m)|$, with centered residue $u_j=(k/4)\prod_{\ell>j}(3^{K_\ell}/4)\pmod m$. These residues are never zero. If two adjacent residues are both smaller than $m/20$ in absolute value, $4u_{j-1}=3^{K_j}u_j$ holds over the integers, since the difference is a multiple of $m$ of absolute value less than $m$. A consecutive string of more than $2+\log_4 m$ small residues would therefore force a nonzero residue divisible by a power of four exceeding $m$. Every block of $O(\log(2m))$ pairs has a large residue. Reading backwards, the index of the first large residue depends only on weights strictly to its right. Its own weight equals one with probability $2\theta(1-\theta)$, which then saves a fixed factor in the Fourier product. Iterating conditional expectations over blocks bounds the expectation of the product's squared magnitude by $\exp(-c\lfloor t/h_m\rfloor)$ for $t$ pairs and $h_m=O(\log(2m))$. Conditional on the weights, the slopes permute the Fourier characters, multiplying each by its product factor. Parseval and Jensen now give an even stride $s=O(\log(2m))$ for which $\|P^s\|_{2\to2}\le1/2$ on the zero-mean space.

**Transfer with unknown entering residues.** Let $f$ be real, $|f|\le1$ and $U_m(f)=0$. For the random walk sampled every $s$ steps, put $B=P^s$ and let $D_u$ multiply by $e^{uf/2}$. In constants plus their orthogonal complement, the constant block of $D_u B D_u$ is $1+O(u^2)$ (the linear term is the mean of $f$); its two off-diagonal block norms are $O(|u|)$, and the other block has norm at most $1/2+O(|u|)$. The two-by-two matrix of these bounds has norm at most $1+C u^2$ for small fixed $|u|$. Multiplication of the operators between the two endpoint vectors $D_u1$ bounds the stationary $n$-sample moment generating function by $\exp(C n u^2)$. Any starting law costs at most a factor $m$ relative to uniform. Splitting an $L$-step sum by time modulo $s$ and applying Hölder's inequality to those sums gives
$$
 \mathbb E_P \exp\left(t\sum_{j<L}f(r_j)\right)
 \le m\exp(C L s t^2)\qquad(|t|s\le c_0)
$$
for each initial residue. Taking both signs and all $m$ initial residues increases the bound to $2m^2\exp(C L s t^2)$ for the exponential moment of the **maximum absolute sum** $F$.

On the physical orbit, each block sum is bounded by $F$ of its parity word, whatever its actual entering residue. Averaging the $L$ offsets changes the original $N$-time mean by at most $O(L/N)$. The entropy inequality $t\,\mathbb E_{Q_L}F\le D_L+\log\mathbb E_{P_L}e^{tF}$ now gives the stated estimate by optimization in $t$ (when the permitted range would be exceeded the stated bound is trivial). Taking the supremum over bounded $f$ gives total variation. This transfer never assumes the entering residue is independent of the future word.

As a separate implication, block relative entropy and Pinsker give empirical parity-word total variation at length $d\le L$ at most $L/N+\sqrt{D_L/(2\lfloor L/d\rfloor)}$: split into disjoint $d$-blocks, average the marginal entropies by convexity, and compare the shifted empirical histograms. The high-height case $D_L$ of order $L$ is not controlled by either transfer. Nor does modular equilibration under a small entropy deficit force any particular orbit to descend.
