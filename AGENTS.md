# Research instructions

Use `main` as the only long-lived branch. Every other branch is temporary. See the [contribution guide](CONTRIBUTING.md) for the branch lifecycle.

**Lean is banned until there is an initial proof or disproof of the full Collatz conjecture.** Develop the mathematical argument on paper and keep it in `research/`. This rule also applies to partial lemmas, experiments, and CI.

Read the [research state](docs/STATE.md) and [source guide](docs/SOURCES.md) before extending a result. Specify the map and preserve the quantifiers, especially the dependence of a stopping time on its start and the density measure in a cited theorem. State which step of a proposed proof remains open. Record a failed implication with a counterexample or an explanation of the gap.

Use targeted Python experiments to test specific claims. Put deterministic scripts in `scripts/` and replayable outputs in `results/`. Record the command, inputs, stopping rule, and the claim the experiment tests.
