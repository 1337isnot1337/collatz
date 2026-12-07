# Research state

**Open problem.** Does every integer $n>1$ eventually reach a value strictly below $n$ under the shortcut map? Strong induction makes this equivalent to the ordinary Collatz conjecture. A family of starts with arbitrarily long initial runs of odd steps rules out a common depth for first descent. The written arguments give the reduction and the obstruction. The Python replay classifies all residues at depth twelve. [First-descent note](../research/first-descent.md) · [Certificate](../results/descent-depth-12.json)

For every hypothetical unbounded positive orbit, a bound on how low its future tail goes gives a bound on its real normalization error, without requiring exponential coefficient growth. If the normalization is algebraic, this bounds how long the orbit can agree with a rational shortcut path in terms of the path's denominator, its endpoint, and the actual future minimum. At critical limiting odd frequency $\log_3 2$, proportional matching windows for a fixed rational cycle would force transcendence. Neither the required windows nor algebraicity have been proved. [Future-minimum bound](../research/first-descent.md#rational-shadow-bounds-from-the-actual-future-minimum) A critical expanding parity model matches every fixed periodic word for only bounded lengths, so critical drift and finite realizability alone cannot supply the missing windows. [Model obstruction](../research/first-descent.md#a-critical-expanding-parity-model-with-no-long-fixed-cycle-shadows) The square-root model itself cannot come from a single positive integer: rational tangencies force repeated blocks longer than the orbit heights allow. The same argument excludes eventual smooth profiles $\lfloor t\log_3 2+c t^\gamma+b\rfloor$ for $0<\gamma<3/5$ and gives a discrepancy lower bound on the tangency intervals. [Growing-period obstruction](../research/first-descent.md#growing-rational-tangencies-rule-out-smooth-critical-parity-profiles) Finite-memory recodings, also with dense changes, still force repeated blocks unless enough transitions or outputs violate the recoding rule. A cumulative odd-count error of one does not imply a finite-memory recoding. [Defect bound and count-only obstruction](../research/first-descent.md#finite-memory-edits-cannot-hide-the-repeated-blocks) For the logarithmic critical profile $\lfloor t\log_3 2+c\log(t+1)+b\rfloor$, arbitrary independent swaps within adjacent pairs are excluded for $0<c<1/\log(3/2)$, without a finite-memory hypothesis. The per-block count constraint remains essential. [Free block edit bound](../research/first-descent.md#fully-free-block-edits-of-a-logarithmic-critical-profile) Without prescribing block counts, a long stretch of one orbit confined to a narrow height range loses a quantifiable amount of parity entropy. At the usual entropy growth exponent, even a polylogarithmic upper-height slack forces the log height range to grow at least as $\sqrt{\log M/\log\log M}$ on each qualifying epoch. At exponent saturation, fixed parity-word laws must converge to the critical Bernoulli law. [Consecutive interval entropy](../research/first-descent.md#entropy-loss-in-a-narrow-height-interval-on-one-orbit) At saturation the mantissa and every fixed prime-to-six residue must be jointly uniform and independent of fixed parity windows. The binary and ternary residues come from the future and past respectively. An explicit symbolic model shows that fixed-window Bernoulli frequencies and real growth do not force the integer-state height spread. [Joint law and symbolic limit](../research/first-descent.md#joint-mantissa-and-residue-law-at-the-entropy-exponent) For a height slack of at most $\exp(O((\log N)^\gamma))$ around the entropy growth exponent, the one-orbit transfer gives total variation equidistribution for all coprime-to-six moduli up to $\exp((\log N)^\eta)$ for fixed $\eta<\min(1/2,1-\gamma)$, with fixed mantissa Fourier tests. It uses the entropy cost of conditioning on a correlated seed and fixed-weight random-word mixing. [Growing modulus transfer](../research/first-descent.md#entropy-transfer-to-growing-coprime-moduli) Any consecutive segment of $N$ distinct states has maximum at least $N^{1/h}\exp(c(\log N)^{1/3})$, where $h=H_2(\log_3 2)$. Uniform source compression makes low states too rare to disrupt most height windows; confining the remaining words has a further entropy cost. This excludes polylogarithmic slack around $N^{1/h}$ but not arbitrary escape. [Stretched-exponential height gain](../research/first-descent.md#a-stretched-exponential-gain-over-the-entropy-height-bound) This extends to temporal quantiles, even if intermediate excursions have no prescribed maximum: below $N^{1/h}$ times any fixed polylogarithmic factor, the return proportion is $O((\log\log N)^{3/2}/\sqrt{\log N})$. At any fixed positive quantile the stretched-exponential height gain still holds. [Low-return bound](../research/first-descent.md#low-returns-have-vanishing-temporal-density-near-the-entropy-height) A sharper occupation moment gives a quadratic penalty for clustered returns and a local count for windows starting even in a translated interval. [Sharper occupation estimate](../research/first-descent.md#sharper-low-return-bound-from-the-exponential-strip-occupation-moment) For rising low landings above a common floor, short bridges must, outside a quantified positive- and negative-drift budget, share one reduced odd-count/length pair, a convergent of the critical slope. A determinant-one mismatch forces coprime shadow denominators. Neither the existence of sufficient short bridges nor an incompatible clock pair is known. [Clock synchronization](../research/first-descent.md#short-bridges-between-rising-low-landings-synchronize-their-clocks) A single upper-convergent clock of length $q$ and weight $p$ still supports exactly $\binom qp/q$ rising low-landing parity words at entrances above $Cq^3$. Arbitrary finite lists give actual consecutive finite suffix minima, so synchronization alone does not force repeated words or low combinatorial complexity. [Exact clock-word count](../research/first-descent.md#one-synchronized-clock-still-permits-exponentially-many-low-landing-words) Among canonical words at a convergent clock, the additive offset has a uniform exponential tail. A rising return with a contracting clock must pay an offset proportional to its entrance, giving a word-and-residue upper bound, but not exclusion on one orbit. [Additive offset bound](../research/first-descent.md#large-additive-offsets-are-rare-at-a-synchronized-clock) The mechanical word maximizes the offset, but high nonrepeating lower-clock returns miss that maximum by at least a constant times the clock length. [Linear offset deficit](../research/first-descent.md#the-maximal-offset-is-unattainable-to-linear-accuracy-at-polynomial-heights) Below the earlier quadratic entrance cutoff, noncanonical rotations cost an additional exponential factor in the entrance height divided by the clock length. [Rotation bound](../research/first-descent.md#rotation-controls-noncanonical-lower-clock-returns-below-the-quadratic-cutoff) For compound contracting clocks with total log contraction at most one, indexed rotation averaging gives the same order of word-count bound even when discrepancy minima tie, with an extra entrance-dependent penalty for cuts above the minimum. [Compound clocks](../research/first-descent.md#compound-contracting-clocks-and-a-cut-depth-penalty) At a fixed necklace, all positive endpoint gaps bounded by $K$ come from a single arc of length at most $\lfloor\log_2 K\rfloor$ when the cycle denominator is large enough, and the entrances are physically aligned. [Small-gap cut clustering](../research/first-descent.md#small-positive-endpoint-gaps-cluster-all-realizable-cuts-of-one-necklace) Actual suffix minima in a translated height interval of width $V$ number at most $O(1+(2+V)^h/\log^{3/2}(2+V))$, regardless of the intervening clocks. Uniformly bounded consecutive gaps cannot persist indefinitely. [Translated minimum count](../research/first-descent.md#interior-suffix-minima-are-sparse-in-any-translated-height-interval) In a thin height band, the two-logarithm separation also puts a lower bound on the total time between many increasing landings. [Time cost](../research/first-descent.md#time-cost-of-packing-rising-tail-minima-in-a-thin-band)

## Exhaustive finite verification

The secondary goal is to reduce the cost of verifying every positive start below a finite bound. The CUDA verifier batches affine residue classes, screens for smaller predecessors, and follows the surviving starts to strict descent. [Correctness argument](../research/exhaustive-verifier.md) · [Implementation and timings](../verification/cuda/README.md) · [Matched residue-class benchmarks at 54, 60 and 72 bits](../verification/cuda/scaling/README.md) The six-step mask checks all binary and ternary residue combinations needed by its new predecessor rule. [Tuned full-prefix and sampled timings](../results/cuda-gtx1080ti-tuned.json)

## What happens after an all-odd prefix?

An odd start has a unique expression $n=2^a u-1$ with $a\ge1$ and $u$ odd. After exactly $a$ odd shortcut steps its value is $3^a u-1$, which is even. Write $b=v_2(3^a u-1)$, the largest exponent of 2 dividing that value. After the next $b$ halvings, the next odd start is

$$
m = \frac{3^a u-1}{2^b}.
$$

For $n=15$, the prefix rises to 80, then four halvings bring it to 5. For $n=7$, the prefix rises to 26 and one halving leaves 13, still above 7. A second block reaches 5. Simons and de Weger use this same block transition. Rozier and Terracol’s Lemma A.1 shows that a single block from an odd start $n>1$ descends exactly when $3^a<2^{a+b}$. For a start that fails this test, we need to control what later blocks do relative to the original start. [Block transition and prior work](SOURCES.md#odd-runs-followed-by-halvings)

For an original odd start $n>1$, write the current block endpoint as $(An+B)/D$, with initial values $(A,B,D)=(1,0,1)$. A block with exponents $(a,b)$ sends any eligible current value $x$ to $(3^a x+3^a-2^a)/2^{a+b}$. The coefficients therefore update as

$$
(A,B,D)\longmapsto\bigl(3^aA,\;3^aB+(3^a-2^a)D,\;2^{a+b}D\bigr).
$$

**Open step.** Prove that for every odd $n>1$, some finite sequence of blocks generated by its own orbit satisfies $(D-A)n>B$. This inequality says exactly that the endpoint lies below $n$. Within a block the odd steps increase and the subsequent halvings decrease, so a block containing the first drop also ends below the original start. Even starts descend in one step. [Background on stopping times and density](SOURCES.md)

The 226 surviving residue classes at depth 12 give concrete test inputs. In particular, $2^k-1$ for $k\ge2$ forces $k$ initial odd steps. A proposed fixed-depth criterion can be tested directly against that family. [Depth-12 survivors](../results/descent-depth-12.json)

## When the drift and the height select different tail minima

On a hypothetical nonperiodic positive orbit, the logarithmic height differs from the cumulative log coefficient by a constant plus a summable positive correction. Every suffix minimum of the coefficient is a suffix minimum of the height. Assign a real threshold to the last height minimum at or below it. Above any height-minimum value $Y$, the thresholds assigned to a non-coefficient minimum have logarithmic measure $O(Y^{-\eta}\log(2Y))$ for some fixed $\eta>0$. The proof charges each band to a disjoint time interval using García and Tal's translated-interval estimate. It does not exclude an escaping orbit: the missing step is to rule out a positive-integer start whose own coefficient always stays above one. [Proof and exact scope](../research/first-descent.md#a-logarithmic-height-bound-for-mismatched-tail-minima)

Every sufficiently high forward height record on an individual unbounded orbit has an expanding coefficient on every suffix in a logarithmic window. Its ternary record limits lie in a compact Haar-null set of dimension at most $0.949956$; any integer limit must be a suitable negative cycle phase. This does not exclude a sequence of positive records approaching that set. [Record windows and integer boundaries](../research/first-descent.md#forward-height-records-have-long-contracting-inverse-prefixes)

Counting the record window in odd steps extends the shell bound to starts up to $Y^{\log_3 2}/2$. Every point of the compact set is realized as a ternary limit of varying-start positive records, even with arbitrary logarithmically many future parities prescribed. A fixed-start argument needs more than these local data. [Odd windows and joint realization](../research/first-descent.md#odd-clock-windows-and-realization-of-the-allowed-record-limits)

An unbounded orbit with bounded gaps between successive height records must have a nonintegral ternary record limit. Otherwise coherence of consecutive record words traps them on a negative cycle and signed parity uniqueness contradicts positivity. [Fixed-orbit obstruction](../research/first-descent.md#bounded-record-gaps-would-force-a-nonintegral-ternary-limit)

The same argument now excludes all-rational ternary limit sets with a bounded power of two in their reduced denominators, without bounding the odd parts. If every limit is rational, even-denominator phases must occur at arbitrarily high denominator powers but carry zero mass in every empirical weak limit. An explicit abstract rational transition graph shows why the local conditions alone do not exclude this case. [Rational denominator obstruction](../research/first-descent.md#bounded-record-gaps-and-rational-denominators) [Three-clock recurrence](../research/first-descent.md#the-three-clock-model-and-its-exact-integer-recurrence)

Every unbounded positive shortcut orbit must have $E(t)/\log t\to\infty$, where $E(t)$ counts even departures. A fixed window of any number of preceding odd runs gives a two-prime bound via the $p$-adic Subspace Theorem; the window length is fixed before the orbit-time limit. Exact finite histories meet the exponent-one scale for every fixed window, so no uniform growing-window estimate or positive density of even departures has been proved. [Window proof and limit](../research/first-descent.md#arbitrary-fixed-run-windows-force-superlogarithmically-many-even-steps)

A growing window composed of repeated copies of a bounded-length run template admits a uniform two-variable bound. Such a long train can cover at most $(\log_2 3-1)/\log_2 3$ of the preceding odd departures in the limit. Arbitrary windows need not repeat. A double-exponential bound in the length on the constants of the general window estimate would imply $E(t)\gg(\log t)^2$; that estimate is open. [Repeated windows and quantitative target](../research/first-descent.md#growing-windows-with-a-repeated-run-template) The same control holds for arbitrary windows with a sufficiently small reduced rational fixed point. [Precise compression criterion](../research/first-descent.md#compression-by-the-reduced-rational-fixed-point)

Overlapping bounded-gap record windows glue to the same negative rational cycle when their common past and future supply enough ternary and binary precision. An infinite glued tail is impossible for a positive start. In particular any bounded-gap escape must have infinitely many large-denominator window proxies at every sufficiently large fixed window scale. A single sparse defect can create such a denominator, so the obstruction does not yet exclude escape. [Overlap criterion and sparse-defect control](../research/first-descent.md#gluing-bounded-gap-record-windows-by-their-rational-fixed-points) Two unequal defects already force a nearly full denominator. [Two-defect formula](../research/first-descent.md#exactly-two-defects-large-cancellation-forces-a-repeated-template)

With exactly three even departures, the three-clock proxy denominator is nearly full unless all three odd-run lengths are equal. A primitive four-departure family instead cancels one quarter of the logarithmic denominator. Consequently a no-repetition condition alone does not extend the three-departure bound. [Three-defect proof](../research/first-descent.md#exactly-three-defects-full-denominator-except-for-a-repeated-single-run) · [Exact four-defect obstruction](../research/first-descent.md#a-primitive-four-defect-family-with-an-exact-large-cancellation)

One quarter is optimal on the logarithmic scale at exactly four even departures: every primitive four-departure window has reduced denominator $\gg_\epsilon 3^{(3/4-\epsilon)B}$ for each $\epsilon>0$, where $B$ counts odd inputs. This does not bound the occurrence of such windows along a single orbit. [Sharp four-defect bound](../research/first-descent.md#sharp-cancellation-bound-for-primitive-four-defect-windows)

For any fixed prime number of even departures, every nonrepeated window has nearly full rational denominator, $\gg_{\ell,\epsilon}3^{(1-\epsilon)B}$. The proof uses the prime cyclotomic relation, not a bound uniform in window size. [Prime-window bound](../research/first-descent.md#prime-numbers-of-even-departures-retain-the-full-denominator)

A positive orbit cannot eventually repeat a fixed parity word followed each time by an all-odd run whose length grows by the same positive increment. A published two-adic irrationality estimate also gives an effective square-root-logarithmic bound on the number of such packets from a fixed start. Multiple growing slots are not covered by the single-point estimate. [Infinite-packet obstruction](../research/first-descent.md#a-single-growing-odd-corridor-per-packet-cannot-persist) A uniform version forces at least logarithmically many deviations from any fixed arithmetic schedule when run lengths are at most linear on the even-departure clock. [Deviation bound](../research/first-descent.md#uniform-bound-on-arithmetic-stretches-even-when-the-first-length-varies)

On a bounded-record-gap escape, the real height normalization must be transcendental if there are record windows covering a positive fraction of the preceding odd clock and having subexponential proxy denominators. This follows from a mixed real, binary, and ternary Subspace Theorem bound. The two-slot sectioning test and bilateral reflection do not reduce a genuinely alternating arithmetic schedule to one value. [Normalization barrier](../research/first-descent.md#a-conditional-denominator-barrier-from-the-real-orbit-normalization) · [Two-slot obstruction](../research/first-descent.md#exact-obstruction-to-a-two-slot-one-value-reduction) A fixed-rational-shadow version needs only positive lower exponential drift, not bounded record gaps. [Drift bound](../research/first-descent.md#fixed-rational-shadows-under-supercritical-drift-without-bounded-record-gaps)

For genuine successive tail minima of an escaping orbit, a two-log bound and disjoint block budgets give a power saving in the count of excursions confined below a fixed multiple of their starting height. Mismatch bands pay a stronger cost from the correction alone. Close endpoints do not imply such confinement for a finite segment, even with a logarithmically long rising continuation after the return. [Clock bounds and excursion control](../research/first-descent.md#a-clock-cost-for-confined-excursions-between-tail-minima)

## A smaller-start merger as an induction witness

Among the 226 depth-12 survivors, 82 entire binary classes admit a merger with a smaller positive start using Hercher’s odd-run identity or Angeltveit’s path-merger sieve within twelve shortcut steps. The initial modulo-9 preimage rule reduces the remaining set to 720 mixed classes modulo 36,864. A possible least nonconvergent start lies in this residual set. A proof still needs an orbit-specific descent or smaller-start merger for each remaining start. There are positive starts with arbitrarily many increasing complete blocks of length three. A fixed pair of merger time limits also fails. For every $H$, a positive start with $n\equiv-1\pmod{2^H}$ and $n\equiv1\pmod{3^H}$ has no positive $m<n$ with $T^a(n)=T^b(m)$ for $a\le H$ and $b\le a+H$. [Written argument and replay](../research/descent-or-merger.md) · [Obstruction to fixed merger horizons](../research/bounded-merger-obstruction.md) · [Prior-art review](prior-art/README.md)

On the all-odd-prefix classes with $n\equiv r\pmod{3^B}$, $r=0,1,3$, a smaller-start merger at original clock $a$ needs at least $a+B+1$ incoming odd departures, with no bound on the incoming clock. The residue-three case occurs in the depth-12 residual set. [Odd-budget obstruction](../research/bounded-merger-obstruction.md#a-lower-bound-on-incoming-odd-departures-with-no-incoming-clock-limit)

A protected ternary lift can also carry the obstruction past a halving. For the shortcut prefix $O^kEO$, twelve certified shadow sites give residual families whose mergers at clock $k+2$ need at least $k+B+2$ incoming odd departures when the lift matches $B$ ternary digits of the shadow. The bound can grow at fixed ternary valuation. [Argument and census](../research/bounded-merger-obstruction.md#one-odd-departure-after-the-first-halving)

Four later mergers bypass the protected sites while the original orbit is still above its start, giving exact witnesses on finer binary subclasses. For the 927 lift the later witness needs five incoming odd departures. [Affine certificates](../research/bounded-merger-obstruction.md#later-mergers-bypass-four-protected-sites)

For the parent $927\bmod4096$, a depth-18 screen closes 53 of 64 binary children. Among mixed lifts of the other eleven children, any smaller-start merger by original clock 18 in the 1,419 classes with no witness under that budget requires at least six extra incoming odd departures. At budget six the expanded screen leaves 4,180 classes needing at least seven extra odd departures. The incoming shortcut clock is not restricted. A selector $n\equiv31\bmod128,\ n\equiv60\bmod81$ gives an explicit smaller visitor and intersects 21 of the original retained binary parents. [Exact limits and replay](../research/bounded-merger-obstruction.md#binary-siblings-and-the-incoming-count-frontier-of-residue-927)

Research Station paper 178 gives a progression of starts whose third iterate meets the 41st iterate of a smaller start. The progression occupies one finer subclass in each of 113 of the 720 residual classes. At the initial example, 158079, a census of all smaller starts gives an exact first merger time of three. [Derivation and replay](../research/descent-or-merger.md#a-three-step-merger-with-a-long-path-from-the-smaller-start)

For a different induction, allow a visit to $7\bmod8$ or $4089\bmod4096$ as an alternative to descent or a hit on 1. Some event then occurs within 29 shortcut steps for every start. The bound is sharp. An orbit may qualify by visiting a marked class while still above its starting value. [Derivation and witness](../research/first-descent.md#a-sharp-29-step-bound-when-two-residue-visits-count)

A smaller-start merger also transfers the stronger infinite coefficient condition if the smaller start's incoming prefixes all expand and its final coefficient dominates the original prefix's coefficient. Two ternary progressions are thereby excluded from the least coefficient-safe start, should one exist. Extending this to arbitrary such starts is open. [Transfer lemma and two parity words](../research/descent-or-merger.md#a-merger-that-transfers-a-positive-prefix-coefficient)

The incoming path need not expand before a merger. If the path from a smaller visitor has some value $r$ with $r$ times its remaining multiplicative correction below the original start, a finite prefix minimum gives a smaller coefficient-safe seed. The tail estimate makes this automatic for a sufficient sublinear height gap, and the existing five-even crest witness certifies a third progression. An orbit-specific witness for the remaining candidates is open. [Finite certificate and height-gap bound](../research/descent-or-merger.md#transferring-coefficient-safety-using-only-a-merger-and-a-height-gap)

For a hypothetical least coefficient-safe start, every ordinary smaller-start merger with both clocks at most 44 is an exclusion, even if the incoming prefix contracts. This transfers the existing depth-12 and ternary screens (169,056 remaining coarse classes) and the documented 3-step/41-step witness. It does not bound the clock needed for any remaining start. [Bounded-clock conversion](../research/descent-or-merger.md#reusing-bounded-clock-merger-certificates-for-coefficient-safety)

An exact capped merger screen over all 144 retained binary parents reduces the coarse count from 169,056 to **159,894** classes modulo $4096\cdot2187$. It allows original clock up to 12 and seven extra incoming odd steps; the affine bound limits the incoming clock to 23. This is a union relative to the coarse baseline, overlapping some previously recorded selectors, not coverage of the survivors. [Congruence proof and replay](../research/descent-or-merger.md#early-merger-screen-at-seven-extra-odd-departures)

One protected mixed class has a large initial rise followed by eight locally shrinking complete blocks, all still above the original start. No smaller visitor by any of its first 29 original clocks can arrive with only seven extra odd departures, even with an initially unrestricted incoming clock. This extends the obstruction to locally contracting blocks, not to the entire orbit. [Exact class and replay](../research/bounded-merger-obstruction.md#seven-extra-odds-still-fail-after-eight-shrinking-blocks)

A dyadic shadow supplies a uniform result for the retained 927 parent: for each $K,H\ge6$, an explicit infinite progression stays above its start through clock $12+H$ and every smaller-start merger there needs more than $K$ extra incoming odd departures. There is no incoming clock cap. [Proof and small-orbit replay](../research/bounded-merger-obstruction.md#a-dyadic-shadow-protects-this-corridor-at-every-prescribed-surplus)

After that protected tail, the following halving run gives direct descent on explicit subprogressions. Its exact relative density at fixed tail length depends on the halving threshold; it tends to zero for longer tails. [First-fall criterion](../research/bounded-merger-obstruction.md#direct-descent-immediately-after-the-protected-tail)

Two deeper binary lifts of the shrinking-run construction first descend at clocks 43 and 45. On the ternary class modulo $3^7$, the first smaller merger with at most seven extra odd departures occurs exactly at that descent; on a sublift modulo $3^{29}$ the same result holds for 29 extra. This does not exclude visitors outside the stated budgets. [Exact lifts, proof, and replay](../research/bounded-merger-obstruction.md#two-long-shrinking-run-lifts-with-a-sharp-first-merger-clock)

Two neighboring shrinking-run lifts instead have smaller visitors at clocks 68 and 47, before first descents at clocks 69 and 53 respectively. Both use a one-step odd predecessor, with exact earlier exclusion under the seven-extra-odd budget; in the second lift the target itself is odd. [Neighboring lifts](../research/bounded-merger-obstruction.md#neighboring-lifts-acquire-a-visitor-before-strict-descent)

For the protected 927 corridor, two or more post-tail halvings always give a smaller-start merger by Hercher's local identity. The one-halving obstruction survives the next odd departure, but a later paired-word screen certifies 6,882 of 65,536 binary subclasses of that branch. An exact protected lift rules out universal equal-clock synchronization of this restart pair. [Argument and reproducible coverage](../research/bounded-merger-obstruction.md#smaller-sources-after-the-first-falling-run-of-the-927-corridor)

An odd near-height target with a one-step smaller visitor can only follow an odd Syracuse valuation at least three. Explicit parity words force the first such visitor arbitrarily late while making it precede strict descent by an independently unbounded number of steps. Thus neither a fixed clock nor local shrinking alone forces the useful return. [Valuation gate and exact construction](../research/descent-or-merger.md#the-one-step-visitor-requires-the-right-odd-return-valuation)

Along a prefix with isolated even departures and no descent, a reverse visitor that deviates from the original path needs at least five doublings after the deviation. For the protected start class in the proof this excludes incoming clocks below 15 at odd-departure targets and below 17 after a halving, even through arbitrarily many shrinking blocks. [Detour lemma and scope](../research/descent-or-merger.md#a-five-even-cost-for-bypassing-a-valuation-1-or-2-prefix)

The one-halving 927 branch also has a ladder of smaller affine sources. Three suffice to exhaust the balanced ladder's 16-clock certificates (7,067 binary classes); one exact lift defeats all its ladder arms at every simultaneous balanced clock. Leen's counted absorption gives a before-descent density bound but no pointwise guarantee. [Ladder, replay, and scope](../research/bounded-merger-obstruction.md#smaller-source-ladder-on-the-one-halving-branch)

On a protected 927 progression, none of the fourteen ladder sources can enter the entire pre-descent window within a growing incoming delay, even with unequal clocks. The bound comes from an exact crossing check followed by a long alternating shadow. A second exact shadow reduces fourteen actual continuations to three along a sparse sequence. [Unequal-clock bound](../research/bounded-merger-obstruction.md#unequal-clock-delay-for-all-fourteen-ladder-sources)

For the resulting three-path bank, the actual exponent residues give an exact early selector for the upper pair, and every fixed deadline misses infinitely many starts even when the paths may meet at different clocks. [Actual-digit selector and obstruction](../research/bounded-merger-obstruction.md#actual-digits-of-the-three-continuations)

A non-ladder source on a different protected 927 lift has sharp one-even cost, first meeting at clock 48 on the residual ternary classes. In contrast, the opposite-phase reference has no pre-descent merger even at incoming cap 24. [One-even witness and stronger exclusion](../research/bounded-merger-obstruction.md#another-one-halving-family-has-sharp-one-even-cost)

Copying a single actual orbit window reconstructs the clock-48 witness, but cannot find any smaller pre-descent source on the mixed 927 reference, even using its whole eventual orbit. The exclusion lifts to arbitrarily long actual prefixes although the mixed visitor persists. [Native-word test and obstruction](../research/bounded-merger-obstruction.md#reusing-a-single-actual-orbit-window)

On the mixed 927 reference the exact minimum is four concatenated native windows from the whole orbit, or five from the part observed by first descent. Both minima hold on a specified growing-prefix family. [Complete bank search and transport](../research/bounded-merger-obstruction.md#concatenating-native-windows-has-exact-cost-four-or-five)

On explicit 27 lifts, the minimum number of native windows needed before descent grows logarithmically with the start, despite a real clock-one visitor. The opposite-phase 927 reference also rules out four windows from its entire itinerary. [Unbounded copy cost](../research/bounded-merger-obstruction.md#unbounded-copy-cost-even-with-a-real-visitor)

Even with external windows from any verified library with maximum transient $M$, a visitor on the protected 27 lifts needs $R(M+1)$ proportional to the ternary depth for $R$ borrowed windows. Fixed contractive automata cannot cover these lifts. [External-bank bound](../research/bounded-merger-obstruction.md#finite-external-orbit-banks-also-have-a-growing-cost)

For one mixed 927 lift, seed ceiling 447 is exactly the first external library that gives a three-window witness. Ceiling 256 needs four windows; the opposite-phase reference still has none in four at ceiling 1024. [Exact external-bank thresholds](../research/bounded-merger-obstruction.md#a-sharp-external-bank-threshold-on-the-mixed-927-lift)

Removing any set of disjoint contractive parity blocks still leaves a growing required number of odd steps on the protected 27 lifts. Adjacent opposite-parity pairing gives exact minima six and twelve on two 927 families. [Uncancelled odd bounds](../research/bounded-merger-obstruction.md#uncancelled-odd-steps-after-contracting-blocks)

An unbounded bridge language admits a finite pointwise search under a fixed source threshold. It reconstructs the clock-48 visitor without supplied step or run caps. [Bridge algorithm and its scope](../research/bounded-merger-obstruction.md#a-complete-search-for-an-unbounded-bridge-language)

A two-sided search for the unbounded bridge language splits by final odd-run length and shares forward candidates across actual sites. The mixed 927 reference has a true visitor but no bridge-language visitor before descent. [Exact split and counterexample](../research/bounded-merger-obstruction.md#a-two-sided-search-for-actual-bridge-visitors)

In the band $3n/2\le y<27n/16$ with no earlier odd-only witness, a one-even visitor exists exactly at $y\equiv20\pmod{27}$. A new actual 927 cylinder hits it at clock 31, one step before first descent. [One-even gate](../research/bounded-merger-obstruction.md#a-sharp-one-even-gate-at-a-mixed-late-landing)

A [two-even landing gate](../research/bounded-merger-obstruction.md#a-sharp-two-even-gate-at-a-mixed-late-landing) characterizes the first shallow visitor in a mixed late height band. On a full 927 lift, 44 of 81 ternary classes first meet with that budget at clock 50; none of those admits one even before descent.

The [three-even landing classification](../research/bounded-merger-obstruction.md#six-three-even-gates-at-a-mixed-late-landing) leaves six exact residue gates after cheaper visitors are excluded. Two 927 lift families first meet within that budget at clock 34.

The [four-even height boundary](../research/bounded-merger-obstruction.md#four-even-gates-split-at-an-exact-landing-height) has 17 possible eight-odd rows and 24 nine-odd extensions. The same inverse prefix succeeds on one 927 trajectory and is too large on another, where its ninth odd inverse finishes the merger.

A [tail-spacing bound for residue collisions](../research/bounded-merger-obstruction.md#a-tail-spacing-obstruction-to-equal-budget-residue-collisions) forces same-budget colliding words to separate early or end with short odd tails. A raw terminal-layer collision shows why the next ternary digit must be preserved; the cheaper-witness screen remains collision-free through eleven evens.

The [first-divergence restrictions](../research/bounded-merger-obstruction.md#first-divergence-spacing-for-four-five-and-six-inverse-evens) rule out collisions with only three even departures left. Four remaining evens force a source gap of two; five or six give sharper tail bounds using the negative five-cycle.

A [cheaper companion theorem](../research/bounded-merger-obstruction.md#every-four-even-first-split-has-a-cheaper-companion) eliminates every collision that separates with four even departures left, independently of the full word length.

The [exact carry classification](../research/bounded-merger-obstruction.md#the-carry-classification-eliminates-five--and-six-even-first-splits) eliminates all screened first-divergence collisions with five or six even steps remaining. An analytic suffix bound constrains a surviving pair at every budget.

The [physical-tail comparison and small-height closure](../research/bounded-merger-obstruction.md#small-height-closure-for-ten-and-eleven-remaining-evens) eliminate screened collisions through eleven remaining even steps throughout the late two-tier band.

The [twelve-even first-divergence counterexample](../research/bounded-merger-obstruction.md#the-twelve-even-boundary-is-sharp-on-an-actual-clock-four-landing) is sharp: two fresh minimum-budget words first merge at clock four on one actual progression. The larger lower-tier source alone extends on one ternary class.

A [linear residue-width bound](../research/bounded-merger-obstruction.md#a-linear-bound-on-the-width-of-a-retained-residue-class) controls equal-cost candidates without treating the distinct future ternary guards as interchangeable.

A [minimum-even transfer lemma](../research/bounded-merger-obstruction.md#from-a-minimum-even-physical-merger-to-a-coefficient-safe-smaller-start) excludes a hypothetical least coefficient-safe start when a minimum-budget physical witness is outside a short height-gap window.

[Early sublog-budget mergers](../research/bounded-merger-obstruction.md#early-sublog-budget-mergers-suffice-without-a-landing-height-bound) transfer coefficient safety at large starts without a landing-height hypothesis; a pointwise supply of these witnesses remains open.

The [opposite 927 phase](../research/bounded-merger-obstruction.md#the-protected-927-path-excludes-forty-six-incoming-evens) excludes 53 incoming evens at every pre-descent clock. Fresh-branch compression and a first-hit trit bound give a sharper lift certificate.

An [explicit CRT family](../research/bounded-merger-obstruction.md#explicit-growing-prefixes-with-arbitrarily-many-protected-restarts) protects any prescribed finite number of growing one-halving restarts. The odd-run length and excluded even budget grow together; the infinite periodic parity limit is negative.

A [shortened final rise](../research/bounded-merger-obstruction.md#a-shortened-final-rise-protects-the-second-halving-too) preserves the obstruction even across a terminal second halving; exactly two old crests can occur at the signed cut.

An [arbitrary finite-suffix construction](../research/bounded-merger-obstruction.md#any-prescribed-finite-suffix-can-follow-a-protected-restart) extends this past every fixed fall length and to mixed words. Its odd lead-in and height reserve prevent smaller-start arrivals within a prescribed even budget; it says nothing about indefinite protection on one orbit.

A [second cut](../research/bounded-merger-obstruction.md#a-second-cut-removes-the-terminal-odd-cushion) removes that odd lead-in when the preceding rise is sufficiently longer: downward cuts then reduce to upward rays of the previous anchor.

[Equal rises suffice](../research/bounded-merger-obstruction.md#equal-rises-suffice-by-bounding-the-shadow-at-denominator-clearance) once the signed value is bounded at the exact instant its denominator clears. Three equal rises can protect an arbitrary specified finite suffix under the even cap.

[Two equal rises suffice through even cap 28](../research/bounded-merger-obstruction.md#two-equal-rises-suffice-through-even-cap-28). A negative-integer decoder leaves two possible scaled rays at the initial anchor, and exact arithmetic rules out contraction on both within the remaining budget.

The [two-rise cap now reaches 138](../research/bounded-merger-obstruction.md#two-equal-rises-suffice-through-cap-138). A forward check from the finitely many possible smaller shadow sources removes the even cap on the two scaled formal rays, leaving a new negative-decoder candidate at cap 139.

[Cap 141](../research/bounded-merger-obstruction.md#the-first-offset-collision-rules-out-the-new-cuts-through-cap-141) follows by excluding the first offset collisions required by the two newly admitted second cuts.

The finite cap gates are superseded by a [two-rise theorem for every finite cap](../research/bounded-merger-obstruction.md#two-long-rises-protect-a-prescribed-suffix-at-every-finite-even-cap). The scaled cut is compared to its unscaled reference; a single rise instead has an exact equal-offset visitor criterion.

The [first-rebound rational criterion](../research/descent-or-merger.md#an-exact-rational-criterion-for-first-rebound-mergers) classifies every equal-offset surplus at the first odd step after a fall. For each surplus above one, there is at most one exact falling length. A fixed exceptional orbit is not known to encounter any qualifying block.

The [reciprocal budget for equal offsets](../research/descent-or-merger.md#equal-offset-companions-need-a-low-return-or-a-reciprocal-budget) shows why waiting for longer rebounds does not yield a fixed-start selector. Pure falls must return below the original threshold to the power $\log_2 3$; arbitrary suffixes spend a positive reciprocal budget.

[Mixed offsets 2 and 4](../research/descent-or-merger.md#mixed-deficits-2-and-4-produce-new-smaller-visitors) give exact smaller visitors on additional lifts of the original depth-12 residual classes. Two explicit families merge with $n-4$ at the same clock, via the reflected negative-five cycle.

The [negative-cycle phase identity](../research/descent-or-merger.md#other-negative-cycle-phases-give-fixed-gap-visitors) gives more fixed-gap cylinders, including one that merges with $n-16$ at clock 40. It does not prove a pointwise supply of such cylinders.

A [shorter phase prefix](../research/descent-or-merger.md#a-shorter-negative-cycle-prefix-gives-a-half-size-mixed-visitor) gives a half-size visitor at clocks 30 and 29 on another binary cylinder.

The [mixed rebound trichotomy](../research/descent-or-merger.md#mixed-pure-falls-and-rebounds-have-a-rational-entry-trichotomy) gives a finite decision up to the clearing of an odd denominator and a bounded integer follow-up. A rational zero gives an explicit local visitor $(y+1)/256-5$ during an 80-halving fall.

A [two-adic run bound](../research/descent-or-merger.md#late-fixed-threshold-phase-mergers-need-many-alternating-runs) shows why a fixed fall/rebound stencil cannot produce late visitors below a fixed threshold with bounded negative phase deficits. Such a mixed suffix must cross a growing number of runs.

The [two-phase construction](../research/descent-or-merger.md#phase-locking-delays-a-prescribed-smaller-merger-across-arbitrarily-many-runs) gives prescribed smaller pairs meeting only after arbitrarily many alternating runs in the larger-clock metric. These vary the starting integer and do not force a merger on a fixed orbit.

The [negative-five exit census](../research/descent-or-merger.md#the-five-cycle-exit-has-exact-counted-coverage-but-no-uniform-deadline) counts exact synchronized witnesses on each exit phase; a repeated signed carry leaves positive lifts unresolved at every fixed synchronized deadline.

On phase 1, a [physical inverse bound](../research/descent-or-merger.md#the-phase-1-second-exit-forces-more-than-n1-evens) rules out every smaller visitor to the second exit halving with at most $N+1$ incoming evens, even at unequal clocks.

The [next phase-1 boundary](../research/descent-or-merger.md#two-later-phase-1-sites-and-the-first-extra-budget-residue) classifies four consecutive physical sites at budgets $N+2$ and $N+3$. A further even opens exactly one extra shifted-start class modulo 9 at all four sites. At the second halving, a smaller arrival avoiding the original start exists at the larger cap exactly when $9\mid n+1$.

At two extra evens, the [four-site modulo-81 classification](../research/descent-or-merger.md#two-extra-evens-give-an-exact-modulo-81-classification) distinguishes ordinary smaller arrivals from those bypassing the original start. For the second halving, [every fixed excess has an effective finite sieve](../research/descent-or-merger.md#every-fixed-excess-even-budget-has-a-finite-phase-1-sieve), with a lower period threshold that depends on the excess.

Two [ternary shadow exclusions](../research/descent-or-merger.md#two-distinct-ternary-shadows-block-larger-phase-1-budgets) at the second halving give a whole residual class with no smaller arrival through budget $N+18$, and a different class with no arrival avoiding $n$ through $N+23$.

On the minus-seven residual class, the [twelve-rebound extension](../research/descent-or-merger.md#twelve-later-rebounds-preserve-the-minus-seven-exclusion) protects all 37 consecutive sites starting at the second exit halving, allowing one more incoming even per original rebound period. The dyadic classification introduces exactly one additional cycle terminal.

The [all-length terminal classification](../research/descent-or-merger.md#the-two-cycle-terminals-are-the-only-ones-at-any-rebound-length) shows that no new cycle or zero tag appears at later rebounds. Signed first hits reduce the proof to 724 seeds. For a positive start it protects every site of an arbitrarily prescribed finite rebound window under the stated cofactor congruences and even cap.

At the forced negative-five break, the [first switched-step classification](../research/descent-or-merger.md#the-first-parity-break-opens-exactly-two-low-budget-exit-clocks) gives two exceptional clocks, 2 and 17. For the other clocks, [one more departure](../research/descent-or-merger.md#one-more-departure-preserves-the-residual-exit-obstruction) stays above the start and introduces no smaller visitor at the budget enlarged by the actual added even count. The new inverse words at clocks 8 and 9 reach an already protected root. Higher budgets and later departures remain open.

A [third departure](../research/descent-or-merger.md#the-third-departure-gives-sharp-mergers-at-clocks-six-and-sixteen) does give smaller starts on two new suffixes: clock 6 with EEO needs exactly 7 incoming evens, and clock 16 with OEE needs exactly 12. Removing eleven-step signed loops reduces the alternate-tag classification to a finite search. Other physical terminal roots remain to be checked.

For residual nonzero cycle tags with exponents 3–8, the [post-agreement cut predicate](../research/descent-or-merger.md#a-finite-cut-predicate-after-the-signed-cycle-loses-agreement) reduces the full remaining inverse cap to a finite normalized residue problem, uniformly in large (N). Removing repeatable signed loops bounds the entrance description; at most 80 odd inverses after the cut suffice. The full predicate has not yet been evaluated.

One [physical cut continuation at clock 3](../research/descent-or-merger.md#a-physical-continuation-pays-at-clock-three-on-a-finer-cofactor-class) pays for the EEO suffix on a finer cofactor residue with $N+20$ incoming evens, one below its cap.

The [exact clock-0/3 cofactor classification](../research/descent-or-merger.md#exact-cofactor-classification-at-clocks-zero-and-three) excludes the EEO branch at clock 0 within cap and finds exactly 187 of 59,049 permitted residue lifts at clock 3, with minimum incoming even costs $N+19$ (81), $N+20$ (63), or $N+21$ (43). The unevaluated tags lie on other suffixes or clocks.

The [complete third-departure classification](../research/descent-or-merger.md#complete-capped-classification-at-the-third-residual-departure) closes all residual suffixes at this depth under the stated cap. Clock 1 has a sharp whole-class merger; clocks 5, 6 (EOO) and 13 each admit 925 of 59,049 allowed cofactor lifts, with exact minima. Clock 6 (EOO) and clock 13 share the same residue set and differ by three even steps.

At every phase-zero parity break with suffix EEE, [both fourth letters admit a smaller visitor](../research/descent-or-merger.md#both-fourth-letters-pay-after-the-phase-zero-eee-exit). This follows from two explicit persistent signed tags; minima and other fourth-letter suffixes remain open.

The [fourth-departure classification after long locks](../research/descent-or-merger.md#exact-fourth-departure-minima-after-long-locks) handles every suffix for $t\ge37$ at the stated cap. Exactly EEEE and EEEO in phase zero and EOEE in phase two pay, with sharp costs. The signed census isolates 139 nonpersistent hits at $t\le36$; the physical proof also closes two of those short-clock cells.

The [complete short-clock fourth-departure census](../research/descent-or-merger.md#complete-fourth-departure-census-at-short-clocks) adds all 296 cells through clock 36 under the stated cap: 61 pay on every compatible cofactor, 13 on a strict subset, and 222 do not pay. One conditional cell has exactly one paying lift modulo $3^{27}$. The long and short classifications together cover the four-departure horizon, not later original sites.

At the fifth departure, a [new signed-zero target](../research/descent-or-merger.md#a-fifth-departure-zero-target-opens-a-late-merger) gives a smaller visitor on the entire stated EEEEO shell at lock clock 302, where the fourth departure at EEEE is protected. The signed cycle cutoff does not handle this zero target.

A [forced-predecessor filter for the fifth even departure](../research/descent-or-merger.md#a-forced-predecessor-filter-for-the-fifth-even-departure) transfers 198 short-clock classifications exactly, including 137 exclusions. It leaves eight long-clock suffixes with an alternative odd parent, and extends to a whole run of halvings by an exact minimum over the alternating odd alternatives.

The [long-lock fifth-departure classification](../research/descent-or-merger.md#nine-whole-class-fifth-exits-and-the-isolated-signed-zero-case) gives nine whole-class suffixes with exact minima for $t\ge75$ and excludes all other suffixes at the stated cap except the absorbing-zero EEEEO branch in phase two. All long fifth-even cases are now classified. At clock 302 the EEEEO witness has sharp cost 142.

The absorbing EEEEO branch also pays at [clocks 107 and 110 via a negative exponent](../research/descent-or-merger.md#negative-exponents-pay-at-absorbing-target-clocks-107-and-110), with sharp costs $N-202$ and $N-201$. The signed first hit is rational before denominator clearance.

The [long absorbing EEEEO criterion](../research/descent-or-merger.md#the-long-absorbing-branch-has-cofactor-independent-exact-costs) proves exact costs from signed first-zero even counts, independent of the cofactor. It exhausts 375 phase-two clocks through 1200, with 16 paying and 359 excluded under cap. From clock 86 the signed first-hit duration need not be checked separately. Unboundedness is exactly an infinitude problem for the signed first-zero power seeds.

The [short-lock fifth-site classification](../research/descent-or-merger.md#exact-short-clock-fifth-site-merger-costs) gives exact capped merger minima on all 1,200 short clock/suffix cells: 286 whole-class, 29 cofactor-dependent, and 885 excluded. The two formal fractional tags fail actual third-power divisibility and do not transfer.

The [forced sixth even predecessors](../research/descent-or-merger.md#transport-to-the-forced-sixth-even-predecessors) transfer exact costs on 775 short cells; the remaining 425 have an odd alternative parent.

The [short sixth-even alternate-parent census](../research/descent-or-merger.md#exact-short-sixth-even-costs-with-an-alternate-parent) classifies the remaining 425 cells and opens 128 previously empty cells. All 1,200 short sixth-even cells now have exact capped minima: 411 whole-class, 32 partial, 757 excluded. The alternate branch has no absorbing target, so the next case is the long-clock nonzero cutoff.

The [long sixth-even classification](../research/descent-or-merger.md#five-new-long-clock-sixth-even-mergers) adds five whole-class alternative-parent families to nine inherited families, and one inherited absorbing branch remains conditional on its clock. The sixth-odd doubling-ray formula is exact, but the non-original parents still need comparison.

The [short sixth-odd classification](../research/descent-or-merger.md#exact-short-sixth-odd-costs-from-the-doubling-ray-alternatives) opens 77 previously empty cells, with exact capped minima on all 1,200 short sixth-odd cells: 364 whole-class, 28 partial, 808 excluded. Three phase/suffix pairs have absorbing targets that must be handled separately at long clocks.




At the [first unlocked departure](../research/descent-or-merger.md#the-first-parity-break-opens-exactly-two-low-budget-exit-clocks), only clocks 2 and 17 of the locked continuation open smaller arrivals within the indicated growing budget; their exact minimum even counts are $N+1$ and 12.

[Small-even deficit bounds](../research/descent-or-merger.md#positive-mixed-deficits-first-open-after-five-evens-on-an-isolated-restart) show an isolated first halving needs at least five original evens before any positive mixed integer cut in a same-length suffix. Five is attainable arithmetically; the cut's smaller ancestry is separate.

The [negative-five trit cost](../research/descent-or-merger.md#the-negative-five-deficit-has-an-optimal-trit-clearing-cost) is exactly one doubling per two odd inverses; in the odd case the smaller source can occur before the matching trits are exhausted.

The [terminal decoder](../research/descent-or-merger.md#the-terminal-decoder-for-a-longer-odd-rebound) decides whether a given fall and surplus can work anywhere during a continued odd rebound.

Two distinct 927 continuations have an [identical shallow ternary profile](../research/bounded-merger-obstruction.md#full-ternary-profile-of-the-two-clock-34-families): the first budget-three arrival occurs at clock 34 on 383 of 729 classes, with different inverse words.

On an actual 927 lift, one shrinking string interspersed with an arbitrary bridge cannot give a smaller visitor, but two suffice, first at clock seven. [Exact two-string separation](../research/bounded-merger-obstruction.md#two-separated-shrinking-strings-can-be-necessary)

A fixed number of reverse odd runs admits an exact finite search with unrestricted even and odd counts. The opposite-phase reference has no pre-descent visitor with at most five such runs. [Height caps and exact replay](../research/bounded-merger-obstruction.md#a-finite-search-with-a-fixed-number-of-odd-runs)

On the explicit 27 lifts with a real visitor at clock one and first descent at 59, the minimum number of incoming odd runs before descent tends to infinity. A fixed-root $S$-unit argument gives this for each fixed cap, with ineffective onset. The same phenomenon holds on a second explicit family with first descent at the optimal odd-start clock two. On that last family the least start admitting one run is doubly exponential in the protected ternary depth. The concrete 927 mixed witness requires exactly seven odd runs. [Full-window run obstruction](../research/bounded-merger-obstruction.md#unbounded-odd-run-cost-with-a-genuine-first-step-visitor)

Changing only the odd cofactor of a ladder seed cannot repair the balanced restart within the uniform before-descent window: every nonzero shift exceeds the largest possible parity-offset correction. [Exact obstruction](../research/bounded-merger-obstruction.md#a-cofactor-shift-cannot-fill-the-missed-classes-in-the-same-safe-window)

The low-valuation detour bound strengthens to **nine** inverse doublings on the protected ternary class. The exact affine closure includes paths that reach the original-start boundary; a positive parity cylinder realizes nine doublings, and its forced-halving target realizes ten. No incoming clock cap is needed for the lower bound. [Proof, exact replay, and sharp family](../research/descent-or-merger.md#nine-inverse-doublings-are-necessary-and-sharp-on-protected-low-valuation-paths)

The sharp nine-even detour can be repeated to give arbitrarily small visitors without increasing its even cost. Every finite expanding low-valuation prefix admits such a refinement, but that does not force the word along a fixed orbit. A precise height gate specifies when the same certificate transfers coefficient safety. [Repeatable word and remaining implication](../research/descent-or-merger.md#the-sharp-detour-repeats-without-spending-another-doubling)

The repeatable nine-even visitor cannot be smaller once its anchor reaches $x+7\ge2(n+1)^{3/2}$. On an escaping orbit this cuts off the rule after a finite initial portion. With the core unchanged and the incoming extension all odd, the prepended blocks must be powers of OEO. [Height barrier and fixed-point proof](../research/descent-or-merger.md#the-repeatable-rule-has-a-finite-height-range-on-an-escaping-orbit)

A mixed incoming word gives a clock-42 smaller visitor on 927 lifts missed by every short balanced ladder arm. A different explicit progression first descends at clock 165 and has no earlier smaller visitor using at most twenty incoming evens. The latter uses an exact ternary precision and a separate affine slope gap. [Two certificates and limits](../research/bounded-merger-obstruction.md#a-mixed-visitor-at-the-restart-and-a-twenty-doubling-obstruction-on-a-different-lift)

For a coefficient-safe start $n$, a merger with any incoming vertex $r<n$ transfers safety below $n$ if its remaining odd count $q$ satisfies $6q+1<21(n-r)$ (also if $q=0$). Both clocks and the meeting height may be arbitrary. The clock-42/61 mixed progression transfers in full; finding a qualifying merger on each actual orbit remains open. [Additive bound and mixed witness](../research/descent-or-merger.md#an-additive-odd-budget-bound-for-transferring-coefficient-safety)

A second transfer bound charges less than one unit per incoming odd run, regardless of its length. The run cost must fit the height gap; supplying the incoming path on a fixed orbit remains open. [Run bound and sharpness](../research/descent-or-merger.md#long-odd-runs-spend-less-than-one-unit-of-the-height-gap)

Every hypothetical escaping coalescence class has a minimum of its asymptotic normalized height. At such a start, every visitor has terminal coefficient at most the original prefix coefficient, even if the visitor is physically larger. Eliminating these minima by strict slope witnesses would exclude unbounded orbits. Counted ties with both branches expanding first occur at clock 34, so finite prefix expansion does not imply uniqueness. [Reduction, obstruction and replay](../research/descent-or-merger.md#a-minimum-asymptotic-height-in-an-escaping-coalescence-class)

An inverse slope minimum can drop by an arbitrary factor inside any fixed unit residue. An odd-first rule and every fixed incoming odd budget can miss a strict slope witness even at original clock one. On a fixed escaping start, no bounded number of incoming odd runs can give strict witnesses at arbitrarily late sites. [Proofs and pointwise gap](../research/descent-or-merger.md#inverse-slope-minima-are-not-controlled-by-finite-ternary-precision)

Pulling the mixed visitor back through its common suffix gives a clock-ten identity on three retained binary parents. For the shared 198-mod-729 class, an exact selector decides the ten-even incoming budget on all ternary lifts: eight of 729 refinements have a witness and 721 do not. [Complete bounded-cost selector](../research/bounded-merger-obstruction.md#the-exact-clock-ten-selector-at-ten-incoming-evens)

Every fixed incoming-even budget also misses an explicit deeper ternary progression in the same 927 parent, at clock ten. The base start 927 has no smaller visitor at that site under any budget, so a universal proof has to move the site. [All-budget obstruction](../research/bounded-merger-obstruction.md#every-fixed-even-budget-misses-some-of-that-same-parent)

For the 927 parent, clock 11 only carries forward clock-10 witnesses. The genuinely new branch at clock 12 has no smaller visitor with up to twelve incoming evens. Among the 721 old ternary misses, clocks 13–16 add no pre-descent visitors with up to eleven evens; four binary children modulo $2^{16}$ still lie above their start at clock 16. On the eleven known depth-18 residual children, the same budget still fails at clocks 17–18. [Exact detour and budgets](../research/bounded-merger-obstruction.md#later-sites-with-small-even-budgets)

A one-halving 927 lift that defeats the short balanced ladder has a fresh odd predecessor at clock 38, two steps before its first descent. Its entire binary cylinder inherits the merger, and on a narrower ternary lift no earlier visitor uses at most twenty incoming evens. [First-departure rule and exact class](../research/bounded-merger-obstruction.md#a-fresh-zero-even-merger-at-clock-38)

In contrast, a second one-halving cylinder has an exact minimum of ten incoming evens for a smaller visitor anywhere before its first descent at clock 111. [Odd-only obstruction](../research/bounded-merger-obstruction.md#an-entire-mixed-visitor-cylinder-has-no-odd-only-visitor-before-descent)

In the 27 binary cylinder the minimum incoming even count for any pre-descent visitor is unbounded, even on explicit progressions with first meeting at clock one and first descent at clock 59. On the constructed representatives that minimum grows logarithmically with the start. An exact eight-odd bridge shortens the ternary refinement. [Unbounded cost construction](../research/bounded-merger-obstruction.md#unbounded-even-cost-before-a-fixed-first-descent)

## Binary weight of a least counterexample

Every positive start greater than one with at most nine ones in binary descends within 634 shortcut steps. There is a unique maximizer. Mahler evaluated weights through eight. We completed the 11,713,071 candidate trajectories that his paper counted at weight nine. A least counterexample must therefore have **at least ten ones**, at unrestricted bit length. [Argument, extremizer and replays](../research/first-descent.md#first-descent-for-starts-with-nine-ones-in-binary) · [Sources](prior-art/stopping-times.md#the-weight-nine-frontier)

Every start with exactly ten ones and at least six ones in bits 0–11 descends within 563 shortcut steps, with no bit-length cap. A least counterexample of weight ten must therefore have at most five ones in those bits. [Argument and replay](../research/first-descent.md#first-descent-for-ten-one-starts-with-six-low-ones)

Every positive start greater than one with at most ten binary ones strictly descends within **818 shortcut steps**, with no bit-length cap. The weight-ten extremizer is unique and also gives the sharp ordinary and Syracuse clocks of 1,334 and 516. A least counterexample must have **at least eleven** ones. [Full weight-ten argument and replay](../research/first-descent.md#first-descent-for-starts-with-ten-ones-in-binary)

At weight eleven, at least five ones in positions 0–11 imply descent by 769 shortcut steps. Only parents 27 and 71 modulo 4096 remain for strict descent. The least-counterexample condition and a finite merger screen leave 504 children at depth 22. [Proof and replay](../research/first-descent.md#five-low-ones-at-weight-eleven-and-the-two-parent-refinement)

Guale and Vielma’s Question 5.4 has an affirmative converse: connectedness of the prime spectrum in their specified topology is equivalent to Collatz convergence. Question 5.5 follows from a general property of the functional topology. The connectedness itself is open. [Argument and earlier sources](../research/functional-topology.md)

## Results for open Left to Solve hypotheses

Leen’s odd-shell hitting-time law already implies the open dyadic-shell hypothesis in Oceanswave’s reduction. Research Station paper 202 gives a family satisfying two additional congruences. Lau’s independent predecessor count gives many odd convergent starts in a factor-32 interval. Two inverse odd steps move them into any sufficiently large dyadic interval $[X,2X)$, with at most three input starts per output. This proves the board’s dyadic-shell hypothesis, including the requirement that one positive proportion works for all sufficiently large shells. The remaining harmonic-disagreement bound, combined with Mazur’s fixed-target theorem and the board’s proved rigidity statement, is equivalent to the full Collatz conjecture. Rhin’s classical logarithmic-form bound also implies the board’s explicit $(\log2,\log3)$ inequality. [Individual statements, proofs, and finite-prefix replays](../research/left-to-solve-hypotheses.md)

Using Lau’s fixed-target bound, every residue modulo $2^k$ contains at least $X^{3/4}$ starts below or equal to $X$ reaching any fixed target prime to three, for sufficiently large $X$ and uniformly when $3^k\le(\log_2 X)/4$. If an exceptional orbit exists, this gives both basin colors in each such class. It does not control the paired comparison at $x$ and $9x-1$ on the shared parameter of the mixed-triple test. [Transport proof and remaining step](../research/left-to-solve-hypotheses.md#fixed-target-predecessors-in-every-short-parity-cylinder)

Even allowing both forward shortcut prefixes to have any lengths bounded by a common $H$, the two arms $x$ and $9x-1$ can land on fixed opposite-color dyadic rays for only finitely many $x$. A comparison proof using inverse transport therefore needs genuinely new odd branches or orbit-dependent clocks. [Bounded-prefix obstruction](../research/left-to-solve-hypotheses.md#bounded-shortcut-prefixes-do-not-repair-the-two-ray-transport)

If a positive orbit avoids 1, almost every ray in every dyadic interval meets infinitely many mixed cells, but at zero frequency. The first mixed descendants must have total relative length one. Showing a strict deficit in even one interval suffices for Collatz. [Proof and remaining step](../research/left-to-solve-hypotheses.md#a-first-mixed-covering-criterion-on-any-dyadic-interval)

Direct short merger certificates leave infinitely many unresolved cells on almost every dyadic ray, even with independent clocks of order $(j\log j)^{2/3}$ at depth $j$. Their two outer orbits already meet. The result concerns finite certificates, not basin labels. [Proof and remaining gap](../research/left-to-solve-hypotheses.md#sublinear-merger-clocks-leave-almost-every-ray-with-unresolved-cells)

Either orientation of actual mixed triples, by itself, must cover almost every ray in every dyadic interval if there is an exception. One strict one-sided coverage deficit would suffice for Collatz. [Oriented proof and finite-depth bound](../research/left-to-solve-hypotheses.md#one-orientation-alone-must-cover-every-interval)

An inverse logarithmic rotation places a predecessor of any unit target up to $\sqrt X$ in every fixed binary class within $O(X(\log X)^{-1/14})$ of $X$. This locates each color separately, not jointly. [Construction and gap](../research/left-to-solve-hypotheses.md#constructive-short-window-predecessors-in-every-fixed-binary-class)

For an exact opposite-label pair $(x,9x-1)$, two polynomially smaller odd cores require a logarithmic budget in the larger clock and the odd-count gap. Independent short-window rounding cannot produce that pair. [Determinant bound and scope](../research/left-to-solve-hypotheses.md#an-odd-rank-budget-for-exact-alignment-of-two-short-window-constructions)

Across all clocks the paired inverse return operator contracts ternary Haar mean by at least $1/64$ per generation. Finite odd budgets transfer to ordinary seed counts; a bound at every fixed integer seed is still open. [Full return operator and scope](../research/left-to-solve-hypotheses.md#the-full-return-operator-contracts-in-ternary-mean)

For a Haar-binary affine pair $(x,9x-1)$, the count-gap-two merger has a square-root clock tail. Long first-return branches therefore have ternary mean weight $O(t^{-1/2})$, not a fixed-seed tail bound. [Clock proof and scope](../research/left-to-solve-hypotheses.md#square-root-clock-tail-for-the-affine-pair)

The full paired inverse mass over all generations has ternary fractional moments of every order below $6/5$, with a decaying long-clock tail in those norms. The improved residue-average estimate still does not control a fixed integer. [Moment proof and gap](../research/left-to-solve-hypotheses.md#fractional-moments-of-the-full-paired-return-mass)

The canonical integer trace now gives a uniform per-grade bound at each fixed paired seed. Three first-return branches on one infinite progression show why neither one-arm projection is prefix-free; summing over all grades requires an inverse occupation bound. [Trace proof and explicit overlaps](../research/left-to-solve-hypotheses.md#the-single-arm-integer-trace-and-the-projection-obstruction)

Every fixed displaced odd grade has a quadratic clock bound; grade eight has 140 words on 90 seed classes. [General clock and census](../research/left-to-solve-hypotheses.md#a-grade-dependent-clock-for-all-distinct-endpoints-and-the-grade-eight-census)

The common suffix can be summed after extracting the last unequal-parity step, reducing the sum to unequal-count prefixes. [Exact decomposition](../research/left-to-solve-hypotheses.md#strip-the-maximal-common-suffix-before-a-displaced-landing)

Every displaced landing requires a left odd-count lead of at least four. At its first occurrence the left endpoint is at least nine times the right plus two. [Sharp barrier](../research/left-to-solve-hypotheses.md#a-left-odd-count-lead-of-four-is-necessary-for-a-displaced-landing)

A displaced path whose odd-count lead never exceeds four must pass through the original paired relation with the arms reversed. [Reversal gateway](../research/left-to-solve-hypotheses.md#a-reversed-pair-checkpoint-in-every-shallow-displaced-path)

Split at the first reversal: the shallow paths start at grade eight, with exactly four words at that grade. [Exact low-grade split](../research/left-to-solve-hypotheses.md#exactly-four-shallow-words-at-the-first-possible-displaced-grade)

A modulo-three exclusion removes the unbounded inverse ray before a shallow reversal. At a fixed reversal seed there are only finitely many terminal words to three earlier signed target lines. [Exact reduction](../research/left-to-solve-hypotheses.md#ternary-exclusion-removes-the-unbounded-inverse-ray-before-a-shallow-reversal)

The three entrance lines all occur in shallow displaced paths. At fixed targets, stripping common odd endings gives a finite exact menu of seven earlier state families. [Predecessor menu](../research/left-to-solve-hypotheses.md#finite-terminal-reductions-on-all-three-shallow-entrance-lines)

Displaced grade seven has a rigorous clock cap of 24 and exactly 19 words on 15 residue classes modulo 2187. The sole rational phase allowing an arbitrary even stretch fails the remaining left offset test. [Bound and exact enumeration](../research/left-to-solve-hypotheses.md#grade-seven-has-a-finite-clock-and-nineteen-displaced-words)

Displaced targets $(b,9b+8)$ admit no words below odd grade six. Grade six has one word on each of two classes modulo 729, at clocks 15 and 16, and no other words at any clock. [Exact first grade](../research/left-to-solve-hypotheses.md#exact-first-nonzero-odd-grade-at-displaced-targets)

All recoveries that stay balanced after the displaced entrance reduce to at most two fixed cut targets, three steps before landing. Their clock tails decay in ternary mean, but summability at either fixed integer cut target remains open. [Exact suffix transfer](../research/left-to-solve-hypotheses.md#exact-three-step-transfer-for-displaced-entrance-weights)

One even-gate recovery dictionary has unbounded individual coefficients across roots but at most one branch at every fixed root. Its iterates therefore remain summable on one right inverse ray. [Expanding recovery family](../research/left-to-solve-hypotheses.md#an-expanding-even-gate-recovery-family-with-one-branch-per-root)

Beyond the even adjacency gate, the first equal-count state always has $R\ge9L+2$, so it cannot be a paired return. An exact three-step approach realizes recovery one step later, leaving later return weights open. [First catch-up barrier](../research/left-to-solve-hypotheses.md#a-first-balance-barrier-beyond-the-even-adjacency-gate)

For the six-step merger followed by one inverse odd step, all recoveries before the first even adjacent index form a disjoint dictionary of total iterated weight at most $27/229$ at any fixed root. The even-index case leaves a deficit of three. [Recovery classification](../research/left-to-solve-hypotheses.md#all-odd-adjacency-recoveries-of-the-six-step-merger)

A rejected right prefix can become a genuine first balanced return after one inverse odd step. These recoveries concatenate arbitrarily many times across roots, while the exhibited repetitions are finite at each fixed root. [Exact counterexample](../research/left-to-solve-hypotheses.md#a-rejected-right-prefix-can-recover-in-one-inverse-step)

A six-step merger rules out a uniform positive fraction of marked right weight at every fixed-root odd grade. This does not yet give successive losses on nested right words. [Fixed-root rejection](../research/left-to-solve-hypotheses.md#a-six-step-merger-rejects-a-fixed-share-at-every-right-grade)

Every individual right inverse ray at $y$ has total coefficient weight at most $4y+2$. But the right tree restricted only to terminal residue $8\bmod9$ still has infinite weight at every positive unit root. Thus a bound for the paired cone needs a grade-wise loss from the actual left landing test. [Ray identity and branching obstruction](../research/left-to-solve-hypotheses.md#every-right-inverse-ray-has-finite-weight-but-the-marked-tree-does-not)

For right extensions with one new odd departure, the delayed candidates have total relative coefficient below $2/5$. The immediate edge can contribute $3/2$ on its own, so the left landing test must control runs of that edge. [Cross-grade calculation](../research/left-to-solve-hypotheses.md#one-odd-step-on-the-right-inverse-projection)

On a projected inverse doubling block, later right witnesses are spaced by six or more steps, with an exact odd-budget test on the left arm. Keeping only the first per grade loses at most a factor $64/63$ in right-projected coefficient mass. [Compression and cross-grade gap](../research/left-to-solve-hypotheses.md#compressing-projected-overlaps-along-a-doubling-block)

Paired odd inverse steps do preserve the comparison at $x$ and $9x-1$, but all first-balanced-return branches through shortcut clock nine generate reciprocal mass less than $6/a$ from a fixed seed $a$, even though one generation can expand. Longer branches and the unrestricted disagreement sum remain open. [Lift theorem and exact replay](../research/left-to-solve-hypotheses.md#paired-odd-inverse-lifts-have-finite-harmonic-mass-through-clock-nine)

Every balanced return of $x$ and $9x-1$ with $p$ odd departures on each arm has shortcut clock at most $4p(p+1)$. The full all-clock palette with $p\le2$ is uniformly contracting. The pointwise reciprocal contribution from higher odd budgets remains open. [Gap bound and classification](../research/left-to-solve-hypotheses.md#a-common-even-gap-bound-for-paired-returns)

An exact recurrence counts the paired-return branches by clock, odd budget, and representative endpoint. The replay covers all clocks for budgets one through six. There is no bound on the fixed-seed tail as the budget grows. [Counting recurrence](../research/left-to-solve-hypotheses.md#exact-finite-state-count-by-odd-budget)

First balanced returns can have arbitrarily large affine coefficients, so reciprocal mass has no uniform bound over all seeds. At a fixed seed such expanding branches are finite, and on an unbounded exceptional arm the exact affine correction over an inverse path is only polynomial in its total odd count. [Expanding family and distortion bound](../research/left-to-solve-hypotheses.md#unbounded-expanding-returns-and-controlled-affine-distortion)

At every hypothetical disagreement seed the convergent anchor is off the trivial cycle, so the common clock is its unique first-hit clock. Bounding the affine correction on that arm gives the same polynomial tilt for periodic and unbounded exceptional arms. [First-hit reduction and remaining tail](../research/left-to-solve-hypotheses.md#the-converging-arm-removes-cycle-distortion-at-every-disagreement-seed)

The two arms of a disagreement never meet. If both prefixes through the paired clock are simple, their odd inputs can be pooled to halve the tilt exponent from $1/9$ to $1/18$. [Two-arm bound](../research/left-to-solve-hypotheses.md#the-converging-arm-removes-cycle-distortion-at-every-disagreement-seed)

Weaver’s simple-segment occupation bound removes the odd-budget tilt entirely from reciprocal weights of paired disagreement lifts. A finite first-entry comparison now suffices if the suffix phase gap exceeds the explicit high-segment correction tail at some cutoff. [Uniform distortion and entry criterion](../research/left-to-solve-hypotheses.md#uniform-distortion-and-a-finite-first-entry-gap)

A fixed disagreement cone meets each doubling ray only finitely often. A strict finite-entry gap at one cutoff would therefore give finite support, not only finite reciprocal mass. [Ray bound](../research/left-to-solve-hypotheses.md#uniform-distortion-and-a-finite-first-entry-gap)

Any infinite paired disagreement cone forces an intersection of two compact real inverse-limit sets, with at least one matching unit history using infinitely many odd predecessors. Fixed affine-doubling rays cannot supply infinitely many paired hits. [Compact separation criterion](../research/left-to-solve-hypotheses.md#compact-inverse-limits-for-an-infinite-disagreement-cone)

A finite forward-closed table through a cutoff gives a first-exit cover for these real limits, without a common reverse enumeration depth. One interval per anchor cannot work in five unit residue classes modulo 9: their exact convex hulls already overlap. [Cover, obstruction and missing separation](../research/left-to-solve-hypotheses.md#a-finite-first-exit-table-for-inverse-limit-separation)

For a pair of unit prefixes the signed normalized gap has a nonzero ternary–dyadic lattice bound. Only the higher endpoint's later correction can spend that gap. Matching inverse schedules must have infinitely many parity mismatches, even after a fixed shift. [Signed gate and remaining estimate](../research/left-to-solve-hypotheses.md#a-signed-lattice-gate-for-the-overlapping-exit-branches)

An exact discounted-rank identity now forces the sign of a future parity lead and restricts any common limit in a prescribed rank band. A width-four band alone cannot bound finite-return coefficients uniformly over seeds. [Identity and obstruction](../research/left-to-solve-hypotheses.md#a-discounted-rank-identity-and-the-direction-of-parity-slips)

A matching pair with bounded parity-rank difference cannot eventually space out all joint odd events. At rank zero, nonadjacent future events have a positive lattice deficit. Any abstract exclusive-event order is nevertheless realizable with sufficiently long even waits. [Spacing bound and timing gap](../research/left-to-solve-hypotheses.md#a-spacing-obstruction-for-paired-inverse-odd-events)

At an aligned inverse prefix, exclusive odd events under a rank-one ceiling cannot close the signed gap. A matching continuation must take a larger lead in the required direction or supply a positive, explicitly bounded weighted charge from simultaneous odd steps. [Rank ceiling and remaining gap](../research/left-to-solve-hypotheses.md#exact-spending-under-an-odd-count-ceiling)

The signed integer gap cannot reverse inside the rank-one band, even with simultaneous odds. The smallest-rank crossings outside that band give concrete affine or adjacent pairs; one residue class of the right-only template already merges. [Sign barrier and crossing templates](../research/left-to-solve-hypotheses.md#integer-gap-sign-barriers-and-the-first-rank-two-crossings)

A reduced integer gap at most three cannot persist in the rank-one band. Two legal return words keep it at most seven for arbitrarily long finite paths and give a two-branch partial integer map for mixing the words indefinitely. [Gap caps and fixed-root problem](../research/left-to-solve-hypotheses.md#small-integer-gaps-and-a-two-block-return-system)

An infinite orbit of the two-block partial map needs summable reciprocal prefix multipliers, ruling out balanced critical-frequency words. A periodic orbit in that model would need at least 29,906,536,378 blocks using Bařina's published verified range. [Survival condition and exact Farey certificate](../research/left-to-solve-hypotheses.md#a-summable-survival-condition-and-a-cycle-cutoff-for-the-two-block-system)

A nonperiodic survivor of the two-block map must have record heights at least a constant times $n^{\log 3/\log\rho}$, where $\rho^3=\rho+1$. It also needs superlinear factor complexity if its block frequency is critical. These are pointwise restrictions, not a termination proof. [Repetition and counting](../research/left-to-solve-hypotheses.md#a-fixed-root-repetition-barrier-and-a-sparse-source-counting-bound)

In the full sector with relative rank at most one in absolute value and positive reduced gap at most seven, every opposite-color unit history must revisit the same rank-one section. Its complete first-return catalogue is explicit and gives zero upper density of infinite returning roots, not pointwise exclusion. [Exact return graph](../research/left-to-solve-hypotheses.md#all-small-gap-returns-to-the-rank-one-section)

A finite cut in total odd budget bounds candidate roots in the full gap-seven sector by $O(X^{\log_3\rho})$ for $\rho^3=\rho^2+\rho+1$. Every terminal section node has at most one incoming return, even where a source has several outgoing returns. [Cut and incoming uniqueness](../research/left-to-solve-hypotheses.md#a-finite-odd-budget-cut-for-the-full-gap-seven-return-catalogue)

The unique incoming section past has an exact binary clock cut. Its finite-past exponent is sharp at logarithmic clock, and yields record growth of order at least $n^{1.94}$ on hypothetical infinite opposite-color paths. Matching that past with an infinite future remains open. [Binary clock cut and record bound](../research/left-to-solve-hypotheses.md#binary-past-cuts-and-record-growth-in-the-gap-seven-sector)

Every prescribed finite section past and future can be joined by the Chinese remainder theorem, but even fully compatible finite words can force different limiting binary and ternary coordinates. The independent product cut does not improve the binary exponent. [Common-integer obstruction and handoff](../research/left-to-solve-hypotheses.md#joining-a-binary-past-to-a-ternary-future-what-the-finite-cuts-do-not-see)

## Finite returns and rational cycles

For the generalized modular graph with odd branch $(7x+1)/2$ at modulus 9, the adjacency determinant is 2. The January 2026 preprint's Theorem 3 predicts 32. Splitting the modulus into prime powers gives a corrected formula and explains why the issue does not arise for the classical multiplier 3. [Matrix calculation and proof](../research/modular-determinants.md)

At each fixed time $p\ge1$, the starts returning to their starting class modulo $2^k$ have natural density $2^{-k}$. Each length-$p$ input-parity word contributes exactly one class modulo $2^{p+k}$. For the cycle through $1/5$, infinitely many positive starts follow any specified number of laps modulo 8, yet no positive integer follows every lap. [Counting proof and finite replay](../research/modular-returns.md)

Polson and Sokolov give a rational cycle with minimum above $2^{71.41}$. Exact rational bounds on two logarithms verify the reported inequality. A cycle-exclusion argument that uses this minimum and the published integer verification range still needs an integer-specific condition. [Checked rational-cycle minimum](../research/rational-cycle-minimum.md)

In an odd-return cycle, repeated valuation factors give a necessary lattice-spacing bound on the cycle’s diameter. Applied near a mechanical valuation word, it excludes sufficiently sparse bounded edits at large periods. A rational control passes all the diameter tests even at the hypothetical denominator one, so actual numerator divisibility is still needed. [Proof, control, and open step](../research/rational-cycle-minimum.md#repeated-valuation-factors-and-their-two-sided-integer-spacing)

Absolute past and future residues exclude the 306-letter rational control in a fourteen-return window. For infinitely many other rational cycles, every window up to a length logarithmic in the period can be matched independently by a positive integer segment with vanishing relative error. The missing step is compatibility across windows. [Two-sided residues and window limit](../research/rational-cycle-minimum.md#absolute-two-sided-residue-windows)

For any fixed modulus coprime to six, primitive rational cycles can pass raw numerator and denominator congruences at every rotation, have arbitrarily large minima, and pass all fixed independent residue windows. Word-dependent divisibility remains necessary. [Construction and exact replay](../research/rational-cycle-minimum.md#arbitrary-fixed-raw-divisibility-screens-have-high-rational-controls)

For equal-clock halves, a word-dependent factor of the denominator survives under explicit local offset bounds. Distinct halves alone do not suffice: an exact rational collision cancels the entire factor. [Proof, collision and remaining gap](../research/rational-cycle-minimum.md#a-denominator-factor-from-matching-the-two-half-period-clocks)

Unequal clocks sometimes expose a surviving factor, but at every split the sign-cut rule can miss a prime power in the reduced denominator of arbitrarily high rational cycles. [Unequal-clock identity and obstruction](../research/rational-cycle-minimum.md#unequal-clock-sign-cuts-can-miss-a-surviving-prime-power)

A cube-root cut recovers the missed 19-adic factor in one family. Another family retains powers of 11 but admits no equal-multiplier root cut of any nontrivial order modulo 11. [Proof, controls and handoff](../research/rational-cycle-minimum.md#cuts-with-a-common-root-of-unity-multiplier)

For coprime clocks, a polynomial norm bounds numerator cancellation without cutting the word. It excludes dense families whose discrepancy ranks lift in one or a few intervals, but not arbitrary words. [Norm bound, exact replay and gap](../research/rational-cycle-minimum.md#a-norm-bound-from-intervals-of-lifted-discrepancy-ranks)

When the norm exceeds D, a two-level lifted interval still gives a signed-clock gcd bound that is often much smaller than D. [Exact reduction and replay](../research/rational-cycle-minimum.md#a-signed-clock-gcd-that-survives-norm-excess)

Nearest integer windows of a nonintegral rational cycle must disagree at explicit intervals depending on the reduced denominator. Exact modular residues give the discrepancy and show its count need not increase with the horizon. This does not independently exclude denominator one. [Overlap proof and replay](../research/rational-cycle-minimum.md#overlap-defects-of-nearest-integer-windows)

Positive integer orbit segments also contradict two local estimates used in a December preprint claiming exclusion of cycles through 171 minima. The cycle-only exclusion at that cutoff remains open on this argument. [Inequalities, counterexamples and scope](../research/cycle-dispersion.md)

Janik’s proposed one-step squared-norm mixing bound fails on eight residues. Iterating the operator over one complete modular period gives an exact scalar on mean-zero inputs. The calculation concerns the auxiliary operator. A link to drift along every individual Collatz orbit remains open. [Finite counterexample and full-period identity](../research/transfer-operator.md)

For the board’s stronger parity test, every start with at most nine ones admits a prefix with $27q\le17t$ within 707 shortcut steps. Here $q$ counts odd inputs and $t$ counts all shortcut departures. The extremizer differs from the strict-descent extremizer. [Thresholds, exact maxima and replay](../research/left-to-solve-hypotheses.md#the-two-parity-thresholds-in-the-wikipedia-growth-branch)

### Bounded-even visitors to a one-halving crest

A slope-safe smaller-visitor search with a finite incoming clock cap needs only the shortest incoming word at each endpoint and odd count. Deleting loops preserves admissibility, including at periodic endpoints. [Proof and exact cache](../research/descent-or-merger.md#one-shortest-visitor-per-parity-grade-suffices)

A circular minimum scan tabulates exact incoming clocks and smallest-start tie breakers in $O(3^R)$ integer operations through odd grade $R$, without a shortcut-clock cutoff. [Proof and replay](../research/descent-or-merger.md#a-circular-linear-time-recurrence-for-the-minimum-incoming-clock)

For an odd start whose first complete block rises and has exactly one final halving, every nonempty incoming path to that endpoint must pass through the crest immediately before its last step. A smaller visitor with at most four even departures either passes through the original start, gives an existing smaller-preimage witness, or requires the start to be congruent to 273 or 592 modulo 729. The two classes have explicit smaller paths meeting the start's first shortcut. Outside this budget, and at later endpoints, existence of a smaller visitor or strict descent is still unproved. [Proof, signed cutoff and exact replay](../research/descent-or-merger.md#a-cut-bound-for-smaller-visitors-to-an-initial-crest)

The [four-even crest optimization](../research/descent-or-merger.md#two-remaining-even-inverses-can-be-optimized-greedily-but-three-cannot) covers up to five even departures at the one-halving endpoint; greedy extension beyond its budget fails.

At any fixed even-inverse budget, a signed odd-count bound limits which premature branches can improve the smallest predecessor. This gives an exact six-even endpoint test for the one-halving block. At start $6343$, a premature branch gives visitor $3519$, where the five-even endpoint test has no early bypass below the start. Neither a fixed budget nor a general orbit-dependent existence guarantee follows. [Pruning lemma and six-even formula](../research/descent-or-merger.md#pruning-premature-inverse-branches-by-signed-odd-count)

The [sharp ternary-precision lemma](../research/descent-or-merger.md#exact-ternary-precision-for-an-even-budgeted-inverse-tree) transports the whole inverse tree at a fixed even budget. For $n_B=27+4096\cdot3^B$ ($B\ge2$), a logarithmic lower bound on the incoming even budget survives [both of the first two rising complete blocks](../research/descent-or-merger.md#the-same-lifts-protect-the-second-crest). These exclusions do not rule out larger budgets or mergers beyond the second block.

For these canonical lifts the same logarithmic obstruction holds through clock 13. At clock 14 an explicit one-step odd predecessor closes every even exponent $B$. Three odd exponent classes also have explicit exits by clock 19, leaving five residues modulo 32 outside this short test. [Proof, formulas, and exact census](../research/descent-or-merger.md#a-sharp-short-witness-window-on-the-canonical-27-lifts)

For the canonical 27 lifts, a sharp entropy exponent counts the exceptional exponents that have not descended by $\lfloor\log_2 B\rfloor+14$. Descent by this logarithmic clock has natural density one **in the exponent**. Yet in each of the five remaining classes, strict descent and one-step smaller mergers can both be delayed beyond any fixed clock. [Sharp density exponent and explicit delays](../research/descent-or-merger.md#exponent-density-and-a-sharp-obstruction-to-extending-the-short-search)

For any fixed even-inverse budget, all sufficiently late sites in an all-odd run have exactly the same smaller visitors within that budget. On the five canonical 27-lift exponent classes with a forced tail of at least 24 odd steps, an exact replay excludes visitors using at most 24 even departures throughout the tail. [Localization and certificate](../research/descent-or-merger.md#a-fixed-even-budget-freezes-during-a-long-odd-rise)

The second halving after a long forced rise opens a companion route. It gives a smaller visitor on three of the five canonical exponent classes; the other two exclude all visitors within 25 incoming even departures through the fifth halving, when present. [Exact reverse split and companion replay](../research/descent-or-merger.md#the-second-halving-companion-closes-three-of-the-five-long-rise-classes)

A pure falling run after a long rise has only two older reverse routes for any fixed incoming even budget, as long as a signed-shadow inequality holds. The sixth halving adds no visitor within 25 even departures for either of the last two canonical exponent classes, for all their rises of length at least 25. [Two-route theorem and exact replay](../research/descent-or-merger.md#a-long-rise-leaves-only-two-old-routes-in-the-falling-run)

Hercher's local half-start can replay the whole preceding word exactly when that word is legal backwards from $-1$. A last locally nondescending complete block prevents this replay. More generally a replay just after a halving on an all-prefix-expanding history needs more than $2\cdot10^{41}$ odd departures, by a signed first-hit bound and finite certificate. After an odd preceding fall and prefix slope at least two, even arbitrary incoming words through that particular companion fail; other branches remain open. [Exact test and obstruction](../research/descent-or-merger.md#when-a-crests-half-start-can-be-pulled-through-the-original-prefix)

Four exact falling lengths (7, 13, 17 and 21) give smaller-start mergers on the next odd departure for the two remaining canonical 27-lift classes with a long rise. A formal-word equality at zero yields actual positive-integer paths; it does not handle the other falling lengths. [Proof and explicit words](../research/descent-or-merger.md#a-merger-on-the-first-odd-departure-after-four-exact-falling-lengths)

If the first fall has exactly one halving, neither of those two classes admits a smaller-start merger within 25 incoming even steps anywhere in the next rise, however long it lasts. [Two-crest reduction and exact replay](../research/descent-or-merger.md#a-single-halving-can-preserve-the-obstruction-through-the-entire-next-rise)

After a one-halving restart, the first halving off the second crest still excludes mergers with up to 26 incoming even steps. Thirteen exact second rise–fall patterns do supply smaller visitors just after the fall. [Explicit words and scope](../research/descent-or-merger.md#explicit-smaller-visitors-after-the-second-falling-block)

Small rebound shadows make the incoming itinerary coefficient-safe whenever the original start is coefficient-safe, under an explicit rise surplus condition. All thirteen earlier rebound witnesses meet it. [Suffix bound and transfer](../research/descent-or-merger.md#small-rebound-shadows-make-the-visitor-coefficient-safe)

For any two-rise prefix separated by one halving, the zero-shadow construction with a pure-odd incoming run cannot improve the slope anywhere on the second fall. At the first rebound, an improving word of odd grade $q$ forces the falling length to be $O(q^2)$ and must arrive by at least two final even steps. Other incoming architectures remain open. [Extremal numerator and gap bound](../research/descent-or-merger.md#a-growing-odd-surplus-at-the-rebound-of-a-two-rise-excursion)

A mixed incoming prefix makes a lower-grade shadow strictly improve the slope at the sixth halving of a twelve-odd second rise, on $n\equiv637\bmod729$. An earlier one-halving restart forces unbounded extra odds when the preceding rise grows, even for arbitrary mixed prehistories of the specified companion. Conversely a prior fall of length $95\bmod486$ can force the mixed selector at arbitrarily high constructed near-returns; the fixed-orbit selection remains open. [Construction, finite palette, and gate](../research/descent-or-merger.md#a-mixed-prefix-activates-a-lower-grade-second-fall-shadow)

A first-crossing bound leaves at least $9/25$ of odd fall residues blocked for all scaled companions at any fixed incoming odd cap. A quantitative rotation count realizes close positive-integer returns while that cap grows logarithmically with the fall length. This does not exclude larger budgets or paths bypassing the companions. [Measure, growing cutoff, and pointwise limit](../research/descent-or-merger.md#a-first-crossing-measure-bound-for-companion-routes-at-a-long-return)

A direct even entry into a sufficiently deep odd rise requires growing even cost and nearly twice the depth in odd departures. After a one-halving restart its second positive shadow forces at least $j+A+4$ odd departures, with a stronger uniform bound from verified small seeds. On selected cofactors, an explicit two-cut path bypasses the earlier sites after any preceding fall length. [Bounds and construction](../research/descent-or-merger.md#signed-and-positive-cuts-for-direct-entries-into-an-odd-rise)

Two odd fall classes force a direct bypass into the next rise with a fixed 15 or 20 incoming odds and no separate ternary cofactor selection. Both miss the three-even landing selectors, and each admits arbitrarily high close returns. [Forced fall classes](../research/descent-or-merger.md#two-odd-fall-classes-force-the-direct-bypass-without-a-ternary-choice)

Conversely, at least $7/50$ of odd fall residues block the capped strict-slope test across the entire next rise and every scaled companion rise. A two-log slope gap upgrades the obstruction to actual smaller starts on close-return families with a growing odd-surplus cutoff. [Whole-rise obstruction and scope](../research/descent-or-merger.md#odd-near-returns-can-block-the-entire-next-rise-at-growing-surplus)

On these protected near-returns, two actual halvings off the next crest give the first capped smaller merger in the post-return window, with zero surplus. For the upward companions, the same branch leads back to another protected rise and permits protection through five halvings. [Sharp boundary and cases](../research/descent-or-merger.md#the-second-halving-is-a-sharp-boundary-for-the-actual-rise)

If that block has exactly one halving instead and its rise is long compared with the surplus cap, protection continues through the entire restart rise. It reaches halving depth $h$ of the restart fall whenever $k\ge18h+6H+15$, with no restart-length cap. [Restart rises and falls](../research/descent-or-merger.md#a-one-halving-restart-and-its-downward-cuts-can-stay-protected)

For first rises of at least 47 odds, the second fall stays above the start and excludes 26-even arrivals at every actual landing in a window growing linearly with the second rise. [Bound and companion certificate](../research/descent-or-merger.md#a-growing-protected-window-on-the-second-fall)

Three explicit fall-length classes give small-budget mergers at near-return landings, including odd lengths congruent to 3 modulo 54. An exact two-even obstruction covers the other stated odd length classes. [Arithmetic criteria and scope](../research/descent-or-merger.md#exact-shallow-inverse-paths-at-a-near-return-landing)

A third incoming even step adds exactly two landing classes among the odd lengths missed at budget two: 225 and 417 modulo 486. The stated remaining classes still have no smaller visitor at this budget. [Exact classification](../research/descent-or-merger.md#exactly-what-a-third-incoming-even-step-unlocks)

For fall lengths equal to 5 modulo 6, a fourth even step opens one class modulo 1458, and a fifth opens five additional classes modulo 13122. [Proof, exact census and scope](../research/descent-or-merger.md#the-5-mod-6-branch-at-four-and-five-incoming-evens)

Within the 5 modulo 6 fall branch, at least 311/320 of length residues block smaller arrivals at any fixed even budget once the rise and landing are large enough. This does not assert integer density for the uncapped obstruction. [First-passage bound](../research/descent-or-merger.md#most-of-the-5-mod-6-branch-is-blocked-at-every-fixed-even-budget)

On one explicit class of arbitrarily long near-returns, the first odd rebound admits a 14-even smaller visitor even though 28 evens do not suffice at the landing. A refinement also gives a 293-even landing witness. [Proof and exact shadow census](../research/descent-or-merger.md#a-first-rebound-can-beat-a-much-larger-landing-budget)

For lengths equal to 5 modulo 6, a finite test decides the strict symbolic one-step bypass with a single incoming odd run. Even without an even budget its covered ternary share is essentially 3 to the power −22. [Decision and coverage bound](../research/descent-or-merger.md#a-finite-test-and-a-coverage-bound-for-the-one-step-template)

A mixed inverse word uses exactly three evens at the first rebound precisely for fall lengths 467 modulo 486 in the 5 modulo 6 branch, with the stated height and rise hypotheses. Five evens still cannot reach the landing from a smaller source. [Classification and witness](../research/descent-or-merger.md#exact-three-even-mixed-bypass-at-the-first-rebound)

The four-even test at the rebound adds four genuine bypass classes. An unbounded symbolic first-passage bound leaves at least 127/160 of the 5 modulo 6 parent blocked at both landing and rebound, and lifts to a physical obstruction for each fixed even budget. [Classification, measure and scope](../research/descent-or-merger.md#four-even-rebound-classification-and-a-bound-for-unrestricted-mixing)

A later site of the same rising run cannot add a smaller visitor through seven incoming evens on the 5 modulo 6 branch. Two exact length classes exhibit a new eight-even bypass at the second or third odd departure. [Proof and residue replay](../research/descent-or-merger.md#no-new-site-through-seven-evens-during-the-rebound-rise)

Counting signed cut prefixes across all sites leaves at least 97/160 of the 5 modulo 6 parent without a strict symbolic witness anywhere in the entire rebound rise. The bound also excludes physical smaller-start visitors for each prescribed finite even budget under explicit height and precision hypotheses. [Proof and scope](../research/descent-or-merger.md#a-positive-measure-obstruction-across-the-entire-rebound-rise)

At least 611/1280 of the same branch blocks strict symbolic entrances on both the original and doubled odd rays. For each fixed even budget and a sufficiently long rise followed by exactly one halving, this protects the entire next odd run from smaller-source mergers. [Joint bound and restart proof](../research/descent-or-merger.md#two-protected-rays-control-a-complete-one-halving-restart)

At least 1787/6400 of the branch blocks strict symbolic entrances on every upward ray. For any fixed even budget this protects the first five actual halvings after a sufficiently long one-halving restart and following rise. [All-ray bound and halving argument](../research/descent-or-merger.md#all-upward-rays-protect-the-second-halving-after-a-restart)

For any fixed incoming even budget, the protected restart-fall window grows linearly in the earlier rise length and places no bound on the restart-rise length. The sixth-halving branch is included under the explicit cutoff. [Proof and cutoff](../research/descent-or-merger.md#a-growing-restart-fall-window-for-a-fixed-even-budget)

A separate lower-fall bound leaves at least 4103/25600 of the 5 modulo 6 branch protected jointly at all symbolic falling sites above the bottom and on the upward rays. Under finite precision it yields a growing physical bottom window. [Proof and scope](../research/descent-or-merger.md#a-uniform-obstruction-at-the-bottom-of-a-long-fall)

A 3-adic logarithmic bound removes the uncovered middle for varying-start near-returns at each fixed even budget. Integer fall lengths with the needed protection occur in every near-return phase interval. [Whole-fall theorem and scope](../research/descent-or-merger.md#a-fixed-budget-obstruction-across-the-whole-near-return-fall)

Quantitative real and 3-adic logarithmic bounds let the protected incoming even budget grow at order √(log k / log log k) for a fall of length k, while the finite return approaches its varying start at a polynomial rate. [Growing-budget proof](../research/descent-or-merger.md#a-growing-even-budget-with-an-integer-near-return-rate)

Counting only an early inverse prefix at the deeper sites raises the whole-fall obstruction to even budgets of order log k / log log k, without weakening the polynomial near-return rate. [Prefix proof and scope](../research/descent-or-merger.md#counting-long-inverse-paths-by-their-early-prefixes)

Separating the budgets excludes paths with up to (log k)^p incoming evens when their odd inverses occur in at most c log k / log log k runs, for c below 1/p (with the precise interval parameter in the statement). [Two-budget proof](../research/descent-or-merger.md#polylogarithmic-even-budgets-for-visitors-with-limited-odd-runs)

At a logarithmic incoming even budget, certain finite near-returns force any smaller visitor to arrive above a logarithmic bottom window and to use many separate polynomial-length odd runs. [Depth and long-run bounds](../research/descent-or-merger.md#a-logarithmic-even-budget-forces-many-polynomial-length-odd-runs)

The last $\lfloor K^\theta\rfloor$ halvings of suitable near-returns are protected at a logarithmic even budget for each fixed $\theta<1$, without a run cap. Any smaller visitor at that budget has simultaneous lower bounds on its long runs at every length threshold. [Polynomial window and proof](../research/descent-or-merger.md#polynomial-bottom-windows-without-an-odd-run-cap)

Grouping the excluded lengths into phase intervals protects $K^{1-o(1)}$ final halvings at any sublogarithmic even budget, with a fixed polynomial near-return rate. A bound on the summed interval widths would extend this counting method to linear windows. [Grouped count and remaining sum](../research/descent-or-merger.md#grouping-the-upper-depth-exclusions-into-phase-intervals)

The falling shadow has exactly two types of entry into the negative branch; its positive part permits only logarithmically many odd inverses. The remaining linear-window sum reduces to reflected tails from two explicit dyadic root families. [Sign cut and exact frontier](../research/descent-or-merger.md#the-exact-entry-from-a-falling-shadow-into-the-negative-branch)

For a prescribed packet between two reflected odd runs, a long continuation forces a unique length of the preceding run, even with intermediate short runs. Exact dyadic examples rule out always exhausting the preceding run for that packet. [Packet lemma and counterexamples](../research/descent-or-merger.md#a-long-reflected-run-fixes-where-the-preceding-run-stopped)

Among packets with bounded internal odd and even counts, all sufficiently long reflected continuations from a common normalized state share one rational center and one normalized endpoint. [Center separation and quotient](../research/descent-or-merger.md#long-continuations-share-one-rational-center-and-one-normalized-endpoint)

Every positive gain on the projected odd clock is a rational-center cancellation, but a packet with only two reflected even letters can have arbitrarily large internal odd count and effective denominator exponent. [Exact gain and obstruction](../research/descent-or-merger.md#positive-odd-clock-gains-and-an-obstruction-to-charging-packets-to-evens)

Long odd openings after short prefixes force nearby fall exponents to share an exact dyadic value and exhausted odd clock, even with different prefixes. This bounds the union of their translated intervals at one scale. [Local synchronization](../research/descent-or-merger.md#a-long-opening-synchronizes-nearby-fall-exponents)

Distinct dyadic values force essentially disjoint odd-grade intervals even after long histories; a polynomial odd clock at sublogarithmic even cost requires many runs long relative to their own earlier histories. [Grade separation and growth bound](../research/descent-or-merger.md#separation-at-any-odd-grade-and-the-cost-of-gradual-growth)

Nearby fall exponents reaching a large odd clock must share many openings. Well-separated exponents pay at least five even steps across their two paths between shared openings, giving a local spacing restriction. [Shared-opening cost](../research/descent-or-merger.md#nearby-high-capacity-shadows-must-spend-more-between-shared-openings)

A positive real bound now shows that two shared openings force the exponents within $E-2$, with a sharp example. Outside this distance, two high-capacity shadows must be separated on the order of their odd clock divided by $(E+1)\log K$, once that exceeds the low-clock terms. [Quantitative isolation](../research/descent-or-merger.md#two-shared-openings-force-exponents-within-the-even-budget)

In the reflected falling shadow, every new record in the odd count comes from a packet legal from zero. Its internal odd count and look-back are bounded by its even cost, so the record search has only exponentially many packet sequences in that budget. This does not bound the largest gain at a fixed fall exponent. [Record-packet proof](../research/descent-or-merger.md#record-odd-grades-use-only-packets-legal-from-zero)

For a first jump past an odd-grade cut, one modular residue determines the only possible aggregate center of a large crossing. Iterating the bound gives an upper estimate without enumerating histories, but the selected center need not be feasible. [Modular ceiling and counterexample](../research/descent-or-merger.md#a-single-modular-candidate-for-a-jump-over-an-odd-grade-cut)

The reduced dyadic denominator of the candidate center confines the last cut to at most the even budget's worth of consecutive odd grades. Peeling packets backward then decides whether the modular candidate is legal without guessing odd lengths. [Cut recovery and feasibility](../research/descent-or-merger.md#the-reduced-denominator-recovers-the-last-record-cut)

A sufficiently long preceding gain makes the last cut and earlier center unique: ternary division recovers both, and the remainder must also pass a binary divisibility test. Histories with short gains between large ones remain to be counted. [Mixed-base decoding](../research/descent-or-merger.md#a-long-preceding-gain-lets-the-center-be-decoded-in-two-bases)

Even with intervening short gains, a large preceding grade forces a decodable split at one of logarithmically many trial scales. The split imposes binary divisibility and an exact ternary valuation; candidates passing these conditions must still be counted and checked. [Split and proof](../research/descent-or-merger.md#a-record-center-with-a-large-preceding-grade-has-a-decodable-split)

In the two-odd reflected entrance, the split gives an explicit exponential saving over a full ternary period. Its exact ternary valuation is already forced by the terminal congruence; the saving comes from the small, binary-divisible remainder. Finite exponent intervals can be much shorter than the period. [Periodic count and limitation](../research/descent-or-merger.md#counting-the-decoded-split-over-a-full-ternary-period)
