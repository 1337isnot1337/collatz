# The Collatz conjecture

Start with a positive integer. Halve it if it is even, or multiply it by three and add one if it is odd. Does every starting value eventually reach 1?

The conjecture is open. This project studies **first descent**. If each starting value greater than 1 eventually reaches a smaller value, strong induction gives convergence to 1. Our opening question is how to choose a descent time that can depend on the starting value. [Research state and next problem](docs/STATE.md)

## What can be checked here

| Result | Evidence |
| --- | --- |
| Reaching 1 under the ordinary map is equivalent to reaching 1 when the forced halving after an odd step is included in the same step. Universal strict descent for this shortcut map is equivalent to the ordinary conjecture. | [Lean theorems](Collatz.lean) |
| For every fixed depth there is a start greater than 1 that stays at or above itself throughout that many shortcut steps. | [Lean theorem and all-odd prefix identity](Collatz.lean) |
| Of the 4,096 residue classes modulo 4,096, exactly 3,870 descend within 12 shortcut steps for every member greater than 1. In each of the other 226 classes, every such member survives all 12 steps. | [Exact certificate](results/descent-depth-12.json) · [Derivation](research/first-descent.md) |

For example, every start $16q+3$ has fourth shortcut iterate $9q+2$, which is smaller. The smallest representative in the depth-12 survivor list is 27. Its first descent occurs at step 59, when it reaches 23.

## Reproduce

With Python 3.10 or newer, GNU Make, and Elan on your path, run the following command from the repository root. Elan installs the pinned Lean 4.35.0 toolchain on first use. [Elan installation](https://github.com/leanprover/elan)

```sh
make verify
```

The Python checks regenerate the stored certificate and cross-check the classification with the ordinary map. The Lean checks build the theorems, audit their axiom dependencies, and replay the compiled module with `leanchecker`. Each part can also run on its own.

```sh
make verify-python
make verify-lean
python3 scripts/descent.py --depth 8
```

The generator enumerates all $2^d$ residue classes at depth $d$. It uses Python's standard library and exact integers.

Work lands on `main`, the sole long-lived branch. All other branches are temporary.

[Sources and prior work](docs/SOURCES.md) · [Contributing](CONTRIBUTING.md) · [MIT license](LICENSE)
