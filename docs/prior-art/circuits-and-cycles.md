# Odd runs, circuits, and cycles

In the shortcut map, let an odd start be $x=2^a u-1$ with $u$ odd. After $a$ odd steps the value is $3^a u-1$. Put $b=v_2(3^a u-1)$. The next odd value is $y=(3^a u-1)/2^b$. J. Leslie Davison called the passage from $x$ to $y$ a *circuit* in “Some Comments on an Iteration Problem” (1977, pp. 155–159). For a circuit that returns to its start, he obtained $(2^{a+b}-3^a)u=2^b-1$. Ray Steiner (1978, pp. 553–559) proved that its only positive solution is $(a,b,u)=(1,1,1)$. This excludes a nontrivial cycle with one local minimum. The attribution to the two proceedings papers is through Lagarias’s annotated bibliography, entries 48 and 158. [Lagarias, annotated bibliography](https://arxiv.org/abs/math/0309224)

John Simons and Benne de Weger give the local equations $x_i=2^{k_i}a_i-1$, $y_i=3^{k_i}a_i-1$, and $y_i=2^{\ell_i}x_{i+1}$ in §2.1. Their $a_i$ is our odd $u$ and their $(k_i,\ell_i)$ is our $(a,b)$. Their chain equations apply between consecutive local minima. Imposing $x_m=x_0$ adds periodicity. Their journal paper excludes nontrivial cycles with at most 67 minima. Theorem 3(b) of their author revision 1.44 raises the exclusion to 75. These bounds concern periodic trajectories. An unbounded, nonrepeating orbit could satisfy every local chain equation. [Journal paper, pp. 51–56](https://doi.org/10.4064/aa117-1-3) · [Author revision, §§1.3, 2.1–2.2](https://deweger.net/papers/%5B35a%5DSidW-3n+1-v1.44%5B2010%5D.pdf)

David Barina’s Algorithm 1 performs the same variable-length block and tests the same strict inequality after every block. It sets $\alpha=v_2(n+1)$, forms $(n+1)3^\alpha/2^\alpha-1$, divides this value by $2^\beta$ for its exact valuation $\beta$, and repeats until $n<n_0$. Algorithm 2 uses the same operations and stops at 1. Section 4, equation (6), separately gives the fixed-depth affine residue formula. Thus the repository’s block dynamics, stopping condition, and fixed-depth replay each have explicit antecedents in a paper reporting finite verification. Proving termination of Algorithm 1 for every $n_0>1$ remains equivalent to the conjecture. [Barina, §§3–4, Algorithms 1–2](https://doi.org/10.1007/s11227-020-03368-x) · [Author’s postprint](https://www.fit.vut.cz/research/publication-file/12315/postprint.pdf)

## Affine composition

For a feasible shortcut word of length $d$, let $v_0<\cdots<v_{s-1}$ be its zero-based odd-step positions. Then
$$
2^dT^d(n)=3^s n+\sum_{j=0}^{s-1}3^{s-1-j}2^{v_j}.
$$
Böhm and Sontacchi (1978), Propositions 4 and 5, give the iterate formula and its specialization to integer cycles. Grouping adjacent odd and even steps gives exactly the repository’s update of $(A,B,D)$ and the inequality $(D-A)n>B$ for a strict drop. A periodic word instead requires equality. The result leaves the choice of a descending finite word along each positive orbit open. [Böhm and Sontacchi, pp. 263–264](https://www.bdim.eu/item?id=RLINA_1978_8_64_3_260_0)

## Smaller starts with a common tail

Hercher’s Lemma 8 states the all-odd prefix congruence. Lemma 9 gives the following identity for a block starting at an odd $x>1$ when $b\ge2$.
$$
T^{a+2}(x)=T^{a+1}((x-1)/2).
$$
Its orbit merges with that of a smaller start, even when the block endpoint exceeds $x$. Remark 10 applies the lemma to a least start with unbounded orbit. The same least-start argument applies to a least $n>1$ whose orbit fails to reach 1, whether it eventually cycles or escapes. Its initial block must have $b=1$ and $a\ge2$ (if $a=b=1$ the endpoint is $(3n+1)/4<n$). More generally, any later block from $1<x<2n+1$ with $b\ge2$ would merge into the orbit of $(x-1)/2<n$. This supplies a second way to eliminate candidate trajectories in addition to direct descent. Hercher’s separate Theorem 23 excludes cycles with at most 91 local minima. The journal’s June 14, 2026 corrigendum replaces an erroneous inequality in the proof of Theorem 21 used there. [Hercher, Lemmas 8–9, Remark 10, Theorem 23](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/hercher5.pdf) · [Journal corrigendum](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/corrigendum.pdf)

## The distribution of run lengths

Stephen R. Campbell’s December 2025 *Mersenne Block Dynamics* preprint studies the same start-to-start map from the odd-only Syracuse perspective. Equations (11)–(12) give the block formula and its exact shortcut length $a+b$. Proposition 5.2 gives the natural density $2^{-a-b}$ **among odd starts** for a prescribed pair $(a,b)$. Indeed, $v_2(3^a u-1)=b$ selects $u\equiv 3^{-a}(1+2^b)\pmod {2^{b+1}}$, hence one residue for $x$ modulo $2^{a+b+1}$. This calculation samples starting integers. The paper introduces a separate orbit-mixing hypothesis before applying a stochastic drift model to successive blocks on an orbit. Even an almost-everywhere drift result leaves the least-counterexample question open. [Campbell, equations (11)–(12), §5](https://doi.org/10.5281/zenodo.17971540)

For any **fixed finite list** of full blocks, there is a direct check of the joint distribution. Write down each odd run followed by its even run and append the next odd input. If the run lengths sum to $d$, this is one word of $d+1$ input parities. Terras’s parity bijection gives it one residue class modulo $2^{d+1}$, or relative natural density $2^{-d}$ among odd starts. Passing from these finite statistics across starts to an infinite statement about every individual positive orbit is the missing inference. [Terras, Theorem 1.2](https://matwbn.icm.edu.pl/ksiazki/aa/aa30/aa3034.pdf)
