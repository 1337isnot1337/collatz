# The Collatz conjecture

Start with a positive integer. Halve it if it is even, or multiply it by three and add one if it is odd. Does every starting value eventually reach 1?

The conjecture is open. We are looking for a written proof or disproof. Our opening approach is **first descent**. If each starting value greater than 1 eventually reaches a smaller value, strong induction gives convergence to 1. A descent time can depend on the starting value. [Written argument](research/first-descent.md) · [Current research question](docs/STATE.md)

## Where a fixed-depth argument breaks

Count the forced halving after an odd step as part of the same step. For any $k \ge 2$, the start $2^k-1$ takes $k$ consecutive odd steps. Each increases its value, so any proposed common limit on the time to first descent fails on an explicit family. The next question is whether one can control the halvings that follow these rising stretches over a variable number of steps. [Prefix identity and examples](research/first-descent.md)

## Depth-12 certificate

Among the 4,096 residue classes modulo 4,096, exactly 3,870 consist entirely of starts that descend within twelve shortcut steps, counting only members greater than 1. In the other 226 classes, every such member stays at or above its start throughout the twelve steps. Oliveira e Silva published this count in 1999. Our certificate lists the surviving classes and checks every class using its affine formula. [Published table and comparison](docs/SOURCES.md#the-depth-12-certificate-in-print) · [Derivation](research/first-descent.md) · [Surviving classes](results/descent-depth-12.json)

For example, every start $16q+3$ has fourth shortcut iterate $9q+2$, which is smaller. The smallest representative in the survivor list is 27. Its first descent occurs at step 59, when it reaches 23.

With Python 3.10 or newer and Make, run the following command from the repository root to regenerate and cross-check the certificate against ordinary-map trajectories.

```sh
make verify
```

Generate a table at another depth with the command below. The generator enumerates $2^d$ classes at depth $d$ and uses Python's standard library.

```sh
python3 scripts/descent.py --depth 8
```

## Working conventions

Lean is deferred until there is an initial written proof or disproof of the full Collatz conjecture. Work lands on `main`, the sole long-lived branch. All other branches are temporary.

[Sources and prior work](docs/SOURCES.md) · [Contributing](CONTRIBUTING.md) · [MIT license](LICENSE)
