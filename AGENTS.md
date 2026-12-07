# Research instructions

Use `main` as the only long-lived branch. Any other branch is temporary. See [Contributing](CONTRIBUTING.md) for the branch lifecycle and verification commands.

Read [the research state](docs/STATE.md) and [source guide](docs/SOURCES.md) before extending a result. Use ordinary or shortcut step counts consistently. Preserve quantifiers, especially the dependence of a stopping time on its start and the density measure used by a cited theorem.

Place written arguments in `research/`, deterministic generators in `scripts/`, replayable outputs in `results/`, and Lean theorems in the root library. Include new headline theorems in the axiom audit. Record a failed approach with its counterexample or missing lemma when it constrains future work.
