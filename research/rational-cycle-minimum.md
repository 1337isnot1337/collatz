# An exact check on the minimum of a large rational cycle

Polson and Sokolov give a positive rational odd-return cycle with $r=72{,}057{,}431{,}991$ odd states, $s=114{,}208{,}327{,}604$ halvings, and minimum $M>2^{71.41}$. This example puts a numerical limit on attempts to exclude integer cycles using only bounds valid for every odd-denominator rational orbit. The book’s Corollary 18.8 is the source of the example. The lower bound can be certified using 52 terms each for two logarithms, without constructing any of the $r$ states or summing over the orbit. [Polson and Sokolov, November 10 release](https://github.com/VadimSokolov/collatz/releases/tag/v1.4.0) · [Theorem 18.5 and Corollary 18.8, pinned source](https://github.com/VadimSokolov/collatz/blob/5840497a23fc0d64127b850aea68862d7c93f2b7/book/chapters/ch10f_missed.tex) · [Related rational-cycle bounds of Halbeisen and Hungerbühler](https://doi.org/10.4064/aa-78-3-227-239)

## Which cycle is being bounded?

Set $K_t=\lfloor ts/r\rfloor$ and $k_t=K_{t+1}-K_t$ for $0\le t<r$. The numbers $k_t$ are positive. A starting odd-denominator rational realizes the periodic word of halvings if $2^{k_t}x_{t+1}=3x_t+1$. Solving around one circuit gives
$$
x_0=\frac{\sum_{t=0}^{r-1}3^{r-1-t}2^{K_t}}{2^s-3^r}.
$$
The denominator is odd and positive. In each rotation the numerator is odd, so the exponents of 2 in the transitions are exact. Coprimality of $r,s$ makes the word primitive, since a repetition count would divide both its length and its exponent sum. As a small example, $(r,s)=(5,8)$ gives the odd numerators $319,485,367,557,421$ over the common denominator 13. [Classical periodic-word theorem](https://doi.org/10.4064/aa-56-1-33-53) · [Book, Chapter 18](https://vsokolov.org/books/collatz/results.html)

Write $\Lambda=s\log 2-r\log 3>0$ and $a_t=2^{K_t}/3^t$. Then $a_t=\exp(t\Lambda/r)2^{-\{ts/r\}}$ lies between $2^{-\{ts/r\}}$ and $e^\Lambda$. Since $ts\bmod r$ runs through all residues, $\sum_t a_t\ge\beta_r=1/[2(1-2^{-1/r})]$. The circuit formula gives $x_0=\sum_t a_t/[3(e^\Lambda-1)]$. Unrolling the positive affine steps through time $t$ gives $x_t\ge x_0/a_t\ge e^{-\Lambda}x_0$. With $e^\Lambda-1\le\Lambda e^\Lambda$, these inequalities give $3M\Lambda\ge e^{-2\Lambda}\beta_r$, the lower half of Theorem 18.5. For a small positive $\Lambda$ this implies the simpler rationally checkable lower bound
$$
M>\frac{(1-2\Lambda)r}{6(\log 2)\Lambda},
$$
using $1-e^{-u}<u$ for $u>0$. [Polson and Sokolov, proof of Theorem 18.5](https://github.com/VadimSokolov/collatz/blob/5840497a23fc0d64127b850aea68862d7c93f2b7/book/chapters/ch10f_missed.tex#L101)

## Numerical certificate

For $z=(x-1)/(x+1)$ the first $N$ terms of $2\sum_{j\ge0}z^{2j+1}/(2j+1)$ underestimate $\log x$. For $0<z<1$ the remaining sum is at most $2z^{2N+1}/[(2N+1)(1-z^2)]$. With $N=52$ this gives
$$
5.51089009576\cdot10^{-12}<\Lambda<5.51089009582\cdot10^{-12}.
$$
Using the upper endpoints for $\log2$ and $\Lambda$ in the last minimum bound gives $M>(133/100)2^{71}>2^{71.41}$. The following Python reproduces all numerical comparisons exactly.

```python
from fractions import Fraction
from math import gcd

r, s = 72_057_431_991, 114_208_327_604

def log_interval(x, terms=52):
    z = Fraction(x - 1, x + 1)
    low = sum(2 * z ** (2*j + 1) / (2*j + 1) for j in range(terms))
    power = 2 * terms + 1
    return low, low + 2 * z**power / (power * (1 - z*z))

a, b = log_interval(2)
c, d = log_interval(3)
lower, upper = s*a - r*d, s*b - r*c
assert gcd(r, s) == 1
assert Fraction(551089009576, 10**23) < lower < upper < Fraction(551089009582, 10**23)
assert (1 - 2*upper) * r * 100 > 133 * 2**71 * 6*b*upper
assert 133**100 > 100**100 * 2**41
```

Bařina’s verification interval concerns positive integers. A method which sees only this period, this halving count, and a rational-cycle minimum bound valid for the constructed word cannot force $M<2^{71}$. Applying a congruence or divisibility condition specific to integer states is a substantive extra step. This comparison places no upper bound on possible integer periods. [Bařina’s published interval](https://doi.org/10.1007/s11227-025-07337-0) · [Hercher’s cycle bounds](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/hercher5.pdf)
