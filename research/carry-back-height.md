# Height bounds for carrying a smaller predecessor backward

This continues the [extra inverse clock](first-descent.md#carrying-a-smaller-companion-across-the-previous-corridor-has-a-sharp-extra-clock) and the [near-optimal cycle rigidity and ternary class count](first-descent.md#near-optimal-carry-back-follows-one-negative-cycle-and-needs-rare-ternary-classes). A small proportion of allowed classes does not by itself bound the least member of any of them.

## Least starts for bounded-slack carry-back

Use the shortcut map $T(x)=x/2$ for even positive $x$ and $(3x+1)/2$ for odd positive $x$. Let an odd start $w$ take exactly $A$ odd steps to its first even state and then exactly $h\ge1$ halvings to an odd $v$. Let $q\ge1$ and suppose the companion $y=(v+1)/2^q-1$ is a positive integer. Put $w+1=2^A t$, $H=h+q$, $\alpha=\log(3/2)$ and $\eta=(\log2)/(2\alpha)$. In a family with $A\to\infty$, suppose a legal inverse word from $y$ reaches a positive state at most $w$ using at most $(1+\eta)A+\Delta$ odds, where $\Delta\ge0$ and $H+\Delta=o(A)$. An inverse word uses the even predecessor $2x$ or, when integral, the odd predecessor $(2x-1)/3$.

After the $A$th inverse odd step, number the remaining odd clock from zero. Mark the number of odd steps already used at each remaining inverse even step. Fix finitely many disjoint positive-length open intervals of $[0,\eta]$ that contain none of these marks divided by $A$, for all sufficiently large $A$ in the family. Write $\Gamma$ for the sum of their lengths. Then
$$
 \liminf_{A\to\infty}\frac{\log_3 t}{A}\ge \Gamma. \tag{97}
$$
In particular, if the number of inverse evens after the cut stays bounded, then $\log_3 t\ge(\eta-o(1))A$. This conclusion applies to all bounded-slack words when $h,q,\Delta$ are bounded, not just to paths taking pure odd steps after the cut.

**Write the one small ternary form.** The rigidity estimate gives $M_A=A/2+o(A)$ evens at the cut, $b=\eta A+o(A)$ odd steps and $e=o(A)$ even steps after it. The negative reference magnitude at the cut is $d\ge1$ with $\log d=o(A)$: it is either on the reflected cycle $4,9,6$ or has left it for only $O(1+H+\Delta)$ letters. The physical shifted value at the cut is $X-d$, where $X=2^{A+M_A-H}t$. Let $j_i$ be the odd count before the $i$th even after the cut, in order. If the final shifted integer is $u$, expansion of $E(U)=2U-1$ and $O(U)=2U/3$ gives
$$
 X-d-\sum_{i=1}^e 2^{-i}(3/2)^{j_i} = \frac{3^b u}{2^{b+e}} . \tag{98}
$$
Indeed, the even inverse at index $i$ subtracts one at the stage whose accumulated multiplier is $2^i(2/3)^{j_i}$; divide the resulting recurrence by the final multiplier.

**Group the offsets between holes.** Partition the even clocks by the complementary closed intervals between the fixed holes, and put $d$ in the first group at clock zero. Drop empty groups and pass to a subsequence to keep the number of groups fixed. For each retained group let $Z_\nu$ be its sum of terms on the left of (98), apart from $X$, and let $W_\nu$ be its span in the odd clock, with $d$ at clock zero. All groups are positive and
$$
 \sum_\nu W_\nu\le (\eta-\Gamma)A+o(A).
$$
A group without $d$ factors as $(3/2)^{\min j_i}$ times a sum of dyadic rationals with denominator dividing $2^{e+W_\nu}$. The real sum after factoring is at most $\max(1,e)(3/2)^{W_\nu}$, and its ternary norm is at most one. For the group containing $d$, use the factor one and add the real term $d=\exp(o(A))$. Thus in either case, using the product formula to cancel the factored power,
$$
 \prod_{\nu}\ \prod_{p\in\{\infty,2,3\}} |Z_\nu|_p
 \le 3^{\sum_\nu W_\nu}\exp(o(A)).
$$
Distinct nonempty groups are separated by at least one fixed positive-width hole. Their successive real magnitudes have ratios tending to infinity: even the earliest term of the upper group is at least $2^{-e}(3/2)^{\min j_i}$, whereas the lower group is bounded by $\exp(o(A))(3/2)^{\max j_i}$. The same argument works when the lowest group contains only $d$. Also $X$ dominates even the largest group by an exponential factor: $X\ge2^{3A/2-o(A)}$, whereas all groups are at most $\exp(o(A))(3/2)^b=2^{A/2+o(A)}$.

**Apply the Subspace Theorem.** Suppose along an infinite subsequence $\log_3 t\le(\Gamma-\epsilon)A$ for some fixed $\epsilon>0$. On the vector $(X,Z_1,\ldots,Z_l)$ use the coordinate forms at the real and binary places. At the ternary place replace the first coordinate by $X-\sum Z_\nu$ and retain the other coordinates. All sets of forms are fixed and independent. Equation (98) bounds the absolute value of the new ternary form by $3^{-b}$, and the real and binary factors of $X$ multiply to at most $t$. The product of all form values is therefore
$$
 \le t\,3^{-b+\sum W_\nu}\exp(o(A))\le 3^{-\epsilon A+o(A)} .
$$
The rational vector has a common denominator that is a power of two of size $\exp(O(A))$. Clear it and then divide by the integer gcd to use the primitive integer form of [Schlickewei's Subspace Theorem, as stated by Evertse, Theorem 1.1](https://pub.math.leidenuniv.nl/~evertsejh/dio2011-padicsubspace.pdf). Clearing the denominator preserves the product at these places. Dividing by the gcd can only decrease it, since the product of its absolute values at these places is at least one. The resulting integer sup norm is $\exp(O(A))$ under the assumed bound on $t$, so the product is below a fixed negative power of that norm. The theorem confines the primitive vectors, and hence the original directions, to finitely many proper rational subspaces. No fixed proper subspace can contain infinitely many of these directions: in a fixed nonzero linear relation the largest real coordinate in its support dominates all other summands. The contradiction proves (97).

For the bounded-number assertion, on any countersequence take limits of the finitely many normalized even clocks. For each $\epsilon>0$ finitely many disjoint open intervals avoiding those limits and their small neighborhoods have total length at least $\eta-\epsilon$. Apply (97) and let $\epsilon$ tend to zero. More generally the full bound holds when the clocks lie in boundedly many groups of width $o(A)$, even if their number of even steps grows. It is precisely the spare odd-clock width, not the even count alone, that enters (97).

**Sharpness and what is not settled.** The [seven-halving CRT family](first-descent.md#carrying-a-smaller-companion-across-the-previous-corridor-has-a-sharp-extra-clock) with $h=1,q=2$ and $\Delta=2$ takes no extra evens after the cut and permits a positive $t$ at most a fixed multiple of $3^{\eta A+O(1)}$ by choosing a representative in its combined residue class. Its least starts therefore attain the exponential scale in (97). For bounded post-cut even count the necessary starting height is
$$
 \log_2(w+1)\ge (1+\eta\log_2 3-o(1))A.
$$
This rules out such a near-optimal carry-back at a sufficiently deep corridor on any individual positive orbit, without assuming a parity distribution. It does not rule out a longer inverse word or a different companion, and it does not force occurrence of the seven-halving motif. If sublinearly many post-cut evens spread through every macroscopic part of the clock, there may be no holes to save any precision in this argument. 

This is a real finite obstruction, not just a choice of abstract marks. In the sharp $h=1,q=2$ construction take $m=\lfloor A/2\rfloor$ and keep the same first $A$ inverse odds. Choose any integers $e\to\infty$ with $e=o(A)$, and set $b=\lceil(m+e)\log_{3/2}2\rceil+1$. After the cut insert $e$ evens at odd clocks $j_i=\lfloor i b/(e+1)\rfloor$ for $1\le i\le e$, and finish the $b$ odds. Terminal integrality in (98) is one ternary class for $t$ modulo $3^b$, since its coefficient after clearing powers of two is a ternary unit. Impose the same independent binary condition as in the physical seven-halving construction. The Chinese remainder theorem permits arbitrarily large positive $t$ satisfying both conditions. All inverse branches are then legal because any ternary denominator, once present, could not be cleared by later inverse branches. The final shifted state is at most $2^{m+e}(2/3)^b(w+1)<w+1$, since all inverse affine offsets from the cut are nonpositive. These successful words have sublinear slack and normalized gaps tending uniformly to zero. Thus a bound on the number of post-cut evens alone cannot force a macroscopic hole, even for actual finite positive histories. A new step would have to control the arithmetic of those spread-out evens, force a usable cut by another mechanism, or bypass this companion.
