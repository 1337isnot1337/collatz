# Collatz literature guide

Updated December 6, 2026 (Chicago). The research question is whether every positive start greater than 1 eventually goes below itself, or merges with the orbit of a smaller positive start. Either universal statement gives convergence by strong induction. For the shortcut map an odd input goes to $(3n+1)/2$. Step counts in the cited papers can instead refer to the ordinary map or to the odd-to-odd Syracuse map. The linked notes give the convention for each claim. [Project argument](../../research/first-descent.md) · [Prior-art index](README.md)

## Findings that affect the research plan

| Question | What the sources establish |
| --- | --- |
| Has the repository’s block algorithm appeared before? | Bařina’s Algorithm 1 uses the same two valuations and stops on precisely the same strict inequality. Hercher’s Lemma 9 gives an additional way to dispose of a start by merging with $(n-1)/2$. A least counterexample must begin with at least two odd shortcut steps followed by exactly one halving. [Circuits, affine composition, and cycles](circuits-and-cycles.md) |
| What does the count of 226 mean? | Terras’s recurrence gives 85, 88, 42, 10, and 1 surviving words with respectively 8 through 12 odd inputs. Separately, Lagarias bounds the number of positive starts of infinite first-descent time up to a growing height. A recent manuscript claims a small improvement on the latter exponent. [Quantitative stopping-time results](quantitative-stopping.md) |
| Can almost-everywhere descent be iterated? | One needs to control where first passages land. Tao proves a distributional transport result. Inselmann gives a deterministic trajectory estimate for natural-density-one sets. Several 2026 manuscripts claim stronger clocks or exceptional-set estimates. Each has a specified target function and density measure. [Forward density and clocks](forward-density.md) |
| Would a counterexample have many predecessors? | Recent fixed-target manuscripts imply positive lower natural density for its basin. This can coexist with density-one strict descent because all predecessors larger than the target already descend by the time they reach it. Upper logarithmic density one for *reaching 1* would suffice under the fixed-target result. [Inverse orbits and sufficient sets](inverse-orbits-and-sufficient-sets.md) |
| Can an infinite symbolic path yield a counterexample? | Positive-integer realization adds conditions on parity-word frequency, factor complexity, and the primes along successive odd runs. Research Station paper 138 already gives a short proof of Verger-Gaugry’s finite-prime question. [Restrictions on an exceptional trajectory](exceptional-paths.md) |
| Which computational records give a lower bound on a counterexample? | The published contiguous convergence test covers starts below $2^{71}$. A peak record, a sampled twenty-billion-digit start, and a test that allows stopping on a residue class have different conclusions. [Computational records and their coverage](computational-records.md) |
| Can an alternative representation prove termination? | Termination of the full 11-rule mixed-base rewriting system is equivalent to Collatz. Each subsystem obtained by deleting one rule terminates. The known semigroup classification drops the requirement that adjacent steps come from the same orbit. [Rewriting, semigroups, and De Bruijn graphs](structural-reformulations.md) |

## Recent agent-assisted work

Left to Solve's open labels describe its own proof graph. Research Station papers have version histories, and a withdrawal or narrowed theorem can change what a search hit means. The dated review below follows individual results through their proof or reduction PRs, manuscript revisions, or numbered statements. The broader project index includes catalog snapshots. [Recent platform checks](recent-agent-research.md) · [Platform survey and catalogs](README.md#guide-to-the-search)

The [recent journal and preprint search](recent-source-search.md) records the October smaller-start equivalence, its affine witnesses, the terminating orbit-sum identity, and the dated database queries. The source comparisons also cover [first-crossing cutoffs and manuscript revisions](coefficient-crossing-frontier.md), [balanced mergers of neighboring starts](balanced-mergers.md), and [ranking functions ruled out by explicit witnesses](finite-ranking-obstructions.md).

## Scope and replay

The source search followed the classical bibliographies and the references in recent manuscripts, then searched by theorem terminology, author, and alternative names. Terms included *Syracuse*, *open nodes*, *coefficient stopping time*, *circuits*, *paradoxical sequences*, *smaller preimages*, *predecessor density*, *first passage*, *wave-minima*, *unit equations*, and *mixed-base termination*. The exceptional-trajectory section records a case where searching the original conjecture’s title alone missed an earlier argument. The search covers work located by this date. No exhaustive priority determination is implied. [Lagarias’s bibliography through 1999](https://arxiv.org/abs/math/0309224) · [Bibliography for 2000–2009](https://arxiv.org/abs/math/0608208)

From the repository root, run this command to reproduce the small arithmetic comparisons.

```sh
python3 scripts/replay_literature_examples.py
```

The script reproduces the depth-12 count by odd-input count, Angeltveit’s merger from 79, the 185-step witness in Research Station paper 186, the two individual peak trajectories, the six first-merger classes in Research Station paper 307, and four cutoffs for balanced adjacent mergers. The literature notes identify the separate external claims about exhaustive intervals, model predictions, and large certificates. This review read the mathematical statements of external formalization projects. All local replays use exact Python integer arithmetic. [Replay script](../../scripts/replay_literature_examples.py)
