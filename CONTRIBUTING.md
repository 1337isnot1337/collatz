# Contributing

`main` is the sole long-lived branch. Maintainers can commit verified checkpoints directly to `main`. Use a temporary branch for an experiment or pull request and delete it after integration or when the experiment ends. GitHub automatically deletes merged pull request branches in this repository.

Start with the [current research state](docs/STATE.md). Useful contributions include proofs, counterexamples to proposed lemmas, corrections to the literature guide, and reproducible computations. For an experiment, record the map convention, the exact input range or residue classes, the stopping rule, and the command that produces the result. For a proof, state its hypotheses and identify any remaining implication needed for the conjecture. Credit the original authors of results you build on.

Run `make verify` before publishing a checkpoint. If a claim changes, update its entry in the README and research state so readers can trace it to the proof or computation.
