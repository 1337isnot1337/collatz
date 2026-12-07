# Sources for the Collatz conjecture

Write $C$ for the ordinary map, with odd step $3n+1$, and $T$ for the shortcut map, with odd step $(3n+1)/2$. Both halve an even input. The conjecture asks whether for every positive integer $n$ there exists $k\geq 0$ with $C^k(n)=1$.

## First descent

Riho Terras, “A stopping time problem on the positive integers,” *Acta Arithmetica* 30 (1976), 241–252. The set of starts $n$ for which some $j\geq 1$ satisfies $T^j(n)<n$ has natural density one. The depth $j$ can depend on $n$. To apply strong induction to the full conjecture, one needs such a descent for **every** $n>1$. [Paper](https://doi.org/10.4064/aa-30-3-241-252)

## How low an orbit goes

Terence Tao, “Almost all orbits of the Collatz map attain almost bounded values,” *Forum of Mathematics, Pi* 10 (2022), e12. For each function $f$ on the positive integers with $f(n)\to+\infty$, the starts $n$ satisfying $\min_{k\geq 0} C^k(n)\leq f(n)$ have logarithmic density one. The exceptional set can depend on $f$. [Author’s revised text, arXiv:1909.03562v7](https://arxiv.org/abs/1909.03562v7)

For a set $A$ of positive integers, natural density one means $|A\cap[1,x]|/\lfloor x\rfloor\to 1$. Logarithmic density one means $\big(\sum_{n\leq x,\ n\in A}1/n\big) / \big(\sum_{n\leq x}1/n\big)\to 1$. Both statements allow infinitely many exceptional starts.

## Published computational range

David Barina, “Improved verification limit for the convergence of the Collatz conjecture,” *The Journal of Supercomputing* 81 (2025), article 810. Barina reports verification of convergence for all positive starts below $2^{71}$. [Paper](https://doi.org/10.1007/s11227-025-07337-0) · [Author’s implementation](https://github.com/xbarin02/collatz)

## Survey

Jeffrey C. Lagarias, “The 3x + 1 Problem and Its Generalizations,” *American Mathematical Monthly* 92 (1985), 3–23. The survey gives historical context for stopping times, parity sequences and density results, including earlier independent work on finite stopping time. [Survey](https://doi.org/10.2307/2322189)
