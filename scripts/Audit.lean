import Collatz
import Lean.Util.CollectAxioms
import Lean.Elab.Command

open Lean in
run_cmd do
  let allowed := #[`propext, `Classical.choice, `Quot.sound]
  for name in #[``Collatz.reachesOne_iff_shortcut, ``Collatz.conjecture_iff_strictDescent,
                ``Collatz.odd_prefix, ``Collatz.no_uniform_descent_depth] do
    let axioms ← collectAxioms name
    for ax in axioms do
      unless allowed.contains ax do
        throwError "{name} depends on {ax}"
    logInfo m!"{name} uses {axioms}"
