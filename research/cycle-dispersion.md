# Local checks on a proposed exclusion of cycles with 171 minima

Benjamin Parzy’s December 5, 2026 preprint claims exclusion through 140 local minima using a reciprocal-sum bound, then through 171 using an additional bound on ascent. Its Proposition 2.2 uses inequalities in the wrong direction. Proposition 2.4 substitutes the mean for uniform phases in a finite set of selected minima. The explicit positive orbit segments below show where the proposed local arguments fail, even above $2^{71}$. They leave open whether a closed positive integer orbit obeys some stronger constraint. [Parzy, Proposition 2.2, Proposition 2.4 and Theorem 3.1](https://doi.org/10.5281/zenodo.24848980) · [Later synthesis, §4](https://doi.org/10.5281/zenodo.24902750)

## Counts and source conventions

Write $S(n)=(3n+1)/2^{j(n)}$, $j(n)=v_2(3n+1)$, on positive odd integers. For $n>1$ a step ascends precisely when $j=1$. If a word has length $K$, valuation sum $L$, and $K_1$ ones, the exact identity is
$$
K_1=2K-L+\sum_{i:\,j_i\ge3}(j_i-2).
$$
The paper uses $K_1=2K-L$. Only the corresponding lower bound holds for general words. Simons and de Weger count local minima for the shortcut map (odd $n\mapsto(3n+1)/2$, even $n\mapsto n/2$). Two successive valuations $j\ge2$ give two runs of halvings in the shortcut orbit, but form one sequence of decreasing odd values for $S$. Transferring a bound involving the number or reciprocals of the shortcut minima requires keeping these definitions aligned. [Simons and de Weger, §1.2](https://doi.org/10.4064/aa117-1-3) · [Parzy, §§1–3](https://doi.org/10.5281/zenodo.24848980)

## The ascent estimate

After $k$ successive valuations equal to 1 the exact endpoint is $(3/2)^k(x+1)-1$. This **exceeds** $(3/2)^k x$ by $(3/2)^k-1$ when $k>0$. Likewise the ratio in a step of valuation two is $(3+1/x)/4>3/4$. The paper uses the opposite strict inequalities and also orders $\log_2(x+1)$ below $\log_2 x$. The congruence $2^{k+1}\mid x+1$ for $k$ initial valuations equal to 1 is valid. [Equations (4)–(6)](https://doi.org/10.5281/zenodo.24848980)

There are arbitrarily large consecutive local minima violating the chronological bound used to motivate (6). For $r\equiv5\pmod8$, $r\ge77$, take $x=2^r-1$. The odd integer $(4x-1)/3>x$ descends to $x$. The next $r-1$ odd returns have valuation 1, ending at $2\cdot3^{r-1}-1$. Two valuation-two steps then give $(3^r-1)/2$ and $y=(3^{r+1}-1)/8$. Since $3^{r+1}\equiv25\pmod{32}$, $y\equiv3\pmod4$ and the next step ascends. Thus $x,y$ are consecutive local minima on this trajectory. With $\alpha=\log_2 3$ we have
$$
y=(3(x+1)^\alpha-1)/8>(3/8)x^\alpha .
$$
This exceeds the ceiling $\log_2 y\le\alpha\log_2 x-(3-\alpha)$ proposed for passage between minima. The manuscript ultimately sorts the minima of an entire cycle. A bound for two successive sorted entries would need a separate argument controlling that whole cycle. Section 3.3 also initializes an upper bound for altitude at 71 using only the lower bound $\log_2 x_0>71$. An upper bound $\log_2 x\le b$ would imply $1/x\ge2^{-b}$, reversing the inequality used there.

## Twelve consecutive minima above the verification range

An orbit’s phase $\{\log_2 n\}$ changes at an odd return by $\log_2 3+\log_2(1+1/(3n))$ modulo 1. Even for an exact rotation, a finite set of phases need not have its limiting integral as an upper bound. The first twelve phases of $t\log_2 3$, $0\le t<12$, give
$$
\frac1{12}\sum_{t=0}^{11}2^{-\{t\log_2 3\}}
=\frac{1568693}{2125764}>0.7379,
\qquad
\int_0^1 2^{-u}\,du=\frac1{2\log 2}<0.722 .
$$
Even an evenly spaced grid containing zero gives a mean $1/[2m(1-2^{-1/m})]>1/(2\log 2)$ at every finite grid size $m$. Sampling local minima further selects particular times from the rotation.

Consider blocks of eleven valuation-one steps followed by one valuation-eight step. Each complete block takes its initial odd value $x$ to $(531441x+527345)/524288$. Its multiplicative factor is only $531441/524288$. Twelve consecutive minima can therefore have a mean reciprocal close to the reciprocal of the first minimum. The following exact calculation checks all 144 valuations, a predecessor of the first minimum, and the first rising step after the last block.

```python
from fractions import Fraction

modulus = 2**230
first = (-527345 * pow(7153, -1, modulus)) % modulus + 2*modulus
pred = (8*first - 1) // 3
assert first > 2**71 and pred > first and 3*pred + 1 == 8*first
x = first
minima = []
for _ in range(12):
    minima.append(x)
    for e in (1,)*11 + (8,):
        numerator = 3*x + 1
        assert numerator % 2**(e+1) == 2**e
        x = numerator // 2**e
assert (3*x + 1) % 4 == 2
assert all(a < b for a, b in zip(minima, minima[1:]))
mean = sum(Fraction(first, n) for n in minima) / len(minima)
assert mean > Fraction(9, 10)
```

The normalized mean is approximately $0.9291948742$. In particular it exceeds the proposed uniform-phase factor $1/(2\log2)$. The code chooses a residue that fixes the block map 2-adically through the required prefix, since $531441-524288=7153$. The last assertion concerns the actual odd minima listed in the code. Equation (7) in the preprint normalizes instead by the minimum of a complete hypothetical cycle. Excluding a cycle requires a bound for those selected minima relative to its **global** minimum. The rotation argument supplies neither the finite estimate above nor the information that cycle closure would add. [Parzy, equation (7)](https://doi.org/10.5281/zenodo.24848980) · [Comparison with a bound proved using cycle closure](rational-cycle-minimum.md)
