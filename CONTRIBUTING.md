# Contributing

`main` is the sole long-lived branch. Maintainers can commit verified checkpoints directly to `main`. Use a temporary branch for an experiment or pull request and delete it after integration or when the experiment ends. GitHub automatically deletes merged pull request branches in this repository.

**Lean is banned until there is an initial proof or disproof of the full Collatz conjecture.** The current goal is a written mathematical argument. Start with the [research state](docs/STATE.md). For a proof, specify the map, state all hypotheses, and show where the argument covers every positive starting value. For a disproof, establish the existence of a positive start whose orbit never reaches 1. Contributions can also address an intermediate lemma, expose a gap, or correct a source attribution.

For a Python experiment, identify the candidate statement, exact inputs, stopping rule, and reproduction command. State the scope of the observed result. Credit the original authors of results you build on.

Run `make verify` to replay the Python checks before publishing a checkpoint. When a claim changes, update its entry in the README and research state so readers can trace it to the argument or computation.
