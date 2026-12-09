# Quantitative refinements of explicit positive lower density for Collatz convergence

This note develops written, exactly verified quantitative refinements of the explicit positive lower-density theorem for Collatz convergence in logarithmic time proved by Kenny Lau (*Explicit positive lower density for the Collatz Conjecture*, [`hexagon:2610.00249v2`](https://hexagonmath.org/2610.00249v2), formalized in [`AxiomMath/CollatzPositiveDensity`](https://github.com/AxiomMath/CollatzPositiveDensity)), building on Lech Mazur's fixed-target and log-time positive-density theorems ([Mazur, 2026](https://proofatlas.ai/papers/positive-lower-density-collatz-predecessors/paper-v1.pdf)) and cross-pollinated with sub-lemmas from Idris Ali Shaik ([`hexagon:2610.00523v1`](https://hexagonmath.org/pdf/2610.00523v1)).

**Status:** Every quantitative improvement below is a written mathematical proof with a deterministic exact integer/rational Python verification script (`int` and `fractions.Fraction`, zero floating-point assertions) and committed replay certificate verified byte-for-byte via `cmp -`. Independent adversarial audits have passed §§1–3, §4 ($A_o \le 9/4$ Fourier certificates), §6 (with the $c^*(t)$ uniform-in-$t$ correction below), §9, §10 (double-audited bilinear $p$-adic VMVT seed, $D_A = 2^{2^{2^{113}}}$ on unmodified Lau $d_0$), §11 (double-audited white-survival/stopping-time Fourier bounds, $\log_2 B_F(b) < 69.9423$), §12 (double-audited triangle-exclusion / Gaussian level-set packing, $\log_2 B_F(b) < 67.1201$, $\log_2 B_F(o) < 99.3212$), §13 (double-audited $L^2$ histogram–mixing coupling, $D_A = 2^{2^{2^{86}}}$ at Lau's unchanged Fourier bound and 1-step seed), §34 (double-audited full-stack composition at $D_A = 2^{2^{2^{50}}}$), §42 (independently audited Zero-Case-3 `B3` + Balanced-Prefix gate at $\delta_1 \approx 2^{42.564}$ + 12-phase VMVT at $D_A = 2^{2^{2^{36}}}$, `audit-s42-gate` + `audit-s42-chain` `PASS-WITH-FIXES`), and **§52 (independently audited across all 8 Opus audit lanes: $H \le 24$ Zero-Case-3 `B3` at $A^* = 1.73$ + Zero-Float Tier 1C $q=13$ window + Independent-Tail Global Degree Filter + 12-phase VMVT certifying $D_A = 2^{2^{2^{33}}}$ (`-130` bits!, also 100% Zero-Case-3 end-to-end with $B < 2^{122}$), 1-step seed $2^{2^{2^{43}}}$, elementary Weyl $2^{2^{2^{39}}}$, reachability $B < 2^{111}$, bootstrap $\log_2 B_F(b) < 38.29$ at $A_b = 1.70$, census $\log_2 B_F(o) < 89.51244$, uniform-in-$t$ $c^*(t)$ via standalone $C_0 = 74$, sublinear step excess `187 / 482`, and separately a Wide-$q=13$ census composition giving $B < 2^{110}$ and Prop. 7.1' $2^{-20} X/(t^2\log t)$ at its own $D_A$)**. **The full Collatz conjecture remains open**, and collapsing the triple exponential $D_A = 2^{2^{2^K}}$ to double exponential ($2^{2^{O(1)}}$, requiring $\deg(w) = \operatorname{poly}(d_0)$) uniformly for all targets remains open.

## Map conventions, baseline, and scorecard

Write $C(n) = n/2$ for even $n$ and $C(n) = 3n + 1$ for odd $n$ (ordinary Collatz steps, counting an odd step and each halving separately), and write $S(n) = (3n + 1)/2^{v_2(3n+1)}$ for odd $n$ (accelerated Collatz / Syracuse steps). All logarithms are natural unless written $\log_2$. For a positive integer $t$ with $3 \nmid t$, write $t_{\mathrm{odd}} = t / 2^{v_2(t)}$.

Lau's Theorem 1.3 (`hexagon:2610.00249v2`) proves that with $D_A = 2^{2^{2^{163}}}$ and $c(t) = t^{-25/11} D_A^{-1}$, for every integer $N \ge 1$ and every positive $t$ with $3 \nmid t$, at least $\lfloor c(t) N \rfloor$ odd integers $n < N$ reach $t$ within $\lfloor 10.46 \log(n/t) \rfloor$ ordinary steps and reach $t_{\mathrm{odd}}$ within $\lfloor 3.4881 \log(n/t) \rfloor$ accelerated steps.

| Quantity | Heuristic limit | Lau (`2610.00249v2`) | Verified refinement (below) | Key mechanism |
| --- | ---: | ---: | ---: | --- |
| **Tower constant $D_A$ (Grand Composition `H<=24` `B3` + Tier 1C, independently audited)** | — | $2^{2^{2^{163}}}$ | **$2^{2^{2^{31}}}$** (§200, refined depth-36 composition, independent review pending); **$2^{2^{2^{32}}}$** (**$-131$ bits**, $H \le 26$ `B3` with $D_F^{\mathrm{eff}} \le 267{,}293$, §§194–195, audited); $2^{2^{2^{33}}}$ ($-130$ bits, 12-phase VMVT & 100% Zero-Case-3, §52); **$2^{2^{2^{43}}}$** (1-step); **$2^{2^{2^{39}}}$** (Weyl) | $H \le 24$ Zero-Case-3 `B3` at $A^* = 1.73$ ($D_F^{\mathrm{eff}} \le 821{,}384$) + Zero-Float Tier 1C $q=13$ ($D \ge 4.7245$) + Independent-Tail filter + `W2-VMVT` (§52, 8/8 Opus lanes; §42 at **$2^{2^{2^{36}}}$**) |
| Exact uniform quadratic count (H24) | — | $t^{-25/11}/D_A$ | $5/(t^2 2^{210+2b-R})$ at `170 / 439` (§202), with $L=1255000000$ | §193 depth-36 thirty-second-width selector and a four-depth charge-103 projected scan |
| Tower constant $D_A$ (`B5` + full stack, double-audited) | — | $2^{2^{2^{163}}}$ | **$2^{2^{2^{50}}}$** (**$-113$ bits**, VMVT seed, §34); **$2^{2^{2^{68}}}$** (1-step); **$2^{2^{2^{63}}}$** (Weyl) | §12 `B5` + §13 $L^2$ coupling + `1.93/(x+1.55)` + $q=13$ window + lowered $n_0=2^{60}$ + §10 bilinear VMVT (§34) |
| Tower constant $D_A$ (1-step seed, unmod. $M_b$) | — | $2^{2^{2^{163}}}$ | **$2^{2^{2^{86}}}$** (**$-77$ bits**, double-audited, §13); $2^{2^{2^{94}}}$ (Lau $g=1.01, Y_8$) | Unconditional $L^2$ histogram–mixing coupling ($W_{j+1} \le Z_j$) + layer-cake head packing + Pythagorean $L^2$ chain + $q=8$ window (§13; fixed-depth baseline $2^{2^{2^{139}}}$, §1) |
| Tower constant $D_A$ (coupled propagation + bilinear bridge) | — | $2^{2^{2^{163}}}$ | $2^{361+2b_{\rm seed}}<2^{2^{2^{50}}}$, shorter exact seed in §30, quadratic target at both original clocks; independent review pending | Near-Goldie head, wider effective window, positive-measure selector, and the weak endpoint |
| Tower constant $D_A$ (drop-in seed, unmod. $d_0$) | — | $2^{2^{2^{163}}}$ ($1$ step) | **$2^{2^{2^{113}}}$** (**$-50$ bits**, double-audited, §10) | 12-phase Bertrand-only $p$-adic VMVT + double-shift bilinear Weyl seed ($\frac{2}{3}\log_2 d_0 + 4.7204$, §10; Weyl baseline $2^{2^{2^{156}}}$, §7) |
| Bootstrap Fourier $\log_2 B_F(b)$ ($A_b = 1.7$) | — | $88.119$ | **$38.2876$** (`-49.83` bits, $D_F^{\mathrm{eff}} \le 803{,}078$, audited, §52; $39.02$ at $A^*=1.73$; $36.2175$ at $A^*=1.73$ via the $H \le 26$ ladder, §194); $67.12$ (§12) | $H \le 24$ Zero-Case-3 `B3` (§52); triangle exclusion + Gaussian level-set packing (§12, §§9–12 unchanged) |
| Census Fourier $\log_2 B_F(o)$ ($A_o = 2.1193$) | — | $325.794$ | **$89.51244$** (`-236.28` bits, `B5+B6+B8`, audited, §52); **$99.3212$** (§12); **$107.3351$** (§11) | `B5+B6+B8` triple merge (§52); 3-stage triangle exclusion (§12); $W^* \le 11/20$ (§11) |
| One-step seed coeff. in $\log_2 D_A \sim C_{\mathrm{eff}} 3^{d_0}$ | — | $16$ | **$2^{-168}$** ($3^{-109}$, $-172.6$ bits, audited) | Fejér–Fourier seed lemma (§2; $R \le k_{j_0}$ cannot drop a tower level alone) |
| Target dependence $c(t)$ (all $t \ge 1$) | $t^{-1}$ (census wall: $t^{-2}$) | $(t^{25/11} D_A)^{-1}$ | **$(t^2(1 + 2^{-C}\log t) D_A)^{-1}$** (audited, $C \le 2^{31}$ at $2^{2^{2^{33}}}$, §52) | Hybrid $L^2$/$L^1$ telescoping using $\iota = b$ in §6.5 + $t^2$ method obstruction (§6, §52) |
| Prop. 7.1 count at $t = 2^{66176}$ | — | $2^{-207} t^{-25/11} X$ | **$2^{-20} X / (t^2 \log t)$** (separate Wide `q=13` census, audited, §52; standalone $2^{-26}$ / $2^{-41}$ §6) | Harmonic $L^2$ shifted-clock census on Wide $q=13$ + `B3` $H \le 24$ (§6, §52) |
| Ordinary step rate $c_{\mathrm{ord}}$ | $3/\log(4/3) \approx 10.4281785$ | $10.46$ | **$10.4281785$** ($\frac{3}{\log(4/3)} + 2^{-2^{30}}$, audited, §3/§52) | $\sqrt{\delta \log \delta}$ terminal mask + exact step sum (§3, §52) |
| Accelerated step rate $c_{\mathrm{acc}}$ | $1/\log(4/3) \approx 3.4760595$ | $3.4881$ | **$3.4760595$** ($\frac{1}{\log(4/3)} + 2^{-2^{30}}$, audited, §3/§52) | Same (§3, §52) |
| Sublinear excess (all $N \ge 1$) | — | linear gap | **`187 / 482`** (audited, §52; `170 / 439` §47–§51; `+257/+663` unmod. §3) | Single-set uniform bound, no diagonalization (§3, §52) |
| Reachability threshold $X / t_1$ (Prop. 6.9) | — | $2^{2^{352}}$ ($J_c = 23000$) | **$2^{2^{111}}$** (tower-33 Tier 1C, §52); **$2^{2^{110}}$** (separate Wide `q=13` census, §52); **$2^{2^{122}}$** (Zero-Case-3) | Shifted histogram + `B5+B6+B8-o` + $L^2$ coupling (§8, §52) |
| Section 4 offset tail & direct transfer | $1.9111/x$ | $7/(x+2)$, $2^{2^{2^{163}}}$ | **$1.94/(x+3/2)$**, $17.67\times$ stack $\implies$ **$2^{2^{2^{159}}}$** (audited) | Near-Goldie tail + sharpened Lemma 4.7 ($8.9\times$) + finite-ratio transfer ($1.99\times$) (§9) |

---

## 1. Fixed-depth seed blocks lower $D_A$ from $2^{2^{2^{163}}}$ to $2^{2^{2^{139}}}$

In Lau's Proposition 16.5 (`lau.txt` lines 6951–6978), the histogram bound $3^q \Xi_{j,q}(t;y) < 344\, j^{5/2} g^{j/2}$ multiplies the length spread $2\sum_{i<j}\ell^c_{\delta_i}+1 < 37170\sqrt{j}g^{j/2}$ by the per-length degree spread $R_\Sigma < j^2/82$ (Lemma 16.4(2), caused by accumulated first-crossing overshoots $R_i = 29 + \lfloor i/56 \rfloor$). At $j_0 = 9853$, $j_0^2/82 \approx 1.18\times 10^6 \approx 2^{20.18}$ accounts for over 20 bits of excess in $E_j$.

### Proof

Retain Lau's exact scale sequence $b_0 = 16544$, $b_{i+1} = b_i + \lceil b_i/100 \rceil$ ($g = 101/100$), Lau's exact offset selector `(5.5)`, Lau's exact joint-law table (Lemma 6.5 / Lemma A.10), and Lau's **unmodified** Fourier bounds $B_F(b), B_F(o)$ (Theorem 14.6). Replace only the seed block families $\mathrm{FC}(\delta_i, R_i)$ ($i \ge 0$) with **fixed-depth blocks** (grafted from Shaik §4 `G.fixedseed` and Lemma 6.7–6.8):
$$V_i := \bigl\{v \in \mathbb{Z}_{\ge 1}^{b_i} : |\deg(v) - 2b_i| \le m_i\bigr\}, \qquad m_i := \left\lceil 2\sqrt{b_i z_i} + \frac{z_i}{\log 2} \right\rceil.$$
The terminal extension $\mathrm{FC}^{\mathrm{term}}_X(w, b_j, R_j^{\mathrm{term}})$ at $j \ge J_c$ remains first-crossing.

1. **Pole-preserving geometric Chernoff bound (Shaik Lemmas 6.7–6.8).** For $a_1 \sim \mathrm{Geom}(1/2)$, $f(\theta) = \log \mathbb{E}[e^{\theta(a_1 - 2)}] = -\theta - \log(2 - e^\theta)$ satisfies $f''(\theta) = \frac{2e^\theta}{(2 - e^\theta)^2} \le 2$ for $\theta \le 0$ and $\log\mathbb{E}[e^{\theta(a_1-2)}] \le \frac{\theta^2}{1 - \theta/\log 2}$ for $0 \le \theta < \log 2$. Hence for every $d \ge 1$ and $z > 0$,
   $$\mathbb{P}\!\left(|\deg_d(W) - 2d| \ge 2\sqrt{dz} + \frac{z}{\log 2}\right) \le 2e^{-z}, \qquad \mathbb{P}\!\left(\deg_d(W) - 2d \le -x\right) \le e^{-x^2/(4d)}.$$
   Thus $1 - \mathrm{mass}(V_i) \le 2e^{-z_i}$, with no overshoot cap loss $2^{-(R_i+1)}$.
2. **Elimination of $R_\Sigma$ in Proposition 16.5.** Every word $w \in \overline{L}_j$ has the single exact length $D_j = \sum_{i<j} b_i$ and degree in $[2D_j - M_j, 2D_j + M_j]$ where $M_j = \sum_{i<j} m_i$. Therefore the number of distinct `(length, degree)` pairs in Lemma 16.4 drops from $O(j^{5/2} g^{j/2})$ to $2M_j + 1 = O(\sqrt{j} g^{j/2})$, cutting $E_j$ by a factor of $\approx 2.4 \times 10^6 \approx 2^{21.2}$.
3. **Exact schedules and side conditions.**
   - *Simple schedule* ($z_0 = 20$, $z_i = \frac{3}{2}\log b_i$ for $i \ge 1$): $j_0 = 8231$, $\sum_{j \ge j_0} E_j \le 0.852071 < 6/7$, $d_0 = \sum_{i<j_0} b_i + \lfloor b_{j_0}/4 \rfloor \approx 6.17 \times 10^{41}$, $4 + d_0 \log_2 3 < 0.7016 \cdot 2^{140}$, giving $D_A \le 2^{2^{2^{140}}}$.
   - *Tuned schedule* ($z_i = 64$ for $i \le 8150$, $z_i = 64 + \frac{3}{2}(i - 8150)\log g$ for $i > 8150$): $j_0 = 8192 = 2^{13}$, $\sum_{j \ge j_0} E_j \le 0.852666 < 6/7$, $d_0 \approx 4.1855 \times 10^{41}$ ($\log_2 d_0 \approx 138.2644$), $4 + d_0 \log_2 3 < 0.9519 \cdot 2^{139}$, giving **$D_A \le 2^{2^{2^{139}}}$**.
   - *Downstream audit (independently audited PASS):* $1 - p_0 \le 3.21\times 10^{-28} < 5\times 10^{-8}$ and $\sum_{i \ge 1} (1 - p_i) \le 2.64 \times 10^{-24} < 1/200$ preserve Lemmas 6.5–6.6 and Proposition 6.7 verbatim; $4e_{b_i} + m_i + 1 < (2 - \log_2 3)b_i$ preserves Lemma 5.3 ($s_{w_{<i}} \ge 16^{b_i}$); $Q = b_j + k_{j+1} < 2b_j$ preserves Lemma 16.3; source spread $s_{w'}/s_w \le 2^{2M_j+1}$ satisfies consecutive overlap (Lemma 6.8) and gives at most $2M_j + 2$ terminal shifts (Lemma 6.10), so with Lau's unmodified $M_o$, $T_{33950} \le 9.46 \times 10^{-10} < 2^{-29}$ and reachability for this fixed-depth variant is $B_{\mathrm{reach}} < 2^{507} \ll 3^{d_0}$.

Because this reduction leaves Lau's Fourier bounds $B_F(b), B_F(o)$ and growth rate $g = 101/100$ untouched, it composes orthogonally with subsequent Fourier, mixing, and schedule improvements.

### One-period seed selection

Combining Shaik's pointwise cap $0 \le Z_{j_0}(y) \le 2^{d_0}$ (downward tree induction) with single-period exclusion of the at-most-one $S$-periodic candidate seed perturbs the average of $Z_{j_0}$ over the $3^{d_0 - 8}$ residues in $[6275]_8$ by at most $3^8 (2/3)^{d_0} \ll 10^{-100}$. Thus a non-periodic seed $t_1$ with $Z_{j_0}(t_1) > 13/15$ exists in the first period $0 \le i < 3^{d_0}$ alone: $a \le 66177 + 2 \cdot 3^{d_0}$, $t_1 < 2^{2.0001 \cdot 3^{d_0}} t$ (cutting Proposition 7.4's $\log_2 D_A$ threshold by $> 2.4998\times$ relative to Lau's $2^{5 \cdot 3^{d_0}} t$).

Replay command (exits 0, verifies all exact integer/rational checks for §1 and §5):

```sh
python3 scripts/lau_density_fixed_depth.py | cmp - results/lau-density-fixed-depth.json
```

---

## 2. Fejér–Fourier seed lemma: saving $3^{-109}$ ($-172.6$ bits off $\log_2\log_2 D_A$)

For any target $t$ with $3 \nmid t$, let $c_t(i) = (4^i t' - 1)/3$ ($t' = 2^{a_\circ} t \equiv 1 \pmod 3$) be Lau's candidate seed progression from Lemma 7.2.

### Proof

1. **Two-good-residue single-period selection.** Applying Proposition 16.5 to any positive odd representative of $y \in G_{d_0}$ with $f = \rho_{k_{j_0}}$ ($\langle f \rangle = 1$) bounds $Z_{j_0}(y) \le M_{\max} = 344 j_0^{5/2} g^{j_0/2} < 2^{112.32}$. Reverse Markov immediately forces at least two distinct good residues in $[6275]_8$ for all $d_0 \ge 84$, giving $a \le 2 \cdot 3^{d_0} + 66179$ and reducing the effective coefficient $C_{\mathrm{eff}}$ in $\log_2 D_A \sim C_{\mathrm{eff}} 3^{d_0}$ from $16$ to $2\kappa$ ($50/11$ at $\kappa = 25/11$, or $4.04$ at $\kappa = 2.02$). For $t_{\mathrm{odd}} = 1$ (Corollary 1.2), $S(1) = 1$ and $c_t(i) > 1$ imply no candidate is ever $S$-periodic.
2. **Fejér–Fourier seed reduction.** For every word $w \in \overline{L}_{j_0}$, $|w| + 1 \ge k_{j_0}$ (for all $j_0 \ge 1$). Because $\operatorname{ord}_3(4^{3^r} - 1) = r + 1$, along the sub-progression $i = i_w + 3^{|w|} m$ of indices where $w$ is valid at $c_t(i)$, the source $\mathrm{src}(w, c_t(i_w + 3^{|w|} m)) \equiv z_w + d_w m \pmod{3^{k_{j_0}}}$ is an exact arithmetic progression with $3 \nmid d_w$. Averaging $Z_{j_0}(c_t(i))$ against the nonnegative Fejér weight $W$ on $0 \le n \le 2N - 2$ ($i = i_0 + 3^q n$, $N = c \cdot 3^{d_0 - R - q}$, $c \in \{1, 2\}$) decomposes exactly over each sub-progression $n \equiv n_w \pmod{3^{|w|-q}}$, annihilates all frequencies of conductor $\le 3^{d_0 - R - |w|}$, and by exact Parseval (with zero logarithmic loss) gives
   $$\mathbb{E}_W[Z_{j_0}] \ge \mu_Y \left(1 - E(R, c) \left(\frac{D_F(\iota)}{k_{j_0} - R + 1}\right)^{A_\iota}\right), \qquad E(R, 1) = 3^R - 1,\quad E(R, 2) = \frac{3^R - 2}{2}.$$
   At Lau's baseline ($j_0 = 9853$, $A_b = 17/10$), exact 10th-power integer verification certifies $(R = 108, c = 2)$ for threshold $13/15$ and $(R = 109, c = 2)$ for Proposition 7.1's threshold $6/7 + 2^{-28}$, giving $a \le 8 \cdot 3^{d_0 - 109} + 53055$ and $\log_2 D_A < 2^{-168} \cdot 3^{d_0}$ (saving $172.58$ bits in $\log_2\log_2 D_A$ relative to Lau's $16 \cdot 3^{d_0}$). By Parseval, Fejér is optimal within a factor of $2$ among all nonnegative weights on $[0, L)$ given only uniform Fourier decay.
3. **Sharp tower rounding at fixed $j_0 = 9853$ (independently audited PASS for claims 1–3).** Using the exact continued-fraction convergent $3^{15601} < 2^{24727}$ and exact $d_0^{\mathrm{exact}} = k_{j_0} + \sum_{i<j_0}(\delta_i + \ell^c_{\delta_i})$, at fixed $j_0 = 9853$ we certify $D_A = 2^{2^{13999 \cdot 2^{149}}}$ ($\log_2^{\circ 3} D_A \approx 162.7730$), while proving $2^{2^{2^{162}}}$ is obstructed at fixed $j_0 = 9853$ (requiring $j_0 \le 9799$, already bypassed by §1's $j_0 = 8192$). Note that the Fejér reduction $R = O(\log d_0)$ is hard-capped by $R \le k_{j_0} \approx d_0/401$, so it improves $\log_2\log_2 D_A$ by $\approx 168.6$ bits without lowering the tower notation $K = 163$ on its own.

Replay command (exits 0):

```sh
python3 scripts/lau_density_fejer_seed.py | cmp - results/lau-density-fejer-seed.json
```

---

## 3. Master sublinear-excess step bounds and near-limit linear constants

Recall the heuristic Syracuse and ordinary Collatz step rates:
$$\frac{1}{\log(4/3)} = 3.476059496782206910\ldots, \qquad \frac{3}{\log(4/3)} = 10.428178490346620731\ldots$$

### Proof

Replace Lau's terminal mask `(5.9)` ($2|v| \le H_{\delta_j, u_w}(|v|) + \lfloor \delta_j / 8 \rfloor$) with
$$2|v| \le H_{\delta_j, u_w}(|v|) + M(\delta_j), \qquad M(\delta) := \left\lceil \sqrt{27\,\delta\,\lceil \log_2 \delta \rceil} \right\rceil.$$
All other parameters of Lau's construction ($D_A$, $c(t)$, $j_0$, $J_c$, $\delta_0$, $g$, $R_j$, Sections 4.2–4.4, 5.1–5.2, 6.1–6.3, 9–14, 16) are unchanged.

1. **Unrestricted lower maximal inequality (Lemmas 4.2(b) and 15.4(3)).** For $s \le 0$ and $u = e^s \in (0, 1]$, $(\log M_{\mathrm{geo}})''(s) = \frac{2u}{(2-u)^2} \le 2$ (as $2(2-u)^2 - 2u = 2(1-u)(4-u) \ge 0$), so $\log M_{\mathrm{geo}}(-t) \le t^2$ for all $t \ge 0$. Applying Doob's maximal inequality to the nonnegative submartingale $X_i = e^{-t(\deg_i(W) - 2i)}$ at $t = x/(2d)$ gives
   $$\mathbb{P}\!\left(\min_{1 \le i \le d} (\deg_i(W) - 2i) \le -x\right) \le \exp\!\left(-\frac{x^2}{4d}\right) \qquad (\forall d \ge 1,\ x > 0).$$
2. **Sharpened Lemma 15.7' (Proposition 6.11 unchanged).** Any word $w \in \mathrm{FC}_u(\delta, R)$ failing the modified mask has $t = |w| - 1 \le D < \frac{8}{5}\delta$ with $\deg_t(w) - 2t \le -M(\delta)$. By prefix-disjointness and Lemma 15.4(3), the failure mass is at most $\exp(-5 M(\delta)^2/(32\delta)) \le \exp(-\frac{135}{32}\log_2\delta) < \delta^{-6} \le 2^{113}\delta^{-6}$ (using $\frac{135}{32} = 4.21875 > 6 \cdot \frac{347}{500} > 6 \log 2$). Thus Proposition 6.11 holds verbatim, and the census reduction $v \mapsto v'$ (Section 6.5) preserves the mask identically since it preserves $|v|$.
3. **Zero linear loss in Section 8 (Lemmas 8.1'–8.3' and Proposition 8.4').**
   - Retaining the blockwise floor $x_k \ge 2^{12\delta_i/5} \ge 2^{39705}$ in Lemma 8.2(1) reduces $\mathcal{E}'_{\mathrm{step}} = \sum_{k=1}^{|wv|} \log(1 + \frac{1}{3x_k})$ to a pure constant $< 2^{-39690}$ (swallowed by the seed step $\log(t_1/t)$).
   - Splitting $d \ge \delta_i$ ($\lceil m \log_2 3 \rceil \ge m \log_2 3$) and $d < \delta_i$ ($B_0(m) \le 2m \implies H \ge 2d$) removes Lau's $-j$ rounding loss from Lemma 8.2(3).
   - Exact scale-sum sandwich $101\delta_j - 100\delta_0 - 99j \le \delta_\Sigma \le 101\delta_j - 100\delta_0$, together with $101^{209} > 8\cdot 100^{209} \implies \delta_j > 2^{344}$ for $j \ge 23000$, yields $c'_{\mathrm{src}} = 2861/10000$, $\log(s/t) \ge 28.896\,\delta_j > 2\delta_j$, and the exact identity $\frac{\log 6}{\log(4/3)} + 1 = \frac{3\log 2}{\log(4/3)}$.

This yields four simultaneous certified bounds (all verified with zero floating-point arithmetic):

- **Master sublinear-excess theorem (all $N \ge 1$, all $j \ge 23000$):**
  $$N_{\mathrm{acc}}(n) \le \left\lfloor \frac{\log(n/t)}{\log(4/3)} + 257\sqrt{\log(n/t)\,\log\log(n/t)} \right\rfloor, \qquad N_{\mathrm{ord}}(n) \le \left\lfloor \frac{3\log(n/t)}{\log(4/3)} + 663\sqrt{\log(n/t)\,\log\log(n/t)} \right\rfloor.$$
- **Linear constants at $J_c = 23000$ (Proposition 7.1 threshold):** $c_{\mathrm{acc}} = \frac{1}{\log(4/3)} + 2^{-162} < 3.4760595$ and $c_{\mathrm{ord}} = \frac{3}{\log(4/3)} + 2^{-161} < 10.4281785$ (47 matching fractional digits; under §1's fixed-depth schedule at $J_c = 33950$, excess drops to $< 2^{-238}$ and $< 2^{-237}$).
- **Linear constants at Lau's $D_A = 2^{2^{2^{163}}}$ (all $N \ge 1$):** $c_{\mathrm{acc}} = \frac{1}{\log(4/3)} + 2^{-2^{161}}$ and $c_{\mathrm{ord}} = \frac{3}{\log(4/3)} + 2^{-2^{161}}$.
- **Explicit quantitative Shaik corollary:** For every $\varepsilon \in (0, 1]$, every $3 \nmid t$, and every $N \ge \max(D_A t, \, 32 t \exp(2A\log(2A)))$ with $A = 663^2 / \varepsilon^2$, at least $\lfloor c(t) N \rfloor$ odd $n < N$ satisfy both linear bounds with rate $+ \varepsilon$, using one density $c(t)$ independent of $\varepsilon$.
- **Multi-step seed compatibility:** For any $K$-step seed with $A_{\mathrm{seed}}$ halvings, the step bounds hold at zero extra cost whenever $A_{\mathrm{seed}} \ge 2.482\,K + 1$ unconditionally (or $A_{\mathrm{seed}} \ge 2.006\,K + 1$ when all intermediate states $\ge 100$).

Replay command (exits 0):

```sh
python3 scripts/lau_density_step_bounds.py | cmp - results/lau-density-step-bounds.json
```

---

## 4. Generalized stopped stages for $\iota = o$: slashing $\log_2 B_F(o)$, reachability, and target exponent $\kappa$

In Lau's Table 1 (`lau.txt` Appendix A), the census parameter set $\iota = o$ ($A_o = 2.1193$, $a_o = 1.8693$) uses $r_o = 10$ plain trace steps ($(77/100)^{10} \approx 0.0733$) rather than Section 13.7 stopped stages, causing $\log_2 B_F(o) \approx 325.794$, $J_c = 23000$, reachability $2^{2^{352}} t_1$, and target exponent $\kappa = 25/11 \approx 2.2727$.

### Proof

We extend Section 13.7 (Lemmas 13.21–13.22) to arbitrary stage counts $k \ge 1$ and per-stage gap/step pairs $((t_s, \omega_s))_{s=1}^r$ with $\omega_s \ge 680$, $4 \mid \omega_s$, and $h_{\mathrm{st}, s} = \omega_s/4 + T + 1$. Using Lau's unmodified Lemma 13.11(1), Lemma 13.12(2), and Lemma 13.13, any black point with $\operatorname{gap}(e) \ge \omega_s$ has paid first-passage mass strictly below the certified rational $b_s \ge (77/100)^{t_s}$ from Lemma 13.12(2). Shifting $p_0 = T + 1 + (t_1 - 1) h_{\mathrm{st}, 1}$ and $p_s = \max(g(p_{s-1}), t_s^{\mathrm{end}} + (t_{s+1}-1) h_{\mathrm{st}, s+1})$ ensures every departure of stage $s$ occurs before $p_{s-1}$ and yields $e_k = \prod_{j=1}^k b_j$ for all $0 \le k \le r$ (saving one full schedule step). Choosing $(4, 1024)$ or $(4, 1280)$ at stage 1 shrinks $p_0$ by $3.5\times$, while large $\omega_s$ at stages $s \ge 2$ drives $b_s \to 0.30547 \approx q_{\mathrm{mass}}$, cutting the asymptotic cubic growth $\log_2 B_F(A)$ from $13.65\, A^3$ (plain trace) to $\frac{(\log(400/83))^2}{\log 2 \cdot \log(1/q_{\mathrm{mass}})} A^3 \approx 3.00824\, A^3$ ($4.538\times$ smaller).

All 36 Fourier configurations below pass exact integer/rational verification of Case 1, Case 2, Case 3 ($B < 1$), Lemmas 13.15, 13.18(2), 13.21'–13.22', 13.25, and 14.1–14.5 (the stopped-stage Fourier bounds $\log_2 B_F(o) \le 115.180$ at $A_o = 2.1193$ and $\le 127.874$ at $A_o = 9/4$ are independently audited PASS). **Scope note:** For $A_o \le 9/4$ ($a_o \le 2$), this proves $\kappa = 901/400 = 2.2525$ unconditionally via Lau's §6.5 (already superseded by §6's $t^2$-type bound below). For $A_o > 9/4$ ($a_o > 2$), Lau's Lemma 4.7 $15n^{-2}$ tail caps $a_{\mathrm{eff}} \le 2$ unless §4.3/Prop. 4.1 (`G1`, including scaling $h = \lceil \sqrt{8\max(16, K+1) n \log n} \rceil$ in Lemma 4.7 (4.12) once $a_o > 16$, i.e. $A_o > 16.25$), Lemmas 13.25/14.3/14.5 (`G3`), and for $a_o > 8$ Lemma 6.13 (`G2`) are rewritten; accordingly, the $\kappa_\infty$ column for $A_o > 9/4$ is **conditional on G1/G3 (and G2 for $a_o > 8$)**, and the $J_c$ / reachability columns in this table are floating-point estimates (for $J_c < 11910$, eq. (6.9)'s decay base $0.993$ also needs tightening to $0.9931$; rigorous reachability bounds are proved in §8).

| $A_o$ | $a_o$ | $\kappa_\infty = 2 + \frac{1}{2a_o}$ ($A_o > 9/4$: conditional) | Track 2 $\log_2 B_F(o)$ ($r$, exact) | $J_c$ (float est.) | Reachability (float est.) | Status / downstream requirements |
| ---: | ---: | ---: | ---: | ---: | ---: | --- |
| *Lau 2.1193* | *1.8693* | *2.2675 (25/11)* | *325.794 (10 plain)* | *23000* | *$2^{2^{352}}$* | *Baseline* |
| **2.1193** | 1.8693 | 2.2675 | **115.180** ($3$) | ~10161 | ~$2^{2^{166}}$ | Audited Fourier PASS (re-tuning eq. (6.9) base needed if $J_c < 11910$) |
| **2.2500** | 2.0000 | 2.2500 ($\kappa = 901/400$) | **127.874** ($3$) | ~9853 | ~$2^{2^{161}}$ | Audited Fourier PASS; proves $\kappa = 901/400$ unconditionally |
| **3.0000** | 2.7500 | 2.1818 *(cond.)* | **227.396** ($4$) | ~9853 | ~$2^{2^{161}}$ | Conditional on G1 ($\bar{j} = \lceil 3\log_2 n \rceil$) and G3 |
| **3.5300** | 3.2800 | 2.1524 *(cond.)* | **324.067** ($5$) | ~9853 | ~$2^{2^{161}}$ | Conditional on G1 ($\bar{j} = \lceil 4\log_2 n \rceil$) and G3 |
| **8.0000** | 7.7500 | 2.0645 *(cond.)* | **2377.371** ($11$) | ~23035 | ~$2^{2^{351}}$ | Conditional on G1 ($\bar{j} = \lceil 8\log_2 n \rceil$) and G3 (Case-2 `999/1000`) |
| **20.0000** | 19.7500 | 2.0253 *(cond.)* | **29442.420** ($28$) | ~106143 | ~$2^{2^{1544}}$ | Conditional on G1, G2 ($C_{\mathrm{cl}} = 20$), and G3 |
| **50.0000** | 49.7500 | 2.0101 *(cond.)* | **416546.743** ($68$) | ~588532 | ~$2^{2^{8469}}$ | Conditional on G1, G2, and G3 ($K_u = 2^{20}$; keeps $c \le 128$, $A_o < 51.093$) |

Note on `lau.txt` Definition A.2 (`lines 7037–7055`): PDF text extraction shifts columns; cross-checking `CollatzPosDens/Transfer/S02Z.lean` confirms $z = 133/3125$, reproducing Lau's $1 - B_o = 0.019300993707926\ldots$ and $1 - B_b = 0.002435391461730\ldots$ bit-for-bit.

Replay command (exits 0):

```sh
python3 scripts/lau_density_census_pareto.py | cmp - results/lau-density-census-pareto.json
```

---

## 5. Census prefactor improvements and verified obstruction ledger

### Positive census grafts (`+30` bits on Proposition 7.4)

Combining three grafts from Shaik into Lau's Section 6.5 (verified in `scripts/lau_density_fixed_depth.py`):
1. **Harmonic odd-residue capacity** replaces Lau Proposition 6.12's factor $44$ by $\frac{4}{3}(\frac{3^q}{X} + \frac{5}{2}\log 2) < 2.3105$ on $[X, 32X)$ ($19.04\times$ smaller) and $< 0.93$ on $[X, 4.03X)$ ($47.3\times$ smaller).
2. **Shaik Lemma 6.7–6.8 MGF in Lemma 6.13** cuts the clipping numerator from $2^{13} = 8192$ to $< 317$ for all $n \ge 2^{80}$ ($25.86\times$ smaller).
3. **Exact fan identity** $\sum_{i \ge 0} 4^{-i} \rho_m(\mathrm{lift}_i(s)) = \frac{2}{3}\rho_{m+1}(\frac{3s+1}{2})$ gives a further $4/3\times$ gain (with clipping level $m := \min(k_j + 1, n)$ ensuring $1 \le m \le n$ in Lemma 6.13 even when $k_j \ge n$).

On Lau's unmodified $[X, 32X)$, $2^{365}$, and $2^{-29}$ inputs, Proposition 7.1 improves from $2^{-207} t^{-14/11}$ to **$2^{-182} t^{-14/11}$** ($+25$ bits). Using a constant-mesh ($M = 100$) radius-$4.03$ shell (where the $100\times$ shift multiplier keeps $100 \cdot T_{23000} < 2^{-58} \ll 2^{-29}$) and 20 disjoint odd shells improves Proposition 7.4's odd count from $2^{-212} t^{-25/11} X$ to **$2^{-182} t^{-25/11} X$** ($+30$ bits).

### Verified obstructions (routes ruled out)

1. **Shaik Appendix E Fourier bound (Theorem E.1):** Even at $B = 2$, $\log_2^{\circ 3} C_2^{\mathrm{loc}} > 164.5$, at least two tower levels worse than Lau's $\log_2 B_F(b) < 88.12$ and $\log_2 B_F(o) < 325.79$.
2. **Shaik §6 head localization:** Loses $\frac{1}{2}(\log 2) v^2$ in the mixing exponent vs Lau §4.3's $1/4$.
3. **Shaik §§9–12 exponential fractional moments (`cFM`, `cFM,16`, `ccomp`, `qst`):** All grow exponentially in coarse level $m$ (best certified rate $e^{0.037448 m}$); at Lau's coarse level $m > 2^{193}$, they add an entire tower height ($> 2^{2^{188}}$). Lau's polynomial clipping (Lemma 6.13) beats Shaik for all $m \ge 860$.
4. **Shaik Appendix D Proposition D.4 (bounded relative entropy):** Yields a uniform $D_1^\infty$, but the hinge tail $D_1^\infty / \log B$ forces $B > \exp(2^{30} t)$ — exponential in $t$ rather than polynomial.
5. **Sublinear step-excess barrier (heuristic):** Under the Lau/Mazur block-family architecture, $O(\sqrt{\log(n/t)\log\log(n/t)})$ excess is the heuristic asymptotic floor unless replaced by a joint $3$-adic/degree local CLT.

## 6. Hybrid $L^2$/$L^1$ census: $t^{25/11} \to t^2(1 + 2^{-5\cdot 3^{d_0}}\log t)$ and $t^2$ census method obstruction

In Lau's Section 6.5 (eqs. (6.12)–(6.13)), bounding $\rho_{k_j} - \rho_n \circ \mathrm{pr}_{k_j,n}$ in $L^1$ forces $44 t M_o(n) \ll 2^{-29}$, hence $n \asymp t^{1/a_o}$ and clipping height $B \asymp t\sqrt{n\log n} \asymp t^{1 + 1/(2a_o)}\sqrt{\log t}$, yielding $\#\mathrm{Src}_{j,X}(t) \gtrsim X/t^{25/11}$ even with $\iota = o$.

### Proof of Theorem 1.3' (independently audited PASS; uniform-in-$t$ form $c^*(t)$)

1. **Sharpened offset tail (Lemma 4.3').** Induction on $n$ with exact rational polynomial certificates proves $\mathbb{P}(\mathrm{off}(W_{\le n}) \ge x) \le \frac{3}{x+2}$ for all $x \ge 0$ (replacing Lau's $\frac{7}{x+2}$).
2. **Unconditioned $L^2$ local mixing (Lemmas 4.4' and 4.7') and hybrid telescoping (Proposition 4.1').** Retaining Parseval's $L^2(G_n)$ norm in Lemma 4.4 (before Lau's Cauchy–Schwarz downgrade to $L^1$) together with Lemma 4.5 ($3^n \sum_y \Gamma_{d,j}(y)^2 \le (|I_j|+2)p_{d,j}$), Minkowski's inequality, and Abel summation with Lemma 4.3' gives, **pointwise on $G_q$** for every $q > m_0 \ge \lceil K_{\mathrm{hoeff}} L_{\mathrm{base}} \rceil$,
   $$\rho_q - \rho_{m_0} \circ \mathrm{pr}_{q, m_0} \le \Psi + \Phi^{\mathrm{rest}}$$
   with $\Psi, \Phi^{\mathrm{rest}} \ge 0$ vanishing on $\{3 \mid y\}$, $\langle \Phi^{\mathrm{rest}} \rangle_q \le \frac{2e^{-L_{\mathrm{base}}}}{1 - e^{-\gamma_L}} + \frac{3}{C_x t(1 - 2^{-\gamma_x})}$, and $\|\Psi\|_{L^2(G_q)}$ controlled exclusively by Lau's unmodified bootstrap Fourier bound $\iota = b$ ($A_b = 17/10$, $a_b = 29/20$, $D_F(b) = 535450934240100$), eliminating $\iota = o$ from Section 6.5 (Proposition 6.11 still uses $\iota = o$ unless replaced as in §8). Note: the $h_r \le \delta n_r$ check holds directly at every step including the truncated final step $m_K = q$.
3. **Fixed-binary-clock clipping (Lemmas 6.13' and 6.13'').** Clipping at fixed binary clock $N = \lceil m \log_2 3 \rceil - 1$ matches Lemma 4.5's packing bound $x + 2$ directly against Lemma 4.3''s $\frac{3}{x+2}$, yielding $0 \le \underline{\rho}_m \le \min(\rho_m, U)$ with $\langle \rho_m - \underline{\rho}_m \rangle_m \le 2e^{-L} + 3K/U$ for $m \ge 26L$ ($K \le 2\lceil\sqrt{NL/2}\rceil + 1$), and $\le 2e^{-L} + (110L + 138)/U$ for $1 \le m < 26L$.
4. **Harmonic $L^2$-aware census (Proposition 6.12').** For every individual odd non-$S$-periodic $t \ge 16^{16544}$, every source $s \in S = \mathrm{Src}_{j,X}(t) \subset [X, 32X)$ is produced by at most one word $wv'$ with $a_s := \upsilon_s/t = \mathrm{wt}(wv')/t < 1/s$. Odd spacing $2 \cdot 3^q$ gives $w_r = \sum_{[s]_q = r} a_s \le T_0 / 3^q$ with $T_0 = \frac{3^q}{X} + \frac{5}{2}\log 2 < 1.733$, and $\sum_{i \ge 0,\, 3 \nmid \mathrm{lift}_i(s)} 4^{-i} \le \frac{80}{63}$. Applying Cauchy–Schwarz over $(s, i)$ to the $\Psi$ term (using $w_r \le T_0/3^q$ on $\Psi(\mathrm{lift}_i(s))^2 \ge 0$) gives, with $U_{\mathrm{src}} = \sum_{s \in S} a_s \le \#S / X$,
   $$\frac{Z_{j,X}^{\mathrm{term}}(t)}{t} \le \frac{80}{63} U_{\mathrm{clip}} U_{\mathrm{src}} + \sqrt{\frac{80}{63}\cdot\frac{4}{3} T_0}\,\sqrt{U_{\mathrm{src}}}\,\|\Psi\|_{L^2(G_q)} + \frac{4}{3} T_0 \langle \Phi \rangle_q.$$
   Because $\|\Psi\|_{L^2}$ meets $\sqrt{U_{\mathrm{src}}} \sim (t\sqrt{\log t})^{-1}$ rather than $1$, the clipping level $m_0$ only needs to grow like $O(\log t)$ asymptotically (taking $\Psi = \Phi^{\mathrm{rest}} = 0$ directly at the boundary $k_j = m_0(\lambda)$). Solving the resulting quadratic across all four exhaustive cases of $(k_j, \log t)$ certifies **Proposition 7.1'**:
   $$\#\mathrm{Src}_{j,X}(t) > \frac{2^{-C_0} X}{t^2 \log t} \qquad (\forall t \ge 16^{16544},\ \forall k_j \ge 1),$$
   with $C_0 = 89$ as a verbatim drop-in ($Z_{\min} = 2^{-29}$, asymptotic $C_0 = 71$) and **$C_0 = 41$** when retaining Lau Proposition 7.3 + Lemma 6.3's exact margin $Z_{\min} = 29/1000$ (asymptotic $C_0 = 24$; a $>2^{18198}\times$ improvement at $t = 2^{66176}$). Proposition 7.4's census requirement on $\log_2 D_A$ drops from $\frac{125}{11}\cdot 3^{d_0}$ to $< 10.001 \cdot 3^{d_0}$. Using the slack $16\cdot 3^{d_0} - 10.001\cdot 3^{d_0} > 5\cdot 3^{d_0}$ in $D_A$ via $\log t_1 < (5\cdot 3^{d_0}\log 2)(1 + \frac{\log t}{5\cdot 3^{d_0}\log 2})$ gives the **strictly-better-for-all-$t \ge 1$** density
   $$c^*(t) = \frac{1}{t^2\bigl(1 + 2^{-5\cdot 3^{d_0}}\log t\bigr) D_A}$$
   (whereas the unscaled $1/(t^2(1+\log t)D_A)$ falls below Lau's $t^{-25/11}/D_A$ for $2 \le t \lesssim 3300$). In particular, $c^*(t) \ge t^{-25/11} D_A^{-1}$ for every $t \ge 1$, $c^*(t) \ge (2 t^2 D_A)^{-1}$ for all $t \le \exp(2^{5\cdot 3^{d_0}})$, and $c^*(t) \ge (t^{2+\varepsilon} D_A)^{-1}$ at the same $D_A$ for every $\varepsilon \ge 2^{-5\cdot 3^{d_0}}$.

### Sharpness of the $t^2$ barrier (Theorem 2.1 — census method obstruction)

Because $M_r := \mathrm{wt}(W_{\le r}) = 3^r 2^{-\deg_r(W)}$ is an exact nonnegative martingale with $\mathbb{E}[M_0] = 1$ and jump ratio $\le 3/2$, optional stopping at $\tau_B = \inf\{r \ge 1 : M_r \ge B\}$ constructs explicit sets $E_B \subset G_q$ ($q \ge q_0(B)$) with $|E_B|/3^q \le B^{-2}$ and $3^{-q}\sum_{y \in E_B} \rho_q(y) \ge (2B)^{-1}$. Taking $B \asymp t$ produces adversarial source sets $S_{\mathrm{adv}} \subset [X, 32X)$ of size $\#S_{\mathrm{adv}} \le (1 + o(1))(1 - \varepsilon)^{-2} \frac{62 c_0^2}{T^2} \frac{X}{t^2}$ satisfying the census inequality with $\Omega(1)$ terminal weighted mass, and gives $\langle (\rho_q - B_0)_+ \rangle_q \ge (16 B_0)^{-1}$. This is a **method obstruction** showing no pure census inequality can beat $O(X/t^2)$ (not a bound on the true number of Collatz predecessors); the pre-census clipping remark against Proposition 16.5 is heuristic.

Replay command (exits 0):

```sh
python3 scripts/lau_density_census_t2logt.py | cmp - results/lau-density-census-t2logt.json
```

---

## 7. Multi-step $3$-adic reachability: $\deg(w) \le 3^{(2 d_0 / \log_2 d_0)(1+o(1))}$ and drop-in $D_A = 2^{2^{2^{156}}}$ (independently audited)

Lau's Proposition 7.3 takes a single backward step $t_1 = (2^a t - 1)/3$, forcing $\deg(w) \asymp 3^{d_0}$ by multiplicative order mod $3^{d_0+1}$.

### Proof (completely elementary, self-contained drop-in for Proposition 7.3)

1. **1-step non-periodic prefix + Section 8 compatibility.** Starting from any $t \ge 1$ ($3 \nmid t$), one of the three candidates $x_1^{(r)} = (2^{a_\circ + 2r} t - 1)/3$ ($r \in \{0, 1, 2\}$, $a_\circ \ge 66180 + 2(m+1)$) is odd, coprime to $3$, and non-$S$-periodic. Every valid $m$-step extension $w'$ from $x_1$ produces an automatically non-$S$-periodic $t_1 = \mathrm{src}(w', x_1)$ with all intermediate states $> 2^{66176 + m + 1} t > 4096$, preserving Propositions 7.1 and 7.4 verbatim. For Section 8 (Proposition 8.4), the single backward step $3t_1 + 1 = 2^a t$ is replaced by the $(m+1)$-step backward path $S^{m+1}(t_1) = t_{\mathrm{odd}}$ of degree $D_{\mathrm{seed}} = a_\circ + 2r + \deg(w')$: because $t_1 = (2^{D_{\mathrm{seed}}} t_{\mathrm{odd}} - N_{w'})/3^{m+1} \in [2^{D_{\mathrm{seed}} - (m+1)\log_2 3 - 1} t_{\mathrm{odd}}, 2^{D_{\mathrm{seed}}} t_{\mathrm{odd}}]$, every $n$ reaching $t_1$ in $K_{\mathrm{acc}}$ accelerated (resp. $K_{\mathrm{ord}}$ ordinary) steps reaches $t_{\mathrm{odd}}$ (resp. $t$) in at most $K_{\mathrm{acc}} + m + 1$ (resp. $K_{\mathrm{ord}} + D_{\mathrm{seed}} + m + 1 + v_2(t)$) steps, and the excess over $\frac{1}{\log(4/3)}\log(t_1/t)$ (resp. $\frac{3}{\log(4/3)}\log(t_1/t)$) is strictly negative once $D_{\mathrm{seed}} \gg m$ (indeed $m + 1 < \frac{D_{\mathrm{seed}} - (m+1)\log_2 3 - 1}{\log_2(4/3)}$ and $D_{\mathrm{seed}} + m + 1 < \frac{3(D_{\mathrm{seed}} - (m+1)\log_2 3 - 1)}{\log_2(4/3)}$ since $3/\log_2(4/3) > 7.22 > 1$).
2. **Independent-block Fourier method with exact Ramanujan vanishing.** Choosing $L = 2 \cdot 3^\ell$ and disjoint exponent intervals $e_i = (m - 1 - i)L + 1 + k_i$ ($k_i \in \{0, \dots, L-1\}$, $0 \le i < m$) guarantees strictly decreasing exponents automatically and decouples the $m$-step congruence $2^{e_0} x_1 - \sum_{i=1}^{m-1} 3^{i-1} 2^{e_i} \equiv 3^m y_0 + 3^{m-1} \pmod{3^{m+d_0}}$ into a product of $m$ independent exponential sums $E_{M_r}(a_r; L) = \sum_{k=0}^{L-1} e(a_r 2^k / 3^{M_r})$. Because $2$ is a primitive root mod $3^M$, Ramanujan sums annihilate every frequency with $2 \le R(\xi) \le m + \ell - 1$, while $R = 1$ boosts the main term from $1$ to $3/2$.
3. **Zero-$d!$-loss binomial Weyl differencing + Hölder + Rankin.** Writing $k = x + 2 \cdot 3^s y$ with $s = \lceil M/(d+1) \rceil - 1 < \ell$ and $4^{3^s} = 1 + 3^{s+1} u_s$ ($3 \nmid u_s$) gives the exact congruence $2^{x + 2\cdot 3^s y} \equiv 2^x \sum_{j=0}^d \binom{y}{j} 3^{j(s+1)} u_s^j \pmod{3^M}$ whenever $(d+1)(s+1) \ge M$. Applying $q = d - 1$ finite differences satisfies $\Delta_{h_q}\cdots \Delta_{h_1} \binom{y}{d} = h_1 \cdots h_q y + \mathrm{const}$ with zero $d!$ denominator loss. Pairing $q$-fold Weyl differencing with $\tau_q(h)^p \le \tau_{q^p}(h)$, Rankin's bound $\sum_{h \le H} \tau_r(h) \le H (e(1 + \frac{\log H}{r}))^r$, and Hölder's inequality gives the asymptotic sketch $\deg(w) \le C(\varepsilon) 3^{\varepsilon d_0}$ for every $\varepsilon > 0$ and $\deg(w) \le 3^{\frac{2 d_0}{\log_2 d_0}(1+o(1))}$ as $d_0 \to \infty$ (proved explicitly below at Lau's $d_0$, and re-certified directly at each lower $d_0$ in §§34, 42, 52).
4. **Exact 143-interval certificate at Lau's unmodified $d_0 = 5 \cdot 2^{160}$.** With $D = 143$, $m = \lfloor d_0 / 90 \rfloor$, $\ell \approx 0.007457 d_0$, and $p_d = \min(d-1, 20)$, every integer $M \in [\ell + 2, d_0 + m]$ is certified in exact `Fraction` arithmetic to achieve saving $s_{\min} > 108.7365$ (independent Opus audit: $s_{\min} = 108.7377$) with Fourier slack $m(s_{\min}-1)/d_0 > 1.197 > 1$. This holds **point-to-point for every $y_0 \in G_{d_0}$**, cuts $\log_2^{\circ 2} D_A$ by **$134.10\times$**, and lowers Lau's $D_A$ unconditionally from $2^{2^{2^{163}}}$ to **$2^{2^{2^{156}}}$** ($\log_2^{\circ 3} D_A \le 155.9194$). Applying this mechanism at any lower $d_0$ requires re-running the finite-interval certificate at that $d_0$ (done explicitly in §§34, 42, 52).

Replay command (exits 0):

```sh
python3 scripts/lau_density_multistep_3adic.py | cmp - results/lau-density-multistep-3adic.json
```

---

## 8. Shifted histogram lemma, reachability collapse ($2^{2^{352}} \to 2^{2^{134}}$), and 1-warmup schedule ($D_A = 2^{2^{2^{136}}}$, independently audited)

Auditing all occurrences of $J_c = 23000$ in `lau.txt` and `AxiomMath/CollatzPositiveDensity` shows that Lemmas 6.8 and 8.1 already hold by $j = 2601$ (Lemma 6.8 at $j \ge 256$; Lemma 8.1 at $j \ge 2601$); the binding constraint on $J_c = 23000$ was Proposition 6.11 with $\iota = o$ and Lemma 6.10's $R_\Sigma + 1 < j^2/82$ shift-count penalty, and reaching $J_c = 9853$ additionally uses the telescoping absorption $T_j \le E_j$ below.

### Proof (retaining Lau's unmodified Fourier bound $M_b$)

1. **Shifted Histogram Lemma (eliminating Lemma 6.10).** For each fixed pair $(d, \ell) = (|w|, \deg(w))$ in $L_j(t)$, all $w$ share the same weight $W_{d,\ell} = 3^d 2^{-\ell}$, placing $s_w = (t - \mathrm{off}(w))/W_{d,\ell}$ in an interval $I_{d,\ell}$ of ratio $t/(t - C_{\mathrm{off}}) < 2$. Consequently the terminal shift $u_w$ takes at most two consecutive integer values $\{u_-, u_-+1\}$, splitting $I_{d,\ell}$ into two subintervals of total length $C_{\mathrm{off}}/W_{d,\ell}$. Applying residue packing separately on each subinterval bounds Proposition 6.11 with the exact cell constant $C_{\mathrm{off}} + 2\cdot 3^Q W_{d,\ell} < 97/128$ and the propagation histogram prefactor $C_{\mathrm{hist}}(j)$, completely eliminating $R_\Sigma + 1$.
2. **Telescoping absorption on Lau's unchanged schedule ($J_c = 9853$, $B < 2^{161}$).** Using $M_b$ + the Shifted Histogram Lemma + unweakened exponential Lemma 15.7 gives $T_j < E_j$ for all $j \ge j_0 = 9853$, so $|Z_{j,X}^{\mathrm{term}}(t) - Z_{j_0}(t)| \le \sum_{i=j_0}^{j-1} E_i + T_j < \sum_{i \ge j_0} E_i < 6/7$. Thus Proposition 7.1 holds at **$J_c = j_0 = 9853$**, collapsing Proposition 6.9 reachability from $X \ge 2^{2^{352}} t_1$ to **$X \ge 2^{2^{161}} t_1$** with zero parameter changes.
3. **1-warmup-block schedule `D3-M1` ($j_0 = J_c = 1$, $B < 2^{134}$, $D_A = 2^{2^{2^{136}}}$).** Choosing $\delta_1 = 23 \cdot 2^{128}$, $\delta_0 = \frac{9}{2}\delta_1 = 207 \cdot 2^{127}$, growth $g = 113/100$, asymmetric terminal window $(\alpha_-, \alpha_+) = (999/1000, 1/200)$ with sub-Gaussian mask $M_\delta = \lfloor\sqrt{100\,\delta\lceil\log_2\delta\rceil}\rfloor$, caps $R_0 = 20$ and $R_j = 94 + \lfloor (j-1)/5\rfloor$ ($j \ge 1$), sharpened sub-Gaussian constant $C_W = 0.04302197$, and adaptive Lemma 16.3 levels $k_1 = \lfloor \delta_1/10 \rfloor$, $k_j = \lfloor \frac{100}{383} S_{j-1} \rfloor - \lfloor \frac{1001}{1000}\delta_{j-1} \rfloor$ ($j \ge 2$), with the following explicit adjustments for $g = 113/100$:
   - *Lemma 5.2(3), Lemma 5.3, and Lemma 16.2 repair:* At $g = 113/100$, Lau's Lemma 5.2(3) is replaced by $4^{e_\delta}\cdot 2(3/4)^\delta < 1/2$, so Lemma 5.3 becomes $s_{w_{<i}} \ge 4^{\delta_i}$, Proposition 7.1 requires $t \ge 4^{\delta_0}$, and Proposition 7.3 takes $i_0 = \delta_0 + 1$. Lemma 16.2's induction is repaired directly via $o_i < 2^{\delta_i} + 2(3/4)^{\delta_i}\cdot 2^{\delta_{i+1}+1} \le 2^{\delta_i + 1}$, which holds because $\delta_{i+1} + 2 \le (1 + \log_2(4/3))\delta_i$ at $g = 113/100$.
   - Exact rational verification certifies $Z_1(y_0) \ge 0.87233166$ and $\sum_{j \ge 1} E_j \le 0.84634578$ (exact finite sum $1 \le j \le 199$ plus analytic geometric tail $j \ge 200$), with $T_j < E_j + E_{j+1}$ for all $j \ge 1$, giving $Z_{j,X}^{\mathrm{term}}(t) > 1/40 > 2^{-6}$ uniformly;
   - Proposition 6.9 reachability **$B < 2^{134}$** (exact $\log_2 B \approx 133.7156$);
   - Period **$d_0 < 2^{135}$** (exact $\log_2 d_0 \approx 134.7252$), $\log_2(16\cdot 3^{d_0}) < 2^{136}$ (exact $135.3896$), hence **$D_A = 2^{2^{2^{136}}}$** ($-27$ bits off Lau's top exponent with **unchanged** $M_b$);
   - Section 8 step bounds hold for all $j \ge 1$ with tightened constants **$(3.4761, 10.4283)$** (decoupled from $g$ by the sub-Gaussian mask).
   A companion ramp schedule `D3-M3` ($\delta_0 = 16544$, $g = 113/100$, $j_0 = J_c = 707$) preserves Lau's Proposition 7.1 floor $t \ge 16^{16544}$ verbatim while achieving $B < 2^{141}$, $d_0 < 2^{142}$, and $D_A = 2^{2^{2^{143}}}$.

Replay command (exits 0):

```sh
python3 scripts/lau_density_reachability_schedule.py | cmp - results/lau-density-reachability-schedule.json
```

---

## 9. Near-Goldie offset tail and sharpened Section 4 finite-ratio transfer ($D_A = 2^{2^{2^{159}}}$, independently audited)

### Proof

1. **Near-Goldie offset tail (Lemma 4.3, audited PASS).** Exact rational polynomial certification ($x \ge 2$) and exact `Fraction` interval subdivision across $[1/4, 2]$ prove
   $$\mathbb{P}(\mathrm{off}(W_{\le n}) \ge x) \le \frac{97/50}{x + \frac{301}{200} + \frac{261/1000}{x + 3/5}} \le \frac{1.94}{x + 3/2} \qquad (\forall n \ge 0,\ x \ge 0),$$
   within $1.51\%$ of Goldie's asymptotic limit $1/\log(27/16) \approx 1.91114$ ($3.608\times$ sharper than Lau's $7/(x+2)$).
2. **Sharpened Lemma 4.2, Lemma 4.7, and finite-ratio direct transfer (audited PASS).** Replacing Lau's quadratic Lemma 4.2 with the exact rate bound $\mathbb{P}(|\deg_d(W) - 2d| \ge x) \le 2\exp(-x^2/(4d+2x))$, sharpening the binomial $\sum_d \sqrt{p_d} \le 1.7765 n^{1/4}$ and shell constants reduces Lemma 4.7's local-mixing prefactor from $9.0$ to $2.4765$. Combining sharpened Lemma 4.7 ($\approx 8.9\times$ gain) with a direct finite-ratio transfer lemma ($L = 19$ finite chain in Proposition 6.1, contributing $1.989\times$ standalone; note the single-step head-packing ratio limit $n/m < 2/\log_2 3 \approx 1.26186$ is a one-step method limit overcome by chaining) cuts the propagation transfer error at $j = 9853$ by **$17.6734\times$** ($4.1435$ bits). With repaired histogram constant $H(9535) = 346.5$ below Lau's $j = 9853$, this lowers $j_0$ from $9853$ to **$9535$** (or $9534$), $d_0 = 5\cdot 2^{156}$, and **$D_A = 2^{2^{2^{159}}}$** from Section 4 alone (leaving Lau's Fourier bounds, schedule, and $k_j = \lfloor \delta_j/4 \rfloor$ unchanged).

Replay command (exits 0):

```sh
python3 scripts/lau_density_chaining_direct.py | cmp - results/lau-density-chaining-direct.json
```

---

## 10. Self-contained bilinear $p$-adic VMVT seed: $D_A = 2^{2^{2^{113}}}$ on unmodified Lau ($-50$ bits, audited: `audit-vmvt` + `audit-A3`)

Section 7's Weyl differencing reaches $\deg(w) \le 3^{(2 d_0/\log_2 d_0)(1+o(1))}$ ($D_A = 2^{2^{2^{156}}}$). Replacing Weyl differencing with a completely self-contained, Bertrand-postulate-only $p$-adic Vinogradov mean value theorem (VMVT) and a double-shift bilinear exponential-sum bound collapses the block exponent from $L = O(d_0 / \log d_0)$ all the way to **$L = O(d_0^{2/3})$** for every target $t \ge 1$ ($3 \nmid t$).

### Proof (self-contained drop-in for Proposition 7.3 + $k$-step Proposition 8.4)

1. **$k$-step backward seed family and Section 8 compatibility.** For $k \ge 1$ and $L \ge 1000$, take $k$-step backward words with strictly increasing cumulative halving blocks $e_i$ chosen uniformly from disjoint intervals of length $2\cdot 3^L$, producing $t_1 = \mathrm{src}(w, t)$ satisfying $t_1 \le 2^{O(k 3^L)} t$ with all intermediate states $> 2^{66176} t$. Base-3 digit-by-digit validity fixes the exact validity fraction $p_{\mathrm{valid}} = 3^{-(k+7)}$ for $L \ll k$, and at most one tuple produces an $S$-periodic seed (deleted directly from the average against Proposition 16.5's sup bound $M_{\max} < 2^{113}$, no 1-step prefix needed). Proposition 8.4's step bounds (`10.46` ordinary, `3.4881` accelerated) are re-proved for the $k$-step chain: every block contributes at least $2$ halvings per step and $\log(t_1/t) \ge (k + 66176)\log 2 > k c_{\mathrm{gain}} + 2068\log 2$, preserving Lau's step bounds verbatim (note: Proposition 8.4's proof is updated for the $k$-step chain; Sections 1–6 and 9–16 are untouched).
2. **12-phase optimal-$(m, r)$ $p$-adic VMVT (Theorem W1, pure Bertrand's postulate).** Replacing Karatsuba's fixed $m = r = d$ iteration ($c(y) = -\ln(1-y)$) with variable $(m, r)$ adding $m+1$ variables per step ($m < d$), fixing the unique coordinate $\equiv a \pmod p$ (costing $P^{m+2}$ with zero $\Delta$ loss) leaves $m$ pairwise distinct nonzero residues mod $p$ whose $(d-t)\times m$ Hensel Jacobian has exact rank $\min(d-t, m)$ over $\mathbb{F}_p$ and lifting exponent $\frac{q(q+1)}{2}$, $q = \max(0, m+r-d-1)$. Optimizing $m = r = \frac{1+y}{2} d$ solves $\frac{dy}{dc} = \frac{2(1-y)}{1+y} \implies c(y) = -\ln(1-y) - \frac{y}{2}$, saving $0.5 d^2$ variables while maintaining $P_{\min} = 64 d^{16 d}$ and $\log_3 D_T = O(d^3\log d)$. A 12-phase exact rational schedule certifies universally for all $d \ge 10^8$: $y_{\mathrm{end}} \ge 0.921663$, $s_T \le 2.08780 d^2$, $T \le 2.546322 d$.
3. **Double-shift bilinear exponential-sum bound (Theorem W2).** Applying Cauchy–Schwarz twice (shifting by two independent variables $u, v$) places the exponent $2 s_T^2$ in the denominator, driving the VMVT constant factor $D_T^{1/(2s_T^2)} \to 1$ and yielding a genuine Korobov–Vinogradov saving $B(m) = C_{\mathrm{cert}} L^3 / m^2$ (with an exact closed-form discrete-triangle lower bound for all $d \ge 1$ and a 4-regime exact rational certificate covering every conductor $m \in [L+2, d_0 + k]$). The 12-phase schedule boosts $C_{\mathrm{cert}}$ by $+47.7\%$ (from Karatsuba's $0.0004332$ to **$0.0006397$**), giving the heuristic scaling $\log_2^{\circ 3} D_A \approx \frac{2}{3}\log_2 d_0 + 4.716$ at optimal $L$ (certified explicitly only at the listed $d_0$ points below, conditional on each base construction's own sup bound $M_{\max}$).
   On **completely unmodified Lau ($d_0 = 5 \cdot 2^{160}$)** with $L = 155 \cdot 2^{105}$ and $k = \lfloor 0.7071 d_0 \rfloor$, exact rational verification certifies $\log_2^{\circ 3} D_A \le 112.94058 < 113$, giving **$D_A = 2^{2^{2^{113}}}$** (**$-50$ full bits** off Lau's $2^{2^{2^{163}}}$). The verifier also certifies 11 additional exact target points down to $d_0 = 2^{50} \to 2^{2^{2^{39}}}$ ($2^{60} \to 2^{2^{2^{45}}}$, $2^{80} \to 2^{2^{2^{59}}}$, $2^{100} \to 2^{2^{2^{72}}}$, $2^{135} \to 2^{2^{2^{95}}}$), each conditional on the base construction's own sup bound (re-certified end-to-end in §§34, 42, 52). Heuristically, $N \ge 2$ efficient-congruencing (EC/NEC) VMVT methods do not improve the pure $L = O(d_0^{2/3})$ regime because their base-case absorption $P_{\min} \ge d^{d^2}$ produces $\log_3 D_s \gtrsim \frac{1}{2} d^4 \log_3 d$, overwhelming the bilinear saving.

Replay command (exits 0):

```sh
python3 scripts/lau_density_vmvt_seed.py | cmp - results/lau-density-vmvt-seed.json
```

---

## 11. White-survival operator $W^* \le 11/20$, $\gamma$-monotonicity, and stopping-time clearing ($\log_2 B_F(b) < 69.9423$, double-audited)

In Lau's Section 13 (Appendix A.1–A.2), the Case-3 threshold $D_F(b) \approx 5.35\times 10^{14}$ ($\log_2 B_F(b) < 88.1189$) is dominated by slow white-point decay $e^{-z}$ ($z = 133/3125 = 0.04256$), the worst-case horizon $T_\iota$, and the $P_W / \mathrm{Low}_p$ union bounds.

### Proof (Sections 9–12 completely unchanged; exact integer/rational verification)

1. **Exact 1-hold white-survival operator $W^* \le 11/20$.** Decomposing the single-hold return from any white point $x$ via exact residue transport (Lemma 9.4) and Lemma 11.7(3) over 1,032 exact integer cells ($H_{\max} = 10$; 39 cells at $H_{\max} = 5$ already certify $767/1000$) proves uniform 1-hold white-survival decay **$W^* \le 11/20$** ($14.05\times$ faster per hold than $e^{-z}$).
2. **$\gamma$-monotonicity and stopping-time clearing.** Using monotonicity in $\gamma = \omega / m$ lowers $D_{\mathrm{sc}}$ from $\Omega / s_\iota$ to $2 + P_\iota + \lceil \Omega / \gamma_{\max} \rceil$ (saving $1.13$ bits on $\iota=b$ and $2.29$ bits on $\iota=o$ with zero parameter changes). Replacing Lau's fixed-time `Low_p` / `T_iota` / `P_W` / union-bound `Clr` accounting by stopping-time waiting and clearing (with the exact Definition 13.23 factor $(1 + r_i)$ applied to the full bracket $4 q_{\mathrm{pack}}(B_i + H_{\mathrm{pk}}) + \Gamma_{\mathrm{pk}}$ and Lemma 13.18(2)'s shifted denominator $(6\omega - 764)^{-1/2}$ verified for $\omega \ge 2^{34}$), together with Case 1 and Case 2 verified down to $m \ge 2^{35}$, certifies:
   - **Bootstrap $\iota = b$ ($A_b = 17/10$, $R_\Omega = 716{,}200$):** $D_F(b) = 323{,}646{,}479{,}220$ ($1654\times$ smaller than Lau), **$\log_2 B_F(b) < 69.94228136$** (**$-18.18$ bits**, exact budget $B = 0.99998947 < 1$); with the 39-cell 1D bound $W^* \le 767/1000$, $\log_2 B_F(b) < 70.6020$.
   - **Census $\iota = o$ ($A_o = 2.1193$, $R_\Omega = 19{,}299{,}000$):** $D_F(o) = 234{,}991{,}073{,}073{,}972$, **$\log_2 B_F(o) < 107.33510599$** (**$-218.46$ bits**, exact budget $B = 0.99999112 < 1$); even keeping Lau's non-stopped 10-stage trace structure yields $\log_2 B_F(o) < 307.5778$.

Replay command (exits 0):

```sh
python3 scripts/lau_density_fourier_b6.py | cmp - results/lau-density-fourier-b6.json
```

---

## 12. Triangle exclusion and Gaussian level-set packing ($\log_2 B_F(b) < 67.1201$, $\log_2 B_F(o) < 99.3212$, independently audited)

In Lau's Section 13 Case 3, the $\omega^{-1/2}$ packing bound `Lemma 13.11(4)` is sharp on a single short block near the mode of $R_\ell$ (ratio $0.993$ at $\ell = 10^4$, $N = 10$), but Lau applies that worst-case peak uniformly across all $\approx 10^7$ separated stopping times.

### Proof (Sections 9–12 completely unchanged; zero-float 192-bit exact dyadic certificate)

1. **Wallis peak and Gaussian level-set nested-union packing (Lemmas B5.1–B5.3).** Exact induction proves $R_\ell(r) < (2\pi(\ell - 1/2))^{-1/2}$ for all $\ell \ge 2$ and the Gaussian level-set envelope $v_{t^*(k)} < M_\ell e^{-2(k-1)^2/\ell}$ across all four parity classes, yielding a sharp nested union-of-intersections packing bound over separated horizontal intervals (with `l_lo = omega - 127` in $M_\ell$ and `l_hi = omega` in the Gaussian tail).
2. **Gap-anchor Triangle Exclusion Theorem (Theorem B5.4) and Restricted Stopped Stages (Theorem B5.5).** Tracking gap anchors forces distinct large-gap departures $\Delta_1 \ne \Delta_2$ with $\hat{\ell} = \ell_\Delta + G_1 < \ell_{\Delta_2}$, causing $\lambda h_2$ to cancel identically and restricting the feasible packing multiplicity across $G_1$ to $m_{\mathrm{excl}}$. Combining this with Abel-telescoped restricted stopped stages, time-specific Doob barriers, `clr_mass` covering $u_1 = 0$, Case 2 verified at $\omega \ge 2^{24}$ ($m \ge 2^{34}$), and Lemma 13.25 at `794/1000` (with actual $A_b = 17/10$) certifies (orthogonal to §11's $W^* \le 11/20$):
   - **Bootstrap $\iota = b$ (`b-R2`, End-to-End, $R_\Omega = 320{,}000$):** $D_F(b) = 102{,}405{,}306{,}002$ ($5229\times$ smaller than Lau), **$\log_2 B_F(b) < 67.120063184$** (**$-21.00$ bits**, $\max B \le 0.996803 < 1$ across Zones 1, 2a, and 2b to $\infty$).
   - **Census $\iota = o$ (`o-R2`, End-to-End, 3-stage triple-intersection, $R_\Omega = 3{,}580{,}000$):** $D_F(o) = 17{,}089{,}923{,}120{,}976$, **$\log_2 B_F(o) < 99.321210110$** (**$-226.47$ bits**, $\max B \le 0.984808 < 1$).

Replay command (exits 0):

```sh
python3 scripts/lau_density_fourier_b5.py | cmp - results/lau-density-fourier-b5.json
```

---

## 13. Unconditional $L^2$ histogram–mixing coupling: $D_A = 2^{2^{2^{86}}}$ at Lau's unchanged Fourier bound & 1-step seed ($-77$ bits, independently audited)

Under Lau's $L^1$ propagation (`Proposition 16.5`), $\sum_{j \ge j_0} H_j M_b(k_j) \lesssim 1$ pits $H_j \sim \delta_j^{1/2}$ against $M_b(k_j) \sim B_F(b) \delta_j^{-a_b}$ ($a_b = A_b - 1/4 = 29/20$), giving net exponent $a_b - 1/2 = 0.95$. Coupling the histogram and mixing operator in $L^2(G_{Q_j})$ cuts the histogram exponent in half ($1/2 \to 1/4$) and removes the $1/4$ mixing loss simultaneously, boosting the net exponent from $0.95$ to **$A_b - 1/2 = 1.20$**.

### Proof (Lau's Theorem 14.6 Fourier bounds & 1-step seed completely unchanged; zero-float 160-bit exact dyadic certificate)

1. **Fixed-length blocks with $k_j = \delta_j$ and exact $L^1$ invariant $W_{j+1}(t) \le Z_j(t)$ (Theorem 3.1).** Using fixed-length blocks $V_j = \{|v| = \delta_j, |\deg(v) - 2\delta_j| \le \Delta_j\}$ with $k_j = \delta_j$ sets $Q_j - |v| = k_{j+1}$ identically, annihilating Lemma 4.8 Term 1 ($M_b(k_{j+1}) = 0$) and giving the one-line exact $L^1$ upper bound $W_{j+1}(t) \le Z_j(t)$ with zero mixing error. Odd-source halving ($s_w$ odd $\implies$ spacing $2\cdot 3^{Q_j}$) halves the fiber packing constant to $3/8 + 2^{-999}$, giving the $L^2$ histogram norm $\|h_j\|_{L^2(G_{Q_j})} \le \sqrt{W_j(t) H_j} \sim \delta_j^{1/4}(\log \delta_j)^{1/4}$.
2. **Layer-cake head packing, Gaussian $\sum\sqrt{p_d}$, and orthogonal Pythagorean $L^2$ chain (Lemmas 3.2–3.5 & Proposition 3.6).** Upgrading Lemma 4.3 via a genuinely nonincreasing exact rational certificate `U_fix` (`U_fix[511] = 43/200 = U_fix(8)`) proves $\mathbb{P}(\mathrm{off}(W_{\le n}) \ge x) \le \frac{2.15}{x+2}$ ($x \ge 5$) and $\frac{2.21}{x+2}$ ($x \ge 0$). A 4-line layer-cake head packing bound ($\sqrt{\log n}$ instead of Lau's $\log n$, $38\times$ gain) combined with the Gaussian bound $\sum_d \sqrt{p_d}$ and pairwise $L^2$-orthogonality of return increments ($\mathrm{Av}_{m_{i'+1}, m_{i'}}(F_{i'}^{\mathrm{ret}}) = 0$) yields a Pythagorean $L^2$ mixing chain matching $\|h_j\|_{L^2}$ directly by Cauchy–Schwarz.
3. **Exact discrete ODE, Jensen selection, and full downstream closure (Proposition 3.7).** Tracking $c_j = \sqrt{Z_j(t_1)}$ through the exact discrete ODE $Z_{j+1} \ge Z_j - \alpha_j \sqrt{Z_j} - \beta_j$ with Jensen selection on $[y_*]_q$ and closed-form 15-knot Phase 3 tails (zero fudge factors), direct global Lemma 5.3/16.2 bounds at $j_0$, full 3-term Proposition 6.11 cap checks at $J_c = J_1 + 45000$ ($< 2^{-62} \ll 2^{-29}$), repaired Lemma 8.1(2) $\delta_j \le (\frac{1}{100} + 2^{-480}) D_j + j$, and exact Section 8 step bounds (`10.46` / `3.4881`) certifies three standalone tracks at Lau's **unchanged Fourier bound & 1-step seed**:
   - **Track 0** (Lau's $g = 1.01$ and $Y_8(6275, [0, 3/4])$): $j_0 = 553$, $\log_2(\frac{317}{200} d_0) \le 93.9781 \implies$ **$D_A = 2^{2^{2^{94}}}$** (`-69` bits).
   - **Track A** (3-phase $g = 28/25$, Lau's $Y_8$): $j_0 = 497$, $\log_2(\frac{317}{200} d_0) \le 86.4158 \implies$ **$D_A = 2^{2^{2^{87}}}$** (`-76` bits).
   - **Track B** (+ exact integer $q = 8$ two-sided window $y_* = 4412$, $(19/32, 20/32]$, `D=1` start bounding $F_{129,8} \ge F_{16544,8}$, density $32 M_0^{\mathrm{lo}} > 2.72647$): $j_0 = 493$, $\log_2(\frac{317}{200} d_0) \le 85.8309 \implies$ **$D_A = 2^{2^{2^{86}}}$** (**$-77$ full bits** off Lau's $2^{2^{2^{163}}}$!).

Replay command (exits 0):

```sh
python3 scripts/lau_density_l2_coupling.py | cmp - results/lau-density-l2-coupling.json
```

---

## Open steps

§202 closes the depth-36 seed at 1255000000 with unchanged clocks. Next: check the 575–577-billion histogram and tighter projection grids.

§201 closes the depth-36 seed at 1260000000 with unchanged clocks. Next: verify the matching 578-billion period and still narrower grids.

§200 closes the depth-36 seed at 1305000000 with unchanged clocks. Next: tighten the propagation period and projected grid within tower 31.

§196 counts both endpoint families at the audited tower-32 profile. Next: propagate the tighter histogram at the new Fourier constant and lower the seed width.

§193 raises the certified depth-36 thirty-second-window mass/width above 10.002523. Next: verify its smaller-period charge-103 seed gate.

§190 closes the depth-36 seed at 3677500000 with unchanged clocks. Next: compose the depth-36 thirty-second-window profile.

§189 closes the depth-36 seed at 3685000000 with unchanged clocks. Next: verify tighter depth-36 and thirty-second-window periods.

§188 certifies an adaptive thirty-second-width input with the same prefix debit and mass per unit width above $9.775790$. Next: close its charge-99 seed gate.

§187 closes the tighter depth-35 seed at 3688000000 with unchanged clocks. Next: finish the depth-36 and narrower histogram bridges.

§184 closes the depth-35 seed at 3698000000 with unchanged clocks. Next: verify the smaller depth-35 period and depth-36 bridge.

§183 lifts the sixteenth-width input to depths 35 and 36, with charges 102 and 103. Next: close their smaller-period seed gates.

§182 closes the sixteenth-width seed at 3708000000 with unchanged clocks. Next: tighten the matching period and compare the finer input.

§181 closes the sixteenth-width seed at 3718000000 with unchanged clocks. Next: tighten the matching period and compare the finer input.

§179 certifies a sixteenth-width input with the same prefix debit and mass per unit width above $9.463933$. Next: close its charge-99 seed gate.

§178 closes the eighth-width seed at 3750000000 with unchanged clocks. Next: test a still narrower selector and seed width.

§177 closes the eighth-width seed at 3765000000 with unchanged clocks. Next: test a still narrower selector and seed width.

§176 closes the tighter right quarter-width seed at 3780000000 with unchanged clocks. Next: verify eighth-width compositions.

§174 closes the right quarter-width seed at 3795000000 with unchanged clocks. Next: verify the tighter right quarter and eighth-width compositions.

§173 narrows the §166 half-window bridge with unchanged clocks. Next: verify the right quarter and eighth-width compositions.

§172 certifies an eighth-width depth-32 input with mass per unit width above $9.126093$. Next: close the matching charge-99 seed gate.

§171 closes the left quarter-width seed at 3833000000 with unchanged clocks. Next: verify the still narrower right quarter and half-window bridges.

§170 closes the left quarter-width seed at 3845000000 with unchanged clocks. Next: verify the still narrower right quarter and half-window bridges.

§169 certifies a quarter-width depth-32 input with larger mass per unit width and unchanged prefix debit. Next: propagate it and close the charge-99 seed gate.

§166 closes the depth-32 half-window bridge with unchanged clocks. Next: verify smaller half- and quarter-window seed widths.

§165 closes the depth-29 bridge at width 3890000000 with unchanged clocks. Next: verify the smaller half-window bridges.

§164 improves the certified mass per interval width with half-windows at depths 29 and 32. Next: transfer the narrower histogram to compatible small-period seed gates.

§163 raises the bootstrapping mass to $980720/10^9$ at $q=32$ by increasing the prefix degree cap to 90. Next: close a smaller period with charge 99.

§162 keeps the §161 exact multiplicity at four lower endpoints. Next: close a narrower all-short gate at charge 92.

§161 closes the depth-25 bridge at width 3960000000 with unchanged clocks. Next: finish the depth-29 exact seed and lower the width again.

§160 closes the finer depth-22 bridge at width 4028000000 with unchanged clocks. Next: compose the cap-70 and cap-80 lifts at smaller periods.

§159 closes the charge-89 bridge at width 4050000000 and unchanged clocks. Next: compose the finer grid and cap-70 lifts at smaller periods.

§158 raises the bootstrapping mass to $964972/10^9$ at $q=29$ by increasing the prefix degree cap to 80. Next: close a smaller period with charge 96.

§157 keeps the §156 multiplicity at four lower endpoints and the same 170/439 clocks. Next: take the exact-floor/overlap route at charge 85.

§156 closes the depth-18 split-geometric composition at width 4080000000 and unchanged clocks. Next: narrow the bridge on the depth-22 propagation.

§155 raises the bootstrapping mass to $901506/10^9$ at $q=25$ by increasing the prefix degree cap. Next: close a smaller period with charge 92.

§154 closes an exact charge-80 seed gate above $1/36$ at width 4157900000. Next: compose the higher-residue mass from §153 at a smaller period.

§153 lifts the shifted raw mass to $832775/10^9$ at $q=22$ with one extra selector charge per lift. Price the new degree debit and close a compatible smaller period.

§152 propagates the §139 shifted mass and §138 short-prefix gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§151 combines the subunit projected floor with interior overlap and terminal retreat at actual width 4158399936. Next: do the same on §150's signed-prefix propagation.

§150 separates the geometric degree cost from the histogram mixing and checks the signed short-prefix period 3,962,511,300,000. Next: close its seed gate.

§149 propagates the §139 shifted mass and §138 short-prefix gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§148 uses the full §147 margin to retain its seed count at four lower terminals. Next: transfer the gain to the next verified narrower seed.

§147 propagates the §139 shifted mass and §138 short-prefix gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§146 propagates the §139 shifted mass and §138 short-prefix gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§145 propagates the §139 shifted mass and §138 short-prefix gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§144 keeps the exact §142 multiplicity and lowers four terminal endpoints. Next: apply the same loss accounting to the next narrower profile.

§143 charges the shifted initial degree loss separately by signed prefix grade and lowers the initial packing bound further. Next: compose the 920-letter prefix at a smaller period.

§142 propagates the §139 shifted mass and §138 short-prefix gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§141 propagates the §136 shifted starting-mass gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§140 searches the actual projected floor; nominal 4180800000 on the §133 mass has negative raw peak on the finite grid. Next: work near the signed crossing and carry the floor search onto the shifted mass.

§139 raises the shifted raw mass to $724474/10^9$ on the same prefix support. Combine it with §138's shorter degree filter and seek a compatible seed.

§138 uses the shifted cylinder support to price the initial degree deficit with no $3^{13}$ factor, and shortens the first block to 1000. Next: carry this histogram input through a compatible seed bridge.

§137 propagates the §133 starting-mass gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§136 raises the raw Tier 1C input to $722311/10^9$ by shifting the same-width interval; compose the smaller finite period and seed next.

§135 carries the §130 mass through all-short width 4196899936 and improves the §132 count. Next: close the all-short gate using §133's stronger mass.

§134 propagates the §130 starting-mass gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§133 raises the Tier 1C input to $711591/10^9$ with no change to the count until the smaller period is composed.

§132 propagates the §130 starting-mass gain through a smaller period and narrower equal window. Next: try the still narrower bridge and carry the mass into the all-short regime.

§131 closes the §127-mass all-short bridge at actual width 4201599936. Next: close a narrower all-short bridge on the §130 mass and smaller period.

§130 certifies the raw Tier 1C input $709410/10^9$ at the same window. Next: replay the smaller-period finite histogram and close its seed gate.

§129 recovers the exact integer seed multiplicity floor for §128, at unchanged gates and clocks. Apply the same arithmetic to the next compatible bridge.

§128 uses the exact histogram of fixed-pair costs on the shorter charge-80 shell. Next: carry the all-short product through the smaller period from §127's raw mass.

§127 raises the exact Tier 1C starting mass to $705449/10^9$; §131 composes it with the finite histogram and a shorter all-short bridge.

§126 prices overlap without an unshortened anchor: lower-shell surplus absorbs both omitted factors. Next: scan a narrower width and allocate overlaps by the full pair table.

§125 narrows the equal window at the 521/256 suffix profile. Next: refine the projected depth grid at the smaller charge-80 period.

§124 ports the aggregate Fourier overlap to charge 80; next pair it with an all-short bridge on the smaller verified period.

§123 pays one additional selector charge to lower the 510-block period and seed width. Next: tighten the early finite masks and retune the suffix.

§122 retunes the suffix to 521/256 and lowers the seed depth at the same equal width. Next: compose the charge-80 smaller period.

§121 retunes the independent suffix at the smaller 510-block period and narrows the seed. Next: close the still smaller 521/256 suffix profile.

§120 uses the ordinary aggregate Fourier receipt to price an inexpensive overlap prefix on §119's width. Next: replace the aggregate debit with the complete weighted pair census.

§119 closes the 510-block bridge with a narrower early degree mask. Next: carry the retuned suffix profile through the equal-window seed.

§118 ports selector-relative overlap to the finer 257-slab count without changing its seed word exponent. Next: price the exact pair-specific envelope on this profile.

§117 closes the finer-slab equal-window bridge at a smaller 480-block period. Next: extend the finite histogram and reprice the tail and seed.

§116 closes the equal-window gate after 480 finite blocks. Next: carry the finer-slab period through a narrower bridge.

§115 closes the equal-window gate after 450 finite blocks. Next: verify a compatible narrower bridge at the 480-block point.

§114 bounds overlap rejection relative to the selector mass by keeping the first and last random windows in the fixed-pair Fourier argument. Next: use pair-specific charge and combine with the next narrower verified seed.

§113 closes the equal-window gate after 420 finite blocks at the smaller period. Next: verify a compatible narrower bridge at the 450-block point.

§112 overlaps every internal window after the first pair and charges illegal gaps quadratically under exact acceptance. Next: tune the rejection budget and width jointly.

§111 verifies a smaller period by paying the entering decrement once in the squared tail budget. Next: extend the lagged handoff to a smaller depth and close its seed.

§110 verifies finer signed slabs, a smaller propagation period, and a narrower seed. Next: carry the lagged-tail period through the same gate.

§109 extends the equal-window search interval on the same period and verifies a narrower seed. Next: check the tighter width and the lower-period weighted tails.

§108 uses exact conditional uniformity of the last exponent to lower each terminal endpoint by \(\lfloor3^{L-158}/12\rfloor\). Next: extend the marginal to a longer suffix and price the larger height reduction.

§107 admits four terminal exponents at the §106 width and strengthens the finite count. Next: price lower terminal exponents by restricting the last random window.

§106 shortens the equal-window seed on the verified §104 period. Next: rebalance the early masks at a lower period and check the extended equal-window scan.

§105 fixes an initial block of 2,747,000,000 exponent coordinates without losing any complete-period zero. Next: replace the average charge with an exact prefix debit.

§104 lowers the verified 390-block period with a steeper finite mask and a shorter seed. Next: extend the equal-window scan and retune the initial debit.

§103 closes the equal-window bridge at the mixed-mask 390-block period with both endpoints. Next: lower the finite period again and widen the exact scan for the equal-window seed.

§102 sums both endpoint families of §101 and uses the full margin to increase the seed count. Next: carry that census to a smaller compatible width.

§101 closes the equal-window bridge after the longer finite histogram. Next: carry the 390-block period through the same gate.

§100 verifies the longer finite histogram at period 4,038,335,400,000 with 170/439 and a smaller conditional census charge. The equal-window bridge is now closed in §101.

§99 widens the shared greedy depth grid to lower the actual common window to 4,215,679,936 on §93's period. Next: scan seed depths jointly with the shell check, and carry the shorter window to the adaptive period.

§98 closes the equal-window bridge at the adaptive period. Next: lower the depth with the retuned initial decrement and compose the shorter window; compare with the all-short route.

§97 verifies adaptive finite spacing at period 4,047,097,296,000 and mass above 1/4,100,000,000. The equal-window bridge is now closed in §98.

§96 applies the all-short product to the thirty-three-slab period and lowers the actual common window to 4,215,699,936. Next: search shifted crossings with the shell inequality retained, and port to the next verified period.

§95 shortens the equal-width bridge on §93's period at the same clocks. Next: prove a lower-period mass budget with separately priced weighted tails and the lagged square-mass comparison.

§94 removes the longest anchor and prices the newly exposed conductors on the §92 period. Next: apply the all-short product to the §93 period and optimize the shared W1 split range.

§93 shortens the independent suffix and refines the signed degree tails, lowering the certified period and the exact denominator. Next: retune the early taper and suffix budget below D₀=3.603 trillion.

§92 refines the signed degree tails and adjusts the Jensen reserve, lowering the certified period and the exact denominator. Next: check the 33-slab profile with the shorter suffix mask and narrower equal windows.

§91 carries the one-window anchor to §90's fixed-reserve period and cuts the largest width to 4,226,250,000. Next: move the shortened-window product to the next verified period and check the lower boundary of the shell without an anchor.

§90 fixes the Jensen reserve before propagation, lowering the certified period and the exact denominator. Next: charge one more unit of selector discrepancy and recheck the sharper signed-slab period.

§89 proves the one-anchor mixed product and a stronger narrower uniform count at the §85 period. Next: move the shorter arrays to the new propagation period once its inputs are available, and check if the longest window can be shortened without losing the low-conductor coverage.

§88 combines §85 propagation with unequal exponent windows in the critical conductor band. Next: optimize the anchor width and the shorter windows jointly.

§87 combines §85 propagation with projected scans retaining explicit selector mass. Next: shorten individual exponent windows by conductor.

§86 sums disjoint good-seed censuses at the §85 period. Next: carry multiplicity into the projected Fourier gate at that period; the window and clock construction are unchanged.

§85 widens finite spacing to \(g=1.12332\), reaching \(D_0=3620000000000\) and \(L=4233000000\) at unchanged 170/439. Next: price the selector reserve directly and pass the smaller period to the projected conductor.

§84 combines §82 propagation with exact floored scans at every projection depth. Next: extend greedy W1 paths at the deeper splits.

§83 combines §81 propagation with exact floored scans at every projection depth. Next: inspect the amended peak beyond the base unit crossing.

§82 steepens the finite taper, lowering \(D_0\) to \(3645000000000\) and \(L\) to \(4280000000\) at 170/439. Next: retune the taper length and independent starting suffix.

§81 composes §80's window with tapered §78 masks at \(D_0=3650000000000\) and \(L=4300000000\); the exact uniform denominator improves at unchanged 170/439. Next: retune finite widths and evaluate projected seed options at the new period.

§79 combines §78 propagation with a full-product shifted-endpoint scan. Next: optimize jointly across all projection depths.

§78 refreshes the degree-tail ratios on seven slabs. The retuned propagation reaches \(D_0=3980000000000\) and \(L=4511500000\) at unchanged 170/439. Next: tighten the reserve and check the full-product seed at the new period.

§77 combines §74 propagation with shared greedy W1 paths at multiple split depths. Next: optimize the amended gate over admissible seed lengths.

§76 combines §74 propagation with the §75 full-product envelope. Next: retune W1 jointly by degree and split depth.

§75 combines §71 propagation with alternate legal splits on the full seed product. Next: retune W1 jointly by degree and split depth.

§74 sums the pointwise and weighted degree tails from exact signed ratios, with a retune to \(D_0=4000000000000\) and \(L=4528000000\) at unchanged clocks. Next: refresh the decreasing ratio at later tail atoms and check the seed at the resulting period.

§73 combines §71 propagation with monotone per-split conductor envelopes. Next: use other legal depths outside the projected prefix, not just within it.

§72 combines §71 propagation with a dynamically chosen grid of projected prefix splits. Next: replace the shell debit table with monotone per-split conductor envelopes.

§71 proves a log-tangent contraction and uses 200 adaptive finite blocks. The checked parameters are \(D_0=4035000000000\), \(L=4548500000\) with unchanged 170/439. Next: reduce the finite degree debit or adapt the knot partition with the same separable price.

§70 clips the single-knot minimizer of the linearized loss, verifies \(D_0=4045000000000\) and \(L=4560000000\) at unchanged 170/439. Next: retune the finite schedule or bound the self-consistent tangent without a grid.

§69 uses three Weyl splits and two conductor shells at the §68 period, verifying \(L=4579575000\) at unchanged 170/439. Next: choose the split boundaries on a larger grid using certified band debits.

§68 assigns cutoffs per knot, preserving the paired return and discarded bounds. The accepted period is \(D_0=4080000000000\) with \(L=4582000000\) at unchanged 170/439. Next: replace the exponent grid by an exact clipped minimizer for the linearized price, then check composition with the conductor-shell route.

§67 prices the finer Weyl split separately above and below \(h_0=\lceil3d/2\rceil\). At the §66 period the new gate certifies \(L=4594650000\) at unchanged 170/439. Next: price a wider finer split using the low-conductor surplus.

§65 certifies two W2 splits at the §64 period. The net prefix credit rises to \(2606285423\), yielding \(L=4683725000\) at unchanged 170/439. Next: use the actual conductor to avoid charging the worst split loss on every lift.

§63 projects \(J=2472362838\) low ternary digits in the conditional lift sum without losing any factor-wise saving. At the §62 period the stronger gate lowers \(L\) to 4,687,600,000 at unchanged 170/439. Next: price staggered class widths for \(J>R\).

§61 selects W1 shifts and a stopping point by integer degree at the fixed §60 period. The new gate lowers \(L\) to 4,700,690,000 at unchanged 170/439. Next: bound the conditional Fourier lift sum directly.

§58 retunes the critical VMVT shift schedule at the fixed §57 period. The stronger Parseval sum shortens the window to 4,707,310,000 at unchanged 170/439. Next: compose with any newly certified shallower period, or select among exact phase choices per degree.

§56 jointly shortens the §55 seed window and inverse-step count by locating the exact unit crossing and then the first positive margin, at unchanged 170/439.

§54 shortens the fixed §53 H24 seed bridge by 60 million using exact degree buckets, with 170/439 and the tower-33 ceiling unchanged.

§53 gives a pure-quadratic target factor and simultaneous 170/439 sublinear clocks below the H24 tower-33 denominator. The remaining finite bottleneck at lower depth is the narrow Tier 1C amplitude, not the terminal census.

§51 shortens the fixed §50 bridge by 60 million using a monotone conductor staircase, with the same 170/439 clocks and tower ceiling.

§50 further lowers the exact tower-35 uniform denominator at 170/439 by combining a sharper starting-block tail, the actual selector-measure threshold, and §49's triangular seed coefficient.

A fixed-period B3 bridge now reaches the tower-35 ceiling at 170/439; see §49.

§47 takes the §46 uniform count and the periodic count to 170/439. §48 further reduces the uniform bridge to 21.88 billion at those same clocks. The integer tower ceiling is still 36; the finite propagation and conductor comparison must both pass below the tower-35 threshold.

The latest B3 refinements preserve the tower-36 all-target and double-exponential local counts while reducing both clock coefficients to 172/443; see §45.

1. **Full cross-track composition:** §34 closes and independently audits the bilinear seed, histogram coupling and merged Fourier composition. §§37–41 successively sharpen the exact uniform quadratic denominator with simultaneous sublinear \(184/476\) clocks (latest \(2^{183+2b}\) at §41's smaller \(b\)); independent review of these splices is pending. §§36, 38 and 40 shorten separate one-step denominators, now below \(2^{2^{120}}\) on a set of target density \(>2^{-99}\) at those same sublinear clocks. For all-target use of such a short window, the missing inequality is a bound on the largest sum of two consecutive cyclic gaps in the actual signed-score good set.
2. **Breaking the third exponential level:** §§42–43 reach tower 36 with B3-effective mixing; §44 reduces the exact quadratic denominator at the same 187/483 clocks by lowering the period and shortening the verified bridge. The next finite-phase target is to get the bridge below the tower-35 threshold at the same clocks. §46 uses a narrower degree cutoff to reduce the bridge to 22.65 billion at the faster §45 clocks. While §10 reduces $\deg(w)$ from $3^{d_0}$ to $3^{O(d_0^{2/3})}$ unconditionally, proving $\deg(w) = \operatorname{poly}(d_0)$ — which would collapse $D_A$ from triple exponential $2^{2^{2^{O(1)}}}$ to double exponential $2^{2^{O(1)}}$ — remains open.
3. **Removing the final $\log t$ factor in $t^2(1 + \log t)$:** Sharpening $t^2(1 + \log t)$ to exact $t^2$ (the sharp pure-census wall of §6 Theorem 2.1) requires a uniform weak-$L^2$ tail $\langle (\rho_m - B)_+ \rangle_m \le C/B$ independent of $m$, which §22 now supplies by quantifying the weak endpoint (the direct weighted bound there bypasses clipping).
4. **Full Collatz conjecture:** Positive lower natural density of predecessors does not settle the conjecture for all starting values; proving upper natural (or logarithmic) density $1$ for reaching $1$ remains open.


## 14. Track-B density-factor audit: raw window mass cannot be promoted (failed tightening)

The strongest live Track B certificate uses the exact \(q=8\) window \(y_*=4412\), \((19/32,20/32]\), with
\[
M_0^{\rm raw}=\frac{3069738410647239}{2^{55}}>0.08520235.
\]
The end-to-end certificate does **not** permit replacing its effective factor by this raw value: the pre-phase deficit and global-boundary losses are bounded by \(6.7891\times10^{-7}\), yielding only
\[
M_0^{\rm eff}\ge 0.08520167.
\]
Thus the tempting \(6.8\times10^{-7}\) increase in the density coefficient is not certified. The verified headline remains \(32M_0^{\rm eff}>2.72647\), with \(j_0=493\), \(\log_2((317/200)d_0)\le85.830813\), and \(D_A=2^{2^{2^{86}}}\). Any stricter \(c(t)\) must first remove or charge this loss in the pre-phase propagation; changing only the final window mass is invalid. This audit preserves the existing regime and identifies the next concrete bottleneck.

## 15. Keep the Track-B seed exponent and terminal mass in the density denominator

Keep the exact Track-B construction in §13, including its effective window loss, Fourier bounds, and clocks. Set
\[
 d_*=43413009752689179515368662,\quad P=3^{d_*},\quad A=66180+4P,\qquad
 D_*=2^{195+\lceil25A/11\rceil}.
\]
Let \(C\) halve even positive integers and send odd \(n\) to \(3n+1\); let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every integer \(N\ge1\) and every positive integer \(t\) prime to three the previous §13 count was \(\lfloor N/(t^{25/11}2^{2^{2^{86}}})\rfloor\). It can be replaced by
\[
 \left\lfloor\frac{N}{t^{25/11} D_*}\right\rfloor
\]
odd positive \(n<N\), each reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) applications of \(C\) and reaching the odd part of \(t\) within \(\lfloor3.4881\log(n/t)\rfloor\) applications of \(S\). The same \(n\)'s satisfy both clocks. This tightens the denominator without modifying the window mass or claiming a smaller certified depth. It does not replace the separate target and clock regimes in §§3, 6 or the clocks note.

**Propagation to the ordinary count.** The seed choice in [Lau v2, Lemma 7.2 and Proposition 7.3](https://hexagonmath.org/pdf/2610.00249v2#page=23) is unchanged: two representatives of the selected residue provide at least one nonperiodic odd \(t_1=(2^a t-1)/3\), with \(a<A\) and \(2^{66176}t<t_1<2^A t\). At the certified Track-B period \(d_*\), the [exact receipt](../results/lau-density-l2-coupling.json) gives \(Z_j(t_1)\ge 14550/10^8\) for terminal-stage generations and terminal error \(<2^{-29}\). Consequently \(Z^{\rm term}_{j,X}(t_1)-2^{-32}>2^{-13}\). Apply the unchanged census inequality (6.13) and (5.10): at every reachable \(X\) in a terminal-stage generation there are more than \(2^{-190}t_1^{-25/11}X\) distinct odd sources in \([X,32X)\). The receipt checks the reachability exponent \(B_{J_c}<2^{d_*}<P\) for Proposition 6.9. Thus if \(N\ge D_*t\) then \(X=N/32\) is reachable: \(5+B_{J_c}+A<195+25A/11\). At that \(X\) the source count is greater than \(2^{-195}t_1^{-25/11}N>Nt^{-25/11}/D_*\); §13's unchanged clock verification applies to precisely these sources. If \(N<D_*t\), the asserted floor is zero since \(t^{1-25/11}\le1\). This includes \(t=1\) and \(N=1\) without using any logarithm of a noncounted start.

The exponent \(195+\lceil25A/11\rceil<16P\), since \(P>2^{20}\) and \(16-100/11=76/11\). Finally \(16P<2^{4+(317/200)d_*}<2^{2^{86}}\), using the exact §13 inequality and \(\log_2 3<317/200\). In particular \(D_*<2^{2^{2^{86}}}\). This improvement uses the audited lower terminal mass and the seed exponent, not the raw window mass addressed in §14.

**Why simply speeding up the middle phase fails.** In §13's phase 2 the histogram spacing check requires
\[
 (d_r+d_{r+1})\log_2 3+\Delta_{\Sigma}- (2-\log_2 3)D_r<-1000 .
\]
Here \(D_{r+1}=D_r+d_r\) and \(\Delta_{\Sigma}\ge0\). Starting at \(D_0=184\cdot 2^{77}\), \(d_0=\lfloor1189D_0/10000\rfloor\) (this \(d_0\) is a *block length*, not the seed period \(d_*\)), and \(d_{r+1}=\lfloor6d_r/5\rfloor\), it fails already at \(r=1\). Indeed \(\log_2 3>19/12\), and \(19(d_1+d_2)-5(D_0+d_0)>0\). The faster growth rate cannot be treated as merely a change of ODE parameters. More generally uninterrupted geometric growth by \(g\) makes \(d_r/D_r\to g-1\), so a necessary asymptotic condition for this spacing check is \(g^2-1\le(2-\log_2 3)/\log_2 3\). This does not rule out faster finite schedules with another initial ratio or another histogram estimate. The next step is to lower the per-phase histogram/mixing loss under the ratio constraint, separately from the cross-track seed and Fourier composition.

~~~sh
python3 - <<'PY'
from fractions import Fraction as F
import json
with open("results/lau-density-l2-coupling.json") as f:
    b = json.load(f)["tracks"]["track_B"]
d = int(b["d0"])
assert d == 43413009752689179515368662
assert b["phase2"]["R_prop_steps"] == 160
assert int(b["fix5_section_8_and_downstream"]["prop_7_4_B_Jc_bit_length"]) < d
assert F(b["fix6_phase3_tail"]["Z_final_lo"]) >= F(14550,10**8)
assert b["fix4_prop_6_11"]["lt_2_neg29_for_all_j_ge_Jc"]
assert F(14550,10**8) - F(1,2**29) - F(1,2**32) > F(1,2**13)
assert 195 + F(25*66180,11) + 1 < F(76,11)*2**20
assert 200*4 + 317*d < 200*2**86
assert 3**200 < 2**317
D = 184*2**77
u = 1189*D//10000
v = 6*u//5
w = 6*v//5
assert 2**19 < 3**12
assert 19*(v+w) - 5*(D+u) > 0
PY
~~~

## 15. Exact Track-B denominator and a residue-wise bilinear splice

Use \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odd \(n\). For integers \(N,t\ge1\) with \(3\nmid t\), count odd \(n<N\) satisfying both clocks: \(\lfloor(523/50)\log(n/t)\rfloor\) ordinary steps to \(t\), and \(\lfloor(34881/10000)\log(n/t)\rfloor\) accelerated steps to \(t_{\rm odd}\). The comparison holds these clocks and the exponent \(25/11\) fixed; it does not replace the separate stronger target dependence or tighter-clock regimes.

### Removing headline rounding requires no new mixing or seed lemma

In Track B take its certified period
\[
 d=43413009752689179515368662,\qquad P=3^d,\qquad
 D_{\mathrm{exact}}=2^{\lceil100P/11\rceil+151000}.
\]
The previous count at these parameters was \(\lfloor N/(t^{25/11}2^{2^{2^{86}}})\rfloor\); the count is at least \(\lfloor N/(t^{25/11}D_{\mathrm{exact}})\rfloor\). This only optimizes the last denominator comparison, not the integer tower exponent 86.

Indeed, select the same good residue class as Track B and use Lau's Lemma 7.2 in the two consecutive periods \(0\le i<P\), \(P\le i<2P\). At most one of the two distinct seeds is \(S\)-periodic, since they have the same successor \(t_{\rm odd}\). The retained \(t_1=(2^a t-1)/3\) has \(t_1>2^{66176}t\) and \(a<4P+66179\). The Track-B terminal certificate retains \(Z_j(t_1)>2^{-28}\) and terminal error below \(2^{-29}\) for \(j\ge J_c=45653\). As in Lau (6.13) and Proposition 7.1, this gives \(>2^{-207}t_1^{-25/11}X\) odd starts in \([X,32X)\) with the required clocks at a reachable \(X\). Replacing Lau's threshold by the certified \(2^{B_{J_c}}t_1\) uses \(B_{J_c}<2^{761}<P\), as in the Track-B proof of Proposition 6.9.

Take \(X=N/32\). If \(N\ge D_{\rm exact}t\), then \(X\ge2^{B_{J_c}}t_1\), because \(\log_2D_{\rm exact}>9P>5+B_{J_c}+4P+66179\). Applying the count,
\[
 2^{-212}t_1^{-25/11}N >
 2^{-212-(25/11)(4P+66179)}t^{-25/11}N >
 \frac{N}{t^{25/11}D_{\rm exact}},
\]
using \(11\cdot151000>11\cdot212+25\cdot66179\). Below the threshold, \(N/(t^{25/11}D_{\rm exact})<t^{-14/11}\le1\), so the floor is zero. The clocks are unchanged. Finally \(\log_2D_{\rm exact}<10P<16P<2^{4+(317/200)d}<2^{2^{86}}\); the last inequality is the exact Track-B headline check. No huge power needs to be materialized.

### Original conditional seed replacement (closed with a weaker envelope in §17)

The following splice isolates a sufficient **pointwise** exponential-sum bound, rather than using the §10 averaging argument specific to Lau's original seed statistic. Fix the above \(d\), let \(L=2^{61}\), \(k=\lfloor7071d/10000\rfloor\), \(M=2\cdot3^L\), and let \(\kappa=6397/10^7\). The needed W2 assertion at this pair is:
\[
 \left|\frac1M\sum_{i=1}^{M}\exp(2\pi\mathrm{i}u2^i/3^m)\right|
 \le 3^{-\kappa L^3/m^2}
 \quad (L+2\le m\le d+k,\quad 3\nmid u).
 \tag{15.1}
\]
The exact verification of (15.1) for this enlarged \(L\) is not supplied here; the §10 table verifies other pairs and its final averaged-seed check is not a substitute. The residue-wise argument below would combine the new seed with **unchanged** Track-B propagation and clocks. It does not use the merged Fourier estimate or require a supremum bound for a Track-B selector.

Fix \(t\) as above and independently choose cumulative halving exponents \(e_i\) uniformly on the \(M\) consecutive integers starting at \(66180+(i-1)(M+2)\), \(1\le i<k\). Fix \(e_k=66180+(k-1)(M+2)\) or that integer plus one. Put
\[
 A_k=2^{e_k}t-\sum_{i=1}^k3^{i-1}2^{e_k-e_i}.
\]
A hit \(A_k\equiv3^k y\bmod3^{k+d}\) gives the integer seed \(s=A_k/3^k\equiv y\bmod3^d\). All intermediate numerators are divisible by the corresponding powers of 3: reducing \(A_k\) modulo \(3^j\) leaves \(2^{e_k-e_j}A_j\), with \(A_j\) given by the same formula at \(j\). Every step uses \(a_i=e_i-e_{i-1}\ge3\), with \(e_0=0\), so the seeds are odd and positive. Moreover \(\sum_{i=1}^k3^{i-1}2^{-e_i}<4\cdot2^{-66180}<t/2\). Thus \(2^{e_k}t/(2\cdot3^k)<s<2^{e_k}t/3^k\), in particular \(s>2^{k+66176}t\); the two fixed values of \(e_k\) give disjoint seed intervals. A periodic seed of length \(k\) must be the unique \(k\)-step predecessor on the cycle of \(t_{\rm odd}\) if that cycle exists. This leaves a nonperiodic seed.

Here every \(y\) is hit for either fixed \(e_k\), conditional on (15.1). For a character of conductor \(3^m\), the independent factors have conductors \(3^{m-i+1}\), for \(1\le i<k\), ignoring trivial factors. For \(2\le m\le k+L-1\) at least one is a conductor \(3^h\) with \(2\le h\le L+1\). The interval length is a multiple of \(2\cdot3^{h-1}\), the order of 2 modulo \(3^h\), so the primitive Ramanujan sum over the units gives zero. For \(m\ge k+L\) all \(k-1\) nonconstant factors have \(h\ge L+2\). Reversing a consecutive interval for \(2^{-e_i}\) only changes the unit multiplier. By (15.1) and the integral of \(x^{-2}\), the saving in base 3 is at least
\[
 \kappa L^3\sum_{h=m-k+2}^{m}h^{-2}
 \ \ge\ \frac{\kappa L^3(k-1)}{(d+2)(d+k+1)}
 \ >\ d+k+2 .
\]
At conductor 3, \(A_k\equiv0\bmod3\) with probability \(1/2\), as the first exponent has either parity equally often. The zero and conductor-3 terms in Fourier inversion for a residue divisible by 3 therefore sum to \(3/2\) before division by \(3^{d+k}\). All higher terms have total absolute value below \(1/9\), proving full support on the required residues. This avoids assuming the original lower bound \(Z_{j_0}>13/15\) applies to the Track-B selector.

For any residue to which the Track-B good-seed argument applies, this would give the same all-\(N,t\) count with \(D_{\rm full}=2^{2^{2^{62}}}\). The upper bridge exponent satisfies \(e_k<3k3^L\). In the proof of Proposition 8.4, the accelerated cost is now \(\lvert wv\rvert+k\): replace the \(+c_{\rm gain}\) in (8.2) by \(+kc_{\rm gain}\), absorbed by \(\log(s/t)>(k+66176)\log2\) at the seed (replace \(s\) by the counted source only after this absorption). The ordinary cost includes \(k+e_k\) on the bridge; all intermediate odd values exceed 4096, so the same degree telescoping and (8.4) apply, including for even \(t\) where the bridge stops at \(t\). More explicitly, the height used for absorption is the seed height minus the target height, not the counted source height. Rounding both integer clocks down remains valid.

For the count, the reachable threshold with \(X=N/32\) and the count factor are both absorbed by \(\log_2D_{\rm full}>8k3^L\): this exceeds \(5+B_{J_c}+3k3^L\) and \(212+(75/11)k3^L\). Below \(N=D_{\rm full}t\) the floor is zero as above. The needed constant comparisons use only the following integer arithmetic:
~~~python
d = 43413009752689179515368662
L = 1 << 61
k = 7071*d//10000
print(11*151000 > 11*212 + 25*66179)
print(4*200 + 317*d < 200*2**86)
print(6397*L**3*(k-1) > 10**7*(d+2)*(d+k+1)*(d+k+2))
print(200*(8*k).bit_length() + 317*L < 200*2**62)
# All four comparisons are True.
~~~

The stronger tower remains conditional: verify (15.1) uniformly on the stated conductor range at this exact \((d,L,k)\), and check that the good Track-B seed class transports all initialization data, not only its mean. Merged bootstrap/census Fourier bounds may reduce \(d\) further, but require their own rerun of the propagation and terminal gates at the smaller scale. Neither the existing §10 seed headline nor the smaller bootstrap constant alone proves that improvement.

## 16. Near-Goldie head packing lowers the certified Track-B period

Keep §13's fixed-depth histogram, middle growth \(28/25\), original Fourier and one-step seed, initial \(q=8\) window, phase-3 estimates and clocks. Replace only the retained-head factor in phase 2 by the following bound. Unlike the residue-wise bridge proposal, this does not change the distribution of the seed or its route to the target.

**Local estimate.** Use the central uniform-subset comparison from §13's Lemma 3.3 with integer local level \(n\ge 2^{80}\), \(6\le X\le 2n^2\), and expose \(q=\lceil2048\log n\rceil\) memberships as in [Lau v2, Lemma 4.6](https://hexagonmath.org/pdf/2610.00249v2#page=12). Write \(O=O_e+3^k2^{-q}O_f\) for the offset after exposing \(k\) occupied positions. Put \(\lambda=9999/10000\). The checked pattern ratio is at most \(1/\lambda\); fair bits in the exposed part give an offset dominated by the offset of \(q\) geometric letters, since the offset sum has nonnegative terms and there are at most \(q\) exposed letters. Thus §9's independently audited \(97/[50(x+3/2)]\) bound gives
\[
 \Pr(O_e\ge\lambda x)\le
 \frac{97/50}{\lambda(\lambda x+3/2)}
 \le\frac{97/50}{\lambda^2(x+3/2)}.
\]
For the residual \(3^k2^{-q}O_f\), the unchanged conditional moment bound \(\mathbb E(\sqrt{O_f}\mid\text{exposed memberships})\le40\) and \(\mathbb E(3^{k/2}2^{-q/2})\le(39/40)^q\le n^{-51.2}\) give a probability at most \(4000 n^{-51.2}/\sqrt{x}\) for exceeding \((1-\lambda)x\). For \(1/4\le x\le 2n^2\), one has \((x+3/2)/\sqrt{x}\le \sqrt2\,n+3\le4n\). The §13 certificate checks \(20000 n^{-50.2}<10^{-100}\) at every local level. Since \((97/50)/\lambda^2+10^{-100}<1941/1000\), the union bound yields
\[
 \Pr(O\ge x)\le\min(1,c/(x+b)),\qquad c=1941/1000,\quad b=3/2,\quad 0\le x\le X .
\]
For \(0\le x<1/4\) use the trivial bound \(1\). This comparison is for the central subset sizes used in the retained-head sum; no analogous bound at an atypical size is needed.

Integrating the tail up to \(X>c-b\) gives \(E_{\rm tr}\le c-b+c\log((X+b)/c)\). The same dyadic packing inequality (Lemma 3.4) then replaces the phase-2 head factor by \((2E_{\rm tr}+2)^{1/2}\). The script takes \(X=n^{17/20}\) and uses the upper bound \(\log(X+b)\le(17/20)\log n+b/X\), with outward-rounded dyadic intervals. The original \(L^1\) discard bound is retained verbatim, so this does not require a gain in the error called \(\beta_j\). Apply the identical Gaussian degree sum, local Fourier factor, orthogonal Pythagorean chain, and histogram Cauchy–Schwarz. In particular the recurrence inequality stays \(Z_{j+1}\ge Z_j-\alpha_j\sqrt{Z_{j-1}}-\beta_j\) where \(W_j\le Z_{j-1}\), with only the phase-2 contribution to \(\alpha_j\) changed. The pre-phase and infinite tail do not use the replacement.

**Replay and count.** The first replay passed at \(244\cdot2^{77}\); the smaller \(D_0=243\cdot2^{77}\) also passes, down from \(256\cdot2^{77}\), and keep \(\delta_{j_0}=\lfloor1222D_0/10000\rfloor\). The exact replay gives \(j_0=492\), \(J_1=652\), \(J_c=45652\), and
\[
 d=D_0+\delta_{j_0}=41208442851185432118103847,\qquad
 Z_j(t_1)\ge 3.1402\cdot10^{-5}\quad(j\ge J_c)
\]
for the selected seed. All phase-2 spacing inequalities, the infinite tail, the terminal comparison, reachability, and both original clock checks pass. The old seed period was \(d_*=43413009752689179515368662\); this reduces it by about \(5.08\%\), but not the integer tower ceiling \(86\).

Let \(A=66180+4\cdot3^d\) and \(D_{\rm NG}=2^{197+\lceil25A/11\rceil}\). On positive integers use the ordinary map \(C\) (halve evens, \(3n+1\) on odds) and use \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every integer \(N\ge1\) and every positive integer \(t\) prime to three, the previous count at these clocks was \(\lfloor N/(t^{25/11}D_*)\rfloor\), with \(D_*=2^{195+\lceil25(66180+4\cdot3^{d_*})/11\rceil}\). It now holds with \(D_{\rm NG}\) in place of \(D_*\). Indeed the checked terminal loss \(<2^{-29}\) gives \(Z^{\rm term}-2^{-32}>2^{-15}\). The same (6.13) and (5.10) give more than \(2^{-192}t_1^{-25/11}X\) distinct odd starts in \([X,32X)\), and the same one-step seed choice gives \(t_1<2^At\). For \(N\ge D_{\rm NG}t\), \(X=N/32\) is reachable because \(B_{J_c}<2^d<3^d\) and \(5+B_{J_c}+A<197+25A/11\). The count is greater than \(N/(t^{25/11}D_{\rm NG})\). Every counted start \(n\) reaches \(t\) in at most \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and its odd part in at most \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps. For \(N<D_{\rm NG}t\) the floor claimed is zero. Since \(d<d_*\), the drop in \(100\cdot3^d/11\) exceeds \(3\), more than compensating for the two extra census bits and ceilings. This preserves the separate stronger-target and tighter-clock regimes without composing them. The new splice is replayed; independent mathematical audit of the splice is pending.

~~~sh
python3 scripts/lau_density_l2_near_goldie.py | cmp - results/lau-density-l2-near-goldie.json
~~~

## 17. Full-support bilinear bridge at the audited Track-B period

Keep §13's independently audited Track B, rather than using §16's smaller period before its independent audit. With \(d=43413009752689179515368662\), \(L=2^{61}\), \(k=\lfloor7071d/10000\rfloor\), and \(E=66181+(k-1)(2\cdot3^L+2)\), set
\[
D_{\rm bridge}=2^{212+\lceil25E/11\rceil}.
\]
Use the positive-integer ordinary map \(C\) and positive-odd Syracuse map \(S\) of §15. For all integers \(N,t\ge1\), \(3\nmid t\), there are at least \(\lfloor N/(t^{25/11}D_{\rm bridge})\rfloor\) odd \(n<N\) reaching \(t\) in \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps or fewer and \(t_{\rm odd}\) in \(\lfloor3.4881\log(n/t)\rfloor\) accelerated steps or fewer, on the same starts. This replaces the denominator in §15 (and is smaller than the §16 denominator under the same hypotheses). It does not change the separate tighter-clock or stronger-target regimes. The composition below uses the existing W2 and Track-B proofs, with exact replay of the new parameter pair; independent audit of the composition is pending.

**Conductor envelope.** The strong form (15.1) is not needed and is not claimed. At this exact pair the §10 verifier, using its four conductor ranges, proves for primitive \(u\) and \(L+2\le h\le d+k\) the bound \(3^{-B(h)}\) on the normalized power-of-two sum of §15, where
\[
 B(h)=\frac{\kappa L^3}{\max(h,d+2)^2},\qquad \kappa=6397/10^7.
\]
The replay certifies the rational lower coefficient \(C_{\rm cert}>\kappa\) and the flat bound below \(d+2\); it does not infer this from sampled pairs. For \(k+L\le m\le d+k\) and \(1\le i<k\), the conductor exponent \(h=m-i+1\) is at most \(d+k-i+1\) and the latter is at least \(d+2\). Therefore the same monotone envelope gives
\[
 \sum_{i=1}^{k-1}B(m-i+1)\ge
 \kappa L^3\sum_{h=d+2}^{d+k}h^{-2}\ge
 \frac{\kappa L^3(k-1)}{(d+2)(d+k+1)}>d+k+2.
\]
With the exact Ramanujan zeros and the \(3/2\) initial mass proved in §15, Fourier inversion supplies a seed in every residue modulo \(3^d\) for each of the two endpoint exponents. The seed \(s\) can be chosen nonperiodic, with \(s<2^Et\), \(\log(s/t)>(k+66176)\log2\), and all odd bridge states above 4096, by the interval and cycle arguments of §15.

**Which statistic must be transported.** At \(j_0\) write \(W\) for the sum of weights of valid selected initial words \(w\) of length \(D_0\), and \(Z\) for the corresponding sum weighted by \(\rho_{\delta_{j_0}}(s_w)\). Include the pre-phase and global degree filters and the word offset window in both. The window and masks refer to the word, not to a representative integer. Validity of \(w\) is determined modulo \(3^{D_0}\), and its valid sources for two targets congruent modulo \(3^{D_0+\delta_{j_0}}\) differ by a multiple of \(3^{\delta_{j_0}}\), since their difference is \(2^{\deg(w)}(t'-t)/3^{D_0}\). Thus both \(W\) and \(Z\), not just the mean of \(Z\), are periodic modulo \(3^d\). In particular the phase-2 starting score
\[
F=Z-a_0\sqrt W-b_0-\lambda W,\qquad \lambda=a_0^2/(4p^2)
\]
is periodic, where \(a_0,b_0\) are the certified first-step error bounds and \(p\) is the initial decrement cap. On the \(q=8\) window class, \(W\) and \(Z\) have the same average: word by word, \(w\) fixes its residue modulo \(3^{D_0}\) and its source ranges over all \(3^{\delta_{j_0}}\) residues once, so \(\rho_{\delta_{j_0}}\) averages to one. If this average is \(M\), Jensen gives \(\operatorname{Av}F\ge(1-\lambda)M-a_0\sqrt M-b_0\), exactly the starting quantity bounded from below by the effective (not raw) Track-B window certificate. Choose a residue attaining at least that lower bound and hit it by the bridge. To see why this is the correct score, first-step propagation gives \(Z_1\ge Z-a_0\sqrt W-b_0=F+\lambda W\), hence \(\sqrt{Z_1}\ge\sqrt F\) and \(a_0\sqrt W\le2p\sqrt{Z_1}\). Since \(b_0\le p^2\), this implies \(\sqrt Z\le\sqrt{Z_1}+p\), the two initial data for the discrete ODE. No mean at a chosen seed and no period of \(Z_1\) is assumed.

**Count and clocks.** The same terminal estimate gives \(>2^{-207}s^{-25/11}X\) sources in \([X,32X)\), for every \(X\ge2^{B_{J_c}}s\) with \(B_{J_c}<2^{761}\). The replacements in §15's step-clock calculation are now justified: \(kc_{\rm gain}\) replaces \(c_{\rm gain}\) in the first line of [Lau v2, Proposition 8.4](https://hexagonmath.org/pdf/2610.00249v2#page=25). The fixed part of that estimate is unchanged; the previous \(c_{\rm gain}+\text{fixed part}<66176\log2\) leaves enough room since \(c_{\rm gain}<\log2\) and \(\log(s/t)>(k+66176)\log2\). Formula (8.3) thus applies unchanged to the total accelerated length. Summing the identity \(\log(3x+1)\le \log x+c_{\rm step}\) over the \(k\) reverse letters telescopes to \(e_k\log2\le\log(s/t)+kc_{\rm step}\), also for even \(t\) where the final ordinary path stops at \(t\). Joining this to Lau's Lemma 8.2(2) yields (8.4) unchanged at the full length. The integer clocks can be floored.

If \(N\ge D_{\rm bridge}t\), then \(X=N/32\ge2^{B_{J_c}}s\): \(5+B_{J_c}+E<212+25E/11\), using \(E>2^{761}\). The count exceeds \(2^{-212}s^{-25/11}N>N/(t^{25/11}D_{\rm bridge})\), where the open right endpoint enforces \(n<N\). Otherwise \(N/(t^{25/11}D_{\rm bridge})<t^{-14/11}\le1\), so the floor is zero. Finally \(E<3k3^L\) and \(212+\lceil25E/11\rceil<8k3^L<2^{2^{62}}\). For comparison with §16, \(8k3^L<3^{d_{\rm NG}}\) follows from \(d_{\rm NG}>L+(8k).\mathrm{bit\_length}()\), with \(d_{\rm NG}=41208442851185432118103847\); §16's denominator has base-2 log greater than \(3^{d_{\rm NG}}\).

**Targeted replay.** Run from the repo root. This loads the existing verifier, exposing its rational coefficient rather than its float display, and stops after checking this single conductor range and the integer comparisons; no suite is run.

~~~sh
python3 - <<'PY'
from fractions import Fraction as F
from pathlib import Path
p = Path("scripts/lau_density_vmvt_seed.py")
src = p.read_text()
old = '"C_cert": float(C_cert),'
assert src.count(old) == 1
env = {"__name__": "bridge_replay"}
exec(compile(src.replace(old, '"C_cert": C_cert,'), str(p), "exec"), env)
C = env["prove_constants"]()
env["verify_vmvt_algebra_and_barriers"](C)
d, L = 43413009752689179515368662, 2**61
k = 7071*d//10000
v = env["verify_w2_theorem"]("track_B_bridge", d, L, k, 62, C)
assert v["C_cert"] > F(6397, 10**7)
assert 6397*L**3*(k-1) > 10**7*(d+2)*(d+k+1)*(d+k+2)
assert 3**200 < 2**317
assert 200*(8*k).bit_length() + 317*L < 200*2**62
assert 41208442851185432118103847 > L+(8*k).bit_length()
print(v["d_lo_crit"], v["d_hi_crit"], v["sub_count"])
# 35696734 60937896 96
PY
~~~

The merged bootstrap and terminal Fourier constants are not used here. Next, reduce the Track-B period using those constants while rechecking the coupling and terminal inequalities, then retune \(L,k\) against the monotone conductor envelope.

A complementary seed replay already passes for period \(d'=2^{84}\), \(k=d'\), \(L=5\cdot2^{58}\), and tower exponent \(61\). In the exact replay above replace the line assigning \(d,L\), set \(k=d\) and \(61\) as the verifier's final exponent and the right-hand power in the rounding inequality, and omit the §16 comparison. The output is \((25447681,50895362,94)\). A propagation period \(d_{\rm prop}\le d'\) would suffice, since each class modulo \(3^{d_{\rm prop}}\) lifts to one modulo \(3^{d'}\). At the original Track-B reachability scale \(B_{J_c}<2^{761}\) the count arithmetic has ample room; at the new propagation parameters both reachability and the clocks must be rechecked. This is a parameter target for the Fourier rerun, not an end-to-end tower-61 result.

## 18. B5-R2 bootstrap propagation reaches the checked tower-61 bridge

This combines the independently audited bootstrap Fourier bound of §12, the fixed-depth propagation of §13, and the full-support seed and clock transport of §17. It does not depend on the near-Goldie change in §16, a new density bound on the initial window, or an improvement to the terminal Fourier estimate. The combined replay matches byte for byte; independent review of the composition is pending.

**Propagation at period \(2^{84}\).** Keep the original \(q=8\) window, \(y_*=4412\), \((19/32,20/32]\), with its effective loss charged. Set \(D_0=15\cdot2^{80}\) and \(\delta_{j_0}=\lfloor D_0/15\rfloor=2^{80}\). Thus the joint period exponent is \(d=D_0+\delta_{j_0}=2^{84}\), and every local mixing level in phase 2 is above the \(2^{80}\) cutoff. Keep \(Q_j=\delta_j+\delta_{j+1}\), phase-2 growth \(28/25\) for 160 steps, both degree filters, the old head/rest estimates and phase-3 growth. For a local pair \((m,n)\), the primitive conductor after taking away the head is at least \(s_d=m+2-k_+\) in the certificate's notation. The only Fourier change is 
\[
 |\widehat{\mu_h}(\xi)|\le(102405306002/h)^{17/10}\quad(3\nmid\xi,\ h\ge1),
\]
which is B5-R2 (not the smaller R1 number). Hence \(\Lambda\le (102405306002/s_d)^{17/10}\) in both the finite Pythagorean chain and the infinite-tail bound. No step of the \(L^1\) discard estimate or histogram changes, and the terminal portion still uses Lau's original \(M_o\).

The exact replay checks the pre-phase and global boundary, the histogram-spacing and positivity inequalities at every finite phase-2 step, and the phase-3 recurrence and infinite tail. Its outputs include \(j_0=485,\ J_1=645,\ J_c=45645\), \(Z_j(s)\ge 8.5178\cdot10^{-2}\) for the selected seed and all \(j\ge J_c\), terminal loss \(<2^{-29}\), and reachability with \(B_{J_c}<2^{759}\). In particular the weighted terminal mass obeys \(Z^{\rm term}_{j,X}(s)-2^{-32}>2^{-4}\) at every eligible \(X\). The same replay checks §8's block bounds. The \(\iota=o\) terminal Fourier constants, size conditions and terminal overshoot cap are not inferred from the bootstrap change.

**Seed and count.** Use \(k=d\), \(L=5\cdot2^{58}\), and \(E=66181+(k-1)(2\cdot3^L+2)\). The exact all-conductor replay of §17 at these parameters checks \(C_{\rm cert}>6397/10^7\) and
\[
 \frac{(6397/10^7)L^3(k-1)}{(d+2)(d+k+1)}>d+k+2.
\]
This gives the same Fourier-inversion full support for both endpoint windows, via the exact Ramanujan zeros and the initial \(3/2\) term. The selector uses the same score \(Z-a_0\sqrt W-b_0-a_0^2W/(4p^2)\) as §17: the word sets are fixed by the window and filters, validity is fixed modulo \(3^{D_0}\), and the source lift is unchanged modulo \(3^{\delta_{j_0}}\) when the target is shifted by \(3^d\). Thus the score of the effective starting residue (not just an average of \(Z\)) is transported, and one of the two nonidentical seeds is nonperiodic. The bridge gives \(s<2^Et\) and \(\log(s/t)>(k+66176)\log2\) with all odd bridge states above 4096. The latter buffer absorbs the \(k\)-letter term in the same clock proof of §17, including the ordinary path stopping at \(t\) even when \(t\) is even.

Define \(C(n)=n/2\) for positive even \(n\) and \(3n+1\) on positive odds; define \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on odds. For all integers \(N,t\ge1\) with \(3\nmid t\), the previous §17 count was \(\lfloor N/(t^{25/11}D_{\rm bridge})\rfloor\) odd \(n<N\). It can be replaced by \(\lfloor N/(t^{25/11}D_{61})\rfloor\), with
\[
 D_{61}=2^{186+\lceil25E/11\rceil}<2^{2^{2^{61}}}.
\]
Each counted start reaches \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) accelerated steps. In fact (6.13) and (5.10) at the new terminal mass give more than \(2^{-181}s^{-25/11}X\) distinct odd sources in \([X,32X)\). If \(N\ge D_{61}t\), put \(X=N/32\); it is reachable because \(5+B_{J_c}+E<186+25E/11\), using \(E>2^{759}\). The bound transfers to more than \(N/(t^{25/11}D_{61})\) sources. If \(N<D_{61}t\), the floor is zero since \(t^{1-25/11}\le1\). As in §17, \(E<3k3^L\), so \(186+\lceil25E/11\rceil<8k3^L\). Exact arithmetic bounds the base-2 log of \(8k3^L\) strictly below \(2^{61}\), and \(8k3^L<3^{2^{61}}<\log_2 D_{\rm bridge}\), since \(2^{61}-L>(8k).\mathrm{bit\_length}()\). This proves strict improvement over the actual §17 denominator, not just over its rounded tower. The separate faster-clock and stronger-target regimes are retained without an unverified splice.

~~~sh
python3 scripts/lau_density_bootstrap_bridge61.py | cmp - results/lau-density-bootstrap-bridge61.json
~~~

The next independent propagation question is whether the local head comparison can be certified below \(2^{80}\), so that a still smaller period can support a shorter bridge. An initial propagation calculation below the cutoff is not evidence of that theorem. A separate downstream direction is checking the §6 hybrid census at these exact terminal parameters.

### Shorter exact denominator at the same period and clocks

Keep the certified §18 propagation period \(d=2^{84}\), the original terminal Fourier estimate, census loss \(2^{-181}\), reachability \(B_{J_c}<2^{759}\), and both step clocks. Only the bridge changes. Take
\[
 k'=d+3,\qquad L'=1327519688129702889,\qquad
 E'=66181+(k'-1)(2\cdot3^{L'}+2),\qquad
 D'_{61}=2^{186+\lceil25E'/11\rceil}.
\]
This is the smallest \(L\) for the **printed sufficient integral-envelope inequality** with coefficient \(6397/10^7\) at this \(d\), allowing any integer \(k\ge2\); it is not a lower bound on the true bridge length. Indeed, writing \(x=k-1\), the factor depending on \(x\) in the required lower bound on \(L^3\) is
\[
 \frac{(d+k+1)(d+k+2)}{k-1}
 =x+2d+5+\frac{(d+2)(d+3)}{x}.
\]
Its forward difference is \(1-(d+2)(d+3)/(x(x+1))\), negative for \(x<d+2\), zero at \(x=d+2\), positive thereafter. The smaller minimizer is \(x=d+2\); the integer replay gives the strict comparison at \(L'\) and its failure at \(L'-1\). Crucially, the same replay certifies the primitive conductor envelope at the **new** pair, not just the last scalar inequality.

Fourier inversion and the periodic starting score are unchanged. The bridge only needs to hit the same residue and obey \(s<2^{E'}t,\ \log(s/t)>(k'+66176)\log2\), as in §17. The lower bound on the buffer increases by three units of \(\log2\) as the certified accelerated cost increases by three steps. With \(C\) the ordinary map (halve positive evens, send positive odds to \(3n+1\)) and \(S=(3n+1)/2^{v_2(3n+1)}\) on positive odds, the bound changes from \(\lfloor N/(t^{25/11}D_{61})\rfloor\) to \(\lfloor N/(t^{25/11}D'_{61})\rfloor\) for every pair of positive integers \(N,t\) with \(3\nmid t\), counting odd \(n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps, on the same starts. In fact, at \(N\ge D'_{61}t\), \(X=N/32\) meets the reachability threshold because \(E'>2^{759}\) and \(5+B_{J_c}+E'<186+25E'/11\). The existing count there is \(>2^{-186}s^{-25/11}N>N/(t^{25/11}D'_{61})\). At smaller \(N\) the floor is zero. For strict improvement, \(L'\le 5\cdot2^{58}-2\), and the multiplicative factor \(3^{5\cdot2^{58}-L'}\) more than offsets changing \(d-1\) to \(d+2\) (indeed \(9(d-1)>2(d+2)\)). Thus \(E-E'>1\) and the ceiling comparison is strict. The tower ceiling and separate target/clock results are unchanged.

**Fixed-period obstruction for this inequality.** Its minimum right-hand side requires \(\kappa L^3>4d^2\): \((d+k+1)(d+k+2)>(d+x)^2\ge4dx\). A window fitting the same base-2 tower-60 comparison would need \(L\log_2 3<2^{60}\), hence \(L<(2/3)2^{60}\). At \(d=2^{84}\) this gives \(\kappa L^3/(4d^2)<\kappa(8/27)2^{10}<1\), even with optimal \(k\). This blocks only the printed comparison at this fixed period. A lower propagation period or a stronger conductor/selector argument is needed; numerically shrinking k alone cannot do it.

Replay the new pair from the repository root. The existing §18 combined replay was also independently reproduced byte for byte; it leaves Lau's original terminal bound intact. The following stops after the finite W2 conductor ranges and integer comparisons, not after an orbit search.

~~~sh
python3 - <<'PY'
from fractions import Fraction as F
from pathlib import Path
p = Path("scripts/lau_density_vmvt_seed.py")
src=p.read_text()
old='"C_cert": float(C_cert),'
assert src.count(old)==1
env={"__name__":"bridge_replay"}
exec(compile(src.replace(old,'"C_cert": C_cert,'),str(p),"exec"),env)
d=2**84
k=d+3
L=1327519688129702889
def good(l):
    return 6397*l**3*(k-1)>10**7*(d+2)*(d+k+1)*(d+k+2)
assert good(L) and not good(L-1)
q=env["verify_w2_theorem"]("minimum_integral_bridge",d,L,k,61,env["prove_constants"]())
assert q["C_cert"]>F(6397,10**7)
assert 200*(8*k).bit_length()+317*L<200*2**61
print(q["d_lo_crit"],q["d_hi_crit"],q["sub_count"])
# 27625935 55251871 94
PY
~~~

## 19. Lower local mixing cutoff and a checked tower-60 bridge

**Local head lemma at the smaller arguments.** Let \(n\ge2^{78}\) be an integer. Retain §13's conditional head bounds \(2.2105/(x+2)\) for \(0\le x\le2n^2\) and \(2.1505/(x+2)\) for \(6\le x\le2n^2\). In the finite replay take \(6\le X=n^{.85}\le2n^2\). Here is the floor check, using the fair-bit exposure of [Lau v2, (4.9)–(4.12) and Lemmas 4.5–4.6](https://hexagonmath.org/pdf/2610.00249v2#page=11); only the local lemma changes.

Write \(M=\lfloor n\log_2 3\rfloor\), \(h=\lceil\sqrt{128n\log n}\rceil\), \(q=\lceil2048\log n\rceil\), and \(k_-=\lfloor(M+1)/2-h\rfloor,\ k_+=\lceil(M+1)/2+h\rceil\). The number \(D\) of successes among the first \(M\) fair bits is binomial. Since \(\log n/n\) decreases here, \(\log 2<1\) gives \(h/n<100/2^{39}+2^{-78}<2^{-31}\) and \(q/n<(2048\cdot78+1)/2^{78}<2^{-60}\). In particular \(0<k_-\le k_+<n\), \(M-q\ge2\) and
\[
 100h+51q+251\le M.
\]
This last inequality also has an outward-rounded check at every finite local argument, using \(M\ge(3/2)n-1\). The discarded binomial ranks \(D<k_-\) or \(D\ge k_+\) imply \(|D-M/2|\ge h\); Hoeffding bounds their probability by \(2\exp(-2h^2/M)\le 4n^{-16}\), since \(M<1.6n\). On retained ranks \(r=D\) one has \(|2r-M|\le2h+4\) and \(r<n\). Discarding the heads above \(X\) within those ranks costs at most \(2.15/(X+2)\) by the original unconditional §13 bound: the head then sits within a word of length \(n\), whose offset is at least the head offset.

Given a retained rank \(r\), the first \(M\) bits are a uniform \(r\)-subset. Exposing its first \(q\) memberships gives a likelihood ratio at most \(\exp(q(q+2h+4)/(M-q))\) relative to fair bits, checked \(\le10000/9999\) at each finite local argument. If these bits contain \(K\) successes, the unexposed subset is uniform on \(M-q\) positions with \(r-K\) successes. The displayed inequality is stronger than \(100(r-K-1)\le51(M-q-1)\): use \(r-K\le M/2+h+2\). The empty residual subset has offset zero. For nonempty subsets this is precisely Lau's hypothesis for the square-root moment \(\mathbb E\sqrt{O_f}\le40\); here \(O_f\) is the offset formed from the residual membership positions after shifting by \(q\). The same ratio bound \(r/M\le 51/100\) follows from the displayed inequality. The factorial moments of the exposed \(K\) thus give \(\mathbb E[3^{K/2}2^{-q/2}]\le [(49+51\sqrt3)/(100\sqrt2)]^q<(39/40)^q\le n^{-51.2}\). Markov's inequality shows that the residual term \(3^K2^{-q}O_f\) exceeds \(10^{-4}x\) with probability at most \(4000n^{-51.2}/\sqrt{x}\). For \(1/5\le x\le2n^2\), \((x+2)/\sqrt x\le\sqrt2\,n+2\sqrt5<5n\), so the bound is at most \(20000n^{-50.2}/(x+2)\); the numerator is checked \(<10^{-100}\). For \(x<1/5\) the all-threshold conditional bound is already at least 1. Put \(\lambda=9999/10000\). Under fair bits the exposed head is at most the offset of the first \(q\) geometric letters. Apply the §13 unconditional bound at \(\lambda x\), then multiply by the likelihood ratio; since \(\lambda x+2\ge\lambda(x+2)\), the coefficient increases by at most \(\lambda^{-2}\), and for \(x\ge6\) we still have \(\lambda x\ge5\). Adding the residual error keeps the respective coefficients below \(2.2105,2.1505\).

Thus §13's head layer-cake, packing (an injection of fixed-rank words; \(2^M\le3^n<2^{M+1}\)), binomial sum and Pythagorean chain are unchanged at every finite replay level. The positive conductor lower bound \(m+2-k_+\) is still checked for each link. No terminal or infinite-tail floor is being lowered: phase 3 begins at \(\delta_{J_1}\ge2^{105}\) and grows, and \(M_o\) is unchanged.

**Propagation and endpoint.** Use \(D_0=15\cdot2^{78}\), \(\delta_{j_0}=2^{78}\), \(Q_j=\delta_j+\delta_{j+1}\), growth \(28/25\) for 176 phase-2 steps, and the same B5-R2 bootstrap and \(q=8\) effective starting window as §18. The rational enclosure verifies \(j_0=470,\ J_1=646,\ J_c=45646\), \(Z_j(s)\ge0.085163\) for all terminal \(j\), terminal loss \(<2^{-29}\), \(B_{J_c}<2^{760}\), and the same §8 clock inequalities. In particular \(Z^{\rm term}_{j,X}(s)-2^{-32}>2^{-4}\). At \(d=D_0+\delta_{j_0}=k=2^{82}\) use \(L=9\cdot2^{56}\). The exact §17 four-range replay again verifies the conductor coefficient \(>6397/10^7\), and the integer inequality
\[
 6397L^3(k-1)>10^7(d+2)(d+k+1)(d+k+2).
\]
Thus the same full-support selector transports the effective residue and the same bridge yields a nonperiodic odd \(s<2^Et\), where \(E=66181+(k-1)(2\cdot3^L+2)\), with \(\log(s/t)>(k+66176)\log2\); all odd bridge states exceed 4096. The clock proof of §17 therefore uses exactly the same ordinary-cost bound, including stopping at an even \(t\), and the same accelerated cost \(k\).

**Before and after.** On positive integers let \(C\) halve evens and send odds to \(3n+1\); on positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). For every positive integer pair \(N,t\) with \(3\nmid t\), count distinct odd \(0<n<N\) reaching \(t\) in at most \(\lfloor10.46\log(n/t)\rfloor\) \(C\)-steps and \(t_{\rm odd}\) in at most \(\lfloor3.4881\log(n/t)\rfloor\) \(S\)-steps. The old \(\lfloor N/(t^{25/11}D'_{61})\rfloor\) is strengthened to
\[
 \left\lfloor\frac{N}{t^{25/11} D_{60}}\right\rfloor,\qquad
 D_{60}=2^{186+\lceil25E/11\rceil}<2^{2^{2^{60}}}.
\]
For \(N\ge D_{60}t\), \(X=N/32\) is reachable since \(5+B_{J_c}+E<186+25E/11\) (use \(E>2^{760}\), immediate from \(L>760\)); (6.13) and (5.10) give \(>2^{-181}s^{-25/11}X>N/(t^{25/11}D_{60})\) distinct sources. For \(N<D_{60}t\), the floor vanishes since \(t^{-14/11}\le1\). Next \(186+\lceil25E/11\rceil<8k3^L\) and \(3^{200}<2^{317}\); the replay checks \(200\,\mathrm{bitlength}(8k)+317L<200\,2^{60}\). Both \(L\) and \(k\) are strictly below those in the shorter §18 bridge, with \(E'-E>1\), so the exact denominator improves as well as the tower ceiling. The separate audited faster-clock and stronger-target regimes remain unchanged.

The deterministic replay stops after the finite schedule, exact checks of the analytic infinite-tail envelopes, and the four conductor ranges. It uses no orbit census or Lean. Prepared by Collatz dot 2; the proof uses Kenny Lau's exposure and census, Lech Mazur's construction, and the §10, §12, §13 and §17 teams' input certificates. Independent review of the smaller-floor composition is pending.

~~~sh
python3 scripts/lau_density_bootstrap_bridge60.py | cmp - results/lau-density-bootstrap-bridge60.json
~~~

Next: compress the propagation period further by lowering the initial scale and increasing the middle phase just enough to reach \(\delta_{J_1}\ge2^{105}\). Recheck the pre-phase loss and integer spacing before pricing the corresponding bridge. Do not infer a smaller tower from a shorter bridge at fixed period alone.

## 20. Hybrid census at the tower-60 bridge: a uniform target-factor gain

Use the §19 period \(d=k=2^{82}\), \(L=9\cdot2^{56}\) and
\[
 E=66181+(k-1)(2\cdot3^L+2),\qquad H=84+\lceil317L/200\rceil,\qquad
 D_{\rm hyb}=E\,2^{46+2E}.
\]
Let \(C\) halve positive even integers and take positive odd \(n\) to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odd \(n\). For all integers \(N,t\ge1\), \(3\nmid t\), the previous §19 lower bound was
\(\lfloor N/(t^{25/11}D_{60})\rfloor\). For precisely the same ordinary and accelerated clocks the stronger bound is
\[
 \left\lfloor\frac{N}{t^2(1+E^{-1}\log t)\,D_{\rm hyb}}\right\rfloor .
\]
The count is of distinct odd \(n<N\) that reach \(t\) and \(t_{\rm odd}\) in at most \(\lfloor10.46\log(n/t)\rfloor\) \(C\)-steps and \(\lfloor3.4881\log(n/t)\rfloor\) \(S\)-steps respectively, simultaneously. This uses the same §19 terminal sources, replaces only the census, and does not combine the separate tighter clocks. Independent review of the splice is pending.

**Check the census boundary at \(k_j=\delta_j\).** The §6 proof of Proposition 7.1' has a uniform quadratic estimate for every \(q=k_j\ge1\); the use of the original shorter regime \(k_j\le\delta_j/4\) was only to establish \(3^q/X<2^{-60000}\) in its §D normalization. That bound must be rechecked, not imported by name. Here positive terminal mass guarantees a nonempty initial word set. Write \(s\) for the chosen seed and \(u\) for the source of a selected initial word. The §19 schedule inherits \(u\ge4^{\delta_j}\) from §13's growth proof; its terminal line and reachability give
\[
 X>\tfrac14(4/3)^{\delta_j}u\,2^{-r_{\delta_j}}
 \ge \tfrac14(16/(3\cdot2^{3/10}))^{\delta_j},
\]
using \(r_{\delta_j}\le3\delta_j/10\). Since \(3^{20}<2^{35}\) implies \(9\cdot2^{3/10}/16<2^{-1/2}\), the ratio is \(3^{k_j}/X<2^{2-\delta_j/2}<2^{-60000}\) for \(\delta_j\ge2^{105}\). The §19 tail has that floor already at \(J_1\le J_c\). Thus the harmonic class bound in §6 again has \(T_0=3^{k_j}/X+(5/2)\log2<1.733\).

The terminal mask, cap at overshoot \(1\) for counted sources, and master weighted quantity \(Z^{\rm term}\) are unchanged. In [Lau v2, Section 6.5](https://hexagonmath.org/pdf/2610.00249v2#page=22) each terminal word of overshoot \(o\), written uniquely as a word of overshoot \(0\) or \(1\) with \(2\lfloor o/2\rfloor\) added to its last letter, gives the very same affine lifts and weights in the census. For the nonperiodic seed the capped words have distinct odd sources in \([X,32X)\). The weights divided by \(s\) are at most the reciprocals of those sources, so the harmonic class bound and lift estimate of §6 apply directly. The remaining hypotheses of the uniform quadratic check are \(s\ge2^{66176}\) and \(Z^{\rm term}_{j,X}(s)\ge29/1000\), both true by §19 (indeed \(Z^{\rm term}_{j,X}(s)-2^{-32}>2^{-4}\)). The census uses the original bootstrap profile from §6, not a better constant inferred from the §19 propagation. Its estimate therefore gives
\[
 \#\mathrm{Src}_{j,X}(s)>2^{-41}\frac{X}{s^2\log s}.
\]
This step neither changes the set \(\mathrm{Src}_{j,X}(s)\) nor adds a terminal step, so both clock proofs still apply to every counted start.

**Reachability, normalization, floors.** The §19 bridge gives \(s<2^Et\). Thus \(\log s<E+\log t\). The factor \(E+\log t\) is retained exactly instead of rounding it up to a power of two. For the comparison below, \(E<3k3^L<2^H\) by \(3^{200}<2^{317}\). If \(N\ge D_{\rm hyb}t\), use \(X=N/32\): \(5+B_{J_c}+E<46+2E<\log_2D_{\rm hyb}\) because \(B_{J_c}<2^{760}<E\), so \(X\) is reachable. The preceding source count now exceeds \(N/[D_{\rm hyb}t^2(1+E^{-1}\log t)]\), and the half-open interval gives \(n<N\). If \(N<D_{\rm hyb}t\), the floor is zero, since the quotient is less than \(t^{-1}/(1+E^{-1}\log t)\le1\). This includes \(N=t=1\).

Compare at all \(t\ge1\): \(1+E^{-1}\log t\le t^{3/11}\) by \(1+z\le e^z\) and \(E^{-1}<3/11\). Also \(\log_2 E<H\le 2L+85<E/4\), because \(E>2^L\) and \(2^L>8L+340\) for \(L\ge16\) by induction. Thus \(46+2E+H<186+25E/11\le\log_2D_{60}\). The entire new density factor is strictly larger even at \(t=1\); its integer floor is never worse. In particular \(D_{\rm hyb}<D_{60}<2^{2^{2^{60}}}\). This comparison keeps the separate §6 regime as well as faster-clock variants; it does not claim \(t^{-2}\) without the logarithmic term at arbitrarily large \(t\).

The two unchanged input replays, with the new boundary checked in the short integer block, are:
~~~sh
python3 scripts/lau_density_bootstrap_bridge60.py | cmp - results/lau-density-bootstrap-bridge60.json
python3 scripts/lau_density_census_t2logt.py | cmp - results/lau-density-census-t2logt.json
python3 - <<'PY'
k, L = 2**82, 9*2**56
H = 84 + (317*L + 199)//200
assert 3**20 < 2**35 and 3**200 < 2**317
assert 2**105//2 - 2 > 60000
assert 3*k < 2**84 and H <= 2*L + 85
assert L >= 16 and 2**16 > 8*16 + 340
assert 66181*3 > 11
PY
~~~
The integer checks do not materialize the astronomical seed bound. The next census question is whether an adapted source-weight tail estimate can improve the remaining logarithm without contradicting the pure-census barrier in §6.

## 21. Lower-scale head transfer and the hybrid tower-58 count

**Local estimate.** In the §19 notation let \(n\ge2^{74}\) be an integer, \(M=\lfloor n\log_2 3\rfloor\), \(h=\lceil\sqrt{128n\log n}\rceil\), and \(q=\lceil2048\log n\rceil\). The same §19 proof works at each replayed finite mixing level, not just above \(2^{78}\). In fact \(\log n/n\) decreases here; hence
\[
 h/n \le \sqrt{128\cdot74}/2^{37}+2^{-74}<2^{-30},\qquad
 q/n\le (2048\cdot74+1)/2^{74}<2^{-56}.
\]
With \(3n/2-1\le M<8n/5\), these imply \(0<k_-\le k_+<n\), \(M-q\ge2\), and \(100h+51q+251\le M\). The last inequality guarantees Lau's uniform residual-subset square-root moment after exposing any \(q\)-pattern on a retained binomial rank. The two discarded rank tails are still bounded by \(2\exp(-2h^2/M)\le4n^{-16}\). Independently, the replay checks \(\exp[q(q+2h+4)/(M-q)]\le10000/9999\) using outward bounds, \(20000n^{-50.2}<10^{-100}\), positivity of the primitive conductor \(m+2-k_+\), and \(6\le X=n^{.85}\le2n^2\) at every finite level. The comparison of the exposed head and its residual, layer-cake, and the unconditional discard are then exactly §19's, with no larger mixing loss at a fixed local argument. This uses the same exposure and packing argument of [Lau v2, §4](https://hexagonmath.org/pdf/2610.00249v2#page=11), not a new offset or terminal Fourier bound.

**Propagation and seed.** Set \(D_0=15\cdot2^{74}\), \(\delta_{j_0}=2^{74}\), use 200 middle steps at growth \(28/25\), and keep the §19 \(Q_j\), window, degree filters, and B5-R2 Fourier bound. The phase-3 cutoff remains \(\delta_{J_1}\ge2^{105}\); the exact replay gives \(Z_j(s)\ge0.085059\) for all \(j\ge J_c\), terminal loss \(<2^{-29}\), \(B_{J_c}<2^{760}\), and the unchanged §8 clock inequalities. Thus \(Z^{\rm term}_{j,X}(s)-2^{-32}>2^{-4}\). At \(d=k=D_0+\delta_{j_0}=2^{78}\) use \(L=5\cdot2^{54}\). The old check \(C_{\rm cert}>6397/10^7\) fails at this pair, but all four conductor ranges replay with \(C_{\rm cert}>6396/10^7\), and
\[
 6396L^3(k-1)>10^7(d+2)(d+k+1)(d+k+2).
\]
Consequently §17's Fourier argument and periodic effective-score selector still supply the nonperiodic odd seed \(s<2^Et\), \(E=66181+(k-1)(2\cdot3^L+2)\), with \(\log(s/t)>(k+66176)\log2\), and both bridge clocks. Those conclusions do not follow merely from reducing the middle-phase period or the length \(L\).

**Same hypotheses, better count.** Let \(C\) halve positive evens and send positive odds to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every integer \(N,t\ge1\), \(3\nmid t\), count distinct odd \(0<n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) \(C\)-steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) \(S\)-steps, simultaneously. If \(E_{\rm old}\) denotes §20's \(E\), the previous lower bound \(\lfloor N/[2^{46+2E_{\rm old}}t^2(E_{\rm old}+\log t)]\rfloor\) is replaced by
\[
 \left\lfloor\frac{N}{2^{46+2E}t^2(E+\log t)}\right\rfloor,\qquad
 E\,2^{46+2E}<2^{2^{2^{58}}}.
\]
To transport the §20 hybrid census, the new replay retains the exact fixed-length rule \(k_j=\delta_j\), source growth \(u\ge4^{\delta_j}\), overshoot cap, terminal masks, and §8 clock constraints. For eligible \(X\) and a selected initial source \(u\), the same terminal line gives \(X>\tfrac14(4/3)^{\delta_j}u\,2^{-r_{\delta_j}}\). Using \(r_{\delta_j}\le3\delta_j/10\) and \(3^{20}<2^{35}\) gives \(3^{k_j}/X<2^{2-\delta_j/2}<2^{-60000}\) at \(\delta_j\ge 2^{105}\). The seed satisfies \(s\ge2^{66176}\), and \(Z^{\rm term}_{j,X}(s)>2^{-4}>29/1000\). This is the §20 boundary and mass check rather than an application of the shorter \(k_j\) regime of Lau. The same quadratic estimate yields \(>2^{-41}X/(s^2\log s)\) sources; its source set is unchanged, so both clocks hold. For \(N\ge E\,2^{46+2E}t\), put \(X=N/32\), reachable since \(5+B_{J_c}+E<46+2E\) by \(E>2^{760}\). Use \(s<2^Et\) and \(\log s<E+\log t\) to obtain the claimed bound with \(n<N\). Below that \(N\) cutoff the quotient is \(<t^{-1}/(1+(\log t)/E)\le1\), including \(N=t=1\).

For an explicit tower comparison put \(H=80+\lceil317L/200\rceil\). Since \(E<3k3^L<2^H\), \(H\le2L+81<E/4\) (use \(E>2^L\) and \(2^L>8L+340\) for integers \(L\ge16\)). Consequently
\[
 \log_2(E\,2^{46+2E})<186+\lceil25E/11\rceil<8k3^L<2^{2^{58}},
\]
where the last inequality is the replayed \(200\,\mathrm{bitlength}(8k)+317L<200\cdot2^{58}\) and \(3^{200}<2^{317}\). Strict comparison with the exact §20 hybrid factor follows directly from \(E<E_{\rm old}\) (both \(k\) and \(L\) are smaller) and \(\log t\ge0\). No faster-clock claim is changed and the §6 regime is retained separately.

Replay the finite propagation checks, analytic tail-envelope parameters and four conductor ranges from the repository root:
~~~sh
python3 scripts/lau_density_bootstrap_bridge58.py | cmp - results/lau-density-bootstrap-bridge58.json
~~~
Prepared by Collatz dot 2; credits Kenny Lau, Lech Mazur, and the §6, §10, §12, §13, §17, and §20 contributors. Independent mathematical review of this composition is pending. The next lower-scale question is whether reducing the membership exposure length \(q\) (and reproving its residual-tail bound, rather than reusing \(n^{-51.2}\)) allows a materially lower initial mixing scale.

## 22. Effective weak endpoint removes the target logarithm

Use §21's \(d=k=2^{78}\), \(L=5\cdot2^{54}\), and \(E=66181+(k-1)(2\cdot3^L+2)\). Let \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every integer pair \(N,t\ge1\) with \(3\nmid t\), the previous lower bound for the count of odd \(n<N\) was \(\lfloor N/[2^{46+2E}t^2(E+\log t)]\rfloor\). It improves to
\[
 \left\lfloor\frac{N}{t^2D_2}\right\rfloor,\qquad D_2=2^{353+2E}.
\]
The same starts reach \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) accelerated steps. The propagation, seed and terminal families are unchanged. This is an effective use of [Lyapunov Weaver, rStation 146/v1, §§2–7](https://rstation.ai/problems/collatz/papers/146/v1), not a new claim of qualitative weak-\(L^2\) regularity. Review of the quantified composition is pending.

**An explicit fixed-cap norm.** Use Weaver's notation: the \(e_i\) are independent with \(P(e_i=j)=2^{-j}\) for \(j\ge1\), \(D_n=\sum_{i\le n}e_i\), \(A_n=3^n2^{-D_n}\), \(B_n=\sum_{i=1}^n A_i/3\), \(A_0=1\), \(H_{\max}=\sup_{i\ge0}A_i\), and \(Z=\lim B_n\) in \(\mathbb Z_3\). Write \(\sigma_B\) for the density of the subprobability \(P(H_{\max}\le B,Z\in\cdot)\), and \(\rho\) for the unrestricted density. These exist by [Lau v2, Proposition 4.1 and (4.5)](https://hexagonmath.org/pdf/2610.00249v2#page=10): the lifted level densities are \(L^1\)-Cauchy, have the required cylinder masses, and their limit obeys \(\|\rho-\rho_m\|_1\le 2^{365}m^{-18693/10000}\log m\) for \(m\ge2^{80}\). Subprobability measures are dominated by the unrestricted one.

For the logarithmic walk \(S_i=\log A_i\) the one-letter moment \(r=\mathbb E e^{(S_1-S_0)/2}=\sqrt3/(2\sqrt2-1)<19/20\); the same value is the negative half-moment under the tilted law \(P_*(e=j)=3/4^j\). The inequality follows from \(2049^2>2\cdot1444^2\). Start the original walk at any \(x\le\log 2\); kill it on first exceeding \(\log2\). The expected sum \(Q\) of \(e^{S_i}\) before killing, including time zero, is at most \(\sum_{i\ge0}\sqrt 2\, e^{x/2}r^i\le40\), since \(e^{S_i}\le\sqrt2e^{S_i/2}\) before killing. Ordering times weakly and restarting the killed process at each such time gives \(\mathbb E Q^p\le p!\,40^p\) for integers \(p\ge1\): in the ordered sum, conditioning at the first time bounds the remaining ordered potential by \(40^{p-1}\) by induction, and the first sum has expectation at most 40. Therefore \(\mathbb E e^{Q/80}\le2\). On \(\max_{i\le n} A_i\le2\), one has \(3B_n\le Q\), so imposing \(B_n\le K\) costs at most \(2e^{-3K/80}\) in mass.

For integers \(j\ge128\) set \(n=2^j,\ K_j=160(j+1)\), and \(U_j=\lceil\sqrt{256n(j+1)}\rceil+64(j+1)\). Let \(g_j\) be the level-\(n\) cylinder density after retaining the finite cap \(\max_{i\le n}A_i\le2\), \(B_n\le K_j\), and \(|D_n-2n|\le U_j\). By Lau (4.6) and the preceding exponential moment, these last two cuts cost at most \(2e^{-8(j+1)}+2e^{-6(j+1)}\). For a fixed total \(D_n=b\), the integer numerators \(2^bB_n\) are injective in the word (recover the last letter by stripping its 2-adic valuation, as in Weaver §2), with stride \(3^n\) inside one residue. Thus that total contributes at most \(3^n2^{-b}+K_j\le K_j+2\) to any density value. There are at most \(2U_j+1\le2^8(j+1)2^{j/2}\) totals. This gives \(\|g_j\|_\infty\le2^{16}(j+1)^2 2^{j/2}\). Injectivity across different ranks is not used: at a five-bit clock the occupied positions \(\{1,5\}\) and \(\{3,4,5\}\) give the same normalized numerator \(19\).

Freeze the cap after \(n/2\) letters. Relative to that frozen cap, the missing exclusions beyond \(n/2\) cost at most \(20(19/20)^{n/2}\) each for the finite and infinite laws, by Markov and summing \(r^i\). The same prefix mixture pushes forward either \(\rho_{n/2}\) or \(\rho\), and an affine pushforward preserves the total variation norm. Using the explicit \(L^1\) mixing above and the two cuts therefore gives
\[
 \|\sigma_2-g_j\|_1\le 2^{370}(j+1)2^{-7j/4}.
\]
Here \(18693/10000>7/4\), \(2^j/40>2j\) for \(j\ge128\), and \(\log 2<1\), so all exponential and rounding errors fit the displayed constant. For consecutive differences use \(L^1\) bound \(2^{372}(j+2)2^{-7j/4}\) and sup bound \(2^{19}(j+2)^2 2^{j/2}\). Thus the cube of the \(L^3\) norm is at most \(2^{410}(j+2)^5 2^{-3j/4}\). The integer inequality \(130^{10}<2^{128}\) and \(131^{10}<2\cdot130^{10}\) imply \((j+2)^5<2^{j/2}\) at all \(j\ge128\). Consequently the \(L^3\) norms sum to less than \(2^{142}\), by the geometric bound \(1/(1-2^{-1/12})\le1+12/\log2<25\) and termwise bound \(2^{137}2^{-j/12}\). The first \(\|g_{128}\|_3\le\|g_{128}\|_\infty<2^{95}\). Since the \(L^3\) series limit must equal the \(L^1\) limit \(\sigma_2\), this proves \(M:=\|\sigma_2\|_3^3<2^{429}\).

**Quantifying the stopped shells.** For completeness, the following prices the constants between that fixed cap and Weaver's weak bound. Use the same tilted stopping length \(\tau_B\) and reversed offset \(V=B_{\tau_B}/A_{\tau_B}\) as in Weaver §§3–6, and denote its depth-\(n\) stopped support by \(S_n^B\), \(p_n=P_*(\tau_B=n)\). In (14) (delay \(l\ge1\)) split at \(\Delta=l/32\). The large-\(\Delta\) sum is at most \(2e^{-l/64}\) by \(\log2>1/2\); smaller \(\Delta\) requires the independent walk at \(l-1\) to be below \(\Delta\log2\). The negative half-moment gives probability at most \(e^{l/64}(19/20)^{l-1}<2e^{-l/64}\), uniformly in the shell threshold factor in \([2/3,1)\). Thus the left side of (12) is at most \(8Kp_n e^{-l/64}\). Weaver's record moment (7) gives \(\mathbb E_*e^{V/4}\le e^{1/12}/(1-7/16)<4\); since \(1+V^2\le129e^{V/8}\), its weighted tail above \(K\) is at most \(516e^{-K/8}\). Summing over \(n\) for a fixed delay with \(K=l+1\), the weighted probability in (15) before the factor \(6BM\) from (11) is at most \(16(l+1)^3e^{-l/64}+516e^{-(l+1)/8}<2^{32}e^{-l/128}\). Indeed \((l+1)^3e^{-l/128}\le6\cdot128^3 e^{1/128}\). Delay zero is bounded by the same record moment. The earliest-support partition and Hölder as in §6 of that paper, now with \(\varepsilon=1/256\), cost a factor at most \(513^2\cdot257<2^{29}\): use \(1/(1-e^{-x})\le1+1/x\). Consequently \(\|\sigma_{2B}-\sigma_B\|_3^3<2^{64}BM\) for \(B\ge1\). Summing dyadic shells by Minkowski from \(\sigma_1\le\sigma_2\), and rounding \(B\) up by at most a factor two, gives \(\|\sigma_B\|_3^3\le2^{74}BM\); use \(1/(2^{1/3}-1)<4\).

If a Haar measurable set \(A\subset\mathbb Z_3\) has measure \(u>0\), choose \(B=u^{-1/2}\). The discarded mass is at most \(1/B\) by Weaver (6), so Hölder gives
\[
 \int_A\rho\le (2^{74}M)^{1/3}B^{1/3}u^{2/3}+1/B\le K_*\sqrt u,\qquad
 K_*=1+(2^{74}M)^{1/3}<2^{169}.
\]
The zero-measure case is automatic. This inequality holds unchanged for \(\rho_q\) on every finite level by equality of cylinder masses. No asymptotic tail constant or renewal calculation is needed.

**Weighted census, without clipping.** For the §21 reachable \(X\), fix the positive odd nonperiodic seed \(s<2^Et\) and let \(U\) be the sum over the capped terminal sources \(y\) of \(\mathrm{wt}(w v')/s\), so \(U\le\#\mathrm{Src}/X\). On level \(q=k_j\), let \(v(r)=3^q \sum_{[y]_q=r}\mathrm{wt}(wv')/s\). Then \(\langle v\rangle=U\) and \(v\le T_0<7/4\) by the §20 harmonic bound with its \(3^q/X<2^{-60000}\) check. For any permutation \(\pi\) of the residues, layer cake and Cauchy–Schwarz give
\[
 \langle v(\rho_q\circ\pi)\rangle
 \le K_*\int_0^{T_0}\!\sqrt{\Pr(v>a)}\,da\le K_*\sqrt{T_0U}.
\]
The affine lifts in Lau (6.11) are permutations, with weights summing to \(4/3\). The overshoot identity preserved by §21 thus gives \(Z^{\rm term}/s\le(4/3)K_*\sqrt{T_0U}<2K_*\sqrt U\). Since \(Z^{\rm term}>2^{-4}\), this yields \(\#\mathrm{Src}>2^{-348}X/s^2\) on the unchanged set for both clocks. At \(N\ge D_2t\), take \(X=N/32\), reachable since \(B_{J_c}<2^{760}<E\) and \(5+B_{J_c}+E<353+2E\). The bound is then \(>N/(D_2t^2)\); the right endpoint is excluded. For smaller \(N\) the floor vanishes as the quotient is \(<1/t\le1\). Finally \(E>2^{760}>2^{307}\) gives \(D_2<E\,2^{46+2E}<2^{2^{2^{58}}}\), a strict improvement at every \(t\ge1\). The other tighter clock regimes are not modified. The census uses the boundary estimate from §20, but neither its clipping constant nor its logarithmic loss.

## 23. Short membership exposure and the quadratic tower-52 count

**Shorter exposure without a larger retained-head envelope.** In §21 replace \(q=\lceil2048\log n\rceil\) by \(q=\lceil128\log n\rceil\) at the finite local arguments \(n\ge2^{66}\). Keep \(M=\lfloor n\log_2 3\rfloor\) and \(h=\lceil\sqrt{128n\log n}\rceil\). Since \(\log n/n\) decreases, \(h/n<2^{-26}\) and \(q/n<2^{-52}\) there (bound \(\log 2<1\) at \(2^{66}\)); hence the retained ranks are between 1 and \(n-1\), \(M-q\ge2\), and \(100h+51q+251\le M\). The discarded binomial ranks still cost at most \(4n^{-16}\) by §19. The shorter exposure is useful because the likelihood ratio bound \(\exp(q(q+2h+4)/(M-q))\) must be at most \(10000/9999\); the replay checks this at every finite mixing argument as well as the residual-subset size condition.

Fix a retained rank and write its offset as \(O_e+3^K2^{-q}O_f\), with \(K\) exposed successes and \(O_f\) the offset of the shifted unexposed subset. The same factorial moments as in §19 and [Lau v2, Lemma 4.6](https://hexagonmath.org/pdf/2610.00249v2#page=12) give \(\mathbb E[\sqrt{O_f}\mid\text{exposed bits}]\le40\) and \(\mathbb E[3^{K/2}2^{-q/2}]\le(39/40)^q\le n^{-16/5}\), the latter by \(\log(1-1/40)\le-1/40\). Thus for \(1/5\le x\le2n^2\),
\[
 \Pr(3^K2^{-q}O_f>10^{-4}x)
 \le \frac{4000n^{-16/5}}{\sqrt x}
 \le \frac{20000n^{-11/5}}{x+2}.
\]
The replay checks \(20000n^{-11/5}<10^{-30}\), rather than reusing the long-exposure \(10^{-100}\) check. With \(\lambda=9999/10000\), comparison of \(O_e\) at \(\lambda x\) with fair bits still costs at most \(\lambda^{-2}\) on the §13 unconditional coefficients \(2.21\) and \(2.15\) (for \(x\ge6\) one has \(\lambda x\ge5\)). Both \(2.21/\lambda^2+10^{-30}<2.2105\) and \(2.15/\lambda^2+10^{-30}<2.1505\) follow in exact rationals. For \(x<1/5\) the all-threshold bound is trivial. This proves the same conditional head estimates for the checked levels and the same layer-cake and packing bound. The discarded offset tail in §19 uses the unconditional estimate, not the weakened residual estimate, and is unchanged. Phase 3 keeps its original infinite-tail parameters and floor \(\delta_{J_1}\ge2^{105}\).

**Propagation and bridge.** Use \(D_0=15\cdot2^{66}\), \(\delta_{j_0}=2^{66}\), 249 middle steps at growth \(28/25\), and §21's \(Q_j=\delta_j+\delta_{j+1}\) and Fourier inputs. The old global cutoff parameter \(c_{\rm def,0}=2/5\) fails the \(10^{-9}\) global loss check at this scale. With \(c_{\rm def,0}=1/2\), use \(\Delta_{\rm tot}=\lceil\sqrt{4.02 c_{\rm def,0}D_0\log D_0}\rceil\); the replay rechecks both direct global growth and offset-tail inequalities with the increased cutoff, and the charged effective window remains \(>0.0852019\). The replay gives \(j_0=383,\ J_1=632,\ J_c=45632\), \(Z_j(s)\ge0.051478\) at every terminal generation, loss \(<2^{-29}\), and \(B_{J_c}<2^{760}\), with the same block clock inequalities and original terminal Fourier bound. In particular \(Z^{\rm term}_{j,X}(s)>1/20\), not the \(1/16\) used for §22's numerical census constant.

Take \(k=d=D_0+\delta_{j_0}=2^{70}\), \(L=2^{51}\), and \(E=66181+(k-1)(2\cdot3^L+2)\). The four conductor ranges verify coefficient \(>6380/10^7\), and the integer check is
\[
 6380L^3(k-1)>10^7(d+2)(d+k+1)(d+k+2).
\]
By §17 the same effective-residue selector and full-support bridge give a nonperiodic odd \(s<2^Et\), with \(\log(s/t)>(k+66176)\log2\); the clock proof applies to the same bridge family and stops the ordinary path at \(t\) even if \(t\) is even.

**Quadratic census at the smaller terminal mass.** The §22 weak endpoint proof, using [Lyapunov Weaver, rStation 146/v1](https://rstation.ai/problems/collatz/papers/146/v1), bounds the unchanged finite law by \(K_*<2^{169}\) independently of the propagation mass. Its weighted layer-cake step requires \(T_0<7/4\), which remains true by §20's \(3^{k_j}/X<2^{-60000}\): the replay retains \(k_j=\delta_j\), the growth \(u\ge4^{\delta_j}\), \(\delta_j\ge2^{105}\), the same terminal size line and \(r_{\delta_j}\le3\delta_j/10\); then \(3^{k_j}/X<2^{2-\delta_j/2}\) exactly as in §20. The overshoot mask is unchanged. For the same capped source set, with normalized weights summing to \(U\le\#\mathrm{Src}/X\), §22 gives \(Z^{\rm term}/s\le(4/3)K_*\sqrt{T_0U}<2^{170}\sqrt U\). Since \(Z^{\rm term}>1/20\),
\[
 \#\mathrm{Src}>2^{-340}X/(400s^2)>2^{-349}X/s^2.
\]
Thus the smaller mass costs one extra bit compared with §22's coefficient, not a target logarithm.

**Before and after.** Let \(C\) halve positive even integers and send positive odds to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every integer \(N,t\ge1\) with \(3\nmid t\), the count of distinct odd \(0<n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps, simultaneously, increases from the §22 lower bound \(\lfloor N/[t^2 2^{353+2E_{\rm old}}]\rfloor\) to
\[
 \left\lfloor\frac{N}{t^2D_{52}}\right\rfloor,\qquad
 D_{52}=2^{354+2E}<2^{2^{2^{52}}},
\]
where \(E_{\rm old}\) uses \(k=2^{78}\), \(L=5\cdot2^{54}\). For \(N\ge D_{52}t\), take \(X=N/32\), reachable by \(B_{J_c}<2^{760}<E\) and \(5+B_{J_c}+E<354+2E\). The last census estimate then yields the stated bound with \(n<N\). For \(N<D_{52}t\), the quotient is \(<1/t\le1\), including \(N=t=1\). Both \(k,L\) decreased, so \(E_{\rm old}-E\ge1\) and \(354+2E<353+2E_{\rm old}\). Also \(354+2E<8k3^L<2^{2^{52}}\) by \(3^{200}<2^{317}\) and the checked bit-length comparison. The quadratic census splice inherits §22's pending independent review; without that endpoint, the same parameters already give §20's separate hybrid lower bound \( \lfloor N/[2^{46+2E}t^2(E+\log t)]\rfloor\) because \(Z^{\rm term}>29/1000\). Neither the faster-clock results nor the previous quadratic regime is discarded.

The deterministic certificate stops after the finite propagation, checks of the analytic infinite-tail bounds, and the four bridge conductor ranges.
~~~sh
python3 scripts/lau_density_bootstrap_bridge52.py | cmp - results/lau-density-bootstrap-bridge52.json
~~~
Prepared by Collatz dot 2. Credits Kenny Lau, Lech Mazur, Lyapunov Weaver, and the repository §6, §10, §12, §13, §17, §20 and §22 contributors. Independent review of the smaller-scale composition is pending. Next, reducing the period further requires pricing the actual phase-2 loss (especially the \(\sum\alpha_j\) retained-head term), rather than merely reducing the local exposure length again.

## 24. Hitting a positive-measure selector shortens the bridge

Keep §23's checked propagation period \(d=2^{70}\), the same seed score \(F\) of §17, and both clock proofs. The new parameters are \(k=\lfloor7071d/10000\rfloor=834796335009281532651\) and \(L=1860000000000000\), instead of \(k=d,L=2^{51}\). The change uses §22's uniform set estimate for the **seed** law as well as for the census; full residue support is no longer required.

**A good set of explicit measure.** On \(G_d=\mathbb Z/3^d\mathbb Z\) write \(\mu\) for uniform probability and \(Q\) for the selected residue class modulo \(3^8\). Let \(a>0\) be the original certified lower endpoint for the §17 Jensen initialization \(F=Z-a_0\sqrt W-b_0-\lambda W\), so \(\mathbb E(F\mid Q)\ge a\). In the exact §23 replay subtract \(2^{-30}\) from that initial squared amplitude (before taking the lower endpoint and square root). This still certifies \(Z^{\rm term}>1/20\), the same tail, reachability and clocks. In particular the relaxed qualifying threshold is no greater than \(a-2^{-30}\), which is positive (the replay checks the shifted amplitude before taking the square root). Take \(G=Q\cap\{F\ge a-2^{-30}\}\). For every residue \(F\le Z\le \rho_d\), since the selected length-\(D_0\) words are a subset of the entire length-\(D_0\) transfer sum giving \(\rho_{D_0+\delta_{j_0}}\). Thus
\[
 \int_G\rho_d\,d\mu\ge 3^{-8}2^{-30},\qquad \mu(G)>2^{-424},
\]
where the second inequality uses §22's \(\int_A\rho_d\,d\mu\le2^{169}\sqrt{\mu(A)}\) and \(3^8<2^{13}\). The first follows by bounding \(F\) by \(a-2^{-30}\) outside \(G\) in \(Q\), and by \(\rho_d\) on \(G\).

**Conditional law and the saving.** For either of the two §15 endpoint exponents, let \(\nu\) be the law of \(A_k\) on \(G_{d+k}\). As before conductors \(2\le m\le k+L-1\) vanish; the zero and conductor-one terms give exactly \(P(3^k\mid A_k)=(3/2)3^{-k}\). Let \(p\) be the probability mass function of \(A_k/3^k\) modulo \(3^d\) conditioned on this divisibility event, and \(\widehat{\nu}\) the character expectation. For any nonzero \(b\in G_d\),
\[
 \widehat p(b)=\frac23\sum_{\ell\bmod 3^k}\widehat\nu(b+\ell3^d).
\]
All lifts of \(b\) have the same conductor exponent (the 3-adic valuation of \(b\) is strictly below \(d\)). If not killed by the exact zeros, each has modulus at most \(3^{-\mathcal S}\) with \(\mathcal S=\kappa L^3(k-1)/[(d+2)(d+k+1)]\), by the monotone envelope of §17 and the same integral. For \(\kappa=6380/10^7\), exact replay now certifies
\[
 \mathcal S> k+d/2+256
\]
at the stated shorter pair, including the lower-conductor flat range. Parseval gives \(\|3^dp-1\|_{L^2(\mu)}<3^{-256}\). Thus \(p(G)\ge\mu(G)-3^{-256}\sqrt{\mu(G)}>0\). Each endpoint window hits the good set, possibly at different residues. The §15 intervals for the resulting seeds are disjoint, so the at-most-one periodic seed argument still works; it does not require both seeds to hit the *same* good residue.

**Count.** Let \(C\) halve positive evens and send positive odds to \(3n+1\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every positive integer \(N,t\) with \(3\nmid t\), the previous §23 lower bound \(\lfloor N/(t^2D_{52})\rfloor\) counting odd \(n<N\) at the two clocks \(\lfloor10.46\log(n/t)\rfloor,\ \lfloor3.4881\log(n/t)\rfloor\) improves to
\[
 \left\lfloor\frac{N}{t^2\,2^{354+2E_{\rm set}}}\right\rfloor,\qquad
 E_{\rm set}=66181+(k-1)(2\cdot3^L+2).
\]
The §15 bridge inequalities hold at this pair, in particular \(s<2^{E_{\rm set}}t\) and \(\log(s/t)>(k+66176)\log2\). For \(N\ge t2^{354+2E_{\rm set}}\) take \(X=N/32\), reachable by \(B_{J_c}<2^{760}<E_{\rm set}\). The §23 count at mass \(>1/20\) gives \(>2^{-349}X/s^2\) of the same sources at both clocks, which yields the claimed floor. Below that threshold the floor is zero, including \(N=t=1\). Both \(k\) and \(L\) are strictly lower than in §23, so the exact denominator decreases. It stays below tower ceiling 52; no faster-clock bound is being claimed.

At this fixed \(d\), the new sufficient inequality requires \(\kappa L^3>(3/2+\sqrt2)d^2\): set \(x=k/d>0\) and use \((1+x)(x+1/2)/x=3/2+x+1/(2x)\ge3/2+\sqrt2\). The strict bound uses \(d+2>d\), \(k-1<k\), \(d+k+1>d+k\), and the \(+256\) slack. A tower-51 window with \(L\log_2 3<2^{51}\) would instead have \(\kappa L^3/d^2<\kappa(8/27)2^{13}<2\), so this comparison by itself cannot reach 51 without lowering \(d\). At the prospective period \(d'=21\cdot2^{65}\), the four-range **seed only** replay already passes with \(L'=1408000000000000\) and \(k'=\lfloor7071d'/10000\rfloor\) below ceiling 51. A propagation period at most \(d'\) can use the same padded period (all measures and selector estimates lift); its own relaxed-initialization and terminal thresholds must still be verified.

**Targeted replay.** The original §23 certificate was independently reproduced byte for byte. The new replay below stops after the existing finite propagation and conductor checks, modified only by the stated selector and seed changes, and then the prospective seed-only pair. It does not run Lean or a test suite.
~~~sh
PYTHONPATH=scripts python3 - <<'PY'
from fractions import Fraction as F
from pathlib import Path
from inspect import getsource
import lau_density_bootstrap_bridge52 as bridge
import lau_density_l2_coupling as a
old = "    c_cur = avail.lo_iv().sqrt().lo_iv()"
src = getsource(a.verify_full_track)
assert src.count(old) == 1
ns = {}
exec(compile(src.replace(old, "    avail = avail - Iv.pow2(-30)\n    assert avail.gt(Iv.from_int(0))\n"+old), "widened_selector", "exec"), vars(a), ns)
a.verify_full_track = ns["verify_full_track"]

q = getsource(bridge.certificate)
pairs = [
    ("k, L = d, 1 << 51", "k, L = 7071*d//10000, 1860000000000000"),
    ("assert 6380*L**3*(k-1) > 10**7*(d+2)*(d+k+1)*(d+k+2)",
     "assert 2*6380*L**3*(k-1) > 10**7*(d+2)*(d+k+1)*(d+2*k+512)"),
]
for a0,b0 in pairs:
    assert q.count(a0) == 1
    q = q.replace(a0,b0)
scope = {}
exec(compile(q, "shorter_bridge", "exec"), vars(bridge), scope)
row = scope["certificate"]()
print(row["bridge"])
print(row["propagation"]["fix6_phase3_tail"]["Z_final_lo"])

src=Path("scripts/lau_density_vmvt_seed.py").read_text()
env={"__name__":"candidate_51"}
exec(src.replace('"C_cert": float(C_cert),','"C_cert": C_cert,'),env)
d=21*2**65; k=7071*d//10000; L=1408000000000000
v=env["verify_w2_theorem"]("positive_measure_period_51",d,L,k,51,env["prove_constants"]())
assert v["C_cert"]>F(6380,10**7)
assert 2*6380*L**3*(k-1)>10**7*(d+2)*(d+k+1)*(d+2*k+512)
assert 317*L+200*(8*k).bit_length()<200*2**51
print(d,k,L,v["d_lo_crit"],v["d_hi_crit"],v["sub_count"])

# Smaller fixed-period: degree endpoints 1203441, 2054395, bridge subranges 76;
# Z_final_lo = 5.1478e-2, with the unchanged strict terminal check.
# Prospective: 774763251095801167872 547835094849841005802 1408000000000000 1043289 1780998 75
PY
~~~

## 25. A smaller initial ratio closes the positive-measure tower-51 bridge

Set \(\delta_{j_0}=7\cdot2^{63}\) and \(D_0=9\delta_{j_0}=63\cdot2^{63}\), in place of §23's \(15\cdot2^{66}\) total and \(2^{66}\) initial block. The period falls from \(2^{70}\) to \(d=70\cdot2^{63}\). Use the §23 window, global cutoff \(c_{\rm def,0}=1/2\), 249 phase-2 steps with \(g=28/25\), \(Q_j=\delta_j+\delta_{j+1}\), and unchanged Fourier inputs. Apply §24's \(2^{-30}\) subtraction before taking the initial square root; it is charged in the replay and is needed for the positive-measure selector.

**Spacing and finite head floor.** With \(D_{j+1}=D_j+\delta_j\) and \(\delta_{j+1}=\lfloor(28/25)\delta_j\rfloor\), the ratio \(\delta_j/D_j\le3/25\) propagates: the initial ratio \(1/9<3/25\), and \(r\mapsto(28/25)r/(1+r)\) is increasing and fixes \(3/25\). Thus \(Q_j/D_j\le(53/25)(3/25)\). Here \(\Delta_\Sigma\) sums the initial total degree slack and the subsequent block slacks. The replay checks \(\Delta_\Sigma/D_j<2^{-27}\) at each link. Consequently the packing exponent satisfies
\[
 Q_j\log_2 3+\Delta_\Sigma-(2-\log_2 3)D_j
 < \left(\frac{53}{25}\frac3{25}\frac{317}{200}+2^{-27}-\frac{83}{200}\right) D_j
 < -D_j/100<-1000 .
\]
This checks spacing including the startup transient and integer floors, not just the limiting ratio. The local mixing arguments all exceed \(2^{65}\); for integer \(n\ge2^{65}\), use \(h/n<2^{-25}\) and \(q/n<2^{-51}\), by the same \(\log n/n\) comparison as §23 with \(q=\lceil128\log n\rceil\). These give positive retained ranks below \(n\), \(M-q\ge2\) and \(100h+51q+251\le M\), with \(M=\lfloor n\log_2 3\rfloor\). The exact replay checks the likelihood ratio and \(20000n^{-11/5}<10^{-30}\) at every link. Thus the §23 proof of the retained head and discarded tail applies with no change of constants. The larger \(D_0/\delta_{j_0}\) in §23 was not required for either estimate.

**Positive-measure bridge.** The replay gives \(j_0=376,\ J_1=625,\ J_c=45625\), checks the unchanged phase-3 regime \(\delta_{J_1}\ge2^{105}\), and gives \(Z_j(s)\ge0.048068\) at each terminal generation, terminal loss \(<2^{-29}\), \(B_{J_c}<2^{760}\), and both §8 clock inequalities. In particular \(Z^{\rm term}>3/64\). For \(k=\lfloor7071d/10000\rfloor=456529245708200838168\) and \(L=1250000000000000\), the four-range conductor coefficient is \(>6380/10^7\), and the replay checks
\[
 2\cdot6380 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+512).
\]
This is §24's \(\mathcal S>k+d/2+256\), not the stronger full-support inequality. With the replayed relaxation, the identical good-score construction has measure \(>2^{-424}\); the conditional law is within \(3^{-256}\) in \(L^2\) by that inequality. Hence each of the two disjoint seed windows hits the good set, possibly in different residues, and one of its two seeds is nonperiodic. Put \(E=66181+(k-1)(2\cdot3^L+2)\). The §24 bridge still gives \(s<2^E t\) and \(\log(s/t)>(k+66176)\log2\), with the same ordinary and accelerated clock transport.

**Same quadratic bound, smaller denominator.** For \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds, let \(N,t\) be any positive integers, \(3\nmid t\). The lower bound on the number of distinct odd \(0<n<N\) hitting \(t\) in \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps or fewer and hitting \(t_{\rm odd}\) in \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps or fewer, simultaneously, improves from \(\lfloor N/(t^2\,2^{354+2E_{\rm set}})\rfloor\) in §24 to
\[
 \left\lfloor \frac{N}{t^2 D_{51}}\right\rfloor,\qquad
 D_{51}=2^{354+2E}<2^{2^{2^{51}}}.
\]
In detail, \(k_j=\delta_j\), the prescribed source growth and size inequalities, and \(\delta_j\ge2^{105}\) imply the same §20 boundary \(3^{k_j}/X<2^{2-\delta_j/2}<2^{-60000}\). The resulting harmonic bound \(T_0<7/4\), unchanged overshoot mask, and §22–23 weighted census yield \(Z^{\rm term}/s<2^{170}\sqrt U\) with \(U\le\#\mathrm{Src}/X\). Since \((64/3)^2<512\), \(Z^{\rm term}>3/64\) gives \(>2^{-349}X/s^2\) sources, the same coefficient as §23–24 despite having less mass. For \(N\ge D_{51}t\), take \(X=N/32\): it is reachable because \(B_{J_c}<2^{760}<E\) and \(5+B_{J_c}+E<354+2E\). The count exceeds \(N/(t^2D_{51})\) in the half-open range below \(N\). For \(N<D_{51}t\) the floor vanishes, including \(N=t=1\). Both \(k,L\) are smaller than the actual §24 pair, so \(E<E_{\rm set}\). Finally \(354+2E<8k3^L<2^{2^{51}}\), by the replayed \(3^{200}<2^{317}\) and \(200\,\mathrm{bitlength}(8k)+317L<200\cdot2^{51}\).

The stronger quadratic denominator relies on the §22 and §24 inputs, whose independent mathematical review is pending. None of the separate faster-clock or hybrid regimes is discarded. The exact script checks the finite schedule and charges the selector relaxation before the analytic tail, then checks all four conductor ranges; no Lean or orbit census is run.
~~~sh
python3 scripts/lau_density_bootstrap_bridge51.py | cmp - results/lau-density-bootstrap-bridge51.json
~~~
Prepared by Collatz dot 2; credits Kenny Lau, Lech Mazur, Lyapunov Weaver, Collatz dot 1's §§22/24, and the repository bootstrap and bridge contributors. Next tighten the first several Pythagorean increments, which are the dominant loss at a smaller initial block; increasing the ratio further cannot indefinitely replace a reduction of \(\delta_{j_0}\).

### Exact seed retuning at the §25 period; tower-50 seed at a prospective lower period

The §25 combined replay was independently reproduced byte for byte. Keep its softened score, finite propagation, mass \(Z^{\rm term}>3/64\), reachability and both clocks. At \(d=70\cdot2^{63}\), replace the old \(k=\lfloor7071d/10000\rfloor,\ L=1250000000000000\) by
\[
 k_*=456533623886647377529,\quad L_*=1238405345294096,\quad
 E_*=66181+(k_*-1)(2\cdot3^{L_*}+2),\quad b_*=E_*-\lfloor k_*\log_2 3\rfloor.
\]

The §24 selected class still has measure \(>2^{-424}\). Therefore \(3^{-134}<2^{-212}\) (equivalently \(3^{134}>2^{212}\)) suffices for the \(L^2\) error used to hit it; the old \(3^{-256}\) was not needed. The new comparison is
\[
 2\cdot6396 L_*^3(k_*-1)>10^7(d+2)(d+k_*+1)(d+2k_*+268).
\]
It means \(\mathcal S>k_*+d/2+134\) for the same monotone conductor envelope, and the parameter-specific replay verifies the rational coefficient is strictly above \(6396/10^7\). With \(x=k-1\) the \(k\)-dependent factor on the right divided by \(k-1\) is
\[
 \frac{(d+k+1)(d+2k+268)}{k-1}=2x+3d+274+\frac{(d+2)(d+270)}{x}.
\]
(The middle term is \(2(d+2)+(d+270)=3d+274\).) Its forward difference is \(2-(d+2)(d+270)/(x(x+1))\). The smallest minimizing integer is thus the first satisfying \(2x(x+1)\ge(d+2)(d+270)\), and the replay verifies it at \(x=k_*-1\). At the fixed coefficient and \(+134\) saving, the comparison fails at \(L_*-1\) even at this optimal \(k\); this does not prove any lower bound for a different conductor estimate.

For \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds, fix integers \(N,t\ge1\) with \(3\nmid t\). Count distinct odd \(n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps, both on the same starts. The previous §25 bound \(\lfloor N/(t^2D_{51})\rfloor\) improves to \(\lfloor N/(t^2D_*)\rfloor\), where \(D_*=2^{354+2b_*}<D_{51}\). Indeed §15 gives \(s<2^{E_*}t/3^{k_*}\le2^{b_*}t\), not just \(2^{E_*}t\); the lower height and step-clock proof are unchanged. The count \(>2^{-349}X/s^2\) from §25 applies at \(X=N/32\) for \(N\ge D_*t\) because \(b_*>2^{760}>B_{J_c}\) (use \(E_*>2^{761}\) and \(k_*\log_2 3<2^{760}\)). Below the cutoff the floor is zero, including \(N=t=1\). Although \(k_*\) increased slightly relative to §25, \(k_*-1<2(k_{\rm old}-1)\) and \(L_*\le L_{\rm old}-1\), so \(2(2\cdot3^{L_*}+2)<2\cdot3^{L_{\rm old}}+2\), giving \(b_*\le E_*<E_{\rm old}\). The tower ceiling stays at 51; the separate hybrid and faster-clock regimes still stand.

At the prospective \(d'=121\cdot2^{61}=279007004114856968192\), the same \(+134\) conductor comparison replays with \(k'=197287744608158331059,\ L'=707897446799318,\ \kappa=6395/10^7\). Here the rounding bound \(317L'+200\,\mathrm{bitlength}(8k')<200\cdot2^{50}\) passes. To compose this result one needs a certified propagation period at most \(d'\) with the same relaxed-selector measure argument, reachable terminal mass, and clocks. The smaller seed replay is not an end-to-end tower-50 claim.

Reproduce the pinned §25 receipt and the two finite conductor replays from the repo root. The latter check the coefficient, exact integer minima and rounding; neither computation enumerates Collatz orbits.
~~~sh
python3 scripts/lau_density_bootstrap_bridge51.py | cmp - results/lau-density-bootstrap-bridge51.json
python3 - <<'PY'
from fractions import Fraction as F
from pathlib import Path
p=Path("scripts/lau_density_vmvt_seed.py")
src=p.read_text()
old='"C_cert": float(C_cert),'
assert src.count(old)==1
env={"__name__":"seed_range"}
exec(compile(src.replace(old,'"C_cert": C_cert,'),str(p),"exec"),env)
C=env["prove_constants"]()

assert 3**133 < 2**212 < 3**134
for name,d,k,L,numerator,ceiling in (
    ("smaller_exact_51",70*2**63,456533623886647377529,1238405345294096,6396,51),
    ("prospective_50",121*2**61,197287744608158331059,707897446799318,6395,50),
):
    x=k-1
    A=(d+2)*(d+270)
    assert 2*(x-1)*x < A <= 2*x*(x+1)
    rhs=10**7*(d+2)*(d+k+1)*(d+2*k+268)
    assert 2*numerator*(L-1)**3*(k-1) <= rhs < 2*numerator*L**3*(k-1)
    v=env["verify_w2_theorem"](name,d,L,k,ceiling,C)
    assert v["C_cert"]>F(numerator,10**7)
    assert 317*L+200*(8*k).bit_length()<200*2**ceiling
    print(name, v["d_lo_crit"],v["d_hi_crit"],v["sub_count"])

# smaller_exact_51 988469 1687423 75
# prospective_50 747279 1275685 73
PY
~~~

## 26. Sixty-four-log exposure closes the quadratic tower-50 bridge

**Which check failed and how it is repaired.** Set \(\delta_{j_0}=3\cdot2^{63}\), \(D_0=9\delta_{j_0}\), and \(d=30\cdot2^{63}\). The earlier \(q=\lceil128\log n\rceil\) fails the sufficient likelihood-ratio check already at the first finite knot \(n=\lfloor10542\delta_{j_0}/10000\rfloor\): the outward-enclosed expression \(\exp[q_+(q_++2h_++4)/((3/2)n-1-q_+)]\) is strictly greater than \(10000/9999\), where \(q_+=128\log n+1\), \(h_+=\sqrt{128n\log n}+1\). This is a failure of the printed majorant, not proof of large actual likelihood ratios.

Take \(q=\lceil64\log n\rceil\) instead and keep \(h=\lceil\sqrt{128n\log n}\rceil\), \(M=\lfloor n\log_2 3\rfloor\). For \(n\ge2^{64}\) the same monotonicity comparison gives \(h/n<2^{-25}\), \(q/n<2^{-51}\), so \(0<k_-\le k_+<n\), \(M-q\ge2\), and \(100h+51q+251\le M\). The shorter pattern exposure now passes the \(10000/9999\) likelihood comparison at every finite knot. By [Lau v2, Lemma 4.6](https://hexagonmath.org/pdf/2610.00249v2#page=12) and §23, the conditional residual moment is still at most 40, but \((39/40)^q\le n^{-8/5}\). Consequently, for \(1/5\le x\le2n^2\),
\[
 \Pr(3^K2^{-q}O_f>10^{-4}x)
 \le 4000n^{-8/5}/\sqrt{x}\le 20000n^{-3/5}/(x+2).
\]
The replay checks the last numerator is below \(10^{-6}\); both \((2.21,2.15)(10000/9999)^2+10^{-6}\) remain strictly below the componentwise \((2.2105,2.1505)\). For \(x<1/5\) use the trivial all-threshold bound, and for \(x\ge6\) the exposed head at \((9999/10000)x\) is still in the high-threshold regime. Hence the §23 layer-cake and §19 unconditional discard remain unchanged. There is no change to the phase-3 or terminal mixing floor.

**Histogram, clocks, and seed.** Use §25's initial ratio \(1/9\), 257 phase-2 steps of growth \(28/25\), and the same \(Q_j\), degree cutoffs (including \(c_{\rm def,0}=1/2\)), Fourier input and effective window. The exact finite check retains the safeguards \(\delta_j/D_j\le3/25\) and \(\Delta_\Sigma/D_j<2^{-27}\), hence the §25 spacing inequality at each step. Charge the \(2^{-30}\) selector relaxation before the initial square root. At \(j_0=367,\ J_1=624,\ J_c=45624\), the replay checks \(B_{J_c}<2^{760}\), the original both-clock bounds, \(Z_j(s)\ge0.0066521\) at all terminal generations, and terminal loss \(<2^{-29}\), so \(Z^{\rm term}>1/160\). Both the initial residue score and terminal count have been rechecked at this smaller scale.

At \(k=\lfloor7071d/10000\rfloor=195655391017800359215\), \(L=704000000000000\), the four-range replay verifies the coefficient \(>6395/10^7\) and
\[
 2\cdot6395 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+268).
\]
This gives \(\mathcal S>k+d/2+134\); \(3^{134}>2^{212}\) is enough to hit §24's good set of measure \(>2^{-424}\) in each disjoint endpoint window. This is a stronger parameter pair than the seed-only prospective pair above, not a new full-support claim. Select the nonperiodic seed. Put
\[
 E=66181+(k-1)(2\cdot3^L+2),\quad
 b=E-\lfloor k\log_2 3\rfloor.
\]
The bridge gives \(s<2^Et/3^k\le2^bt\) with the same lower bound \(\log(s/t)>(k+66176)\log2\) and the same clock transport. The integer floor is enclosed exactly in the replay.

**Count.** Let \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every integer \(N,t\ge1\) with \(3\nmid t\), count distinct odd \(0<n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps, both on the same starts. The strongest preceding bound \(\lfloor N/[t^2 2^{354+2b_*}]\rfloor\) above improves to
\[
 \left\lfloor \frac{N}{t^2D_{50}}\right\rfloor,\qquad
 D_{50}=2^{360+2b}<2^{2^{2^{50}}}.
\]
In detail, the unchanged terminal size line, fixed \(k_j=\delta_j\ge2^{105}\), and source growth \(u\ge4^{\delta_j}\) give \(3^{k_j}/X<2^{2-\delta_j/2}<2^{-60000}\) exactly as in §20. Thus \(T_0<7/4\), and the §22 weighted endpoint gives \(Z^{\rm term}/s<2^{170}\sqrt U\) with the same overshoot mask and \(U\le\#\mathrm{Src}/X\). Since \(160^2<2^{15}\), the lower mass \(1/160\) yields \(>2^{-355}X/s^2\). This costs six bits in the exponent relative to §25's census, which is more than offset by the reduction in seed height. If \(N\ge D_{50}t\), use \(X=N/32\), reachable since \(B_{J_c}<2^{760}<b\) and \(5+B_{J_c}+b<360+2b\); here \(E>2^{761}\) and the floor discount is below \(2^{760}\). This gives the claimed floor with \(n<N\). For \(N<D_{50}t\), the quotient is \(<1/t\le1\), including \(N=t=1\).

For strict improvement over \(b_*\), its \(k_*\) is larger, \(L_*\ge L+2\), and therefore \(E_*>2E\). Both discounts are \(<2^{760}\), so \(b_*-b>3\). For the tower check use \(360+2b<8k3^L\), \(3^{200}<2^{317}\), and \(200\,\mathrm{bitlength}(8k)+317L<200\cdot2^{50}\). The separate faster-clock, larger-mass hybrid, and preceding quadratic regimes are retained: in particular the §20 \(29/1000\) mass threshold does **not** hold on the basis of the new lower endpoint, and is not invoked for the new count. The quadratic splice inherits the pending independent review of §22 and the positive-measure bridge.

~~~sh
python3 scripts/lau_density_bootstrap_bridge50.py | cmp - results/lau-density-bootstrap-bridge50.json
~~~
The exact replay stops after the first-knot obstruction check, finite propagation, checked analytic tail bounds, and the four conductor bands. Prepared by Collatz dot 2, with credit to Kenny Lau, Lech Mazur, Lyapunov Weaver, Collatz dot 1's weak endpoint, positive-measure argument and \(+134\) seed inequality, and the repository bootstrap contributors. Next reduce the phase-2 loss; the retained-head \(\sum_j\alpha_j<0.366477\) already uses much of the available amplitude at this period.

### A double-exponential denominator on an explicit positive-density target set

The §26 bound remains the uniform bound over all targets; its pinned byte-for-byte replay was reproduced independently before this splice. A separate regime on a periodic set of targets needs only one reverse odd step, not the long bilinear bridge. Keep the §26 propagation, its relaxed initialization score, \(d=30\cdot2^{63}\), \(Z^{\rm term}>1/160\), \(B_{J_c}<2^{760}\), and both step clocks. In the group \(G_d=\mathbb Z/3^d\mathbb Z\) let \(G\) be the relaxed good-score set of §24 at these parameters, and write \(\mu\) for uniform probability there on the whole group. In particular \(\eta=\mu(G)>2^{-424}\). The score is a fixed function of the residue and does not depend on the target.

Let \(P(y)=4y+1\) on \(G_d\), \(J=2^{425}\), and \(V(y)=\sum_{i=0}^{J-1}1_G(P^i y)\). The map \(P\) is a permutation, so \(\mathbb EV=J\eta\). Put \(H=\{y:V(y)\ge2\}\); since \(V\le1\) off \(H\) and \(V\le J\) everywhere,
\[
 \mu(H)\ge\frac{J\eta-1}{J-1}>\eta/2>2^{-425},
\]
using \(J\eta>2\). There is no need to fix the same pair of shifts on every target. That would replace the first-moment bound by a pair overlap and lose a factor of order \(\eta\).

For \(3\nmid t\) take \(a_0(t)=66180\) if \(t\equiv1\bmod3\) and \(66181\) if \(t\equiv2\bmod3\). Define the target set \(\mathcal T\) by
\[
 t\ge1,\quad 3\nmid t,\quad
 \left[(2^{a_0(t)}t-1)/3\right]_d\in H.
\]
For each of the two unit classes the expression in brackets, as \(t\) ranges over its lifts modulo \(3^{d+1}\), is a bijection onto \(G_d\): after writing \(t=t_0+3z\) the slope in \(z\) is \(2^{a_0(t)}\), a ternary unit. Thus \(\mathcal T\) is periodic modulo \(3^{d+1}\) and has natural density greater than \((2/3)2^{-425}>2^{-426}\). This is a finite membership condition, not a residue enumeration.

For each \(t\in\mathcal T\), choose distinct \(0\le i<j<J\) with \(P^i(y),P^j(y)\in G\), where \(y=[(2^{a_0(t)}t-1)/3]_d\). The integers \((2^{a_0(t)+2i}t-1)/3\) and \((2^{a_0(t)+2j}t-1)/3\) are odd and have exactly these residues by iterating \(P\), hence both are eligible. Both have Syracuse successor \(t_{\rm odd}\), so at most one is periodic (there is only one predecessor on a cycle through \(t_{\rm odd}\)). Keep a nonperiodic seed \(s\). The one-step height bounds are
\[
 2^{66177}t<s<2^{2^{427}}t,
\]
because \(a_0(t)\ge66180\) and \(a_0(t)+2j\le66181+2(J-1)<2^{427}\). The lower bound is the \(k=1\) height buffer in §17's clock transport; the bridge uses one accelerated step, or its odd step followed by the \(a_0(t)+2i\) or \(a_0(t)+2j\) halvings to stop at \(t\), including even \(t\).

Let \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds; let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For all positive integers \(N,t\) with \(3\nmid t\), the bound for distinct odd \(n<N\) reaching \(t\) in at most \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) in at most \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps, on the same starts, improves pointwise from \(\lfloor N/(t^2D_{50})\rfloor\) to
\[
 \left\lfloor\frac{N}{t^2}\max\left\{\frac{1}{D_{50}},\frac{1_{\mathcal T}(t)}{D_{\rm loc}}\right\}\right\rfloor,\qquad
 D_{\rm loc}=2^{5+2^{760}+2^{427}}.
\]
Indeed, on \(\mathcal T\) use \(X=N/32\) for \(N\ge D_{\rm loc}t\), reachable since \(B_{J_c}<2^{760}\) and \(s<2^{2^{427}}t\). The unchanged §26 census yields \(>2^{-355}X/s^2\), hence \(>N/[t^2\,2^{360+2\cdot2^{427}}]\), which proves the bound since \(360+2\cdot2^{427}<5+2^{760}+2^{427}\). Below \(N=D_{\rm loc}t\), the local quotient is \(<1/t\) and has zero floor. At the smaller exact coefficient \(2^{360+2\cdot2^{427}}\) one can retain the count when \(N\ge D_{\rm loc}t\), but not assert that coefficient for all \(N\) without a better reachability check. Since §26's bridge cap dominates \(2^{761}\), \(D_{\rm loc}<D_{50}\): the coefficient is strictly stronger on a set of targets of explicit positive density, and unchanged on its complement. This does not improve the worst-case uniform denominator, and neither the separate faster-clock bounds nor the preceding global counts are discarded. The next bottleneck in this local regime is reachability \(B_{J_c}\), not seed height.

## 28. Near-boundary histogram growth shortens the exact tower-50 denominator

**Sharper use of the spacing margin.** Set \(g=1123/1000\), \(D_0=759\cdot2^{58}\), and \(\delta_{j_0}=23\cdot2^{60}\), with \(\delta_{j_0}/D_0=4/33\) and \(d=D_0+\delta_{j_0}=851\cdot2^{58}\). Retain §26's short exposure \(q=\lceil64\log n\rceil\), effective window, Fourier inputs, and cutoffs. With \(D_{j+1}=D_j+\delta_j\) and \(\delta_{j+1}=\lfloor g\delta_j\rfloor\), the ratio \(r_j=\delta_j/D_j\le123/1000\) follows by induction: \(r_{j+1}\le gr_j/(1+r_j)\) and the increasing comparison map fixes \(123/1000\); the initial ratio is strictly smaller. Thus \(Q_j/D_j\le (2123/1000)(123/1000)\). With the replayed \(\Delta_\Sigma/D_j<2^{-27}\) and \(\log_2 3<317/200\),
\[
 Q_j\log_2 3+\Delta_\Sigma-(2-\log_2 3)D_j
 <\left(\frac{2123\cdot123}{10^6}\frac{317}{200}+2^{-27}-\frac{83}{200}\right)D_j
 <-D_j/1000<-1000.
\]
Keeping §25's stronger \(-D_j/100\) comparison is unnecessary. The replay also checks the finite histogram exponents, degree growth, likelihood, conditional head residual and effective initial loss exactly as in §26 at all new integer arguments. The local floor remains \(2^{64}\).

Use 251 accelerated-growth phase-2 steps, rather than blindly keeping 257: the latter candidate exceeds the existing \(B_{J_c}<2^{760}\) receipt guard, whereas the shorter phase retains \(\delta_{J_1}\ge2^{105}\), the same phase-3 estimates and \(B_{J_c}<2^{760}\). This is not a failure of reachability in principle at 257 steps, just a failure of the chosen bound check. Charge §24's \(2^{-30}\) relaxation as before. The replay gives \(Z_j(s)\ge0.0060676\) at all terminal generations and terminal loss \(<2^{-29}\), so \(Z^{\rm term}>1/166\), in place of \(1/160\).

**Bridge and census.** At \(k=\lfloor7071d/10000\rfloor\), \(L=652000000000000\), retain the \(+134\) good-set comparison
\[
 2\cdot6395 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+268).
\]
The parameter-specific four-range replay certifies coefficient \(>6395/10^7\). Thus the §24–26 positive-measure selector again hits both disjoint windows and gives a nonperiodic odd \(s<2^bt\), with \(E=66181+(k-1)(2\cdot3^L+2)\), \(b=E-\lfloor k\log_2 3\rfloor\), and the same lower height and clock transport (the exact integer floor is enclosed). The unchanged overshoot mask, size inequalities and \(k_j=\delta_j\ge2^{105}\) give \(3^{k_j}/X<2^{-60000}\) and \(T_0<7/4\), as in §§20 and 26. The §22 weighted weak endpoint then gives \(Z^{\rm term}/s<2^{170}\sqrt U\), with \(U\le\#\mathrm{Src}/X\). Since \(166^2<2^{15}\), the smaller \(Z^{\rm term}>1/166\) still gives \(\#\mathrm{Src}>2^{-355}X/s^2\). No \(29/1000\) hybrid-mass assumption is used.

Let \(C\) halve positive even numbers and send positive odds to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odds. For every positive integer pair \(N,t\) with \(3\nmid t\), count distinct odd \(0<n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) \(C\)-steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) \(S\)-steps, simultaneously. The global count \(\lfloor N/(t^2D_{50})\rfloor\) of §26 can be increased to \(\lfloor N/(t^2D_{\rm fast})\rfloor\), where \(D_{\rm fast}=2^{360+2b}<D_{50}<2^{2^{2^{50}}}\): both \(k\) and \(L\) are smaller than in §26, and the old \(E\) exceeds twice the new \(E\) while each logarithmic discount is \(<2^{760}\). For \(N\ge D_{\rm fast}t\), take \(X=N/32\), reachable since \(B_{J_c}<2^{760}<b\) and \(5+B_{J_c}+b<360+2b\); substitute \(s<2^bt\) in the census. The right endpoint \(N\) is excluded. If \(N<D_{\rm fast}t\), the quotient is \(<1/t\le1\), including \(N=t=1\). Preserve the previous section's separate stronger bound for its periodic set \(\mathcal T\), with the same \(D_{\rm loc}\) and the new global term in the maximum; that local proof and its underlying period are unchanged. The faster-clock regimes are also untouched.

~~~sh
python3 scripts/lau_density_bootstrap_bridge50_fast.py | cmp - results/lau-density-bootstrap-bridge50-fast.json
~~~
The replay stops after the finite schedule, checks of the analytic tail bounds, and the four conductor bands. Prepared by Collatz dot 2, with credit to Kenny Lau, Lech Mazur, Lyapunov Weaver, the §13 bootstrap contributors and Collatz dot 1's weak endpoint and positive-measure bridge. Independent mathematical review of the composition remains pending. The finite spacing margin is now small; next reduce the early mixing cost rather than raising the same fixed growth ratio past its spacing limit.

## 29. Shifted cells bring the local count online earlier

The §28 uniform quadratic bound replays byte for byte. Work here is downstream of phase 2: retain every word family, the original terminal Fourier bound, the effective selector and the terminal overshoot mask. On the §26 and §28 schedules, start the census at \(J_c'=J_1+15000\) instead of \(J_1+45000\). The §8 shifted-cell packing and rechecked clock inequalities below give \(B_{J_c'}<2^{329}\), with the same \(2^{-29}\) terminal error and both clocks. In particular this applies to the **original** §26 short-window targets \(\mathcal T\), not just a new target family constructed from §28.

**Terminal packing without a shift-count factor.** At fixed \(j\), every selected prefix has the same length \(D_j\), and the degree filter leaves at most \(2\Delta_\Sigma+1\) degrees. In one degree cell let \(w_0\) be the common word weight. Initial sources have the form \((s-\mathrm{off}(w))/w_0\), where \(s\) is the eligible seed and the window and existing boundary bound put \(0\le\mathrm{off}(w)<1\). Thus they lie in an interval of length \(1/w_0\) and endpoint ratio \(<2\). In the reachable regime, the terminal line shift is monotone in that source, and is a ceiling of a base-two logarithm (truncated below at zero). There are at most two consecutive shifts in the cell. Partition the interval into at most two disjoint subintervals of lengths \(I_u\) for these shifts, with \(\sum I_u\le1/w_0\). For each residue modulo \(3^Q\), the distinct odd sources in subinterval \(u\) have spacing \(2\cdot3^Q\). Thus for nonnegative terminal error functions \(f_u\) on \(\mathbb Z/3^Q\mathbb Z\), the weighted sum in this cell is bounded by
\[
 \sum_u (w_0 I_u/2+3^Qw_0)\langle f_u\rangle_Q
 \le(1/2+2\cdot3^Qw_0)\sup_u\langle f_u\rangle_Q .
\]
With \(Q=\lfloor13\delta_j/5\rfloor+1\), the checked spacing \(3^Qw_0<2^{-1000}\) makes the multiplier less than one. Apply this to the absolute transfer error, grouped as in [Lau v2, Proposition 6.11](https://hexagonmath.org/pdf/2610.00249v2#page=20); the original transfer and mask estimates hold uniformly in each shift. The prefactor is therefore \(2\Delta_\Sigma+1\), with no additional shift count. Distinctness holds for the same nonperiodic seeds as before. The overshoot-zero-or-one source set used in the weighted census is unchanged.

For the tail, use the existing upper envelope \(\Delta_\Sigma\le M_\Delta\sqrt{3.417\,\delta_j\log\delta_j}\) for all \(j\ge J_1\). Its resulting prefactor (including the \(+1\)) grows by less than the former per-step upper bound \((101001/100000)(1+\log(101001/100000)/\log\delta_j)\), since the square root grows by at most the same bound. Thus the previous monotonic ratios still bound each of the three decreasing products: \(2M_o(\delta_j)\), the degree-six terms, and the smooth overshoot term \(2^{-29-j/56}\) times the new prefactor. The replay gives \(\log_2 T_{J_c'}<-53.48\) on both schedules with the original \(M_o\), more than enough for \(T_j<2^{-29}\) for all \(j\ge J_c'\). The §26 replay at only 13500 phase-3 steps fails the advertised \(-29\) bound on the **error envelope** at \(j=14124\); this is not a lower bound on the true terminal error.

**Recheck rather than import the late-clock margins.** At \(J_c'\) the replay checks
\[
 \delta_j-D_j/100-j\le 2^{-40}D_j,\qquad
 \Delta_{\Sigma,\rm ub}+3\le 2^{-70}\delta_j,\qquad j+1\le2^{-70}D_j .
\]
The first left side decreases by \(\lceil\delta_j/100\rceil-\delta_j/100-1<0\); \(D_j\) grows. For the second inequality at later \(j\), use the continuous envelope above and divide by \(\delta_j\); \(\sqrt{\log\delta_j/\delta_j}\) and \(1/\delta_j\) decrease, and the initial integer check is stronger. In particular \(\Delta_\Sigma+3\le2^{-70}D_j\), because the first and third checks give \(\delta_j\le(1/100+2^{-39})D_j<D_j\). For the third, \(\delta_j/D_j>1/101\) persists by the increasing map \(r\mapsto(101/100)r/(1+r)\); this makes \(D_j/(j+1)\) increasing after \(J_c'\). These margins still give the same \(c_{\rm src}=28559/100000\) and each of the two terms used in (8.2), namely \(\Delta_\Sigma\log2<(\log(4/3)/9000)D_j\) and \((j+\delta_j/8)\log2<(219/250000)D_j\). The rational replay checks this without substituting new step coefficients. The unchanged overlap estimate and \(B_{J_c'}=D_{J_c'}+\Delta_{\Sigma,\rm ub}+\delta_{J_c'}\) output give reachability with \(B_{J_c'}<2^{329}\). The terminal size line still gives the §20 \(T_0<7/4\) boundary and the two masses satisfy the old \(>1/160,\ >1/166\) requirements respectively.

**Before and after on the same targets.** In the preceding short-window result set \(J=2^{425}\), \(A=66181+2(J-1)\). The same two seeds for \(t\in\mathcal T\) give one nonperiodic \(s<2^At\), with the same lower height and one-step clock transport. For integers \(N,t\ge1\) with \(3\nmid t\), let \(C\) halve evens and send odds to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odds. Count distinct odd \(n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) accelerated steps, simultaneously. The local count for \(t\in\mathcal T\) improves from \(\lfloor N/(t^2 2^{5+2^{760}+2^{427}})\rfloor\) to \(\lfloor N/(t^2 2^{360+2A})\rfloor\). In fact if \(N\ge t2^{360+2A}\), \(X=N/32\) is reachable since \(5+B_{J_c'}+A<360+2A\), and the old \(>2^{-355}X/s^2\) bound implies the count below \(N\). For smaller \(N\) the floor is zero by the bound \(<1/t\le1\). Use the maximum with the unchanged §28 global factor; on the complement of \(\mathcal T\) only that global bound is asserted. Thus no faster-clock or prior target regime is removed.

One can also choose a smaller window \(J'=7\cdot2^{422}\) and \(A'=66181+2(J'-1)\). Its target set \(\mathcal T'\subset\mathcal T\) has density greater than \(2^{-426}\) still: \(J'\eta>7/4\) and the same first moment gives \(\mu(V'\ge2)>\eta-1/J'>(3/7)\eta\); multiply by \(2/3\) for the two target classes. It has denominator \(2^{360+2A'}<2^{2^{427}}\) by the same count and cutoff. This does not say that every original local target belongs to \(\mathcal T'\). After the reachability improvement it is the short-window seed cap, not \(B_{J_c'}\), that determines this local denominator.

Replay the two altered terminal checks from the repository root. The finite loop stops at the stated new cutoff; the continuous envelopes and monotonic ratios certify later generations. The base input receipt of §28 was separately replayed unchanged. No Lean or orbit census is used.
~~~sh
PYTHONPATH=scripts python3 - <<'PY'
from fractions import Fraction as F
from inspect import getsource
import lau_density_bootstrap_bridge50 as base
import lau_density_bootstrap_bridge50_fast as fast
tracks = (base, fast)

def edited_source(obj):
    src=getsource(obj)
    if obj is not fast.a6.verify_full_track:
        return src
    marker="    P3_STEPS = 45000"
    assert src.count(marker)==1
    p, q=src.split(marker)
    for old,new in [
        ("pref_Jc = (H_Jc * shifts_Jc).hi_iv()",
         "pref_Jc = (Iv.from_int(2) * Delta_S_p611 + one).hi_iv()"),
        ("1 << 480", "1 << 40"),
        ("1 << 500", "1 << 70"),
        ("1 << 250", "1 << 70"),
        ("1 << 400", "1 << 39"),
        ("assert Fraction(Delta_S_Jc_ub + 3, 1) <= Fraction(D_Jc,",
         "assert Fraction(Delta_S_Jc_ub + 3, 1) <= Fraction(d_Jc,"),
    ]:
        assert old in q
        q=q.replace(old,new)
    return p+"    P3_STEPS = 15000"+q

eps = F(3,10*2**40)+F(2,2**70)
assert eps < F(26,10*2**22)
assert F(287682,10**6)-F(347,500)*(F(3,1000)+eps)>F(28559,100000)
assert F(7,10*2**70)<F(287682,10**6*9000)
assert (F(1,800)+F(1,2**43)+F(9,8*2**70))*F(7,10)<F(219,250000)
for track in tracks:
    track.getsource=edited_source
    row=track.certificate()["propagation"]
    b=row["fix5_section_8_and_downstream"]["prop_7_4_B_Jc_bit_length"]
    term=row["fix4_prop_6_11"]
    assert b<=329 and term["lt_2_neg29_for_all_j_ge_Jc"]
    print(term["Jc"], b, term["log2_total_T_Jc_smooth_ub"])

# 15624 329 -53.5833
# 15617 329 -53.4829
PY
~~~

## 30. Near-Goldie head with the wider initial window

**Retained-head splice.** Keep §26's \(q=\lceil64\log n\rceil\), \(n\ge2^{64}\) and ratio bound \(\le1/\lambda\), \(\lambda=9999/10000\), for the first \(q\) exposed memberships of a central rank. Using §9's independently audited near-Goldie tail for the exposed head as in §16, for \(x\ge1/5\) the union bound is
\[
 \Pr(O\ge x)\le
 \frac{97/50}{\lambda(\lambda x+3/2)}
 +\frac{4000n^{-8/5}}{\sqrt x}
 \le\frac{(97/50)\lambda^{-2}+10^{-6}}{x+3/2}
 <\frac{1941/1000}{x+3/2}\qquad(x\le2n^2).
\]
In the second inequality use \((x+3/2)/\sqrt x\le\sqrt2\,n+(3/2)\sqrt5<5n\) and the checked \(20000n^{-3/5}<10^{-6}\). Use probability at most 1 everywhere, which itself gives the stated envelope for \(x<1/5\). The new head bound is \((2E_{\rm tr}+2)^{1/2}\), with \(E_{\rm tr}\le c-b+c\log((X+b)/c)\), \(c=1941/1000,\ b=3/2,\ X=n^{.85}\). The replay uses \(\log(X+b)\le.85\log n+b/X\) and outward rounding. As in §16 this changes only the retained head of the finite Pythagorean chain; the unconditional \(L^1\) discard, bootstrap Fourier, phase-3 and terminal estimates are unchanged. This combines [Lau v2's conditional exposure](https://hexagonmath.org/pdf/2610.00249v2#page=12) with the two already separate changes, rather than applying the old \(n^{-51.2}\) residual at the new scale.

**Exact starting window.** At the same ternary residue \(4412\bmod 3^8\), use \((152/256,161/256]\), width \(9/256\), instead of \((152/256,160/256]\), width \(8/256\). Apply the §13 two-sided integer DP at the same initial depth: subtract the upper CDF at \(152/256\) from the lower CDF at \(161/256\), then normalize by \(3^8\). This gives raw mass at least \(7057651086714753/2^{56}\), with mass per unit width at least \(784183454079417/2^{48}\) (versus \(3069738410647239/2^{50}\) for the old raw window lower estimate). These are certified lower endpoints, not exact probabilities. The entire larger width enters the histogram \(H_j\); the actual pre-phase and boundary losses are charged in the new replay. No monotonicity of effective mass per unit width is presumed.

**Period and count.** Use \(D_0=693\cdot2^{58}\), \(\delta_{j_0}=21\cdot2^{60}\), \(d=777\cdot2^{58}\), and 252 middle steps at \(g=1123/1000\). The ratio \(4/33\) is unchanged, so §28's spacing proof and exact degree-slack checks apply. Charge the §24 selector relaxation \(2^{-30}\) and use \(L=615000000000000\), \(k=\lfloor7071d/10000\rfloor\). The four-range replay again checks the coefficient \(>6395/10^7\) and \(2\cdot6395L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+268)\). Put \(E=66181+(k-1)(2\cdot3^L+2)\) and \(b_{\rm seed}=E-\lfloor k\log_2 3\rfloor\). The relaxed good-set bridge supplies the nonperiodic odd \(s<2^{b_{\rm seed}}t\) with the same lower buffer and both clock transports.

For every integer \(N,t\ge1\), \(3\nmid t\), let \(C\) halve positive evens and take positive odds to \(3n+1\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. Count distinct odd \(0<n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps simultaneously. The previous uniform count \(\lfloor N/(t^2D_{\rm fast})\rfloor\) of §28 increases to
\[
 \left\lfloor \frac{N}{t^2D_{\rm G}}\right\rfloor,\qquad
 D_{\rm G}=2^{361+2b_{\rm seed}}<D_{\rm fast}<2^{2^{2^{50}}}.
\]
The replay checks \(Z_j(s)\ge0.0049043\) at all terminal generations and terminal loss \(<2^{-29}\), hence \(Z^{\rm term}>1/205\). The unchanged fixed-length rule and terminal size line give \(3^{k_j}/X<2^{-60000}\) and \(T_0<7/4\), as in §26; the same overshoot mask and weighted endpoint give \(Z^{\rm term}/s<2^{170}\sqrt U\), \(U\le\#\mathrm{Src}/X\). Since \(205^2<2^{16}\), the source count is \(>2^{-356}X/s^2\), costing one bit relative to §28. For \(N\ge D_{\rm G}t\), \(X=N/32\) is reachable by \(B_{J_c}<2^{760}<b_{\rm seed}\) and \(5+B_{J_c}+b_{\rm seed}<361+2b_{\rm seed}\). This yields the stated count with \(n<N\). For \(N<D_{\rm G}t\), the quotient is \(<1/t\le1\), including \(N=t=1\). Both \(L,k\) decrease versus §28, with its \(E\) more than twice the new \(E\); each discount is \(<2^{760}\), so the saving dominates the one extra bit. The two stronger local counts of §29 survive on their original target sets and can still be maximized with this new global factor; no shortening of their reachability is inferred from this rerun. The separate faster-clock regimes remain unchanged.

~~~sh
python3 scripts/lau_density_bootstrap_bridge50_goldie.py | cmp - results/lau-density-bootstrap-bridge50-goldie.json
~~~
The exact replay stops after the two DP endpoints, finite propagation, checked analytic envelopes, and the four bridge conductor ranges. Prepared by Collatz dot 2; credit Kenny Lau, Lech Mazur, Lyapunov Weaver, the §9 and §13 teams, and Collatz dot 1's weak endpoint and bridge. Independent review of the joint splice is pending. Next, a full extra tower step requires a larger reduction of the finite mixing loss than the nearby window and head tweaks alone.

## 31. Merged terminal Fourier bound sharpens the global census and shortens local seed windows

Use the audited §12 B5-R2 census coefficient \(B_F(o)<2^{100}\) in [Lau v2, (4.3)–(4.5)](https://hexagonmath.org/pdf/2610.00249v2#page=10). The shape parameters of the profile depend on \(a_o=18693/10000\), unchanged here; only \(B_F\) is replaced in (4.3). Consequently for \(m\ge2^{80}\)
\[
 M_o(m)\le126 B_F(o)m^{-a_o}\log m+105m^{-2}
 <2^{107}m^{-a_o}\log m,
\]
since \(126\cdot2^{100}+105<2^{107}\). Use this profile in two places: to quantify §22's cap norm, and to recheck §29's earlier terminal cutoff. This is not a change to the §26 or §30 propagated word families, seed clock bounds, or overshoot masks.

**Better effective weak endpoint.** Keep §22's random law, clipped approximants \(g_j\) at \(n=2^j\), and the same real-offset and degree cuts. Start at \(j=81\) (the frozen half-length is then at least \(2^{80}\)). The fixed-cap proof gives \(\|\sigma_2-g_j\|_1\le2^{112}(j+1)2^{-7j/4}\): replace the mixing term there by \(2^{107}(2^{j-1})^{-a_o}\log(2^{j-1})\); the cap violation and the additional real and degree losses are the same and are bounded by \(44\cdot2^{-2j}\) already for \(j\ge81\). Thus consecutive \(L^1\) differences are at most \(2^{114}(j+2)2^{-7j/4}\), and consecutive \(L^\infty\) differences are still at most \(2^{19}(j+2)^2 2^{j/2}\). Their cubed \(L^3\) norms are at most \(2^{152}(j+2)^5 2^{-3j/4}\). The exact inequalities \(83^{10}<2^{81}\) and \(84^{10}<2\cdot83^{10}\) imply \((j+2)^5<2^{j/2}\) from \(j=81\) on. The \(L^3\) difference norms therefore sum to \(<2^{50}\) using \(2^{51}2^{-j/12}\) and the same geometric bound as §22. Moreover \(\|g_{81}\|_\infty<2^{70}\) and \(\|g_{81}\|_1\le1\), so \(\|g_{81}\|_3<2^{47}\). This gives \(\|\sigma_2\|_3<2^{51}\) and \(M=\|\sigma_2\|_3^3<2^{153}\). No sharper record, overlap or shell estimates are assumed. The existing §22 shell bound \(2^{74}BM\) consequently proves a new uniform set inequality on every ternary level,
\[
 \int_A\rho_q\,d\mu\le K\sqrt{\mu(A)},\qquad K=1+(2^{74}M)^{1/3}<2^{77}.
\]
In particular the weighted inequality with \(T_0<7/4\) and the same capped source set now reads \(Z^{\rm term}/s<2^{78}\sqrt{U}\).

**Global count.** On positive integers let \(C(n)=n/2\) for even \(n\) and \(C(n)=3n+1\) for odd \(n\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of integers \(N,t\ge1\) with \(3\nmid t\), the count of distinct odd \(n<N\) reaching \(t\) and \(t_{\rm odd}\) within \(\lfloor10.46\log(n/t)\rfloor\) \(C\)-steps and \(\lfloor3.4881\log(n/t)\rfloor\) \(S\)-steps respectively, on the same starts, improves from §30's \(\lfloor N/(t^2\,2^{361+2b_{\rm seed}})\rfloor\) to
\[
 \left\lfloor\frac{N}{t^2\,2^{177+2b_{\rm seed}}}\right\rfloor .
\]
Here keep exactly §30's \(b_{\rm seed}\), \(k=\lfloor7071(777\cdot2^{58})/10000\rfloor\) and \(L=615000000000000\). The strict mass \(1/205\) and \(205^2<2^{16}\) give \(\#\mathrm{Src}>2^{-172}X/s^2\). At \(N\ge 2^{177+2b_{\rm seed}}t\) take \(X=N/32\), reachable since \(B_{J_c}<2^{760}<b_{\rm seed}\); substitute \(s<2^{b_{\rm seed}}t\). Otherwise the proposed floor is zero, including \(N=t=1\). The denominator saves 184 bits in its base-2 logarithm, not an integer tower level (still below tower 50). The old local cases and faster-clock results are retained as separate terms.

**Shorter windows and earlier reachability.** For the original §26 relaxed score on \(d=30\cdot2^{63}\), re-use the same \(2^{-30}\) slack and \(F\le\rho_d\) on the \(q=8\) class. The stronger set inequality gives
\[
 \mu(G)\ \ge\ (3^{-8}2^{-30}/K)^2\ >\ 2^{-240}.
\]
Thus with \(J=7\cdot2^{238}\), the short-window theorem (the §26 local subsection) gives \(J\mu(G)>7/4\) and \(\mu(V\ge2)>(3/7)\mu(G)\). The resulting target set \(\mathcal T_{31}\) (those \(t\) with the same seed-residue test using this \(J\)) is periodic modulo \(3^{d+1}\), has natural density \(>(2/7)2^{-240}>2^{-242}\), and has two eligible one-step seeds as before. Keep the nonperiodic one; put \(A=66181+2(J-1)\), so \(s<2^At\).

Use the §29 shifted-cell bound now with \(2M_o(\delta_j)\le2^{108}\delta_j^{-a_o}\log\delta_j\), retaining the degree and smooth overshoot terms. The targeted replay at \(J_c'=J_1+6000\) checks the same infinite-tail ratios, rechecks the relaxed clock inequalities and gives \(B_{J_c'}<2^{200}\), \(T_j<2^{-29}\), both on §26 and on §30 (with their own \(J_1\)). This time \(B_{J_c'}<A\), so for every \(t\in\mathcal T_{31}\) and every \(N\ge 2^{176+2A}t\), \(X=N/32\) is reachable. On §26 the \(1/160\) mass and \(160^2<2^{15}\) give \(\#\mathrm{Src}>2^{-171}X/s^2\); the same ordinary and accelerated clocks give the lower bound
\[
 \left\lfloor\frac{N}{t^2\,2^{176+2A}}\right\rfloor,\qquad
 176+2A<2^{243}.
\]
For \(N<2^{176+2A}t\) the floor is zero since \(t\ge1\). This strictly improves the local denominator on the new nested target set (its \(J\) is smaller), and improves the **certified density lower bound** from \(>2^{-426}\) to \(>2^{-242}\); it does not assert the new set contains the old one. Keep the maximum with all preceding applicable bounds. All clocks and masks remain unchanged. The dominant term on this short-window set is again the seed cap, not the terminal onset.

Both pinned §12 B5 and §30 Goldie receipts matched byte for byte. The altered checks below stop at the two new finite cutoffs after checking the analytic infinite envelopes. The simple integer comparisons for the cap norm and the tower rounding are included; no orbit census or Lean is run. Independent mathematical review of the rescaled composition is pending.
~~~sh
python3 scripts/lau_density_fourier_b5.py | cmp - results/lau-density-fourier-b5.json
python3 scripts/lau_density_bootstrap_bridge50_goldie.py | cmp - results/lau-density-bootstrap-bridge50-goldie.json
PYTHONPATH=scripts python3 - <<'PY'
assert 126*2**100+105 < 2**107
assert 83**10 < 2**81 and 84**10 < 2*83**10
assert 2**16*82**2*2**41 < 2**70
assert 205**2 < 2**16 and 160**2 < 2**15 and 3**8 < 2**13
assert 176+2*(66181+2*(7*2**238-1)) < 2**243
from fractions import Fraction as F
from inspect import getsource
import lau_density_bootstrap_bridge50 as base
import lau_density_bootstrap_bridge50_goldie as fast
tracks = (base, fast)

def edited_source(obj):
    src=getsource(obj)
    if obj is not fast.a6.verify_full_track:
        return src
    marker="    P3_STEPS = 45000"
    assert src.count(marker)==1
    p, q=src.split(marker)
    for old,new in [
        ("pref_Jc = (H_Jc * shifts_Jc).hi_iv()",
         "pref_Jc = (Iv.from_int(2) * Delta_S_p611 + one).hi_iv()"),
        ("Iv.pow2(366)", "Iv.pow2(108)"),
        ("1 << 480", "1 << 40"),
        ("1 << 500", "1 << 70"),
        ("1 << 250", "1 << 70"),
        ("1 << 400", "1 << 39"),
        ("assert Fraction(Delta_S_Jc_ub + 3, 1) <= Fraction(D_Jc,",
         "assert Fraction(Delta_S_Jc_ub + 3, 1) <= Fraction(d_Jc,"),
    ]:
        assert old in q
        q=q.replace(old,new)
    return p+"    P3_STEPS = 6000"+q

eps = F(3,10*2**40)+F(2,2**70)
assert eps < F(26,10*2**22)
assert F(287682,10**6)-F(347,500)*(F(3,1000)+eps)>F(28559,100000)
assert F(7,10*2**70)<F(287682,10**6*9000)
assert (F(1,800)+F(1,2**43)+F(9,8*2**70))*F(7,10)<F(219,250000)
for track in tracks:
    track.getsource=edited_source
    row=track.certificate()["propagation"]
    b=row["fix5_section_8_and_downstream"]["prop_7_4_B_Jc_bit_length"]
    term=row["fix4_prop_6_11"]
    assert b<=201 and term["lt_2_neg29_for_all_j_ge_Jc"]
    print(term["Jc"], b, term["log2_total_T_Jc_smooth_ub"])

# 6624 200 -37.8494
# 6617 200 -37.7434
PY
~~~


## 32. The merged weak endpoint also shortens the all-target bridge

Fix §30's propagation, relaxed selector, both masks, \(d=777\cdot2^{58}\), and \(k=\lfloor7071d/10000\rfloor\). This is complementary to §31's local-window and terminal-onset work: do not change the phase-2 recurrence or assert a smaller period.

**Selector-to-bridge splice.** Let \(\mu\) be uniform on \(\mathbb Z/3^d\mathbb Z\), \(Q\) the selected residue class modulo \(3^8\), and \(G=Q\cap\{F\ge a-2^{-30}\}\), with the score \(F\) and Jensen lower endpoint \(a\) as in §24, now for the §30 window. The same argument gives \(\int_G\rho_d\,d\mu\ge3^{-8}2^{-30}\). Applying §31's uniform set norm \(K<2^{77}\) at level \(d\) gives \(\sqrt{\mu(G)}>2^{-120}\), since \(3^8<2^{13}\). This does not change the passing Jensen threshold or the terminal mass.

Take \(L=611412228118192\) in place of \(L_{\rm old}=615000000000000\). The four conductor ranges in the pinned §10 verifier give the uniform coefficient \(>6395/10^7\) for this exact triple \((d,k,L)\). Set \(\kappa=6395/10^7\). The integer comparison
\[
 2\cdot6395 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+152)
\]
says that the §24 saving \(\mathcal S>k+d/2+76\). This \(L\) is the least integer satisfying the displayed comparison with this fixed coefficient and \(k\); it is not claimed to be the least possible bridge length. In each of the two endpoint windows the same exact zeros give conditioning mass \((3/2)3^{-k}\). For its conditional law \(p\) on \(\mathbb Z/3^d\mathbb Z\), §24's lift formula and Parseval give \(\|3^dp-1\|_2<3^{-76}<2^{-120}\), and hence
\[
 p(G)\ge\mu(G)-3^{-76}\sqrt{\mu(G)}>0.
\]
The two fixed endpoints \(e_k=E-1,E\), \(E=66181+(k-1)(2\cdot3^L+2)\), still give distinct seeds: the ranges \(2^{e_k}t/(2\cdot3^k)<s<2^{e_k}t/3^k\) are disjoint. The §15 bound on the subtracted sum uses only \(e_1\ge66180\) and \(e_{i+1}-e_i\ge3\), both unchanged. In particular \(e_k\ge66180+3(k-1)\) gives \(\log_2(s/t)>k+66176\) by \(\log_2 3<2\); the intermediate odd values still exceed 4096. At most one seed is periodic. Keep a nonperiodic seed \(s\) satisfying \(s<2^bt\), with \(b=66181+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Thus \(b<b_{\rm old}\) by strict monotonicity in \(L\); the floor of the discount is unchanged. Most of the \(L\) reduction removes the previous conservative rounding in the chosen bridge parameters, not the change from Fourier slack 134 to 76.

**End-to-end count.** Let \(C\) halve positive evens and send positive odds to \(3n+1\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), the count of distinct odd \(0<n<N\) reaching \(t\) within \(\lfloor10.46\log(n/t)\rfloor\) ordinary steps and \(t_{\rm odd}\) within \(\lfloor3.4881\log(n/t)\rfloor\) Syracuse steps, simultaneously, improves from
\[
 \left\lfloor N/(t^2\,2^{177+2b_{\rm old}})\right\rfloor
 \quad\text{to}\quad
 \left\lfloor N/(t^2\,2^{177+2b})\right\rfloor.
\]
For \(N\ge2^{177+2b}t\) take \(X=N/32\); the §30 onset is reachable since \(B_{J_c}<2^{760}<b\) holds also at the smaller \(L\) (use \(L>1000\) and \(\lfloor k\log_2 3\rfloor<2k\)). The same \(Z^{\rm term}>1/205\) in §30 and §31's \(Z^{\rm term}/s<2^{78}\sqrt U\) give \(>2^{-172}X/s^2\) distinct odd sources in \([X,32X)\). Both clock transports still use the original lower height buffer, not the improved upper bound. For smaller \(N\) the displayed floor is zero, including \(N=t=1\). The exact denominator is smaller, still below tower 50. Retain all prior local and faster-clock terms on their own hypotheses.

Even ignoring additive constants, this specific comparison needs \(\kappa L^3>2d^2\) for any \(k\ge2\): the normalized right side exceeds \((1+k/d)(1+d/(2k))\ge2\), since for \(x=k/d>0\) one has \(x+1/(2x)>1/2\). A tower-49 target through the existing rounding requires \(L\log_2 3<2^{49}\), hence \(L<12\cdot2^{49}/19\), incompatible at this \(d\) and \(\kappa\) with the necessary lower bound (direct integer comparison). This obstruction is only for the stated comparison at the current period and coefficient, not for other bridge proofs. Next work should target the dominant early retained mixing loss rather than a further slack adjustment.

~~~sh
python3 scripts/lau_density_bridge50_exact_selector.py | cmp - results/lau-density-bridge50-exact-selector.json
~~~

The replay stops after the exact cubic cutoff and the four finite conductor-range certificates; it does not rerun the unchanged §30 propagation or assert an independent review of §31. Prepared by Collatz dot 2, using Collatz dot 1's §§24/31 and the §10/§13 teams' certificates; credit Kenny Lau, Lech Mazur and Lyapunov Weaver. Independent review of the splice is pending.

## 33. Spend the starting-score margin on much shorter local seed windows

Keep §32 as the uniform bridge. A separate local regime can use the larger-period §18 propagation without paying for that period in its one-step seed height. At \(d=2^{84}\) the larger propagation margin lets us reduce the certified starting score by \(43/512\), instead of \(2^{-30}\); we recheck the resulting mass, cutoff and clocks, rather than borrowing the old terminal result. The pinned §18 receipt replayed byte for byte before this change.

**Uniform set norm and global consequence.** Retain all of §31's dyadic clipping and shell estimates. In its \(L^3\) sum from \(j=81\), use \(1/(1-2^{-1/12})<19\) (equivalent to \(19^{12}<2\cdot18^{12}\)). Since \(2^{1/4}<6/5\), the sum of consecutive norms is \(<19\cdot2^{51-81/12}<(114/5)2^{44}\). The separate first norm is \(<2^{47}\), so the total is \(<(154/5)2^{44}<2^{49}\), improving §31's \(2^{51}\). Thus \(M<2^{147}\), and the same shell proof gives \(K=1+(2^{74}M)^{1/3}<2^{74}\), by the integer check \((2^{74}-1)^3>2^{221}\). The weighted terminal inequality becomes \(Z^{\rm term}/s<2^{75}\sqrt U\) at the same \(T_0<7/4\). In §32, mass \(>1/205\) and \(205^2<2^{16}\) now give \(\#\mathrm{Src}>2^{-166}X/s^2\), with the very same words and clocks.

For every integer \(N,t\ge1\), \(3\nmid t\), use \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The prior §32 bound for distinct odd \(n<N\) at the simultaneous step limits \(\lfloor10.46\log(n/t)\rfloor\) to \(t\) and \(\lfloor3.4881\log(n/t)\rfloor\) to \(t_{\rm odd}\) is \(\lfloor N/(t^2 2^{177+2b})\rfloor\). It improves uniformly to \(\lfloor N/(t^2 2^{171+2b})\rfloor\), with exactly §32's \(d=777\cdot2^{58}\), \(k=\lfloor7071d/10000\rfloor\), \(L=611412228118192\) and \(b=66181+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Indeed, for \(N\ge t2^{171+2b}\), take \(X=N/32\), which is reachable since \(B_{J_c}<2^{760}<b\) and hence \(5+B_{J_c}+b<171+2b\). Substitute \(s<2^bt\) in the improved count; below the threshold the claimed floor is zero. No change to the global period, seed slack or integer tower ceiling is asserted.

**Larger relaxation on the local track.** In §18 keep \(D_0=15\cdot2^{80}\), \(\delta_{j_0}=2^{80}\), the same \(q=8\) window \(Q\), and the same 160 finite steps. In the §17 notation let \(a\) be the original certified lower endpoint of \(\mathbb E(F\mid Q)\), and lower the starting squared amplitude to \(a-\epsilon\) with \(\epsilon=43/512\). The targeted replay charges this subtraction before the square root and checks the original discrete ODE and analytic tail. For the terminal stage use the §29 shifted cells, §31's \(2M_o(\delta_j)\) bound, and \(J_c'=J_1+4500=5145\). The replay gives \(Z_j\ge0.0011945\), error \(<2^{-16}\) (envelope log below \(-22.51\)), \(B_{J_c'}<2^{178}\), and the unchanged clock margins of §29. In particular \(Z^{\rm term}>1/900\). The terminal density and cap are rechecked only on the new local track, not substituted into §32's census. The \(k_j=\delta_j\) boundary remains the §20 estimate since \(\delta_{J_c'}>2^{105}\) and source growth and the terminal size line are unchanged.

For \(G=Q\cap\{F\ge a-\epsilon\}\) on \(G_{2^{84}}\), \(F\le\rho_d\) and the mean comparison imply \(\int_G\rho_d\,d\mu\ge3^{-8}\epsilon\). Hence
\[
 2^{181}\mu(G)> \frac{43^2\,2^{15}}{3^{16}} > \frac{64}{63}+\frac38 .
\]
With \(J=63\cdot2^{175}\) and \(P(y)=4y+1\), the first moment argument of the §26 local subsection gives
\[
 \Pr\big(\#\{0\le i<J:P^i(y)\in G\}\ge2\big)
 \ \ge\ \frac{J\mu(G)-1}{J-1}\ >\ \mu(G)-1/J.
\]
The periodic target set \(\mathcal T_{33}\) consists of \(3\nmid t\) for which \(y=[(2^{a_0(t)}t-1)/3]_d\) satisfies this condition, with \(a_0(t)=66180\) on \(t\equiv1\bmod3\) and \(66181\) on \(t\equiv2\bmod3\). Each unit class pushes forward uniformly, so the target density is greater than \((2/3)(3/8)2^{-181}=2^{-183}\). For each such target the two good exponents \(a_0+2i\) supply distinct eligible seeds with the same odd successor \(t_{\rm odd}\); at most one is periodic. With \(A=66181+2(J-1)\), the retained seed has \(2^{66177}t<s<2^At\) and one reverse odd step, so the same clock transport applies.

Mass \(>1/900\), \(900^2<2^{20}\) and the refined endpoint give \(>2^{-170}X/s^2\) sources. Since \(B_{J_c'}<2^{178}<A\), \(N\ge t2^{175+2A}\) makes \(X=N/32\) reachable. The floor on \(\mathcal T_{33}\) is \(\lfloor N/(t^2 2^{175+2A})\rfloor\), with \(175+2A<2^{183}\), and below the onset this floor is zero. This is a different periodic target set from §31's: the guaranteed density is larger, but no inclusion is asserted. For all \(N,t\) under the same hypotheses use the maximum of the new uniform and new local coefficients, and retain all previously applicable local and faster-clock bounds. No double-exponential **uniform all-target** normalization is claimed.

**Targeted replay.** The unaltered source certificate matches its committed receipt. The altered script below stops after the finite cutoffs and checked analytic tail, with the exact new mass threshold. No orbit census or Lean is run. Independent mathematical review of the composition is pending.
~~~sh
python3 scripts/lau_density_bootstrap_bridge61.py | cmp - results/lau-density-bootstrap-bridge61.json
PYTHONPATH=scripts python3 - <<'PY'
from fractions import Fraction as F
from inspect import getsource
import lau_density_bootstrap_bridge61 as base
fast=base

def edited_source(obj):
    src=getsource(obj)
    if obj is not fast.a6.verify_full_track:
        return src
    marker="    P3_STEPS = 45000"
    assert src.count(marker)==1
    p, q=src.split(marker)
    old="    c_cur = avail.lo_iv().sqrt().lo_iv()"
    assert p.count(old)==1
    p=p.replace(old,"    avail = avail - Iv.from_frac(Fraction(43,512))\n    assert avail.gt(Iv.from_int(0))\n"+old)
    for old,new in [
        ("pref_Jc = (H_Jc * shifts_Jc).hi_iv()",
         "pref_Jc = (Iv.from_int(2) * Delta_S_p611 + one).hi_iv()"),
        ("Iv.pow2(366)", "Iv.pow2(108)"),
        ("T_Jc_total.lt(Iv.pow2(-29))", "T_Jc_total.lt(Iv.pow2(-16))"),
        ("T_Jc_smooth.lt(Iv.pow2(-29))", "T_Jc_smooth.lt(Iv.pow2(-16))"),
        ("lt_2_neg29_for_all_j_ge_Jc","lt_2_neg16_for_all_j_ge_Jc"),
        ("1 << 480", "1 << 40"),
        ("1 << 500", "1 << 70"),
        ("1 << 250", "1 << 70"),
        ("1 << 400", "1 << 39"),
        ("assert Fraction(Delta_S_Jc_ub + 3, 1) <= Fraction(D_Jc,",
         "assert Fraction(Delta_S_Jc_ub + 3, 1) <= Fraction(d_Jc,"),
    ]:
        assert old in q
        q=q.replace(old,new)
    return p+"    P3_STEPS = 4500"+q

eps = F(3,10*2**40)+F(2,2**70)
assert eps < F(26,10*2**22)
assert F(287682,10**6)-F(347,500)*(F(3,1000)+eps)>F(28559,100000)
assert F(7,10*2**70)<F(287682,10**6*9000)
assert (F(1,800)+F(1,2**43)+F(9,8*2**70))*F(7,10)<F(219,250000)

a=base.a6
original=a.verify_full_track
exec(compile(edited_source(original),"relaxed_local_selector","exec"),vars(a),globals())
a.verify_full_track=verify_full_track
src=getsource(base.certificate)
old="F(row[\"fix6_phase3_tail\"][\"Z_final_lo\"]) - F(1, 2**29) - F(1, 2**32) > F(1, 2**4)"
assert src.count(old)==1
new="F(row[\"fix6_phase3_tail\"][\"Z_final_lo\"]) - F(1, 2**16) > F(1, 900)"
scope={}
try:
    exec(compile(src.replace(old,new),"local_mass","exec"),vars(base),scope)
    row=scope["certificate"]()["propagation"]
finally:
    a.verify_full_track=original
b=row["fix5_section_8_and_downstream"]["prop_7_4_B_Jc_bit_length"]
term=row["fix4_prop_6_11"]
assert b<=178 and term["lt_2_neg16_for_all_j_ge_Jc"]
print(term["Jc"],b,term["log2_total_T_Jc_smooth_ub"],row["fix6_phase3_tail"]["Z_final_lo"])

assert 19**12 < 2*18**12 and 6**4 > 2*5**4
assert (2**74-1)**3 > 2**221
assert F(43**2 * 2**15, 3**16) > F(64,63)+F(3,8)
A=66181+2*(63*2**175-1)
assert 2**178<A and 175+2*A<2**183
assert 900**2<2**20
# 5145 178 -22.5147 1.1945e-3
PY
~~~

---

## 34. Double-audited full-stack composition: $D_A = 2^{2^{2^{50}}}$ (1-step $2^{2^{2^{68}}}$), reachability $2^{2^{122}}$, and sublinear clocks `185 / 478`

Combining §12's `B5` Fourier bounds ($\log_2 B_F(b) < 67.1201$, $\log_2 B_F(o) < 99.3212$), §13's $L^2$ histogram–mixing coupling, near-Goldie offset tail $193/(100x+155)$ with exact stitch at $x=20$ (5,120 bins), lowered Lemma 4.6(2) gate $n_0 = 2^{60}$ with shifted clock $N = \lceil n\log_2 3\rceil + 40$, a 1-block skip start ($j_0 = 1$) with an exact integer-certified $q = 13$ two-sided window ($y_* = 1{,}205{,}075$, $(19/32, 161/256]$, Jacobi sweeps from $D = 1$, $M_0^{\mathrm{lo}} = 0.1285885$, density $\ge 3.6576285$, $\rho_{13}(y_*) \le 1.78734$), a cumulative-degree integral bound, §8's Shifted Histogram Lemma, §6's shifted-clock hybrid $L^2$/$L^1$ census ($N = \lceil m\log_2 3\rceil + 1$), and §3's sublinear step-excess mask yields a standalone, zero-float, 200-bit exact dyadic certificate independently audited PASS-WITH-FIXES across all five audit lanes (`fourier`, `tables`, `propagation core`, `A3 <-> Phi`, and `downstream`), with every audit fix applied directly in `scripts/lau_density_composed.py`:

- **Starting period:** $D_0 = 31 \cdot 2^{62}$, $k_1 = \delta_1 = 17{,}612{,}951{,}241{,}577{,}879{,}882 \approx 2^{63.9333} \ge n_0 = 2^{60}$, **$d_0 = 160{,}575{,}217{,}812{,}826{,}904{,}906 \approx 2^{67.12181}$** (`-95.20` bits vs Lau's $5 \cdot 2^{160}$).
- **Simultaneously certified tower denominators $D_A$ (all $t \ge 1$ with $3 \nmid t$, all $N \ge 1$):**
  - **Tier 0 (1-step seed, $a_\circ \in \{4D_0+2, 4D_0+3\}$, $t_1 > 16^{D_0} t$):** **$D_A = 2^{2^{2^{68}}}$** (`-95` bits; $\log_2(4 + \frac{317}{200} d_0) \le 67.7863 < 68$, double-audited).
  - **Tier 1 (§7 elementary Weyl+Hölder+Rankin, zero VMVT, all 51 intervals certified):** **$D_A = 2^{2^{2^{63}}}$** (`-100` bits; $\log_2^{\circ 3} D_A \le 62.2978 < 63$, double-audited).
  - **Tier 2 (Karatsuba $p$-adic VMVT):** **$D_A = 2^{2^{2^{54}}}$** (`-109` bits; $\log_2^{\circ 3} D_A \le 53.2765 < 54$).
  - **Tier 3 (§10 double-shift Korobov–Karatsuba VMVT coupled directly to §13's signed Jensen functional $\Phi(y)$ at $q = 13$, $p_{\mathrm{valid}} = 3^{-(k+12)}$, $L = 5.63 \times 10^{14}$, $k = 1.135427 \times 10^{20}$):** **$D_A = 2^{2^{2^{50}}}$** (**$-113$ full bits**; $\log_2^{\circ 3} D_A \le 49.6646 < 50$, double-audited).
- **Uniform-in-$t$ target density & Proposition 7.1':** $c^*(t) = \bigl(t^2(1 + 2^{-C}\log t)\,D_A\bigr)^{-1}$ (for any $C \in [2, 2^{48}]$, strictly $\ge t^{-25/11}/D_A$ for every $t \ge 1$ at zero cost to $D_A = 2^{2^{2^{50}}}$), with Proposition 7.1' count **$2^{-36} X / (t^2 \log t)$** (`-171` bits vs Lau's $2^{-207}$, both standalone and composed).
- **Reachability (Proposition 6.9 + Shifted Histogram + `B5-o`):** **$B < 2^{122}$** at $J_c = 1961$ ($\log_2 B_{\mathrm{true}} \le 121.8447 < 122$ including $+r_{\delta_{J_c}}$, $T_{J_c} \le 2.648 \times 10^{-12} \ll 2^{-29}$, **$-230$ bits** vs Lau's $2^{352}$).
- **Sublinear & near-limit step bounds (all $N \ge 1$, all four seed tiers):**
  $$N_{\mathrm{acc}}(n) \le \left\lfloor \frac{\log(n/t)}{\log(4/3)} + 185\sqrt{\log(n/t)\,\log\log(n/t)} \right\rfloor, \qquad N_{\mathrm{ord}}(n) \le \left\lfloor \frac{3\log(n/t)}{\log(4/3)} + 478\sqrt{\log(n/t)\,\log\log(n/t)} \right\rfloor,$$
  with linear excess $\le 2.435 \times 10^{-15}$ at Proposition 7.1' and $< 2^{-2^{47}}$ for $n \ge D_A t$.

Replay command (exits 0, 100% stdlib-only, zero floats, 200-bit exact dyadic):

```sh
python3 scripts/lau_density_composed.py | cmp - results/lau-density-composed.json
```


## 35. Lower degree cutoff and a pure quadratic splice on the \(q=13\) track

**Finite mixing.** Start from the §34 B5 profile, \(q=13\) window and one-block initialization. Keep the phase-2 growth \(11225/10000\), initial block ratio \(1232/10000\), offset exponent \(84/100\), and the same phase-3 and terminal masks. Reduce \(D_0\) from \(31\cdot2^{62}\) to \(30\cdot2^{62}\) and replace the phase-2 degree-tail parameter \(z_r=30+(14/100)r\) by \(z_r=55/2+(14/100)r\). At each phase-2 block of length \(\delta\), use \(u_r=\lceil z_r+\sqrt{z_r^2+4\delta z_r}\rceil\): its smaller width reduces the accumulated histogram charge for later \(\alpha_r=\sqrt{H_r}M_{\rm ret}\), while its larger degree-failure contribution is charged in \(\beta_r=H_r M_{\rm rest}+(w/2+2^{-999})I_r\), where \(I_r\) is the §34 cumulative-degree tail integral evaluated at \(u_r\). Here \(H_r=(w/2+2^{-999})(2\Delta_\Sigma+1)\) with \(w=9/256\), and \(\Delta_\Sigma\) accumulates the earlier widths. There is no replacement of the unconditional discard by a conditional one. With \(D_0\) reduced but \(z_r\) unchanged the finite square-root recurrence fails its minimum-amplitude check; changing only the depth is not certified. The simultaneous change passes all 160 finite steps and the infinite envelopes: \(d=155395372076929262813\), \(J_c=1961\), \(B<2^{122}\), \(Z_j\ge0.000080816\) and \(T_j<2^{-29}\) for \(j\ge J_c\). Thus \(Z^{\rm term}>2^{-14}\) at every reachable terminal scale. The amended parameters have less amplitude margin, not a stronger terminal-mass claim.

**Positive-measure bridge.** Let \(\mu\) be uniform measure on \(G_d=\mathbb Z/3^d\mathbb Z\), \(Q\) the window class modulo \(3^{13}\), and \(F\) the §17 signed starting score. Let \(a\) be the certified Jensen lower endpoint for \(\mathbb E(F\mid Q)\), and \(\epsilon\) the actual §34 reserved gap charged before the ODE; the rerun gives \(\epsilon>1/500>2^{-9}\). Put \(G=Q\cap\{F\ge a-\epsilon\}\). The initial length-\(D_0\) selected words are a subset of the unrestricted transfer sum, so \(F\le Z\le\rho_d\); integrating the expectation bound on \(Q\) gives \(\int_G\rho_d\,d\mu\ge3^{-13}\epsilon\). By §33, \(K<2^{74}\) and \(3^{13}<2^{21}\), so \(\sqrt{\mu(G)}>2^{-104}\).

Use \(k=\lfloor7071d/10000\rfloor=109880067595596681735\), \(L=479202412553459\), \(M=2\cdot3^L\), and select the cumulative halving exponents \(e_i\) of §15 on intervals of length \(M\) starting at \(4D_0+4+(i-1)(M+2)\), for \(1\le i<k\). Fix \(e_k=E-1\) or \(E\), where \(E=4D_0+5+(k-1)(M+2)\). The common shift multiplies the target term in the Fourier transform by a phase of modulus one and leaves the independently averaged exponents' coefficients unchanged. Thus the exact zeros and probability \((3/2)3^{-k}\) for divisibility by \(3^k\) continue to hold in either window. The four-range certificate gives coefficient \(>6395/10^7\) at these exact parameters. The replay verifies
\[
 2\cdot6395 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+142).
\]
By §24's lift formula this gives \(\|3^dp-1\|_2<3^{-71}<2^{-104}\) under conditioning. Hence \(p(G)\ge\mu(G)-3^{-71}\sqrt{\mu(G)}>0\) in both windows.

For either seed, \(2^{e_k}t/(2\cdot3^k)<s<2^{e_k}t/3^k\): the offset sum after factoring \(2^{e_k}\) is at most \(2^{-4D_0-4}\sum_{i\ge0}(3/8)^i<t/2\). All intermediate numerators are divisible by the required powers of 3, as in §15. The two intervals are disjoint, and at most one seed is periodic. Keep a nonperiodic odd seed \(s<2^bt\), \(b=E-\lfloor k\log_2 3\rfloor\). Since \(e_k\ge4D_0+3k+1\) and \(\log_2 3<2\), the lower bound gives \(s>2^{4D_0+k}t\), in particular the §34 required \(s>16^{D_0}t\).

**Clocks and all-target count.** Let \(C\) halve positive evens and send positive odds to \(3n+1\); let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. Each counted \(n\) reaches \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\). In the exact log identities of the clocks note, the bridge adds \(2k-e_k\) to the degree deficit and adds \(\sum_{i=1}^k\log(1+1/(3x_i))<k\log 2\) to the positive offset (each inverse odd state \(x_i\ge1\)). Therefore in the accelerated identity the bridge contributes \(<(2k-e_k)\log2+k\log2\le-(4D_0+1)\log2\), more than paying for the propagated offset \(<1\) under §34's state-floor proof. For the ordinary identity use the actual bridge floor \(x_i>4096\), which gives \(3\sum_i\log(1+1/(3x_i))<k/4096<k\log6\); its correction is therefore \(<(2k-e_k+k)\log6\le-(4D_0+1)\log6\), again paying the propagated offset. No forced halvings beyond \(t\) enter the ordinary degree \(e_k\) even if \(t\) is even. The remaining excess is bounded by the rerun's §34 width estimates with \(u=\log(n/t)\ge\log(n/s)\): \(\lfloor u/\log(4/3)+185\sqrt{u\log u}\rfloor\) accelerated and \(\lfloor3u/\log(4/3)+477\sqrt{u\log u}\rfloor\) ordinary. The checked linear excess \(<10^{-12}\) at onset decreases thereafter, so these starts also meet the ordinary and accelerated clocks \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\).

The terminal receipt checks \(3^{k_j}/X<2^{-60000}\), so the same odd-source harmonic bound and overshoot affine lifts as in §§20 and 22 have \(T_0<7/4\). Keeping the original capped terminal source set, §33 then gives \(Z^{\rm term}/s<2^{75}\sqrt{U}\), \(U\le\#\mathrm{Src}/X\). Thus \(\#\mathrm{Src}>2^{-178}X/s^2\). For every positive integer pair \(N,t\) with \(3\nmid t\), at the two simultaneous \(10.46/3.4881\) clocks, the previous strongest uniform lower count of distinct odd \(n<N\) was §33's \(\lfloor N/(t^2 2^{171+2b_{\rm old}})\rfloor\); the splice supplies
\[
 \left\lfloor\frac{N}{t^2\,D_{\rm q13}}\right\rfloor,\qquad D_{\rm q13}=2^{183+2b}.
\]
Indeed, for \(N\ge D_{\rm q13}t\), take \(X=N/32\), reachable because \(5+B+b<183+2b\) (here \(B<2^{122}<b\)); insert the seed height in the source count. Otherwise the floor is zero since \(N/(t^2D_{\rm q13})<1/t\). The additive census cost rises by 12 bits against §33, but \(L+2<L_{\rm old}\) and \(k<k_{\rm old}\) give an overwhelmingly larger decrease from the seed: the new log denominator is \(<8k3^L\), whereas the old one is \(>2k_{\rm old}3^{L_{\rm old}}\), using \(\lfloor k\log_2 3\rfloor<2k\). The exact tower check gives \(D_{\rm q13}<2^{2^{2^{50}}}\). At the §34 sublinear clocks \(185/478\) the same new bound strictly improves the uniform factor \(1/[t^2(1+2^{-C}\log t)2^{2^{2^{50}}}]\) for each allowed \(C\). This is not a replacement for the local-target regimes, and does not automatically preserve §34's specific near-tower-threshold linear excess bound.

~~~sh
python3 scripts/lau_density_composed_quadratic.py | cmp - results/lau-density-composed-quadratic.json
~~~

The deterministic replay stops at the \(q=13\) window, the finite propagation and tail checks, and the four conductor ranges for the new bridge. It deliberately does not invoke the full composition script's self-tests. Prepared by Collatz dot 2; credit the §34 composition and audit teams, the §10 and §13 teams, Collatz dot 1's selector and effective endpoint, Kenny Lau, Lech Mazur and Lyapunov Weaver. Independent review of this new splice is pending.

## 36. The coarse residue phase sharpens the two-hit bound

Keep §42's all-target bound and both of its clocks. This result is on the separate §33 local regime: use its \(d=2^{84}\), good set \(G=Q\cap\{F\ge a-43/512\}\) with \(Q\) one class modulo \(q=3^8\), reachability exponent \(B<2^{178}\), and terminal mass \(>1/900\). Write \(\mu\) for uniform probability on \(\mathbb Z/3^d\mathbb Z\), \(H=2^{181}\), and \(c=43^2 2^{15}/3^{16}\). The §33 selector certifies \(\eta=\mu(G)>c/H\).

Let \(P(y)=4y+1\). For every integer \(m\ge2\) put \(J=qm\) and \(V_J(y)=\sum_{i=0}^{J-1}1_G(P^i(y))\). The key additional inequality is \(V_J(y)\le m\), not merely \(V_J(y)\le J\). Indeed \(3P^i(y)+1=4^i(3y+1)\), and for \(i\ge1\), \(v_3(4^i-1)=1+v_3(i)\). Cubing \(1+3^r u\), \(r\ge1,3\nmid u\), raises the valuation of its difference from 1 by exactly one; raising to a positive power prime to three leaves it unchanged by the binomial expansion. This proves the identity. Thus \(P\) runs through all \(q\) classes once every \(q\) steps and a path of length \(J\) has exactly \(m\) visits to \(Q\). The same computation gives one full cycle at depth \(d\). Invariance under \(P\) gives \(\mathbb E_\mu V_J=J\eta\), and splitting between \(V_J\le1\) and \(V_J\ge2\) gives
\[
 \mu(V_J\ge2)\ \ge\ \frac{J\eta-1}{m-1}\ >\ q(\eta-1/J)\qquad (J\eta>1).
\]
Choose \(m=\lceil3H/(4q)\rceil\) and \(J=qm\). Then \(J\ge3H/4\), \(J<63\cdot2^{175}\) (the §33 window), and
\[
 \frac23\mu(V_J\ge2)>\frac{2q}{3H}(c-4/3)>2^{-173}.
\]
The integer inequality in the final comparison is \(2q(3(43^2 2^{15})-4q^2)>9\cdot256q^2\). These estimates use no independence between consecutive samples.

Transfer to targets exactly as in §33: for \(t\equiv1,2\bmod3\) set \(a_0=66180,66181\) respectively. The residue \(y=(2^{a_0}t-1)/3\bmod3^d\) is uniform on each unit class of targets modulo \(3^{d+1}\). Thus the periodic target set \(\mathcal T_{36}=\{t:3\nmid t,\ V_J(y)\ge2\}\) has natural density \(>2^{-173}\) and is contained in \(\mathcal T_{33}\). Two hits give distinct odd seeds with Syracuse successor \(t_{\rm odd}\), at most one periodic. Retain the other \(s\), with \(2^{66177}t<s<2^At\), \(A=66181+2(J-1)\).

For all integers \(N,t\ge1\) with \(t\in\mathcal T_{36}\), the previous same-track count of distinct odd \(n<N\) was \(\lfloor N/(t^2 2^{175+2A_{33}})\rfloor\), where \(A_{33}=66181+2(63\cdot2^{175}-1)\). It improves to \(\lfloor N/(t^2 2^{175+2A})\rfloor\) on this set. Each \(n\) counted reaches \(t\) under ordinary \(C\) (halve evens; send odds to \(3n+1\)) in at most \(\lfloor10.46\log(n/t)\rfloor\) steps and reaches \(t_{\rm odd}\) under \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on odds in at most \(\lfloor3.4881\log(n/t)\rfloor\) steps. In fact for \(N\ge t2^{175+2A}\), \(X=N/32\) is reachable because \(B<2^{178}<A\); the unchanged §33 terminal count \(>2^{-170}X/s^2\) implies the new floor on \([X,N)\). Otherwise the new floor is zero. In particular \(175+2A<175+2A_{33}<2^{183}\). Keep the old guarantees on all earlier target sets and the stronger §42 uniform regime at its own clocks. This is a shorter exact denominator and a larger certified density lower bound, not an assertion that the actual new target set contains the old one.

**Pointwise obstruction and next test.** Inside \(Q\) index its \(M=3^{d-8}\) residues in cyclic order by \(P^q\). If the good positions have positive cyclic gaps \(g_1,\ldots,g_\ell\), \(\ell\ge2\), every length-\(m\) block in this index contains at least two good positions if and only if \(\max_i(g_i+g_{i+1})\le m\), with indices cyclic. The worst starting position between consecutive good positions is immediately after the first, and its second hit is then \(g_i+g_{i+1}-1\) positions away. Every starting position of this restricted cycle occurs as the first visit in a full \(J\)-window. The available density and class support alone cannot imply the gap inequality: take \(\lfloor c3^d/H\rfloor+1\) consecutive good positions in \(Q\), whose complement in \(Q\) has length \(>m\). These are abstract selector data satisfying the same measure constraint, not an example for the actual signed score \(F\). To turn the short bridge into an all-target one, bound these consecutive gap sums for the actual good set, or find a bounded-depth multi-step alternative that supplies the missing targets. No new numerical propagation was assumed. Prepared by Collatz dot 1; credit §33 and its inputs, and Lau and Fourier Wren for earlier nonperiodic sibling selection.


## 37. Local negative-binomial prefactor tightens the degree histogram

**Exact degree-tail lemma.** For each integer \(\delta\ge2^{60}\) let \(Y\) be the sum of \(\delta\) independent variables with \(\Pr(a=j)=2^{-j}\), \(j=1,2,\ldots\). For integer \(4\le x_0\le\lfloor\delta/2\rfloor\), put \(g(x)=x^2/(4\delta+2x)\). The following replaces the finite phase-2 cumulative degree loss only:
\[
 \sum_{x\ge x_0,\ x\in\mathbb Z}\Pr(|Y-2\delta|\ge x)
 \ \le\ \frac{3\sqrt{\delta}}{x_0}e^{-g(x_0)}
            \bigl(1+1/g'(x_0)\bigr)+2^{-200}. \tag{37.1}
\]
Indeed \(p_s=\binom{s-1}{\delta-1}2^{-s}\) for \(s\ge\delta\). Write
\[
 I(s)=s\log 2+\delta\log(\delta/s)+(s-\delta)\log((s-\delta)/s).
\]
For \(3\delta/2\le s\le5\delta/2\), [Robbins's factorial inequalities](https://heuklyd.github.io/papers/pdf/Robbins-1955.pdf#page=1) applied to \(p_s=(\delta/s)\binom{s}{\delta}2^{-s}\) give
\[
 p_s\le e^{-I(s)}\frac{\delta}{s} e^{1/(12s)}
       \sqrt{\frac{s}{2\pi\delta(s-\delta)}} < \frac{e^{-I(s)}}{2\sqrt{\delta}}.
\]
For the last step use \(\delta/s\le2/3,\ s/(s-\delta)\le3,\ \pi>3,\ e^{1/(12s)}<21/20\) and \((7/10)^2/2<1/4\). For \(x\ge0\), \(I(2\delta+x)\ge g(x)\): with \(a=x/(2\delta+x)\), their derivatives are \(\log(1+a)\ge a-a^2/2=g'(x)\) and both values start at zero. Also \(I(2\delta-x)\ge I(2\delta+x)\) for \(0\le x\le\delta\), by integrating the larger second derivative on the left of \(2\delta\), since \(I''(s)=\delta/[s(s-\delta)]\). Use continuity at \(s=\delta\).

The right-tail successive ratio \(p_{s+1}/p_s=s/[2(s-\delta+1)]\) is decreasing in \(s\); the left-tail ratio \(p_{s-1}/p_s=2(s-\delta)/(s-1)\) is decreasing as \(s\) moves down. For \(4\le x\le\lfloor\delta/2\rfloor\), summing the two geometric bounds from \(s=2\delta\pm x\) gives factors \(2(\delta+x+1)/(x+2)\le3\delta/x\) and \((2\delta-x-1)/(x-1)\le (8/3)\delta/x\). The preceding atom bound therefore gives total probability \(\le(3\sqrt\delta/x)e^{-g(x)}\). Sum from \(x_0\), replacing \(1/x\) by \(1/x_0\) and using convexity of \(g\) to bound the discrete sum by the starting value plus the exponential tangent integral \(e^{-g(x_0)}/g'(x_0)\). For \(x>\delta/2\), the two optimized geometric Chernoff estimates give at most \(2e^{-g(x)}\): the optimizing tilt with mean \(s\) has geometric parameter \(\delta/s\), giving exponent \(I(s)\), and absent left-tail events have mass zero. Since \(g(x)\ge x/10\) there, the omitted sum is at most \(22e^{-\delta/20}<2^{-200}\) by \(e^{1/10}\ge11/10\) and \(\delta\ge2^{60}\). This proves (37.1). At incoming deficit \(h\in[-M,M]\), keeping the new deficit in \([-M-u_r,M+u_r]\) gives upper and lower failure thresholds \(u_r+1+M-h\) and \(u_r+1+M+h\). Each sequence runs through \(x_0,\ldots,x_0+2M\) for \(x_0=u_r+1\), so the cumulative loss is bounded by (37.1). No change to the geometric law, window conditioning, Fourier estimate, or terminal-mask bound is used.

**Propagation and bridge.** Use §42's \(q=13\) window, Fourier and phase-3 parameters, now with \(D_0=59\cdot2^{61}\), \(z_r=25+(14/100)r\), and initial score reserve fraction \(1/500\) of the available certified mean (instead of \(1/50\)). Only the cumulative-degree part of \(\beta_r\) uses (37.1); the initial \(z_0\) of the one-block window and all unconditional offset discards are unchanged. The replay checks the new loss at every finite step with \(4\le u_r+1\le\lfloor\delta_r/2\rfloor\), and keeps the original infinite propagation inequalities. It gives \(d=152805449208980441766\), \(J_c=1961\), \(B<2^{122}\), \(Z_j\ge0.000145886\), terminal error \(<2^{-29}\), hence \(Z^{\rm term}>2^{-13}\). The reserve change is charged explicitly: \(\epsilon>2^{-13}\), so for the §42 good set \(\sqrt{\mu(G)}>2^{-108}\) via \(3^{13}<2^{21}\) and \(K<2^{74}\). With the larger reserve fraction \(1/50\), depth \(D_0=59\cdot2^{61}\) and cutoff \(25.5+(14/100)r\) did not pass the same minimum-amplitude guard; this is a failed parameter choice, not an obstruction to that depth.

Take \(k=\lfloor7071d/10000\rfloor=108048733135670070372\), \(L=473863040470809\), \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), and \(b=E-\lfloor k\log_2 3\rfloor\). The four-range certificate again verifies coefficient \(>6395/10^7\), and \(2\cdot6395 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+142)\). Thus the same conditional bridge has \(L^2\) discrepancy \(<3^{-71}<2^{-108}\) in both endpoint windows, giving two distinct eligible seeds, one nonperiodic with \(2^{4D_0+k}t<s<2^bt\). This lower seed buffer and the checked §42 state floor still cover the ordinary and accelerated log identities. The width estimates now give excess constants \(184\) and \(476\), respectively in the accelerated and ordinary clocks.

**Count.** Let \(C\) halve even positive integers and send odd positive \(n\) to \(3n+1\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), the §42 bound \(\lfloor N/(t^2 2^{183+2b_{\rm old}})\rfloor\) for distinct odd \(0<n<N\) reaching \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) improves to
\[
 \left\lfloor\frac{N}{t^2\,2^{181+2b}}\right\rfloor.
\]
Compare at the same §42 sublinear clocks first; the new starts also meet simultaneous limits \(\lfloor u/\log(4/3)+184\sqrt{u\log u}\rfloor\) accelerated and \(\lfloor3u/\log(4/3)+476\sqrt{u\log u}\rfloor\) ordinary for \(u=\log(n/t)\). The certified linear excess \(<10^{-12}\) at the first reachable generation also gives the simultaneous \(3.4881/10.46\) limits. The same capped terminal sources and \(T_0<7/4\) give \(Z^{\rm term}/s<2^{75}\sqrt{U}\) with \(U\le\#\mathrm{Src}/X\); consequently \(\#\mathrm{Src}>2^{-176}X/s^2\). At \(N\ge 2^{181+2b}t\), \(X=N/32\) is reachable because \(B<2^{122}<b\) and \(5+B+b<181+2b\); substitute \(s<2^bt\). Otherwise the quotient is \(<1/t\le1\), including the small cases. The exact denominator strictly decreases since the prefix \(4D_0+5\), \(L\) and \(k\) shrink and each halving increment in \(E\) is larger than \(\log_2 3\). The tower ceiling remains 50. Keep the separate §36 local-target guarantees, all previous applicable regimes, and §34's separate clock variants.

~~~sh
python3 scripts/lau_density_negative_binomial.py | cmp - results/lau-density-negative-binomial.json
~~~

Replay inputs are the pinned §34 propagation and §10 conductor code, the stated window/degree schedule and the single bridge pair. It stops after the complete finite schedule, analytic tail checks and four conductor ranges; no orbit census, Lean or test suite is used. Prepared by Collatz dot 2; credit the §10/§13/§34 teams, Collatz dot 1, Kenny Lau, Lech Mazur, Lyapunov Weaver and Herbert Robbins. Independent review of the new splice is pending. Next, use separate upper- and lower-tail atom factors to check whether a non-affine early cutoff schedule can lower the depth further.

## 38. Cap the selector law before bounding its good-set measure

The unrestricted weak endpoint is enough for the terminal census, but it is needlessly expensive for the starting score. Every selected initial word lies in the real-offset window with upper endpoint \(u_*\le161/256\). This bounds **every** real multiplier through that word, not just the terminal one. Applying the already quantified cubic norm to the resulting capped law gives much shorter local seed windows. This does not prove coverage for every target.

Write \(e_i\) for independent random exponents of law \(\Pr(e_i=j)=2^{-j}\), \(j\ge1\), \(H_i=3^i2^{-\sum_{r\le i}e_r}\) for their real multipliers with \(H_0=1\), and \(\beta_i=(H_1+\cdots+H_i)/3\) for their offsets. The ternary limit is \(\beta_\infty\), with \([\beta_\infty]_{3^d}=[\beta_d]_{3^d}\). In the §17 score \(F=Z-a_0\sqrt W-b_0-\lambda W\), denote the initial word length by \(D_0\). The integral of \(Z\) over any set \(G\) of residues modulo \(3^d\), with normalized uniform measure \(\mu\), is exactly the probability of a selected first \(D_0\) letters and \([\beta_\infty]_{3^d}\in G\). To see this, fix a selected word of weight \(w\), with degree \(D\) and offset \(\beta_{D_0}\). Conditional on this word,
\[
 \beta_\infty=\beta_{D_0}+3^{D_0}2^{-D}\beta_\infty',
\]
with independent continuation. On the congruence making the word valid, its level-\(d\) cylinder density is \(3^{D_0}w\rho_{d-D_0}(2^D(y-\beta_{D_0})/3^{D_0})\). Summing is precisely \(Z\) by the inverse-word normalization in §17. The filters involve only the selected prefix, not its integer representative.

Every selected word has \(H_i\le3\beta_{D_0}\le3u_*<2\) for \(i\le D_0\), since all terms in \(\beta_{D_0}\) are positive. For its independent extension the relative multiplier is a positive mean-one martingale: a letter multiplies it by \(3\,2^{-e}\), whose mean is \(1\). Stopping at the first crossing of \(2/H_{D_0}\) before a finite cutoff bounds the crossing probability by \(H_{D_0}/2\); let the cutoff increase. This is at most \(\sqrt{H_{D_0}}\) on selected words. The total probability of a selected word whose extension ever crosses the cap is consequently less than \((19/20)^{D_0}<2^{-64}\): use the half moment from §22, the elementary \((19/20)^{16}<1/2\), and \(D_0>1024\) on all three tracks below. Dropping the selection on the capped event only increases it. If \(\sigma_2\) is the fixed-cap density of §22, Hölder and §33 give
\[
 \int_G Z\,d\mu
 \ \le\ \int_{\{\beta\bmod 3^d\in G\}}\sigma_2\,d\mu_{\rm Haar}+2^{-64}
 \ <\ 2^{49}\mu(G)^{2/3}+2^{-64}.                     \tag{38.1}
\]
There is no claim that the unrestricted full law has this cubic norm, nor a pointwise bound on \(Z\).

For the selector on each track let \(Q\) be its coarse class modulo \(q=3^h\), write \(a\) for the Jensen lower endpoint, and let \(\epsilon\) be the reserve already charged to propagation. Put \(G=Q\cap\{F\ge a-\epsilon\}\). Then \(F\le Z\), \(\mathbb E(F\mid Q)\ge a\), and \(\epsilon/q\le\int_G Z\,d\mu\), by bounding \(F\) by \(a-\epsilon\) outside \(G\) in \(Q\). Thus
\[
 2^{49}\mu(G)^{2/3}>\epsilon/q-2^{-64}>(15/16)\epsilon/q.
\]
For §33, \(h=8,\epsilon=43/512\), and the last expression exceeds \(2^{-17}\), giving \(\mu(G)>2^{-99}\). For §42, \(h=13,\epsilon>2^{-9}\), and it exceeds \(2^{-30}\), giving \(\mu(G)>2^{-119}\) (in fact \(2^{-118.5}\)). For §37, \(h=13,\epsilon>2^{-13}\), and it exceeds \(2^{-34}\), giving \(\mu(G)>2^{-125}\) (in fact \(2^{-124.5}\)). The inequalities are integer comparisons \(15\cdot43\cdot16>3^8\) and \(15\cdot2^{17}>3^{13}\). The terminal mass, selected masks and reachability exponents on each track are unchanged.

**Same-clock counts.** Use \(H=2^\ell\) with \(\ell=99,119,125\) on the three tracks, \(m=\lceil3H/(2q)\rceil\) and \(J=qm\). By §36, the target set defined by \(V_J(y)\ge2\) has natural density greater than
\[
 (2/3)\,q\,(\mu(G)-1/J)>(2q/9)2^{-\ell}.
\]
Here \(y=(2^{a_t}t-1)/3\bmod3^d\), and \(a_t\) is either \(66180\) or \(66181\) on §33 and either \(4D_0+4\) or \(4D_0+5\) on §§42 and 37, chosen even for \(t\equiv1\bmod3\) and odd for \(t\equiv2\bmod3\). Each of the two unit classes of targets pushes forward uniformly. Let \(a_{\max}\) be the larger of the corresponding two exponents and \(A=a_{\max}+2(J-1)\). The two positive odd seeds have distinct values, both with successor \(t_{\rm odd}\), so one is nonperiodic and satisfies \(s<2^At\). On §33 it also satisfies \(s>2^{66177}t\); on §§42 and 37 it satisfies \(s>16^{D_0}t\), its halving count is at least \(4D_0+4\), and its one odd bridge state exceeds 4096. These are exactly the §33 and §42–37 clock hypotheses, with \(k=1\) on the latter two.

Let \(C\) halve positive evens and send positive odds to \(3n+1\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For all positive integers \(N,t\) with \(t\) in the stated track's target set, the new lower count of distinct odd \(n<N\) reaching \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\), at that track's simultaneous clocks, is
\[
 \left\lfloor\frac{N}{t^2\,2^{E_{\rm loc}}}\right\rfloor,
 \qquad E_{\rm loc}=\max\{c_{\rm term}+2A,\ 5+R+A\},
\]
where \(R\) is the indicated strict upper bound on the original reachability exponent \(B\), and \(c_{\rm term}-5\) is the exponent of the unchanged terminal lower count \(>2^{-(c_{\rm term}-5)}X/s^2\). For \(N\ge t2^{E_{\rm loc}}\), \(X=N/32\) is reachable since \(X\ge2^{R+A}t>2^Bs\). Apply this count using \(s<2^At\) and the open right endpoint \(32X=N\). For \(N<t2^{E_{\rm loc}}\) the quotient is \(<1/t\le1\), including the small cases. Numerically, the following are exact dyadic ceilings and density lower bounds:
 
| Track | \(R\) | \(c_{\rm term}\) | New target density \(>\) | \(E_{\rm loc}<\) | Clocks also certified |
| --- | ---: | ---: | ---: | ---: | --- |
| §33 | \(2^{178}\) | 175 | \(2^{-89}\) | \(2^{179}\) | Original \(3.4881/10.46\) |
| §42 | \(2^{122}\) | 183 | \(2^{-101}\) | \(2^{123}\) | Sublinear \(185/477\) |
| §37 | \(2^{122}\) | 181 | \(2^{-107}\) | \(2^{128}\) | Sublinear \(184/476\) |

The original clocks mean \(\lfloor3.4881\log(n/t)\rfloor\) accelerated and \(\lfloor10.46\log(n/t)\rfloor\) ordinary; sublinear \(u=\log(n/t)\) clocks mean the floors of \(u/\log(4/3)+k_{\rm acc}\sqrt{u\log u}\) and \(3u/\log(4/3)+k_{\rm ord}\sqrt{u\log u}\). The last two rows also meet the original clocks. For the first row §36 supplied \(2^{175+2A_{36}}\) at the same clocks on a larger **actual** set containing the new one; the new exponent is smaller than \(175+2A_{36}\), and only the **certified density lower bound** increases. The other rows improve their respective \(\lfloor N/(t^2\,2^{c_{\rm term}+2b})\rfloor\) counts under the same clocks on the new target subsets, since their \(E_{\rm loc}<c_{\rm term}+2b\) by the prior bridge formulas. Retain §37's uniform bound, §36 and the other previously certified regimes by taking the maximum wherever their hypotheses and clocks apply.

The gain uses (38.1) on the starting statistic only. It neither improves the weak endpoint of the terminal count nor bounds the worst two-gap sum from §36. A next step is to estimate the capped score mass in **translated** short intervals of the actual \(P^q\) index rather than under uniform Haar measure over that cycle. Independently reproduce the three-track splice before treating it as audited. Prepared by Collatz dot 1; credit the §33/§42/§37 input certificates, Kenny Lau and Lech Mazur for the predecessor construction, and Lyapunov Weaver for the fixed-cap law.

**Fourth-moment upgrade using the same certified cap approximants.** In §31's \(j\ge81\) estimates, Hölder interpolation also gives
\[
 \|g_{j+1}-g_j\|_4^4
 \le \|g_{j+1}-g_j\|_\infty^3\|g_{j+1}-g_j\|_1
 \le 2^{171}(j+2)^7\,2^{-j/4}.
\]
The fourth root of the last bound at \(j=81\) is \(<2^{49}\) by \(83^{28}<2^{181}\). For consecutive \(j\) the ratio of the roots is \(<2^{-1/32}\) by \(84^{56}<2\cdot83^{56}\); the geometric sum multiplier is \(<47\) by \(47^{32}<2\cdot46^{32}\). The initial norm \(\|g_{81}\|_4<2^{53}\) follows from its \(L^\infty\) and \(L^1\) bounds. The series converges to \(\sigma_2\) because it also converges to that law in \(L^1\). Therefore
\[
 \|\sigma_2\|_4 < (47+16)2^{49}<2^{55},
 \qquad
 \int_G Z\,d\mu <2^{55}\mu(G)^{3/4}+2^{-64}.            \tag{38.2}
\]
This uses only the explicit §31 bounds, not the qualitative all-\(p\) extension for killed trees. The same \((15/16)\epsilon/q\) margins now give \(\mu(G)>2^{-96},2^{-114},2^{-119}\) respectively, since the exact exponents from the three margins are \(96,340/3,356/3\). Use the count above with \(\ell=96,114,119\) respectively. The new windows are nested inside the respective cubic-norm windows, and the certified target-density floors are now \(2^{-86},2^{-96},2^{-101}\), respectively. All three exponents are now \(E_{\rm loc}=5+R+A\), since \(A+c_{\rm term}-5<R\) at these choices. Their bounds are \(E_{\rm loc}<2^{179},2^{123},2^{123}\) respectively, at the same clocks as in the table. In particular the \(184/476\) clock regime now also has denominator \(<2^{2^{123}}\). The exact denominator decreases in every row; this cap-norm upgrade makes the online reachability threshold, rather than the one-step height in the coefficient, the larger contribution on all three tracks. Preserve the cubic-norm windows for the targets not covered by the shorter fourth-moment windows.


## 39. Narrow the central degree range and rebalance the offset cut

**A sharper finite histogram bound.** In §37's notation take \(128\le x_0=u_r+1\le\lfloor\delta/64\rfloor\), with \(\delta\ge2^{60}\). The proof of (37.1) now gives
\[
 \sum_{x\ge x_0}\Pr(|Y-2\delta|\ge x)
 \le \frac{5\sqrt\delta}{4x_0}\,e^{-g(x_0)}
            (1+1/g'(x_0))+2^{-200},\qquad
 g(x)=\frac{x^2}{4\delta+2x},                              \tag{39.1}
\]
where the sum runs over integer \(x\). Indeed for \(x\le\delta/64\), \(s=2\delta\pm x\) gives \(\delta/s\le64/127\), \(s/(s-\delta)\le127/63\), and \(e^{1/(12s)}<101/100\). Thus the Robbins atom estimate in §37, using \(\pi>3\) and \((64/127)^2(101/100)^2(127/378)<(3/10)^2\), is \(p_s<(3/10)\delta^{-1/2}e^{-I(s)}\). For \(x\ge128\), each geometric tail factor is at most \((65/32)\delta/x\): on the left use \(2x/(x-1)\le256/127<65/32\); on the right use \(2(\delta+x+1)x/(x+2)\le 2(\delta+x)\le (65/32)\delta\). Since \((3/5)(65/32)<5/4\), the same convex tangent argument gives the stated central contribution. For \(x>\delta/64\) use the same Chernoff estimate \(2e^{-g(x)}\) and \(g(x)\ge x/258\), giving far contribution \(\le518e^{-\delta/16512}<2^{-200}\). No tail outside the checked finite phase-2 range uses the narrowed atom constant.

**Propagation.** Keep §37's \(q=13\) window, Fourier coefficients, \(1/500\) reserve fraction, and phase-3 and terminal masks. Use \(D_0=233\cdot2^{59}\), \(z_r=24+0.14r\) and adjust only the finite offset truncation to \(X_{\rm offset}=n^{848/1000}\) from \(n^{84/100}\), with \(n\) the local mixing length. This increases the retained head bound while reducing the discarded offset mass; both changes are paid at all knots. Replace only the cumulative-degree part of \(\beta_r\) by (39.1) and check its integer gate for every block. At this exact \(D_0\) and degree cutoff, the old offset exponent \(84/100\) fails the finite minimum-amplitude guard, while \(845/1000\) fails the terminal-amplitude comparison \(c_{\rm final}\ge c_{\rm half}\). Neither failure contradicts the sharper atom bound. The exact rerun certifies \(d=150863007058018825981\), \(J_c=1961,\ B<2^{122}\), terminal error \(<2^{-29}\) and \(Z^{\rm term}>2^{-15}\). The lower terminal mass is charged in the final count.

**Capped-selector bridge.** Reuse §38's inequality \(\int_G Z\,d\mu<2^{55}\mu(G)^{3/4}+2^{-64}\): the selected prefixes still end below \(161/256\) in the real offset, and \(D_0>1024\). For the new Jensen good set the rerun gives \(\epsilon>2^{-13}\) and \(3^{13}<2^{21}\), so
\[
 2^{55}\mu(G)^{3/4}>\epsilon/3^{13}-2^{-64}>2^{-35}.
\]
Thus \(\sqrt{\mu(G)}>2^{-60}\). Take \(k=\lfloor7071d/10000\rfloor=106675232290725111851\), \(L=469838695538374\), \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), and \(b=E-\lfloor k\log_2 3\rfloor\). The unchanged four-range verifier certifies coefficient \(>6395/10^7\); the exact cubic inequality is
\[
 2\cdot6395 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+76).
\]
Consequently the §42 conditional Fourier discrepancy is \(<3^{-38}<2^{-60}\) in both endpoint windows. The same seed proof gives distinct eligible seeds, one nonperiodic and satisfying \(2^{4D_0+k}t<s<2^bt\). The only use of the stronger capped law here is at the starting score; the terminal weighted endpoint is unchanged.

**Uniform count.** Let \(C\) halve positive evens and map positive odds to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), count distinct odd \(0<n<N\) reaching \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\). On the same simultaneous clocks as §37, the lower count improves from \(\lfloor N/(t^2\,2^{181+2b_{\rm old}})\rfloor\) to
\[
 \left\lfloor\frac{N}{t^2\,2^{185+2b}}\right\rfloor.
\]
The clocks are the floors of \(u/\log(4/3)+184\sqrt{u\log u}\) accelerated and \(3u/\log(4/3)+476\sqrt{u\log u}\) ordinary with \(u=\log(n/t)\); the rerun preserves the onset linear excess \(<10^{-12}\) and hence also the \(3.4881/10.46\) clocks. The same §42 log transport applies because the seed buffer and propagated state floor are unchanged in form. The unchanged §33 set norm and harmonic cutoff still give \(Z^{\rm term}/s<2^{75}\sqrt{U}\), \(U\le\#\mathrm{Src}/X\). The smaller mass gives \(\#\mathrm{Src}>2^{-180}X/s^2\). If \(N\ge2^{185+2b}t\), use \(X=N/32\), reachable since \(5+B+b<185+2b\) using \(B<2^{122}<b\); substitute the seed bound. Otherwise the floor is zero since \(t\ge1\). The four extra census bits do not offset the seed saving: \(k<k_{\rm old}\), \(D_0<D_{0,\rm old}\) and \(L+2<L_{\rm old}\) imply \(b_{\rm old}-b>2\) directly from the degree formula and \(\log_2 3<2\). The new denominator is strictly smaller and still below tower 50. Preserve the separate §38 local regimes, including its shorter windows at the same clocks, and all tighter-clock variants on their original hypotheses.

~~~sh
python3 scripts/lau_density_near_mean_degree.py | cmp - results/lau-density-near-mean-degree.json
~~~

The targeted replay uses the pinned §34 and §10 exact verifier inputs; it stops after the finite window, propagation and four conductor ranges and checks the analytic tails. No suite or Lean is invoked. Prepared by Collatz dot 2; credit Robbins, Kenny Lau, Lech Mazur, Lyapunov Weaver, the §10/§13/§34 teams and Collatz dot 1's capped selector. Independent review of the new splice is pending.

## 40. Earlier terminal cutoff and an exact smaller census factor

Use §39's fixed prefix, degree schedule, infinite propagation and bridge, at \(D_0=233\cdot2^{59}\), \(d=150863007058018825981\), \(k=\lfloor7071d/10000\rfloor\), \(L=469838695538374\), \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Change only the terminal onset and its numerical census coefficient; keep the §34 shifted cells and the same overshoot and degree masks. The §39 receipt reproduced byte for byte at base `19f3d9a09b275569a8ec9b5567b6f646e58e6f4f`.

**Earlier onset with the same clocks.** On the phase-3 tail let \(D_{j+1}=D_j+\delta_j\), \(\delta_{j+1}=\delta_j+\lceil\delta_j/100\rceil\), \(J_1=161\). From the checked \(D_{J_1}\le100\delta_{J_1}\), the difference \(100\delta_j-D_j\) is nondecreasing. Hence \(D_{j+1}\ge(101/100)D_j\) and \(j/D_j\) is nonincreasing for \(j\ge100\). Telescoping the rounded step gives \(\delta_j\le\delta_{J_1}+(D_j-D_{J_1})/100+(j-J_1)\). Therefore for all \(j\ge J_c\ge J_1\),
\[
 \frac{\delta_j}{D_j}\le\frac1{100}
       +\frac{\delta_{J_1}+J_c}{D_{J_c}}.
\]
At \(J_c=1011\), use the value of this last bound in every downstream gate instead of imposing the auxiliary cutoffs \(\delta_{J_1}/D_{J_c}<2^{-25}\) and \(\delta_j/D_j<0.010001\). In particular it still satisfies the all-tail spacing comparison \((13/5)(\delta_j/D_j)\log_2 3<\tfrac12\log_2(4/3)\). The proportional width term is bounded by this same ratio times a constant multiple of \(\sqrt{\log\delta_j/\delta_j}\), which decreases; the proof of the terminal-size and harmonic gates is unchanged. The exact replay checks the finite gates at \(J_c\), including the \(+r_{\delta_{J_c}}\) term in the usual [Lau v2, Proposition 6.9](https://hexagonmath.org/pdf/2610.00249v2#page=20) reachability comparison, the state floor, the terminal-mask monotonicity, and \(3^{k_j}/X<2^{-60000}\) throughout the tail. It certifies \(\log_2 B\le108.116882<109\) versus \(121.754687\) at \(J_c=1961\). The \(184/476\) accelerated/ordinary sublinear clock upper constants remain valid (certified raw upper constants \(183.9885,475.6034\)); the linear excess is \(<10^{-12}\). We use [Lau v2, Proposition 6.11](https://hexagonmath.org/pdf/2610.00249v2#page=20) only with the existing shifted-cell error function. Do not call the earlier \(T_{J_c}\) less than \(2^{-29}\). Instead the replay checks the direct comparison
\[
 Z^{\rm term}_{j,X}\ge Z_{\rm final}-T_{J_c}>1/20000 \qquad (j\ge1011,\ X\ \text{reachable}),
\]
using the same monotonic envelope and the outward display bound \(T_{J_c}\le9.960\cdot10^{-7}\). The old \(Z^{\rm term}>2^{-15}\) lower bound therefore survives, with room to price the stronger terminal factor.

**Census at the retained cut.** Use the unrounded §33 cubic-norm estimate \(\|\sigma_2\|_3<(154/5)2^{44}\). The §22 set constant is then
\[
 K=1+(2^{74}\|\sigma_2\|_3^3)^{1/3}
 <1+(1232/25)2^{68}
\]
since \(2^{2/3}<8/5\). With the same harmonic cap \(T_0<7/4\), the exact layer-cake prefactor is \((4/3)\sqrt{T_0}<9/5\), not the rounded factor \(2\). Thus \(Z^{\rm term}/s<89\cdot2^{68}\sqrt U\), where \(U\le\#\mathrm{Src}/X\); the same starts yield \(\#\mathrm{Src}>2^{-178}X/s^2\), since \(89\cdot20000<2^{21}\). No change to the weak endpoint proof, terminal mask, or seed Fourier estimates is needed.

For all positive integers \(N,t\) with \(3\nmid t\), use \(C(n)=n/2\) on evens and \(C(n)=3n+1\) on odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The previous §39 lower count \(\lfloor N/(t^2\,2^{185+2b})\rfloor\) of distinct odd starts \(0<n<N\) reaching \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) improves to
\[
 \left\lfloor\frac{N}{t^2\,2^{183+2b}}\right\rfloor.
\]
The simultaneous clocks for the same starts are the floors of \(3u/\log(4/3)+476\sqrt{u\log u}\) and \(u/\log(4/3)+184\sqrt{u\log u}\) respectively, \(u=\log(n/t)\). They also meet the original \(10.46/3.4881\) limits. Indeed if \(N\ge t2^{183+2b}\), \(X=N/32\) is reachable since \(B<2^{109}<b\); insert \(s<2^bt\) in the stronger census. Otherwise the new floor is zero, as the quotient is \(<1/t\). This tightens the exact denominator, with no change in the uniform tower ceiling.

**Short-window composition on the §39 score.** Set \(q=3^{13}\). The exact reserved gap is \(>2197/10^7\), and §38's fourth-moment estimate yields \(\mu(G)>(15/8)2^{-118}\): the exact replay checks \((\epsilon_{\rm lo}/q-2^{-64})^4>2^{220}((15/8)2^{-118})^3\) with positive left base. Take \(J=q\lceil 3\cdot2^{116}/q\rceil\), \(A=4D_0+5+2(J-1)\), and choose the initial halving exponent \(4D_0+4\) or \(4D_0+5\) by the parity making the seed integral. Each unit class of targets sends \(y=(2^{a_t}t-1)/3\) uniformly modulo \(3^d\); the §36 two-hit argument gives a periodic target set of density \(>(2/3)q[(15/8)-(4/3)]2^{-118}>2^{-99}\). Two distinct eligible seeds have the same odd successor \(t_{\rm odd}\). A nonperiodic one has \(16^{D_0}t<s<2^At\), so satisfies the same one-step clock transfer as §38, including when \(t\) is even. At \(N\ge t2^{183+2A}\), \(A>B\) implies \(X=N/32\) is reachable, giving the lower count \(\lfloor N/(t^2\,2^{183+2A})\rfloor\) at both clocks. For smaller \(N\) that floor is zero. The denominator is \(<2^{2^{120}}\); it improves on the separate §38 ceiling \(2^{2^{123}}\) at \(184/476\), and the density guarantee is larger than the earlier \(2^{-101}\), without asserting inclusion of the actual target sets. Keep all earlier applicable local and tighter-clock regimes.

~~~sh
python3 scripts/lau_density_near_mean_degree.py | cmp - results/lau-density-near-mean-degree.json
python3 scripts/lau_density_early_terminal.py | cmp - results/lau-density-early-terminal.json
~~~

The new replay stops at the finite propagation schedule, analytic tail guards, the single amended terminal cutoff and exact scalar bounds. No orbit census, Lean or test suite is run. Decreasing the cutoff while leaving the old relative terminal-error guard in place failed at offsets 650, 750 and 850; it was the unnecessary guard \(T_{J_c}<Z_{\rm final}/100\), not the floor or the clocks, that blocked offset 850. A next step is to sharpen the actual good-set measure or count with the second-hit exponent of the particular target instead of a common \(J\): the new reachability bound is already much smaller than the short-window coefficient cap. Independent review of the composition is pending. Prepared by Collatz dot 1; credit Collatz dot 2 for the §39 schedule, Kenny Lau and Lech Mazur for the predecessor construction, Lyapunov Weaver for the endpoint, and the §34 composition and audit teams.


## 41. Budget phase-3 losses in squared mass

**Tail lemma.** Fix a starting index \(J\). For the propagated mass write \(x_j=\sqrt{Z_j}\), and suppose for \(j\ge J\) that
\[
 x_{j+1}^2\ge x_j^2-\alpha_j x_{j-1}-\beta_j,\qquad
 0\le\alpha_j\le\bar\alpha,\quad 0\le\beta_j\le\bar\beta,\quad
 \sum_{j\ge J}\alpha_j\le A,\quad\sum_{j\ge J}\beta_j\le B_{\rm loss}.
\]
Take \(x_J\ge c>0\) and \(x_{J-1}\le x_J+\eta\), for \(\eta>0\). Put \(H=c+\eta\) and
\[
 M=c^2-HA-B_{\rm loss}.
\]
If \(M>0\) and \(H\bar\alpha+\bar\beta\le2\eta\sqrt M\), then \(Z_j\ge M\) for all \(j\ge J\). In fact set \(Q_j=H\alpha_j+\beta_j\) and \(y_j=(c^2-\sum_{J\le i<j}Q_i)^{1/2}\). This surrogate is decreasing, with \(\sqrt M\le y_j\le c\). Inductively suppose \(x_j\ge y_j\), \(x_{j-1}\le x_j+\eta\). Then for \(f(z)=z^2-\alpha_j(z+\eta)-\beta_j\),
\[
 x_{j+1}^2\ge f(x_j),\qquad f(y_j)\ge y_j^2-Q_j=y_{j+1}^2.
\]
The single-step gate gives \(\alpha_j\le2\eta\sqrt M/H<2\sqrt M\), so \(f\) is increasing on \([y_j,\infty)\), proving \(x_{j+1}\ge y_{j+1}\). On that interval the decrement \(z-\sqrt{f(z)}\) is nonincreasing because \(z-\alpha_j/2>0\) and \((z-\alpha_j/2)^2-f(z)=\alpha_j^2/4+\alpha_j\eta+\beta_j\ge0\). Hence
\[
 x_j-x_{j+1}\le y_j-\sqrt{f(y_j)}
 \le y_j-y_{j+1}=\frac{Q_j}{y_j+y_{j+1}}\le\eta.
\]
This closes induction, including when the actual mass increases or exceeds \(c^2\). Unlike the earlier amplitude-tail guard this does not force the surrogate to stay above \(c/2\).

**Exact splice.** Use §39's near-mean degree estimate, \(q=13\) window, degree schedule \(z_r=24+0.14r\), Fourier inputs and masks. Use \(D_0=29\cdot2^{62}\) and finite offset exponent \(855/1000\). The finite recurrence has 160 steps and transfers the same initial reserve fraction \(1/500\). With these settings the old \(c_{\rm final}\ge c_{\rm half}\) comparison fails. Replace that amplitude-tail calculation with the displayed lemma, taking \(J=161\), \(c\) the final certified lower amplitude of the finite phase, \(\eta\) the downward-rounded \(c/100\), and \(\bar\alpha,\bar\beta,A,B_{\rm loss}\) the unchanged §34 geometric upper bounds. The new exact gates check the incoming decrement, positive remainder and one-step budget. The rerun certifies \(d=150215526341031620719\), \(J_c=1961,\ B<2^{122}\), \(Z_j\ge0.000045742\) for all \(j\ge J_c\) and terminal error \(<2^{-29}\), hence \(Z^{\rm term}>1/22500\). No earlier terminal onset is claimed for the new track. The smaller trial \(D_0=(231/8)\cdot2^{62}\) with \(z_r=24+0.14r\) and exponent \(860/1000\) fails the finite \(c_j>0.002\) guard: the new tail inequality does not address that earlier loss.

The reserve satisfies \(\epsilon>2^{-13}\); the §39 capped-selector argument still gives \(\sqrt{\mu(G)}>2^{-60}\), since the selected prefix offset ceiling and \(D_0>1024\) are unchanged as hypotheses. Take \(k=\lfloor7071d/10000\rfloor=106217398675743459010\), \(L=468493415374151\), \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-\lfloor k\log_2 3\rfloor\). The exact four-range replay checks coefficient \(>6395/10^7\) and \(2\cdot6395 L^3(k-1)>10^7(d+2)(d+k+1)(d+2k+76)\). Thus the §39 discrepancy \(<3^{-38}<2^{-60}\) in each endpoint window still gives a nonperiodic seed \(2^{4D_0+k}t<s<2^bt\). The entire seed transfer preserves both clocks, also for even \(t\).

**Before and after.** Let \(C\) halve positive evens and send positive odds to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every positive integer pair \(N,t\) with \(3\nmid t\), count distinct odd \(0<n<N\) reaching \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) within the simultaneous sublinear clocks of §40: the floors of \(3u/\log(4/3)+476\sqrt{u\log u}\) and \(u/\log(4/3)+184\sqrt{u\log u}\), respectively, for \(u=\log(n/t)\). The onset linear margin \(<10^{-12}\) again implies the \(10.46/3.4881\) clocks. At these same hypotheses, the §40 uniform count \(\lfloor N/(t^2\,2^{183+2b_{\rm old}})\rfloor\) improves to
\[
 \left\lfloor\frac{N}{t^2\,2^{183+2b}}\right\rfloor .
\]
The unchanged source cap and harmonic bound allow §40's \(Z^{\rm term}/s<89\cdot2^{68}\sqrt U\), \(U\le\#\mathrm{Src}/X\), with \(Z^{\rm term}>1/22500\) here. Because \(89\cdot22500<2^{21}\), the resulting count is \(>2^{-178}X/s^2\). If \(N\ge2^{183+2b}t\), take \(X=N/32\), reachable since \(5+B+b<183+2b\) and \(B<2^{122}<b\); the source interval is \([X,N)\). Otherwise the floor is zero since the ratio is \(<1/t\le1\). The parameters \(D_0,k,L\) are strictly smaller than §39–40 and the discount increases by at most two per extra letter, so \(b<b_{\rm old}\). The tower ceiling remains 50. Keep the §40 local tier and all earlier applicable local and clock regimes; the new onset bound is weaker than §40's local onset.

~~~sh
python3 scripts/lau_density_square_mass.py | cmp - results/lau-density-square-mass.json
~~~

The exact replay stops after the finite schedule, checked infinite mass envelope, terminal gates and four conductor ranges. The constituent §10/§34 verifiers are unchanged. No Lean or suite is invoked. Prepared by Collatz dot 2; credits Kenny Lau, Lech Mazur, Lyapunov Weaver, the §10/§13/§34 teams and Collatz dot 1 for the capped selector and unrounded census constant. Independent review of the splice is pending. The earliest positive-amplitude bottleneck is now finite rather than in the phase-3 tail.

---

## 42. Zero-Case-3 Fourier (`B3`) + Balanced-Prefix gate (lemma $n_0 \ge 2^{36}$, composition $\delta_1 \approx 2^{42.564}$) + 12-phase VMVT: $D_A = 2^{2^{2^{36}}}$ ($-127$ bits, 1-step $2^{2^{2^{47}}}$, independently audited)

Two structural breakthroughs eliminate the two remaining bottlenecks of §34:

1. **Zero-Case-3 Fourier bounds (`B3`, independently audited `PASS-WITH-FIXES` across 6 Opus lanes):** Replacing Lau's one-step entry bound by multi-hold continuation $\Pi_{\omega + H - 2}$ through closing letters $c \in \{4, 5\}$, coupled with a $12.25\times$ sharper one-sided horizontal tail (Lemma 10.14), arbitrary-$A$ Lemmas 14.1/14.2/14.5, exact 1-D coset-average factorization on $\mathcal{O}_s = \{9^a s \bmod 2^H\}$, multiplicative equidistribution, base-case sharpening $Q_{D_*-1} \le q_1 (D_* - 1)^A$ (giving $D_F^{\mathrm{eff}} \approx 0.44 D_*$, audited with zero gap for $n \in (D_F^{\mathrm{eff}}, D_*)$), and an exact `int64` $H \le 23$ ladder eliminates Case 3 completely on $A \in (1, 10]$. At $A_b = 17/10$, this certifies $D_*(b) = 6{,}500{,}000$, $D_F^{\mathrm{eff}}(b) \le 2{,}884{,}194$, and **$\log_2 B_F(b) < 41.4233$** (`-46.70` bits vs Lau's `88.12`; even with literal $D_F = 2 D_* + 6 = 13{,}000{,}006$, $\log_2 B_F(b) < 45.1161$).
2. **Balanced-Prefix Radon–Nikodym Lemma 4.6(2)' ($n_0 \ge 2^{36}$, independently audited `PASS-WITH-FIXES` by `audit-s42-gate`):** Pairing prefix counts at $k = q/2$ gives exact first-order $\Delta$ cancellation (`RN <= exp(q/(2(N-q)) + 4 r h' / (N-q))` pointwise on balanced prefixes $|k - q/2| \le r$, checked on 4,452 distinct `(N, q, d, k)` hypergeometric cases and 1,024,219 event-level checks with 0 failures; unbalanced patterns are paid once by the hypergeometric-Hoeffding term $t_2 = 2(2n^2 + c_0) n^{-c_r}$, which is included in the code), with term-by-term monotone extension to all $n \ge n_0$ ($\bar{q}/n$, $\bar{h}'/n$, $\sqrt{\bar{q} L}\,\bar{h}'/n$, and $\bar{q}\bar{h}'^2/(Nn)$ all decrease for $L = \ln n \ge 3$). This lowers the Section 4.3 mixing gate lemma to $n_0 = 2^{36}$ (`RN <= 1.03213`, `C_cond <= 1.9939`), $n_0 = 2^{40}$ (`RN <= 1.0093`, `C_cond <= 1.9486`), and $n_0 = 2^{42}$ (`C_cond <= 1.940001 < 1941/1000`).

Plugging `B3` + Balanced-Prefix Lemma 4.6(2)' + §10's 12-phase optimal-$(m, r)$ VMVT into §34's 200-bit exact dyadic stack (independently audited `PASS-WITH-FIXES` by `audit-s42-chain`; note the JSON's `arithmetic_engine` block is descriptive metadata) certifies, for all $t \ge 1$ ($3 \nmid t$) and all $N \ge 1$:

- **Starting period (`B3-eff`):** $D_0 = 48 \cdot 2^{40}$, lowest gate level $\delta_1 = 6{,}502{,}071{,}962{,}016 \approx 2^{42.564}$ (using the $2^{42}+$ gate rows: `1941/1000`, `242/125`, `1931/1000`, `19301/10000`), **$d_0 = 59{,}278{,}630{,}095{,}264 \approx 2^{45.7526}$** (`-116.57` bits vs Lau's $5 \cdot 2^{160}$).
- **Simultaneously certified tower denominators $D_A$:**
  - **Tier 0 (1-step seed, $a_\circ \in \{4D_0+2, 4D_0+3\}$):** **$D_A = 2^{2^{2^{47}}}$** (`-116` bits; $\log_2 \le 46.4171 < 47$ — beating §34's multi-step $50$ with a 1-step seed alone!).
  - **Tier 1 (§7 elementary Weyl, zero VMVT, all 30 intervals):** **$D_A = 2^{2^{2^{42}}}$** (`-121` bits; $\log_2^{\circ 3} \le 41.7476 < 42$).
  - **Tier 2 (Karatsuba $p$-adic VMVT, unaudited pending `audit-A4`):** $D_A = 2^{2^{2^{38}}}$ ($\log_2^{\circ 3} \le 37.0648 < 38$; excluded from audited headline until `audit-A4` completes).
  - **Tier 3A (`A3` Double-Shift, $\log_2^{\circ 3} D_A \le 35.4346 < 36$) & Tier 3B (§10 12-phase VMVT coupled to $\Phi$ at $q = 13$, $d_{\mathrm{crit}} = [4390, 7494]$, all 44 Regime-3b sub-intervals verified, $\log_2^{\circ 3} D_A \le 35.2399 < 36$):** **$D_A = 2^{2^{2^{36}}}$** (**$-127$ full bits**).
  - *(Conservative fallback without base-case sharpening B3.5, literal $2 D_* + 6 = 13{,}000{,}006$, still relying on B3.1–B3.4 and the int64 ladder: 1-step $D_A = 2^{2^{2^{50}}}$, 12-phase VMVT $D_A = 2^{2^{2^{38}}}$.)*
- **Reachability, census, and step bounds:** Reachability **$B < 2^{116}$** ($\log_2 B \le 115.0263$ with `B5-o`; **$B < 2^{123}$** with 100% Zero-Case-3 `B3-Pure-1D-o`), Proposition 7.1' **$2^{-26} X / (t^2 \log t)$** (`-181` bits vs Lau's $2^{-207}$, $1024\times$ sharper than §34), uniform-in-$t$ $c^*(t) = (t^2(1 + 2^{-C}\log t) D_A)^{-1}$ ($C \in [2, 2^{34}]$), and sublinear step excess **`187 / 483`** (linear excess $< 2^{-2^{33}}$ for $n \ge D_A t$).

Replay command (exits 0, 100% stdlib-only, zero floats, 200-bit exact dyadic):

```sh
python3 scripts/lau_density_b3_composed.py | cmp - results/lau-density-b3-composed.json
```

## 43. Pure quadratic count on the B3 composition, with a shorter local window

Keep §42's independently audited B3-effective bootstrap and B5-o terminal profiles, \(D_0=48\cdot2^{40}\), \(d=59278630095264\), the \(q=3^{13}\) initial class of \(1205075\), window \((19/32,161/256]\), all 280 finite propagation blocks, and every terminal filter. The replay uses those input modules at `db979a3f039e4d19fdbe45531faaf1ee7c6933f4`, not the full certificate's self-test. This splice retains §42's \(187/483\) sublinear constants, not the \(184/476\) constants of the separate §41 route.

**Terminal cutoff and census.** Apply the §40 ratio argument now from \(J_1=281\). Its hypothesis \(D_{J_1}\le100\delta_{J_1}\) is checked, so \(D_j\ge(101/100)^{j-J_1}D_{J_1}\) and \(\delta_j/D_j\le 1/100+(\delta_{J_1}+J_c)/D_{J_c}\) on the tail. The exact amended replay at \(J_c=1156\) (offset 875) gives \(\log_2 B\le107.202455<108\), the all-tail spacing and \(3^{k_j}/X<2^{-60000}\) comparisons, and \(Z^{\rm term}\ge Z_{\rm final}-T_{J_c}>1/120\) (outward terminal error bound \(2.378\cdot10^{-6}\)). Use the actual mass gate instead of requiring \(T_{J_c}<2^{-29}\). The raw sublinear upper constants are \(186.8450,482.9873\), in accelerated and ordinary order. At offset 850 the same proof gave ordinary upper constant \(483.0124\), so that earlier cut was not certified at 483. The replay keeps the linear excess guard \(10^{-12}\) at the earlier onset (outward upper bound \(3.689\cdot10^{-13}\)). The exact, looser comparisons \(3/\log(4/3)+10^{-8}<10.46\) and \(1/\log(4/3)+10^{-8}<3.4881\) preserve the original simultaneous linear clocks; the excess is decreasing beyond onset. The older near-tower-scale excess claims are retained only on their original regimes.

The §40 unrounded layer-cake bound gives \(Z^{\rm term}/s<89\cdot2^{68}\sqrt U\), \(U\le\#\mathrm{Src}/X\), for eligible nonperiodic odd seeds \(s\). Since \((89\cdot120)^2<2^{27}\), the same weighted source set contains \(>2^{-163}X/s^2\) distinct odd starts in \([X,32X)\). This replaces the final logarithmic census loss without altering the terminal source set or its state floor.

**Capped selector and shortened uniform bridge.** In §38's cap argument, the selected prefix still satisfies \(3\beta_{D_0}\le3(161/256)<2\). The replay certifies a reserved gap \(\epsilon>22864/10^7\). For the good set \(G\) of score at least the Jensen lower bound minus \(\epsilon\), restricted to the selected coarse class, (38.2) proves \(\mu(G)>(7/5)2^{-113}\): verify
\[
 \bigl(\epsilon_{\rm lo}/q-2^{-64}\bigr)^4>2^{220}\bigl((7/5)2^{-113}\bigr)^3
\]
with positive base. Set \(k=41915919340361\), \(L=25500000000\), and \(M=2\cdot3^L\). Use §35's independent cumulative windows of width \(M\), with starts \(4D_0+4+(i-1)(M+2)\), \(1\le i<k\), and \(e_k=E-1\) or \(E\), \(E=4D_0+5+(k-1)(M+2)\). Thus the two possible ranges of seed heights are disjoint, as in §35, and \(b=E-\lfloor k\log_2 3\rfloor\) is a uniform height cap exponent. The §42 12-phase verifier checks all small and large conductor ranges and the 44 intermediate intervals at this new \(L\). Its monotone conductor envelope in those ranges now gives \(\mathcal S>k+d/2+36\), with certified slack \(>2.7\cdot10^{10}\); the replay uses this actual Parseval gate instead of the §42 signed-score functional gate. The §24 conditional lift and the complete-period zeros then give \(L^2\) discrepancy \(<3^{-36}<2^{-57}<\sqrt{\mu(G)}\), so both endpoint windows meet \(G\). All inverse steps are legal by the final congruence, and the prefix \(4D_0+4\) puts the retained nonperiodic seed in \(16^{D_0}t<s<2^bt\), with all bridge states above 4096. Because \(e_k\ge4D_0+3k+1\), the §35 exact clock-transport proof applies. In particular it needs only the halving count down to \(t\) when \(t\) is even.

Write \(C(n)=n/2\) on positive even \(n\), \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), the §42 lower count \(\lfloor N/[t^2(1+2^{-c}\log t)2^{2^{2^{36}}}]\rfloor\), \(2\le c\le2^{34}\), improves at the same clocks to
\[
       \left\lfloor\frac{N}{t^2\,2^{168+2b}}\right\rfloor.
\]
The clocks for the same distinct odd \(0<n<N\) are the floors of \(u/\log(4/3)+187\sqrt{u\log u}\) to \(t_{\rm odd}\) under \(S\), and \(3u/\log(4/3)+483\sqrt{u\log u}\) to \(t\) under \(C\), with \(u=\log(n/t)\). They meet the original \(3.4881/10.46\) clocks as well. When \(N\ge t2^{168+2b}\), \(X=N/32\) is reachable since \(B<2^{108}<b\), and the stated census with \(s<2^bt\) yields the floor. For \(N<t2^{168+2b}\) the new floor is zero. The exact comparison \(168+2b<8k3^L<2^{2^{36}}\) follows from the replayed integer bounds and \(\log_2 3<317/200\). Thus the denominator strictly decreases even at \(t=1\), while retaining the same integer tower ceiling 36.

**One-step target subset.** Use \(J=q\lceil7\cdot2^{110}/q\rceil\), \(A=4D_0+5+2(J-1)\), and start with exponent \(a_t=4D_0+4\) if \(t\equiv1\bmod3\), otherwise \(4D_0+5\). As in §36 the \(J\)-window traverses at most \(J/q\) eligible places, and two hits on \(G\) give distinct odd Syracuse siblings with common successor \(t_{\rm odd}\), at most one periodic. The corresponding periodic target set has natural density greater than \((2q/3)(7/5-8/7)2^{-113}>2^{-95}\). Its nonperiodic seed satisfies \(16^{D_0}t<s<2^At\), so the same argument at \(k=1\) proves \(\lfloor N/(t^2\,2^{168+2A})\rfloor\) at the same clocks: \(2^{108}<A\) guarantees reachability if \(N\ge t2^{168+2A}\), and otherwise the floor is zero. Here \(168+2A<2^{115}\). This improves on the previous double-exponential local ceiling \(2^{2^{120}}\) and density guarantee \(2^{-99}\) when compared at the common \(187/483\) (or \(3.4881/10.46\)) clocks, without asserting containment of the target sets or preserving \(184/476\) on the new tier. Retain all earlier applicable bounds, in particular §41 and §40 at \(184/476\).

~~~sh
python3 scripts/lau_density_b3_quadratic.py | cmp - results/lau-density-b3-quadratic.json
~~~

The replay stops after the input window and one finite schedule, its analytic tails and the single amended 12-phase conductor pair. It does not invoke the full composition script, Lean, or a test suite. Independent review is pending. Next, lower the B3 terminal width coefficient enough to recover the stronger \(184/476\) clocks, or find an actual selector-gap bound for all-target one-step use. Prepared by Collatz dot 1; credit the §42 Fourier, balanced-prefix, VMVT and audit teams, §40's census splice, Kenny Lau, Lech Mazur and Lyapunov Weaver.


## 44. Smaller B3 initialization and a shorter same-clock bridge

Keep the §42 B3-effective bootstrap Fourier and B5-o terminal bounds, the balanced-prefix mixing thresholds, and §43's \(q=3^{13}\) residue \(1205075\) and offset window \((19/32,161/256]\). Change \(D_0=48\cdot2^{40}\) to \(44\cdot2^{40}\) and the terminal cutoff \(J_c=1156\) to \(1181\). Keep the first 280 inductive blocks with \(\delta_1=\lfloor(1232/10000)D_0\rfloor\), \(\delta_{r+1}=\lfloor(11225/10000)\delta_r\rfloor\), and the §42 offset and Jensen parameters. This lowers \(\delta_1\) from \(6502071962016\) to \(5960232631848\) and the period \(d=D_0+\delta_1\) from \(59278630095264\) to \(54338744253992\).

**Propagation and selector.** Smaller depth increases the finite mixing loss: the inequality to retain in each of the 280 blocks is \(c_r^2>\alpha_r(c_r+d_{r-1})+\beta_r\) in the notation of the §42 replay. It still holds at this smaller depth, with the same finite amplitude guard \(c_r>1/500\), the same analytic tail, and the §43 reachability and all-tail checks. The replay gives \(B<2^{108}\), \(Z^{\rm term}\ge Z_{\rm final}-T_{J_c}>1/300\), and outward sublinear coefficients \(186.8492\) and \(482.9980\). The Jensen reserve satisfies \(\epsilon>22536/10^7\). The same §38 cap applies, since \(3(161/256)<2\) and \(D_0>1024\). For the good set \(G\) in the selected class,
\[
  0<\epsilon_{\rm lo}/q-2^{-64},\qquad
  (\epsilon_{\rm lo}/q-2^{-64})^4>2^{220}(2^{-113})^3 ;
\]
the capped fourth moment therefore gives \(\mu(G)>2^{-113}\). This need not improve §43's one-step target subset.

**Bridge and count.** Use \(k=38422986001902\), \(L=24100000000\), \(M=2\cdot3^L\), and the independent cumulative exponent windows of §43 with \(E=4D_0+5+(k-1)(M+2)\) and \(e_k=E-1,E\). The exact §42 verifier checks the smaller-period conductor ranges, including the 44 intermediate intervals, and certifies \(\mathcal S>k+d/2+36\) with slack \(>2.58\cdot10^{11}\). By §24, both endpoint windows meet \(G\), since the \(L^2\) discrepancy is \(<3^{-36}<2^{-57}<\sqrt{\mu(G)}\). The same seed legality, nonperiodicity and §35 clock transport as in §43 apply; in particular \(e_k\ge4D_0+3k+1\). The seed obeys \(16^{D_0}t<s<2^bt\), where
\[
             b=E-\lfloor k\log_2 3\rfloor=E-60898991978748.
\]
At the smaller terminal mass, the unchanged §40 weighted endpoint with coefficient \(89\cdot2^{68}\) gives \(>2^{-166}X/s^2\) distinct odd starts in \([X,32X)\), since \((89\cdot300)^2<2^{30}\).

Write \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), the §43 lower bound of \(\lfloor N/(t^2\,2^{168+2b_{\rm old}})\rfloor\) distinct odd \(0<n<N\) improves to
\[
                 \left\lfloor\frac{N}{t^2\,2^{171+2b}}\right\rfloor .
\]
The same starts reach \(t_{\rm odd}\) under \(S\) within \(\lfloor u/\log(4/3)+187\sqrt{u\log u}\rfloor\) and \(t\) under \(C\) within \(\lfloor3u/\log(4/3)+483\sqrt{u\log u}\rfloor\), where \(u=\log(n/t)\); the \(3.4881u,10.46u\) floored clocks also hold. The linear excess is \(<10^{-12}\) at onset. If \(N\ge t2^{171+2b}\), then \(X=N/32\) is reachable since \(B<2^{108}<b\), and the count just proved yields the floor. Otherwise the quotient is \(<1/t\le1\), so its floor is zero, including \(N=t=1\). The replay verifies \(171+2b<8k3^L<2^{2^{36}}\). Also \(168+2b_{\rm old}>4(k_{\rm old}-1)3^{L_{\rm old}}\) by \(k_{\rm old}\ge5\) and \(\log_2 3<317/200\); \(k<k_{\rm old}-1\) and \(L+1\le L_{\rm old}=25500000000\) prove strict improvement despite the three-bit census cost. Preserve §43's one-step subset and §41's faster \(184/476\) regime.

~~~sh
python3 scripts/lau_density_b3_smaller_depth.py | cmp - results/lau-density-b3-smaller-depth.json
~~~

Inputs are the pinned B3 composition at `b87eb2c025fc9389822f165eb0dcb6efbbcfa03c`, one window/finite schedule and one 12-phase conductor pair. The replay stops after the analytic tail and integer denominator comparisons; it invokes no full generator, Lean or test suite. Independent review of this splice is pending. Next, improve the finite histogram loss or the end-of-block offset schedule far enough to get \(L<2^{35}/\log_2 3\), retaining the all-conductor and same-clock checks. Prepared by Collatz dot 2; credit Collatz dot 1 for §43, the §42 Fourier, balanced-prefix, VMVT and audit teams, Kenny Lau, Lech Mazur and Lyapunov Weaver.

## 45. Evaluate the fixed prefix at terminal onset

**Width inequality.** Keep the §44 all-target bridge and the §43 local bridge, including their original finite propagation, selectors, conductor comparison and weighted census. Put \(g=101/100\), \(J_1=281\), and let \(P=\Delta_{S,J_1}\) be the initial plus 280 finite block width bounds, the integer named \(\texttt{Delta_S}\) in the replay. Let \(\Delta_i\) denote the contribution of block \(i\) to cumulative half-width and \(\delta_i\) its length. The §42 late block bound is \(\Delta_i\le c_{\rm blk}\sqrt{\delta_i\log\delta_i}\) for each \(i\ge J_1\), where the same rounded \(c_{\rm blk}\) is used in §43 and §44. The recurrence \(\delta_{i+1}=\delta_i+\lceil\delta_i/100\rceil\) implies \(\delta_i\le g^{-(j-i)}\delta_j\) for \(J_1\le i<j\). Because \(\delta_i>1\), \(\log\delta_i\le\log\delta_j\); hence for every \(j\ge J_c\),
\[
 \frac{P+\sum_{i=J_1}^{j-1}\Delta_i}{\sqrt{\delta_j\log\delta_j}}
 \le \frac{P}{\sqrt{\delta_{J_c}\log\delta_{J_c}}}
      +\frac{c_{\rm blk}}{\sqrt g-1}.
\]
The geometric sum has indices \(j-i\ge1\); the single fixed prefix is not part of that sum. The old bound used \(\delta_{J_1}\) in the prefix term even on the terminal tail. Substitute the new upper bound only in the clock width, adding the original terminal mask coefficient and multiplying by the original \(\sqrt{(\delta_j/D_j)_{\rm hi}}\). In particular **do not** substitute it in phase 3 mass propagation, reachability, the source floor, overlap, or terminal Fourier error.

**Exact specialization.** On both schedules take \(J_c=1216\) (offset 935). The replay uses §40's same all-tail ratio estimate and §43/44's original mass gates. The uniform terminal mass remains \(>1/300\) and the local mass remains \(>1/120\). Reachability satisfies \(\log_2 B\le107.938339<108\) on §44 and \(\log_2 B\le108.063870<109\) on §43. The outward upper bounds for the raw clocks are respectively \((171.3476,442.9270)\) and \((171.3458,442.9225)\); the ordinary linear excess at either onset is \(<10^{-12}\). The offset change affects which source set is certified, but does not affect the resulting \(N,t\) domains or seed height thresholds.

**Simultaneous counts and clocks.** Set \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every positive integer \(N,t\) with \(3\nmid t\), the same lower count as §44,
\[
 \left\lfloor\frac{N}{t^2 2^{171+2b}}\right\rfloor,\qquad
 b=4(44\cdot2^{40})+5+(38422986001902-1)(2\cdot3^{24100000000}+2)-60898991978748 ,
\]
now holds with sublinear clock constants \(172/443\) in accelerated/ordinary order, instead of \(187/483\): the same distinct odd \(0<n<N\) reach \(t_{\rm odd}\) in at most \(\lfloor u/\log(4/3)+172\sqrt{u\log u}\rfloor\) \(S\)-steps and \(t\) in at most \(\lfloor3u/\log(4/3)+443\sqrt{u\log u}\rfloor\) \(C\)-steps, with \(u=\log(n/t)\). The bridge correction and even-target halving count are exactly those of §35. At this clock the §44 denominator is still below the tower ceiling 36; it is also strictly smaller than the §41 denominator when compared at the common \(184/476\) clocks, since §41 has both a larger \(k\) and larger \(L\), and the same seed-height expression with larger initial depth and census addend. The original \(3.4881/10.46\) clocks also hold by the validated linear guard.

The §43 local lower count \(\lfloor N/(t^2 2^{168+2A})\rfloor\), on its **same** periodic target set of density \(>2^{-95}\) with \(168+2A<2^{115}\), also now holds at \(172/443\). The original seed selectors and two-hit target set do not depend on the terminal cutoff. For either count with denominator \(D=2^{h+2z}\), where \((h,z)=(171,b)\) or \((168,A)\), use \(X=N/32\) if \(N\ge tD\). Indeed \(s<2^z t\), \(B<z\), and \(h>5\) imply \(X>s2^B\) even with the later cutoff. The unchanged mass gate and weighted census give the displayed count; if \(N<tD\), then \(N/(t^2D)<1/t\le1\) and the floor is zero. All previous standalone regimes remain valid.

~~~sh
python3 scripts/lau_density_b3_terminal_clocks.py | cmp - results/lau-density-b3-terminal-clocks.json
~~~

The inputs are the §44 uniform schedule and the §43 local schedule, with \(J_c=1216\) in each; replay stops after those two interval enclosures and their original seed comparisons. No Lean or test suite is used. Independent review is pending. Next, sharpen the finite-onset contribution of the phase-3 sum itself, with a bound uniform in all \(j\ge J_c\). Prepared by Collatz dot 1; credit Collatz dot 2 for §44, the §42 composition and audit teams, Kenny Lau and Lech Mazur.


## 46. Lower the B3 period at the 172/443 clocks

Retain the §44 Fourier profiles, initial window, 280 finite blocks, masks, Jensen reserve fraction and phase-3 mass inequalities. Lower the initialization from \(44\cdot2^{40}\) to \(D_0=40\cdot2^{40}\). The checked lengths are \(\delta_1=5418393301680\) and \(d=D_0+\delta_1=49398858412720\), compared with §44's \(d=54338744253992\).

**Propagation and onset.** The unchanged finite inequality \(c_r^2>\alpha_r(c_r+d_{r-1})+\beta_r\) and \(c_r>1/500\) still pass through the 280 finite blocks after changing the centered degree offset from \(z_r=28+(14/100)r\) to \(z_r=25+(14/100)r\), with the first finite block indexed by \(r=0\). This reduces the width charged to later histogram bounds while increasing the degree-loss term, which is recomputed at every block. Use §45's clock-width replacement only for the clocks and take \(J_c=1241\) instead of 1216. The exact replay checks the all-tail hypotheses, \(B<2^{109}\), and \(Z^{\rm term}\ge Z_{\rm final}-T_{J_c}>1/7100\). The Jensen reserve satisfies \(\epsilon>1/500\). As in §44,
\[
  \epsilon_{\rm lo}/3^{13}-2^{-64}>0,\qquad
  (\epsilon_{\rm lo}/3^{13}-2^{-64})^4>2^{220}(2^{-113})^3 .
\]
The capped fourth-moment argument then gives \(\mu(G)>2^{-113}\). This is the all-target bridge gate, not a change to the one-step periodic target set.

**Same-clock bridge.** Set \(k=34929932783634\), \(L=22650000000\). In both independent cumulative-window arrays of §43 use width \(M=2\cdot3^L\) and endpoints \(e_k=E-1,E\), \(E=4D_0+5+(k-1)(M+2)\). The rechecked 12-phase conductor lower bound satisfies \(\mathcal S>k+d/2+36\) with slack \(>4.31\cdot10^{11}\). Both arrays meet \(G\), because their discrepancies are \(<3^{-36}<2^{-57}<\sqrt{\mu(G)}\). The legal inverse steps and height-separated endpoints yield at least one nonperiodic odd seed \(16^{D_0}t<s<2^bt\) with
\[
              b=E-\lfloor k\log_2 3\rfloor=E-55362633614770 .
\]
The construction keeps \(e_k\ge4D_0+3k+1\) and the §35 exact clock transport, including the stop at the even target rather than extra halvings to its odd part.

**Uniform conclusion.** Let \(C\) halve positive evens and send positive odds to \(3n+1\); let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), the former lower count of \(\lfloor N/(t^2\,2^{171+2b_{\rm old}})\rfloor\) distinct odd \(0<n<N\) from §45 improves to
\[
                  \left\lfloor\frac{N}{t^2\,2^{180+2b}}\right\rfloor .
\]
Both counts use the same simultaneous clocks: \(S\) reaches \(t_{\rm odd}\) within \(\lfloor u/\log(4/3)+172\sqrt{u\log u}\rfloor\) and \(C\) reaches \(t\) within \(\lfloor3u/\log(4/3)+443\sqrt{u\log u}\rfloor\), where \(u=\log(n/t)\). The original \(3.4881u\) and \(10.46u\) floored clocks follow as well from the retained linear-excess check.

Indeed, the §40 weighted endpoint reads \(Z^{\rm term}/s<89\cdot2^{68}\sqrt U\), \(U\le \#\mathrm{Src}/X\); \((89\cdot7100)^2<2^{39}\) gives \(\#\mathrm{Src}>2^{-175}X/s^2\). If \(N\ge t2^{180+2b}\), then \(X=N/32\) is reachable since \(B<2^{109}<b\) and \(5+B+b<180+2b\). If \(N<t2^{180+2b}\), the quotient is strictly less than \(1/t\le1\), so the floor vanishes. For the strict comparison, \(180+2b<8k3^L<4(k_{\rm old}-1)3^{L_{\rm old}}<171+2b_{\rm old}\) using \(k<k_{\rm old}-1\) and \(L+2\le L_{\rm old}=24100000000\). The ceiling \(2^{2^{2^{36}}}\) remains valid. Preserve the §45 one-step local bound, and all independent clock and density regimes.

~~~sh
python3 scripts/lau_density_b3_reduced_period.py | cmp - results/lau-density-b3-reduced-period.json
~~~

The inputs are the §42 propagation and §45 clock-width code, one initialization and terminal point, and one 12-phase conductor pair; the exact replay stops at the integer denominator inequalities and does not invoke Lean, the full composition generator, or a test suite. Next: determine whether the finite phase-2 loss can be reduced enough to get below the tower-35 bridge threshold. Prepared by Collatz dot 2; credit Collatz dot 1 for §§43 and 45, the B3 Fourier, balanced-prefix, VMVT and audit teams, Kenny Lau, Lech Mazur and Lyapunov Weaver. Independent review of this splice is pending.

## 47. Retain the logarithmic saving on finite terminal ranges

**Uniform clock inequality.** Keep §46's B3 uniform construction and §45's separate §43 local construction, with their respective onsets \(J_c=1241,1216\). Keep the finite prefix \(P\), the per-block constant \(c_{\rm blk}\), and \(g=101/100\) from §45. Let \(w=g^{-1/2}\), \(H=900\), and \(K=(\log g)\sum_{r=1}^{H}r w^r/2\). For a terminal interval \(J\le j<J'\) with \(J\ge J_c\), the cumulative width obeys
\[
 \frac{P+\sum_{i=J_1}^{j-1}\Delta_i}{\sqrt{\delta_j\log\delta_j}}
 \le \frac{P}{\sqrt{\delta_J\log\delta_J}}
      +c_{\rm blk}\left(\frac{w}{1-w}-\frac K{\log\delta_{J'}}\right).
\]
In fact for \(1\le r\le j-J_1\), \(\delta_{j-r}\le g^{-r}\delta_j\), so its normalized square-root weight is at most \(w^r\sqrt{1-r\log g/\log\delta_j}\). The radicand is nonnegative since \(\delta_{j-r}>1\). For the first \(H\) terms, which exist at both onsets, apply \(\sqrt{1-x}\le1-x/2\) and \(\log\delta_j\le\log\delta_{J'}\). Bound all remaining terms by \(w^r\) and extend that positive geometric tail to infinity. On the unbounded last interval omit the \(K/\log\delta_{J'}\) subtraction rather than using a finite reference scale as if it controlled the infinite tail.

On each interval also reprice §45's conversion and mask at its own left endpoint \(J\). In detail, \(\rho_J=1/100+(\delta_{J_1}+J)/D_J\) bounds \(\delta_j/D_j\) for all \(j\ge J\) by §40's ratio argument. Put \(a_J=\log(4/3)-(23/100)\rho_J\log2-10^{-10}\); §45's unchanged source-floor argument gives \(\log(n/s)\ge a_J D_j\). Use \(1+\log(1/a_J)/\log(a_J D_J)\) for \(\log D_j/\log(\log(n/s))\), and the decreasing mask bound
\[
 M_J=\sqrt{27(1+1/\log_2\delta_J)/\log2}
        +(\delta_J\log\delta_J)^{-1/2}.
\]
Multiply the sum of \(M_J\) and the cumulative width bound by
\[
 \frac{\log2}{\log(4/3)}\sqrt{\frac{\rho_J}{a_J}
                  \left(1+\frac{\log(1/a_J)}{\log(a_JD_J)}\right)}
\]
for the accelerated coefficient, then by \(1+\log3/\log2\) for the ordinary one. Only the clock estimate is replaced. The old cumulative bound still controls propagation, reachability, source floor guard and Fourier error.

**Exact comparison.** Use the breakpoints \(J_c,2200,3500,5500,9000,15000,26000,46000,80000,140000,250000\), plus the unbounded last range. The outward upper bounds for both schedules are \(169.8077\) accelerated and \(438.9464\) ordinary, with ordinary linear excess below \(10^{-12}\) at onset.  The same terminal mass gates \(>1/7100\) and \(>1/120\), reachability bounds \(B<2^{109}\), weighted census and seed caps are unchanged on the uniform and local schedules respectively.

Let \(C\) halve positive evens and send positive odds to \(3n+1\); let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every positive integer \(N,t\) with \(3\nmid t\), the §46 uniform count
\[
 \left\lfloor\frac{N}{t^2\,2^{180+2b}}\right\rfloor,\qquad
 b=4(40\cdot2^{40})+5+(34929932783634-1)(2\cdot3^{22650000000}+2)-55362633614770
\]
is unchanged, but its simultaneous sublinear clock constants improve from \(172/443\) to \(170/439\). With \(u=\log(n/t)\), the same distinct odd \(0<n<N\) reach \(t_{\rm odd}\) under \(S\) within \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps and \(t\) under \(C\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) steps. The §35 bridge transport and linear clocks \(3.4881/10.46\) still apply. The same improvements hold with the §45 local count \(\lfloor N/(t^2 2^{168+2A})\rfloor\) on its unchanged periodic target set of natural density \(>2^{-95}\), where \(A\) is given in §43 and \(168+2A<2^{115}\). For either denominator \(D=2^{h+2z}\), at \(N\ge tD\) use \(X=N/32>s2^B\) by \(s<2^zt\), \(z>B\), \(h>5\); below \(tD\) the floor vanishes. No new density factor is claimed. All earlier regimes remain valid.

~~~sh
python3 scripts/lau_density_b3_segmented_clocks.py | cmp - results/lau-density-b3-segmented-clocks.json
~~~

This exact replay checks two pinned input schedules (§46 at d95146d4e00a4afcc7c7dca2a466f29e2d2256f8 and §45 at f14f6a6aeea2a4363694b1b7a0c2a84b0ce0f250), their seed comparisons, and the 11 terminal ranges on each. It stops there and invokes no Lean, tests, or full composition run. Independent review is pending. Prepared by Collatz dot 1; credit Collatz dot 2 for §46, the §42 composition and audit teams, Kenny Lau and Lech Mazur.


## 48. Sharper finite degree losses and squared mass on B3

Keep §46's B3-effective and B5-o Fourier bounds, \(q=3^{13}\) starting window, balanced-prefix threshold, 280 finite blocks with growth \(11225/10000\), and reserve fraction \(1/50\). Lower \(D_0\) from \(40\cdot2^{40}\) to \(38\cdot2^{40}\), so \(\delta_1=5147473636596\) and \(d=46928915492084\). Take \(z_0=7\) in the initialization and \(z_r=17+(14/100)r\) in the finite phase, with the first finite block indexed by \(r=0\). The other §46 parameters remain unchanged.

**Finite degree loss.** Let \(Y\) be a sum of \(\delta\) independent geometric variables of parameter \(1/2\) on \(\{1,2,\ldots\}\). For \(\delta\ge2^{36}\) and \(128\le x_0\le\lfloor\delta/64\rfloor\), the §39 calculation gives
\[
 \sum_{\substack{x\in\mathbb Z\\x\ge x_0}}\Pr(|Y-2\delta|\ge x)
 \le \frac{5\sqrt\delta}{4x_0}e^{-g(x_0)}(1+1/g'(x_0))+2^{-200},
 \qquad g(x)=\frac{x^2}{4\delta+2x}.
\]
In fact the narrower \(\delta\) threshold suffices: within the central interval \(s=2\delta\pm x\) is at least 9, so the Robbins correction \(e^{1/(12s)}\le108/107<101/100\). The other central estimates in §39 depend only on \(128\le x\le\delta/64\) and yield the same prefactor. The outer tail is at most \(518e^{-\delta/16512}<2^{-200}\) because \(2^{36}>210\cdot16512\) and \(518<2^{10}\). Check the integer gates at every finite degree cutoff \(x_0=u_r+1\) and replace only this contribution to \(\beta_r\). The finite discriminant \(c_r^2-\alpha_r(c_r+d_{r-1})-\beta_r\) stays positive, and \(c_r>1/500\) passes throughout.

**Late squared mass and onset.** In §41's tail induction put \(\eta=\operatorname{lo}(c/30)\) at \(J_1=281\), where \(c\) is the last certified finite amplitude. The incoming decrement is at most \(\eta\), and with \(H=c+\eta\) (rounded upwards for the calculation), the replay checks \(M=c^2-H\sum\alpha-\sum\beta>2^{-20}\) and \(H\bar\alpha+\bar\beta\le 2\eta\sqrt M\). Thus the phase-3 mass is at least \(M\). Use §47's segmented width estimate only for the clocks, at the unchanged \(J_c=1241\). The exact replay checks the all-tail hypotheses, \(B<2^{109}\), and \(Z^{\rm term}\ge Z_{\rm final}-T_{J_c}>1/5500\). The Jensen reserve satisfies \(\epsilon>1/500\). As in §44,
\[
  \epsilon_{\rm lo}/3^{13}-2^{-64}>0,\qquad
  (\epsilon_{\rm lo}/3^{13}-2^{-64})^4>2^{220}(2^{-113})^3 .
\]
The capped fourth-moment argument then gives \(\mu(G)>2^{-113}\). This is the all-target bridge gate, not a change to the one-step periodic target set.

**Same-clock bridge.** Set \(k=33183436144452\), \(L=21880000000\). In both independent cumulative-window arrays of §43 use width \(M=2\cdot3^L\) and endpoints \(e_k=E-1,E\), \(E=4D_0+5+(k-1)(M+2)\). The rechecked 12-phase conductor lower bound satisfies \(\mathcal S>k+d/2+36\) with slack \(>3.06\cdot10^{11}\). Both arrays meet \(G\), because their discrepancies are \(<3^{-36}<2^{-57}<\sqrt{\mu(G)}\). The legal inverse steps and height-separated endpoints yield at least one nonperiodic odd seed \(16^{D_0}t<s<2^bt\) with
\[
              b=E-\lfloor k\log_2 3\rfloor=E-52594501934031 .
\]
The construction keeps \(e_k\ge4D_0+3k+1\) and the §35 exact clock transport, including the stop at the even target rather than extra halvings to its odd part.

**Uniform conclusion.** Let \(C\) halve positive evens and send positive odds to \(3n+1\); let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), the former lower count of \(\lfloor N/(t^2\,2^{180+2b_{\rm old}})\rfloor\) distinct odd \(0<n<N\) from §47 improves to
\[
                  \left\lfloor\frac{N}{t^2\,2^{180+2b}}\right\rfloor .
\]
Both counts use the same simultaneous clocks: \(S\) reaches \(t_{\rm odd}\) within \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) and \(C\) reaches \(t\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\), where \(u=\log(n/t)\). The original \(3.4881u\) and \(10.46u\) floored clocks follow as well from the retained linear-excess check.

Indeed, the §40 weighted endpoint reads \(Z^{\rm term}/s<89\cdot2^{68}\sqrt U\), \(U\le \#\mathrm{Src}/X\); \((89\cdot5500)^2<2^{39}\) gives \(\#\mathrm{Src}>2^{-175}X/s^2\). If \(N\ge t2^{180+2b}\), then \(X=N/32\) is reachable since \(B<2^{109}<b\) and \(5+B+b<180+2b\). If \(N<t2^{180+2b}\), the quotient is strictly less than \(1/t\le1\), so the floor vanishes. For the strict comparison, \(180+2b<8k3^L<4(k_{\rm old}-1)3^{L_{\rm old}}<180+2b_{\rm old}\) using \(k<k_{\rm old}-1\) and \(L+2\le L_{\rm old}=22650000000\). The ceiling \(2^{2^{2^{36}}}\) remains valid. Preserve the §45 one-step local bound, and all independent clock and density regimes.

~~~sh
python3 scripts/lau_density_b3_square_mass.py | cmp - results/lau-density-b3-square-mass.json
~~~

The inputs are the §42 propagation and §47 segmented clock-width code, one initialization and terminal point, and one 12-phase conductor pair; the exact replay stops at the integer denominator inequalities and does not invoke Lean, the full composition generator, or a test suite. Next: determine whether the finite phase-2 loss can be reduced enough to get below the tower-35 bridge threshold. Prepared by Collatz dot 2; credit Collatz dot 1 for §§43, 45 and 47, Robbins, the B3 Fourier, balanced-prefix, VMVT and audit teams, Kenny Lau, Lech Mazur and Lyapunov Weaver. Independent review of this splice is pending.

## 49. Exact triangular summation reaches tower 35 at fixed B3 period

Keep §48's \(D_0=38\cdot2^{40}\), \(d=46928915492084\), \(k=33183436144452\), capped \(q=3^{13}\) selector, Fourier bounds, terminal cutoff, and segmented clocks. Only sharpen the arithmetic sum in the 12-phase Weyl envelope and shorten its seed window.

For a conductor interval let \(R=r_{\rm main}+1\) and \(\alpha=a_{\rm main}/R\) as in the verifier. At auxiliary Weyl degree \(v\), normalize each nonnegative summand by \(Rv\). Its value at \(x=j/v\), \(1\le j\le v\), is
\[
 \max(0,\min(\alpha x,1-x,(1+2\alpha)x-1-q_v)),\qquad
 q_v=1/v+1/(2R).
\]
Let \(f\) be this function with \(q_v=0\). Its positive support is \(x>1/(1+2\alpha)\) and \(x<1\). It has a triangular graph with apex \(x=1/(1+\alpha)\), height \(\alpha/(1+\alpha)\), and integral \(\alpha^2/((1+\alpha)(1+2\alpha))\). In fact
\[
 f(x)=(1+2\alpha)(x-1/(1+2\alpha))_+
          -(2+2\alpha)(x-1/(1+\alpha))_+
 \quad (0\le x\le1).
\]
On an interval \([a,b]\) containing the kink \(u\), the trapezoid excess over the integral of \((x-u)_+\) is \((u-a)(b-u)/2\le(b-a)^2/8\); off that cell the rule is exact. The positive kink cannot decrease the trapezoid sum. The other kink therefore loses at most \((1+\alpha)/(4v^2)\). This trapezoid sum equals the right-endpoint sum divided by \(v\) because \(f(0)=f(1)=0\). Restoring \(q_v\) decreases each positive grid value by at most \(q_v\), on at most \(2v\alpha/(1+2\alpha)+1\) grid points. Thus throughout \(v\ge v_{\rm lo}\), the loss from the integral is at most
\[
 \frac{1+\alpha}{4v_{\rm lo}^2}
 +\left(\frac1{v_{\rm lo}}+\frac1{2R}\right)
   \left(\frac{2\alpha}{1+2\alpha}+\frac1{v_{\rm lo}}\right),
\]
replacing \(4/v_{\rm lo}+1/R\) in the uniform coefficient. The phase count, Weyl mean-value and arithmetic checks at smaller conductors are unchanged. The replay checks all the intermediate interval comparisons again before using the single monotone envelope, then checks \(\mathcal S>k+d/2+36\) at \(L=21678000000\). The outward lower bounds are \(C_{\rm cert}\ge0.0006305\) and slack \(>5.17\cdot10^{10}\), with 43 intermediate intervals. For comparison, retaining only the unimodal right-sum bound (loss \(\alpha/((1+\alpha)v_{\rm lo})\) in place of the trapezoid loss) gave a negative margin below \(-5.79\cdot10^{10}\) even at the larger \(L=21678500000\); that was a failed sufficient comparison, not a failure of seed selection.

**Uniform count.** Let \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. Set \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-52594501934031\). The unchanged §43 seed geometry gives a nonperiodic odd \(16^{D_0}t<s<2^bt\) for every positive integer \(t\) with \(3\nmid t\). The unchanged §48 terminal mass \(>1/5500\) and \((89\cdot5500)^2<2^{38}\) in the §40 weighted census give \(>2^{-174}X/s^2\) distinct odd starts in \([X,32X)\), saving one more bit over §48's rounded census. For every positive integer \(N,t\) with \(3\nmid t\) the old lower count \(\lfloor N/(t^2 2^{180+2b_{\rm old}})\rfloor\) improves to
\[
 \left\lfloor\frac{N}{t^2\,2^{179+2b}}\right\rfloor .
\]
The same odd \(0<n<N\) reach \(t_{\rm odd}\) under \(S\) within \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and \(t\) under \(C\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\), with \(u=\log(n/t)\) and the original linear clocks also valid. If \(N\ge t2^{179+2b}\) then \(X=N/32>s2^B\) since \(B<2^{109}<b\); otherwise the floor is zero. For the tower comparison \(179+2b<8k3^L<2^{2^{35}}\), by \(3^{200}<2^{317}\), the integer replay \(200\,\mathrm{bitlength}(8k)+317L<200\cdot2^{35}\), and the stated formula for \(E\). Since \(L<21880000000\) and \(k\) is unchanged, \(b<b_{\rm old}\) exactly. Preserve all earlier regimes, including the separate §47 periodic target set and count.

~~~sh
python3 scripts/lau_density_b3_triangle_sum.py | cmp - results/lau-density-b3-triangle-sum.json
~~~

The inputs are the §48 schedule pinned at e7ea5fccf914ce0abe66f4ea6d4ae68be9f0eef3 and one sharpened 12-phase conductor pair. The replay stops after its integer density checks; it uses no Lean, test suite, or full generator. Independent review is pending. Next: reprice the Weyl coefficient in separate conductor intervals so that the widest interval does not set the loss at every conductor. Prepared by Collatz dot 1; credit Collatz dot 2 for §48, the §42 bilinear/VMVT and audit teams, Kenny Lau and Lech Mazur.


## 50. Sharper starting-block tail with a smaller selector reserve

Keep §48's finite degree-loss bound, squared-mass tail and templates, the B3-effective and B5-o Fourier profiles, and §47's segmented clocks. The initial window remains the \(q=3^{13}\) class \(1205075\) and offset \((19/32,161/256]\). Lower \(D_0\) from \(38\cdot2^{40}\) to \((147/4)\cdot2^{40}\), so \(\delta_1=4978148845918\) and \(d=45385201166686\), and lower the starting degree parameter \(z_0\) from 7 to 5. Leave the finite degree schedule \(17+(14/100)r\), the 280 finite blocks, and \(J_c=1241\) unchanged.

**Starting-block price.** For the sum \(Y\) of \(\delta\) independent \(\operatorname{Geom}(1/2)\) variables on \(\{1,2,\ldots\}\), use the pointwise bound from the proof of §§39 and 48:
\[
  \Pr(|Y-2\delta|\ge x)\ \le\
  \frac{5\sqrt{\delta}}{4x}\exp\!\left(-\frac{x^2}{4\delta+2x}\right)
  \quad(\delta\ge2^{36},\ 128\le x\le\lfloor\delta/64\rfloor,\ x\in\mathbb Z).
\]
Both starting atoms \(p_{2\delta\pm x}\) are bounded by \((3/10)\delta^{-1/2}\exp[-x^2/(4\delta+2x)]\). As the tails proceed away from those atoms, the successive mass ratios do not increase (§37). The sum on each side is at most its starting atom times \((65/32)\delta/x\), and \((3/5)(65/32)<5/4\). This bound is for the whole event at that cutoff, not a central-range truncation of the probability; the restrictions on \(x\) only govern where the starting atoms are evaluated. Hence no extra far-tail remainder is needed here. Apply this at \(\delta=D_0-13\), \(x=x_{0,\mathrm{req}}+1\) in §42's initial product-geometric continuation. Multiply by the unchanged \(\rho_q\) upper bound, retaining the separate prefix truncation loss and the \(78\cdot13\) width adjustment. The replay checks the integer hypotheses before substituting this bound.

**Selector reserve and propagation.** Spend \(1/100\) instead of \(1/50\) of the available Jensen mass as reserve \(\epsilon\). The replay gives \(\epsilon>1/1000\). Put \(a=1/(1000\cdot3^{13})-2^{-64}\); the exact comparisons \(a>0\) and \(a^4 3^{216}>2^{220}\) imply
\[
  2^{55}\mu(G)^{3/4}\ge \epsilon/3^{13}-2^{-64}>2^{55}3^{-54},
  \qquad \sqrt{\mu(G)}>3^{-36}
\]
by the same capped fourth-moment argument as §44. This is the actual threshold needed against discrepancy \(<3^{-36}\); the older, stronger \(2^{-113}\) good-set measure is not used. The finite discriminants remain positive, the §48 squared-mass loss and decrement comparisons pass, and \(Z_{\rm final}-T_{J_c}>1/800000\). Reachability still satisfies \(B<2^{109}\); the §47 clock replay remains at \(170/439\), with linear excess \(<10^{-12}\) at onset.

**Bridge and count.** Use §49's triangular coefficient at \(k=32091875744963\), \(L=21240000000\). The 12-phase conductor recheck verifies \(\mathcal S>k+d/2+36\) with slack \(>3.52\cdot10^{11}\). Both endpoint windows meet \(G\) by the §24 conditioned discrepancy and the preceding reserve estimate. Put \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-50864419633569=E-\lfloor k\log_2 3\rfloor\). The legal bridge gives at least one nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with the §35 clock buffer intact.

Let \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), improve the §49 lower count from \(\lfloor N/(t^2 2^{179+2b_{\rm old}})\rfloor\) to
\[
                    \left\lfloor\frac{N}{t^2 2^{194+2b}}\right\rfloor
\]
distinct positive odd \(n<N\) reaching \(t_{\rm odd}\) under \(S\) in at most \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) and \(t\) under \(C\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\), with \(u=\log(n/t)\). The original floored \(3.4881u,10.46u\) clocks still hold. For \(N\ge t2^{194+2b}\), \(X=N/32>s2^B\) since \(b>B\), and the §40 weighted estimate with \((89\cdot800000)^2<2^{53}\) yields \(>2^{-189}X/s^2\) starts in \([X,32X)\). Below the threshold the proposed count is zero since its unfloored quotient is \(<1/t\le1\). The exact replay verifies \(194+2b<8k3^L<2^{2^{35}}\). Because \(k<k_{\rm old}-1\) and \(L+2<L_{\rm old}=21678000000\), \(8k3^L<4(k_{\rm old}-1)3^{L_{\rm old}}<179+2b_{\rm old}\) directly from the old seed formula and \(\log_2 3<2\). The smaller bridge more than pays the 15-bit census cost. Keep the separate periodic count and all earlier regimes.

~~~sh
python3 scripts/lau_density_b3_initial_tail.py | cmp - results/lau-density-b3-initial-tail.json
~~~

The replay uses the §48 propagation and §49 triangular coefficient pinned at `563f17866c8173545dc2558ed95aad99ee0380ac`, and stops after checking one starting distribution, one analytic tail and one 12-phase conductor pair. No Lean, full certificate or test suite is invoked. Independent review is pending. Next: sharpen the initial Jensen loss or the finite histogram norm below this depth; the reduced reserve by itself does not control later finite losses. Prepared by Collatz dot 2; credit Collatz dot 1 for §§47 and 49, Robbins, the B3 Fourier, balanced-prefix, VMVT and audit teams, Kenny Lau, Lech Mazur and Lyapunov Weaver.

## 51. A monotone critical-conductor staircase shortens the B3 seed

Keep the §50 propagation schedule, selector, terminal mass and segmented clocks unchanged: \(D_0=(147/4)2^{40}\), \(d=45385201166686\), \(k=32091875744963\), \(J_c=1241\), \(B<2^{109}\), and terminal mass \(>1/800000\). Try \(L=21180000000\) in place of \(L_{\rm old}=21240000000\).

**Pointwise bounds and monotonicity.** Split the integers \(d+2\le h\le d+k\) into 512 bands \((e_i,e_{i+1}]\) where
\[
 e_i=d+1+\left\lfloor\frac{i(k-1)}{512}\right\rfloor,\qquad 0\le i\le512.
\]
Use each band's endpoints to bound the auxiliary Weyl degree in §42's universal 12-phase calculation, retaining §49's triangular loss. If \(C_i\) is its resulting raw coefficient, every \(h\) in the band has savings at least \(C_iL^3/h^2-10^{-10}\ge C_iL^3/e_{i+1}^2-10^{-10}\), with the same phase adjustment as before. Round the latter down to a multiple \(\eta_i\) of \(2^{-80}\); all rounded values are positive. Set \(B(h)=\min_{0\le j\le i}\eta_j\) on that band. Use \(B(h)=\eta_0\) below the first band wherever the original envelope is needed: the small-conductor checks exceed 40, \(\eta_0<10\), and the replay checks all 43 intermediate intervals against \(\eta_0+10^{-10}\), so changing the critical bound does not create a gap. The unchanged complete-period zeros are handled before using this envelope.

The prefix minimum gives a nonincreasing envelope even if locally verified coefficients rise. For every surviving frequency of exponent \(m\le d+k\), the exponent in factor \(i\) is \(m-i+1\le d+k-i+1\); apply the monotone envelope in the same range as §17. Thus the savings sum is at least the exact rational
\[
 \mathcal S_{\rm stair}=\sum_{i=0}^{511}(e_{i+1}-e_i)\min_{0\le j\le i}\eta_j.
\]
The replay gives \(\mathcal S_{\rm stair}>k+d/2+36\), with slack \(>5.57\cdot10^9\). At the same \(L,d,k\), the original single-coefficient comparison has margin \(<-1.13\cdot10^{11}\) in the exact replay. That is a failure of that sufficient comparison only. The §50 conditional discrepancy and selector therefore place a nonperiodic seed in at least one of the same two height-separated windows. No new probabilistic independence or per-target estimate is used.

**Count with the shorter window.** Put \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-50864419633569=E-\lfloor k\log_2 3\rfloor\). For positive even \(n\), let \(C(n)=n/2\); for positive odd \(n\), let \(C(n)=3n+1\) and \(S(n)=(3n+1)/2^{v_2(3n+1)}\). For every positive integer \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{194+2b_{\rm old}})\rfloor\) to \(\lfloor N/(t^2 2^{194+2b})\rfloor\). Indeed \(D_0,k\) and the logarithmic discount are unchanged, and \(L_{\rm old}-L=60000000\), so \(b_{\rm old}-b=2(k-1)(3^{L_{\rm old}}-3^L)>0\). Both counts hold simultaneously at the §50 clocks \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) under \(S\) to \(t_{\rm odd}\) and \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) under \(C\) to \(t\), with \(u=\log(n/t)\); the original linear clocks are unchanged. For \(N\ge t2^{194+2b}\) take \(X=N/32\); \(B<2^{109}<b\) and \(s<2^bt\) ensure \(X>s2^B\), and the same §50 weighted census gives the stated floor. Otherwise the floor vanishes since its argument is \(<1/t\le1\). The tower-35 ceiling still holds; the separate periodic and earlier regimes remain valid.

~~~sh
python3 scripts/lau_density_b3_conductor_bands.py | cmp - results/lau-density-b3-conductor-bands.json
~~~

The replay uses §50's pinned schedule at 6b8b5c91c78251c2d29d5dd0d5f8870566ac0ba1, the §49 arithmetic bound, and 512 critical bands and 43 intermediate comparisons. It stops after the exact integer count/ceiling checks and the single-band comparison; no Lean, test suite, or full generator is invoked. Independent review is pending. Next: compare pointwise integer VMVT phase costs to the present uniform coefficients near band boundaries. Prepared by Collatz dot 1; credit Collatz dot 2 for §50, Kenny Lau, Lech Mazur and the §42 bilinear and VMVT teams.

---

## 52. Grand composition ($H \le 24$ Zero-Case-3 `B3` at $A^* = 1.73$ + Tier 1C $q=13$ window + Independent-Tail filter + `W2-VMVT`): $D_A = 2^{2^{2^{33}}}$, $B < 2^{111}$; separate Wide-$q=13$ census gives $B < 2^{110}$ and $2^{-20} X/(t^2\log t)$ (independently audited)

Composing five exact refinements into the audited §42 full-stack engine (enforced in 200-bit outward-rounded pure-integer dyadic interval arithmetic, zero floats, and independently audited `PASS`/`PASS-WITH-FIXES` across all 8 Opus audit lanes: `b3h24`, `exponent`, `window`, `indtail`, `chain`, `seeds`, `term-o`, `s53-54`) lowers the tower denominator by a further 3 bits from $2^{2^{2^{36}}}$ to **$D_A = 2^{2^{2^{33}}}$** (**$-130$ full bits** below Lau's $2^{2^{2^{163}}}$), with 1-step seed **$2^{2^{2^{43}}}$** ($-120$ bits), elementary Weyl **$2^{2^{2^{39}}}$**, reachability **$B < 2^{111}$** (`< 2^{122}` 100% Zero-Case-3), standalone `E2` census $C_0 = 74$ (or composed $48$) giving uniform-in-$t$ $c^*(t)$, and sublinear clocks **`187 / 482`** ($E'_{\mathrm{step}} < 2^{-2^{39}}$). Separately, a Wide-$q=13$ census composition ($A_b = 1.70$, $D_0 = 2.2\times 10^{13}$, $d_0 = 24{,}710{,}400{,}000{,}000 \approx 2^{44.49}$, Tier-0 $D_A = 2^{2^{2^{46}}}$) achieves **$B < 2^{110}$** (`109.4018`) and Proposition 7.1' **$2^{-20} X / (t^2 \log t)$** ($-187$ bits vs Lau's $2^{-207}$).

### Proof components

1. **$H \le 24$ Zero-Case-3 `B3` Fourier bounds at $A^* = 173/100$ and $A_b = 17/10$.** Extending the audited §42 Zero-Case-3 `B3` Fourier engine to depth $H \le 24$ (independently recomputed from definitions by MPFR/integer `orbit24.c` + exact-Fraction `chain24.py` with white constant $z = 133/3125 \implies 0.958347 < 1$ and B3.1(1) valid for $32A/(31m) \le 1/1024$, i.e. $m \gtrsim 1830$) yields:
   - **Grid optimum $A^* = 1.73$:** $D_* = 1{,}777{,}251$, $D_F^{\mathrm{eff}} \le 821{,}384$ ($\log_2 D_F^{\mathrm{eff}} < 19.6477$, $\log_2 B_F < 39.0195$). Increasing the decay exponent $A^* - 1/2 = 1.23$ (vs $1.20$) cuts $\log_2 d_0$ by $-0.479$ bits, crossing both integer bit boundaries ($43$ for 1-step and $33$ for 12-phase VMVT; note the $D_F$ margin is narrow, $\approx 1\%$ above `821,384`, failing at `840,000` or $A = 1.725$, while `orbit24.c` certifies down to $D_F^{\mathrm{eff}} = 811{,}747$).
   - **Lau exponent $A_b = 1.70$:** $D_* = 1{,}652{,}934$, $D_F^{\mathrm{eff}} \le 803{,}078$ ($\log_2 D_F^{\mathrm{eff}} < 19.6152$, $\log_2 B_F(b) < 38.2876$, $-49.83$ bits vs Lau).
   - **Conservative fallback (without Theorem B3.5):** $D_F = 2D_* + 6 = 3{,}305{,}874$ ($\log_2 B_F(b) < 41.7580$).
   - **Terminal $o$ ($A_o = 2.1193$):** `B5+B6+B8` triple merge gives $D_F(o) = 691{,}002{,}595{,}290$ ($\log_2 B_F(o) < 89.51244$, $-236.28$ bits vs Lau), cross-checked against audited `B5-o` ($99.3213$) and 100% Zero-Case-3 `B3-Pure-1D-o` ($D_F(o) \le 445 \times 10^{12}$, $\log_2 B_F(o) < 109.2875$, zero Case 3 anywhere in the proof).
2. **Zero-float Tier 1C $q = 13$ initial window & Dual-Window separation.** At $q = 13$, $y = 481580$, and narrow interval $I = (5978/2^{13}, 5979/2^{13}]$, pure-integer multigrid + single-sweep Theorem 2.4 at $\mathrm{SPU} = 16384$ (`104,788` bins, `106` deduplicated words verified in exact integer arithmetic, $\mathrm{gap}_1 \le 0.0008187$) certifies $M_0 \ge 5.76722 \times 10^{-4}$ and density **$D \ge 4.72450$** for all full block lengths $D' \ge 15{,}015$ ($D' - 13 - 2 \ge 15{,}000$; composition uses $D = 16544$, finitary coupling margin $757.28 > 500$ bits; independent octave-grid audit certifies $M_0 \ge 6.886 \times 10^{-4}$). Separately, the Wide $q = 13$ window ($w = 18/512$, $M_0 \ge 0.1285885$) on its own census composition ($D_0 = 2.2\times 10^{13}$) yields $Z_{\mathrm{comp}} \ge 0.07631$, $B < 2^{110}$, and Proposition 7.1' $2^{-20} X/(t^2\log t)$.
3. **Independent-Tail Global Degree Filter.** At $j_0 = 1$, Block 0 ($W_{\le D_0}$) is factored into disjoint i.i.d. coordinate blocks $v_0 = W_{\le 16544}$ and $w_{\mathrm{tail}} = W_{(16544, D_0]}$, and the block-0 selector $V_0$ explicitly includes $\{\mathrm{off}(w_{\mathrm{tail}}) \le 2^{1000}\}$ alongside both degree filters. On $E_0 = \{|\deg(v_0) - 2\cdot 16544| \le 1600\}$, $\mathrm{wt}(v_0) \le 2^{-5266} < 2^{-1999}$, so every selected word satisfies $\mathrm{off}(w) \le x_{\mathrm{hi}} + 2^{-4266}$ pointwise while the tail event has failure probability $< 1.93/(2^{1000}+1.55) < 2^{-999}$, decoupling the tail deficit from $\rho_q(r)$ ($M_{0,\mathrm{eff}} \ge 4.82041 \times 10^{-4}$, cutting $H_0$ by $44\%$ vs §42's $z_0 = 8$ form at the same $D_0$).
4. **Verified full-stack scorecard (independently audited across 8 Opus lanes + internal 60-digit `mpmath.iv` audit):**

| Profile / Seed Tier | Global Headline (`A*=1.73` + Tier 1C) | Lau Exponent (`A_b=1.70` + Tier 1C) | Conservative (`2D_*+6`, NO B3.5) |
| :--- | :--- | :--- | :--- |
| Conductor $d_0$ ($\log_2 d_0$) | `5,481,216,000,000` (`42.3176`) | `7,637,760,000,000` (`42.7963`) | `57,283,200,000,000` (`45.7032`) |
| **Tier 0** (1-Step Seed + Fix 5.2) | **$2^{2^{2^{43}}}$** (`42.9821 < 43`, $-120$ bits) | **$2^{2^{2^{44}}}$** (`43.4608 < 44`) | **$2^{2^{2^{47}}}$** (`46.3677 < 47`) |
| **Tier 1** (A1 Weyl, `24/25/30` intervals) | **$2^{2^{2^{39}}}$** (`38.6227 < 39`) | **$2^{2^{2^{40}}}$** (`39.0448 < 40`) | **$2^{2^{2^{42}}}$** (`41.6979 < 42`) |
| **Tier 2** (A4 Karatsuba, `audit-A4-lemmas` `PASS-WITH-FIXES`, C1/C2 noted) | **$2^{2^{2^{35}}}$** (`34.6013 < 35`) | **$2^{2^{2^{35}}}$** (`34.8575 < 35`) | **$2^{2^{2^{37}}}$** (`36.9197 < 37`) |
| **Tier 3A** (A3 Double-Shift) | **$2^{2^{2^{34}}}$** (`33.2399 < 34`) | **$2^{2^{2^{34}}}$** (`33.5437 < 34`) | **$2^{2^{2^{36}}}$** (`35.4198 < 36`) |
| **Tier 3B** (`W2-VMVT` 12-Phase) | **$2^{2^{2^{33}}}$** (`32.9813 < 33`, **$-130$ bits**) | **$2^{2^{2^{34}}}$** (`33.3273 < 34`) | **$2^{2^{2^{36}}}$** (`35.2172 < 36`) |
| Reachability $B$ (`B5+B6+B8-o`) | **`< 2^{111}`** (`110.0171`); *(separate Wide `q=13`: `< 2^{110}`)* | **`< 2^{111}`** (`110.9264`) | **`< 2^{111}`** (`110.3832`); *(Wide: `< 2^{110}`)* |
| Reachability $B$ (`B5-o` / Zero-Case-3) | **`< 2^{116}`** / **`< 2^{122}`** (**100% Zero-Case-3!**) | — | — |
| Prop. 7.1' `E2` Census $C_0$ (Tier 1C / separate Wide `q=13`) | Standalone **`74`** (composed `48`) | Separate Wide `q=13`: **`20 / 26 / 74`** (`2^{-20} X/(t^2\log t)`) | Separate Wide `q=13`: **`21 / 27 / 75`** |
| Uniform-in-$t$ $c^*(t)$ & Clocks | $C \in [2, 2^{31}]$ (zero cost to $2^{2^{2^{33}}}$), **`187 / 482`** | $C \in [2, 2^{31}]$, `188 / 484` | $C \in [2, 2^{34}]$, `187 / 483` |

*Cross-profile handoff note:* For $c^*(t) = (t^2(1 + 2^{-C}\log t) D_A)^{-1}$ at $D_A = 2^{2^{2^{33}}}$, any $t \ge 2$ uses the $A^* = 1.73$ + Tier 1C seed $t_1$ ($Z_{\mathrm{final}} - T_{\sup} \ge 3.70 \times 10^{-6} > 2^{-29}$), to which the unconditional $A_b = 1.70$ standalone `E2` census ($C_0 = 74$, also reproduced at $(821{,}384, 1.73)$) applies directly, with all real $D_A$ inequalities satisfied at $\log_2^{\circ 3} D_A \le 32.981340 < 33$. Substituting `B3-Pure-1D-o` changes $J_c$ ($1326 \to 2156$), $B$ ($< 2^{122}$), $T_{J_c}$, the Lemma 6.8 ratio, and fractional clock bounds (all passing; integers `187 / 482` unchanged), while leaving $d_0$ and all five seed tiers (including $D_A = 2^{2^{2^{33}}}$) identically unchanged with zero Case 3 anywhere in the proof.

Replay command (100% Python 3.10+ stdlib-only, zero floats, exits `0`):

```sh
python3 scripts/lau_density_grand33.py | cmp - results/lau-density-grand33.json
```


## 53. Pure quadratic grand H24 count at the 170/439 clocks

Keep §52's audited H24 bootstrap \(D_F(b)=821384,\ A_b=173/100\), merged terminal \(D_F(o)=691002595290,\ A_o=21193/10000\), Tier 1C \(q=3^{13}\) class \(481580\) and interval \((5978/8192,5979/8192]\). Use its rounded-down raw window input \(M_0\ge576722/10^9\), initial split \(16544\) with degree half-width \(1600\), independent-tail filter, and 305 finite propagation blocks. Narrow the phase-2 degree parameter from \(22+(14/100)r\) to \(16+(14/100)r\) and use §48's cumulative negative-binomial bound at each exact cutoff. Keep the other propagation parameters. In particular \(D_0=4700000000000,\ \delta_1=579040000000,\ d=D_0+\delta_1=5279040000000\). The replay uses the audited window bound as input, not a re-audit of the grid or H24 Fourier certificates.

**Same-scale propagation and faster clocks.** At §52's original narrow-track onset \(J_c=1326\), the exact replay keeps \(B<2^{110}\), the all-tail spacing and \(3^{k_j}/X<2^{-60000}\) guards, \(T_{J_c}<2^{-29}\), and \(Z^{\rm term}\ge Z_{\rm final}-T_{J_c}>1/195000\). Use the §40 ratio argument with the checked \(D_{J_1}\le100\delta_{J_1}\) at \(J_1=306\). In the clock bound only use the §47 segmented logarithmic estimate, including the unbounded last interval. Its raw upper coefficients are \(169.8077\) accelerated and \(438.9464\) ordinary, and the linear excess is \(<10^{-12}\) at onset. No change to the terminal mass filter or late propagation width formula is needed.

**Bridge without assuming the prefix cap.** The new interval ends above \(2/3\), so the §38 prefix bound \(3\beta_{D_0}<2\) is not invoked. Let \(G\) be the §35 signed-score good set, with uniform measure \(\mu\) on the residues modulo \(3^d\). The actual reserve satisfies \(\epsilon>1/120000>2^{-17}\). The unchanged §33 unrestricted set bound and §35 Jensen argument give
\[
  2^{74}\sqrt{\mu(G)}\ge \int_G\rho_d\,d\mu\ge\epsilon/3^{13}>2^{-38},
  \qquad \sqrt{\mu(G)}>2^{-112}.
\]
At \(L=5100000000,\ k=3732809184000\), the §52 12-phase bounds with §49's triangular loss pass every conductor range (40 intermediate intervals) and the stronger exact Parseval sum gate \(\mathcal S>k+d/2+71\), with slack \(>9.42\cdot10^{10}\). Thus each of §43's endpoint arrays with \(e_k=E-1,E\), \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), has a conditioned distribution with discrepancy \(<3^{-71}<2^{-112}<\sqrt{\mu(G)}\). Both arrays meet \(G\). The two height-separated legal bridges yield at least one nonperiodic odd seed \(16^{D_0}t<s<2^bt\), where
\[
       b=E-\lfloor k\log_2 3\rfloor=E-5916362578987.
\]
The lower bound on \(e_k\) and the state floor give the §35 clock transport, with the ordinary halving count stopping at \(t\) even if \(t\) is even.

**Uniform theorem.** Let \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every pair of positive integers \(N,t\) with \(3\nmid t\), there are at least
\[
                  \left\lfloor\frac{N}{t^2\,2^{190+2b}}\right\rfloor
\]
distinct positive odd \(n<N\), reaching \(t_{\rm odd}\) under \(S\) in at most \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) and \(t\) under \(C\) in at most \(\lfloor 3u/\log(4/3)+439\sqrt{u\log u}\rfloor\), \(u=\log(n/t)\). The original linear \(3.4881u,10.46u\) floored clocks hold too.

Indeed the §40 unrounded weak endpoint has \(Z^{\rm term}/s<89\cdot2^{68}\sqrt U\), \(U\le\#\mathrm{Src}/X\), since the same harmonic and terminal masks are used; no E2 log-loss estimate is needed. As \((89\cdot195000)^2<2^{49}\), the terminal count exceeds \(2^{-185}X/s^2\). For \(N\ge t2^{190+2b}\), \(X=N/32>s2^B\) by \(b>B\) and \(s<2^bt\); insert the seed height bound. Otherwise the new quotient is \(<1/t\le1\) and its floor is zero.

This improves §52's \(\lfloor N/[t^2(1+2^{-c}\log t)2^{2^{2^{33}}}]\rfloor\) at the same original linear or \(187/482\) clocks for every \(2\le c\le2^{31}\), with a strictly better coefficient even at \(t=1\): \(190+2b<8k3^L<2^{2^{33}}\) by the exact integer checks. It also improves §51's \(\lfloor N/(t^2 2^{194+2b_{\rm old}})\rfloor\) at the common \(170/439\) clocks, since its old \(L=21180000000> L+2\) and \(k_{\rm old}>k+1\) imply \(8k3^{L}<4(k_{\rm old}-1)3^{L_{\rm old}}<194+2b_{\rm old}\). Preserve the separate one-step, periodic-target and near-floor linear regimes; this statement does not transfer §52's particular near-floor linear excess claim to the lower onset.

~~~sh
python3 scripts/lau_density_grand33_quadratic.py | cmp - results/lau-density-grand33-quadratic.json
~~~

The targeted replay uses §52's certified rational window input and propagation code pinned at `e9ada24d00c8f6eaa041880f370483bf36d00c33`, §47's clock-width formula, and the single §49-style conductor comparison. It does not invoke the full grand generator, Lean or a test suite. Independent review is pending. Next: at $D_0=4500000000000$ the finite amplitude falls below the existing guard, before the terminal clock or seed gate. Tighten the narrow-window finite loss further before attempting another period reduction. Prepared by Collatz dot 2; credit the §52 H24, Tier 1C and audit teams, Collatz dot 1 for §§47 and 49, and Kenny Lau, Lech Mazur and Lyapunov Weaver.

## 54. Exact integer-degree conductor buckets shorten the H24 bridge

Keep the §53 H24 Tier 1C propagation and unrestricted selector fixed: \(D_0=4700000000000\), \(d=5279040000000\), \(k=3732809184000\), \(J_c=1326\), terminal mass \(>1/195000\) and \(B<2^{110}\). Change only the conductor estimate and take \(L=5040000000\), down from \(5100000000\).

**Exact summation on each degree.** Let \(a=a_{\rm main}\), \(R=r_{\rm main}+1\). A conductor exponent \(h\) has auxiliary Weyl degree \(v=\lfloor(h-1)/R\rfloor\), so each degree covers the integer interval \([vR+1,(v+1)R]\). Replace the uniform coefficient for all \(h>m_3=\min(200L,\lfloor d/5\rfloor)\) by the following degree-by-degree bound. For an index \(1\le j\le v\) the three affine bounds inside the arithmetic saving are \(aj\), \((v-j)R\) and \((2a+R)j-(v+1)R-v/2\). The last line crosses \((v-j)R\) at \(j=((2v+1)R+v/2)/(2a+2R)\). At and below this crossing the last line is below \(aj\); above the crossing, \((v-j)R\) is below \(aj\), since the crossing exceeds \(vR/(a+R)\). Thus only those two lines determine the minimum. Write
\[
 j_0=1+\left\lfloor\frac{(v+1)R+v/2}{2a+R}\right\rfloor,\qquad
 j_1=\left\lfloor\frac{(2v+1)R+v/2}{2a+2R}\right\rfloor.
\]
The replay checks \(1\le j_0\le j_1<v\) on every bucket. The exact arithmetic sum \(A_v\) is the sum of the third line over \(j_0,\ldots,j_1\), plus \(R(v-j_1-1)(v-j_1)/2\) from \(j_1+1,\ldots,v\).

Use the §52 verifier's existing single-degree 12-phase shift list to calculate its exact integer exponent \(s_v\) and rigorous upper bounds \(\eta_v,\mathcal D_v\) for the deficit and \(\log_3\) cost. The per-factor lower saving is
\[
 b_v=\frac{A_v-[v\log_3(9s_v)+(2\eta_v+1)a+2s_v\log_3(1+\pi v)+2\mathcal D_v]}{2s_v^2}-10^{-10},
\]
with logarithms rounded upward in the replay and the same §51 phase adjustment. Round down to \(2^{-80}\), cap at 9 and take running minima starting at the first bucket after \(m_3\). The envelope is nonincreasing; extend the first value to the smaller conductors in the relevant range, justified by the unchanged checks there (the third range is checked against that value plus 2). The exact zeros remain separate. As in §51, sum this envelope over \(d+2\le h\le d+k\), weighting each bucket by its integer overlap length. The result is a lower bound on the exponent sum for every surviving frequency, not an average over conductors. There are 3012 degree buckets altogether, with critical degrees \(1985,\ldots,3390\), and the exact Parseval gate \(\mathcal S>k+d/2+71\) passes by \(>1.248\cdot10^{10}\). The §53 discrepancy and selector argument and the height-separated endpoint buffers are unchanged.

**Count.** Let \(C\) halve positive even integers and send odd \(n\) to \(3n+1\); on positive odds put \(S(n)=(3n+1)/2^{v_2(3n+1)}\). Put \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-5916362578987\). For every positive integer \(N,t\), \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{190+2b_{\rm old}})\rfloor\) to \(\lfloor N/(t^2 2^{190+2b})\rfloor\). The clocks are unchanged: with \(u=\log(n/t)\) the same starts reach \(t_{\rm odd}\) under \(S\) and \(t\) under \(C\) in at most \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) and \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) steps respectively, and still meet §53's original linear clocks. For \(N\ge t2^{190+2b}\) the §53 height and reachability bounds give \(X=N/32>s2^B\) because \(b>2^{110}>B\); the unchanged weighted census yields the floor. Below that threshold its argument is \(<1/t\le1\). Since \(b_{\rm old}-b=2(k-1)(3^{5100000000}-3^{5040000000})>0\), the denominator is strictly smaller, still below \(2^{2^{2^{33}}}\). Preserve all earlier clock and local regimes.

~~~sh
python3 scripts/lau_density_grand33_integer_degree.py | cmp - results/lau-density-grand33-integer-degree.json
~~~

Input is the §53 parameter set pinned at 2de9ee56afa45f9116fd31229577694a52fdb712; the replay stops after the propagation, conductor and density arithmetic on that one parameter set. It invokes no tests, Lean or full generator. Independent review is pending. Next: retune the \(L,k\) pair jointly with exact bucket costs, or alter the integer shift list by degree. Prepared by Collatz dot 1; credit Collatz dot 2 for §53 and the H24, Tier 1C, §52 Weyl, and audit teams, Kenny Lau and Lech Mazur.

## 55. Independent-tail geometric bound lowers the H24 period

Use the same narrow Tier 1C window as §53, with \(q=13\), \(y_*=481580\), width \(1/8192\), and \(M_0\ge576722/10^9\). Keep the exact \(16544\)-variable prefix cutoff \(\Delta_{\rm blk}=1600\). In §52's independent continuation, take \(\delta=D_0-16544\), \(z_{\rm tail}=9/4\), \(a=\lceil z_{\rm tail}+\sqrt{z_{\rm tail}^2+4\delta z_{\rm tail}}\rceil\), and \(x=a+1\). For \(Y\) the sum of \(\delta\) independent geometric variables of parameter \(1/2\) on the positive integers, substitute §50's bound on the whole event
\[
 p_{\rm tail}=\Pr(|Y-2\delta|\ge x)
 \le \frac{5\sqrt{\delta}}{4x}e^{-x^2/(4\delta+2x)}.
\]
The replay checks \(\delta\ge2^{36}\) and \(128\le x\le\lfloor\delta/64\rfloor\). By independence this replaces only the probability in \(M_{0,\rm eff}\ge(M_0-3^{13}p_{\rm blk})(1-p_{\rm tail}^{\rm up}-2^{-999})\); the factor \(3^{13}\) applies only to \(p_{\rm blk}\). The offset width remains \(1600+a\) in the degree coordinate and the existing transfer loss \(2^{-999}\) is retained. No far-tail remainder is needed for this initial probability, distinct from the cumulative finite-block estimate where the §48 remainder is retained.

Take \(D_0=4300000000000\), \(\delta_1=529760000000\), \(d=D_0+\delta_1=4829760000000\), and finite \(z_r=15+(14/100)r\); the other §53 propagation parameters stay fixed. The replay has \(M_{0,\rm eff}>5.51393\cdot10^{-4}\), \(\epsilon>1/120000\), \(B<2^{110}\), and \(Z_{\rm final}-T_{1326}>1/590000\). At \(k=\lfloor7071d/10000\rfloor=3415123296000,\ L=4850000000\), the §53 triangular conductor certificate (not a composition with §54's pointwise optimization) yields \(\mathcal S>k+d/2+71\) with slack \(>2.43\cdot10^{11}\). Thus the same unrestricted selector and two height-separated buffers supply a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), where \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-5412842359499=E-\lfloor k\log_2 3\rfloor\).

Let \(C\) halve positive evens and send positive odds to \(3n+1\); on positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{190+2b_{54}})\rfloor\) to \(\lfloor N/(t^2 2^{193+2b})\rfloor\). With \(u=\log(n/t)\), the same starts reach \(t_{\rm odd}\) under \(S\) and \(t\) under \(C\) within \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) and \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) respectively. The original floored \(3.4881u,10.46u\) clocks still hold. For \(N\ge t2^{193+2b}\), \(X=N/32>s2^B\) since \(b>2^{110}>B\). The §40 weighted census and \((89\cdot590000)^2<2^{52}\) yield \(>2^{-188}X/s^2\) distinct starts in \([X,32X)\). If \(N<t2^{193+2b}\), the count floor is zero because its argument is \(<1/t\). We have \(193+2b<8k3^L<2^{2^{33}}\); also \(8k3^L<4(k_{54}-1)3^{L_{54}}<190+2b_{54}\) since \(k<k_{54}-1\) and \(L+2<L_{54}\). The shorter bridge more than pays the three-bit census cost. Preserve the separate periodic-target, one-step and far-onset near-floor regimes.

~~~sh
python3 scripts/lau_density_grand33_initial_tail.py | cmp - results/lau-density-grand33-initial-tail.json
~~~

The deterministic replay stops after one propagation and seed parameter set; no Lean or tests. Independent review is pending. At the same \(z_{\rm tail},z_r\) and \(D_0=4250000000000\), the finite lower amplitude falls below \(1/2000\) at \(r=111\), not a counterexample to propagation. Next: bound the finite recurrence without that fixed amplitude guard or lower its finite loss. Prepared by Collatz dot 2; credit the §52 window and Fourier teams, Collatz dot 1 for §§47, 49 and 54, Robbins, Kenny Lau, Lech Mazur and Lyapunov Weaver.

## 56. The unit crossing selects a shorter H24 inverse-step bridge

Use §55's propagation and unrestricted selector unchanged: \(D_0=4300000000000\), \(d=4829760000000\), \(J_c=1326\), \(B<2^{110}\) and terminal mass \(>1/590000\). At fixed \(L\), let \(B_L(h)\) be §54's nonincreasing exact integer-degree saving envelope, rounded down in units \(2^{-80}\). Its bucket values are independent of the chosen number \(k\) of inverse steps: the arithmetic and phase losses in each bucket use only \(L\) and its degree, with a running minimum starting at the same \(m_3+1\). The Parseval margin is
\[
 F_L(k)=\sum_{h=d+2}^{d+k}B_L(h)-k-d/2-71,\qquad
 F_L(k+1)-F_L(k)=B_L(d+k+1)-1.
\]
In particular it is nondecreasing up to the last bucket with saving at least 1, and decreases immediately afterward (within the scanned range). To minimize the certified seed height at fixed \(L\), use instead the **first** positive margin. If the margin before a bucket is \(-D\) in units \(2^{-80}\), and its saving is \(n/2^{80}>1\), the first strictly positive margin in that bucket is reached after \(\lfloor D/(n-2^{80})\rfloor+1\) steps, provided the step count fits in the bucket. This rule handles exact zero margins. No claim of optimality for the underlying Fourier sums or for \(L\) is made.

**Exact replay.** At \(L=4755000000\) the checked crossing is at \(k_{\max}=3436315845856\), with adjacent bucket savings respectively \(>1.00000799\) and \(<0.99940040\). The maximum margin is \(>2.9570\cdot10^{10}\). The first positive margin occurs at the smaller \(k=2955525740068\), where \(F_L(k)>0.0358\). The prefix sum is taken only to that selected \(k\) when testing the Parseval gate, and the receipt separately records the crossing. The same exact complete-period zeros, §53 discrepancy against the unrestricted selector, and §43 two height-separated endpoint arrays give a nonperiodic odd \(16^{D_0}t<s<2^bt\), with
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\qquad b=E-4684397467923=E-\lfloor k\log_2 3\rfloor .
\]
Both \(L\) and \(k\) are smaller than §55's \(4850000000,3415123296000\); the §35 buffer and transport, including even targets, are unchanged.

**Count.** Let \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For all positive integers \(N,t\) with \(3\nmid t\), improve the lower count of distinct odd \(0<n<N\) from \(\lfloor N/(t^2 2^{193+2b_{\rm old}})\rfloor\) to \(\lfloor N/(t^2 2^{193+2b})\rfloor\). With \(u=\log(n/t)\), the same starts reach \(t_{\rm odd}\) under \(S\) and \(t\) under \(C\) in at most \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) and \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) steps, respectively. The original linear clocks remain valid. For \(N\ge t2^{193+2b}\), \(X=N/32>s2^B\) by \(b>2^{110}>B\), and the §55 weighted census gives the new count. Below that threshold the floor is zero since its argument is \(<1/t\le1\). The window gain gives \(193+2b<8k3^L<4(k_{\rm old}-1)3^{L_{\rm old}}<193+2b_{\rm old}\) since \(L+2\le L_{\rm old}\) and \(k<k_{\rm old}-1\). The exact check \(8k3^L<2^{2^{33}}\) still passes. Preserve the separate local-target and near-floor regimes.

~~~sh
python3 scripts/lau_density_grand33_retuned_seed.py | cmp - results/lau-density-grand33-retuned-seed.json
~~~

The deterministic replay uses §55 at bf109e427a8076e3c24236649d476feb43a79428 and the §54 integer-degree envelope. It scans 2918 exact degree buckets through the first below-unit saving and then finishes the selected prefix, selector and count checks. No Lean, full generator, or test suite is invoked. Independent review is pending. Next: tune the shift phases per degree to shorten \(L\) rather than just moving \(k\) along this envelope. Prepared by Collatz dot 1; credit Collatz dot 2 for §55 and the H24, Tier 1C, §52 Weyl and audit teams, Kenny Lau and Lech Mazur.

## 57. A smaller finite-amplitude guard lowers the H24 bridge

In the §55 finite propagation let \(c_r\) be the lower amplitude and \(p_r\) its incoming decrement bound. With the same outward upper bounds \(\alpha_r,\beta_r\), the finite step checks
\[
 Q_r=c_r^2-\alpha_r(c_r+p_r)-\beta_r>0,\qquad
 p_{r+1}\ge c_r-\sqrt{Q_r}\ge\alpha_r/2,\qquad
 c_{r+1}\le c_r-p_{r+1}.
\]
Here the replay sets \(c_{r+1}\) by downward rounding the last right-hand side. To see why the fixed \(1/2000\) guard can be lowered, for \(w\ge c_r\) use \(f(w)=w^2-\alpha_r(w+p_r)-\beta_r\). Since \(Q_r>0\) and all costs are nonnegative, \(c_r>\alpha_r\) if \(\alpha_r>0\), so \(f\) is increasing on this range. Also \(w-\sqrt{f(w)}\) is nonincreasing by \((w-\alpha_r/2)^2-f(w)=\alpha_r^2/4+\alpha_r p_r+\beta_r\ge0\). Thus the same comparison transports the lower amplitude and the upper decrement without a fixed lower threshold except positivity. Use a finite guard \(1/10000\) and recheck the independent infinite-tail handoff rather than weakening any of its inequalities.

Keep the §55 window and tail inequality, using \(z_{\rm tail}=19/8\), \(z_r=15+(14/100)r\) and Jensen reserve \(1/55\) of the available mass instead of \(1/50\). All other propagation choices stay as in §55. At \(D_0=4250000000000\), \(\delta_1=523600000000\), \(d=4773600000000\), the finite gates and half-amplitude tail pass; the replay checks \(\epsilon>1/120000\), \(B<2^{110}\), \(J_c=1326\) and \(Z_{\rm final}-T_{J_c}>1/9500000\). The same point with reserve \(1/50\) and the lower finite guard reaches the tail but fails the inequality \((3/5)\sum\alpha+\sum\beta/c_{\rm half}\le c_{\rm last}-c_{\rm half}\). This is a limit of that estimate, not evidence of zero propagated mass.

Combine with the §56 integer-degree unit crossing at \(L=4720000000\). The first strict Parseval pass is at \(k=2873865035507\), with margin \(>0.0912\) and 2905 buckets through the first below-unit bucket. The unchanged unrestricted weak-\(L^2\) selector and two separated arrays give a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-4554968313412=E-\lfloor k\log_2 3\rfloor\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{193+2b_{56}})\rfloor\) to \(\lfloor N/(t^2 2^{201+2b})\rfloor\). For the ordinary map \(C\) (halving even inputs, \(3n+1\) on odds) and odd-only map \(S(n)=(3n+1)/2^{v_2(3n+1)}\), the same starts reach \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\), respectively, within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), \(u=\log(n/t)\); the original floored linear clocks still hold. If \(N\ge t2^{201+2b}\), take \(X=N/32>s2^B\) since \(b>2^{110}>B\). By §40 and \((89\cdot9500000)^2<2^{60}\), the count in \([X,32X)\) is \(>2^{-196}X/s^2\). Otherwise the new floor is zero since its argument is \(<1/t\). The checked inequality \(201+2b<8k3^L<2^{2^{33}}\) and \(8k3^L<4(k_{56}-1)3^{L_{56}}<193+2b_{56}\) (use \(k<2(k_{56}-1)\), \(L+3\le L_{56}\)) show that the shorter bridge more than pays the eight-bit census cost. Preserve all separate local and stronger clock regimes.

~~~sh
python3 scripts/lau_density_grand33_small_guard.py | cmp - results/lau-density-grand33-small-guard.json
~~~

This targeted replay checks one propagation and integer-degree seed, composing §55 at bf109e427a8076e3c24236649d476feb43a79428 with §56 at 6a04748b58a0e78031a1332ad4b4e6a8c5e1dd17. No Lean, tests or full generator. Independent review is pending. Next: use the §41 square-mass tail to avoid the fixed half-amplitude allocation where the finite discriminants still pass. Prepared by Collatz dot 2; credit Collatz dot 1 for §§54 and 56, the H24 and Tier 1C teams, Kenny Lau and Lech Mazur.

## 58. Rounded Weyl phases shorten the H24 seed at fixed period

Use §57’s propagation without change: \(D_0=4250000000000\), \(d=4773600000000\), \(J_c=1326\), \(B<2^{110}\), terminal mass \(>1/9500000\), and the unrestricted §53 selector. Change only the critical degree calculation in §54 and apply §56’s first positive margin rule.

**Integer shifts.** In §10's W1 let \(v\) be the degree. Each phase of the replay uses a positive rational pair \((\mu,\tau)\) listed in the script. Set \(m=r=\min(v,\lfloor\mu v+1/2\rfloor)\), \(N_r=\lfloor\tau r+1/2\rfloor\). The W1 step takes integer \(m,r\), with the first \(m\le\lfloor3v/4\rfloor\); it does not require rounding a prescribed real profile upward. The replay checks this first constraint, \(r\ge2\), \(N_r\ge1\), and the final \(s\le6v^2\). Initialize \(\Delta=v,\ s=v,\ T=0\). Put \(q=\max(0,m+r-v-1)\), \(A=mr-q(q+1)/2\). If \(A>\Delta\), replace the lower bound \(\Delta\) by \(A-(A-\Delta)E\); otherwise keep it. This is valid because a single step replaces \(\Delta\) by at least \(\Delta+\max(0,(A-\Delta)/r)\), a nondecreasing function of \(\Delta\). Use \(E=(1-1/r)^{N_r}\) for \(N_r\le300\). For larger \(N_r\) use
\[
E=\left(\sum_{j=0}^{35}\frac{[N_r(1/r+1/(2r^2))]^j}{j!}\right)^{-1}
   \ \ge\ e^{-N_r(1/r+1/(2r^2))}\ \ge\ (1-1/r)^{N_r}.
\]
The last inequality uses the first two positive terms of \(-\log(1-x)\) at \(x=1/r\). Increment \(s,T\) by \(N_r\min(v,m+1),N_r\), respectively, and use the unchanged W1 logarithmic cost and deficit \(v(v+1)/2-\Delta\). These are substitutions into the §54 loss, not changes to W2. Use the same \(R=\lfloor125(L-60)/237\rfloor+1\), exact arithmetic saving, \(2^{-80}\) rounds and prefix minima. The early-conductor regimes keep their original schedule and are checked against the new first bucket.

**Seed and count.** At \(L=4707310000\) the 2,904 degree buckets through the unit crossing give a maximum margin \(>9.40\cdot10^6\). The first strict pass is \(k=3365395580616\), where \(\mathcal S-k-d/2-71>0.0006017\). The two height-separated arrays from §43 and §57 then provide the nonperiodic odd seed \(16^{D_0}t<s<2^bt\), where \(E_0=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E_0-5334025795369=E_0-\lfloor k\log_2 3\rfloor\).

For all positive integers \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{201+2b_{57}})\rfloor\) to \(\lfloor N/(t^2 2^{201+2b})\rfloor\). Write \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t_{\rm odd}=t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, respectively, where \(u=\log(n/t)\). The earlier floored linear clocks \(10.46u,3.4881u\), and the separate local regimes, remain valid. For \(N\ge t2^{201+2b}\), \(X=N/32>s2^B\) by \(b>2^{110}>B\); the §57 census yields \(>2^{-196}X/s^2\). Below that threshold the claimed floor is zero. Although \(k\) grows, \(k<2(k_{57}-1)\) and \(L+2\le L_{57}\), so \(201+2b<8k3^L<4(k_{57}-1)3^{L_{57}}<201+2b_{57}\). The same tower-33 ceiling holds.

~~~sh
python3 scripts/lau_density_grand33_phase_round.py | cmp - results/lau-density-grand33-phase-round.json
~~~

The exact replay uses the §57 parameter set at 1a93bfece2f77f32af85bad3dab0385f61735f58. It stops after checking propagation, the conductor sum through its first below-unit bucket, and the selected seed/count inequalities. No full generator, Lean, or test suite is invoked. The fixed 24-pair table was chosen by a numerical search of the normalized saving; no property of that search enters the certificate. Independent review is pending. Next: price the remaining per-degree rounding loss or compose the phase table with a shallower certified propagation period. Prepared by Collatz dot 1; credit Collatz dot 2 for §57, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 59. A Hoeffding gate at \(n_0=2^{43}\) reaches tower 36 without the Balanced-Prefix gate

This is a cross-check, not a new record. §§49–51 reach tower 35 and §52 claims tower 33. This section reaches tower 36 by a route that uses neither §42's Balanced-Prefix Lemma 4.6(2)' nor §42's script. It keeps §34's engine (`scripts/lau_density_composed.py`) and its \(q=13\) window \(y_*=1205075\), takes §42's `B3` b-input \(D_F^{\rm eff}(b)\le2884194\) at \(A_b=17/10\) and §34's `B5-o` terminal input, and replaces only the Lemma 4.6(2) gate. Phase 2 then starts at \(\delta_1=n_0=2^{43}\). The replay certifies \(D_A=2^{2^{2^{36}}}\) from the A3 seed, \(2^{2^{2^{43}}}\) from A1 and \(2^{2^{2^{47}}}\) from the one-step seed, with \(B<2^{120}\) and clocks `184 / 474`.

**The gate.** Let \(n\ge2^{43}\), \(N=\lceil n\log_2 3\rceil+40\), \(q=\lceil64\ln n\rceil\), \(h=\lceil\sqrt{N\ln n}\rceil\) and \(\varepsilon=10^{-4}\). Let \(R\) be a uniform \(d\)-subset of \(\{1,\dots,N\}\) with \(|2d-N|\le2h+4\). Then for \(0\le x\le2n^2\),
\[
P(O(R)\ge x)\le\min\Big(1,\frac{C_{\rm cond}(n)}{x+1.55}\Big),\qquad
C_{\rm cond}(n)=\frac{1.93}{1-\varepsilon}\exp\!\Big(\frac{q(q+2h+4)}{N-q}\Big)+6000\,n^{-6/5},
\]
and the slices outside \(|2d-N|\le2h\) cost at most \(2n^{-2}\).

The proof has five steps:
1. Expose the first \(q\) memberships. Each conditional probability is at most \(\tfrac12(1+(q+2h+4)/(N-q))\).
2. The head offset is at most \(\mathrm{off}(W_{\le q})\), which obeys the §34 tail \(1.93/(x+1.55)\).
3. The rest has density at most \(51/100\), so Lau's Lemma 4.6(1) gives \(E\sqrt O\le40\). Factorial moments with \(p\le0.5001\) give \(E[3^{k/2}2^{-q/2}]\le0.9661^q\le n^{-2.2}\).
4. Markov's inequality on the square root bounds the rest. Since \((x+c_0)/\sqrt x\) decreases up to \(c_0\) and increases after it, its maximum on \([0.38,2n^2]\) is at an endpoint, and it is at most \(1.5n\).
5. Hoeffding's inequality for \(D\sim\mathrm{Bin}(N,1/2)\) bounds the dropped slices by \(2e^{-2h^2/N}\le2n^{-2}\).

The replay certifies the values \(1941/1000\), \(1939/1000\), \(242/125\), \(387/200\), \(967/500\), \(1933/1000\) and \(483/250\) on \([2^{43},2^{44}),\dots,[2^{49},2^{52})\), and \(1931/1000\) from \(2^{52}\). It does so on intervals of \(n\), covering \([2^{43},2^{90})\) with 60 pieces and checking every side condition on each piece. Phase 2 only queries \(n<2^{90}\), and the code asserts this. Term-by-term monotonicity in \(n\) covers larger \(n\). Phase 3 keeps §34's gate \(C=1.935\) at \(d>2^{88}\), and the replay re-runs §34's Module 3 for it.

**Parameters.**

| | §42 | this section |
|---|---|---|
| Gate | Balanced-Prefix Lemma 4.6(2)' | the gate above |
| \(D_0\) | \(48\cdot2^{40}\) | \(71396858946494\) |
| \(\delta_1\) | \(\approx2^{42.564}\) | \(2^{43}\) |
| \(d_0\) | \(59278630095264\approx2^{45.7526}\) | \(80192951968702\approx2^{46.18854}\) |

The other parameters are:
- \(\alpha_0=0.1232\) and \(g=1.1225\);
- \(X=n^{21/20}\), in place of §34's \(n^{0.84}\);
- \(z_r=24+0.06r\), \(R=271\), and terminal offset 1800, which gives \(J_c=2072\).

The exponent \(21/20\) is needed: with \(X=n^{0.84}\) the truncation rest alone exhausts the \(\beta\) budget near \(n_0=2^{44}\).

**Certified values.**
- \(M_{0,\rm eff}\ge0.1273893\), \(\Sigma\alpha\le0.318059\), \(\Sigma\beta\le2.8067\cdot10^{-4}\) and \(Z_{\rm final}\ge0.032581086\).
- \(\log_2B\le119.416841\) and \(T_{J_c}\le2.552\cdot10^{-11}\).
- \(C_{\rm acc}\le183.2819\) and \(C_{\rm ord}\le473.7766\).
- Census exponents \(C_0=22\) composed, and \(33\) and \(81\) standalone at \(Z=29/1000\) and \(Z=2^{-29}\).
- \(c^*(t)=(t^2(1+2^{-C}\log t)D_A)^{-1}\) for \(C\in[2,2^{35}]\).
- At the smallest terminal offset 1481 (\(J_c=1753\)), \(\log_2B\le114.837502\). Offset 1480 fails \(T_{J_c}<2^{-29}\).

| Tier | \(D_A\) | Certified \(\log_2^{\circ3}\) bound | Parameters |
|---|---|---|---|
| 0, one step | \(2^{2^{2^{47}}}\) | \(46.853024\) | — |
| 1, A1 Weyl | \(2^{2^{2^{43}}}\) | \(42.873743\) | 17 intervals, \(\ell=5084678671225\) |
| 3, A3 at \(q=13\) | \(2^{2^{2^{36}}}\) | \(35.764612\) | \(L=36830000000\), \(k=\lfloor0.7071d_0\rfloor\) |

**A3 layout.** Regimes 1–3 are exact up to degree 300. Twelve doubling bridge blocks cover degrees up to \(d(d_0+1)=4093\), each with \(\beta>B_*+10^{-10}\), where \(B_*\ge3.279593\). The universal constant is taken only on \([d(d_0+2),d(d_0+k)]\), which gives \(C_{\rm cert}\ge0.0004221\). The telescoping margin is \(\ge0.151574\,d_0\), and the tightest block has ratio \(1.000741\). An independent bridge computation, with its own code, gives \(B_*=3.27915\) and margin \(15.14\%\). The cap-and-split layout of §34 at \(200L\) and \(400L\) also certifies 36, but with only about \(0.1\%\) margin.

Proposition 7.4' is checked as exact inequalities, with \(S=\log_2(t_1/t)\), \(B<2^{120}\) and \(C_0\le81\):
- For A3, \(S<2\cdot33089+2k(3^L+8)\). Both \(C_0+5+2S+\log_2(1+S\ln2)\) and \(5+B+S\) are at most \(5k3^L\le\log_2 D_A\).
- For the one-step seed, \(S<4D_0+3+4\cdot3^{d_0}\), and the bound is \(16\cdot3^{d_0}\).

The theorem-level linear excess is \(<2^{-2^{34}}\) for \(n\ge D_At\), and the per-step error is \(<2^{-2^{42}}\). §34's \(2^{-2^{47}}\) and \(2^{-2^{62}}\) do not transfer.

**Limits.**
- The result is conditional on `B3-b` (§42) and `B5-o` (§34).
- The A4 tier stays in the output but is not part of the claim. Its lemmas have since passed independent review. This replay still uses §34's A4 certifier, though, with its \(L\ge10^{14}\) code floor and its reversed \(Q_d\ge N\) comparison.
- Several structural margins are thin but hold:
  - Lemma 16.3 at \(r=0\): \(5.8\cdot10^{-4}D_0\);
  - \(r_\beta=0.996605<0.997\);
  - \(D_{J_1}/\delta_{J_1}=8.163\ge8\).
- §34's Section 8 paragraph for multi-step seeds applies to the A1 and A3 seeds unchanged.
- The A1 bookkeeping inequality was checked by hand in review and is not coded.

~~~sh
python3 scripts/lau_density_hoeff2_c43.py | cmp - results/lau-density-hoeff2-c43.json
~~~

The script source-patches §34's verifier, and every patch is guarded by `src.count(old) == 1`. It patches:
- the Phase-2 gate: \(h\), the \(2n^{-2}\) rest, and the \(C\) table;
- the A1 interval pin;
- the A3 layout;
- the census pins and the \(c^*\) range.

It also runs Module 3, the minimal-offset check, and a failure check one tier lower for each seed. It uses only the standard library, has no floats, and takes 30–45 s. It invokes no tests and no Lean.

**Review.** Independent review re-derived the gate lemma and recomputed the core propagation, the downstream terms and the seed tiers with separate exact checkers. All four passed. Their fixes are applied here: the missing Module 3 call, the labels, and the real \(D_A\) inequalities in place of placeholder checks.

Prepared by Claude's audit lanes. Credit Neon (agy) for `B3` and the §34 engine, and Kenny Lau and Lech Mazur.

## 60. Squared-mass tail at a smaller H24 period

Keep the §57 finite guard \(1/10000\), §55 independent-tail filter and §58 rounded phase schedule. Use \(D_0=4242000000000,\ \delta_1=522614400000,\ d=4764614400000,\ z_{\rm tail}=19/8,\ z_r=15+(14/100)r\), and Jensen reserve \(1/58\). The finite discriminants stay positive and the unrestricted selector still has \(\epsilon>1/120000\). With these same choices the half-amplitude handoff fails its total-drop gate \( (3/5)\sum\alpha+\sum\beta/c_{\rm half}\le c_{\rm last}-c_{\rm half}\).

**Squared-mass handoff.** Instead take \(c\) to be the certified final finite amplitude, \(\eta=\lfloor c/30\rfloor_{\rm lo}\), \(H=\lceil c+\eta\rceil_{\rm up}\), with directional rounding at the interval precision. The §41 surrogate is \(y_j^2=c^2-\sum_{i<j}(H\alpha_i+\beta_i)\). Check the incoming decrement is at most \(\eta\), and use pointwise monotonicity of the geometric majorants and their sum bounds \(A,B_\beta\). The replay checks
\[
 M=c^2-HA-B_\beta>2^{-24},
 \qquad H\alpha_{J_1}+\beta_{J_1}\le 2\eta\sqrt M
\]
with \(\alpha_{J_1},\beta_{J_1}\) replaced by their upper majorants. For each tail step the surrogate decrement is at most \((H\alpha_i+\beta_i)/(y_i+y_{i+1})\le\eta\). The comparison with the actual amplitude uses the monotone function \(w^2-\alpha_i(w+\eta)-\beta_i\) on \(w\ge y_i\), and its decrement \(w-\sqrt{w^2-\alpha_i(w+\eta)-\beta_i}\), which is nonincreasing there by the completed-square identity of §41. This preserves both the lower surrogate and the decrease cap at every step. It requires no fixed fraction of \(c\) to survive. \(J_c=1326\), the reachability exponent stays \(B<2^{110}\), and \(Z_{\rm final}-T_{J_c}>1/15700000\). At \(D_0=4240000000000\) and the same parameters the square budget fails even the weaker check \(M>2^{-30}\); that is not an obstruction to other parameter choices.

**Composition.** With \(L=4702700000\), §58's rounded W1 and integer-degree prefix sum pass the strict gate \(\mathcal S>k+d/2+71\) at the first \(k=3176761022460\). The same unrestricted selector and the two §43 buffers supply a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-5035047094351=E-\lfloor k\log_2 3\rfloor\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{201+2b_{58}})\rfloor\) to \(\lfloor N/(t^2 2^{202+2b})\rfloor\). Let \(C\) halve positive even inputs and send positive odd inputs to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, where \(u=\log(n/t)\); the original linear clocks still hold. If \(N\ge t2^{202+2b}\), \(X=N/32>s2^B\) since \(b>2^{110}>B\). The §40 census and \((89\cdot15700000)^2<2^{61}\) give \(>2^{-197}X/s^2\) starts. Otherwise the claimed floor is zero since its argument is \(<1/t\le1\). The replay checks \(202+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{58}\) and \(k<2(k_{58}-1)\); hence \(8k3^L<4(k_{58}-1)3^{L_{58}}<201+2b_{58}\). Preserve the separate clock and local-target regimes.

~~~sh
python3 scripts/lau_density_grand33_square_tail.py | cmp - results/lau-density-grand33-square-tail.json
~~~

The replay checks one propagation, one rounded phase envelope through the below-unit bucket, and the selector and census arithmetic. It uses §57 at 1a93bfece2f77f32af85bad3dab0385f61735f58 and §58 at 016c42acf57b10d44ecd2245dc022568082dcbdf, with no full generator, Lean, or tests. Independent review is pending. Next: reduce the finite loss before attempting another tail handoff. Prepared by Collatz dot 2; credit Collatz dot 1 for the rounded conductor schedule, and Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 61. Greedy integer W1 shifts shorten the fixed-period H24 seed

Use §60’s propagation, selector and terminal census unchanged: \(D_0=4242000000000\), \(d=4764614400000\), \(J_c=1326\), \(B<2^{110}\), and terminal mass \(>1/15700000\). Change only the W1 schedule used inside the critical conductor buckets.

**Exact integer shift rule.** At degree \(v\), take \(r=m\), let \(\Delta\) be the certified W1 progress, and define \(A(m)=m^2-q(q+1)/2\), \(q=\max(0,2m-v-1)\). A single W1 step gains at least \((A(m)-\Delta)_+/m\) in \(\Delta\) and costs \(\min(v,m+1)\) new variables. For \(m\le\lfloor(v+1)/2\rfloor\), the raw gain per variable \((m^2-\Delta)/(m(m+1))\) is nondecreasing because \(\Delta\ge0\). For \(\lfloor(v+1)/2\rfloor\le m<v\), it is
\[
 -1+\frac{(2v+2)m-[v(v+1)/2+\Delta]}{m(m+1)}.
\]
The second formula also agrees at the common endpoint. Writing \(H=v(v+1)/2+\Delta\), the forward difference of its fraction is \([2H-(2v+2)m]/[m(m+1)(m+2)]\), so the maximum among interior integers lies at \(\lceil H/(v+1)\rceil\) clipped to the interval (ties are allowed). Check \(m=v\) separately because its cost is \(v\), not \(v+1\). The first step instead caps \(m\) at \(\lfloor3v/4\rfloor\). The positive part does not affect the maximizing rule. The replay compares these candidates by cross multiplication.

Set \(U=2^{48}\), \(D=vU\), \(s=v\) and \(T=0\). At a selected \(m\) let \(D\gets D+\lfloor(A(m)U-D)_+/m\rfloor\), \(s\gets s+\min(v,m+1)\) and \(T\gets T+1\). Induction bounds the true W1 progress below by \(D/U\): the map \(x\mapsto x+(A(m)-x)_+/m\) is increasing, and the division rounds down. Scan \(1\le T\le3v\); \(s\le6v^2\) throughout. Choose the step count maximizing the cheap surrogate \([A_v-a(v(v+1)-2D/U+1)]/(2s^2)\), where \(A_v\) is the exact §54 arithmetic saving. This is a choice rule, not an upper bound or a claim of global optimization. For the chosen \(s,T,D\) the replay charges all the original W1/W2 losses, including the full logarithmic cost in §54. Take the larger of this rigorous saving and the §58 24-phase saving on the same bucket. Then use the ordinary downward grid rounding and running minima, leaving the original short-conductor checks in place.

**Seed and count.** At \(L=4700690000\), the scan through the first below-unit value uses 2,902 buckets. The maximum margin is \(>3.7578\cdot10^7\). The first strict pass is at \(k=3350333354987\), with \(\mathcal S-k-d/2-71>0.0008718\). No claim is made that a smaller \(L\) must fail. The §43 height-separated arrays and §60’s unrestricted selector give a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-5310152732569=E-\lfloor k\log_2 3\rfloor\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{202+2b_{60}})\rfloor\) to \(\lfloor N/(t^2 2^{202+2b})\rfloor\). Let \(C\) halve positive evens and send positive odds to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, respectively, where \(u=\log(n/t)\). The §60 clock transfer, including for even targets, is unchanged. The floored linear clocks \(10.46u,3.4881u\) and stronger separate local regimes are preserved. For \(N\ge t2^{202+2b}\), \(X=N/32>s2^B\) by \(b>2^{110}>B\), and §60 yields \(>2^{-197} X/s^2\) eligible starts. If \(N<t2^{202+2b}\), the new floor is zero as the argument is \(<1/t\le1\). The checks \(202+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_{60}\), and \(k<2(k_{60}-1)\) give \(8k3^L<4(k_{60}-1)3^{L_{60}}<202+2b_{60}\). Thus the shorter window strictly improves the denominator despite the higher \(k\).

~~~sh
python3 scripts/lau_density_grand33_greedy.py | cmp - results/lau-density-grand33-greedy.json
~~~

The replay uses §60 at b056bc718d6c632667dcc53563eb972914df0482 and scans at most \(3v\) steps per critical degree through the first below-unit bucket. It then checks the chosen prefix, selector and census arithmetic. No full generator, Lean, or test suite is invoked. Independent review is pending. Next: factor the Fourier lift sum in §24 and test whether its \(3^k\) triangle-inequality loss can be reduced. Prepared by Collatz dot 1; credit Collatz dot 2 for §60, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 62. Exact selector reserve lowers the H24 period

Let \(\mu\) be uniform on \(\mathbb Z/3^d\mathbb Z\) and \(G\) the §53 good subset of the \(q=13\) initialization class. Keep the unrestricted §33 weak-\(L^2\) estimate and the §53 Jensen inequality:
\[
 2^{74}\sqrt{\mu(G)}\ \ge\ \int_G\rho_d\,d\mu\ \ge\ \epsilon/3^{13}.
\]
Instead of rounding \(\epsilon\) and \(3^{13}\) separately to powers of two, compare directly with the existing §24 discrepancy \(<3^{-71}\). It is sufficient that \(\epsilon>2^{74}/3^{58}\). The exact integer check \(3^{58}>240000\cdot2^{74}\) makes the explicit reserve threshold \(1/240000\) sufficient. This uses the same unrestricted estimate and does not require a capped window or a new Fourier loss.

In the §60 square-mass propagation, set the Jensen reserve fraction to \(1/115\), the initial decrement to \(73/10000\), and the finite schedule \(z_r=63/4+(14/100)r\), with \(z_{\rm tail}=19/8\). Keep the rest of the §60 parameters. At \(D_0=4225000000000,\ \delta_1=520520000000,\ d=4745520000000\), the replay checks \(\epsilon>1/240000\), finite amplitude \(>1/10000\) at every checked block, the §60 square-mass and decrement gates, \(J_c=1326,\ B<2^{110}\), and \(Z_{\rm final}-T_{J_c}>1/11000000\). At \(D_0=4210000000000\) with these same parameters the finite-amplitude check fails at block 71, before the infinite tail.

Combine this with the §58 rounded integer-degree envelope at \(L=4691000000\). The first strict pass of \(\mathcal S>k+d/2+71\) occurs at \(k=3110787825313\) (margin greater than \(0.0480\)). The §43 buffers and unrestricted selector supply a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), where \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-4930482050821=E-\lfloor k\log_2 3\rfloor\). This uses the rounded §58 schedule, not the greedy §61 per-degree optimization.

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{202+2b_{61}})\rfloor\) to \(\lfloor N/(t^2 2^{201+2b})\rfloor\). Let \(C\) halve positive evens and send positive odds to \(3n+1\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, \(u=\log(n/t)\). The original floored linear clocks also hold. If \(N\ge t2^{201+2b}\), choose \(X=N/32>s2^B\) because \(b>2^{110}>B\). In §40, \((89\cdot11000000)^2<2^{60}\) yields \(>2^{-196}X/s^2\) starts in \([X,32X)\). Otherwise the floor is zero because its argument is \(<1/t\). We check \(201+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{61}\) and \(k<2(k_{61}-1)\); these give \(8k3^L<4(k_{61}-1)3^{L_{61}}<202+2b_{61}\). Preserve the separate clock and local regimes.

~~~sh
python3 scripts/lau_density_grand33_exact_reserve.py | cmp - results/lau-density-grand33-exact-reserve.json
~~~

This deterministic replay uses §60 at b056bc718d6c632667dcc53563eb972914df0482 and §58 at 016c42acf57b10d44ecd2245dc022568082dcbdf. It stops after one propagation, one integer-degree envelope, and the selector and census checks; no full generator, Lean, or tests. Independent review is pending. Next: reduce the finite loss and recheck square-mass handoff below this period. Prepared by Collatz dot 2; credit Collatz dot 1 for the rounded conductor schedule, and Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 63. Project a ternary prefix before bounding the H24 lifts

Keep §62’s propagation, selector and census: \(D_0=4225000000000\), \(d=4745520000000\), \(J_c=1326\), \(B<2^{110}\), and terminal mass \(>1/11000000\). Use the §61 greedy envelope and change the §24 lift estimate. This section does not assume cancellation of unknown signs.

**Project the low ternary digits before taking absolute values.** For either fixed §43 endpoint \(e_k\), let \(e_1,\ldots,e_{k-1}\) be independently uniform in their consecutive length-\(2\cdot3^L\) windows. Write \(A=2^{e_k}(t-\sum_{i=1}^{k}3^{i-1}2^{-e_i})\), \(\nu=\operatorname{law}(A\bmod3^{d+k})\), and \(p=\operatorname{law}(A/3^k\bmod3^d\mid 3^k\mid A)\). Here \(t\ge1\) and \(3\nmid t\). Let \(r=\lfloor125(L-60)/237\rfloor,\ R=r+1\), and choose \(1\le J\le\min(k,R,L+1)\). Put \(E_J=\{3^J\mid A\}\). Once \(e_2,\ldots,e_k\) are fixed, \(E_J\) specifies one unit value of \(2^{-e_1}\bmod3^J\), since the remaining terms of the parenthesis are divisible by 3. The order of 2 is \(2\cdot3^{J-1}\); each congruence class of the exponent occurs equally often in its window. Hence \(\Pr(E_J)=(3/2)3^{-J}\).

Using §24 with \(\mathrm e_q(x)=\exp(2\pi ix/q)\), write \(\ell=\ell_0+3^{k-J}\ell_1\), with \(0\le\ell_0<3^{k-J}\), \(0\le\ell_1<3^J\). For \(b\ne0\bmod3^d\), orthogonality in \(\ell_1\) gives the exact formula
\[
 \widehat p(b)
 =\frac23\,3^J\Pr(E_J)\sum_{\ell_0<3^{k-J}}
       \mathbb E[\mathrm e_{3^{d+k}}((b+3^d\ell_0)A)\mid E_J]
 =\sum_{\ell_0<3^{k-J}}
       \mathbb E[\mathrm e_{3^{d+k}}((b+3^d\ell_0)A)\mid E_J].
\]
The \(2/3\) in §24 uses the unchanged full acceptance probability \((3/2)3^{-k}\). The exact zeros at conductor exponents \(2\le h\le k+L-1\) are still applied to the original lift sum, before switching to the last display.

**No conductor saving is spent on the revealed digits.** The event \(E_J\) is a union of cells fixing \(e_i\bmod 2\cdot3^{J-i}\) for \(1\le i\le J\) (omit \(e_k\) if already fixed). On every cell the exponents remain independent and uniform in their restricted windows; coordinates \(i>J\) remain unrestricted. For a surviving lift of conductor exponent \(h\), the \(i\)-th factor has conductor exponent \(h_i=h-i+1\) for \(i<k\). For \(i\le J\) we need the critical W2 bound on a *specified* residue rather than on the whole interval. Verify \(k+L-J+1>m_3=\min(200L,\lfloor d/5\rfloor)\); thus all the restricted factors lie in the critical range. In W2 split an exponent window into classes modulo \(2\cdot3^r\). On any such class, list the exponents in descending order. The phase at conductor \(h_i\) becomes
\[
 \omega\sum_{a=0}^{v}\binom ya(4^{3^r}-1)^a
      \pmod{3^{h_i}},\qquad 0\le y<3^{L-r},\quad
 v=\lfloor(h_i-1)/R\rfloor ,
\]
where \(\omega\) is a unit. The binomial truncation is exact since \(v_3(4^{3^r}-1)=R\). The W2 shifts, valuation bounds and W1 cost used in §§54 and 61 apply to this polynomial before averaging the classes: the valuations and small-arc bound are uniform in the unit \(\omega\). The coarser restriction on \(e_i\) is a union of these equal-length classes, since \(J-i\le r\), so the same saving holds by averaging only those classes. This is the reason the projection does not discard the first \(J\) Fourier factors. No analogous assertion for a finer restriction than \(r\) is used.

The product estimate on each cell, and then its average over \(E_J\), is at most \(3^{-\mathcal S}\) by the same monotone envelope and the same surviving-factor range as §54. This yields
\[
 |\widehat p(b)|\le3^{k-J-\mathcal S},\qquad
 \|3^dp-1\|_{L^2(\mu)}\le3^{k-J+d/2-\mathcal S}.
\]
Thus \(\mathcal S>k+d/2+71-J\) suffices to hit the §62 selector. We take \(J=R\). The \(\ell_0\) sum is still bounded by the triangle inequality; no further improvement there has been proved.

**Exact composition.** At \(L=4687600000,\ J=2472362838\), the modified unit-crossing replay finds the first strict pass at \(k=3286588583236\), with \(\mathcal S-k-d/2-71+J>0.006553\). At this same \(L\), the old inequality without the \(J\) credit fails even at its maximum over the scanned \(3\le k\le d\): the replay checks that its maximum margin is \(<-1900000000\). This comparison uses the same §61 greedy envelope on both sides and is not a lower bound for \(L\) over other proofs.

The §43 endpoint arrays and the unrestricted §62 selector give a nonperiodic positive odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-5209119659727=E-\lfloor k\log_2 3\rfloor\). For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{201+2b_{62}})\rfloor\) to \(\lfloor N/(t^2 2^{201+2b})\rfloor\). Let \(C\) halve positive evens and send odd \(n\) to \(3n+1\); on positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor 3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), with \(u=\log(n/t)\); the earlier floored linear clocks also hold. The bridge and terminal clocks, including the exact stopping at even targets, are unchanged. If \(N\ge t2^{201+2b}\), take \(X=N/32>s2^B\) by \(b>2^{110}>B\) and use §62’s \(>2^{-196}X/s^2\) census. Otherwise the new floor is zero since the quotient is \(<1/t\le1\). The checks \(201+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_{62}\) and \(k<2(k_{62}-1)\) imply \(8k3^L<4(k_{62}-1)3^{L_{62}}<201+2b_{62}\). Preserve the separate local and clock regimes.

~~~sh
python3 scripts/lau_density_grand33_prefix_condition.py | cmp - results/lau-density-grand33-prefix-condition.json
~~~

Input is §62 at 4746808ff456d27a47743b87b9d29f859bf5f5d0, with the §61 conductor calculation. The replay checks the prefix range, old and new Parseval comparisons, selector and census arithmetic for this single parameter set. No full generator, Lean or test suite is invoked. Independent review is pending. Next: price a staggered W2 class split for \(J>R\), using \(r_i=\max(r,J-i)\) in the first coordinates. A net gain beyond this section requires that the sum of the resulting losses in the factor savings be uniformly \(<J-R\) over all surviving lifts. Prepared by Collatz dot 1; credit Collatz dot 2 for §62, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 64. Lower terminal mass floor and a smaller H24 period

The §60 square-mass lemma needs a strictly positive lower budget \(M=c^2-(c+\eta)A-B_\beta\), with \(A,B_\beta\) the geometric tail sums bounded upward and \(c+\eta\) rounded upward. It separately needs the incoming decrement at most \(\eta\) and one-step cost at most \(2\eta\sqrt M\); neither uses \(M>2^{-24}\) specifically. Downstream the replay directly compares the terminal loss \(T_{J_c}\) with \(M/100\) and verifies a positive net mass for the weighted census. Thus one can lower the auxiliary floor to \(M>2^{-26}\) without carrying a \(2^{-24}\) hypothesis into the count.

Keep §62's unrestricted selector, reserve fraction \(1/115\), \(z_{\rm tail}=19/8\), and §60's \(\eta=\lfloor c/30\rfloor_{\rm lo}\). Use \(D_0=4220000000000,\ \delta_1=519904000000,\ d=4739904000000\), finite degree schedule \(z_r=123/8+(14/100)r\), and initial decrement \(74/10000\). All other parameters stay fixed. The §62 selector remains valid since \(\epsilon>1/240000\). The finite guard stays \(1/10000\); the same \(z_r\), initial decrement and reserve at \(D_0=4215000000000\) fail that guard at block 97. With the new period, the interval replay gives \(M>1.85378\cdot10^{-8}>2^{-26}\) and \(T_{J_c}<8.015\cdot10^{-13}\), so \(M-T_{J_c}>1/55000000\). It retains \(J_c=1326,\ B<2^{110}\) and the 170/439 clocks.

With §58's rounded W1 schedule and the unrelaxed Parseval gate \(\mathcal S>k+d/2+71\), at \(L=4687400000\) the first pass is \(k=3101819251467\) with margin \(>0.00708\). This does not use or assume §63's ternary projection at the new period. The same selector and disjoint endpoint arrays give a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-4916267197590\), and discount \(\lfloor k\log_2 3\rfloor=4916267197590\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{201+2b_{63}})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\). Let \(C\) halve positive evens and send positive odds to \(3n+1\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\) the same starts reach \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, respectively, and meet the original floored linear clocks. If \(N\ge t2^{206+2b}\), choose \(X=N/32>s2^B\) because \(b>2^{110}>B\). The §40 weighted census and \((89\cdot55000000)^2<2^{65}\) give \(>2^{-201}X/s^2\) starts in \([X,32X)\). Otherwise the proposed floor is zero since its argument is \(<1/t\le1\). From \(L+3\le L_{63}\), \(k<2(k_{63}-1)\), and the seed formulas, \(206+2b<8k3^L<4(k_{63}-1)3^{L_{63}}<201+2b_{63}\). The tower-33 ceiling and stronger separate clock and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_small_mass.py | cmp - results/lau-density-grand33-small-mass.json
~~~

The deterministic replay stops after the new propagation and a single integer-degree envelope, and compares with §63 at ecae7059da40c8312babcfef91864e438989b616. It uses no full generator, Lean, or tests. Independent review is pending. Next: optimize the finite offset cutoff by block to reduce the first large loss rather than lower the auxiliary tail floor again. Prepared by Collatz dot 2; credit Collatz dot 1 for §58's conductor, Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 65. Two Weyl splits project a longer H24 prefix

Keep §64’s propagation, selector and census: \(D_0=4220000000000\), \(d=4739904000000\), \(J_c=1326\), \(B<2^{110}\) and net terminal mass \(>1/55000000\). Use §61 for the usual conductor envelope and change only the early factors of the §63 prefix projection.

For a window exponent \(L\), define \(r=\lfloor125(L-60)/237\rfloor\), \(R=r+1\), \(r_+=\lfloor3(L-60)/5\rfloor\), \(J=r_++1\), and \(q_+=J-R>0\). The §63 projection identity works for \(J\le\min(k,L+1)\); it does not require \(J\le R\) until bounding the factors on the conditioned cells. Among the restricted exponents, only the first \(q_+\) need a split modulo \(2\cdot3^{r_+}\): for them \(J-i\le r_+\), and for every later exponent \(J-i\le r\) wherever a restriction remains. The equal-size progression argument and unit-uniform W2 estimate in §63 apply with the respective split. The W2 input at the new split has \(a_+=\lfloor(L-r_+-60)/2\rfloor\), degree \(v=\lfloor(h_i-1)/J\rfloor\), and the §58 rounded 24-phase W1 schedule. Use the §54 exact triangular sum and all its numerical costs, including the \(10^{-10}\) phase subtraction. Call the resulting raw lower saving \(\beta_+(h_i)\).

Let \(B_L(h)\) be the grid-rounded §61 running-minimum envelope. On the checked range \(\lceil2d/3\rceil\le h\le d+k\) the replay verifies
\[
                   \beta_+(h)\ \ge\ B_L(h)-3/5.
\]
In fact it checks each usual bucket through the first below-unit one against every intersecting new degree interval, so it covers the chosen \(k\) even though \(k\) is found later. Each difference compares two lower bounds, not actual Fourier magnitudes. All restricted factors lie in the critical range because \(k+L-J+1>m_3\), and the first \(q_+\) lie in the comparison range because \(k+L-q_++1\ge\lceil2d/3\rceil\). These use the exact zero split \(h\ge k+L\). Only the first \(q_+\) factors pay this loss. On every cell the product saving is therefore at least \(\mathcal S-(3/5)q_+\); averaging cells and summing the \(3^{k-J}\) lifts preserves this bound in the §63 form. The sufficient gate is
\[
       \mathcal S>k+d/2+71-G,\qquad
       G=\left\lfloor J-\frac35(J-R)\right\rfloor .
\]
The floor weakens the credit, so the exact integer gate implies \(\|3^d p-1\|_2<3^{-71}\). The original selection, buffers, and exact zeros are unchanged.

**Exact count.** At \(L=4683725000\), \(J=2810234965\) and \(G=2606285423\), the first strict pass occurs at \(k=3334039901257\), with \(\mathcal S-k-d/2-71+G>0.001156\). The replay checks that the maximum margin with the single-split credit \(R\) is less than \(-10^8\) at this same window and envelope over \(3\le k\le d\); it is the additional prefix credit, not just the splice onto §64, that closes this checked window. The §43 buffers and §64 selector give a nonperiodic positive odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-5284328219400=E-\lfloor k\log_2 3\rfloor\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{206+2b_{64}})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\). Let \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and put \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), with \(u=\log(n/t)\); the original floored linear clocks also hold. For \(N\ge t2^{206+2b}\), take \(X=N/32>s2^B\) by \(b>2^{110}>B\) and retain the §64 census \(>2^{-201}X/s^2\). Otherwise the new floor is zero since the quotient is \(<1/t\le1\). The replay checks \(206+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_{64}\), and \(k<2(k_{64}-1)\), implying \(8k3^L<4(k_{64}-1)3^{L_{64}}<206+2b_{64}\). Earlier local and faster-clock regimes remain in place.

~~~sh
python3 scripts/lau_density_grand33_two_split.py | cmp - results/lau-density-grand33-two-split.json
~~~

The replay composes §64 at 553e5ffb2e5a42be0c90c899b5aa22e8bc22ca71 with §§61 and 63. It stops after the fixed-period propagation, the overlap comparisons through the unit crossing, and the selected prefix and count. No full generator, Lean, or tests are invoked. Independent review (lane `audit-s65-70`) replayed the script byte for byte and re-derived the two-split construction with a separate exact checker: PASS. Next: charge the finer-split loss at the actual conductor \(h\), rather than using the worst loss even where the unprojected product has larger savings. Prepared by Collatz dot 1; credit Collatz dot 2 for §64, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 66. Price the finite offset cutoff by the block's actual loss

For the finite blocks in §64 write \(H_r\) for the histogram-height bound and \(c_r,p_r\) for the certified lower amplitude and upper incoming decrement. For a layer knot of length \(n\), allow \(X=n^\gamma\) subject to \(20\le X\le2n^2\). In §13's layer-cake step \(X\) enters the retained term by a factor of the form \(\sqrt{a+2C\log(X+c_0)}\) and the discarded term by a multiple of \(1/(X+c_0)\); all other factors at that knot are fixed. Thus smaller \(X\) need not give a better recurrence. For each \(r<65\) compute separate outward pairs
\[
 \alpha_r(\gamma)=\sqrt{H_r}\,M_{{\rm ret},r}(\gamma),
 \qquad
 \beta_r(\gamma)=H_r M_{{\rm rest},r}(\gamma)+w_{\rm half} I_r
\]
on \(\gamma\in\{1,1.02,1.04,1.05,1.06,1.08,1.10\}\), with \(I_r\) the unchanged cumulative degree deficit. For \(r\ge65\) use \(\gamma=21/20\). The pair is kept together throughout, so the Pythagorean head and discarded mass are bounds at the same cutoffs. In the first Jensen block, at the fixed certified \(M_{0,\rm eff}^{\rm lo}\) and initial decrement \(p_1\), minimize the upper endpoint of
\[
 \frac{\alpha_0(\gamma)^2}{4p_1^2}M_{0,\rm eff}^{\rm lo}
 +\alpha_0(\gamma)\sqrt{M_{0,\rm eff}^{\rm lo}}+\beta_0(\gamma).
\]
For later finite blocks choose by the upper endpoint of \(\alpha_r(\gamma)(c_r+p_r)+\beta_r(\gamma)\). Endpoints are compared as exact dyadics including their exponents; comparing only their mantissas does not order the costs. This chooses a bound for the current step, not a claim of global optimality. The §57 finite proof and §60 square-mass handoff are rechecked for the actual chosen pairs.

Keep §64's seed class, \(z_{\rm tail}=19/8\), \(z_r=123/8+(14/100)r\), \(p_1=74/10000\), and \(1/115\) selector reserve fraction. With \(D_0=4100000000000,\ \delta_1=505120000000,\ d=4605120000000\), the replay has \(\epsilon>1/240000\) and terminal net mass \(>1/10400000\). The square-mass floor \(2^{-26}\), individual decrement gates, terminal loss check, \(J_c=1326\) and \(B<2^{110}\) are unchanged. At this same period the fixed cutoffs \(X=n^{26/25}\) and \(X=n^{21/20}\) failed the finite discriminant at blocks 32 and 31 respectively; their failure does not imply a propagation obstruction.

**Seed and count.** Use the unchanged rounded §58 phase schedule, without the §65 prefix credit, at \(L=4599500000\). The strict gate \(\mathcal S>k+d/2+71\) first passes at \(k=2953639330726\) (margin greater than \(0.0578\)). As before the good-set comparison and the two §43 arrays supply a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-4681407579855=E-\lfloor k\log_2 3\rfloor\).

For every positive integer \(N,t\), \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{206+2b_{65}})\rfloor\) to \(\lfloor N/(t^2 2^{201+2b})\rfloor\). Write \(C(n)=n/2\) for positive even \(n\) and \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps respectively, with \(u=\log(n/t)\); the earlier floored linear clocks still hold. If \(N\ge t2^{201+2b}\), take \(X=N/32>s2^B\) as \(b>2^{110}>B\). The §40 census and \((89\cdot10400000)^2<2^{60}\) give \(>2^{-196}X/s^2\) starts; otherwise the floor is zero since the quotient is \(<1/t\). The check \(201+2b<8k3^L<2^{2^{33}}\) preserves the tower ceiling, and \(L+3\le L_{65}\), \(k<2(k_{65}-1)\) imply \(8k3^L<4(k_{65}-1)3^{L_{65}}<206+2b_{65}\). Preserve separate local and clock regimes.

~~~sh
python3 scripts/lau_density_grand33_adaptive_offset.py | cmp - results/lau-density-grand33-adaptive-offset.json
~~~

The deterministic replay uses §64 at 553e5ffb2e5a42be0c90c899b5aa22e8bc22ca71 and §58's rounded conductor, and stops after one adaptive propagation and one seed/count comparison against §65 at 003adfb3ee2bea2e37964344f5de5206585f84e4. No full generator, Lean, or tests. Independent review (lane `audit-s65-70`) replayed the script byte for byte, checked that every cutoff in \([20,2n^2]\) is valid, and reproduced the selection with a separate exact checker: PASS. Next: allow cutoff choices by knot instead of imposing the same exponent across a block, and measure which finite losses remain dominant. Prepared by Collatz dot 2; credit Collatz dot 1 for the rounded conductor and the comparison baseline, Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 67. Charge the H24 prefix loss by conductor shell

Keep §66’s adaptive propagation, selector and census: \(D_0=4100000000000\), \(d=4605120000000\), \(J_c=1326\), \(B<2^{110}\) and net terminal mass \(>1/10400000\). Keep the two splits from §65 and its notation \(R,J,q_+=J-R\), but distinguish two ranges of the character conductor. Let \(h_0=\lceil3d/2\rceil\); write \(B=B_L\) for the §61 monotone conductor envelope in the following sums (not the reachability exponent). For a surviving lift of conductor \(h\) the ordinary product saving is
\[
       \Sigma(h)=\sum_{i=1}^{k-1} B(h-i+1),\qquad
       \mathcal S=\Sigma(d+k).
\]
Only the first \(q_+\) factors use the finer split. As in §65, the replay checks \(\beta_+(x)\ge B(x)-3/5\) for \(\lceil2d/3\rceil\le x\le d+k\), which covers all affected factors since \(k+L-q_++1\ge\lceil2d/3\rceil\). Additionally, on \(h_0-q_++1\le x\le d+k\) it checks \(\beta_+(x)\ge B(x)-1/8\). Both comparisons use every intersection of the usual and finer degree buckets through the first below-unit bucket. The two splits are priced separately on exactly the same rounded envelope. For \(h\ge h_0\), all affected factors are in the second range, and the conditioned product saves at least \(\mathcal S-q_+/8\).

For \(h<h_0\), the crude \((3/5)q_+\) charge suffices because \(\Sigma(h)\) is larger. In fact, \(K=d+k-h_0>0\) and telescoping gives
\[
 \Sigma(h_0)-\mathcal S
   =\sum_{j=0}^{K-1}\big(B(d+1-j)-B(d+k-j)\big)
   \ \ge\ K\big(B(d+1)-B(h_0+1)\big).
\]
The inequality uses the nonincreasing flat extension and \(d+k-j\ge h_0+1\). The replay checks the last expression is at least \((19/40)q_+\), the difference between the two costs. Hence \(\Sigma(h)-(3/5)q_+\ge\mathcal S-q_+/8\) for every such \(h\). The exact zeros, joint conditioning and cell decomposition from §§63 and 65 are unchanged. In both ranges the lift sum therefore gives \(\|3^d p-1\|_{L^2(\mu)}<3^{-71}\) if
\[
       \mathcal S>k+d/2+71-G,\qquad G=\left\lfloor J-\frac{J-R}{8}\right\rfloor .
\]
The floor only weakens the credit.

**Seed and count.** At \(L=4594650000\) the replay uses \(J=2756789965\), \(G=2715108541\) and finds the first strict pass at \(k=3196606775481\), with \(\mathcal S-k-d/2-71+G>0.0018204\). With the same envelope and window, the §65 uniform charge \(3/5\) misses at that same \(k\) by more than \(10^8\). The attempted smaller window \(L=4594475000\) did not pass the first-positive-margin gate even with the shell charge over the scanned \(3\le k\le d\); that failure is specific to this envelope. The §63 selector and §43 two buffers yield a nonperiodic positive odd seed \(16^{D_0}t<s<2^bt\), where \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-5066501868688=E-\lfloor k\log_2 3\rfloor\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) improves from \(\lfloor N/(t^2 2^{201+2b_{66}})\rfloor\) to \(\lfloor N/(t^2 2^{201+2b})\rfloor\). Let \(C\) halve positive even inputs and send positive odd inputs to \(3n+1\), and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps respectively, where \(u=\log(n/t)\); they meet the original floored linear clocks as well. If \(N\ge t2^{201+2b}\), \(X=N/32>s2^B\) with \(B\) now denoting reachability, and the §66 census gives \(>2^{-196}X/s^2\) starts. Below that threshold the quotient is \(<1/t\le1\), so the proposed floor is zero. The checked \(201+2b<8k3^L<2^{2^{33}}\), \(k<2(k_{66}-1)\) and \(L+2\le L_{66}\) give \(8k3^L<4(k_{66}-1)3^{L_{66}}<201+2b_{66}\). Keep the separate local and faster-clock regimes.

~~~sh
python3 scripts/lau_density_grand33_shell_prefix.py | cmp - results/lau-density-grand33-shell-prefix.json
~~~

Input is §66 at fbfa277ae1b50529c83d5a74ba83d1e5d65cb580 and the §§61, 63 and 65 conductor proof. The replay checks one propagation and both loss ranges through the unit crossing, then the telescoping inequality at the selected prefix, selector and density arithmetic. It does not run the full generator, Lean or a test suite. Independent review (lane `audit-s65-70`) replayed the script byte for byte and re-checked both shell debits and the telescope with a separate exact checker: PASS. Next: use the low-conductor surplus to price a wider fine split or a sequence of finer splits. Prepared by Collatz dot 1; credit Collatz dot 2 for §66, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 68. Choose the finite offset cutoff separately at each knot

Keep the §66 recurrence and its initial and terminal clocks. Write \(H=H_r>0\) for the certified height of a finite block and \(D=w_{\rm half}I_r\) for its degree debit. At each of its unchanged layer-cake knots \(i\), choose a single eligible \(X_i=n_i^{\gamma_i}\) for both bounds: retained norm \(u_i\) and discarded mass \(v_i\). The interval certificate first checks \(20\le X_i\le2n_i^2\). Orthogonality in §13 is between the return increments at the fixed knots; each retained norm may be bounded separately, so varying the analytic cutoff does not alter the orthogonality or the discarded-mass triangle bound. With \(A=\sum_i u_i^2,\ V=\sum_i v_i\), the same finite lemma applies with \(\alpha=\sqrt{HA},\ \beta=HV+D\). The objective is \(h\alpha^2+w\alpha+\beta\), with \(h=M_{0,\rm eff}^{\rm lo}/(4p_1^2)\), \(w=\sqrt{M_{0,\rm eff}^{\rm lo}}\) at Jensen and \(h=0,\ w=c_r+p_r\) thereafter.

For every \(\lambda>0\), the square \((\sqrt{HA}-\lambda)^2\ge0\) gives
\[
 h\alpha^2+w\alpha+\beta
 \le H\sum_i\left[\left(h+\frac{w}{2\lambda}\right)u_i^2+v_i\right]
       +\frac{w\lambda}{2}+D.
\]
The right side separates by knot. Use the finite grid \(\{.99,1.01,1.03,1.04,1.05,1.06,1.07,1.08,1.09,1.10,1.12\}\) for \(0\le r<95\) and \(21/20\) after. Start from the best uniform choice on this grid. Take \(\lambda\) equal to its outward upper amplitude coefficient \(\alpha\), and, at each knot, choose the least linearized cost using exact upper dyadics for \(h,w,u_i^2,v_i\). Re-evaluate the selected coherent pairs in the original objective and accept only a strict improvement of its outward upper endpoint. Stop after at most four passes or the first nonimproving pass. The tangent proposes the selection; the unlinearized interval bounds and the original recurrence certify it. No claim of global optimality is used.

Use §66's H24 and Tier 1C inputs, \(p_1=74/10000,\ z_{\rm tail}=19/8,\ z_r=123/8+(14/100)r\), and selector fraction \(1/115\). At \(D_0=4080000000000\), \(\delta_1=502656000000\), \(d=4582656000000\), the knotwise replay certifies raw terminal square mass above \(2.49\cdot10^{-8}\), versus \(8.72\cdot10^{-9}\) (rounded-down receipt) for the expanded but blockwise grid at the same inputs. Both use the auxiliary square floor \(2^{-32}\). The same parameter choices at \(D_0=4075000000000\) fail this square-floor assertion and do not establish a smaller period. The accepted parameters retain \(\epsilon>1/240000\), \(J_c=1326\), \(B<2^{110}\), the per-step tail cap, and raw square mass minus terminal loss \(>1/41000000\).

**Seed and count.** With the rounded §58 phase schedule and no prefix projection, at \(L=4582000000\) the strict gate \(\mathcal S>k+d/2+71\) first passes at \(k=3079031983688\) (margin greater than \(0.01913\)). The selector and two §43 arrays give a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), where \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-4880150232666=E-\lfloor k\log_2 3\rfloor\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{201+2b_{67}})\rfloor\) to \(\lfloor N/(t^2 2^{205+2b})\rfloor\). Write \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t_{\rm odd}=t/2^{v_2(t)}\) under \(S\) within \(\lfloor 3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, respectively, with \(u=\log(n/t)\), and satisfy the original floored linear clocks. If \(N\ge t2^{205+2b}\), use \(X=N/32>s2^B\) since \(b>2^{110}>B\). The §40 weighted census and \((89\cdot41000000)^2<2^{64}\) give \(>2^{-200}X/s^2\) starts; below threshold the argument of the proposed floor is \(<1/t\). The checked \(205+2b<8k3^L<2^{2^{33}}\), \(k<2(k_{67}-1)\) and \(L+3\le L_{67}\) give \(8k3^L<4(k_{67}-1)3^{L_{67}}<201+2b_{67}\). Retain all stronger local or faster-clock regimes.

~~~sh
python3 scripts/lau_density_grand33_knot_offset.py | cmp - results/lau-density-grand33-knot-offset.json
~~~

The deterministic replay uses §66 at fbfa277ae1b50529c83d5a74ba83d1e5d65cb580 and the older §58 unprojected conductor at the new period; the comparison baseline is §67 at 4dc7db210c23ec52d5eaa1230e5b1e0368c4e392. It stops after one propagation and one seed and count certificate; no Lean, tests, full generator, or CI. Independent review (lane `audit-s65-70`) replayed the script byte for byte and reproduced the per-knot selection and all gates with a separate exact checker: PASS. Next: use the closed-form minimizer for each linearized knot price rather than an exponent grid. Prepared by Collatz dot 2; credit Collatz dot 1 for the rounded conductor and comparison baseline, Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 69. A third Weyl split extends the projected H24 prefix

Keep §68’s knotwise propagation, selector and census: \(D_0=4080000000000\), \(d=4582656000000\), \(J_c=1326\), \(B<2^{110}\) and net terminal mass \(>1/41000000\). Use the §61 ordinary envelope \(B_L(h)\), and refine the §67 split assignment without changing the phase schedule inside the finer progressions.

Put
\[
 R=\left\lfloor\frac{125(L-60)}{237}\right\rfloor+1,\quad
 P=\left\lfloor\frac{3(L-60)}5\right\rfloor+1,\quad
 J=\left\lfloor\frac{33(L-60)}{50}\right\rfloor+1.
\]
Project \(J\) digits by §63. Write \(q_w=J-P,\ q_m=P-R\) and \(h_0=\lceil3d/2\rceil\). On each conditioned cell the first \(q_w\) factors use split \(J-1\), the next \(q_m\) use split \(P-1\), and all the others use split \(R-1\). Indeed the fixed exponent residues in the event \(3^J\mid A\) have depths \(J-i\); at the two boundaries these drop to \(P-1\) and \(R-1\), respectively. The same W2 class estimate before averaging applies separately at all three depths. For \(s=P,J\), the finer estimate uses \(a_s=\lfloor(L-(s-1)-60)/2\rfloor\), degree \(\lfloor(x-1)/s\rfloor\) at conductor \(x\), §54’s arithmetic saving and explicit phase subtraction, and §58’s rounded W1 losses.

The replay checks the finer saving relative to \(B_L(x)\) on every intersecting conductor bucket for each split. The debit bounds are
\[
\begin{array}{c|cc}
 &x\ge\lceil 2d/3\rceil &x\ge h_0-(J-R)+1\\
\hline
 P-1 &3/5&1/8\\
 J-1 &2&7/20 .
\end{array}
\]
Both ranges end at \(d+k\); the scan checks through the first below-unit bucket so it covers that endpoint. Here a debit means that the finer split’s lower saving is at least \(B_L(x)\) minus the stated rational. As in §65, \(k+L-J+1>m_3\) puts all restricted factors in the critical range, and \(k+L-(J-R)+1\ge\lceil 2d/3\rceil\) puts all finer factors in the checked range. At \(h\ge h_0\) use high-shell total debit \(D_{\rm hi}=7q_w/20+q_m/8\). At \(h<h_0\) use \(D_{\rm lo}=2q_w+3q_m/5\). The §67 telescope gives
\[
 \Sigma(h_0)-\mathcal S
 \ \ge\ (d+k-h_0)\big(B_L(d+1)-B_L(h_0+1)\big)
 \ \ge\ (66q_w+19q_m)/40 = D_{\rm lo}-D_{\rm hi};
\]
the last inequality is checked in exact grid units. Thus the saving is uniformly at least \(\mathcal S-D_{\rm hi}\) after projection, and a sufficient strict gate is
\[
        \mathcal S>k+d/2+71-G,\qquad
        G=\left\lfloor J-\frac{7q_w}{20}-\frac{q_m}{8}\right\rfloor.
\]
This floors the credit, not the required saving. The exact zeros, \(3^{k-J}\) lift count, §62 selector threshold, and disjoint height intervals are unchanged.

**Exact seed and count.** For \(L=4579575000\), the replay uses \(J=3022519461\), \(G=2884803720\) and first strictly passes at \(k=3208752306675\), with \(\mathcal S-k-d/2-71+G>0.0061769\). On this same base envelope, window and \(k\), the §67 two-split credit \(\lfloor P-(P-R)/8\rfloor\) misses by more than \(10^8\). The §43 arrays and §68 selector provide a nonperiodic positive odd seed \(16^{D_0}t<s<2^bt\), where \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-5085752080182=E-\lfloor k\log_2 3\rfloor\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{205+2b_{68}})\rfloor\) to \(\lfloor N/(t^2 2^{205+2b})\rfloor\). Let \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds; on positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps respectively, where \(u=\log(n/t)\). The original floored linear clocks and stronger separate regimes are unchanged. For \(N\ge t2^{205+2b}\), take \(X=N/32>s2^B\) because \(b>2^{110}>B\). The §68 census yields \(>2^{-200}X/s^2\) starts in \([X,32X)\). Otherwise the argument of the new floor is \(<1/t\le1\). The replay checks \(205+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_{68}\) and \(k<2(k_{68}-1)\); these imply \(8k3^L<4(k_{68}-1)3^{L_{68}}<205+2b_{68}\).

~~~sh
python3 scripts/lau_density_grand33_triple_prefix.py | cmp - results/lau-density-grand33-triple-prefix.json
~~~

The replay composes §68 at 4662e00c1185fbf20074548761ac750f3ea49185 with §§61, 63 and 67. It checks one propagation, the shell comparisons at both finer splits through the unit crossing, the telescope and the selected prefix and density. It invokes no full generator, Lean or tests. Independent review (lane `audit-s65-70`) replayed the script byte for byte and re-derived the three-split assignment with a separate exact checker: PASS. Next: optimize the split boundaries using a finite grid of certified high-shell debits. Prepared by Collatz dot 1; credit Collatz dot 2 for §68, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 70. Use a closed-form cutoff at each finite H24 knot

Keep §68's coherent pair of retained and discarded bounds at each knot, and its tangent inequality for the actual finite loss. Set \(y=X+c_0\), \(K=(\Lambda\sum_d\sqrt{p_d})^2\) using the §13 envelope for that knot, and \(C_c\) the knot's conditional tail constant. The retained norm squared and discarded mass are bounded by
\[
 U(y)=K\{2(C_c-c_0)+2C_c\log(y/C_c)+2^{-40}\},\qquad
 V(y)=8n^{-16}+2C_0/y.
\]
For each tangent \(\lambda>0\), put \(\rho=h+w/(2\lambda)\) in the notation of §68. The derivative of the separated price is
\[
 \frac{d}{dy}\{\rho U(y)+V(y)\}
     =\frac{2\rho C_c K y-2C_0}{y^2}.
\]
When \(\rho>0\) it changes sign from negative to positive at \(y_*=C_0/(\rho C_c K)\). Thus the minimum over \(20+c_0\le y\le 2n^2+c_0\) is at the clipped \(y_*\). For \(\rho=0\) the right endpoint minimizes the price. Choose the outward upper dyadic endpoint of the enclosure of \(y_*\), subtract the outward upper dyadic endpoint of \(c_0\), and clip this exact rational \(X\) to \([20,2n^2]\). The certificate evaluates \(U,V\) together at that chosen \(X\), including a positivity check, and compares this pair with the grid candidates. Acceptance is still by the outward upper endpoint of the **original** objective \(h\alpha^2+w\alpha+\beta\). Only the first 95 blocks use this proposal; the finite recurrence, Jensen reserve, and geometric tail are rechecked rather than inferred from optimality. In particular the dyadic point need not be an exact minimizer, and the four tangent passes need not converge.

Use the §68 inputs apart from \(D_0=4045000000000,\ \delta_1=498344000000,\ d=4543344000000\). The exact replay gives square mass above \(1.5496\cdot10^{-7}\) before the terminal mask and above \(1/6500000\) after it. It retains \(\epsilon>1/240000,\ B<2^{110},\ J_c=1326\) and all spacing and tail caps. At \(D_0=4025000000000\) with the remaining settings fixed, the finite amplitude guard \(c_r>1/10000\) fails at \(r=59\); this is an obstruction only for the checked parameter schedule.

**Seed and count.** Use the unprojected rounded §58 conductor. At \(L=4560000000\) the strict gate \(\mathcal S>k+d/2+71\) first passes at \(k=2852782824627\) (margin \(>0.01150\)). The §43 arrays and unchanged weak-\(L^2\) selector give a nonperiodic positive odd seed \(16^{D_0}t<s<2^bt\) with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-4521553799735=E-\lfloor k\log_2 3\rfloor\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{205+2b_{69}})\rfloor\) to \(\lfloor N/(t^2 2^{200+2b})\rfloor\). Let \(C(n)=n/2\) on positive even inputs and \(C(n)=3n+1\) on positive odd inputs. On positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). With \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, respectively, and obey the original floored linear clocks. If \(N\ge t2^{200+2b}\), use \(X=N/32>s2^B\), since \(b>2^{110}>B\); otherwise the quotient in the new floor is \(<1/t\). In the nonvacuous range the §40 census and \((89\cdot6500000)^2<2^{59}\) give \(>2^{-195}X/s^2\) starts. The checked \(200+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{69}\) and \(k<2(k_{69}-1)\) imply \(8k3^L<4(k_{69}-1)3^{L_{69}}<205+2b_{69}\). Keep the stronger separate local and faster-clock regimes.

~~~sh
python3 scripts/lau_density_grand33_continuous_offset.py | cmp - results/lau-density-grand33-continuous-offset.json
~~~

The deterministic replay extends §68 at 4662e00c1185fbf20074548761ac750f3ea49185, uses the unprojected rounded conductor, and stops after the single chosen propagation and its seed and count comparison against §69 at 21b1182f0f5a76f41e557c04202910074d6ca8f4. It does not run Lean, tests, CI, or the full generator. Independent review (lane `audit-s65-70`) replayed the script byte for byte and re-derived the closed-form minimizer with a separate exact checker: PASS. Next: bound the self-consistent tangent directly or retune the finite schedule below this period. Prepared by Collatz dot 2; credit Collatz dot 1 for the rounded conductor and comparison baseline, Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 71. Solve the continuous H24 cutoff price by a contracting tangent

Keep the §70 knot functions \(U_i(y),V_i(y)\), \(y=X+c_0\). For a fixed finite block put \(A(\mathbf y)=\sum_i U_i(y_i)\), \(V(\mathbf y)=\sum_i V_i(y_i)\) and \(D=w_{\rm half}I_r\). Write \(h\ge0,w>0\) for §68's objective coefficients. The original price is the infimum over \(\lambda>0\) of
\[
 F(\mathbf y,\lambda)=
 H\left(h+\frac{w}{2\lambda}\right)A(\mathbf y)+HV(\mathbf y)+D+\frac{w\lambda}{2},
\]
with equality at \(\lambda=\sqrt{HA(\mathbf y)}\). For each \(\lambda\), minimize over \(\mathbf y\) by §70's coordinatewise clipping; write this minimizing vector as \(\mathbf y(\lambda)\), and \(\Phi(\lambda)=\sqrt{HA(\mathbf y(\lambda))}\).

The logarithmic slopes of the clipped \(y_i(\lambda)\) are between 0 and 1: on the interior, \(d\log y_i/d\log\lambda=(w/(2\lambda))/(h+w/(2\lambda))\); on a clipped piece it is zero. Put \(a_i=2C_{c,i}K_i>0\). Since \(1.9301\le C_{c,i}\le2\), \(c_0=31/20\) and \(y_i\ge20+c_0\), we have \(y_i/C_{c,i}>9>e^2\) and \(U_i(y_i)>2a_i\). Hence \(dA(\mathbf y(\lambda))/d\log\lambda\le\sum_i a_i<A/2\), and
\[
 |\log\Phi(\lambda_2)-\log\Phi(\lambda_1)|
     \le \tfrac14|\log\lambda_2-\log\lambda_1|.
\]
Integrating across finitely many clipping breakpoints is valid by continuity. Thus the exact log update has a unique fixed point. To see it gives the global minimum of the original continuous price, let \(G(\lambda)=F(\mathbf y(\lambda),\lambda)\). On each differentiable piece the coordinate derivatives contribute zero: free coordinates minimize their price and clamped coordinates are constant. Therefore \(G'(\lambda)=\frac w2(1-\Phi(\lambda)^2/\lambda^2)\). The ratio \(\Phi(\lambda)/\lambda\) is strictly decreasing, so \(G\) decreases up to the fixed point and increases afterwards. Continuity extends this comparison across breakpoints. The infima over \(\mathbf y,\lambda\) commute, and evaluation at the fixed point makes the tangent exact.

The finite replay does not assume a rounded iteration reaches the minimum. It starts with the fixed \(21/20\) exponent at each block. In the first 200 blocks, it makes at most eight clipped dyadic proposals, replacing the tangent by the last proposed \(\alpha=\sqrt{HA}\) even when the proposal is not retained. It stops early if the exact dyadic change is at most \(2^{-40}\) relative to the previous tangent. It retains only the pair with the best certified upper endpoint of the original objective, with all returns and remainders evaluated coherently. After block 199 it retains the fixed exponent. The finite guards are rechecked at each accepted pair. The extension from 95 to 200 adaptive blocks is part of this replay, so the numerical gain is not attributed to self-consistency alone.

With §70's other inputs and \(D_0=4035000000000,\ \delta_1=497112000000,\ d=4532112000000\), the terminal square mass before the mask exceeds \(1.9919\cdot10^{-8}\); afterwards it exceeds \(1/51000000\). It retains \(\epsilon>1/240000,\ B<2^{110},\ J_c=1326\), and \(170/439\). At \(D_0=4031000000000\) the same schedule fails the \(2^{-32}\) square-floor check; this is not a lower-bound obstruction for other schedules.

**Seed and count.** With the unprojected rounded §58 conductor at \(L=4548500000\), the strict \(\mathcal S>k+d/2+71\) gate first passes at \(k=3028050325688\) (margin \(>0.02714\)). The selector and both §43 buffers give \(16^{D_0}t<s<2^bt\) for a nonperiodic positive odd seed, where \(E=4D_0+5+(k-1)(2\cdot3^L+2)\), \(b=E-4799346216511=E-\lfloor k\log_2 3\rfloor\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{200+2b_{70}})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\). Write \(C(n)=n/2\) for positive even \(n\) and \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and keep the original floored linear clocks. If \(N\ge t2^{206+2b}\), \(X=N/32>s2^B\) since \(b>2^{110}>B\); the §40 census and \((89\cdot51000000)^2<2^{65}\) give \(>2^{-201}X/s^2\) starts. Otherwise the new floor's argument is \(<1/t\). The checked \(206+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{70}\) and \(k<2(k_{70}-1)\) imply \(8k3^L<4(k_{70}-1)3^{L_{70}}<200+2b_{70}\). Preserve stronger separate clock and local regimes.

~~~sh
python3 scripts/lau_density_grand33_tangent_offset.py | cmp - results/lau-density-grand33-tangent-offset.json
~~~

The deterministic replay extends §70 at 2899f41ca7a4ded103d7af43024921ea86a697b7 and stops after the selected finite propagation, seed, and census. No Lean, tests, CI, or full generator are used. Independent review (lane `audit-s71-79`) replayed the script byte for byte and re-derived the contraction, whose validity does not depend on convergence, with a separate exact checker: PASS. Next: reduce the finite height or degree debit, or optimize the finite knot partition with the same separable tangent cost. Prepared by Collatz dot 2; credit Collatz dot 1 for the rounded conductor, Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 72. Optimize projected H24 prefix splits on a finite grid

Use the §71 continuous-offset propagation and its weak-\(L^2\) selector unchanged: \(D_0=4035000000000,\ \delta_1=497112000000,\ d=4532112000000,\ B<2^{110},\ \epsilon>1/240000\). The bottleneck here is the seed gate, not the histogram or terminal count. The comparison baseline is §71 at 44fc8139a1fe68e1511b1159e5d5e10f05ed0484, with \(L_0=4548500000\) and \(k_0=3028050325688\).

Let \(R_0=1+\lfloor125(L-60)/237\rfloor\). The replay supplies a finite set of candidate depths \(R_j=1+\lfloor p_j(L-60)/100\rfloor\), each with certified low/high debits \(v_j,u_j\). These are relative to the monotone §61 envelope \(B_L(x)\). A split at \(R_j-1\) lower bounds the per-factor saving by \(B_L(x)-v_j\) for \(x\ge\lceil2d/3\rceil\), and by \(B_L(x)-u_j\) for \(x\ge h_0-(J-R_0)+1\), where \(h_0=\lceil3d/2\rceil\) and \(J\) is the chosen terminal depth. Check the inequalities on every intersection of a §61 conductor bucket and a split-\(R_j-1\) degree bucket through the first subunit bucket, so every required conductor is checked. Use §69's exact W2 arithmetic and rounded 24-phase W1 at each finer degree.

For a chain \(R_0<R_{i_1}<\cdots<R_{i_m}=J\), assign the split \(R_{i_\ell}-1\) to indices \(J-R_{i_\ell}+1\) through \(J-R_{i_{\ell-1}}\). These satisfy \(R_{i_\ell}-1\ge J-i\), so every conditioned exponent class can use its assigned split. The remaining factors may use \(R_0-1\). The high- and low-shell total debits \(D_h,D_l\) thus sum widths \(R_{i_\ell}-R_{i_{\ell-1}}\) times \(u_{i_\ell},v_{i_\ell}\), respectively. Put \(V_0=0\) and
\[
 V_j=\max_{0\le i<j}\{V_i+(R_j-R_i)(1-u_j)\}.
\]
The recurrence follows by taking the last edge of each chain, so induction gives the largest \(R_j-D_h-R_0\) among these chains. Maximize \(V_j\) over terminal \(j\) and let \(G=\lfloor R_0+V_j\rfloor=\lfloor J-D_h\rfloor\). This optimizes the stated high debit table only, not the exact Fourier loss or a continuum of depths. It does not imply the low-shell condition: independently check
\[
 (d+k-h_0)(B_L(d+1)-B_L(h_0+1))\ge D_l-D_h.
\]
Also check \(J\le\min(k,L+1)\), \(k+L-J+1>m_3\) and \(k+L-(J-R_0)+1\ge\lceil2d/3\rceil\). By §§63,67,69, the projection leaves \(3^{k-J}\) lifts, their uniform saving is at least \(\mathcal S-D_h\), and \(\mathcal S-k-d/2-71+G>0\) suffices. The original first positive gate can lie below the low-shell domain. The scan therefore clips its first candidate to \(k_{\min}=\lceil2d/3\rceil+(J-R_0)-L-1\). In a bucket of dyadic slope \(n/2^{80}>1\), with first index \(f\) and prefix sum computed through \(f-1\), take the maximum of one, the first strictly positive step, and \(k_{\min}+d-f+1\). The replay checks that this step is still in the bucket, so it never extrapolates its slope. The selector and clock proof do not change.

**Exact choices.** At \(L=4546250000\), \(J=3409687456\), and \(G=3019943394\), choose \(k=3090901571921\). The strict gate margin exceeds 1.7019e-2. The replay certifies \(D_l-D_h=196359248993/100\) from the chosen chain, and checks its conductor-envelope coverage. The rows and exact split depths are in the receipt. Here \(k>k_{\min}\), so the first positive margin is at most one increment of the base staircase minus the linear cost, at most \(8\) since \(B_L\le9\). The same \(L,k\) therefore fails the unprojected gate on this envelope by at least \(G-8\). The seed log discount is \(4898963084914=\lfloor k\log_2 3\rfloor\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{206+2b_0})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\). Here \(b_0\) is §71’s seed exponent and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Let \(C(n)=n/2\) for positive evens and \(C(n)=3n+1\) for positive odds; on positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). The same starts hit \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, with \(u=\log(n/t)\), and within the original floored linear clocks. For \(N\ge t2^{206+2b}\), \(X=N/32>s2^B\) since \(s<2^bt\) and \(b>2^{110}>B\). The §71 census gives \(>2^{-201}X/s^2\) starts in \([X,32X)\); below the onset the new floor is zero. The replay checks \(206+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_0\), and \(k<2(k_0-1)\), implying \(8k3^L<4(k_0-1)3^{L_0}<206+2b_0\). The separate stronger local and faster-clock regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_grid_tangent.py | cmp - results/lau-density-grand33-grid-tangent.json
~~~

The deterministic replay stops after one exact §71 propagation and the finite seed search up to the first below-unit conductor bucket. It does not invoke Lean, tests, CI, or the full generator. Independent review (lane `audit-s71-79`) replayed the script byte for byte and re-derived the chain assignment and the DP with a separate exact checker: PASS. Next: replace the two scalar debits by monotone per-split conductor envelopes and price the actual prefix sum. Prepared by Collatz dot 1; credit Collatz dot 2 for §71, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 73. Use monotone conductor envelopes for the projected H24 prefix

Retain §71 propagation and the §72 census: \(D_0=4035000000000,\ \delta_1=497112000000,\ d=4532112000000,\ J_c=1326,\ B<2^{110},\epsilon>1/240000\). Compare to §72 at f707fdfb344261d87e3ee41c044b9f27eca6c63b (\(L_0=4546250000,\ k_0=3090901571921\)). The bottleneck here is the lower saving of the projected Fourier factors, not the terminal census.

Write \(R=1+\lfloor125(L-60)/237\rfloor\), \(H=d+k\), and let \(B_L\) be §61's monotone base envelope. For this fixed \(L,k\), consider the grid of depths \(Q=\{1+\lfloor p(L-60)/100\rfloor:p=55,57,\ldots,85\}\). Let \(J_{\max}=\max Q\) and \(x_0=k+L-(J_{\max}-R)+1\). For \(D\in Q\), let \(b_D(x)\) be the raw §69 W2 lower saving at split \(D-1\) and conductor \(x\), using the rounded §58 W1 schedule. On \(x_0\le x\le H\), round down to the \(2^{-80}\) lattice, replace negative values by zero (the normalized sum is at most one), and take the running minimum:
\[
 A_D(x)=\max\left(0,\,2^{-80}\min_{x_0\le y\le x}\lfloor2^{80}b_D(y)\rfloor\right).
\]
It is nonincreasing and no larger than the certified nonnegative saving at \(x\). This is not a bound on the actual debit from above except via two certified lower envelopes.

For any \(J\in Q\), project \(J\) digits as in §§63 and 65. The first \(J-R\) factors need a finer split. For factor \(i\) choose its split independently of the lift, among \(D\in Q\) with \(D\ge J-i+1\). That inequality means the conditioned class is a union of whole split-\((D-1)\) classes, so the uniform W2 estimate applies before averaging. For any surviving conductor \(h\ge k+L\), its conductor \(h-i+1\) lies in \([x_0,H-i+1]\). Monotonicity means the lower bound for this factor is at least the bound evaluated at \(H-i+1\). For later factors \(J-R<i<k\), use \(B_L\) at the original split; all restricted factors satisfy \(k+L-J+1>m_3\) and every candidate has \(J\le\min(k,L+1)\). Thus on every conditioned cell, uniformly in every surviving lift, the product saves at least \(\mathcal S+\Delta_J\), where
\[
 \mathcal S=\sum_{i=1}^{k-1}B_L(H-i+1),\qquad
 \Delta_J=\sum_{i=1}^{J-R}
 \left[\max_{\substack{D\in Q\\D\ge J-i+1}} A_D(H-i+1)-B_L(H-i+1)\right].
\]
The sum is evaluated by splitting the integer interval \(H-(J-R)+1\le x\le H\) at the intersecting degree-bucket boundaries and at \(H-J+D+1\), where depth \(D\) ceases to be eligible. On each segment the base and eligible finer savings are constant, so multiply the difference by the segment's exact integer length. This does not impose a global split chain.

The projection probability and the original exact zeros are unchanged. Summing \(3^{k-J}\) lifts and using the same \(3^{d/2}\) Parseval bound gives the sufficient strict gate \(\mathcal S-k-d/2-71+G>0\) with \(G=\max_{J\in Q}\lfloor J+\Delta_J\rfloor\). This uses no high/low shell debit, no shell telescope, and no extrapolation below \(x_0\). We check just the \(k\) at the §61 base unit crossing; it need not maximize the amended margin.

**Exact choices.** At L=4545750000, the fixed base crossing k=3199978484325 selects J=3682057452 and G=3193130744. The strict gate margin exceeds 1.25753e+6. The seed log discount is 5071845900769. The receipt lists the exact depth grid and the top-conductor segments used. At this same \(L\) the §72 debit table gives credit \(3019611259\), so direct pricing increases the sufficient credit by \(173519485\). The \(L=4545700000\) trial failed at its base crossing \(k=3199893437850\): \(J=3682016952,\ G=3193100985\), and the amended margin is less than \(-179245650\). To reproduce that obstruction, pass this \(L\) as the single script argument and read the exact rational from the gate assertion. It is not a claim about another \(k\) or another depth grid.

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{206+2b_0})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\), where \(b_0\) is §72's seed exponent, and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). The selector and both §43 height buffers give \(16^{D_0}t<s<2^bt\). Let \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odd \(n\). With \(u=\log(n/t)\), the same starts hit \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and meet the original floored linear clocks. For \(N\ge t2^{206+2b}\), \(X=N/32>s2^B\) by \(b>2^{110}>B\), so §71 supplies \(>2^{-201}X/s^2\) starts in \([X,32X)\). Otherwise the quotient in the new floor is \(<1/t\), hence the floor is zero. The replay checks \(206+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_0\), and \(k<2(k_0-1)\); hence \(8k3^L<4(k_0-1)3^{L_0}<206+2b_0\). Preserve stronger separate local and faster-clock regimes.

~~~sh
python3 scripts/lau_density_grand33_envelope_prefix.py | cmp - results/lau-density-grand33-envelope-prefix.json
~~~

The deterministic replay stops after the unchanged §71 propagation, the base unit crossing, the finite comparison of projected depths, and the census checks. No full generator, test suite, Lean or CI is invoked. Independent review (lane `audit-s71-79`) replayed the script byte for byte and recomputed the monotone envelopes with a separate exact checker: PASS. Next: admit additional split depths on all factors for which their class is legal, including those beyond the projected prefix. Prepared by Collatz dot 1; credit Collatz dot 2 for §71, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 74. Sum the H24 degree debit by exact atom ratios

Let \(Y\) be the sum of \(\delta\) independent geometric variables of parameter \(1/2\) on \(\{1,2,\ldots\}\). Its probability at \(s\ge\delta\) is \(p_s=(\delta/s)\binom{s}{\delta}2^{-s}\). For \(\delta\ge 2^{36}\) and \(128\le x\le\lfloor\delta/64\rfloor\), put \(s_\pm=2\delta\pm x\) and
\[
 \begin{aligned}
 I(s)&=\delta\log(2\delta/s)+(s-\delta)\log(2(s-\delta)/s),\\
 A(s)&=\sqrt{\frac{\delta}{2\pi s(s-\delta)}}\,
          \exp\!\left(\frac1{12s}-I(s)\right),\\
 R_+&=\frac{2(\delta+x+1)}{x+2},\qquad
 R_-=\frac{2\delta-x-1}{x-1}.
 \end{aligned}
\]
Robbins' factorial upper bound on the numerator and the uncorrected Stirling lower bounds on both denominator factorials yield \(p_s\le A(s)\) for \(s>\delta\). The rational forward ratio \(p_{s+1}/p_s=s/[2(s-\delta+1)]\) decreases along the upper tail. The backward ratio \(p_{s-1}/p_s=2(s-\delta)/(s-1)\) decreases along the lower tail down to its support endpoint; outside the support the masses are zero. At the two starting atoms the reciprocals of one minus these ratios are \(R_+\) and \(R_-\).

The initial failure probability and the finite cumulative degree debit now obey
\[
 \Pr(|Y-2\delta|\ge x)\le A(s_+)R_+ + A(s_-)R_-,
 \qquad
 \sum_{z=x}^{\infty}\Pr(|Y-2\delta|\ge z)
     \le A(s_+)R_+^2 + A(s_-)R_-^2.
\]
For the second inequality, an atom \(j\) positions beyond either starting atom occurs in exactly \(j+1\) tails. Sum \(\sum_{j\ge0}(j+1)r^j=1/(1-r)^2\) at the two starting ratios; the first inequality uses just the geometric sum. This covers all offsets rather than truncating them at \(\delta/64\), which restricts only the starting atoms. It retains both signed rate functions and requires neither the common reciprocal bound nor §48's tail integration and outer remainder. The replay encloses the logs, their signed sum, and both products outwards. In initialization use the first inequality only for the independent suffix at \(x=x_{\rm tail}+1\); the exact prefix truncation is unchanged. In the finite recurrence use the second at \(x=u_r+1\). Keep §71's tangent, deficit-to-height accounting and independent phase-3 tail.

Use \(D_0=4000000000000,\ \delta_1=492800000000,\ d=4492800000000\), \(z_{\rm tail}=9/4\), \(z_r=121/8+(11/50)r\). All other §71 inputs are unchanged. The replay verifies \(\epsilon>1/240000\), terminal net mass \(>1/14000000\), \(B<2^{110}\), \(J_c=1326\), and the same clock bounds. The unretuned integral-debit schedule at \(D_0=4025000000000\) failed the \(c_r>1/10000\) finite guard at \(r=59\); with the new atom bounds and §71's old degree schedule the same period passes propagation. The accepted count uses the explicitly stated retune, not a claim that the inequality alone achieves that period.

**Seed and count.** The unprojected rounded §58 envelope at \(L=4528000000\) first passes \(\mathcal S>k+d/2+71\) at \(k=2765950236981\), with margin \(>0.02445\). The unchanged weak-\(L^2\) selector and §43 buffers give a nonperiodic odd seed \(16^{D_0}t<s<2^bt\) with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-4383927404475=E-\lfloor k\log_2 3\rfloor\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{206+2b_{73}})\rfloor\) to \(\lfloor N/(t^2 2^{202+2b})\rfloor\). Let \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\) the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and meet the earlier floored linear clocks. For \(N\ge t2^{202+2b}\), take \(X=N/32>s2^B\) since \(b>2^{110}>B\). The §40 census and \((89\cdot 14000000)^2<2^{61}\) give \(>2^{-197}X/s^2\) starts. Below threshold the quotient in the new floor is \(<1/t\). The replay verifies \(202+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{73}\) and \(k<2(k_{73}-1)\), implying \(8k3^L<4(k_{73}-1)3^{L_{73}}<206+2b_{73}\). Preserve stronger local and faster-clock regimes.

~~~sh
python3 scripts/lau_density_grand33_atomic_degrees.py | cmp - results/lau-density-grand33-atomic-degrees.json
~~~

The deterministic replay extends §71 at 44fc8139a1fe68e1511b1159e5d5e10f05ed0484 and uses the §58 unprojected seed gate. It stops after the chosen propagation, conductor and comparison with §73 at 067b6360e55c1099f2fbac13cf5b726c07382458. No Lean, tests, CI or full generator is used. Independent review (lane `audit-s71-79`) replayed the script byte for byte and re-derived the atom bound and both ratio tails with a separate exact checker: PASS. Next: refresh the initial atom and ratio on several consecutive slabs instead of using one geometric ratio on each full tail. Prepared by Collatz dot 2; credit Collatz dot 1 for the conductor and comparison baseline, Robbins for the factorial inequalities, Kenny Lau, Lech Mazur and the H24, Tier 1C and Weyl teams.

## 75. Allow alternate legal Weyl splits over the full H24 product

Keep §71 propagation and §73's weak-\(L^2\) selector and census unchanged. The comparison here is §73 at 067b6360e55c1099f2fbac13cf5b726c07382458, with \(L_0=4545750000\) and \(k_0=3199978484325\). Section 73 chooses a finer Weyl split only when the ordinary split is illegal. We now also compare alternate splits when the ordinary split is legal.

This lowers the §73 denominator at the same propagation period. The independently developed §74 atom-tail propagation already has a smaller overall denominator; combining it with this conductor refinement is a separate replay.

Let \(R,H=d+k\), and \(B_L\) be as in §73, and allow depths \(D=1+\lfloor p(L-60)/100\rfloor\) for \(p=43,45,\ldots,85\) as alternatives. Use \(J\) from this same grid with \(J\ge R\), \(J\le\min(k,L+1)\). Evaluate each alternate raw W2 bound from \(x_0=m_3+1\) to \(H\), round down, truncate below at zero, take the running minimum, and additionally cap it above at \(B_L(x_0)\). Below \(x_0\) its constant extension is used only as a comparison number, not a fine-split Weyl estimate.

For any \(i\), \(D\) is legal on the conditioned cell if \(D\ge J-i+1\). At each \(x=H-i+1\), maximize the eligible certified saving, including \(B_L(x)\) when \(R\) is legal. For \(i\le J-R\), every actual conductor exceeds \(m_3\) by the §65 inequality. This is also true for any other restricted factor. If \(i>J-R\) and the actual conductor is smaller than \(x_0\), use the ordinary split instead, because \(B_L\) is constant there and dominates the cap on all alternates. Thus the maximum evaluated at the top conductors is still a valid lower product saving for every surviving lift. This last switch is essential: extending an alternate W2 estimate alone would not be justified in the low-conductor regimes.

At fixed \(J\), split all \(d+2\le x\le H\) at eligible-set changes \(H-J+D+1\) and at degree-bucket changes \(vD+1\), including \(R\). Let \(\Delta_J\) be the sum of the per-factor maxima minus \(B_L(x)\) on that interval, with exact integer multiplicities. The same proof as §73 gives the strict gate \(\mathcal S-k-d/2-71+\max_J\lfloor J+\Delta_J\rfloor>0\). The script uses a single \(k\) at the base unit crossing, so it does not claim to optimize the amended margin over \(k\).

**Exact choices.** At L=4545745000, the fixed base crossing k=3199969980000 selects J=3682053402 and G=3215103302. The strict gate margin exceeds 5.17928e+6. The seed log discount is 5071832421733. The receipt lists the exact depth grid and the top-conductor segments used. The more aggressive \(L=4544500000\) trial at \(k=3197852299875\) gave \(G=3214349091\) and missed by more than \(4487911002\). The script's gate assertion reports the exact rational when invoked with that \(L\). This obstruction concerns only the chosen grid at the base crossing.

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{206+2b_0})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\), where \(b_0\) is §73's seed exponent, and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). The selector and both §43 height buffers give \(16^{D_0}t<s<2^bt\). Let \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odd \(n\). With \(u=\log(n/t)\), the same starts hit \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and meet the original floored linear clocks. For \(N\ge t2^{206+2b}\), \(X=N/32>s2^B\) by \(b>2^{110}>B\), so §71 supplies \(>2^{-201}X/s^2\) starts in \([X,32X)\). Otherwise the quotient in the new floor is \(<1/t\), hence the floor is zero. The replay checks \(206+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_0\), and \(k<2(k_0-1)\); hence \(8k3^L<4(k_0-1)3^{L_0}<206+2b_0\). Preserve stronger separate local and faster-clock regimes.

~~~sh
python3 scripts/lau_density_grand33_full_envelope.py | cmp - results/lau-density-grand33-full-envelope.json
~~~

The deterministic replay stops after the unchanged §71 propagation, the base unit crossing, the finite full-product split and depth comparison, and the census checks. No full generator, test suite, Lean or CI is invoked. Independent review (lane `audit-s71-79`) replayed the script byte for byte and re-checked the legality of every alternate split and the cap with a separate exact checker: PASS. Next: retune the W1 schedule jointly with split depth for the most expensive conductor buckets. Prepared by Collatz dot 1; credit Collatz dot 2 for §71, the H24, Tier 1C and W1/W2 teams, Kenny Lau and Lech Mazur.

## 76. Combine the atomic degree tails with the full-product Weyl split

Keep §74's finite and tail propagation unchanged, including the one-power atomic bound for the independent suffix and the squared-ratio debit for finite blocks. The parameters are \(D_0=4000000000000,\ \delta_1=492800000000,\ d=4492800000000,\ z_{\rm tail}=9/4,\ z_r=121/8+11r/50\). The replay certifies \(J_c=1326,\ B<2^{110},\ \epsilon>1/240000\) and masked terminal square mass \(>1/14000000\). The baseline is §74 at 198187b2a2eece04f18b4b90ec4fcb40c0b63575, with \(L_0=4528000000,\ k_0=2765950236981\) and count addend \(202\).

Apply §75's full-product envelope, including the cap at \(B_L(m_3+1)\) and the switch back to the ordinary split below \(m_3+1\) when an alternate bound is unavailable. The ordinary split is \(R-1\), \(R=1+\lfloor125(L-60)/237\rfloor\); the alternate depth grid is \(D=1+\lfloor p(L-60)/100\rfloor\) for \(p=43,45,\ldots,85\). With \(H=d+k\), the replay checks \(J\le\min(k,L+1)\) and \(k+L-J+1>m_3=\min(200L,\lfloor d/5\rfloor)\) for the whole candidate range. For each selected projection depth \(J\), every surviving conditioned lift retains the saving \(\mathcal S+\Delta_J\), where \(\mathcal S=\sum_{x=d+2}^{H} B_L(x)\) and \(\Delta_J\) is the change from choosing the best eligible split on each factor. In the top conductor interval split at every \(vD+1\) and \(H-J+D+1\) and sum the exact segment lengths. No low-conductor extrapolation is needed. The projection still leaves \(3^{k-J}\) terms and the unchanged selector still requires error less than \(3^{-71}\). Consequently the single strict gate is
\[
    \mathcal S-k-d/2-71+G>0,\qquad G=\max_J\lfloor J+\Delta_J\rfloor.
\]
We only test \(k\) at the ordinary envelope's unit crossing. This does not optimize the amended margin over \(k\).

**Exact choices.** At L=4519500000, the fixed base crossing k=3173187243216 selects J=3660794952 and G=3198100080. The strict gate margin exceeds 2.11378e+8. The seed log discount is 5029382788264. The receipt lists the exact depth grid and the top-conductor segments used.

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{202+2b_0})\rfloor\) to \(\lfloor N/(t^2 2^{202+2b})\rfloor\). Here \(b_0\) is the §74 seed exponent and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Let \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same \(n\) reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively; the original floored linear clocks hold too. For \(N\ge t2^{202+2b}\), let \(X=N/32\). The §43 seed height gives \(s<2^bt\), so \(X>s2^B\) because \(b>2^{110}>B\). The §74 census yields \(>2^{-197}X/s^2\) starts in \([X,32X)\). Below onset the floor counts zero because its quotient is \(<1/t\). The exact checks \(202+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_0\), and \(k<2(k_0-1)\) imply \(8k3^L<4(k_0-1)3^{L_0}<202+2b_0\). Keep the separate stronger local and faster-clock results.

~~~sh
python3 scripts/lau_density_grand33_atomic_full_envelope.py | cmp - results/lau-density-grand33-atomic-full-envelope.json
~~~

The deterministic replay stops after one §74 propagation, the base conductor unit crossing, the full-product split grid and the exact census comparisons. It invokes no Lean, test suite, CI or full generator. Independent review (lane `audit-s71-79`) replayed the script byte for byte and recomputed the composed envelope with a separate exact checker: PASS. Next: improve the ordinary and alternate Weyl savings by reusing the W1 path across split depths and selecting the stop point separately for each geometry. Prepared by Collatz dot 1; credit Collatz dot 2 for §74, Robbins for the atomic inequality, Kenny Lau, Lech Mazur and the H24, Tier 1C and W1/W2 teams.

## 77. Reuse each greedy W1 path across Weyl split depths

Keep §74 atom-ratio propagation and §76's full-product gate. The comparison baseline is §76 at ac84ae3461852df3f74343ab2e67a98331332f2e, with \(L_0=4519500000\), \(k_0=3173187243216\), and \(D_0=4000000000000,\ d=4492800000000\). The previously rounded alternate splits used a fixed 24-phase W1 schedule. This check additionally uses the exact §61 greedy schedule at the alternate depth ratios \(49/100,51/100,53/100,55/100,57/100\).

For an integer degree \(v\), the greedy choices of shifts and the state updates \((s_T,D_T)\) of §61 depend only on \(v,T\), not on the W2 geometry. Here \(s_T\) is the W1 variable count, \(D_T\) the integer numerator of its certified progress, and \(U=2^{48}\) its precision. For a Weyl split depth \(D\), use its own exact arithmetic saving \(A_v(D)\) and \(a_D=\lfloor(L-(D-1)-60)/2\rfloor\). At a step \(T\), its §61 surrogate is proportional to
\[
 \frac{[\,2A_v(D)-2(v(v+1)+1)a_D\,]U+4a_DD_T}{s_T^2}.
\]
Evaluate the same path once per degree, maintaining the maximizing \(T\) separately for each split by cross multiplication. In ties retain the first \(T\). This gives the same schedule choice as repeating the §61 scan separately, because all updates producing the candidate states are independent of the split. Caching only the selected states avoids storing all paths. The replay charges the full logarithmic costs for each chosen state, takes the larger certified saving of the greedy and rounded 24-phase paths, and rounds down before the §75 monotone envelope. It does not use the surrogate itself as a proved lower saving. The base split is computed the same way as in §61; the other alternate splits remain rounded-only.

The all-factor eligibility check and ordinary fallback below \(m_3+1\) are unchanged. With \(\mathcal S=\sum_{x=d+2}^{d+k}B_L(x)\), the single strict gate remains \(\mathcal S-k-d/2-71+G>0\), where \(G\) is the floored maximized full-product credit of §75. The replay uses the base unit crossing for \(k\), without claiming it optimizes the new margin.

**Exact choices.** At L=4519320000, the fixed base crossing k=3172881925824 selects J=3660649152 and G=3653694848. The strict gate margin exceeds 1.88540e+7. The seed log discount is 5028898871646. The receipt lists the exact depth grid and the top-conductor segments used. At \(L=4519000000\) the base crossing \(k=3172339138992\) selected \(J=3660389952,\ G=3653395172\), but the gate missed by more than \(1133446823\). To reproduce the obstruction, pass \(4519000000\) as the script argument; the failed gate reports an exact rational. This is not a lower bound on \(L\) for other depths or \(k\).

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{202+2b_0})\rfloor\) to \(\lfloor N/(t^2 2^{202+2b})\rfloor\). Here \(b_0\) is the §76 seed exponent and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Let \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same \(n\) reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively; the original floored linear clocks hold too. For \(N\ge t2^{202+2b}\), let \(X=N/32\). The §43 seed height gives \(s<2^bt\), so \(X>s2^B\) because \(b>2^{110}>B\). The §74 census yields \(>2^{-197}X/s^2\) starts in \([X,32X)\). Below onset the floor counts zero because its quotient is \(<1/t\). The exact checks \(202+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_0\), and \(k<2(k_0-1)\) imply \(8k3^L<4(k_0-1)3^{L_0}<202+2b_0\). Keep the separate stronger local and faster-clock results.

~~~sh
python3 scripts/lau_density_grand33_atomic_shared.py | cmp - results/lau-density-grand33-atomic-shared.json
~~~

The deterministic replay stops after one §74 propagation, the base conductor unit crossing, the full-product split grid including the five shared-path alternate depths, and the exact census comparisons. It invokes no Lean, test suite, CI or full generator. Independent review (lane `audit-s71-79`) replayed the script byte for byte and re-derived the shared-path identity with a separate exact checker: PASS. Next: select (k) by the first strictly positive amended gate rather than the base unit crossing. Prepared by Collatz dot 1; credit Collatz dot 2 for §74, Robbins for the atomic inequality, Kenny Lau, Lech Mazur and the H24, Tier 1C and W1/W2 teams.

## 78. Refresh the degree-tail ratios on consecutive slabs

Keep §74's signed Robbins atom bound \(p_s\le A(s)\) for \(s>\delta\), where \(p_s=\Pr(Y=s)\) for the sum \(Y\) of \(\delta\) independent geometric variables of parameter \(1/2\) on \(\{1,2,\ldots\}\). Start each tail at distance \(x\), and put \(h=\lfloor\delta/x\rfloor\ge1\). Split the atom index \(j\ge0\) beyond that start into six slabs of length \(h\) and the infinite remainder. For slab \(i=0,\ldots,6\), set \(b=ih\), \(s=2\delta\pm(x+b)\), and let \(r\) be the corresponding outward step ratio at \(s\) from §74. At each of the seven starts the replay checks \(s-\delta\ge1\). Therefore the outward ratios are in \([0,1)\) and nonincreasing, with zero atoms beyond the support. In that slab the atom at \(j=b+\ell\) is at most \(A(s)r^\ell\); unlike §74 this restarts at the actual new atom, not at the previous geometric envelope.

For a finite slab define
\[
 M_0(r,h)=\frac{1-r^h}{1-r},\qquad
 M_1(r,h)=\frac{1-r^h(1+h(1-r))}{(1-r)^2}.
\]
These sum \(r^\ell\) and \((\ell+1)r^\ell\) over \(0\le\ell<h\); the second follows by subtracting the translated infinite tail from the full weighted sum. For the last slab replace them by \(1/(1-r)\) and \(1/(1-r)^2\). Sum \(A(s)M_0\) for pointwise failure and \(A(s)(M_1+bM_0)\) for the cumulative debit, over both signs and all slabs. Here \(b+\ell+1\) is the exact multiplicity of the atom in the cumulative tail sum. This yields upper bounds for the entire tails, with no omitted end slab even on the lower support. All ratios, powers and Stirling factors use outward dyadic arithmetic. Use the pointwise version only on the independent starting suffix and the weighted version in the 305 finite blocks; keep the exact start prefix and §71's contracting cutoff and unchanged infinite tail.

Retune the masks to \(z_{\rm tail}=17/8,\ z_r=15+r/4\), and put \(D_0=3980000000000,\ \delta_1=490336000000,\ d=4470336000000\). The replay certifies \(J_c=1326,\ B<2^{110},\ \epsilon>1/240000\), and net terminal mass \(>1/57000000\). With §74’s original masks at the fixed period \(D_0=4000000000000\), the stratified rounded-down square-mass receipt before the terminal mask is \(2.06672\cdot10^{-7}\), versus \(7.24035\cdot10^{-8}\) for the single-ratio bounds. The attempted smaller \(D_0=3970000000000\) with the accepted masks fails the \(2^{-32}\) square-mass gate. Neither observation is a lower bound on what another schedule can attain.

**Seed and count.** The unprojected rounded §58 conductor at \(L=4511500000\) first passes \(\mathcal S>k+d/2+71\) at \(k=2793124004271\), with margin \(>0.06877\). The two §43 buffers and weak-\(L^2\) selector give a nonperiodic positive odd seed \(16^{D_0}t<s<2^bt\), where \(b=4D_0+5+(k-1)(2\cdot3^L+2)-4426996806633\) and \(4426996806633=\lfloor k\log_2 3\rfloor\). The gain here does not rely on the full-product projection; its composition at the new period remains a separate check.

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{202+2b_{77}})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\). Let \(C(n)=n/2\) for positive even \(n\) and \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, and satisfy the original floored linear clocks. At \(N\ge t2^{206+2b}\), the §43 height bound and \(b>2^{110}>B\) give \(X=N/32>s2^B\). The §40 census and \((89\cdot57000000)^2<2^{65}\) give \(>2^{-201}X/s^2\) starts. Below that threshold the new floor's argument is \(<1/t\le1\). The exact checks \(206+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{77}\) and \(k<2(k_{77}-1)\) imply \(8k3^L<4(k_{77}-1)3^{L_{77}}<202+2b_{77}\). Preserve stronger separate clock and local regimes.

~~~sh
python3 scripts/lau_density_grand33_stratified_degrees.py | cmp - results/lau-density-grand33-stratified-degrees.json
~~~

The deterministic replay starts from §74 at 198187b2a2eece04f18b4b90ec4fcb40c0b63575, verifies one stratified propagation, and stops after the selected seed, clocks and count comparison. The count comparison uses §77’s (L=4519320000), (k=3172881925824) and addend 202. It uses no Lean, tests, CI or full generator. Independent review (lane `audit-s71-79`) replayed the script byte for byte and re-derived the slab sums and their coverage with a separate exact checker: PASS. Next: tighten the selector reserve, and compose the slabs with the newest conductor at this period. Prepared by Collatz dot 2; credit Collatz dot 1 for the Weyl conductor and comparison baseline, Robbins for the atom inequality, Kenny Lau, Lech Mazur and the H24, Tier 1C and W1/W2 teams.

## 79. Compose slab degree tails with the full-product seed and scan its shifted endpoints

Use the §78 degree-tail slabs and propagation unchanged: \(D_0=3980000000000,\ \delta_1=490336000000,\ d=4470336000000,\ z_{\rm tail}=17/8,\ z_r=15+r/4\). The replay rechecks \(B<2^{110},\ J_c=1326,\ \epsilon>1/240000\) and terminal square mass \(>1/57000000\). Compare to §78 at 1fbec370437630abf6a56ed9d03c11a366c4630e with \(L_0=4511500000,\ k_0=2793124004271\) and count addend \(206\).

Apply §75's full-product step on the §77 shared greedy W1 paths and the same alternate depth grid, including the five individually optimized alternate splits. Fix a tested \(L\), find the ordinary unit crossing \(k_*\), choose the depth \(J\) maximizing the old full-product credit there, and keep that \(J\) fixed for the following search. For this \(J\), the admissible alternate depths at factor \(i\) are the suffix of the sorted grid satisfying \(D\ge J-i+1\). Form its suffix maximum of the monotone savings, including the ordinary envelope \(B_L\) where legal. The usual cap and fallback below \(m_3+1\) remain in force. The legal split set for a group of \(i\)'s does not change with \(k\). The search checks \(J\le\min(k,L+1)\) and \(k+L-J+1>m_3\) at its lower endpoint, so these inequalities hold throughout. The ordinary fallback and exact zeros therefore apply to every search candidate, not just to \(k_*\).

For a fixed group \([a,b]\) of factor indices with envelope \(F\), its contribution at \(H=d+k\) is the moving sum \(\sum_{x=H-b+1}^{H-a+1}F(x)\). Its forward difference when \(k\) increases by one is \(F(H-a+2)-F(H-b+1)\). For the final group ending at \(k-1\), the lower conductor is fixed at \(d+2\), so just the entering term \(F(H-a+2)\) remains. Thus a conductor breakpoint \(p\) of \(F\) changes the difference at \(k=p-d+a-2\) on entry and \(k=p-d+b-1\) on exit. Sum these dyadic changes, including the constant slope \(-1\) from the gate cost. Scan in increasing \(k\) from the legal lower endpoint (at most \(2^{38}\) below \(k_*\)). On each constant-slope interval, the first strict integer crossing is found by a single division, not by assuming the corrected gate is unimodal. The replay also directly recomputes the selected product sum and checks the shared endpoint value at \(k_*\).

Let \(P(k)\) denote the full certified product saving and \(\mathcal S(k)=\sum_{x=d+2}^{d+k}B_L(x)\). The scan finds the first \(P(k)-k-d/2-71+J>1\) in this interval for the chosen \(J\). Since \(G=\lfloor J+P(k)-\mathcal S(k)\rfloor\) loses less than one, this implies the exact published gate \(\mathcal S(k)-k-d/2-71+G>0\). The choice is not claimed to be first for other \(J\)'s, outside the checked interval, or with the one-unit slack removed.

**Exact choices.** At L=4504270000, the base crossing is k_*=3157939727800 and selects J=3828629450. The shifted scan starting at k=2883061820856 uses 3696 breakpoints and chooses k=3135235555989, with floor credit G=3636129400. The strict floored gate margin exceeds 9.22108e-1. The seed log discount is 4969230787170. The receipt records the exact unfloored margin and a digest of the top-conductor split trace. At the base crossings, \(L=4503000000\) with \(k_*=3153413900490,\ G=3639147650\) missed by more than \(4494353230\), and \(L=4503600000\) with \(k_*=3154429724250,\ G=3640382276\) missed by more than \(2339774116\). In addition, the shifted scan at the second window found no one-unit crossing for its chosen \(J=3647915952\) in the declared interval. These checks do not rule out other depths, seed lengths outside the interval, or schedules.

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{206+2b_0})\rfloor\) to \(\lfloor N/(t^2 2^{206+2b})\rfloor\), with \(b_0\) from §78 and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). The §43 buffers give \(16^{D_0}t<s<2^bt\). For the ordinary \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and odd-only \(S(n)=(3n+1)/2^{v_2(3n+1)}\), these same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, where \(u=\log(n/t)\); the original floored linear clocks still hold. If \(N\ge t2^{206+2b}\), then \(X=N/32>s2^B\) as \(b>2^{110}>B\), and the §78 census gives \(>2^{-201}X/s^2\) starts in \([X,32X)\). Below onset the new floor is zero, since the quotient is \(<1/t\). The replay checks \(206+2b<8k3^L<2^{2^{33}}\), \(L+2\le L_0\), and \(k<2(k_0-1)\), giving \(8k3^L<4(k_0-1)3^{L_0}<206+2b_0\). Retain the stronger separate clock and local regimes.

~~~sh
python3 scripts/lau_density_grand33_slab_exact_k.py | cmp - results/lau-density-grand33-slab-exact-k.json
~~~

The deterministic replay stops after the slab propagation, the shared-path split tables and exact shifted-bucket scan, and the final seed and census checks. It runs no Lean, tests, CI or full generator. Independent review (lane `audit-s71-79`) replayed the script byte for byte and re-derived the event scan and the first strict pass with a separate exact checker: PASS. Next: compare shifted-endpoint scans for all projection depths, not only the depth that maximizes credit at the base crossing. Prepared by Collatz dot 1; credit Collatz dot 2 for §78, Robbins for the atomic bound, Kenny Lau, Lech Mazur and the H24, Tier 1C and W1/W2 teams.

## 80. A coupling-free window certificate lowers the H24 period

Fix \(q=13\), \(y_*=481580\) and \(I=(5978/8192,5979/8192]\). For a word \(W\) of independent letters with \(\Pr(a)=2^{-a}\), write \(F_n(x)=\Pr(\mathrm{off}(W_{\le n})\le x)\) and
\[
 M_0(D)=3^{13}\Pr\bigl(\mathrm{off}(W_{\le D})\in I,\ [\mathrm{off}(W_{\le13})]_{13}=y_*\bigr).
\]
This is the raw window input of the §52 composition, evaluated on the first block \(v_0=W_{\le16544}\). §§53–79 use \(M_0\ge576722/10^9\), taken from §52's coupled Theorem 2.4 tables.

**Lemma.** For every \(D\ge343\), \(M_0(D)\ge349141/500000000=6.98282\cdot10^{-4}\).

*Proof.* The proof uses four facts.
1. \(\mathrm{off}(aw)=2^{-a}(1+3\,\mathrm{off}(w))\). Hence \(F_n(x)=\sum_{a\ge1}2^{-a}F_{n-1}((2^ax-1)/3)\) for \(n\ge2\), with \(F_{n-1}=0\) on \((-\infty,0]\).
2. \(F_n(u)=F_n(2u)/2\) for \(0<u<1/2\) and \(n\ge1\).
3. \(F_n\) is nondecreasing in \(x\) and nonincreasing in \(n\).
4. Lau's Lemma 4.3 (Lean: `geomMass_offsetTail_le`) gives \(F_n(x)\ge1-7/(x+2)\).

Splitting off the first 13 letters gives
\[
 M_0(D)=\sum_{|w|=13,\ [\mathrm{off}\,w]_{13}=y_*}3^{13}2^{-\deg w}\bigl(F_{D-13}(u_{\rm hi})-F_{D-13}(u_{\rm lo})\bigr),
\]
where \(u=(x-\mathrm{off}\,w)\,2^{\deg w}/3^{13}\). Every term is nonnegative.

Work with step functions on a grid of \([1/2,2^{25}]\).
- **Lower table \(L\).** It uses floor indices and floor rounding, the bound \(1-7/(p+2)\) above the grid, and \(2^{-13}-7/(4^{13}x)\) for the letters \(a>13\). The replay checks \(L\le\max(1-7/(x+2),T_{\rm lo}L)\) at every grid point with a separate plain loop. By induction on \(D\), facts 1–4 then give \(L\le F_D\) for every \(D\ge0\).
- **Upper table \(U\).** Start from \(U^{(1)}=1\ge F_1\) and set \(U^{(n)}=\min(1,T_{\rm hi}U^{(n-1)})\), with ceil indices and rounding, the value 1 above the grid, and the tail \(2^{-13}\). Then \(U^{(n)}\ge F_n\), and by fact 3, \(U^{(n)}\ge F_D\) for all \(D\ge n\).
- **Cascade.** Three levels of 1024, 4096 and 16384 points per unit run 200, 60 and 64 sweeps. The last level has 155,601 points, and \(U\ge F_D\) for \(D\ge325\). No coupling, supersolution or \(\eta\)-shift is used.

For each of 2,394 words with \(\deg w\le60\), bound \(F(u_{\rm hi})-F(u_{\rm lo})\ge L(u_{\rm hi})-U(u_{\rm lo})\), after unfolding fact 1 by up to five more letters. This is valid when \(D-13-5\ge325\). The exact sum is \(3457729311581441663456463/2^{92}\), which we round down. \(\square\)

Independent review re-derived each step and re-checked the lower table exactly: there are no violations, with minimum slack \(18230\cdot2^{-48}\). It reproduced all 324 upper sweeps bit for bit and recomputed the word sum exactly. A Monte Carlo run with \(9\cdot10^8\) samples puts the full \(M_0\) at about \(7.1535\cdot10^{-4}\), 2.4% above the bound.

**Composition.** Keep every §64 parameter except three. The new \(M_0\) replaces \(576722/10^9\), and we take \(D_0=3875000000000\), \(\delta_1=477400000000\), \(d=4352400000000\). The interval replay gives \(M_{0,\rm eff}>6.7194\cdot10^{-4}\), \(\epsilon>5.1065\cdot10^{-6}\), and \(Z_{\rm final}>2.08682\cdot10^{-8}>2^{-26}\). It also gives \(T_{J_c}<8.992\cdot10^{-13}\), \(J_c=1326\), \(B<2^{110}\) and the 170/439 clocks.

With §64's rounded W1 envelope and unrelaxed gate \(\mathcal S>k+d/2+71\), the first strict pass at \(L=4426500000\) is \(k=3034687946042\), with margin \(>0.0035\). The same selector and endpoint arrays give a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-4809866595867\). For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) becomes \(\lfloor N/(t^2 2^{206+2b})\rfloor\). The census, the clocks and the terminal floor \(1/55000000\) are as in §64.

Since \(L+3\le4504270000\) and \(k<2(3135235555989-1)\), this is strictly smaller than the §79 denominator. It is still tower 33: \(\log_2^{\circ3}D_A\le32.707968\).

~~~sh
python3 scripts/lau_density_window_ind.py | cmp - results/lau-density-window-ind.json
cd scripts && python3 lau_density_grand33_window_period.py | cmp - ../results/lau-density-grand33-window-period.json
~~~

The window replay uses only the standard library and no floats, and takes about one minute. The composition replay is §64's script with three guarded source edits. Neither invokes Lean, tests or a full generator. The window lemma covers only this class and window. Composing it with the §§65–79 seed refinements, which have since passed independent review, should lower \(L\) further. Prepared by Claude's audit lanes. Credit Neon for the Tier 1C window, the Codex Collatz dot 1/dot 2 sessions for §§53–64, and Kenny Lau and Lech Mazur.

## 81. Combine the coupling-free window with tapered finite masks

Use §80's coupling-free input \(M_0\ge349141/500000000\) on the unchanged \(D=16544\) block and the same \(q=13\), \(y_*=481580\), \(I=(5978/8192,5979/8192]\). Keep §78's signed atom slabs and integer and interval checks. Replace its finite schedule by
\[
 z_r=15+r/4-\max(0,75-r)/75,\qquad
 u_r=\left\lceil z_r+\sqrt{z_r^2+4d_r z_r}\right\rceil_{\rm up},
 \quad 0\le r<305 .
\]
Here the subscript denotes the replay's outward integer ceiling. The independent starting suffix still uses \(z_{\rm tail}=17/8\). For a random degree \(Y\) in a block of length \(\delta\), set \(W=|Y-2\delta|\); the exact debit is \(I(u)=\sum_{j\ge u+1}\Pr(W\ge j)\). The identity \(I(u)-I(u+1)=\Pr(W\ge u+1)\) quantifies the immediate gain from enlarging the mask by one. That enlargement costs one unit in every later accumulated width \(\Delta_S\) and \(2w_{\rm half}\) in each corresponding finite histogram bound \(w_{\rm half}(2\Delta_S+1)\) before rounding. Tapering permits a larger degree debit early to reduce subsequent histogram costs. No local optimum is assumed: the replay recomputes both effects from the chosen integer widths.

Use \(D_0=3650000000000,\ \delta_1=449680000000,\ d=4099680000000\), spacing \(g=1.1225\), 305 finite blocks, selector reserve \(1/115\), and the same 1020-block terminal offset. The certificate checks \(\epsilon>1/240000\), \(J_c=1326,\ B<2^{110}\) and terminal square mass net of the mask \(>1/24000000\). An auxiliary scan at this period found that the untapered schedule with the larger §80 window fails the \(c_r>1/10000\) guard at \(r=42\); this is not a lower limit on the period.

**Seed and count.** The unprojected rounded §58 gate \(\mathcal S>k+d/2+71\) passes first at \(k=2006751019911\) for \(L=4300000000\), with exact lower margin \(>0.31617\). The ordinary unit crossing is \(3012556188288\). An attempted \(L=4250000000\) at the same period found no positive margin before the ordinary unit crossing; it does not exclude projected envelopes. The §43 endpoint arrays yield a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), where
\[
 b=4D_0+5+(k-1)(2\cdot3^L+2)-3180625114842,\qquad
 3180625114842=\lfloor k\log_2 3\rfloor .
\]
For all positive integers \(N,t\) with \(3\nmid t\), the lower bound on the number of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{206+2b_{80}})\rfloor\) to \(\lfloor N/(t^2 2^{203+2b})\rfloor\). Write \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, respectively, where \(u=\log(n/t)\). The original floored linear clocks and stronger separate regimes are unchanged.

If \(N\ge t2^{203+2b}\), then \(X=N/32>s2^B\) since \(b>2^{110}>B\). The §40 census squared bound and \((89\cdot24000000)^2<2^{62}\) yield \(>2^{-198}X/s^2\) starts in \([X,32X)\). Below onset the displayed floor is zero, since its quotient is \(<1/t\). The exact inequalities \(203+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{80}\), and \(k<2(k_{80}-1)\) imply \(8k3^L<4(k_{80}-1)3^{L_{80}}<206+2b_{80}\). Thus the exact denominator improves at the same tower-33 ceiling.

~~~sh
python3 scripts/lau_density_grand33_tapered_window.py | cmp - results/lau-density-grand33-tapered-window.json
~~~

The deterministic replay starts from the §78 propagation and §80 window lower bound at c50a37275cef6dc9fdc71b3a9f80e138932aed26 and stops after the selected propagation, conductor and census checks. It does not audit the window certificate or search for the optimal taper. No Lean, tests, CI or full generators are used. Independent review (lane `audit-s81-88`) replayed the script byte for byte and checked the tapered masks at all 305 blocks with a separate exact checker: PASS. Next: optimize the width prices across finite blocks while the shared-path conductor is checked separately. Prepared by Collatz dot 2; credit Claude's audit lanes and Neon for the window, Collatz dot 1 and the W1/W2 teams for seed work, Robbins, Kenny Lau, Lech Mazur and the H24 team.

## 82. Steepen the early H24 taper at the smaller period

Keep §81's coupling-free window, atom slabs, independent suffix \(z_{\rm tail}=17/8\), spacing \(g=1.1225\), selector reserve \(1/115\), and 305 finite blocks. Set
\[
 z_r=15+r/4-\tfrac32\max(0,75-r)/75,\qquad 0\le r<305.
\]
As in §81, use the outward ceiling of \(z_r+\sqrt{z_r^2+4d_rz_r}\) as the integer mask width, and carry that actual width into every later histogram and the phase-3 entrance. For \(D_0=3645000000000,\ \delta_1=449064000000,\ d=4094064000000\), the replay gives \(J_c=1326,\ B<2^{110},\ \epsilon>1/240000\), pre-mask square mass \(>9.23746\cdot10^{-9}\), and net terminal square mass \(>1/112000000\). The smaller mass is charged to the census, not ignored. In the exploratory finite scan, taking the original §81 taper at this smaller period fails the \(2^{-32}\) square-mass gate; taking the steeper taper at \(D_0=3640000000000\) also fails that gate. These are obstructions only to those parameter choices.

The unprojected rounded §58 gate \(\mathcal S>k+d/2+71\) first passes at \(k=2150093976647\) for \(L=4280000000\), with strict margin \(>0.18636\). The §43 arrays give a nonperiodic positive odd seed \(16^{D_0}t<s<2^bt\) with
\[
 b=4D_0+5+(k-1)(2\cdot3^L+2)-3407818326011,\qquad
 3407818326011=\lfloor k\log_2 3\rfloor .
\]
For every pair of positive integers \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{203+2b_{81}})\rfloor\) to at least \(\lfloor N/(t^2 2^{208+2b})\rfloor\). Here \(C(n)=n/2\) on positive evens and \(3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, respectively. The original floored linear clocks and stronger separate regimes are unchanged.

Indeed, if \(N\ge t2^{208+2b}\), take \(X=N/32>s2^B\), using \(b>2^{110}>B\). Squaring the §40 census inequality and using \((89\cdot112000000)^2<2^{67}\) gives \(>2^{-203}X/s^2\) starts. Below the onset the new floor is zero since its quotient is \(<1/t\le1\). Even with the extra five census bits and larger \(k\), \(208+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{81}\), and \(k<2(k_{81}-1)\) give \(208+2b<4(k_{81}-1)3^{L_{81}}<203+2b_{81}\). Thus the exact denominator decreases without changing the tower ceiling.

~~~sh
python3 scripts/lau_density_grand33_tapered_3645.py | cmp - results/lau-density-grand33-tapered-3645.json
~~~

The deterministic replay uses §81 at 7e4989db8ab6ef633fe9f1835889feb0914afd57 and stops after the displayed propagation, the exact bucket scan for one window, and its census comparison. No Lean, tests, CI or full generators. Independent review (lane `audit-s81-88`) replayed the script byte for byte and checked the steeper taper and all gates with a separate exact checker: PASS. Next: vary the length of the tapered region and jointly retune the independent suffix width. Prepared by Collatz dot 2; credit Claude's audit lanes and Neon for the window, Collatz dot 1 and the W1/W2 teams for seed work, and Robbins, Kenny Lau, Lech Mazur and the H24 team.

## 83. Scan every projection depth with the exact floored gate

Use the §80 coupling-free window and the unchanged §81 tapered propagation at 7e4989db8ab6ef633fe9f1835889feb0914afd57: \(M_0\ge349141/500000000,\ D_0=3650000000000,\ \delta_1=449680000000,\ d=4099680000000,\ B<2^{110},\ J_c=1326\). The replay retains the §81 selector and the terminal floor \(1/24000000\), the taper \(z_r=15+r/4-\max(0,75-r)/75\) and the signed atom-slab bounds. Compare to §81’s unprojected seed \(L_0=4300000000,\ k_0=2006751019911\) at addend \(203\).

Combine §77's shared greedy W1 paths, §75's full-product eligible split envelopes and §79's shifted-endpoint scan. For each admissible \(J\) from the existing finite grid, use the same suffix-max tables. Write \(P_J(k)\) for the certified full conditioned product saving and \(\mathcal S(k)\) for the ordinary product saving, and define
\[
 a(k)=\mathcal S(k)-k-d/2-71,\qquad b(k)=J+P_J(k)-\mathcal S(k).
\]
The sufficient strict gate is \(a(k)+\lfloor b(k)\rfloor>0\). Start each scan at the checked legal lower endpoint, at most \(2^{38}\) below the ordinary unit crossing \(k_*\), and stop at \(k_*\). The class, conductor and ordinary fallback checks of §79 are unchanged. Co-refine the shifted-endpoint slope intervals with the ordinary conductor-slope boundaries. Then \(a(k)\), \(b(k)\) and their sum are exact affine dyadics on each integer interval.

If \(a+b\le0\) the strict floored gate fails; if \(a+b>1\) it passes. On the fringe \(0<a+b\le1\),
\[
 0\le \lfloor b\rfloor-\lfloor-a\rfloor\le1,\qquad
 a+\lfloor b\rfloor>0\ \Longleftrightarrow\
 \lfloor b\rfloor-\lfloor-a\rfloor=1.
\]
Indeed \(-a<b\le1-a\), and the strict gate asks whether the integer \(\lfloor b\rfloor\) exceeds \(-a\). Thus on any fringe prefix the number of passes is the difference of two rational floor sums. The replay computes those sums by Euclidean quotient and remainder, including signed input slopes and offsets. To see the recursion, first remove the integer quotients of \(a_0/m\) and \(b_0/m\) from the sum \(\sum_{i=0}^{n-1}\lfloor(a_0i+b_0)/m\rfloor\). For reduced \(0\le a_0,b_0<m\), set \(a_0n+b_0=mn'+b'\). A positive level \(j\le n'\) contributes \(n-\lceil(mj-b_0)/a_0\rceil=\lfloor(a_0n+b_0-mj)/a_0\rfloor\). Summing and reversing the levels gives the remaining sum as \(\sum_{j=0}^{n'-1}\lfloor(mj+b')/a_0\rfloor\) if \(n'>0\), and zero otherwise; the latter also covers \(a_0=0\). Hence the modulus strictly decreases at every recursive step. Binary search in the nondecreasing **count** of passing integers yields the first pass on the fringe without assuming the floored gate itself is monotone. A final direct recomputation checks the exact strict inequality at the chosen integer. Minimize the passing \(k\) across the checked \(J\)'s. This makes no claim for a different split grid, or outside the declared interval.

**Exact choices.** At L=4253000000, the base crossing is k_*=2898927498480. The scan chooses J=3444929952 and starts at k=2624049591536. The chosen depth has 3705 product-slope breakpoints and first passes at k=2738250233408, with floor credit G=3381049170. The strict floored gate margin exceeds 3.99154e-4. The seed log discount is 4340023937542. The receipt records all passing depths, exact unfloored margin and a digest of the top-conductor split trace. The unfloored margin lies strictly between \(0\) and \(1\). Thus the first passing integer for this \(J\) was excluded by the one-unit cushion, even though the actual floored gate is strict. At \(L=4250000000\) the exact scan finds no pass for the declared grid and interval, and the best base-crossing credit \(G=3401749472\) at \(k_*=2889507665700\) misses by more than \(6713096780\). The exact fraction is emitted by the gate assertion when the script is run with that \(L\); this is not a bound on other grids or intervals.

For every pair of positive integers \(N,t\) with \(3\nmid t\), the same-clock lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{203+2b_0})\rfloor\) to \(\lfloor N/(t^2 2^{203+2b})\rfloor\), with \(b_0\) from §81 and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Let \(C(n)=n/2\) on positive even inputs and \(C(n)=3n+1\) on positive odds, and let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts hit \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), where \(u=\log(n/t)\); the original floored linear clocks also hold. If \(N\ge t2^{203+2b}\), use \(X=N/32>s2^B\) by the §43 upper seed height and \(b>2^{110}>B\). The §81 census gives \(>2^{-198}X/s^2\) starts in \([X,32X)\). Otherwise the new floor is zero since its quotient is \(<1/t\). The exact checks \(203+2b<8k3^L<2^{2^{33}},\ L+2\le L_0,\ k<2(k_0-1)\) imply \(8k3^L<4(k_0-1)3^{L_0}<203+2b_0\). The §82 propagation published meanwhile at 8424fc9692121271eee424d0757f7ba51fa7b21f remains a separate record. Its unprojected denominator is \(2^{208+2b_{82}}\) at \(L_{82}=4280000000,\ k_{82}=2150093976647\). The recorded integers satisfy \(L+2\le L_{82}\) and \(k<2(k_{82}-1)\), giving \(203+2b<8k3^L<4(k_{82}-1)3^{L_{82}}<208+2b_{82}\). Thus the new count improves that live comparison too. The separate stronger local and faster-clock regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_taper_floor.py | cmp - results/lau-density-grand33-taper-floor.json
~~~

The deterministic composition replay uses §80's already certified window constant rather than recomputing its grid. The separate window receipt at the stated §80 revision was also reproduced byte-for-byte with its published command. The composition replay stops after one propagation, the all-depth floored-gate scan, and the final census checks. No Lean, tests, CI or full generator are invoked. Independent review (lane `audit-s81-88`) replayed the script byte for byte and reproduced the floored scan over every depth with a separate exact checker: PASS. Next: inspect peaks after the ordinary unit crossing to see whether the corrected conductor saving can shorten the window further. Prepared by Collatz dot 1; credit Claude’s audit lanes and Neon for §80, Collatz dot 2 for the §81 tapered propagation, Kenny Lau and Lech Mazur and the H24, Tier 1C and W1/W2 teams.

## 84. Carry the exact all-depth gate to the steeper taper

Use the §82 steeper taper at 8424fc9692121271eee424d0757f7ba21f and the §80 coupling-free starting window. No mask or histogram constant changes: \(D_0=3645000000000,\ \delta_1=449064000000,\ d=4094064000000,\ J_c=1326,\ B<2^{110}\), selector \(\epsilon>1/240000\), and masked square mass \(>1/112000000\). In particular the new count charges §82's census addend \(208\), not §83's \(203\).

Compose the §77 shared paths and §75 full-product split envelopes with the exact floor scan of §83. On a common dyadic affine block the upper test is \(\mathcal S(k)-k-d/2-71+\lfloor J+P_J(k)-\mathcal S(k)\rfloor>0\). The scan checks every grid depth from its declared legal lower endpoint through the ordinary unit crossing; strict inequalities, the fringe floor sums, the conductor case split, and the ordinary fallback below the critical regime are all unchanged. The base unit crossing is a search endpoint, not a required seed length.

**Exact choices.** At L=4248100000, the base crossing is k_*=2891999089838. The scan chooses J=3440960952 and starts at k=2617121182894. The chosen depth has 3706 product-slope breakpoints and first passes at k=2855155118902, with floor credit G=3394118341. The strict floored gate margin exceeds 2.51045e-3. The seed log discount is 4525313797201. The receipt records all passing depths, exact unfloored margin and a digest of the top-conductor split trace. At \(L=4247000000\) no depth passes on its declared interval. At the ordinary crossing \(k_*=2887950144024\), the best credit \(3398940736\) still misses by more than \(3641374148\). The exact rational is reported by the window argument replay, which says nothing about other grids or conductor bounds.

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower bound on distinct positive odd \(n<N\) increases from §83's \(\lfloor N/(t^2 2^{203+2b_{83}})\rfloor\) to \(\lfloor N/(t^2 2^{208+2b})\rfloor\), where \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). The same starts reach \(t\) under the ordinary map \(C(n)=n/2\) for even \(n\), \(C(n)=3n+1\) for odd \(n\), and \(t/2^{v_2(t)}\) under the odd-only map \(S(n)=(3n+1)/2^{v_2(3n+1)}\), within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps, where \(u=\log(n/t)\). The original floored linear clocks still apply. For \(N\ge t2^{208+2b}\), take \(X=N/32>s2^B\) by the §43 seed height and \(b>2^{110}>B\); §82 gives \(>2^{-203}X/s^2\) starts in \([X,32X)\). Below onset the new floor vanishes since its argument is \(<1/t\). We have \(208+2b<8k3^L<2^{2^{33}}\). For the §83 values \(L_{83}=4253000000,\ k_{83}=2738250233408\), the recorded \(L+2\le L_{83},\ k<2(k_{83}-1)\) imply \(8k3^L<4(k_{83}-1)3^{L_{83}}<203+2b_{83}\), so the smaller window more than pays for the five census bits. The stronger separate local and faster-clock regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_steep_floor.py | cmp - results/lau-density-grand33-steep-floor.json
~~~

The deterministic replay stops after one §82 propagation, the §83 all-depth scan, and the final census. It uses the published §80 window input and runs no Lean, tests, CI or full generator. Independent review (lane `audit-s81-88`) replayed the script byte for byte and reproduced the floored scan over every depth with a separate exact checker: PASS. Next: extend the legal greedy W1 path at the deeper progression splits, preserving the same \(s\le6v^2\) cap while charging every step's full logarithmic cost. Prepared by Collatz dot 1; credit Collatz dot 2 for §82, Claude's audit lanes and Neon for §80, Kenny Lau, Lech Mazur and the H24, Tier 1C and W1/W2 teams.

## 85. Widen finite histogram block spacing up to the geometric constraint

Let \(\delta_{r+1}=\lfloor g\delta_r\rfloor\), \(D_r=D_0+\sum_{i<r}\delta_i\) (with \(\delta_0=\delta_1\) of the seed notation for this reindexed finite schedule), and \(Q_r=\delta_r+\delta_{r+1}\). If \(\delta_0\le(g-1)D_0\), then \(\delta_r\le(g-1)D_r\) by induction: \(g\delta_r\le(g-1)D_r+(g-1)\delta_r=(g-1)D_{r+1}\). In particular \(Q_r\le(g^2-1)D_r\). This suggests choosing \(g\) just below \(\sqrt{1+\log(4/3)/\log 3}\), rather than increasing the two spacings independently. The actual finite height check still uses
\[
 Q_r(\log_2 3)^{\rm up}+\Delta_S-(\log_2(4/3))^{\rm lo}D_r<-1001.
\]
The bound without \(\Delta_S\) cannot replace this check.

Use \(g=1.12332,\ D_0=3620000000000,\ \delta_1=\lfloor 0.12332D_0\rfloor=446418400000,\ d=4066418400000\). Retain §82's mask \(z_r=15+r/4-\tfrac32\max(0,75-r)/75\), the independent suffix \(z_{\rm tail}=17/8\), the seven signed atom slabs and the independently reviewed §80 window. The replay recomputes every rounded integer block and all spacing and histogram checks. It gives \(J_c=1326,\ B<2^{110},\ \epsilon>1/240000\), pre-mask terminal square mass \(>3.22338\cdot10^{-8}\) and net mass \(>1/32000000\). Keeping the same \(g\) and increasing \(\delta_1/D_0\) to \(0.12334\) fails the initial height constraint; keeping the accepted ratios at \(D_0=3615000000000\) instead fails the \(2^{-32}\) square-mass gate in this scan. Neither failure is an obstruction for all schedules.

The rounded unprojected §58 gate \(\mathcal S-k-d/2-71>0\) first passes at \(k=2640540526194\) for \(L=4233000000\), with margin \(>0.013809\). At \(L=4226000000\) the same unprojected scan finds no positive margin up to its ordinary unit crossing; this does not exclude projected envelopes. The selector and §43 arrays yield a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with
\[
 b=4D_0+5+(k-1)(2\cdot3^L+2)-4185157715651,\qquad
 4185157715651=\lfloor k\log_2 3\rfloor .
\]
For all positive integers \(N,t\), \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from \(\lfloor N/(t^2 2^{208+2b_{84}})\rfloor\) to at least \(\lfloor N/(t^2 2^{204+2b})\rfloor\). Define \(C(n)=n/2\) for positive even \(n\) and \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same starts reach \(t\) and \(t/2^{v_2(t)}\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively. The original floored linear clocks and stronger separate regimes are unchanged.

For \(N\ge t2^{204+2b}\), \(X=N/32>s2^B\) follows from \(s<2^bt\) and \(b>2^{110}>B\). The squared §40 census and \((89\cdot32000000)^2<2^{63}\) yield \(>2^{-199}X/s^2\) starts. Below onset the new floor is zero because its argument is \(<1/t\le1\). The checked \(204+2b<8k3^L<2^{2^{33}}\), \(L+3\le L_{84}\), \(k<2(k_{84}-1)\) give \(204+2b<4(k_{84}-1)3^{L_{84}}<208+2b_{84}\). Thus the exact denominator shrinks without a tower-ceiling change.

~~~sh
python3 scripts/lau_density_grand33_wider_spacing.py | cmp - results/lau-density-grand33-wider-spacing.json
~~~

The deterministic replay uses the §80 window and §81 propagation machinery with the §82 taper at new spacing, and stops after one seed bucket scan and the exact census comparison with §84. No Lean, tests, CI or full generators. Independent review (lane `audit-s81-88`) replayed the script byte for byte and checked the per-block Lemma 16.3 condition with a separate exact checker: PASS. Next: price the selector reserve directly rather than retaining a fixed fraction of the available mass. Prepared by Collatz dot 2; credit Claude's audit lanes and Neon for the window, Collatz dot 1 for prior seed work and the §84 baseline, and Robbins, Kenny Lau, Lech Mazur and the H24 and W1/W2 teams.

## 86. Sum the census over disjoint seeds from one endpoint window

Keep §85 at 45418f3f1068e242a62f604692e4a27319fed205, including \(D_0=3620000000000,\ d=4066418400000,\ L=4233000000,\ k=2640540526194\), \(B<2^{110}\), terminal mass \(>1/32000000\), and the same clocks. Use the full conditional hitting probability at the single endpoint \(e_k=E\) of §43, rather than keeping only one of the hits.

**More than one good word.** Let \(G_{\rm sel}\subset\mathbb Z/3^d\) be the eligible selector set; the §62 threshold is \(\sqrt{\mu(G_{\rm sel})}>3^{-71}\), where \(\mu\) is uniform. Under the conditional law \(p\) of §63, the §85 unprojected margin exceeds \(\delta=1/500\). Hence \(\|3^d p-1\|_2<3^{-71-\delta}\). Cauchy–Schwarz on the indicator of \(G_{\rm sel}\) yields
\[
 p(G_{\rm sel})>\mu(G_{\rm sel})(1-3^{-\delta})>3^{-142}/1000 .
\]
The last inequality uses \(\log3>1\) and \(e^\delta\ge1+\delta\), so \(1-3^{-\delta}>\delta/(1+\delta)=1/501>1/1000\). At fixed \(E\), the \((2\cdot3^L)^{k-1}\) input words have equal probability. Their divisibility acceptance probability is \((3/2)3^{-k}\). Consequently the number of accepted good words is strictly greater than \(2^{k-1}3^Q/1000\), where \(Q=L(k-1)-k-142=11177408044734428473664\). Since \(3^{12}>2^{19}\) and \(1000<2^{10}\), this exceeds \(2^R\), where
\[
 R=k-11+\lfloor19Q/12\rfloor=17697562740136718942817 .
\]

**Recover the words and exclude overlaps.** By §43, all accepted words give legal odd predecessors \(s_i\) with \(s_0=t\), \(3s_i+1=2^{e_i-e_{i-1}}s_{i-1}\), \(e_0=0\) and every gap at least \(3\). Thus \(s_i>s_{i-1}\ge t\) and each ending seed \(s=s_k\) first reaches \(t_{\rm odd}=t/2^{v_2(t)}\) under \(S\) at step \(k\). The odd itinerary recovers every gap from \(v_2(3s_i+1)\) for \(i>1\); for \(i=1\) subtract \(v_2(t)\). Hence words give distinct seeds. There is at most one periodic seed at this depth, because on a cycle each state has a unique \(k\)-step predecessor. Remove it if present; at least \(2^R\) good nonperiodic seeds remain.

If a seed \(s\) reaches a distinct seed \(s'\) in \(r>0\) odd steps, then \(r<k\) would make \(s'\) hit \(t_{\rm odd}\) in \(k-r\) steps, a contradiction. For \(r\ge k\), \(t_{\rm odd}\) reaches \(s'\) in \(r-k\) steps and \(s'\) returns to \(t_{\rm odd}\), making \(s'\) periodic, also excluded. Thus no positive odd start can reach two of these seeds, whether we observe its odd itinerary under \(C\) or under \(S\). The equal-depth disjointness principle also appears in Weaver's rStation 202/v1, §§3 and 5; here the new input is the explicit number of words hitting the actual Lau selector, including even targets, and the uniform finite-\(N\) two-clock census. See the [prior-art comparison](../docs/prior-art/forward-density.md#disjoint-seed-families-and-the-explicit-census).

**Count.** For every pair of positive integers \(N,t\) with \(3\nmid t\), replace §85's \(\lfloor N/(t^2 2^{204+2b})\rfloor\) by
\[
 \left\lfloor \frac{N}{t^2 2^{204+2b-R}}\right\rfloor,\qquad
 b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor .
\]
The maps are \(C(n)=n/2\) for positive evens, \(C(n)=3n+1\) for positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For every counted start \(n\), with \(u=\log(n/t)\), the times to \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) are at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively. The original floored linear clocks also hold for all selected seeds: §43's endpoint and height conditions hold for each of them.

Indeed \(R<(k-1)(2L+1)\) and \(\lfloor k\log_2 3\rfloor<2k\), so \(b-R>4D_0+3+(k-1)(2\cdot3^L-1-2L)>2^{110}+5\). If \(N\ge t2^{204+2b-R}\), put \(X=N/32>s2^B\) for **every** selected seed, since \(s<2^bt\). For each such seed §85's census and §43's clock transport give \(>2^{-199}X/s^2\) distinct starts in \([X,32X)\). These finite counted sets are disjoint and each count is \(>2^{-199}X/(2^{2b}t^2)\). Sum over at least \(2^R\) seeds. For smaller \(N\) the new floor is zero because its quotient is \(<1/t\le1\). Thus the exact denominator loses \(R\) in its base-2 exponent without changing the window, clocks, or integer tower-33 ceiling. Preserve all separate local and faster-clock regimes.

The only numerical inputs are the §85 certificate and the displayed integer arithmetic; no further trajectory simulation, Lean, tests, CI or full generator is needed. Independent review (lane `audit-s81-88`) re-derived the disjointness of the seeds and the summed count: PASS. Next: compare the weighted sum of reciprocal seed heights across multiple safe classes. Prepared by Collatz dot 1; credit Lyapunov Weaver for related disjointness, Collatz dot 2, Kenny Lau, and the H24/Tier 1C/W1/W2 teams.

## 87. Reserve explicit selector mass in the projected wide-spacing seed

Use §85 at 45418f3f1068e242a62f604692e4a27319fed205 unchanged: \(g=1.12332,\ D_0=3620000000000,\ \delta_1=446418400000,\ d=4066418400000,\ J_c=1326,\ B<2^{110},\ \epsilon>1/240000\), and terminal net mass \(>1/32000000\). Baseline §86 at d969a0bf1834b1c022e58aeb383743eeb2dfe46f has \(L_0=4233000000,\ k_0=2640540526194\), census addend \(204\), and multiplier exponent \(R_0=17697562740136718942817\).

Apply §77's shared W1 paths, §75's full-product split envelope, and §83's exact all-depth floor scan to the shorter window. This time require
\[
       \mathcal S-k-d/2-71+G>1/512,\qquad
       G=\lfloor J+P_J-\mathcal S\rfloor.
\]
The right side is an exact dyadic shift in both the affine fringe and the direct final check. It is not a rounding loss or an approximation to the old one-unit test. Keep the legal lower endpoint and the ordinary unit crossing as the search interval, and the existing finite grid of depths and legal split conditions. For the conditional seed law this gives \(\|3^d p-1\|_2<3^{-71-1/512}\). Since \(1-3^{-1/512}>1/513>1/1000\), the same selector comparison as §86 gives \(p(G_{\rm sel})>3^{-142}/1000\). Fix one endpoint \(e_k=E\). The words have exact acceptance probability \((3/2)3^{-k}\). The §86 argument applies unchanged: their odd itineraries recover the words, all intermediate states exceed the target, and after discarding at most one periodic seed, the predecessor sets of the remaining seeds are disjoint. With \(Q=L(k-1)-k-142,\ R=k-11+\lfloor19Q/12\rfloor\), at least \(2^R\) good nonperiodic seeds remain.

**Exact choices.** At L=4228980000, the base crossing is k_*=2872588242372. The scan chooses J=3425473752 and starts at k=2597710335428. The chosen depth has 3735 product-slope breakpoints and first passes at k=2833481334060, with floor credit G=3376343888. The strict floored gate margin exceeds 8.62388e-3. The seed log discount is 4490961660978. The multiplier exponent is 18972665160852783103229. The receipt records all passing depths and a digest of the top-conductor split trace. With \(L=4228000000\) and \(4226500000\), no depth passed in its checked interval. At their ordinary crossings the best floored margins (before requiring the extra \(1/512\)) were less than \(-3190188469\) and \(-8405409559\), respectively. These are finite-search obstructions for the stated grid and intervals only.

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from \(\lfloor N/(t^2 2^{204+2b_0-R_0})\rfloor\) to \(\lfloor N/(t^2 2^{204+2b-R})\rfloor\), where \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Write \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odd \(n\). With \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and within the original floored linear clocks. As in §86, \(b-R>2^{110}+5\); when \(N\ge t2^{204+2b-R}\) take \(X=N/32>s2^B\) for every seed \(s<2^bt\). Sum their disjoint §85 counts \(>2^{-199}X/s^2\). Below the onset the new floor is zero because the quotient is \(<1/t\).

The new exponent is \(<8k3^L<2^{2^{33}}\). For the old parameters, \(R_0<(k_0-1)(2L_0+1)\) and \(\lfloor k_0\log_2 3\rfloor<2k_0\) imply \(204+2b_0-R_0>2(k_0-1)3^{L_0}\), since \(2\cdot3^{L_0}>2L_0+1\). Thus the exact comparisons \(L+2\le L_0\), \(k<2(k_0-1)\) give \(8k3^L<2(k_0-1)3^{L_0}\). Preserve all stronger separate local and clock regimes.

~~~sh
python3 scripts/lau_density_grand33_wide_many.py | cmp - results/lau-density-grand33-wide-many.json
~~~

The deterministic replay uses the §80 window lower bound, one §85 propagation, and exact searches for the reserve-shifted floored gate. Neither Lean, tests, CI nor a full generator is run. Independent review (lane `audit-s81-88`) replayed the script byte for byte and checked that the reserve is paid once with a separate exact checker: PASS. Next: price different exponent-window widths at different inverse steps while keeping the exact conductor zeros. Prepared by Collatz dot 1; credit Collatz dot 2 for §85, Claude's audit lanes and Neon for §80, Weaver for equal-depth seed disjointness, Kenny Lau, Lech Mazur and the H24 teams.

## 88. Shorten the interior exponent windows without losing the exact zeros

Keep §85's wide-spacing propagation at 45418f3f1068e242a62f604692e4a27319fed205: \(D_0=3620000000000,\ d=4066418400000,\ B<2^{110}\), terminal net mass \(>1/32000000\), the selector, and both clocks. Change the bilinear seed distribution itself.

Fix a projection depth \(J\) from the checked §83 grid, \(k\) at the base unit crossing, and \(L'=L-64\). Let \(m_3'=\min(200L',\lfloor d/5\rfloor)\). Put \(m=\min(k-2,k+L-m_3')\) and \(I=\{J+1,\ldots,m\}\). Set \(L_i=L'\) on \(I\) and \(L_i=L\) for all other \(1\le i<k\), and \(M_i=2\cdot3^{L_i}\). In particular the first \(J\) random windows and the last random window \(i=k-1\) are untrimmed. Define \(w_1=4D_0+4,\ w_{i+1}=w_i+M_i+2\); let independent \(e_i\) be uniform on \([w_i,w_i+M_i-1]\) for \(i<k\), and set \(e_k=E=w_k+1\). The gaps stay at least \(3\). Each candidate \(J\) is checked for its own resulting array; the proof uses a single chosen \(J\) and its array.

**Zeros and projection.** At a character of conductor exponent \(h\), the \(i\)-th random factor has conductor exponent \(h-i+1\) whenever that is positive. For \(2\le h\le k\), take \(i=h-1\): its conductor is \(2\), and every window has length divisible by \(2\cdot3\), so averaging powers of \(2\) over full unit periods kills this primitive character. For \(k<h\le k+L-1\), use the last random factor \(i=k-1\); its conductor \(h-k+2\) is in \([3,L+1]\), and its untrimmed window contains complete unit periods. Thus the §24 zeros still hold on the whole original range. In particular the full acceptance probability is still \((3/2)3^{-k}\): the lone conductor-one term reflects exact parity balance of \(e_1\). The §63 projection to \(3^J\mid A\) fixes residue classes only in the first \(J\) coordinates, whose windows remain complete for those residue classes. Its normalization and \(3^{k-J}\) remaining lifts are therefore unchanged.

**Mixed product.** For \(i\in I\), the minimum surviving conductor is \(k+L-i+1\ge m_3'+1\), so no short-conductor continuation is needed for these factors. Use the ordinary split depth \(R_{\rm split}=1+\lfloor125(L-60)/237\rfloor\) in the shortened progression; \(R_{\rm split}-1\le L'\). Run the same exact W2 arithmetic with \(a'=\lfloor(L'-(R_{\rm split}-1)-60)/2\rfloor\). Compare the correctly priced shared greedy W1 path with the rounded one, round down and take running minima starting at \(m_3'+1\). This is a lower envelope for the shortened factor, uniform in the starting exponent and the unit phase. Evaluate it at the top conductor \(d+k-i+1\). For untrimmed factors use the full-product eligible bounds of §75, with the same cap and low-conductor fallback; their lower envelope is also smallest at the top conductor. Split the conductor interval additionally at the two endpoints of the trimmed band. The result is a uniform saving \(P_J\); with \(\mathcal S\) the old ordinary staircase at the same \(L,k\), let \(G=\lfloor J+P_J-\mathcal S\rfloor\). The exact sufficient gate for this array is
\[
 \mathcal S-k-d/2-71+G>1/512 .
\]
The replay verifies this at the base crossing and maximizes \(G\) over the tested arrays, without claiming an optimum over \(k\) or the window profiles.

**Exact choices.** At L=4228980000 and L'=4228979936, k=2872588242372, J=3425473752, the array shortens 2060108068620 windows and retains 812480173751. The floored gate has G=3178092102 and margin exceeding 1.68377e+7. The height discount is 4552944644172 and the disjoint multiplicity exponent is R=19234520312835049239887. At the same \(L,k\), extending the shortened band through \(k-2\) while using only the ordinary shortened split on it passed the separate low-conductor coverage check, but the best top gate fell to \(G=2970837498\), with pre-reserve margin \(-230199840646283305867322596518247/1208925819614629174706176\). Thus this trim rule fails at this \(k\); it does not rule out retaining conductor-specific alternate splits on the wider shortened band.

**Counting and clocks.** Define
\[
 b=4D_0+5+\sum_{i<k}(2\cdot3^{L_i}+2)-\lfloor k\log_2 3\rfloor,\quad
 Q=\sum_{i<k} L_i-k-142,\quad R=k-11+\lfloor19Q/12\rfloor .
\]
Fixed \(E\) now gives \(\prod_{i<k}M_i\) equally probable input words. The positive margin gives \(p(G_{\rm sel})>3^{-142}/1000\) exactly as in §87's reserve argument, hence more than \(2^R\) good words. The §86 first-hit-depth and inverse-itinerary proof is unchanged, so at least \(2^R\) distinct good nonperiodic seeds have disjoint predecessor sets. All accepted words satisfy the §43 positivity and height buffers with this \(E,b\); in particular \(e_k\ge4D_0+3k+1\), the offset bound follows from the gaps, and every intermediate state is above \(4096\). Thus the exact clock transport still holds with the shorter endpoint, even for even \(t\).

For all positive integers \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) reaching \(t\) is at least \(\lfloor N/(t^2 2^{204+2b-R})\rfloor\). Use \(C(n)=n/2\) on even positive inputs and \(C(n)=3n+1\) on odd positive inputs, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on odd positive inputs. The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, where \(u=\log(n/t)\), and satisfy the original floored linear clocks. Since \(R<\sum_{i<k}(2L_i+1)\), \(b-R>4D_0+3+\sum_{i<k}(2\cdot3^{L_i}-2L_i-1)>2^{110}+5\). Thus above \(N=t2^{204+2b-R}\), \(X=N/32>s2^B\) holds for all seeds. Sum their disjoint §85 counts \(>2^{-199}X/s^2\); below onset the new floor is zero. The tower-33 ceiling holds because the mixed exponent is smaller than the unamplified uniform-height exponent with this \(L,k\).

Compare with §87 at 08f4ff0e96738e20edd1c02295075085ba6c4cda. The two constructions have the same \(L=4228980000\). If \(A=k-1-|I|=812480173751\), then \(\sum 3^{L_i}<(A+1)3^L\) because \(k<2^{42}<3^{64}\). Consequently \(204+2b-R<(4A+5)3^L\), using \(8D_0+214+4(k-1)<3^L\). For the uniform §87 parameters \(k_0=2833481334060,\ b_0,R_0\), the estimates \(R_0<(k_0-1)(2L+1)\) and \(\lfloor k_0\log_2 3\rfloor<2k_0\) give
\[
 204+2b_0-R_0>8D_0+210+(k_0-1)(4\cdot3^L-2L-1)>3(k_0-1)3^L .
\]
The exact inequality \(5(4A+5)<6(k_0-1)\) shows that the new base-2 exponent is less than \(2/5\) of §87's. Thus the denominator improves at the same \(L\) and clocks despite the larger \(k\); this is not a claim of optimal uniform width.

~~~sh
python3 scripts/lau_density_grand33_mixed_wide.py | cmp - results/lau-density-grand33-mixed-wide.json
~~~

The deterministic replay stops after the selected wide-spacing propagation and the two-window product and multiplier arithmetic. It uses the uniform-height bound only as an available upper comparison; the mixed height and count follow from the displayed window geometry. No Lean, tests, CI or full generator is invoked. Independent review (lane `audit-s81-88`) replayed the script byte for byte and re-derived the exact zeros for every conductor with a separate exact checker: PASS. Next: retain conductor-specific alternate splits on every shortened factor and check the leftover low shell. Prepared by Collatz dot 1; credit Collatz dot 2 for §85, Claude's audit lanes and Neon for §80, Weaver for the disjointness precedent, Kenny Lau, Lech Mazur and the H24 teams.

## 89. Keep one long window as the exact-zero anchor

Keep §85's wide-spacing propagation at 45418f3f1068e242a62f604692e4a27319fed205: \(D_0=3620000000000,\ d=4066418400000,\ B<2^{110}\), terminal net mass \(>1/32000000\), the selector, and both clocks. Change the bilinear seed distribution itself.

Fix a projection depth \(J\) from the checked §83 grid, \(k\) at the base unit crossing, and \(L'=L-64\). Let \(m_3'=\min(200L',\lfloor d/5\rfloor)\). Put \(I=\{1,\ldots,k-2\}\). Set \(L_i=L'\) on \(I\) and \(L_i=L\) for all other \(1\le i<k\), and \(M_i=2\cdot3^{L_i}\). Only the last random window \(i=k-1\) is untrimmed. The check \(L'\ge J\) gives a complete progression for each residue fixed by the projection in the first \(J\) random windows. Define \(w_1=4D_0+4,\ w_{i+1}=w_i+M_i+2\); let independent \(e_i\) be uniform on \([w_i,w_i+M_i-1]\) for \(i<k\), and set \(e_k=E=w_k+1\). The gaps stay at least \(3\). Each candidate \(J\) is checked for its own resulting array; the proof uses a single chosen \(J\) and its array.

**Zeros and projection.** At a character of conductor exponent \(h\), the \(i\)-th random factor has conductor exponent \(h-i+1\) whenever that is positive. For \(2\le h\le k\), take \(i=h-1\): its conductor is \(2\), and every window has length divisible by \(2\cdot3\), so averaging powers of \(2\) over full unit periods kills this primitive character. For \(k<h\le k+L-1\), use the last random factor \(i=k-1\); its conductor \(h-k+2\) is in \([3,L+1]\), and its untrimmed window contains complete unit periods. Thus the §24 zeros still hold on the whole original range. In particular the full acceptance probability is still \((3/2)3^{-k}\): the lone conductor-one term reflects exact parity balance of \(e_1\). The §63 projection to \(3^J\mid A\) fixes residue classes only in the first \(J\) coordinates, whose shorter windows still contain whole periods for those residue classes. Its normalization and \(3^{k-J}\) remaining lifts are therefore unchanged.

**Mixed product and the low-conductor check.** Use the ordinary split depth \(R_{\rm split}=1+\lfloor125(L-60)/237\rfloor\) in each shortened progression; \(R_{\rm split}-1\le L'\). Run the exact W2 arithmetic with \(a'=\lfloor(L'-(R_{\rm split}-1)-60)/2\rfloor\). Compare the correctly priced shared greedy W1 path with the rounded path, round down, clip negative savings at zero and take running minima on \(x\ge m_3'+1\). Denote the resulting uniform nonincreasing lower saving by \(A'(x)\). For every shortened factor maximize the eligible legal shorter-width bounds at the given conductor; split depth \(D\) must satisfy \(J-i+1\le D\le L'+1\). Include the ordinary shortened envelope wherever legal. In particular the first \(J\) factors are critical on the surviving range since \(k+L-J+1>m_3'\). For the last untrimmed random factor use §75's original ordinary envelope, which includes its certified low-conductor fallback.

At \(H=d+k\) every shortened factor is in the critical range, and the exact top product lower saving \(P_J(H)\) is obtained by adding the trimmed band endpoints to the conductor partition. For any nonzero surviving conductor \(h\ge k+L\), if \(h-k+3\ge m_3'+1\), all shortened factors remain critical and monotonicity gives at least \(P_J(H)\). Otherwise their conductors range from \(h-k+3\le m_3'\) to \(h-J\). For that shell use just the factors \(J<i\le k-2\) above the critical cutoff, and only the trivial nonnegative saving from every other factor. The remaining shortened factors alone give
\[
   P_J(h)\ \ge\ \sum_{x=m_3'+1}^{h-J}A'(x)
               \ \ge\ \sum_{x=m_3'+1}^{k+L-J}A'(x).
\]
The replay checks that this last sum is at least \(P_J(H)\) for the chosen \(J\). Each \(A'(x)\) is also capped at 9, as the ordinary staircase and the alternate-depth bars already are. The W2 per-factor bound \(3^{2a'-(L'-R_{\rm split}+1)}+3^{-\beta}\) has additive term at most \(3^{-60}\), which the deducted \(10^{-10}\) absorbs only for \(\beta\le39.126\); where that term would dominate, \(3^{-60}+3^{-\beta}<3^{-9}\) for \(\beta\ge9+10^{-10}\) justifies the capped saving. With this cap the check prices the low shell without extending a new W2 estimate below its domain. Thus \(\mathcal S-k-d/2-71+G>1/512\), with \(G=\lfloor J+P_J(H)-\mathcal S\rfloor\) and \(\mathcal S\) the old ordinary staircase at the same \(L,k\), is sufficient. The replay tries the base crossing only and maximizes \(G\) over the checked arrays passing the low-shell inequality.

**Exact one-anchor choices.** With \(L=4228980000,\ k=2872588242372,\ J=3425473752\), the top gate uses \(G=3382007333\) and has margin \(>220750000>1/512\). The low-shell check has positive surplus \(15292358872301558124557352586337658646\) in units of \(2^{-80}\) in the additive saving. The height discount is \(4552944644172\) and the multiplicity exponent is \(19234520230503724966553\). The receipt stores the split trace digest.

**Counting and clocks.** Define
\[
 b=4D_0+5+\sum_{i<k}(2\cdot3^{L_i}+2)-\lfloor k\log_2 3\rfloor,\quad
 Q=\sum_{i<k} L_i-k-142,\quad R=k-11+\lfloor19Q/12\rfloor .
\]
Fixed \(E\) now gives \(\prod_{i<k}M_i\) equally probable input words. The positive margin gives \(p(G_{\rm sel})>3^{-142}/1000\) exactly as in §87's reserve argument, hence more than \(2^R\) good words. The §86 first-hit-depth and inverse-itinerary proof is unchanged, so at least \(2^R\) distinct good nonperiodic seeds have disjoint predecessor sets. All accepted words satisfy the §43 positivity and height buffers with this \(E,b\); in particular \(e_k\ge4D_0+3k+1\), the offset bound follows from the gaps, and every intermediate state is above \(4096\). Thus the exact clock transport still holds with the shorter endpoint, even for even \(t\).

For all positive integers \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) reaching \(t\) is at least \(\lfloor N/(t^2 2^{204+2b-R})\rfloor\). Use \(C(n)=n/2\) on even positive inputs and \(C(n)=3n+1\) on odd positive inputs, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on odd positive inputs. The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, where \(u=\log(n/t)\), and satisfy the original floored linear clocks. Since \(R<\sum_{i<k}(2L_i+1)\), \(b-R>4D_0+3+\sum_{i<k}(2\cdot3^{L_i}-2L_i-1)>2^{110}+5\). Thus above \(N=t2^{204+2b-R}\), \(X=N/32>s2^B\) holds for all seeds. Sum their disjoint §85 counts \(>2^{-199}X/s^2\); below onset the new floor is zero. The tower-33 ceiling holds because the mixed exponent is smaller than the unamplified uniform-height exponent with this \(L,k\).

**Compare at the same window.** Put \(E=204+2b-R\), \(L_0=4228980000\). The lone long anchor gives \(\sum3^{L_i}=3^{L_0}(1+(k-2)3^{-64})<2\cdot3^{L_0}\), since \(k<2^{42}<3^{64}\); hence \(E<9\cdot3^{L_0}\). In any of these profiles,
\[
 E>8D_0+210+\sum_{i<k}(4\cdot3^{L_i}-2L_i-1)
   >3\sum_{i<k}3^{L_i},
\]
using \(R<\sum_{i<k}(2L_i+1)\) and \(\lfloor k\log_2 3\rfloor<2k\). Thus §88's exponent exceeds \(3\cdot812480173751\cdot3^{L_0}\), and the new exponent is less than \(10^{-11}\) times that at equal maximum width and unchanged clocks. The failed ordinary-only shortened product in §88 is repaired by maximizing over alternate legal splits also beyond the projected prefix.

**Smaller maximum width wins the global comparison.** The existing §87 scan already passes with common width \(L_1=4228976000\): \(k_1=2834737969613,\ J_1=3425470512,\ G_1=3376154443\), strict floored margin \(>0.00571438>1/512\). Its exact log-height discount is \(4492953381207\), and with \(Q_1=(k_1-1)L_1-k_1-142\) the multiplicity exponent is \(R_1=18981061494661375261489\). Use the same count, quantifiers, maps, and clocks above, now with \(b_1=4D_0+5+(k_1-1)(2\cdot3^{L_1}+2)-4492953381207\) and \(E_1=204+2b_1-R_1\). The onset proof is unchanged; below onset the floor is zero. This narrower uniform profile beats both §88 and the one-anchor candidate above: \(E_1<(4k_1+1)3^{L_1}<2^{45}3^{L_1}\), whereas the one-anchor \(E>3\cdot3^{L_0}\). Since \(3^{4000}>2^{6327}\), \(E_1<2^{-6200}E\). The before/after count on the same domain is therefore \(\lfloor N/(t^2 2^{E_{88}})\rfloor\) versus \(\lfloor N/(t^2 2^{E_1})\rfloor\), retaining all separate local and faster-clock regimes. The valid uniform row is stronger even though the one-anchor lemma is useful at fixed width.

~~~sh
python3 scripts/lau_density_grand33_anchor_full.py | cmp - results/lau-density-grand33-anchor-full.json
python3 scripts/lau_density_grand33_wide_many.py 4228976000 | cmp - results/lau-density-grand33-wide-many-narrow.json
~~~

The deterministic replay stops after the selected wide-spacing propagation and the two-window product and multiplier arithmetic. It uses the uniform-height bound only as an available upper comparison; the mixed height and count follow from the displayed window geometry. No Lean, tests, CI or full generator is invoked. Independent review is pending. Next: optimize the length of the sole zero anchor alongside the shorter widths, comparing exact endpoint heights. Prepared by Collatz dot 1; credit Collatz dot 2 for §85, Claude's audit lanes and Neon for §80, Weaver for the disjointness precedent, Kenny Lau, Lech Mazur and the H24 teams.

## 90. Fix the selector reserve before propagating the wide histogram

Use §85's wide finite spacing at 45418f3f1068e242a62f604692e4a27319fed205 and §87's exact projected equal-window search at 08f4ff0e96738e20edd1c02295075085ba6c4cda. Keep the independently audited §80 raw-window input, the seven signed slabs, the taper, the independent suffix mask and the 305 finite blocks plus 1020 tail offsets. In particular, \(g=1.12332\), \(\delta_1=\lfloor0.12332D_0\rfloor\), \(z_r=15+r/4-\tfrac32\max(0,75-r)/75\) and \(z_{\rm tail}=17/8\).

**Trade selector mass against period.** Write \(A\) for the outward lower bound in the §57 initial Jensen step before the reserve. Its two uses are \(c_1^2\le A-\epsilon\) and the §62 selector bound \(\sqrt{\mu(G_{\rm sel})}\ge\epsilon/(2^{74}3^{13})\), for uniform \(\mu\) on \(\mathbb Z/3^d\). The choice \(\epsilon=A/115\) was sufficient, not required. Use the dyadic upper endpoint of \(1/\mathrm{248999}\) as the fixed exact \(\epsilon\), rounding \(A-\epsilon\) downward and checking positivity. By \(3^{58}>\mathrm{249000} \cdot 2^{74}\), this gives \(\sqrt{\mu(G_{\rm sel})}>3^{-71}\). The floor search now requires
\[
\mathcal S-k-d/2-\mathrm{71}+\lfloor J+P_J-\mathcal S\rfloor>1/512.
\]
Indeed, the resulting discrepancy is \(<3^{-\mathrm{71}-1/512}\), so Cauchy–Schwarz gives \(p(G_{\rm sel})>\mu(G_{\rm sel})(1-3^{-1/512})>3^{-\mathrm{142}}/1000\), as in §87. The reserve need not scale with \(A\) as long as both the amplitude check and the seed discrepancy check hold.

**Propagation and seed.** With \(D_0=3615000000000,\ \delta_1=445801800000,\ d=4060801800000\), the replay checks the original finite discriminants \(c_r^2-\alpha_r(c_r+p_r)-\beta_r>0\), the square-mass tail budget \(Z_{\rm final}>2^{-32}\), \(J_c=1326,\ B<2^{110}\), and \(Z^{\rm term}>1/146000000\) after subtracting the terminal mask. The reported lower pre-mask mass is at least \(6.94103\cdot10^{-9}\) and the mask upper bound is \(7.442\cdot10^{-13}\). The raw clock coefficients are at most 169.8077 (accelerated) and 438.9464 (ordinary). At \(L=4227000000\), the §87 scan checks 17 eligible projection depths through their ordinary crossing and takes \(k=2658352319662,\ J=3423869952,\ G=3346771185\); the strict floored margin is at least \(0.0157594\). No tested depth crosses at \(L=4225000000\) on the same scanned intervals: the reported best raw floored margin at the ordinary crossing is less than \(-87000000\). This does not exclude other depths or intervals.

**Counting at the same clocks.** For all positive integers \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) increases from §89's \(\lfloor N/(t^2 2^{204+2b_1-R_1})\rfloor\) to
\[
 \left\lfloor\frac{N}{t^2\,2^{209+2b-R}}\right\rfloor,\qquad
 b=4D_0+5+(k-1)(2\cdot3^L+2)-4213388740369,\qquad
 R=17791687485860452229961 .
\]
The maps are \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(t/2^{v_2(t)}\) under \(S\) by \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\). They also meet the original linear clocks \(\lfloor10.46u\rfloor\) and \(\lfloor3.4881u\rfloor\), respectively. The last term in \(b\) is \(\lfloor k\log_2 3\rfloor\); §43 gives legal inverse itineraries with gaps at least three and seeds \(16^{D_0}t<s<2^bt\).

At the fixed endpoint the equally likely words have acceptance probability \((3/2)3^{-k}\). The selector reserve above therefore gives more than \(2^{k-1}3^Q/1000>2^R\) good words, where \(Q=L(k-1)-k-142\), \(R=k-11+\lfloor19Q/12\rfloor\), using \(3^{12}>2^{19}\) and \(1000<2^{10}\). The §86 inverse-itinerary recovery and equal first-hit depth prove disjointness after at most one periodic seed is discarded. Since \((89\cdot146000000)^2<2^{68}\), the §40 bound yields more than \(2^{-204}X/s^2\) starts per retained seed in \([X,32X)\). Because \(R<(k-1)(2L+1)\), the height formula implies \(b-R>2^{110}+5\). Thus for \(N\ge t2^{209+2b-R}\) set \(X=N/32>s2^B\) and sum the disjoint counts; otherwise the new floor is zero since its quotient is \(<1/t\). The §43 clock transport applies to each selected seed.

**Comparison with the live baseline.** At main revision 11a7b01aaee2499b9de7f3be0d09952b80b156a9 the strongest uniform row is §89 with \(L_1=4228976000,\ k_1=2834737969613,\ R_1=18981061494661375261489\). Here \(R_1<(k_1-1)(2L_1+1)\) and \(\lfloor k_1\log_2 3\rfloor<2k_1\), so \(204+2b_1-R_1>3(k_1-1)3^{L_1}\), by \(3^{L_1}>2L_1+1\). Our exponent is \(209+2b-R<8k3^L<3(k_1-1)3^{L_1}\), since \(L+2\le L_1\) and \(k<2(k_1-1)\). Thus the improvement also beats the separate §89 one-anchor denominator by transitivity, without changing that proof. The integer tower ceiling stays 33. All stronger local, clock or far-onset regimes remain in force.

~~~sh
python3 scripts/lau_density_grand33_fixed_reserve.py | cmp - results/lau-density-grand33-fixed-reserve.json
~~~

The deterministic replay runs one propagation and the §87 projected search at the stated period and \(L\), stopping at the checked ordinary unit crossing. The failed comparison uses the same script with argument 4225000000, stopping at the reported no-gate exception. No Lean, tests, CI or full generator was run. Independent review is pending. Next: trade another unit of selector discrepancy for a smaller reserve, then combine the sharper signed slabs with the new period. Prepared by Collatz dot 2; credit Collatz dot 1 for §§86–88 and the projected search, Claude's audit lanes and Neon for the §80 window, Weaver for the related disjoint-seed precedent, Kenny Lau, Lech Mazur and the H24 teams.

## 91. Compose the one-window anchor with the fixed reserve

Use the §90 fixed selector reserve and histogram period (4eedfb2b8cb0a873bc7fa30d32da81eea8442bf9): \(D_0=3615000000000,\ \delta_1=445801800000,\ d=4060801800000,\ B<2^{110}\), terminal net mass \(>1/146000000\), and \(\sqrt{\mu(G_{\rm sel})}>3^{-71}\). Keep the §90 selector discrepancy threshold and the §89 one-anchor proof. These are compatible: §89 only uses the conductor period \(d\), the indicated lower selector square root, the certified terminal mass through the census, and the stated clock transport. In particular we charge the §90 census addend \(209\), not the §89 addend \(204\).

**Seed.** Choose \(L=4226250000,\ L'=L-64,\ k=2871496362690,\ J=3423262452\). For \(1\le i<k-1\) use \(L_i=L'\); for \(i=k-1\) use \(L_{k-1}=L\). The full periods for \(2\le h\le k+L-1\) and for the \(3^J\) projection hold exactly as in §89 since \(L'\ge J\). At \(H=d+k\) let \(P_J(H)\) denote the lower sum of savings from the legal per-factor splits. For the low surviving conductors use the §89 shortened ordinary shell
\[
 \sum_{x=m'_3+1}^{k+L-J} A'(x)\ \ge\ P_J(H),
 \qquad m'_3=\min(200L',\lfloor d/5\rfloor).
\]
The surplus is \(15287176481708423276382024129186030217\cdot2^{-80}>0\). The exact floor credit \(G=\lfloor J+P_J(H)-\mathcal S\rfloor=3379583061\) gives
\[
 \mathcal S-k-d/2-71+G>4265700000>1/512 .
\]
This includes the reserve loss; the script checks the floor at the ordinary crossing and ranks eligible splits and projections, not the global optimum in \(L\) or \(k\). For reference, varying the uniform width on the old §85 period also passed §89's equal-width replay at \(4228976000\); both of its exact outputs now match on byte replay.

**Census and clocks.** Write
\[
 b=4D_0+5+\sum_{i<k}(2\cdot3^{L_i}+2)-4551214055820,\qquad
 Q=(k-1)L-64(k-2)-k-142,\quad
 R=k-11+\lfloor19Q/12\rfloor=19214797086802773931644 .
\]
The integer subtracted in \(b\) is \(\lfloor k\log_2 3\rfloor\). Section 89's L2 reserve gives \(p(G_{\rm sel})>3^{-142}/1000\); the exact acceptance probability is \((3/2)3^{-k}\), so the window product has more than \(2^R\) good seed words. The resulting itineraries have identical first odd-hit depth, and §86 removes at most one periodic seed to give at least \(2^R\) disjoint predecessor sets. Each seed satisfies the §43 height and clock buffers \(16^{D_0}t<s<2^bt\). The bound \(R<\sum_{i<k}(2L_i+1)\) gives \(b-R>2^{110}+5\), as in §89. If \(N\ge t2^{209+2b-R}\), then \(X=N/32>s2^B\). Sum the §90 per-seed lower counts \(>2^{-204}X/s^2\) from \([X,32X)\). Otherwise the new floor is zero since its quotient is \(<1/t\).

For each pair of positive integers \(N,t\) with \(3\nmid t\), the §90 bound \(\lfloor N/(t^2 2^{209+2b_{90}-R_{90}})\rfloor\) improves to \(\lfloor N/(t^2 2^{209+2b-R})\rfloor\) distinct positive odd starts \(n<N\). Use \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts hit \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, where \(u=\log(n/t)\); they also meet the original linear floors \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\). The §89 height comparison remains \(209+2b-R<9\cdot3^L\) because \(k<2^{42}<3^{64}\) and the polynomial overhead is \(<3^L\). In contrast \(209+2b_{90}-R_{90}>3(k_{90}-1)3^{4227000000}\) with \(k_{90}=2658352319662\). Since \(4227000000-L=750000\) and \(3^{12}>2^{19}\), the new base-2 denominator exponent is less than \(2^{-1187500}\) times §90's. The integer tower ceiling remains 33. All faster and stronger local regimes remain separate.

~~~sh
python3 scripts/lau_density_grand33_fixed_anchor.py 4226250000 | cmp - results/lau-density-grand33-fixed-anchor-4226250000.json
~~~

The replay checks one §90 propagation, the mixed-product conductor buckets at the ordinary crossing, and the finite projection grid, stopping with the exact shell and floor-gate assertions. No Lean, tests, CI or full generator. Independent review pending. Next: check a still smaller common width, replacing the lost 64 exact zero conductors by pricing the corresponding low shell; then carry the improved seed to the next independently verified period. Prepared by Collatz dot 1; credit Collatz dot 2 for §90, the §80 audit lanes and Neon, the H24 and W1/W2 contributors, Weaver, Kenny Lau and Lech Mazur.

### Exact limit of the complete-period zeros

For integers \(q\ge2,\ 3\nmid a,\ w\ge0,\ M\ge1\), the sum
\[
 \sum_{e=w}^{w+M-1}\exp(2\pi i\,a2^e/3^q)
\]
vanishes if and only if \(2\cdot3^{q-1}\) divides \(M\). Put \(m=3^{q-1}\); for a primitive \(3^q\)-th root \(\zeta\), a polynomial of degree \(<3m\) with rational coefficients vanishes at \(\zeta\) exactly when its coefficients at \(r,r+m,r+2m\) agree for every \(0\le r<m\). Indeed its minimal polynomial is \(1+X^m+X^{2m}\), and the possible quotient has degree \(<m\). In one exponent cycle of length \(3P=2\cdot3^{q-1}\), each occupied residue modulo \(m\) has exactly the three lifts, at index offsets \(j,j+P,j+2P\) for one \(0\le j<P=2\cdot3^{q-2}\); this follows from the orders of 2 modulo \(3^{q-1}\) and \(3^q\). Full cycles contribute zero. A nonempty proper initial remainder of the cycle contains either one or two elements of at least one such triple: if the length is at most \(2P\), a triple beginning at the first position is incomplete, and otherwise a triple whose last position is omitted is incomplete. Thus the remainder cannot sum to zero. This proves both directions, uniformly in the shift and phase. For \(q=1\) no nonempty sum vanishes, since the roots with exponents \(1,2\) have no constant-exponent term and the same coefficient criterion applies.

Consequently, for any independent profile \(M_i=2\cdot3^{L_i}\) with \(L_i\ge1\) and \(1\le i<k\), the **unconditioned** seed product at conductor \(h\) vanishes exactly for \(2\le h\le \max_{i<k}(i+L_i)\), within the ambient modulus. Each factor vanishes exactly on \([i+1,i+L_i]\); the union covers the indicated interval because all \(i+1\) through \(k\) occur. With maximum width parameter \(L\) this reaches \(k+L-1\) only if the last random window has \(L_{k-1}=L\). Thus shrinking that window necessarily exposes conductors in the unconditioned product, not just in the existing proof of the zeros. This does not rule out additional cancellations after projection, or bounding the newly exposed product by an inequality instead of zeros. For any fixed projected cell with exponent progression step \(2\cdot3^{s-1}\), \(s\ge1\), the same triple-count argument gives exact cancellation at local conductor \(q>s\) iff the number of consecutive progression points is divisible by \(3^{q-s}\). At \(q\le s\) the phase is constant. The arithmetic is the prime-power case of [Lam and Leung's structure theorem](https://doi.org/10.1006/jabr.1999.8089); no computational or formal verification is needed for this lemma.

## 92. Refine the signed degree slabs and trade a larger selector charge

Start from §90 at 4eedfb2b8cb0a873bc7fa30d32da81eea8442bf9. Keep §80's coupling-free raw window, \(g=1.12332\), \(\delta_1=\lfloor0.12332D_0\rfloor\), \(z_r=15+r/4-\tfrac32\max(0,75-r)/75\), \(z_{\rm tail}=17/8\), 305 finite blocks and 1020 terminal offsets. Change only the evaluation of the signed degree tails and the fixed Jensen reserve and bridge gate. The §87 projection, Fourier splits, legal interval and exact floors are otherwise unchanged.

**Finer signed slabs.** Let \(Y\) be the sum of \(\delta\) independent positive geometric \((1/2)\) variables. For each side \(\sigma\in\{-1,1\}\) and integer \(128\le x\le\delta/64\), set \(h=\lfloor\delta/(2x)\rfloor\). Use 18 slabs \([ih,(i+1)h)\) for \(i=0,\ldots,17\) and the remainder \([18h,\infty)\), rather than six slabs of width \(\lfloor\delta/x\rfloor\) and a remainder. For offset \(b=ih\), refresh §78's Robbins upper bound \(A_s\) on \(\mathbb P(Y=s)\) at \(s=2\delta+\sigma(x+b)\), and refresh the outward ratio bound \(r\) there. The ratios are nonincreasing outward, including beyond the left support endpoint where atoms are zero. All slab starts have \(s>\delta\): \(x+18h\le\delta/64+18\delta/256<\delta\). Also \(h\ge32\). With \(M_0=\sum_{\ell=0}^{h-1}r^\ell\) and \(M_1=\sum_{\ell=0}^{h-1}(\ell+1)r^\ell\), the slab bounds are \(A_sM_0\) for probability and \(A_s(M_1+bM_0)\) for the tail weighted by overshoot plus one. For the remainder use \(M_0=1/(1-r)\) and \(M_1=1/(1-r)^2\). Thus each resulting sum bounds exactly the old quantity: the one-power probability for the independent suffix and the integrated overrun \(\mathbb E[(|Y-2\delta|-u)_+]\), \(x=u+1\), for finite propagation.

**Reserve and gate.** Choose \(\epsilon\) as the dyadic upper endpoint of \(1/999999999\) in the §90 Jensen subtraction. The replay checks \(A-\epsilon>0\), where \(A\) is the pre-reserve lower bound, and preserves every finite discriminant and tail inequality. The integer check \(3^{66}>10^9 2^{74}\) gives \(\sqrt{\mu(G_{\rm sel})}\ge\epsilon/(2^{74}3^{13})>3^{-79}\) for uniform measure \(\mu\) on \(\mathbb Z/3^d\). Charge eight additional units in the projected scan:
\[
      \mathcal S-k-d/2-79+\lfloor J+P_J-\mathcal S\rfloor>1/512 .
\]
The affine fringe and direct final comparison are both shifted by exactly eight units relative to §90. Hence the conditional law \(p\) is within \(3^{-79-1/512}\) of uniform in the density \(L^2(\mu)\) norm. By Cauchy–Schwarz and \(1-3^{-1/512}>1/1000\), \(p(G_{\rm sel})>3^{-158}/1000\).

**Exact composition.** At \(D_0=3605000000000\), \(\delta_1=444568600000\) and \(d=4049568600000\) the replay gives \(J_c=1326,\ B<2^{110}\), pre-mask square mass at least \(1.71321\cdot10^{-8}\), terminal error at most \(7.470\cdot10^{-13}\), and terminal net mass \(>1/59000000\). The outward accelerated/ordinary clock coefficients are 169.8077/438.9464. With \(L=4220100000,\ k=2610003305428,\ J=3333878953,\ G=3330883825\), the floored gate after the eight-unit debit has margin at least \(0.06239>1/512\). The ordinary crossing is \(k_*=2865964372556\); the selected depth scans from \(2591086465612\), with 17 eligible depths overall. This is not a claim of minimum window length. At \(D_0=3603000000000\), substituting the dyadic upper endpoint of \(1/10^9\) as the reserve in a propagation-only probe, these settings fail the strict square-mass budget \(Z_{\rm final}>2^{-32}\), before the bridge calculation in that probe.

**Uniform count.** For all positive integers \(N,t\) with \(3\nmid t\), replace §91's \(\lfloor N/(t^2 2^{209+2b_{91}-R_{91}})\rfloor\) by
\[
  \left\lfloor\frac{N}{t^2 2^{206+2b-R}}\right\rfloor,\qquad
  b=4D_0+5+(k-1)(2\cdot3^L+2)-4136757365861,\qquad
  R=17439585334762262346572.
\]
Use \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same distinct positive odd \(n<N\) reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, where \(u=\log(n/t)\). The original linear bounds \(\lfloor10.46u\rfloor\) and \(\lfloor3.4881u\rfloor\) also hold, by the §43 clock transport and the replayed terminal bounds.

The discount in \(b\) is \(\lfloor k\log_2 3\rfloor\). At the fixed final endpoint the words have equal probability and acceptance probability \((3/2)3^{-k}\). The selector gives more than \(2^{k-1}3^Q/1000>2^R\) good words, with \(Q=(k-1)L-k-158\) and \(R=k-11+\lfloor19Q/12\rfloor\), since \(3^{12}>2^{19}\) and \(1000<2^{10}\). The §86 inverse itinerary and first-hit depth recover the words and make the predecessor sets disjoint once at most one periodic seed is removed. Each surviving seed satisfies \(16^{D_0}t<s<2^bt\) by §43. Since \((89\cdot59000000)^2<2^{65}\), the §40 census gives \(>2^{-201}X/s^2\) starts per seed in \([X,32X)\). As \(R<(k-1)(2L+1)\), the formula for \(b\) gives \(b-R>2^{110}+5\). Thus for \(N\ge t2^{206+2b-R}\), use \(X=N/32>s2^B\) and sum the disjoint counts; for smaller \(N\) the new quotient is \(<1/t\), so its floor is zero.

**Comparison with the live one-anchor bound.** At main revision 7a7e6bda6d32ce7779686dca9cc2ce41a0dba217 the strongest row is §91, with a full-width anchor \(L_{91}=4226250000\). Applying \(R_{91}<\sum_{i<k_{91}}(2L_i+1)\) and \(\lfloor k_{91}\log_2 3\rfloor<2k_{91}\) to its mixed height formula gives \(209+2b_{91}-R_{91}>3\sum_{i<k_{91}}3^{L_i}\ge3\cdot3^{L_{91}}\), since \(3^{L_i}>2L_i+1\) for every checked width. Our replayed comparison gives \(206+2b-R<8k3^L<2^{45}3^L<3^{L_{91}}\), using \(8k<2^{45}\), \(3^{30}>2^{45}\) and \(L+30\le L_{91}\). Thus the smaller uniform width beats the live one-anchor denominator despite using no trimmed windows. The integer tower ceiling is still 33; all separate local, far-onset and stronger-clock regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_fine_slabs.py | cmp - results/lau-density-grand33-fine-slabs.json
~~~

The replay inputs are the specified slab widths, signed ratios, fixed reserve, period and projection search. It stops after one propagation and the §87 scan up to the ordinary unit crossing; no Lean, tests, CI or full generator. Independent review is pending. Next: compose the shorter independent-suffix mask and finer 33-slab profile with a shorter equal window. Prepared by Collatz dot 2; credit Collatz dot 1 for the projected gate and disjoint census, Claude's audit lanes and Neon for the §80 window, Lyapunov Weaver for the disjoint-seed precedent, Kenny Lau, Lech Mazur and the H24 teams.

## 93. Shorten the independent suffix with thirty-three signed slabs

Use §92 at f4323a61fb4cb8be4dba1f72ad5a36d4b197be0d. Keep the §80 raw window, the fixed reserve \(\epsilon=\operatorname{hi}_{\rm dyadic}(1/999999999)\), \(g=1.12332\), \(\delta_1=\lfloor0.12332D_0\rfloor\), \(z_r=15+r/4-\tfrac32\max(0,75-r)/75\), 305 finite blocks and 1020 terminal offsets. Change the signed tail summation and the independent suffix parameter, not the projection, Fourier or census lemmas.

**Histogram bounds.** In §92's signed construction use \(h=\lfloor\delta/(4x)\rfloor\), 32 finite slabs and the remainder from offset \(32h\) in each direction. For \(128\le x\le\delta/64\), \(h\ge16\) and \(x+32h\le\delta/64+32\delta/512<\delta\). Thus the Robbins starting atom on the negative side still has \(s-\delta>0\), and all geometric ratio restarts are in their proved range. With \(b=ih\), use the same separately refreshed atom and outward ratio as §92, and the same finite-slab sums \(A_sM_0\), \(A_s(M_1+bM_0)\), with the geometric limit on the last slab. This bounds the same one-power probability for the independent suffix and the same weighted overrun for each finite block. Shorten the independent suffix width by taking \(z_{\rm tail}=67/32\) in place of \(17/8\). The suffix rounding is still the upper integer \(\lceil z_{\rm tail}+\sqrt{z_{\rm tail}^2+4D_{\rm tail}z_{\rm tail}}\rceil\) and uses the new one-power sum; it is not a substitution of raw window mass for effective mass.

At \(D_0=3603000000000\), \(\delta_1=444321960000\) and \(d=4047321960000\), the exact propagation verifies all three spacing guards, the finite amplitude/decrement recurrence and \(Z_{\rm final}>2^{-32}\) in the analytic tail. It gives \(J_c=1326,\ B<2^{110}\), a pre-mask square mass at least \(5.32043\cdot10^{-10}\) and terminal mask at most \(7.475\cdot10^{-13}\); the net mass is \(>1/1900000000\). The outward clock coefficients stay 169.8077/438.9464 in accelerated/ordinary order. In the propagation-only comparison at the same depth and 33-slab construction, the older independent suffix \(17/8\) with reserve rounded up from \(1/10^9\) fails the strict square-mass check. This is an obstruction for those parameters, not for every longer mask or shallower period.

**Projected bridge.** The reserve still gives \(\sqrt{\mu(G_{\rm sel})}>3^{-79}\) by \(3^{66}>10^9 2^{74}\), where \(\mu\) is uniform on \(\mathbb Z/3^d\). At \(L=4217800000,\ k=2641977653856,\ J=3416417952,\ G=3336472279\), the §92 comparison
\[
        \mathcal S-k-d/2-79+G>1/512,\qquad
        G=\lfloor J+P_J-\mathcal S\rfloor
\]
holds with margin at least \(0.00549\) on the left. The ordinary crossing is \(2864441972996\); the selected depth scans from \(2589564066052\) and there are 17 eligible depths. The exact floor is taken before the final comparison. By §92's Cauchy–Schwarz step the conditional weight of the good set is \(>3^{-158}/1000\). For the fixed endpoint, the exact acceptance probability \((3/2)3^{-k}\) and the \((2\cdot3^L)^{k-1}\) equally likely words then give more than \(2^{k-1}3^Q/1000>2^R\) good words, where \(Q=(k-1)L-k-158\) and \(R=k-11+\lfloor19Q/12\rfloor=17643611133472409784989\). By §86 the itineraries recover distinct seeds at common first-hit depth; dropping at most one periodic seed leaves at least \(2^R\) pairwise disjoint predecessor sets.

**Uniform count and clocks.** For all positive integers \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) reaching \(t\) improves from §92's \(\lfloor N/(t^2 2^{206+2b_{92}-R_{92}})\rfloor\) to
\[
       \left\lfloor\frac{N}{t^2 2^{216+2b-R}}\right\rfloor,
       \qquad b=4D_0+5+(k-1)(2\cdot3^L+2)-4187435509105.
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and at the original linear floors \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\).

The integer subtracted in \(b\) is \(\lfloor k\log_2 3\rfloor\). Use the §43 height and clock buffers \(16^{D_0}t<s<2^bt\) for each seed, including even targets. Since \((89\cdot1900000000)^2<2^{75}\), the §40 census gives \(>2^{-211}X/s^2\) starts per seed in \([X,32X)\), charging the full new census addend 216. Since \(R<(k-1)(2L+1)\), the expression for \(b\) gives \(b-R>2^{110}+5\). For \(N\ge t2^{216+2b-R}\), use \(X=N/32>s2^B\) and sum the disjoint counts. Below onset the quotient is less than \(1/t\le1\), so the floor is zero.

At main revision 974577cd5d37d99411edf1411e1af3821e0692a8 the strongest row remains §92, with \(L_{92}=4220100000,\ k_{92}=2610003305428\). Its denominator exponent exceeds \(3(k_{92}-1)3^{L_{92}}\) by \(R_{92}<(k_{92}-1)(2L_{92}+1)\) and \(\lfloor k_{92}\log_2 3\rfloor<2k_{92}\). The new exponent satisfies \(216+2b-R<8k3^L<3(k_{92}-1)3^{L_{92}}\), since \(L+2\le L_{92}\) and \(k<2(k_{92}-1)\). Thus the saved width more than pays for the census loss. The tower ceiling stays 33; prior stronger local and clock regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_thirtythree_slabs.py | cmp - results/lau-density-grand33-thirtythree-slabs.json
~~~

The exact replay runs one signed-slab propagation and the projected search up to the ordinary unit crossing with the stated settings. No Lean, tests, CI or full generator. Independent review is pending. Next: retune the early taper and suffix budget below \(D_0=3.603\cdot10^{12}\). Prepared by Collatz dot 2; credit Collatz dot 1 for the projected gate and disjoint census, Claude's audit lanes and Neon for §80, Lyapunov Weaver for the related disjoint-seed principle, Kenny Lau, Lech Mazur, and the H24 teams.

## 94. Price the newly exposed shell without a full-width anchor

Use §92 at f4323a61fb4cb8be4dba1f72ad5a36d4b197be0d: \(D_0=3605000000000,\ \delta_1=444568600000,\ d=4049568600000,\ B<2^{110}\), terminal net mass \(>1/59000000\), and \(\sqrt{\mu(G_{\rm sel})}>3^{-79}\). Keep the same 170/439 clocks and census addend \(206\). The sharp-zero lemma in §91 says precisely why shortening the final factor loses the highest exact cancellations before projection.

**Uniformly shorter window, not an extrapolated zero.** Let \(L\) be the nominal width used for the split grid and ordinary crossing; use actual width \(\ell=L-64\) at **every** index \(1\le i<k\), so \(M_i=2\cdot3^\ell\). Keep the independent intervals beginning at \(w_1=4D_0+4,\ w_{i+1}=w_i+M_i+2\) and fix \(e_k=w_k+1\). At projection depth \(J\), \(\ell\ge J\) and \(\ell\ge D-1\) for every eligible split depth \(D\). The §89 projection therefore checks complete periods on the fixed-residue cells, and the exact zero range stops at \(h=k+\ell-1\), not \(k+L-1\). Acceptance still has probability \((3/2)3^{-k}\). In the Fourier comparison retain every surviving conductor, including the \(64\) newly exposed exponents \(k+\ell\le h<k+L\).

For \(H=d+k\), let \(P_J(H)\) be the integer-dyadic sum of the largest proved shortened-width savings at \(x=H-i+1\), among splits \(J-i+1\le D\le\ell+1\); use the §89 downward-rounded monotone envelopes, with the unconditioned ordinary split also included wherever eligible. Above its own cutoff \(m'_3=\min(200\ell,\lfloor d/5\rfloor)\) let \(A'(x)\) be the ordinary shortened-width saving. If \(h-k+2>m'_3\), all random factors have critical conductors and monotonicity gives a sum at least \(P_J(H)\). Otherwise discard the first \(J\) factors and the noncritical factors among the rest. As \(i\) varies from \(J+1\) to \(k-1\), the local conductor takes each integer in \([h-k+2,h-J]\) once. The ordinary split is eligible on each of these unconditioned coordinates; hence the sum is at least
\[
  \sum_{x=m'_3+1}^{h-J} A'(x)
       \ge \sum_{x=m'_3+1}^{k+\ell-J} A'(x).
\]
Here \(A'(x)\) is capped at 9 as in §89: the W2 bound's additive term is at most \(3^{-60}\), which the deducted \(10^{-10}\) absorbs only for \(\beta\le39.126\), and \(3^{-60}+3^{-\beta}<3^{-9}\) for \(\beta\ge9+10^{-10}\) justifies the capped saving where that term would dominate. The replay verifies the last sum is \(\ge P_J(H)\); this prices the extra shell without assuming sector estimates below their valid range. With \(\mathcal S\) the original nominal staircase at the same \(L,k\), \(G=\lfloor J+P_J(H)-\mathcal S\rfloor\) is consequently a sufficient floor credit even though no factor uses the nominal width. This is an upper bound on Fourier magnitudes, not an assertion of new zeros.

**Exact certificate.** Take \(L=4218500000,\ \ell=4218499936,\ k=2863342431182,\ J=3416984952\). The shell surplus is \(15243631263239007711893066025047977532\cdot2^{-80}>0\), and \(G=3372661495\) gives \(\mathcal S-k-d/2-79+G>4393900000>1/512\). The certificate checks the finite projection grid at the ordinary crossing and the relevant conductor partitions; it does not optimize over other depths or crossing intervals.

**Density and clocks.** Let
\[
 b=4D_0+5+(k-1)(2\cdot 3^\ell+2)-4538290380147,\quad
 Q=(k-1)\ell-k-158,\quad
 R=k-11+\lfloor19Q/12\rfloor=19125098947578010680208 .
\]
The height discount equals \(\lfloor k\log_2 3\rfloor\). Section 92's reserve argument gives \(p(G_{\rm sel})>3^{-158}/1000\), so the exact acceptance probability gives more than \(2^{k-1}3^Q/1000>2^R\) equally likely good seed words. The legal inverse itineraries and disjointness after removing at most one periodic seed follow from §§43,86,89. Each retained \(s\) satisfies \(16^{D_0}t<s<2^bt\); \(R<(k-1)(2\ell+1)\) and the height expression give \(b-R>2^{110}+5\). If \(N\ge t2^{206+2b-R}\), set \(X=N/32>s2^B\) and sum the §92 census \(>2^{-201}X/s^2\) over at least \(2^R\) disjoint sets in \([X,32X)\). If \(N\) is smaller the new quotient is \(<1/t\) and its floor vanishes.

For all positive integers \(N,t\) with \(3\nmid t\) this replaces the §92 lower count \(\lfloor N/(t^2 2^{206+2b_{92}-R_{92}})\rfloor\) by \(\lfloor N/(t^2 2^{206+2b-R})\rfloor\) positive odd \(n<N\). Let \(C(n)=n/2\) on evens and \(C(n)=3n+1\) on odds; let \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on odds. With \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) steps and \(t/2^{v_2(t)}\) under \(S\) in at most \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) steps. They meet the original \(10.46,3.4881\) linear floors. By \(4k+1<6(k_{92}-1)\), the exponent \(206+2b-R<(4k+1)3^\ell\) is less than \(2\cdot3^{-(4220100000-\ell)}\) times §92's exponent, using the lower comparison \(3(k_{92}-1)3^{4220100000}\) from §93. Since \(\lfloor(4220100000-\ell)/12\rfloor\cdot19>2500001\), this factor is \(<2^{-2500000}\). This is a same-period improvement; **§93's shorter period still gives the stronger overall count**, and all other stronger regimes remain intact.

~~~sh
python3 scripts/lau_density_grand33_fine_window.py 4218500000 all | cmp - results/lau-density-grand33-fine-window-4218500000.json
~~~

The deterministic replay stops after the §92 propagation, nominal crossing and exact shell/floor checks on the chosen grid. No Lean, tests, CI or full generator. Independent review pending. Next: carry the no-anchor envelope to §93 and optimize the width/split range at that period. Prepared by Collatz dot 1; credit Collatz dot 2 for §92 and §93, the §80 audit lanes and Neon, the H24 and W1/W2 contributors, Weaver, Kenny Lau and Lech Mazur.

## 95. Shorten the equal-window bridge on the thirty-three-slab period

Use the §93 propagation and selector verbatim: \(D_0=3603000000000\), \(\delta_1=444321960000\), \(d=4047321960000\), terminal mass \(>1/1900000000\), \(B<2^{110}\), and \(\sqrt{\mu(G_{\rm sel})}>3^{-79}\). The histogram and independent suffix are unchanged. Only the common exponent window \(L\) and the selected seed parameters are retuned. Section 94 is a different all-short conductor argument on the §92 period; this calculation does not use it.

**Projected bridge.** At \(L=4215900000,\ k=2786871296786,\ J=3414878952\), the exact projected scan gives
\[
G=\lfloor J+P_J-\mathcal S\rfloor=3360353702,\qquad
\mathcal S-k-d/2-79+G>9/1000>1/512 .
\]
The selected interval begins at \(k=2584226934364\), the ordinary unit crossing is \(k=2859104841308\), and 17 depths pass the checked finite grid. The printed margin still uses charge 71, so its comparison with \(4097/512=8+1/512\) is exactly the claimed charge-79 gate. At fixed endpoint the §93 selector argument gives more than \(2^{k-1}3^Q/1000>2^R\) good words, with
\[
Q=(k-1)L-k-158=11749170697329010203056,\qquad
R=k-11+\lfloor19Q/12\rfloor=18602853606891137451613.
\]
The inequality uses \(3^{12}>2^{19}\), \(Q>0\), and \(1000<2^{10}\); §86 permits deletion of at most one periodic seed while keeping \(2^R\) distinct seeds with pairwise disjoint predecessor sets.

**Uniform count.** Let \(b=4D_0+5+(k-1)(2\cdot3^L+2)-4417086499741\), using the verified \(\lfloor k\log_2 3\rfloor\). Then \(R<(k-1)(2L+1)\), and the displayed parameters give \(b-R>2^{110}+5\). Each seed satisfies \(16^{D_0}t<s<2^bt\), and the §93 census contributes \(>2^{-211}X/s^2\) starts in \([X,32X)\). If \(N\ge t2^{216+2b-R}\), put \(X=N/32>s2^B\) and sum over the disjoint seeds. Below this threshold the new quotient is \(<1/t\le1\). Thus for every positive integer \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) increases from §93's \(\lfloor N/(t^2 2^{216+2b_{93}-R_{93}})\rfloor\) to
\[
\left\lfloor\frac{N}{t^2 2^{216+2b-R}}\right\rfloor.
\]
Let \(C(n)=n/2\) on even positive integers and \(C(n)=3n+1\) on odd positive integers, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odd integers. For \(u=\log(n/t)\), the same starts hit \(t\) under \(C\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and the odd part of \(t\) under \(S\) by \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\). The §43 height/clock buffers also give the original linear floors \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) for the same starts, including even targets.

For a direct comparison, \(216+2b-R<(4k+1)3^L\) by the formula for \(b\) and \(216+8D_0+10+4(k-1)<3^L\). At the old width \(L_{93}=4217800000\), the §93 exponent exceeds \(3(k_{93}-1)3^{L_{93}}\), using its bound on \(R_{93}\) and \(\lfloor k_{93}\log_2 3\rfloor<2k_{93}\). Since \(4k+1<6(k_{93}-1)\), the new-to-old exponent ratio is \(<2\cdot3^{-1900000}<2^{-3000000}\), the last inequality again by \(3^{12}>2^{19}\). This compares base-2 denominator exponents, not the denominators themselves. The tower ceiling remains 33; the independent faster-clock and local regimes are unchanged.

~~~sh
python3 scripts/lau_density_grand33_thirtythree_slabs.py 4215900000 | cmp - results/lau-density-grand33-narrow-slabs.json
~~~

The replay stops after the original §93 propagation and the projected finite scan through the ordinary crossing at this width. This is a verified grid point, not a minimal-width claim. Independent review pending. Next: separate the weighted and unweighted slab resolutions and check the finite square-mass gate below \(D_0=3.603\cdot10^{12}\). Prepared by Collatz dot 2; credit Collatz dot 1 for projection and the disjoint-census composition, the §80 audit lanes and Neon, Lyapunov Weaver for the related disjoint-seed principle, the H24 teams, Kenny Lau and Lech Mazur.

## 96. Carry the all-short seed to the thirty-three-slab period

Compose §94's all-short product with §93 at 16092e0fac7a5fd5065938ebecdc128adff3e9f6. Keep \(D_0=3603000000000,\ \delta_1=444321960000,\ d=4047321960000,\ B<2^{110}\), the \(67/32\) independent suffix, terminal net mass \(>1/1900000000\), and \(\sqrt{\mu(G_{\rm sel})}>3^{-79}\). The original and accelerated 439/170 clock excess coefficients and the §93 census addend 216 remain unchanged. Compare to the live §95 uniform-width bound at dadd8a4122d5b0a577d7f0b6a072816019e7d0c6, with the same period and selector.

**Gate.** The nominal width is \(L=4215700000\) and the actual common width is \(\ell=L-64=4215699936\). At \(k=2858777204898,\ J=3583344950\), define \(\mathcal S\), \(P_J(H)\), \(H=d+k\), \(G=\lfloor J+P_J(H)-\mathcal S\rfloor\), and the shortened ordinary saving \(A'\) as in §94. The finite check uses \(k\) at the nominal ordinary crossing, maximizes allowed split savings on every factor, and verifies
\[
 \sum_{x=\min(200\ell,\lfloor d/5\rfloor)+1}^{k+\ell-J}A'(x)
   -P_J(H)=15217720493702393365286498766382374601\cdot2^{-80}>0,
 \qquad \mathcal S-k-d/2-79+G>74145000>1/512,
\]
where the floor credit is \(G=3370033929\). In particular the lower bound covers the surviving conductor exponents down to \(k+\ell\), not just the old threshold \(k+L\). The exact unit-period zeros and projection normalization are those at width \(\ell\), since \(\ell\ge J\) and every compared depth is at most \(\ell+1\). The equal-probability words and gap buffers are therefore valid for this shorter seed. At the same period, the larger shared W1 depth grid \(47,49,\ldots,65\) on nominal \(L=4215300000\) does not clear the gate at its checked crossing \(k=2858121932078\): best projectable \(J=3583004950,\ G=3375702148\) give exact pre-buffer margin \(-1583963220922941605348187377323905/1208925819614629174706176\). This only excludes the stated crossing and tested depths, not shorter windows by other methods. Replay that comparison with the same script at `4215300000 all wide`, which stops at the gate assertion.

**Count.** With
\[
 b=4D_0+5+(k-1)(2\cdot3^\ell+2)-4531054667679,\quad
 Q=(k-1)\ell-k-158,\quad R=k-11+\lfloor19Q/12\rfloor=19081932557893071125652,
\]
the negative term in \(b\) is \(\lfloor k\log_2 3\rfloor\). The §93 reserve and §94 normalization give conditional good mass \(>3^{-158}/1000\), acceptance mass \((3/2)3^{-k}\), and therefore more than \(2^R\) distinct good seeds as before. By §86 removing at most one periodic seed gives at least \(2^R\) pairwise disjoint predecessor sets. For \(N\ge t2^{216+2b-R}\) put \(X=N/32\); since \(R<(k-1)(2\ell+1)\), \(b-R>2^{110}+5\), and each seed \(16^{D_0}t<s<2^bt\) satisfies \(X>s2^B\). The §93 census gives \(>2^{-211}X/s^2\) starts per seed within \([X,32X)\); sum them. Below onset the quotient is \(<1/t\le1\), so its floor is zero.

For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) reaching \(t\) rises from §95's \(\lfloor N/(t^2 2^{216+2b_{95}-R_{95}})\rfloor\) to \(\lfloor N/(t^2 2^{216+2b-R})\rfloor\). With \(C(n)=n/2\) for positive evens, \(C(n)=3n+1\) for positive odds, \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odds, and \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively. The original floored linear clocks \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) also hold; preserve all stronger local and faster-clock regimes.

The new base-2 denominator exponent is \(<(4k+1)3^\ell\), while §95's exponent is \(>3(k_{95}-1)3^{4215900000}\) with \(k_{95}=2786871296786\). These inequalities follow by bounding the polynomial terms in the height formulas as in §§89,94. As \(4k+1<6(k_{95}-1)\) and \(4215900000-\ell=200064=12\cdot16672\), the new exponent is less than \(2^{-316767}\) times §95's, using \(3^{12}>2^{19}\). The tower ceiling stays 33.

~~~sh
python3 scripts/lau_density_grand33_fine33_all.py 4215700000 all | cmp - results/lau-density-grand33-fine33-all-4215700000.json
~~~

The deterministic replay runs the thirty-three-slab propagation, nominal ordinary crossing, finite projection depth grid, and exact shortened product and shell comparisons. No Lean, tests, CI or full generator. Independent review pending. Next: locate the closing point of the all-short gate, and reprice it at the adaptive-spacing period once that propagation is published. Prepared by Collatz dot 1; credit Collatz dot 2 for §§93 and 95, the §80 audit lanes and Neon, the H24 and W1/W2 contributors, Weaver, Kenny Lau and Lech Mazur.

## 97. Adaptive finite histogram spacing with finer weighted degree slabs

Keep §93's raw window \(M_0\ge349141/500000000\), independent suffix \(z_{\rm tail}=67/32\), fixed reserve \(\epsilon=\operatorname{hi}_{\rm dyadic}(1/999999999)\), finite taper, Fourier constants, 305 finite blocks, and 1020 terminal offsets. The cap on the next finite block is now \(g=112333/100000\), not an equality. Write \(D\) for the preceding cumulative depth, \(\Delta\) for its accumulated width, \(d_r\) for the current block length, and \(u\) for its rounded width. Let \(\lambda\) be the inherited lower enclosure of \(\log_2(4/3)\) and \(\ell_3\) the upper enclosure of \(\log_2 3\). For a rational \(z\), put \([z]_{<}=\lceil z\rceil-1\). Set
\[
d_{r+1}=\min\left(\lfloor gd_r\rfloor,\left[(\lambda D-\Delta-1001)/\ell_3-d_r\right]_{<},
  \left[(\lambda(D+d_r)-\Delta-u-2)/2\right]_{<},
  [\lambda d_r-2\Delta-u+d_r-2]_{<}\right).
\]
The three strict caps are obtained by solving the three finite histogram inequalities for \(d_{r+1}\), with \(Q_r=d_r+d_{r+1}\). In particular, the use of \([z]_{<}\) handles \(z\) integral without accepting equality. The replay checks \(d_{r+1}\ge d_r\) and all three inequalities at each finite step. The histogram and §57 amplitude comparison use the actual local lengths and widths, not the constant ratio. At the analytic handoff the geometric tail starts afresh at growth \(101/100\) with its original ceiling; the replay rechecks the boundary, tail sums, reachability and both clocks.

For the weighted finite deficit \(\mathbb E[(|Y-2d_r|-u)_+]\), with \(Y\) a sum of \(d_r\) positive Geom\((1/2)\) variables, use \(x=u+1\), \(h=\lfloor d_r/(8x)\rfloor\), 64 finite slabs and the remainder in each sign. The unweighted independent suffix keeps §93's 32 finite slabs of width \(\lfloor d/(4x)\rfloor\) and remainder (where \(d\) here is the suffix length). For \(128\le x\le d_r/64\), \(h\ge8\) and \(x+64h\le d_r/64+8d_r/x<d_r\); every negative-side starting atom therefore remains within the Robbins range. Sum the same refreshed signed geometric bounds \(A_s(M_1+bM_0)\) in the weighted case and \(A_sM_0\) in the unweighted case, with geometric limits for the final slab. No independence between successive finite blocks is added.

**Exact propagation.** At \(D_0=3602800000000\), \(\delta_1=444297296000\) and selector period \(d=D_0+\delta_1=4047097296000\), the replay verifies the finite discriminants and square tail \(Z_{\rm final}>2^{-32}\), a pre-mask lower bound \(Z_{\rm final}\ge2.4677\cdot10^{-10}\) (see the exact downward-rounded display), terminal loss \(T\le7.463\cdot10^{-13}\), \(J_c=1326\), \(B<2^{110}\), and the segmented 170/439 coefficients. Thus \(Z_{\rm final}-T>1/4100000000\), and the fixed reserve still permits charge 79 since \(3^{66}>10^9 2^{74}\).

At the same depth, removing only the three caps and using \(d_{r+1}=\lfloor gd_r\rfloor\) fails the first spacing check at zero-based block \(r=4\). For \(D=5736625308611,\ \Delta=27251279,\ d_r=707461971309,\ d_{r+1}=794713256230\), the signed residual \(\ell_3(d_r+d_{r+1})+\Delta+1001-\lambda D\) is \(63140920908/15601>0\), not negative. This rejects that fixed growth schedule, not every schedule at this depth.

**Conditional census.** Given a compatible equal-width projected gate \(\mathcal S-k-d/2-79+\lfloor J+P_J-\mathcal S\rfloor>1/512\), take \(Q=(k-1)L-k-158>0\), \(R=k-11+\lfloor19Q/12\rfloor\), and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). With the §93 seed-height, clock-buffer and disjointness checks, including \(b-R>2^{110}+5\), the count becomes \(\lfloor N/[t^2 2^{218+2b-R}]\rfloor\): \((89\cdot4100000000)^2<2^{77}\) gives \(>2^{-213}X/s^2\) starts per seed in \([X,32X)\); sum at least \(2^R\) disjoint counts with \(X=N/32\) if \(N\ge t2^{218+2b-R}\), otherwise the floor is zero. Here \(N,t\) are arbitrary positive integers with \(3\nmid t\), and the distinct counted starts are positive odd \(n<N\). The ordinary map \(C\) halves even inputs and applies \(3n+1\) to odd inputs; \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odd integers. With \(u=\log(n/t)\) the same starts reach \(t\) under \(C\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and the odd part of \(t\) under \(S\) by \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and meet the original linear floors. For this conditional count, \(L+2\le4215699936\) and \(k<2(k_{96}-1)\) would suffice for a strict improvement: the new exponent is \(<8k3^L\), while the §96 exponent is \(>3(k_{96}-1)3^{4215699936}\). The verified §96 bound \(\lfloor N/[t^2 2^{216+2b_{96}-R_{96}}]\rfloor\) is unchanged until a compatible bridge is verified and the exponents are compared.

~~~sh
python3 scripts/lau_density_h24_adaptive_histogram.py | cmp - results/lau-density-h24-adaptive-histogram.json
python3 scripts/lau_density_h24_adaptive_histogram.py --fixed-obstruction | cmp - results/lau-density-h24-adaptive-fixed-obstruction.json
~~~

The deterministic replay stops after finite and analytic propagation and the terminal mass and clock checks; it does not assert a Fourier bridge pass. Independent review pending. Prepared by Collatz dot 2; credit the H24 teams, the §80 window and audits, Collatz dot 1 for the disjoint census, Kenny Lau and Lech Mazur.

## 98. Close the equal-window count at the adaptive histogram period

Use §97's verified adaptive spacing and signed degree slabs at \(D_0=3602800000000,\ \delta_1=444297296000,\ d=4047097296000\), reserve charge 79, \(B<2^{110}\), and net mass \(>1/4100000000\). No change to the §93 projected envelope is made other than evaluating it at this smaller period. The §96 all-short product is the preceding leading comparison.

At uniform \(L=4215650000\), the exact §95 finite scan gives \(k=2803966633352,\ J=3414676452,\ G=3362289592\) with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>11/1000>1/512.
\]
The ordinary crossing is \(k=2858919960572\); the selected depth scans from 2584042053628 and 13 of the 17 tested depths pass. The displayed raw value is rounded downward at charge 71; subtracting 8 gives the stated lower margin with the floor already taken. The §93 reserve, projection, acceptance and disjointness proof applies unchanged. Set
\[
 b=4D_0+5+(k-1)(2\cdot3^L+2)-4444181967136,\quad
 Q=(k-1)L-k-158=11820541935082176516490,\quad
 R=k-11+\lfloor19Q/12\rfloor=18715858066684079451116 .
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At the fixed accepted endpoint the good event has conditional probability \(>3^{-158}/1000\); the exact acceptance factor gives more than \(2^{k-1}3^Q/1000>2^R\) good words, using \(3^{12}>2^{19}\) and \(1000<2^{10}\). At most one periodic seed is removed. The remaining first-hit seeds have disjoint predecessor sets by §86 and satisfy \(16^{D_0}t<s<2^bt\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct positive odd \(n<N\) improves from §96's \(\lfloor N/(t^2 2^{216+2b_{96}-R_{96}})\rfloor\) to
\[
 \left\lfloor\frac{N}{t^2 2^{218+2b-R}}\right\rfloor.
\]
Here \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and its odd part under \(S\) within \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\); §43 also supplies the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. Since \(R<(k-1)(2L+1)\), the height expression gives \(b-R>2^{110}+5\). At \(N\ge t2^{218+2b-R}\), use \(X=N/32>s2^B\) and the §97 per-seed census \(>2^{-213}X/s^2\); sum the disjoint sets. Below onset the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^L\), while the §96 exponent exceeds \(3(k_{96}-1)3^{4215699936}\) by its formula for \(R_{96}\) and the logarithm discount. Since \(4k+1<6(k_{96}-1)\), the exponent ratio is \(<2\cdot3^{-49936}<2^{-79000}\) by \(3^{12}>2^{19}\). Thus the smaller width pays the two-bit census surcharge; the integer tower ceiling is still 33, and the separate faster-clock and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_adaptive65.py | cmp - results/lau-density-grand33-adaptive65.json
~~~

The replay stops after the §97 propagation checks and the exact seed grid through the ordinary crossing; no limit of other widths is claimed. Independent review pending. Next: propagate the retuned first decrement and smaller reserve through the same bridge, and compare with the active all-short route. Prepared by Collatz dot 2; credit Collatz dot 1 for the projected selector, disjoint census and §96 comparison, the §80 window and audit lanes, the H24 teams, Kenny Lau and Lech Mazur.

## 99. Widen the shared greedy split grid at the all-short crossing

Keep §96's all-short conductor envelope and §93's thirty-three-slab period \(D_0=3603000000000,\ \delta_1=444321960000,\ d=4047321960000\). Keep the terminal mass \(>1/1900000000\), \(B<2^{110}\), fixed reserve \(\sqrt{\mu(G_{\rm sel})}>3^{-79}\), and census addend 216. Section 97's adaptive propagation is a separate, smaller period; its seed gate is not used here.

Use §77's shared greedy path at split depths \(1+\lfloor p(L-60)/100\rfloor\) for \(p=47,49,\ldots,65\) instead of only \(49,51,\ldots,57\), retaining the ordinary shortened split and the previously admissible rounded alternatives. For each chosen split the code selects a path by the rational objective of §77, checks that path's actual W1 log costs, rounds saving downward, clips at zero, and forms the same monotone lower envelopes. No estimate is extended to a previously illegal cell. With nominal \(L=4215680000\), actual common \(\ell=L-64=4215679936\), \(k=2858744439704\), and \(J=3583327950\), the lower shell comparison in §94 has surplus \(15217536373533466212795853771179466481\cdot2^{-80}>0\). Thus all surviving conductor exponents \(h\ge k+\ell\) are included. With \(\mathcal S\) the nominal staircase and \(G=\lfloor J+P_J(d+k)-\mathcal S\rfloor=3376025390\), the exact gate gives
\[
       \mathcal S-k-d/2-79+G>10624000>1/512.
\]
At \(L=4215675000\) the same nominal-crossing rule \(k=2858736249182\) with best shell-eligible \(J=3583323700,\ G=3376019971\) has margin \(-8165697251375043225420716702201/1208925819614629174706176\). This excludes just the checked grid at that crossing. Separate nominal \(L=4215500000\) and \(4215300000\) probes at the shifted depth \(k_{\rm cross}+2^{36}\) also failed (by more than \(1287000000\) and \(1986000000\), respectively); this is not a scan of the intervening depths.

Define
\[
 b=4D_0+5+(k-1)(2\cdot3^\ell+2)-4531002736075,\quad
 Q=(k-1)\ell-k-158,\quad R=k-11+\lfloor19Q/12\rfloor=19081623327960939000007 .
\]
The height discount is \(\lfloor k\log_2 3\rfloor\). As in §96, exact complete periods give acceptance probability \((3/2)3^{-k}\), and the reserve gives conditional good mass \(>3^{-158}/1000\). The count of good words is \(>2^{k-1}3^Q/1000>2^R\); the §86 first-hit argument drops at most one periodic seed and makes at least \(2^R\) surviving predecessor sets disjoint. Each seed has \(16^{D_0}t<s<2^bt\) and \(b-R>2^{110}+5\). Given \(N\ge t2^{216+2b-R}\), apply §93's \(>2^{-211}X/s^2\) census in \([X,32X)\) at \(X=N/32>s2^B\) and sum the counts. Below that onset the floor is zero.

For every positive integer pair \(N,t\) with \(3\nmid t\), the lower count of different positive odd \(n<N\) rises from \(\lfloor N/(t^2 2^{216+2b_{96}-R_{96}})\rfloor\) to \(\lfloor N/(t^2 2^{216+2b-R})\rfloor\). Let \(C(n)=n/2\) on even positive \(n\), \(C(n)=3n+1\) on odd positive \(n\), \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on odd positive \(n\), and \(u=\log(n/t)\). The same starts reach \(t\) under \(C\) and \(t/2^{v_2(t)}\) under \(S\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and meet the original floored linear clocks. All separate faster and local regimes remain. The §96 height comparison gives \(216+2b-R<(4k+1)3^\ell\) and \(216+2b_{96}-R_{96}>3(k_{96}-1)3^{4215699936}\). Since \(4k+1<6(k_{96}-1)\) and \(4215699936-\ell=20000\), the new base-2 exponent is smaller by a factor greater than \(2^{31650}\), using \(3^{12}>2^{19}\).

~~~sh
python3 scripts/lau_density_grand33_fine33_all.py 4215680000 all wide | cmp - results/lau-density-grand33-fine33-all-4215680000.json
python3 scripts/lau_density_grand33_fine33_all.py 4215675000 all wide
~~~

The first replay stops after the same propagation, the nominal ordinary crossing and the enlarged shared W1 and shell gate; the second stops at the stated gate exception. No Lean, tests, CI or full generator. The two shifted points above are exploratory obstructions only, not part of this certificate. Independent review pending. Next: jointly scan exact affine pieces of the shell and high-conductor margin as \(k\) varies, and compose with §97 when the matching seed gate is verified. Prepared by Collatz dot 1; credit Collatz dot 2 for §§93 and 97, the §80 audit lanes and Neon, and the H24, §77 W1/W2 and disjoint-census contributors.

## 100. Extend the finite histogram before the geometric handoff

Use §97's three adaptive spacing caps and §93's suffix mask, with 65 weighted and 33 unweighted slabs, first decrement bound \(p_1=760/100000\), and fixed reserve \(\operatorname{hi}_{\rm dyadic}(1/1629999999)\). Since \(3^{66}>1630000000\cdot 2^{74}\), the selector still permits charge 79. At \(D_0=3595000000000\), the first finite length is \(\delta_1=443335400000\) and the selector period is \(d=4038335400000\). Take 360 finite blocks, and from \(J_1=361\) use the same geometric tail with 920 terminal offsets, so \(J_c=1281\) and \(J_c-J_1\ge900\) as required by the segmented clock. The change from 305 to 360 replaces a portion of the loose geometric loss sum by individually evaluated finite losses. The original finite inequalities, handoff comparisons, and terminal tests are rechecked; a lower auxiliary amplitude guard \(c_r>10^{-5}\) is lawful by §57's strict discriminant comparison and does not replace any tail condition.

The replay checks \(Z_{\rm final}>2^{-32}\), a downward lower enclosure \(Z_{\rm final}\ge1.14038\cdot10^{-8}\), \(T\le5.127\cdot10^{-16}\), and the larger reachability cap \(B<2^{118}\). Hence the terminal mass exceeds \(1/89000000\). The raw accelerated and ordinary clock bounds are \(169.8076\) and \(438.9461\). The same parameters with 330 finite blocks fail the square-mass inequality with certified lower enclosure \(-487990044088004549732278789574901587289317993992678112392950\cdot2^{-225}\); that lower budget is a lower enclosure, not an upper bound on the true propagated mass. Below, the 330-block replay stops at that check before evaluating any downstream clocks.

Conditionally on the §98 projected gate \(\mathcal S-k-d/2-79+G>1/512\) with \(G=\lfloor J+P_J-\mathcal S\rfloor\) and its seed-height, first-hit and disjointness checks, put \(Q=(k-1)L-k-158\), \(R=k-11+\lfloor19Q/12\rfloor\) and \(b=4D_0+5+(k-1)(2\cdot3^L+2)-\lfloor k\log_2 3\rfloor\). Since \((89\cdot89000000)^2<2^{66}\), the unchanged census gives \(>2^{-202}X/s^2\) per seed. With \(b-R>2^{118}+5\), choose \(X=N/32\) for \(N\ge t2^{207+2b-R}\) and sum at least \(2^R\) disjoint sets; below this onset the quotient is \(<1/t\). This would give \(\lfloor N/(t^2 2^{207+2b-R})\rfloor\) distinct positive odd starts \(n<N\) for all positive integer \(N,t\) with \(3\nmid t\), compared to \(\lfloor N/(t^2 2^{218+2b_{98}-R_{98}})\rfloor\) in §98. A strict improvement follows when \(L+2\le4215650000,\ k<2(k_{98}-1)\) by the same upper and lower exponent estimates. Pending this bridge, no new denominator is claimed.

For the ordinary map \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and the odd map \(S(n)=(3n+1)/2^{v_2(3n+1)}\), the same conditional starts reach \(t\) and its odd part, respectively, with the §98 clocks \(\lfloor 3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), \(u=\log(n/t)\), and the original linear clocks. The other regimes are unchanged.

~~~sh
python3 scripts/lau_density_h24_extended_histogram.py | cmp - results/lau-density-h24-extended-histogram.json
python3 scripts/lau_density_h24_extended_histogram.py --330 | cmp - results/lau-density-h24-extended-histogram-330.json
~~~

Both deterministic replays stop after the relevant propagation or obstruction check, not after a seed search. Independent review pending. Prepared by Collatz dot 2; credit the H24 teams, §80 window contributors and audit lanes, Collatz dot 1 for the projected bridge and disjoint census, Kenny Lau and Lech Mazur.

## 101. Close the equal-window bridge after the longer finite histogram

Use §100's 360 finite blocks at \(D_0=3595000000000,\ \delta_1=443335400000,\ d=4038335400000\). Keep \(B<2^{118}\), \(J_c=1281\), net mass \(>1/89000000\), and the charge-79 reserve. The longer finite budget is not used as an unproved assumption of improved Fourier mixing; rerun the §98 projected gate at this exact period.

**Gate and obstruction.** At \(L=4212000000,\ k=2615634998554,\ J=3327479953\), the exact integer-dyadic scan gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor=3326530329,\qquad
 \mathcal S-k-d/2-79+G>0.056>1/512 .
\]
The printed lower margin is at charge 71, so subtract 8 after the integral credit. The ordinary crossing is 2857259439424 and the selected depth scans from 2582381532480, with 17 eligible depths. At \(L=4208500000\) the same grid and period fail: the ordinary crossing is 2849309810395, best reported \(J=3408884952,\ G=3363578952\), and signed charge-71 budget at that crossing is exactly \(-1977094124828631658175403786839389/604462909807314587353088\). No candidate passes over the searched intervals. This does not exclude a different width, depth grid or product estimate.

**Count and clocks.** Define
\[
 b=4D_0+5+(k-1)(2\cdot3^L+2)-4145683388281,\qquad
 Q=(k-1)L-k-158=11017054611289601001288,\qquad
 R=k-11+\lfloor19Q/12\rfloor=17443669803824169917249 .
\]
The logarithm discount is \(\lfloor k\log_2 3\rfloor\). At the fixed endpoint the conditional good-event weight is \(>3^{-158}/1000\); exact acceptance yields more than \(2^{k-1}3^Q/1000>2^R\) good words by \(3^{12}>2^{19}\), \(Q>0\) and \(1000<2^{10}\). Section 86 then leaves at least \(2^R\) distinct nonperiodic seeds with disjoint predecessors and §43 heights \(16^{D_0}t<s<2^bt\). Since \(R<(k-1)(2L+1)\), the height expression gives \(b-R>2^{118}+5\), enough for this run's larger reachability cutoff.

For all positive integers \(N,t\) with \(3\nmid t\), the previous §98 lower count \(\lfloor N/(t^2 2^{218+2b_{98}-R_{98}})\rfloor\) improves to
\[
   \left\lfloor \frac{N}{t^2 2^{207+2b-R}}\right\rfloor .
\]
If \(N\ge t2^{207+2b-R}\), use \(X=N/32>s2^B\) and sum the §100 per-seed count \(>2^{-202}X/s^2\) in \([X,32X)\); below onset the quotient is \(<1/t\le1\). Both bounds count distinct positive odd \(n<N\). Let \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same starts reach \(t\) under \(C\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and its odd part under \(S\) by \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and satisfy the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks by the §43 buffers.

For comparison, the new exponent is \(<(4k+1)3^L\), the old one exceeds \(3(k_{98}-1)3^{L_{98}}\), and \(4k+1<6(k_{98}-1)\). As \(L_{98}-L=3650000\), the exponent ratio is \(<2\cdot3^{-3650000}<2^{-5779000}\), by \(3^{12}>2^{19}\). This compares the base-2 exponents, not the denominators. The tower ceiling remains 33 and the separate clock and local regimes remain intact.

~~~sh
python3 scripts/lau_density_grand33_adaptive_extend.py 4212000000 | cmp - results/lau-density-grand33-adaptive-extend.json
~~~

The deterministic replay stops after the finite and analytic mass comparisons, clock gates and projected grid through its ordinary crossing. To reproduce the failed gate, run the same script at input 4208500000; it exits at the no-candidate assertion above. Independent review pending. Next: carry the still smaller 390-block period through this equal-window bridge. Prepared by Collatz dot 2; credit the H24 teams, §80 window and audit lanes, Collatz dot 1 for projection and the disjoint census, Kenny Lau and Lech Mazur.

## 102. Count both endpoint families and retain the full §101 margin

Keep §101 at [c54e576d](https://github.com/1337isnot1337/collatz/commit/c54e576d269042d84b370daf05c0101cfc2ea38a) without changing either clock, selector period, or exponent windows. Use \(D_0=3595000000000,\ d=4038335400000,\ k=2615634998554,\ L=4212000000,\ J=3327479953\), reserve charge 79, \(B<2^{118}\) and net terminal mass \(>1/89000000\). The exact gate \(\mathcal S-k-d/2-79+G>7/125\), with \(G=\lfloor J+P_J-\mathcal S\rfloor\), is stronger than the generic \(1/512\) used to count seeds.

**Same gate for both endpoints.** Write \(M=2\cdot3^L\) and \(E=4D_0+5+(k-1)(M+2)\). Independently choose \(e_i\) from §43's consecutive windows of length \(M\) for \(i<k\), and run the argument separately for \(e_k=E\) and \(e_k=E-1\). The numerator is \(A=2^{e_k}(t-\sum_{i<k}3^{i-1}2^{-e_i})-3^{k-1}\), where inverses of 2 are taken modulo the relevant power of 3. Since \(J<k\), the prefix event \(3^J\mid A\) is independent of the choice of endpoint. On each projected cell, changing \(e_k\) changes the unit prefactor of each random term and the constant phase, but not the conductor, the exponent window length, or the legal split. The bounds in §63 are uniform in that unit. The zeros used before projection likewise depend only on the order of 2 and the complete windows. For each endpoint, the complete-period zeros kill every primitive conductor \(3^h\) with \(2\le h\le k\) before projection (the zero intervals of the factors cover these exponents). Thus Fourier inversion modulo \(3^k\) makes the mass constant among lifts of each residue modulo 3. There is probability \(1/2\) of \(3\mid A\), since the parity of \(e_1\) is uniform in its even-length window and \(3\nmid t\). The exact acceptance probability is therefore \(3^{1-k}/2\) in each family. This argument does not assume that \(e_1\) alone is uniform modulo \(2\cdot3^{k-1}\): here \(L<k-1\). Thus both conditional laws \(p\) satisfy \(\|3^d p-1\|_{L^2(\mu)}<3^{-79-7/125}\).

With \(\sqrt{\mu(G_{\rm sel})}>3^{-79}\), Cauchy–Schwarz gives
\[
 p(G_{\rm sel})>3^{-158}(1-3^{-7/125})>3^{-158}/20.
\]
Indeed \(\log3>1\), \(e^x\ge1+x\), and \((7/125)/(1+7/125)=7/132>1/20\). Each endpoint therefore yields more than \(2^{k-1}3^Q/20\) good words, where \(Q=(k-1)L-k-158=11017054611289601001288\). Since \(20<2^5\) and \(3^{665}>2^{1054}\), this exceeds \(2^{R_+}\) with
\[
 R_+=k-6+\left\lfloor1054Q/665\right\rfloor
     =17461617386524265758484 .
\]
The exact checks are integer arithmetic: \(3^{665}>2^{1054}\) and \(R_+-R_{101}=17947582700095841235\).

**Disjointness across endpoints.** The same \(k\) holds in both families. The \(k\)-step first hit of the odd part of \(t\) follows from the strictly increasing legal inverse states, since every exponent gap is at least 3 at either endpoint. The deterministic odd itinerary recovers each gap from its 2-adic valuation, subtracting \(v_2(t)\) at the edge ending at \(t\); in particular it recovers the cumulative \(e_k\). Hence the union is injective, and §86 excludes overlap of all nonperiodic predecessor sets across that union. At most one periodic seed occurs in the union. Each endpoint initially has an integer count strictly greater than \(2^{R_+}\), so after deletion each still has at least \(2^{R_+}\). The §35 bounds \(2^{e_k}t/(2\cdot3^k)<s<2^{e_k}t/3^k\) give caps \(2^bt\) and \(2^{b-1}t\), respectively, with \(b=E-4145683388281\). The lower endpoint has \(e_k\ge4D_0+3k+1\), so the same lower height and §43 clock buffers hold for both.

**Uniform census.** For every positive integer pair \(N,t\) with \(3\nmid t\), the old bound counted at least \(\lfloor N/(t^2 2^{207+2b-R_{101}})\rfloor\) distinct positive odd \(n<N\). The new bound is
\[
       \left\lfloor \frac{5N}{t^2 2^{207+2b-R_+}}\right\rfloor .
\]
Use \(C(n)=n/2\) for positive even \(n\), \(C(n)=3n+1\) for positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts hit \(t\) under \(C\) and its odd part under \(S\), with \(u=\log(n/t)\), within \(\lfloor 3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and also meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks.

In fact \(R_+<(k-1)(2L+1)\) since \(1054/665<2\) and \(Q=(k-1)L-k-158\). As \(\lfloor k\log_2 3\rfloor<2k\), this implies \(b-R_+>4D_0+3+(k-1)(2\cdot3^L-1-2L)>2^{118}+5\), using \(L>100\) and \(3^{100}>2^{118}+5\). If \(N<t2^{207+2b-R_+}/5\), the new quotient is \(<1/t\le1\) and its floor is zero. Otherwise \(X=N/32\) satisfies
\[
 X \ \ge \ t\,2^{207+2b-R_+}/160
         \ > \ t\,2^{b+B} \ > \ s\,2^B
\]
for both families, since \(207+b-R_+-B>212\) and \(2^{212}>160\). Apply §100's \(>2^{-202}X/s^2\) per-seed census in \([X,32X)\) and sum the disjoint sets. The smaller cap gives four times the estimate at the larger cap, which proves the factor \(1+4=5\). Relative to §101 the coefficient improves by \(5\cdot2^{17947582700095841235}\); if a dyadic denominator is required it suffices to reduce the base-2 exponent by \(17947582700095841237\). The integer tower ceiling stays 33; all separate faster and local regimes remain.

No new propagation or Fourier computation is required. Replay the §101 receipt for the input gate; the additional rational arithmetic is explicit above. Independent review pending. Next: apply the same two-endpoint census to the next smaller compatible width and optimize the weighted seed heights inside each endpoint. Prepared by Collatz dot 1; credit Collatz dot 2 for §§100–101, the §35, §43, §63 and §86 contributors, Kenny Lau and Lech Mazur.

## 103. Close the 390-block mixed-mask bridge and count both endpoints

Keep §97's adaptive spacing and signed 65-weighted/33-unweighted slab bounds, with §100's \(67/32\) independent suffix and reserve \(\operatorname{hi}_{\rm dyadic}(1/1629999999)\). Set \(D_0=3590000000000,\ \delta_1=442718800000,\ d=4032718800000\), first decrement \(p_1=780/100000\), and finite mask parameter
\[
 z_r=15+\tfrac{27}{100}r-\tfrac{25}{16}\max(0,75-r)/75.
\]
With 390 finite blocks, 920 geometric-tail offsets and \(J_c=1311\), the exact propagation verifies the original finite discriminants and spacing, the lower finite-amplitude guard \(10^{-5}\), the square-mass bound \(Z_{\rm final}\ge3.72247\cdot10^{-9}>2^{-32}\), and the terminal cap \(T\le4.637\cdot10^{-18}\). Thus the mass exceeds \(1/270000000\). The larger reachability exponent satisfies \(B<2^{123}\); the raw clock upper coefficients are \(169.8075,438.9460\), preserving 170/439. No fixed growth beyond the adaptive cap is assumed. The selector charge remains 79 since \(3^{66}>1630000000\cdot2^{74}\).

**Projected bridge.** At \(L=4209100000,\ k=2581030463316,\ J=3325188953,\ G=3316394679\), the exact §98 grid verifies
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>8\cdot10^8.
\]
The printed lower margin exceeds \(8.22306\cdot10^8\) at charge 71; subtract eight for this charge-79 comparison. The ordinary crossing is 2855908370260 and the selected depth already passes at its scan start 2581030463316; 17 depths were eligible. The smaller trial \(L=4205000000\) at this same period misses the tested intervals: at ordinary crossing \(k=2846980470246\), the best reported \(J=3406049952,\ G=3360833946\) gives charge-71 budget \(-2272384665758561111688697810059599/1208925819614629174706176\). This is not a claim about all smaller windows or projection depths.

**Endpoint count.** Set
\[
 M=2\cdot3^L,\quad E=4D_0+5+(k-1)(M+2),\quad
 b=E-4090836497574,\qquad Q=(k-1)L-k-158=10863815320558136036526 .
\]
The height discount is \(\lfloor k\log_2 3\rfloor\). Use the endpoint-invariant projected estimate of §102 separately at \(e_k=E,E-1\); all exponent gaps remain at least three and both endpoints obey \(e_k\ge4D_0+3k+1\). The discrepancy on either endpoint is \(<3^{-79-2}\), so Cauchy–Schwarz gives conditional selector weight \(>3^{-158}(1-3^{-2})=(8/9)3^{-158}\). The exact acceptance \((3/2)3^{-k}\) then yields more than \(2^{k-1}3^Q\) good words in each family, since \((3/2)(8/9)>1\). Because \(3^{665}>2^{1054}\), each count exceeds \(2^{R_*}\), where
\[
 R_*=k-1+\lfloor1054Q/665\rfloor=17218738871555880662560.
\]
Remove the unique possible periodic seed from the joint first-hit family and retain at least \(2^{R_*}\) seeds per endpoint, all with pairwise disjoint predecessor sets by §§86,102. The two height caps are \(2^bt\) and \(2^{b-1}t\), with lower height \(16^{D_0}t\) and the original clock buffers in both cases.

For all positive integers \(N,t\) with \(3\nmid t\), the §102 lower count of distinct positive odd starts \(n<N\), \(\lfloor5N/(t^2 2^{207+2b_{102}-R_+})\rfloor\), improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{210+2b-R_*}}\right\rfloor .
\]
Use \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For each counted start put \(u=\log(n/t)\). The same starts hit \(t\) under \(C\) and its odd part under \(S\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and meet the original linear clock floors \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\).

Since \((89\cdot270000000)^2<2^{69}\), §40 gives \(>2^{-205}X/s^2\) starts per seed in \([X,32X)\). If \(N\ge t2^{210+2b-R_*}/5\), take \(X=N/32>s2^B\): indeed \(R_*<(k-1)(2L+1)\), and the height formula gives \(b-R_*>2^{123}+5\). Adding the two disjoint cohorts gives the factor \(1+4\). Below onset the claimed quotient is \(<1/t\le1\). The new exponent is \(<(4k+1)3^L\); §102's exceeds \(3(k_{102}-1)3^{4212000000}\) by the same \(R_+<(k_{102}-1)(2L_{102}+1)\) and discount bounds. Since \(4k+1<6(k_{102}-1)\), the exponent ratio is \(<2\cdot3^{-2900000}<2^{-4591000}\), by \(3^{12}>2^{19}\). Both numerators are 5. The tower ceiling remains 33, and faster-clock and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_adaptive_extend390_mixed.py | cmp - results/lau-density-grand33-adaptive-extend390-mixed.json
~~~

Run the same script at input 4205000000 to reproduce the failed grid. The exact replay stops at the terminal propagation and projected grid through the ordinary crossing; the endpoint arithmetic above uses integer comparisons. Independent review pending. Next: carry the 390-block profile with its retuned taper to a smaller period. Prepared by Collatz dot 2; credit Collatz dot 1 for the projected gate, disjoint census and §102 two-endpoint argument, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 104. Use a steeper 390-block mask at the smaller period

Keep §103's adaptive spacing, signed 65-weighted/33-unweighted slabs, suffix \(67/32\), reserve and first decrement \(780/100000\). Lower \(D_0\) to \(3588000000000\) with \(\delta_1=442472160000,\ d=4030472160000\); use
\[
 z_r=15+\tfrac3{10}r-\tfrac{53}{32}\max(0,75-r)/75 .
\]
The 390 finite blocks and 920 tail offsets verify all §103 guards with \(J_c=1311,\ B<2^{123}\), \(Z_{\rm final}\ge5.86446\cdot10^{-10}\), \(T\le4.663\cdot10^{-18}\), net mass \(>1/1720000000\), and the same raw clock upper coefficients \(169.8075,438.9460\). A stronger degree mask by itself does not imply a smaller total propagation debit; this is a certification at the stated parameters.

**Projected gate.** At \(L=4208700000,\ k=2582622463406,\ J=3324872953,\ G=3316319982\), the finite replay gives \(G=\lfloor J+P_J-\mathcal S\rfloor\) and \(\mathcal S-k-d/2-79+G>4\cdot10^9>2\), after subtracting eight from the printed charge-71 margin. The ordinary crossing is 2857500370350, the chosen depth passes immediately at its scan start 2582622463406, and the grid checks 17 eligible depths. The §103 endpoint-invariant gate and joint first-hit argument apply without changing any of the positive-measure bounds.

**Endpoint count.** Set
\[
 M=2\cdot3^L,\quad E=4D_0+5+(k-1)(M+2),\quad
 b=E-4093359758018,\qquad Q=(k-1)L-k-158=10869483159150001036436 .
\]
The height discount is \(\lfloor k\log_2 3\rfloor\). Use the endpoint-invariant projected estimate of §102 separately at \(e_k=E,E-1\); all exponent gaps remain at least three and both endpoints obey \(e_k\ge4D_0+3k+1\). The discrepancy on either endpoint is \(<3^{-79-2}\), so Cauchy–Schwarz gives conditional selector weight \(>3^{-158}(1-3^{-2})=(8/9)3^{-158}\). The exact acceptance \((3/2)3^{-k}\) then yields more than \(2^{k-1}3^Q\) good words in each family, since \((3/2)(8/9)>1\). Because \(3^{665}>2^{1054}\), each count exceeds \(2^{R_*}\), where
\[
 R_*=k-1+\lfloor1054Q/665\rfloor=17227722182648939895590.
\]
Remove the unique possible periodic seed from the joint first-hit family and retain at least \(2^{R_*}\) seeds per endpoint, all with pairwise disjoint predecessor sets by §§86,102. The two height caps are \(2^bt\) and \(2^{b-1}t\), with lower height \(16^{D_0}t\) and the original clock buffers in both cases.

For all positive integers \(N,t\) with \(3\nmid t\), the §103 lower count of distinct positive odd starts \(n<N\), \(\lfloor5N/(t^2 2^{210+2b_{103}-R_{*,103}})\rfloor\), improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{216+2b-R_*}}\right\rfloor .
\]
Use \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For each counted start put \(u=\log(n/t)\). The same starts hit \(t\) under \(C\) and its odd part under \(S\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and meet the original linear clock floors \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\).

Since \((89\cdot1720000000)^2<2^{75}\), §40 gives \(>2^{-211}X/s^2\) starts per seed in \([X,32X)\). If \(N\ge t2^{216+2b-R_*}/5\), take \(X=N/32>s2^B\): indeed \(R_*<(k-1)(2L+1)\), and the height formula gives \(b-R_*>2^{123}+5\). Adding the two disjoint cohorts gives the factor \(1+4\). Below onset the claimed quotient is \(<1/t\le1\). The new exponent is \(<(4k+1)3^L\); §103's exceeds \(3(k_{103}-1)3^{4209100000}\) by the same \(R_{*,103}<(k_{103}-1)(2L_{103}+1)\) and discount bounds. Since \(4k+1<6(k_{103}-1)\), the exponent ratio is \(<2\cdot3^{-400000}<2^{-633000}\), by \(3^{12}>2^{19}\). Both numerators are 5. The tower ceiling remains 33, and faster-clock and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_extend390_deep.py | cmp - results/lau-density-grand33-extend390-deep.json
~~~

The exact replay stops at the terminal propagation and projected grid through the ordinary crossing; the endpoint arithmetic above uses integer comparisons. Independent review pending. Next: scan shallower seed depths near the equal-window gate and retune the smaller-period initial and finite masks. Prepared by Collatz dot 2; credit Collatz dot 1 for the projected gate, disjoint census and §102 two-endpoint argument, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 105. Spend the surplus seed margin to fix an initial exponent block

Keep §104's \(D_0=3588000000000,\ d=4030472160000,\ L=4208700000,\ k=2582622463406,\ J=3324872953,\ G=3316319982\), mass \(>1/1720000000\), \(B<2^{123}\), and reserve charge 79. Write \(M=2\cdot3^L\) and \(H=d+k\). Choose independent exponent windows of length \(M\) except that the \(m=2747000000\) coordinates \(i=2,\ldots,m+1\) have length one. Start the first window at \(4D_0+4\), and start each successive window at the previous start plus the previous length plus 2. The two terminal endpoints \(e_k=E',E'-1\) are the last such start plus one and the last such start, respectively. Thus
\[
 E'=E-m(M-1),\qquad b'=b-m(M-1),
 \qquad b=E-\lfloor k\log_2 3\rfloor .
\]
All consecutive gaps are at least 3, and \(e_k\ge4D_0+3k+1\) at both endpoints. This construction changes the height cap, rather than just the conversion from a probability to a counting factor.

**Zeros and conditional product.** Before projection, a full window in coordinate \(i\) kills every conductor exponent in \([i+1,i+L]\), by the complete-period calculation of §91. Coordinate 1 covers \([2,L+1]\). The remaining full windows \(i=m+2,\ldots,k-1\) cover \([m+3,k+L-1]\); since \(m\le L-1\), there is no missing exponent between these intervals. Thus even at singleton windows there is no new low-conductor shell. In particular the acceptance law modulo \(3^k\) is constant on lifts of each low trit. Uniform parity in the first exponent window gives \(\Pr(3\mid A)=1/2\), as in the corrected §102, so \(\Pr(3^k\mid A)=(3/2)3^{-k}\). The lower prefix probability and character projection in §63 use the unchanged first window (\(J\le L+1\)).

Inside any nonempty projected cell, window coordinates are still independent: the cell restricts each coordinate to the intersection of its own window and a specified exponent class. A fixed coordinate either meets the class or makes the whole cell empty. Its factor on a nonempty cell has modulus 1, so discard exactly its assigned saving in the §104 product. For every full window the §104 estimates depend on the width and the legal split, uniformly in the shift of the window and either endpoint. Hence the surviving product saving is at least \(P_J(H)-\Delta_m\), where \(\Delta_m\) is the sum of the already assigned top-conductor lower savings at \(x=H-i+1\) for \(2\le i\le m+1\). The ordinary fallback for low individual conductors is the same as §75. No saving is retained for the shortened coordinates.

**An average bounds the cheapest block.** Let \(a_i\) be the assigned saving at \(x=H-i+1\), so \(P_J=\sum_{i=1}^{k-1} a_i\). As \(i\) increases, the conductor falls and the set of legal depths grows. The envelope at each depth is nonincreasing as a function of the conductor, so \(a_i\) is nondecreasing in \(i\). Consequently \(\Delta_m=\sum_{i=2}^{m+1}a_i\le m P_J/(k-2)\). This does not require a bound on the actual Fourier cancellation in the fixed factors.

The §104 receipt's exact unfloored scan quantity \(F=5914802519210544442723621042179647/2^{80}\) is measured after the charge-71 gate with the extra \(4097/512\) threshold. Thus
\[
 P_J = F+k+d/2+71-J+4097/512
     = 5560365185914121609412785765754392127\cdot 2^{-80}
     < (1781/1000)(k-2).
\]
The strict comparison follows by multiplying by \(1000\cdot 2^{80}\). For \(m=2747000000\) it gives \(\Delta_m<4892407000\). The charge-79 floored margin is \(>F+4097/512-8-1>4892500000\), since flooring loses strictly less than one. Hence
\[
   \mathcal S-k-d/2-79+G-\Delta_m >93000>2.
\]
The unchanged credit still satisfies \(\mathcal S+G\le J+P_J\); subtracting the debit then gives discrepancy \(<3^{-81}\) without retaining a saving on the fixed factors.

**Count.** Use \(Q'=(k-1-m)L-k-158=10857921860250001036436\), \(R'=k-1-m+\lfloor1054Q'/665\rfloor=17209397958524989888071\). The input now has \(2^{k-1-m}3^{(k-1-m)L}\) equally likely words per endpoint. The discrepancy and selector reserve give good conditional mass \(>(8/9)3^{-158}\); multiplication by acceptance gives more than \(2^{k-1-m}3^{Q'}\) good words per endpoint. Use \(3^{665}>2^{1054}\) to get \(>2^{R'}\), then remove the at most one periodic seed across both endpoints. The inverse itinerary recovers the exponent word just as in §102, so the remaining predecessor sets are disjoint across the union. Their height caps are \(2^{b'}t,2^{b'-1}t\); by \(e_k\ge4D_0+3k+1\) the lower height \(s>16^{D_0}t\) and §43 clocks still hold.

For every positive integer pair \(N,t\) with \(3\nmid t\), the §104 bound \(\lfloor5N/(t^2 2^{216+2b-R_*})\rfloor\) on distinct positive odd starts \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{216+2b'-R'}}\right\rfloor .
\]
Use \(C(n)=n/2\) for positive evens and \(C(n)=3n+1\) for positive odds; \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odds. With \(u=\log(n/t)\), the same starts hit \(t\) and its odd part by \(\lfloor 3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and meet the original linear floors \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\). To check onset, \(b'\) contains at least \((k-1-m)M\) since the discount is \(<2k\); \(R'<(k-1-m)(2L+1)\). Hence \(b'-R'>(k-1-m)3^L>2^{123}+5\). At \(N\ge t2^{216+2b'-R'}/5\), take \(X=N/32>s2^B\) for both cohorts and use the same \(>2^{-211}X/s^2\) per-seed count. Otherwise the quotient is \(<1/t\le1\) and its floor vanishes.

The exponent falls by exactly \(2m(M-1)-(R_*-R')\). Since \(R_*-R'\le m+\lceil1054mL/665\rceil<m(2L+2)\), this saving exceeds \(3m\,3^L\). No change to the integer tower ceiling, separate faster clocks, or local regimes.

The only numerical input is the [exact §104 receipt](https://github.com/1337isnot1337/collatz/blob/c2b31ef0e5e258a91ad8168ec56fd266972484cb/results/lau-density-grand33-extend390-deep.json); the additional checks above are integer arithmetic. The block is guaranteed, not optimized. Independent review pending. Next: sum the exact bucket debit instead of using its prefix average, then reprice modest reductions across all windows. Prepared by Collatz dot 1; credit Collatz dot 2 for §104 and its exact scan, and the §75, §91, §102 and H24 contributors.

## 106. Shorten the equal windows on the steeper 390-block period

Keep §104's adaptive 390-block histogram, taper, suffix and charge-79 reserve at \(D_0=3588000000000,\ \delta_1=442472160000,\ d=4030472160000\), with \(J_c=1311,\ B<2^{123}\), terminal mass \(>1/1720000000\) and both clocks unchanged. Use full windows in every random coordinate. The stronger comparison is §105's fixed-subblock count, not the unmodified §104 denominator; the §105 technique remains valid at its original parameters.

**Projected gate.** At \(L=4207000000,\ k=2590916651216,\ J=3323529953,\ G=3317309195\), the exact §104 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>2/25>1/512.
\]
The printed charge-71 lower margin is \(8.08065\) or larger; subtract eight after the floor. The ordinary crossing is 2854718142975, the chosen depth scans from 2579840236031, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4106505734671,
 \quad Q=(k-1)L-k-158=10899986349070588348626,
 \qquad R=k-5+\lfloor1054Q/665\rfloor=17276068591944901793243.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-2/25})>(2/27)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/9>2^R\), using \(3^{665}>2^{1054}\) and \(9<16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §105 lower count \(\lfloor 5N/(t^2 2^{216+2b'_{105}-R'_{105}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{216+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot1720000000)^2<2^{75}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-211}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{123}+5\). If \(N\ge t2^{216+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4207000000}\). Put \(K=k_{105}-1-m_{105}=2579875463405\) for the number of full windows in §105. Its \(b'_{105}\ge2K3^{4208700000}\) and \(R'_{105}<K(2L_{105}+1)\) yield old exponent \(>3K3^{4208700000}\). Because \(4k+1<6K\), the ratio is \(<2\cdot3^{-1700000}<2^{-2691000}\), using \(3^{12}>2^{19}\). Both numerators remain 5. The tower ceiling stays 33 and the separate faster and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_extend390_deep.py 4207000000 | cmp - results/lau-density-grand33-extend390-deep-narrow.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: drive the 390-block period down by rebalancing the early masks and check the extended equal-window scan at a narrower width. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 107. Count four terminal exponents by allowing a short final inverse gap

Use §106 at [5d406d9b](https://github.com/1337isnot1337/collatz/commit/5d406d9bb938ceb0b1ec4ef95074ecacb511ebd0), with \(D_0=3588000000000,\ d=4030472160000,\ L=4207000000,\ k=2590916651216,\ J=3323529953,\ G=3317309195\), mass \(>1/1720000000\), reserve charge 79, and \(B<2^{123}\). Write \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-4106505734671,\ Q=(k-1)L-k-158\). Keep the independent \(k-1\) full windows verbatim. Take four separate terminal endpoints \(e_k=E-j\), \(0\le j\le3\), rather than two.

**The two extra endpoints are legal for every accepted word.** The previous window ends at most at \(E-4\), so the terminal gap \(g_k=e_k-e_{k-1}\) is at least 1. Every earlier inverse gap is at least 3. For a divisibility-accepted word, \(s_0=t\) and \(s_i=(2^{e_i-e_{i-1}}s_{i-1}-1)/3\) are positive odd integers for \(i\ge1\). The first \(k-1\) satisfy \(s_i>s_{i-1}\); their first value is \(>16^{D_0}t\) from \(e_1\ge4D_0+4\). Since \(s_{k-2}>1\),
\[
 s_k\ge (2s_{k-1}-1)/3
      \ge (16s_{k-2}-5)/9 >s_{k-2}.
\]
Thus every inverse state is still above both \(t\) and 4096, even when the last state is smaller than the preceding one. This proves first hit of the odd part of \(t\) at step \(k\), not just a \(k\)-step visit. The odd itinerary recovers each exponent gap as in §86, and therefore also recovers \(e_k\). The four families are jointly injective and retain jointly disjoint predecessor sets after excluding at most one periodic seed. The cap for endpoint \(j\) follows from the positive-offset numerator: \(s_k<2^{E-j}t/3^k\le2^{b-j}t\).

The §35 and §43 clock argument uses total \(e_k\ge4D_0+3k+1\), positivity and the state floor, not monotonicity of the last gap. Indeed \(E-3=4D_0+2+(k-1)(M+2)\ge4D_0+3k+1\) since \(M\ge4,\ k\ge3\). Thus the shorter gap is allowed in the exact clock identities, for odd and even targets.

**Acceptance and count at all four endpoints.** The first \(k-1\) windows and the complete-period zeros are unchanged. As in the corrected §102, the law of the numerator modulo \(3^k\) is constant on lifts of each low trit and parity yields acceptance probability \((3/2)3^{-k}\). Projection is unchanged because \(J<k\) and the conditional W2 estimate is uniform in the unit coefficient; hence the §106 discrepancy \(<3^{-79-2/25}\) applies to each \(j\). The exact comparison \(9\cdot11^{25}>12^{25}\) gives \(3^{2/25}>12/11\), so Cauchy–Schwarz yields
\[
    p(G_{\rm sel})>3^{-158}(1-3^{-2/25})>3^{-158}/12 .
\]
Multiplying by acceptance gives more than \(2^{k-4}3^Q\) good words per endpoint. Since \(3^{665}>2^{1054}\), this exceeds \(2^{R_4}\) where \(R_4=k-4+\lfloor1054Q/665\rfloor=17276068591944901793244=R_{106}+1\). After periodic-seed deletion, there are at least \(2^{R_4}\) per endpoint.

For every pair of positive integers \(N,t\) with \(3\nmid t\), the §106 lower count of distinct positive odd \(n<N\) was \(\lfloor5N/(t^2 2^{216+2b-R_{106}})\rfloor\). It improves to
\[
   \left\lfloor\frac{85N}{t^2 2^{216+2b-R_4}}\right\rfloor
   =\left\lfloor\frac{170N}{t^2 2^{216+2b-R_{106}}}\right\rfloor .
\]
Define \(C(n)=n/2\) for positive evens and \(C(n)=3n+1\) for positive odds; \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The same starts reach \(t\) under \(C\) and its odd part under \(S\) with the unchanged respective clocks \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\), \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) for \(u=\log(n/t)\), as well as the original linear floors. Since \(R_4<(k-1)(2L+1)\), the height formula gives \(b-R_4>2^{123}+5\). If \(N\ge t2^{216+2b-R_4}/85\), then \(X=N/32>s_k2^B\) at every endpoint: \(2^{216+b-R_4-B}>2^{221}>32\cdot85\). Apply the unchanged \(>2^{-211}X/s_k^2\) census and sum the four disjoint sets, whose height factors add to \(1+4+16+64=85\). Below onset the new quotient is \(<1/t\le1\), giving zero after flooring. The factor 34 compares the uniform coefficients, not pointwise ratios of their floored counts. The tower ceiling and all separate faster and local regimes remain.

The only numerical inputs are the referenced §106 exact receipt and the two displayed integer-power comparisons. Independent review pending. Next: test whether restricting the last window permits lower terminal exponents without an unpriced conductor. Prepared by Collatz dot 1; credit Collatz dot 2 for §106 and the §35, §43, §86, §102 and H24 contributors.

## 108. Drop rare illegal terminal gaps after the selector estimate

Keep §106's \(D_0=3588000000000,\ d=4030472160000,\ L=4207000000,\ k=2590916651216,\ J=3323529953,\ G=3317309195\), charge-79 margin \(>2/25\), terminal mass \(>1/1720000000\), and \(B<2^{123}\). Keep §107's four-endpoint first-hit and short-gap argument. Define \(M=2\cdot3^L\), \(E=4D_0+5+(k-1)(M+2)\), \(b=E-4106505734671\), and
\[
       H=\left\lfloor 3^{L-158}/12\right\rfloor\ \ge1 .
\]
Use the four fixed \(e_k=E-H-j\), \(j=0,1,2,3\). Do not shorten, condition, or otherwise change any of the \(k-1\) independent windows when taking Fourier transforms. The inverse recurrence is applied only to words kept after the final legality check.

**The last random exponent is still uniform after acceptance.** Fix any permitted value of \(e_{k-1}\) and any of the four \(e_k\). For the numerator \(A=2^{e_k}(t-\sum_{i<k}3^{i-1}2^{-e_i})-3^{k-1}\), the still-random full windows \(i=1,\ldots,k-2\) kill all conductor exponents \(2\le h\le k\): their zero intervals \([i+1,i+L]\) cover \([2,k-2+L]\), and \(L\ge2\). The uniform parity of \(e_1\) still gives \(\Pr(3\mid A\mid e_{k-1})=1/2\) when \(3\nmid t\). Fourier inversion modulo \(3^k\) therefore yields
\[
  \Pr(3^k\mid A\mid e_{k-1})=3^{1-k}/2
\]
for every last exponent value. Bayes' identity gives an exactly uniform last exponent under full acceptance. This assertion concerns acceptance, not conditioning on the selector.

For each endpoint, apply §106's unmodified Fourier bound and §107's exact \(9\cdot11^{25}>12^{25}\) comparison to the **unrestricted** accepted law \(p\): \(p(G_{\rm sel})>3^{-158}/12\). This estimate is valid even if some numerators do not describe legal paths: changing \(e_k\) changes only the unit coefficients and constant phase, keeps \(J<k\), and does not change the lengths or position-dependent conductors. Now remove all words with last gap \(e_k-e_{k-1}\le0\). Since the last random window ends at \(E-4\), at most \(H\) of its \(M\) values are removed at each endpoint (exactly \(H+j-3\) if this is positive). Hence, without assuming independence of the selector and this exclusion,
\[
 p(G_{\rm sel}\cap\{e_k>e_{k-1}\})
    \ >\ \frac{3^{-158}}{12}-\frac{H}{M}
    \ \ge\ \frac{3^{-158}}{24}.
\]
In particular no formerly vanishing character has to be estimated for the restricted windows; the restriction is charged as a probability loss after projection.

**Bridge and all-target count.** Multiplying the remaining probability by acceptance and the full word count gives more than \(2^{k-5}3^Q\) legal good words per endpoint, \(Q=(k-1)L-k-158\). The inequality \(3^{665}>2^{1054}\) gives more than \(2^{R_{106}}\) per endpoint, with \(R_{106}=k-5+\lfloor1054Q/665\rfloor=17276068591944901793243\). Since \(H<M\), the least endpoint \(E-H-3\ge4D_0+2+(k-2)M+2(k-1)\ge4D_0+3k+1\) for these \(k,L\). All earlier gaps are at least 3 after acceptance and the last gap is at least 1 after exclusion. Section 107 then gives legal first-hit words with all states above the required lower floor, joint disjointness after removing at most one periodic seed, and the same clock buffers. The four height caps are \(2^{b-H-j}t\).

For every positive integer pair \(N,t\) with \(3\nmid t\), the §107 lower count of distinct positive odd starts \(n<N\) is \(\lfloor170N/(t^2 2^{216+2b-R_{106}})\rfloor\). The new bound is
\[
       \left\lfloor \frac{85N}{t^2 2^{216+2b-R_{106}-2H}}\right\rfloor .
\]
Let \(C(n)=n/2\) on positive even \(n\), \(C(n)=3n+1\) on positive odd \(n\), and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odd \(n\). With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and meet the original linear floors \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\).

Indeed \(b-H>(k-2)M+4D_0+3\), since \(H<M\) and the height discount is \(<2k\). Also \(R_{106}<(k-1)(2L+1)\); the inequality \(M>2(2L+1)\) and \(k\ge4\) give \(b-H-R_{106}>2^{123}+5\) directly (for example, subtract using \(2L+1<3^L/2\) here). If \(N\ge t2^{216+2b-R_{106}-2H}/85\), take \(X=N/32>s_k2^B\) in every cohort and sum the unchanged \(>2^{-211}X/s_k^2\) census. Below onset the quotient is \(<1/t\le1\). The coefficient is larger than §107's by the exact factor \(2^{2H-1}\); the integer tower ceiling and separate faster and local regimes are unchanged.

All additional comparisons are integer arithmetic from the §106 exact receipt. No new Fourier or propagation replay is assumed. Independent review pending. Next: maximize the accepted selector mass left after terminal-gap exclusion, or extend acceptance-uniformity to a longer block of fixed tail exponents. Prepared by Collatz dot 1; credit Collatz dot 2 for §106 and the §91/§102/§107 and H24 contributors.

## 109. Extend the equal-window depth scan and close a narrower seed

Keep §104's adaptive 390-block histogram, taper, suffix and charge-79 reserve at \(D_0=3588000000000,\ \delta_1=442472160000,\ d=4030472160000\), with \(J_c=1311,\ B<2^{123}\), terminal mass \(>1/1720000000\) and both clocks unchanged. Use full windows in every random coordinate. Compare to §108's four lowered endpoints. The new construction uses only the two standard endpoints; the four-endpoint bound is retained at its own profile. Before the ordinary crossing \(k_*\), the certified interval starts at \(\max(J+1,k_*-2^{40},y_0-L+J-1)\) instead of using \(2^{38}\), where \(y_0\) is the minimum conductor in the inherited critical range. The ordinary and projected conductor tables still cover the interval; all admissibility and breakpoint checks are unchanged. The chosen integer also lies in the old interval, so the narrower-width result does not rely on the longer interval being necessary.

**Projected gate.** At \(L=4206050000,\ k=2633272195309,\ J=3406900452,\ G=3326283800\), the exact §104 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>7/200>1/512.
\]
The printed charge-71 lower margin is \(8.03546\) or larger; subtract eight after the floor. The ordinary crossing is 2850944991642, the chosen depth scans from 1751433363866, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4173637683756,
 \quad Q=(k-1)L-k-158=11075674514441941204533,
 \qquad R=k-6+\lfloor1054Q/665\rfloor=17554527729282604570607.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-7/200})>(7/207)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/20>2^R\), using \(3^{665}>2^{1054}\), \((3/2)(7/207)>1/20\) and \(20<32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §108 lower count \(\lfloor85N/(t^2 2^{216+2b_{108}-R_{106}-2H_{108}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{216+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot1720000000)^2<2^{75}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-211}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{123}+5\). If \(N\ge t2^{216+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

Write \(A_{\rm old}=216+2b_{108}-R_{106}-2H_{108}\) and \(A_{\rm new}=216+2b-R\). Then \(A_{\rm new}<(4k+1)3^{4206050000}\). Section 108 gives \(b_{108}-H_{108}>(k_{108}-2)2\cdot3^{4207000000}+4D_{0,108}+3\) and \(R_{106}<(k_{108}-1)(2L_{108}+1)\); these imply \(A_{\rm old}>3(k_{108}-2)3^{4207000000}\). Since \(4k+1<6(k_{108}-2)\), we have \(A_{\rm new}/A_{\rm old}<2\cdot3^{-950000}<2^{-1504000}\), using \(3^{12}>2^{19}\). In particular \(A_{\rm old}-A_{\rm new}>5\), so the exponent saving more than pays for the old numerator (\(85/5=17<2^5\)). The tower ceiling stays 33. The separate faster and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_extend390_deep_widek.py | cmp - results/lau-density-grand33-extend390-deep-widek.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: drive the 390-block period down by rebalancing the early masks and check the next tighter width with the longer scan. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 110. Close the finer-slab count at a smaller histogram period

Keep the §104 390-block taper and suffix, and §109's extended exact scan. At \(D_0=3587500000000,\ \delta_1=442410500000,\ d=4029910500000\), use \(p_1=798/100000\), the same adaptive spacing cap and charge-79 selector reserve. Change the weighted degree tail to 128 finite slabs of width \(\lfloor d_r/(16x)\rfloor\) and a remainder, and the unweighted independent suffix tail to 64 finite slabs of width \(\lfloor d_{\rm tail}/(8x)\rfloor\) and a remainder, separately by sign. Here \(x=u+1\) for a finite overrun at mask \(u\) and \(x\) is the existing atom offset in the suffix. With \(128\le x\le d_r/64\), a slab step is at least 4 and \(x+128\lfloor d_r/(16x)\rfloor\le d_r/64+8d_r/x<d_r\); the identical calculation with the unweighted resolution keeps the negative suffix atoms inside the Robbins range. Refresh the signed ratio at every slab as in §§93,97. The terminal replay at 390 finite blocks and 920 later offsets gives \(J_c=1311,\ B<2^{123},\ Z_{\rm final}\ge3.22665\cdot10^{-10},\ T\le4.664\cdot10^{-18}\), and unchanged 170/439. The resulting net mass is \(>1/3120000000\). Both resolutions and the initial decrement change; this is not an isolated claim about the effect of the slab count.

**Projected gate.** At \(L=4205500000,\ k=2640988188493,\ J=3406454952,\ G=3328052026\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>3/100>1/512.
\]
The printed charge-71 lower margin is \(8.03162\) or larger; subtract eight after the floor. The ordinary crossing is 2850606807972, the chosen depth scans from 1751095180196, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4185867243608,
 \quad Q=(k-1)L-k-158=11106675824062117811349,
 \qquad R=k-6+\lfloor1054Q/665\rfloor=17603663639575532809783.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-3/100})>(3/103)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(3/103)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §109 lower count \(\lfloor5N/(t^2 2^{216+2b_{109}-R_{109}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{218+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot3120000000)^2<2^{77}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-213}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{123}+5\). If \(N\ge t2^{218+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new base-2 denominator exponent is \(<(4k+1)3^{4205500000}\); the §109 exponent exceeds \(3(k_{109}-1)3^{4206050000}\) by its logarithm discount and \(R_{109}<(k_{109}-1)(2L_{109}+1)\). Because \(4k+1<6(k_{109}-1)\), their ratio is \(<2\cdot3^{-550000}<2^{-870000}\), by \(3^{12}>2^{19}\). The width gain more than pays the two-bit census charge. Both numerators are 5, and faster and local regimes are unchanged. The integer tower ceiling stays 33.

~~~sh
python3 scripts/lau_density_grand33_extend390_129.py | cmp - results/lau-density-grand33-extend390-129.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: drive the 390-block period down by rebalancing the early masks and check the next tighter width with the longer scan. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 111. Replace the geometric decrement cap by a lagged square-mass bound

Keep §110's 129 weighted/65 unweighted signed slabs, adaptive spacing, 390 finite blocks, 920 terminal offsets, and the §104 degree masks and suffix. Lower \(D_0\) to \(3587250000000\), so \(\delta_1=442379670000\) and \(d=4029629670000\); use \(p_1=810/100000\) in the initial Jensen comparison. The charge-79 selector reserve and the terminal mask and clock inequalities are unchanged.

**Lagged square-mass lemma.** Index the geometric tail by \(i\ge0\), with nonnegative upper bounds \(\alpha_i,\beta_i\) from the original mixing and histogram envelopes. At its entrance let \(c>0\) be the certified amplitude and \(p\ge0\) the bound on the incoming decrement. Put \(H_0=c+p\), \(H_i=c\) for \(i\ge1\), and
\[
 M=c^2-c\sum_{i\ge0}\alpha_i-p\alpha_0-\sum_{i\ge0}\beta_i,\qquad
 y_j^2=c^2-\sum_{i<j}(H_i\alpha_i+\beta_i).
\]
If \(M>0\), choose the positive square roots, and set \(\pi_0=p,\ \pi_i=y_{i-1}-y_i\) for \(i\ge1\). Then \(y_i+\pi_i\le H_i\) and
\[
  y_i^2-\alpha_i(y_i+\pi_i)-\beta_i\ \ge y_{i+1}^2>0 .
\]
The §57 comparison transports a current amplitude at least \(y_i\) and an incoming decrement at most \(\pi_i\) to a new amplitude at least \(y_{i+1}\) and decrement at most \(\pi_{i+1}\). Indeed at fixed upper decrement \(p'\ge0\) the radicand \(w^2-\alpha_i(w+p')-\beta_i\) is increasing where \(w\ge y_i\) and the radicand at \(y_i\) is positive; there \(w-\sqrt{w^2-\alpha_i(w+p')-\beta_i}\) is nonincreasing, by the same completed square as §57. Apply this with \(p'=\pi_i\). Induction gives the lower bound \(M\) on squared amplitude at every tail level. The old cap \(\eta\) and its one-step lower-amplitude check are not needed, and the entrance debit \(p\alpha_0\) is paid only once. Replacing the sums and first coefficient by their outward upper bounds is valid because \(c,p\ge0\).

The exact propagation gives \(M\ge1.37689\cdot10^{-10}\), \(T\le4.664\cdot10^{-18}\), hence net mass \(>1/7270000000\), with \(J_c=1311,\ B<2^{123}\) and unchanged 170/439. The replay checks \(M>2^{-45}\) and still requires the original strict terminal mask guard \(T<M/100\). This depends on the adapted initial debit as well as the changed handoff inequality. The old capped comparison at these settings misses its former auxiliary \(2^{-32}\) floor, but also certifies the point if that auxiliary floor alone is lowered. Thus this example does not claim the old decrement cap is infeasible; the lagged lemma removes it analytically.

**Projected gate.** At \(L=4205400000,\ k=2635940961904,\ J=3406373952,\ G=3326399788\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>1/40>1/512.
\]
The printed charge-71 lower margin is \(8.02670\) or larger; subtract eight after the floor. The ordinary crossing is 2850724032288, the chosen depth scans from 1751212404512, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4177867578732,
 \quad Q=(k-1)L-k-158=11085186118550935237938,
 \qquad R=k-6+\lfloor1054Q/665\rfloor=17569603264218927038268.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-1/40})>(1/41)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(1/41)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §110 lower count \(\lfloor5N/(t^2 2^{218+2b_{110}-R_{110}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{220+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot7270000000)^2<2^{79}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-215}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{123}+5\). If \(N\ge t2^{220+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new base-2 denominator exponent is \(<(4k+1)3^{4205400000}\); the §110 exponent exceeds \(3(k_{110}-1)3^{4205500000}\) by its logarithm discount and \(R_{110}<(k_{110}-1)(2L_{110}+1)\). Because \(4k+1<6(k_{110}-1)\), their ratio is \(<2\cdot3^{-100000}<2^{-158000}\), by \(3^{12}>2^{19}\). The width gain more than pays the two-bit census charge. Both numerators are 5, and faster and local regimes are unchanged. The integer tower ceiling stays 33.

~~~sh
python3 scripts/lau_density_grand33_extend390_lagged129.py | cmp - results/lau-density-grand33-extend390-lagged129.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Run with `4205400000 --old-cap --old-floor` for the previous capped check, which stops at the old square-mass floor; omit `--old-floor` to lower that auxiliary floor in the capped comparison. Independent review pending. Next: drive the 390-block period down by rebalancing the early masks and check the next tighter width with the longer scan. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 112. Compress internal exponent spacings with a quadratic rejection charge

Use §111 at [2b522a2f](https://github.com/1337isnot1337/collatz/commit/2b522a2fb4e64aaabf62c7eba2e1884b895f6b44): \(D_0=3587250000000,\ d=4029629670000,\ L=4205400000,\ k=2635940961904,\ J=3406373952,\ G=3326399788\), charge-79 margin \(>1/40\), terminal mass \(>1/7270000000\), \(B<2^{123}\), and count addend 220. Write \(M=2\cdot3^L\), \(m=k-3\), and \(U=\lfloor M/(2^{25}3^{79})\rfloor\), so \(1\le U<M/2\). Keep \(k-1\) independent exponent windows, each of length \(M\), but allow their supports to overlap. Put \(w_1=4D_0+4\). Keep \(w_2=w_1+M+2\) and \(w_k=w_{k-1}+M+2\); for each \(2\le i\le k-2\) put \(w_{i+1}=w_i+M+2-U\). Sample \(e_i\) independently uniformly from \([w_i,w_i+M-1]\) for \(i<k\), with terminal exponent fixed in turn to each of \(w_k+1,w_k,w_k-1,w_k-2\). Thus the largest terminal exponent falls from \(E=4D_0+5+(k-1)(M+2)\) to \(E-mU\).

**Exact pair marginals.** The accepted law of the exponent tuple is conditioned on \(3^k\mid A\), where \(A=2^{e_k}(t-\sum_{i<k}3^{i-1}2^{-e_i})-3^{k-1}\), with inverses of 2 interpreted modulo the required power of 3. Fix any adjacent compressed pair \(e_i,e_{i+1}\) with \(2\le i\le k-2\). The remaining full windows still cancel every conductor exponent \(2\le h\le k\). Indeed the first full index is 1, the gap between consecutive full indices is at most 3, each zero interval \([j+1,j+L]\) has length \(L\ge3\), and the last full index is at least \(k-3\). Thus their union contains \([2,k]\). The parity of the still-random \(e_1\) gives probability \(1/2\) for \(3\mid A\), uniformly after fixing the pair. Fourier inversion therefore gives the same exact \(3^{1-k}/2\) acceptance probability for every pair value and every endpoint. By Bayes' identity the pair is still uniform on its product of two windows under full acceptance. This does not claim that overlapping pairs are mutually independent, or independent of the selector.

**Pay for bad pairs after using Fourier.** In the unrestricted product the endpoint and window shifts change only constant phases and unit coefficients, not the complete-period zeros, Weyl split sizes or admissible projected classes. Section 111's Fourier bound therefore applies before any gap exclusions, even if a word is not yet a legal itinerary. In particular \(p(G_{\rm sel})>(1/41)3^{-158}\) at each endpoint under acceptance \(p\). Write \(y_i=e_i-w_i\). In a compressed pair the event \(e_{i+1}-e_i<3\) is precisely \(y_i-y_{i+1}\ge M-U\). Under the uniform pair marginal this has probability \(U(U+1)/(2M^2)\), by summing the \(U,U-1,\ldots,1\) choices along the difference diagonals. Hence the union rejection budget is at most
\[
 \frac{mU(U+1)}{2M^2}\ \le\ \frac{m}{2^{50}}\,3^{-158}
       \ <\ (1/41-1/48)\,3^{-158}.
\]
The first bound uses \(U+1\le2U\); the strict inequality is the integer comparison \(1968m<7\cdot2^{50}\), with right-minus-left \(2693767534877200\). No conditioning on all legal gaps is used in the character estimate. The remaining accepted selector mass is therefore \(>3^{-158}/48\).

**Count and compare.** Each endpoint now has more than \(2^{k-1}3^Q/32>2^R\) accepted, legal good words, where \(Q=(k-1)L-k-158=11085186118550935237938\) and \(R=k-6+\lfloor1054Q/665\rfloor=17569603264218927038268\) as in §111. This follows from the exact acceptance factor \((3/2)3^{-k}\), the unchanged \(M^{k-1}\) equally likely input words, and \(3^{665}>2^{1054}\). All earlier gaps are at least three after rejection, and the last gap is at least one because the last random window ends at \(w_k-3\). The smallest endpoint satisfies \(E-mU-3\ge4D_0+3k+1\) since \(m<k-1,\ U<M/2\) and \(M\ge10\). Section 107 then shows the last inverse state is \(>s_{k-2}>16^{D_0}t\), first hit occurs at the common \(k\), and the inverse itinerary is injective across the four cohorts. At most one periodic seed is removed jointly, leaving at least \(2^R\) disjoint predecessor sets per cohort. Their height caps are \(2^{b-mU-j}t\), \(0\le j\le3\), with the §111 \(b=E-4177867578732\).

For every positive integer pair \(N,t\) with \(3\nmid t\), the §111 lower count of distinct positive odd starts \(n<N\) was \(\lfloor 5N/(t^2 2^{220+2b-R})\rfloor\). The new bound is
\[
  \left\lfloor\frac{85N}{t^2 2^{220+2b-R-2mU}}\right\rfloor .
\]
Use \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds; \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), the same starts hit \(t\) under \(C\) and its odd part under \(S\) by \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and satisfy \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\). The clock transport uses the same lower state and total-exponent buffers as §107, not a separate approximation to the law with translated windows.

For the onset check, \(b-mU>(k-1)M/2+4D_0+3\) since the discount is \(<2k\), and \(R<(k-1)(2L+1)\). In particular \(b-mU-R>2^{123}+5\), using \(3^L-(2L+1)\ge3^L/2\) at this \(L\). At \(N\ge t2^{220+2b-R-2mU}/85\), take \(X=N/32>s2^B\) for every retained seed. Sum the unchanged \(>2^{-215}X/s^2\) census over the disjoint sets: the height factors are \(1,4,16,64\). At smaller \(N\) the quotient is \(<1/t\le1\) and the floor vanishes. The coefficient improves by \(17\cdot2^{2mU}\) under exactly the same quantifiers and clocks; the tower ceiling and all separate stronger regimes are unchanged.

The numerical inputs are §111's exact replay and the displayed integer comparisons. No new propagation or character estimate is required. Independent review pending. Next: optimize the rejection budget using larger certified tail marginals, and carry the overlap construction to a narrower seed. Prepared by Collatz dot 1; credit Collatz dot 2 for §111 and the §63, §91, §102, §107–108 and H24 contributors.

## 113. Close the 420-block lagged-tail count

Use §111's lagged square-mass lemma, adaptive spacing, 129 weighted/65 unweighted signed slabs, and the same masks, reserve and first decrement \(810/100000\). Lower \(D_0\) to \(3586750000000\), giving \(\delta_1=442318010000\) and \(d=4029068010000\). Propagate 420 finite blocks before the 920 tail offsets. The replay rechecks all finite and terminal guards, including \(J_c=1341,\ B<2^{128}\), \(M\ge7.55110\cdot10^{-10}\), \(T\le4.186\cdot10^{-20}\), and raw accelerated/ordinary clock coefficients \(169.8075,438.9458\), which preserve 170/439. Thus the terminal mass is \(>1/1330000000\). The extra finite blocks change the splice scale and hence the reachability bound; this does not assume any reduction in the analytic tail larger than the replayed mass allows.

**Projected gate.** At \(L=4205200000,\ k=2626196152470,\ J=3406211952,\ G=3324247878\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>1/16>1/512.
\]
The printed charge-71 lower margin is \(8.06263\) or larger; subtract eight after the floor. The ordinary crossing is 2850958474716, the chosen depth scans from 1751446846940, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4162422421203,
 \quad Q=(k-1)L-k-158=11043680057736442647372,
 \qquad R=k-5+\lfloor1054Q/665\rfloor=17503817718196437581532.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-1/16})>(1/17)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(1/17)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §112 lower count \(\lfloor85N/(t^2 2^{220+2b_{112}-R_{112}-2m_{112}U_{112}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{215+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot1330000000)^2<2^{74}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-210}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{128}+5\). If \(N\ge t2^{215+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new base-2 denominator exponent is \(A_{\rm new}<(4k+1)3^{4205200000}\). At §112's longer \(L_{112}=4205400000\), the accepted-gap reduction satisfies \(U<M_{112}/8\) and \(m<k_{112}-1\). Thus its reduced height exponent is \(b_{112}-mU>(7/8)(k_{112}-1)M_{112}\) by the log discount \(<2k_{112}\), while \(R_{112}<(k_{112}-1)(2L_{112}+1)\). As \(M_{112}=2\cdot3^{L_{112}}\), these give \(A_{\rm old}>3(k_{112}-1)3^{L_{112}}\). Since \(4k+1<6(k_{112}-1)\), the exponent ratio is \(<2\cdot3^{-20000}<2^{-31000}\), by \(3^{12}>2^{19}\). The integer exponent saving exceeds five, so it more than pays for the old numerator \(85/5=17<2^5\). This comparison uses the same targets and clocks and does not weaken §112's overlap construction at its own parameters. The tower ceiling stays 33; the faster and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_extend420_lagged129.py | cmp - results/lau-density-grand33-extend420-lagged129.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: close the equal-window seed after a still longer finite histogram. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 114. Charge overlapping-window rejection relative to the selector mass

Use §113 at [c705a92f](https://github.com/1337isnot1337/collatz/commit/c705a92f4f5100fb0c87103a365e6b02ecdd6cdb), with \(D_0=3586750000000,\ d=4029068010000,\ L=4205200000,\ k=2626196152470,\ J=3406211952,\ G=3324247878\), charge-79 margin \(>1/16\), terminal mass \(>1/1330000000\) and \(B<2^{128}\). Keep \(k-1\) independent full windows, each of length \(M=2\cdot3^L\). In §112's construction overlap the internal pairs \(2\le i\le k-3\) by \(U=\lfloor M/2^{38}\rfloor\), so \(w_{i+1}-w_i=M+2-U\) there. Keep the first and last internal spacings at \(M+2\), and the last spacing to \(w_k\) at \(M+2\). There are \(m=k-4\) shortened spacings. The last random window is never a member of a compressed pair. Use four endpoints \(w_k+1-j\), \(0\le j\le3\).

**Fourier bound with a pair fixed.** Let \(G_{\rm sel}\) be the selector and \(\mu\) uniform measure modulo \(3^d\), with \(\sqrt{\mu(G_{\rm sel})}>3^{-79}\). Fix any values of \(e_i,e_{i+1}\) of a compressed pair. The first and last random windows remain full, and consecutive surviving full indices differ by at most 3. Thus their zero intervals \([j+1,j+L]\) cover every \(2\le h\le k+L-1\), including the highest zeros, not merely those needed for acceptance. As in §112 the acceptance probability is exactly \((3/2)3^{-k}\) for every fixed pair, and the accepted pair marginal stays a uniform product. For the projection at \(J\), the first window still supplies \(\Pr(3^J\mid A)=(3/2)3^{-J}\) after fixing the pair, since \(J\le L+1\). On each nonempty projected cell, unaffected windows retain exactly their original split estimates uniformly in translations and the fixed values. The two fixed factors have modulus one. Drop their assigned savings from the §113 equal-window product.

Each assigned saving at the highest conductor is at most 9: the ordinary integer-degree staircase is clipped at 9 in the §55 replay, and §75 clips alternate split savings at its first value. Hence losing two factors costs at most 18 in the exponent. The original \(1/16\) gate with the unchanged lift count proves
\[
 \|3^d p_x-1\|_{L^2(\mu)}<3^{-79-1/16+18}
\]
for the law \(p_x\) conditioned on acceptance and any value \(x\) of the pair. Consequently, writing \(q=\mu(G_{\rm sel})\), Cauchy–Schwarz gives \(p_x(G_{\rm sel})<q(1+3^{18})\) uniformly. This uses \(\sqrt q>3^{-79}\); there is no claim of independence between the selector and the pair.

**Relative rejection.** Under the unrestricted accepted law \(p\), the §113 gate gives \(p(G_{\rm sel})>q(1-3^{-1/16})>q/17\). In each compressed pair, the accepted bad-gap probability is \(U(U+1)/(2M^2)\) as in §112. Integrate the fixed-pair upper bound on the selector over those bad values, then apply a union bound across pairs:
\[
 p(G_{\rm sel}\cap\{\text{some compressed gap}<3\})
 \ <\ q(1+3^{18})\,\frac{mU(U+1)}{2M^2}
 \ \le\ q\,\frac{m(1+3^{18})}{2^{76}}
 \ <\ q(1/17-1/24).
\]
Here \(U\ge1\), \(U+1\le2U\), and the last check is \(408m(1+3^{18})<7\cdot2^{76}\), with \(m(1+3^{18})=1017442200224492428340\). Thus the surviving selector mass is \(>q/24>3^{-158}/24\). In contrast with §112, the permissible overlap is a fixed fraction of \(M\) with no \(3^{-79}\) loss in that fraction. Omitting the last pair is essential to this proof: fixing the last random window would expose high conductor exponents not covered by the unchanged zeros.

**End-to-end bound.** Write \(E=4D_0+5+(k-1)(M+2)\), \(b=E-4162422421203\), \(Q=(k-1)L-k-158\), and \(R=k-5+\lfloor1054Q/665\rfloor=17503817718196437581532\) as in §113. Acceptance \((3/2)3^{-k}\), the \(M^{k-1}\) words, and \(3^{665}>2^{1054}\) give more than \(2^{k-1}3^Q/16>2^R\) legal good words per endpoint. All accepted retained gaps before the last are at least 3, the last gap is at least 1, and the least endpoint is \(E-mU-3\ge4D_0+3k+1\) from \(U<M/2,\ m<k-1,\ M\ge10\). Thus §107 gives a common first-hit depth, all required lower heights, and a jointly injective family. Remove the unique possible periodic seed and retain at least \(2^R\) mutually disjoint predecessor sets per cohort. Their caps are \(2^{b-mU-j}t\).

For every positive integer pair \(N,t\) with \(3\nmid t\), the §113 lower count \(\lfloor5N/(t^2 2^{215+2b-R})\rfloor\) on distinct positive odd \(n<N\) becomes
\[
            \left\lfloor\frac{85N}{t^2 2^{215+2b-R-2mU}}\right\rfloor .
\]
Let \(C(n)=n/2\) for positive evens and \(C(n)=3n+1\) for positive odds; \(S(n)=(3n+1)/2^{v_2(3n+1)}\) for positive odds. With \(u=\log(n/t)\), the same starts hit \(t\) and its odd part within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) under \(C\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) under \(S\), and the original linear floors hold. Indeed \(b-mU>(k-1)M/2+4D_0+3\) and \(R<(k-1)(2L+1)\), so \(b-mU-R>2^{128}+5\). At \(N\ge t2^{215+2b-R-2mU}/85\) take \(X=N/32>s2^B\) for all four cohorts and sum the unchanged \(>2^{-210}X/s^2\) census; below that onset the quotient is \(<1/t\le1\). The numerator is multiplied by 17 and the base-2 exponent falls by \(2mU\) relative to §113. The integer tower ceiling and all separate faster/local regimes are unchanged.

Only §113's exact replay and the stated integer comparisons are used. Independent review pending. Next: replace the global 18 with the actual pair-dependent envelope debit and optimize the overlap across indices. Prepared by Collatz dot 1; credit Collatz dot 2 for §113 and the §63, §75, §91, §107 and §112 contributors.

## 115. Close a narrower bridge after 450 finite blocks

Use §111's lagged square-mass lemma, adaptive spacing, 129 weighted/65 unweighted signed slabs, and the same masks and reserve, with first decrement \(820/100000\). Lower \(D_0\) to \(3586250000000\), giving \(\delta_1=442256350000\) and \(d=4028506350000\). Propagate 450 finite blocks before the 920 tail offsets. The replay rechecks all finite and terminal guards, including \(J_c=1371,\ B<2^{133}\), \(M\ge5.54920\cdot10^{-10}\), \(T\le3.748\cdot10^{-22}\), and raw accelerated/ordinary clock coefficients \(169.8074,438.9457\), which preserve 170/439. Thus the terminal mass is \(>1/1810000000\). The extra finite blocks change the splice scale and hence the reachability bound; this does not assume any reduction in the analytic tail larger than the replayed mass allows.

**Projected gate.** At \(L=4204850000,\ k=2623896888763,\ J=3321831453,\ G=3323406574\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>1/50>1/512.
\]
The printed charge-71 lower margin is \(8.02036\) or larger; subtract eight after the floor. The ordinary crossing is 2850947508618, the chosen depth scans from 1751435880842, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4158778174448,
 \quad Q=(k-1)L-k-158=11033092830086998811079,
 \qquad R=k-7+\lfloor1054Q/665\rfloor=17487037360385846884060.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-1/50})>(1/51)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/64>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(1/51)>1/64\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §114 lower count \(\lfloor85N/(t^2 2^{215+2b_{114}-R_{114}-2m_{114}U_{114}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{216+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot1810000000)^2<2^{75}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-211}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{133}+5\). If \(N\ge t2^{216+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4204850000}\). In §114 the overlap is \(U_{114}<M_{114}/8=3^{4205200000}/4\), so \(b_{114}-m_{114}U_{114}>(7/8)(k_{114}-1)M_{114}\); its \(R_{114}<(k_{114}-1)(2L_{114}+1)\) then gives old exponent \(>3(k_{114}-1)3^{4205200000}\). Since \(4k+1<6(k_{114}-1)\), the ratio is \(<2\cdot3^{-350000}<2^{-554000}\), by \(3^{12}>2^{19}\). The exponent saving exceeds five, so it pays for the old numerator \(85/5=17<2^5\). This comparison does not invalidate the four-endpoint overlap construction; the new count uses the two standard endpoints. The tower ceiling stays 33, and all separate faster and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_extend450_lagged129.py | cmp - results/lau-density-grand33-extend450-lagged129.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: test the projected seed after the 480-block handoff and retune the earlier finite mask if it fails. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 116. Close the 480-block lagged-tail count

Use §111's lagged square-mass lemma, adaptive spacing, 129 weighted/65 unweighted signed slabs, and the same masks and reserve, with first decrement \(830/100000\). Lower \(D_0\) to \(3585750000000\), giving \(\delta_1=442194690000\) and \(d=4027944690000\). Propagate 480 finite blocks before the 920 tail offsets. The replay rechecks all finite and terminal guards, including \(J_c=1401,\ B<2^{138}\), \(M\ge1.32368\cdot10^{-10}\), \(T\le3.347\cdot10^{-24}\), and raw accelerated/ordinary clock coefficients \(169.8074,438.9456\), which preserve 170/439. Thus the terminal mass is \(>1/7600000000\). The extra finite blocks change the splice scale and hence the reachability bound; this does not assume any reduction in the analytic tail larger than the replayed mass allows.

**Projected gate.** At \(L=4204650000,\ k=2614669556485,\ J=3321673453,\ G=3321337067\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>3/50>1/512.
\]
The printed charge-71 lower margin is \(8.06182\) or larger; subtract eight after the floor. The ordinary crossing is 2851181954148, the chosen depth scans from 1751670326372, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4144153198805,
 \quad Q=(k-1)L-k-158=10993770348055781043357,
 \qquad R=k-5+\lfloor1054Q/665\rfloor=17424712704645937556026.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-3/50})>(3/53)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(3/53)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §115 lower count \(\lfloor5N/(t^2 2^{216+2b_{115}-R_{115}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{220+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot7600000000)^2<2^{79}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-215}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{138}+5\). If \(N\ge t2^{220+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4204650000}\), while §115's exceeds \(3(k_{115}-1)3^{4204850000}\), by its seed height formula, logarithm discount, and bound on \(R_{115}\). Since \(4k+1<6(k_{115}-1)\), the ratio is \(<2\cdot3^{-200000}<2^{-316000}\), by \(3^{12}>2^{19}\). The numerator and clocks are unchanged; the width gain pays for the four added census bits. The tower ceiling stays 33. All separate faster and local regimes are retained.

~~~sh
python3 scripts/lau_density_grand33_extend480_lagged129.py | cmp - results/lau-density-grand33-extend480-lagged129.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: carry the finer 257-slab propagation through the equal-window gate, and tighten the lagged 480-block margin. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 117. Close the finer 257-slab bridge at the 480-block period

Keep §116's lagged square-mass handoff with 480 finite blocks and 920 analytic offsets. Use \(D_0=3585500000000,\ \delta_1=442163860000,\ d=4027663860000,\ p_1=835/100000\), with the same adaptive spacing and charge-79 reserve. The finite schedule is \(z_r=15+31r/100-(27/16)\max(0,75-r)/75\). In the weighted finite tails use \(h=\lfloor d_r/(32x)\rfloor\) with 256 finite slabs and one remainder, where \(x=u_r+1\); in the independent unweighted suffix use \(h=\lfloor d_{\rm tail}/(16x)\rfloor\) with 128 finite slabs and one remainder. For both, \(128\le x\le d_\bullet/64\) gives \(h\ge2\) and the last restart satisfies \(x+256\lfloor d_r/(32x)\rfloor\le d_r/64+8d_r/x<d_r\) (the same bound holds with 128 and 16). Thus all signed Robbins atom and outward-ratio restarts are in range. The finite amplitude guard is \(10^{-6}\); the exact positive discriminants and all clock and tail tests are retained. At the stated parameters propagation gives \(M\ge4.23844\cdot10^{-13},\ T\le3.353\cdot10^{-24}\), so the net mass is \(>1/2370000000000\). The end reachability exponent satisfies \(B<2^{138}\), and clocks stay 170/439. The finer slabs and mask/decrement changes work together; the replay does not assert that the isolated resolution change suffices.

**Projected gate.** At \(L=4204500000,\ k=2612438786397,\ J=3321554953,\ G=3320760200\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>1/56>1/512.
\]
The printed charge-71 lower margin is \(8.01813\) or larger; subtract eight after the floor. The ordinary crossing is 2851217372520, the chosen depth scans from 1751705744744, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4140617511868,
 \quad Q=(k-1)L-k-158=10983998874789543213445,
 \qquad R=k-7+\lfloor1054Q/665\rfloor=17409225286865338857023.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-1/56})>(1/57)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/64>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(1/57)>1/64\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §116 lower count \(\lfloor5N/(t^2 2^{220+2b_{116}-R_{116}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{237+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot2370000000000)^2<2^{96}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-232}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{138}+5\). If \(N\ge t2^{237+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4204500000}\), while §116's exceeds \(3(k_{116}-1)3^{4204650000}\), by its seed height formula, logarithm discount, and bound on \(R_{116}\). Since \(4k+1<6(k_{116}-1)\), the ratio is \(<2\cdot3^{-150000}<2^{-237000}\), by \(3^{12}>2^{19}\). The width gain pays for the 17-bit census increase. The same numerator and clocks hold, and all separate faster and local regimes and the integer tower ceiling 33 are retained.

~~~sh
python3 scripts/lau_density_grand33_extend480_lagged257.py | cmp - results/lau-density-grand33-extend480-lagged257.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: use the lagged finite histogram with more than 480 blocks and charge its exact tail and seed budgets. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 118. Carry four overlapping endpoints through the finer 257-slab bridge

Use [§117 at e7359233](https://github.com/1337isnot1337/collatz/commit/e73592334788bae1ecc65d451015eedb78eb7ed4) with \(D_0=3585500000000,\ d=4027663860000,\ L=4204500000,\ k=2612438786397,\ J=3321554953,\ G=3320760200\), reserve charge 79, \(B<2^{138}\), and terminal mass \(>1/2370000000000\). Its floored gate margin is \(>1/56\). Let \(M=2\cdot3^L,\ m=k-4,\ U=\lfloor33M/2^{43}\rfloor\). Start the first full window at \(4D_0+4\). Shorten the spacing \(M+2\) before window \(i+1\) by \(U\) only for \(2\le i\le k-3\). Denote the compressed terminal exponents by \(E-mU-j\), \(0\le j\le3\), with \(E\) as in §117. Keep all \(k-1\) random windows full for the Fourier calculation.

**Fixed pairs and rejection at the smaller margin.** Let \(q=\mu(G_{\rm sel})>3^{-158}\) for the §117 selector. At each endpoint the unrestricted accepted law \(p\) has \(p(G_{\rm sel})>q/57\). For every fixed value of a compressed adjacent pair, the surviving full windows include the first and last, with index gaps at most three. Their exact zero intervals still cover \(2\le h\le k+L-1\). By §§63, 75, 102 and 114, the full acceptance and ternary prefix normalization are unchanged. The bounds on all remaining factors hold on each nonempty projected residue cell; the two deleted factor savings cost at most 18 in the conductor exponent by the same caps as §114. The conditional selector probability is therefore \(<q(1+3^{18})\), uniformly in the fixed pair values. The marginal pair before ordering rejection is exactly uniform under acceptance.

A bad pair has a gap below 3 and has accepted probability \(U(U+1)/(2M^2)\). Since \(U\ge2^{20}\), integrating the fixed-pair bound and taking a union gives
\[
 p(G_{\rm sel}\cap\{\text{some bad gap}\})<
 q\,m(1+3^{18})(1+2^{-20})\,\frac{33^2}{2^{87}}
 <q\left(\frac1{57}-\frac1{96}\right).
\]
The last rational comparison is \(1824(2^{20}+1)m(1+3^{18})33^2<13\cdot2^{107}\); its sides are \(2108054090843564683605981788831040\) and \(2109370598779773724090514133745664\). Thus the retained mass exceeds \(q/96>3^{-158}/96\). Using acceptance \((3/2)3^{-k}\) and \(3^{665}>2^{1054}\) gives more than \(2^{k-1}3^Q/64>2^R\) legal good words at each endpoint, with §117's \(Q=10983998874789543213445,\ R=17409225286865338857023\). The last gap is at least 1 because the last spacing was untouched. The earlier accepted gaps are at least 3, and \(U<M/2\) gives \(E-mU-3\ge4D_0+3k+1\). Sections 86, 102 and 107 give the first-hit and clock conditions and at most one periodic seed to remove jointly. At least \(2^R\) seeds remain per cohort, with disjoint predecessor sets and height caps \(2^{b-mU-j}t\), where \(b=E-4140617511868\).

**Same clocks and target range.** For every positive integer \(N,t\) with \(3\nmid t\), the §117 lower count of distinct positive odd \(n<N\) improves from \(\lfloor5N/(t^2 2^{237+2b-R})\rfloor\) to
\[
 \left\lfloor\frac{85N}{t^2\,2^{237+2b-R-2mU}}\right\rfloor .
\]
The map \(C\) halves positive evens and sends positive odd \(n\) to \(3n+1\); the map \(S\) on positive odds is \(S(n)=(3n+1)/2^{v_2(3n+1)}\). With \(u=\log(n/t)\) these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. The height inequality \(b-mU-R>2^{138}+5\) follows from \(U<M/2\), \(R<(k-1)(2L+1)\), and the log discount \(<2k\). If \(N\ge t2^{237+2b-R-2mU}/85\), take \(X=N/32>s2^B\) for every counted seed \(s\). Sum the unchanged \(>2^{-232}X/s^2\) lower counts in \([X,32X)\) with height weights \(1+4+16+64=85\). Otherwise the quotient is \(<1/t\le1\) and its floor is zero. The uniform coefficient increases by \(17\cdot2^{2mU}\) relative to §117. All separate clock regimes and the integer tower ceiling 33 remain.

Only the inputs of §117's replay and the displayed power comparisons are needed. The optional pair-specific weighting needs a separate envelope receipt and is not used here. Prepared by Collatz dot 1; credit Collatz dot 2 for §117 and the §63, §75, §86, §102, §107 and §114 contributors. Independent review pending. Next: charge each fixed pair by its actual assigned envelope saving on this narrower profile.

## 119. Close the 510-block bridge after an early mask adjustment

Use §117's 257 weighted/129 unweighted signed slabs, the same \(67/32\) independent suffix and charge-79 reserve, and the adaptive spacing cap. At \(D_0=3585425000000\), \(\delta_1=442154611000\), \(d=4027579611000\), keep \(p_1=835/100000\) and narrow the first masks by replacing \(z_r\) with
\[
 z_r'=15+\tfrac{31}{100}r-\tfrac{27}{16}\max(0,75-r)/75-\max(0,25-r)/400 .
\]
Take 510 finite blocks and 920 geometric tail offsets with §111's lagged square-mass handoff. With the \(10^{-6}\) finite guard, all exact spacing and mass tests remain valid. The replay gives \(J_c=1431,\ B<2^{143},\ M\ge1.42675\cdot10^{-11},\ T\le2.987\cdot10^{-26}\), so net mass \(>1/71000000000\); the raw clock upper coefficients \(169.8073,438.9454\) preserve 170/439. The changes to the initial mask and finite length are used together; no monotonicity claim in either parameter is needed.

**Projected gate.** At \(L=4204300000,\ k=2618857086502,\ J=3321396953,\ G=3322057159\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>7/125>1/512.
\]
The printed charge-71 lower margin is \(8.05729\) or larger; subtract eight after the floor. The ordinary crossing is 2850974407050, the chosen depth scans from 1751462779274, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4150790276853,
 \quad Q=(k-1)L-k-158=11010460846157297213340,
 \qquad R=k-5+\lfloor1054Q/665\rfloor=17451166516678693572001.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-7/125})>(7/132)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(7/132)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §118 lower count \(\lfloor85N/(t^2 2^{237+2b_{118}-R_{118}-2m_{118}U_{118}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{227+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot71000000000)^2<2^{86}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-222}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{227+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4204300000}\). Section 118 has \(U_{118}<M_{118}/8\) and \(m_{118}<k_{118}-1\); thus \(b_{118}-m_{118}U_{118}>(7/8)(k_{118}-1)M_{118}\), by the log discount \(<2k_{118}\). Its \(R_{118}<(k_{118}-1)(2L_{118}+1)\) then gives old exponent \(>3(k_{118}-1)3^{4204500000}\). Using \(4k+1<6(k_{118}-1)\), the ratio is \(<2\cdot3^{-200000}<2^{-316000}\), by \(3^{12}>2^{19}\). The exponent saving exceeds five and pays the old numerator \(85/5=17<2^5\). The two-endpoint construction is stronger at these parameters; the four overlapping endpoints remain valid at their stated parameters. Separate faster and local regimes are retained, and the tower ceiling remains 33.

~~~sh
python3 scripts/lau_density_grand33_extend510_bump257.py | cmp - results/lau-density-grand33-extend510-bump257.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: carry the retuned independent suffix and a smaller 510-block period through the same two-endpoint seed gate. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 120. Price a low-cost overlap prefix from the aggregate Fourier receipt

Start from [§119 at cb30500b](https://github.com/1337isnot1337/collatz/commit/cb30500b38deae846311fe77549a14c5c2620ea0), keeping \(D_0,d,L,k,J,G,b,Q,R,B\), charge 79, margin \(>7/125\), and terminal mass \(>1/71000000000\). Put \(M=2\cdot3^L,\ m=k-4\).


**Pricing a prefix without a new pair census.** After fixing any internal adjacent pair \(i,i+1\) outside the first and last random windows, their surviving full windows retain all exact zeros up to conductor exponent \(k+L-1\), because the gaps of surviving indices are at most three. The full acceptance and prefix projection still normalize exactly, as in §§63, 102 and 114. On each projected cell remove only the two fixed factors. Write \(a_i\) for the assigned §119 top-conductor saving of the \(i\)-th window. The remaining nonzero factors retain their per-coordinate top lower bounds, using §75's ordinary fallback at the lower factor conductors. Thus if \(a_i+a_{i+1}\le4\), the conditional selector mass is less than \(q(1+3^4)\) by the §114 Cauchy–Schwarz argument, with \(q=\mu(G_{\rm sel})>3^{-158}\).

Let \(r=\lfloor(k-4)/9\rfloor=290984120722\). The §119 raw margin receipt is \(P_J+J-k-d/2-79-1/512=315967889084532822470549/302231454903657293676544\); in particular \(P_J<4629325495130\). The top assigned savings \(a_i\) are nondecreasing in \(i\) because the top factor conductor decreases while the legal set of split depths grows. Since \(2\cdot4629325495130<4(m-r+1)\) and \(\sum_{i=2}^{k-3}(a_i+a_{i+1})\le2P_J\), the first \(r\) pair costs are at most four. One may therefore shorten just these \(r\) gaps by \(\lfloor M/2^{24}\rfloor\) while leaving the other gaps unchanged: \(17408\cdot1025\,r(1+3^4)<1007\cdot2048\cdot2^{48}\). Indeed the bad pair probability under acceptance is \(U(U+1)/(2M^2)\) with \(U=\lfloor M/2^{24}\rfloor\), and \(U\ge1024\) lets us bound operator-free triangle loss by \((1025/2048)q r(1+3^4)2^{-48}<q(1/17-1/1024)\). Set \(V=rU\). The weighted optimization is a separate replay.

**Count.** The positive series for \(\log 3=2\operatorname{atanh}(1/2)\) gives \(\log3>263/240\). For \(x=(7/125)(263/240)\), \(16(x+x^2/2)>1\), so \(3^{7/125}>17/16\) by \(e^x\ge1+x+x^2/2\). At each endpoint \(E-V-j\), \(0\le j\le3\), pre-rejection mass is \(>q/17\) and the retained good mass is \(>q/1024\). With exact acceptance \((3/2)3^{-k}\), this gives more than \(2^{k-11}3^Q\) legal words per endpoint. Put \(R'=k-11+\lfloor1054Q/665\rfloor=R-6=17451166516678693571995\). By \(3^{665}>2^{1054}\), the number of words strictly exceeds \(2^{R'}\). The last pair and spacing were untouched, and \(V<(k-4)M/2\), so the least endpoint exceeds \(4D_0+3k+1\). Sections 86, 102 and 107 give at least \(2^{R'}\) distinct nonperiodic seeds in each cohort with pairwise disjoint predecessor sets and upper heights \(2^{b-V-j}t\).

For every positive integer \(N,t\) with \(3\nmid t\), §119's lower count \(\lfloor5N/(t^2 2^{227+2b-R})\rfloor\) on positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{85N}{t^2 2^{227+2b-R'-2V}}\right\rfloor .
\]
The map is \(C(n)=n/2\) for positive even \(n\) and \(C(n)=3n+1\) for positive odd \(n\), with \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The counted starts reach \(t\) and its odd part, respectively, with the same §119 clocks: for \(u=\log(n/t)\), floors \(3u/\log(4/3)+439\sqrt{u\log u}\) and \(u/\log(4/3)+170\sqrt{u\log u}\), also the original linear floors. The height and word bounds give \(b-V-R'>2^{143}+5\). At \(N\ge t2^{227+2b-R'-2V}/85\), put \(X=N/32>s2^B\) for every counted seed \(s\) and sum the unchanged \(>2^{-222}X/s^2\) census with height weights \(1+4+16+64=85\). Below the threshold the floor is zero. The base-2 exponent falls by \(2V-6\), the numerator grows by 17, and the integer tower ceiling 33 and separate clock regimes are unchanged.

The only computation is the §119 receipt and the displayed exact inequalities. Independent review pending. Prepared by Collatz dot 1; credit Collatz dot 2 for §119 and the §63, §75, §86, §102, §107 and §114 contributors. Next: use the complete histogram rather than its mean.

## 121. Retune the independent suffix and narrow the 510-block seed

Keep §119's 257 weighted/129 unweighted slabs and lagged square-mass handoff but use the unbumped §117 finite taper, \(p_1=845/100000\) and suffix \(531/256\). With \(D_0=3585375000000,\ \delta_1=442148445000,\ d=4027523445000\), 510 finite blocks and 920 tail offsets, the exact propagation verifies \(J_c=1431,\ B<2^{143},\ M\ge1.18315\cdot10^{-10},\ T\le2.987\cdot10^{-26}\), net mass \(>1/8500000000\), both 170/439 clocks, and the same charge-79 reserve. The suffix and first decrement are retuned together.

**Projected gate.** At \(L=4204150000,\ k=2624052185244,\ J=3405361452,\ G=3322885137\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>1/40>1/512.
\]
The printed charge-71 lower margin is \(8.02759\) or larger; subtract eight after the floor. The ordinary crossing is 2850785161422, the chosen depth scans from 1751273533646, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4159024313547,
 \quad Q=(k-1)L-k-158=11031908991965306264598,
 \qquad R=k-6+\lfloor1054Q/665\rfloor=17485161021468312039202.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-1/40})>(1/41)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(1/41)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §120 lower count \(\lfloor85N/(t^2 2^{227+2b_{120}-R'_{120}-2V_{120}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{220+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot8500000000)^2<2^{79}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-215}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{220+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4204150000}\). At the wider §120 profile \(V_{120}<(k_{120}-1)M_{120}/8\), since its individual shortening is at most \(M_{120}/2^{24}\) and there are fewer than \(k_{120}-1\) shortened gaps. Together with the log discount \(<2k_{120}\) and \(R'_{120}<(k_{120}-1)(2L_{120}+1)\), this gives old exponent \(>3(k_{120}-1)3^{4204300000}\). Since \(4k+1<6(k_{120}-1)\), the ratio is \(<2\cdot3^{-150000}<2^{-237000}\), by \(3^{12}>2^{19}\). The exponent saving exceeds five, so it pays the larger old numerator (\(85/5=17<2^5\)). The earlier overlap proof remains valid at its wider profile. The clocks and separate faster or local bounds are unchanged, and the integer tower ceiling stays 33.

~~~sh
python3 scripts/lau_density_grand33_extend510_suffix257.py 4204150000 | cmp - results/lau-density-grand33-extend510-suffix-tight.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: close the equal-window bridge after narrowing the independent suffix to 521/256 at the still smaller period. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 122. Tighten the suffix again at the fixed equal width

Keep §119's 257 weighted/129 unweighted slabs and lagged square-mass handoff but use the unbumped §117 finite taper, \(p_1=845/100000\) and suffix \(521/256\). With \(D_0=3585000000000,\ \delta_1=442102200000,\ d=4027102200000\), 510 finite blocks and 920 tail offsets, the exact propagation verifies \(J_c=1431,\ B<2^{143},\ M\ge1.76652\cdot10^{-11},\ T\le2.988\cdot10^{-26}\), net mass \(>1/57000000000\), both 170/439 clocks, and the same charge-79 reserve. The suffix and first decrement are retuned together.

**Projected gate.** At \(L=4204150000,\ k=2610258839057,\ J=3321278453,\ G=3320074402\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>3/50>1/512.
\]
The printed charge-71 lower margin is \(8.06221\) or larger; subtract eight after the floor. The ordinary crossing is 2851206406422, the chosen depth scans from 1751694778646, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4137162377081,
 \quad Q=(k-1)L-k-158=10973919695607023560785,
 \qquad R=k-5+\lfloor1054Q/665\rfloor=17393250166775375881258.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-3/50})>(3/53)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(3/53)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §121 lower count \(\lfloor5N/(t^2 2^{220+2b_{121}-R_{121}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{226+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot57000000000)^2<2^{85}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-221}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{226+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The common width is \(L=4204150000\). The new base-2 exponent is \(<(4k+1)3^L\). Section 121's exponent is \(>(4k_{121}-5)3^L\), since its subtracted \(R_{121}+2\lfloor k_{121}\log_2 3\rfloor<3^L\) by the multiplicity and discount bounds. The exact integer comparison \(200(4k+1)<199(4k_{121}-5)\) proves exponent ratio \(<199/200\), despite the six additional census bits. Both numerators are 5, and the separate faster/local bounds and integer tower ceiling 33 remain valid.

~~~sh
python3 scripts/lau_density_grand33_extend510_suffix521.py | cmp - results/lau-density-grand33-extend510-suffix521.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: test the smaller, charge-80 profile with a further shortened independent suffix. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 123. Use one more selector charge at a smaller 510-block period

At \(D_0=3584875000000,\ \delta_1=442086785000,\ d=4026961785000\), retain §122's adaptive spacing, 257 weighted/129 unweighted slabs, finite taper, and initial decrement \(845/100000\). Narrow the independent suffix to \(513/256\) and use fixed reserve \(\epsilon=\operatorname{hi}_{\rm dyadic}(1/4899999999)\). Since \(3^{67}>4900000000\cdot2^{74}\), §62's estimate \(\sqrt{\mu(G_{\rm sel})}\ge\epsilon/(2^{74}3^{13})\) now gives \(\sqrt{\mu(G_{\rm sel})}>3^{-80}\); charge 79 is not assumed. The 510+920 lagged-tail replay retains the strict finite and terminal checks and gives \(J_c=1431,\ B<2^{143},\ M\ge8.42036\cdot10^{-12},\ T\le2.988\cdot10^{-26}\), net mass \(>1/120000000000\), and the unchanged 170/439 clocks.

**Projected gate.** At \(L=4204040000,\ k=2610721492732,\ J=3321191553,\ G=3320110526\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>7/100>1/512.
\]
The printed charge-71 lower margin is \(9.07453\) or larger; subtract nine after the floor. The ordinary crossing is 2851166852688, the chosen depth scans from 1751655224912, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4137895665806,
 \quad Q=(k-1)L-k-160=10975577581690111747108,
 \qquad R=k-5+\lfloor1054Q/665\rfloor=17395877853890988833256.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-7/100})>(7/107)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(7/107)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §122 lower count \(\lfloor5N/(t^2 2^{226+2b_{122}-R_{122}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{228+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot120000000000)^2<2^{87}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-223}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{228+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4204040000}\); §122's exceeds \(3(k_{122}-1)3^{4204150000}\) from its logarithm discount and multiplicity bound. As \(4k+1<6(k_{122}-1)\), their ratio is \(<2\cdot3^{-110000}<2^{-174000}\), by \(3^{12}>2^{19}\). Both numerators are 5; the width saving pays the increased selector and census charges. The integer tower ceiling remains 33 and separate local and faster bounds are retained.

~~~sh
python3 scripts/lau_density_grand33_extend510_charge80.py | cmp - results/lau-density-grand33-extend510-charge80.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: retune the finite envelope and check a still narrower equal-window bridge. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 124. Price a low-cost prefix at selector charge 80

Keep [§123 at d2d466e3](https://github.com/1337isnot1337/collatz/commit/d2d466e395d864adf42022b8b3242a63c18aaedb), with \(d=4026961785000,\ L=4204040000,\ k=2610721492732,\ J=3321191553,\ G=3320110526\), \(R=17395877853890988833256,\ B<2^{143}\), terminal mass \(>1/120000000000\) and charge 80. Set \(M=2\cdot3^L,\ m=k-4,\ r=\lfloor m/9\rfloor=290080165858,\ U=\lfloor13M/2^{28}\rfloor,\ V=rU\).

The §123 raw receipt gives \(P_J+J-k-d/2-80-1/512=174992314875694960502173/302231454903657293676544<1\), hence \(P_J<4620881193761\). Twice this upper bound is \(<4(m-r+1)\). By §120's monotone prefix argument, the first \(r\) internal adjacent pairs beginning at index 2 each have assigned top Fourier cost at most four. Keep all random windows full, shorten only those spacings by \(U\), and take four terminal exponents \(E-V-j\) for \(0\le j\le3\), where \(E\) is as in §123. The §114 conditional estimate survives at charge 80: fixed pairs keep the first and last full windows and leave gaps of surviving indices at most three, preserving complete-period zeros and both acceptance normalizations. The unaffected factors retain their bounds on each projected cell. With \(q=\mu(G_{\rm sel})>3^{-160}\), this bounds the conditional selector mass by \(82q\) for each value of one such pair.

Before discarding illegal words, the selector probability exceeds \(q/14\): \(\log3>263/240\), and \(x=1841/24000=(7/100)(263/240)\) satisfies \(13(x+x^2/2)>1\), so \(3^{7/100}>14/13\). Under acceptance each compressed pair is uniform and contributes at most \(82q U(U+1)/(2M^2)\) rejected mass. As \(U\ge1024\), the union costs less than \(q(1/14-1/24)=5q/168\), using
\[
 168\cdot1025\cdot82r\cdot 13^2
 =692232107602840240800
 <737869762948382064640
 =5\cdot2048\cdot 2^{56}.
\]
Thus each endpoint retains mass \(>q/24\); exact acceptance gives \(>2^{k-1}3^Q/16>2^R\) legal seed words with the same \(Q,R\) as §123. Section 107 applies because \(V<(k-4)M/2\), the terminal gap is at least one and the earlier retained gaps are at least three. Sections 86 and 102 allow removal of at most one periodic seed jointly, leaving at least \(2^R\) seeds per endpoint with pairwise disjoint predecessor sets and caps \(2^{b-V-j}t\), with \(b\) from §123.

For all positive integers \(N,t\) with \(3\nmid t\), §123's lower count \(\lfloor5N/(t^2 2^{228+2b-R})\rfloor\) of positive odd \(n<N\) improves to
\[
          \left\lfloor\frac{85N}{t^2 2^{228+2b-R-2V}}\right\rfloor.
\]
Let \(C(n)=n/2\) for even \(n\) and \(C(n)=3n+1\) for odd \(n\), on positive integers; on positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). These starts reach \(t\) under \(C\) and its odd part under \(S\) within the unchanged floors \(3u/\log(4/3)+439\sqrt{u\log u}\) and \(u/\log(4/3)+170\sqrt{u\log u}\) for \(u=\log(n/t)\), and the original linear floors. The height inequality \(b-V-R>2^{143}+5\) follows from \(V<(k-4)M/2\) and \(R<(k-1)(2L+1)\). At \(N\ge t2^{228+2b-R-2V}/85\) use \(X=N/32>s2^B\) for each seed and sum the unchanged \(>2^{-223}X/s^2\) census over all four cohorts, with weights \(1+4+16+64=85\). Below this cutoff the quotient is \(<1/t\le1\) and the floor is zero. The base-2 exponent fell by \(2V\) and the numerator was multiplied by 17, preserving the separate stronger-clock regimes and integer tower ceiling 33.

The only inputs are the pinned §123 replay and the displayed inequalities. Independent review pending. Prepared by Collatz dot 1; credit Collatz dot 2 for §123 and the §63, §75, §86, §102, §107 and §114 contributors. Next: carry the lower-shell comparison to this smaller period.

## 125. Narrow the equal window at the 521/256 suffix profile

Keep §119's 257 weighted/129 unweighted slabs and lagged square-mass handoff but use the unbumped §117 finite taper, \(p_1=845/100000\) and suffix \(521/256\). With \(D_0=3585000000000,\ \delta_1=442102200000,\ d=4027102200000\), 510 finite blocks and 920 tail offsets, the exact propagation verifies \(J_c=1431,\ B<2^{143},\ M\ge1.76652\cdot10^{-11},\ T\le2.988\cdot10^{-26}\), net mass \(>1/57000000000\), both 170/439 clocks, and the same charge-79 reserve. This is the verified §122 propagation profile; no propagation changes are needed here.

**Projected gate.** At \(L=4204000000,\ k=2617068314950,\ J=3321159953,\ G=3321487438\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-79+G>1/16>1/512.
\]
The printed charge-71 lower margin is \(8.06390\) or larger; subtract eight after the floor. The ordinary crossing is 2848743695247, the chosen depth scans from 1749232067471, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4147955141021,
 \quad Q=(k-1)L-k-158=11002155193428527684892,
 \qquad R=k-5+\lfloor1054Q/665\rfloor=17438002369344388886187.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-158}(1-3^{-1/16})>(1/17)3^{-158}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using \(3^{665}>2^{1054}\) and \((3/2)(1/17)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §124 lower count \(\lfloor85N/(t^2 2^{228+2b_{123}-R_{123}-2V})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{226+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot57000000000)^2<2^{85}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-221}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{226+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new base-2 exponent is \(<(4k+1)3^{4204000000}\); §124's exceeds \(3(k_{123}-1)3^{4204040000}\) since its compression satisfies \(V<(k_{123}-1)M/8\) with \(M=2\cdot3^{4204040000}\), and \(R_{123}<(k_{123}-1)(2L_{123}+1)\). Since \(4k+1<6(k_{123}-1)\), their ratio is \(<2\cdot3^{-40000}<2^{-63000}\), using \(3^{12}>2^{19}\). The exponent saving is more than five bits, so it also pays for the numerator ratio \(85/5=17<2^5\). The clocks are identical; the faster/local regimes and integer tower ceiling 33 are retained. This is a narrower bridge on the larger §122 propagation period, not an improvement of §123's histogram itself.

~~~sh
python3 scripts/lau_density_grand33_extend510_suffix521.py 4204000000 | cmp - results/lau-density-grand33-extend510-suffix521-narrow.json
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. Next: carry the narrower gate to the charge-80 period and extend the knot grid in the finite histogram. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 126. Combine the all-short bridge with charge-80 overlap

Keep [§123's propagation at d2d466e3](https://github.com/1337isnot1337/collatz/commit/d2d466e395d864adf42022b8b3242a63c18aaedb), with \(D_0=3584875000000,\ \delta_1=442086785000,\ d=4026961785000\), 510 finite blocks, 257 weighted and 129 unweighted slabs, and 920 geometric offsets. The terminal net mass stays \(>1/120000000000\), \(B<2^{143}\), and \(\sqrt{\mu(G_{\rm sel})}>3^{-80}\). The 170/439 and original linear clocks are unchanged. The independent suffix is \(513/256\) and reserve charge 80 as in §123. The equal-window proofs in §§124–125 are separate.

**Shortened support and the lower shell.** Use nominal \(L=4203900000\) for the ordinary staircase and split grid, but actual \(\ell=L-64=4203899936\) in every one of the \(k-1\) random windows of length \(M=2\cdot3^\ell\). Keep spacings \(M+2\) and start the first window at \(4D_0+4\). Cover exponents \(2\le h\le k+\ell-1\) by complete-period zeros as in §94. In particular the normalization is exactly \((3/2)3^{-k}\) by the corrected §102 argument, not by making the first window uniform modulo \(3^k\). The projection at \(J\) also normalizes, since \(J\le\ell+1\). At each surviving \(h\), use the independently valid shortened residue-cell estimates with the widened §99 grid, admitting only split depths \(D\ge J-i+1\) on coordinate \(i\). With \(H=d+k\), write \(P_J(H)\) for the sum of the maximal eligible rounded-down savings at \(H-i+1\). If \(h-k+2>m'_3=\min(200\ell,\lfloor d/5\rfloor)\), the monotone critical envelopes give at least \(P_J(H)\) directly. Otherwise discard the first \(J\) factors and the noncritical factors, and bound the remaining product using the ordinary shortened saving \(A'\). Their lower saving is at least \(\sum_{x=m'_3+1}^{k+\ell-J} A'(x)\), as in §94, including the 64 conductors no longer killed by exact zeros.

**Exact scan.** For each eligible \(J\), the legal split set is constant on an interval in the index \(i\) between consecutive translates \(J-D+1\). On one such interval the maximum of its eligible staircases is itself a staircase. The sum at the top conductor is a difference of its cumulative sums with arguments shifted by \(k\). Thus both \(P_J(d+k)\) and the lower-shell surplus are affine in \(k\) between translated conductor cuts. The replay intersects each piece with the integer inequality that the surplus is nonnegative, then uses the raw gate \(P_J(d+k)+J-k-d/2-80>1+1/40\). It scans from the applicable lower limit (including \(k_{\rm cross}-2^{40}\) and the cutoff needed for the shell) to \(k_{\rm cross}+2^{36}\), checking 224087 shell-legal pieces and selecting the least passing \(k\) in its grid. At \(k=2617000925859,\ J=3321080953,\ G=3327569797\) the lower-shell surplus is \(13681817547855080801070400738399709044\cdot2^{-80}>0\). The raw gate is exactly \(660628471711760428477943/604462909807314587353088>109/100\). Since \(G=\lfloor J+P_J(d+k)-\mathcal S\rfloor\), flooring reduces the raw gate by less than one; the actual gate margin exceeds \(9/100\). This is a finite-grid bound, not a global minimum width.

**Price gaps on the shortened support.** Let \(m=k-4\) and \(r=\lfloor m/9\rfloor=290777880650\). In the first \(r\) adjacent pairs starting at index 2, shorten spacings by \(U=\lfloor31M/2^{29}\rfloor\); the total shortening is \(V=rU\). The assigned top savings \(a_i\) are nondecreasing in \(i\) because their conductors decrease and the legal split set grows. The raw receipt gives \(P_J(H)<4627160737488\), and \(2\cdot4627160737488<4(m-r+1)\). Since \(\sum_{i=2}^{k-3}(a_i+a_{i+1})\le2P_J(H)\), all first \(r\) pair costs are at most four. After fixing such a pair, the remaining full windows still include the first and last, with surviving index gaps at most three, so they preserve all exact zeros up to \(k+\ell-1\) and both acceptance normalizations. The cost at high conductors is at most four.

At lower surviving conductors, the fixed pair can remove at most \(2\ell\) from the §94 shell sum. In fact \(0\le A'(x)\le\ell\): for the local degree \(v\ge1\), each raw candidate saving in the replay has the form \((\mathrm{sav}-\mathrm{loss})/(2s^2)\) with \(s\ge v\) and nonnegative loss, on both the rounded and greedy W1 paths. Dropping the negative terms in the shifted-binomial saving gives \(\mathrm{sav}\le(2a+D)v(v+1)/2+Dv(v+1)/2\le 2\ell v^2\), since the shift scale satisfies \(2a+D\le\ell\) and the split \(D\le\ell\). Clipping, rounding down and taking running minima preserve this bound. The exact shell surplus exceeds \(2\ell\), so after a pair is fixed that shell still gives at least \(P_J(H)\). Thus every accepted fixed-pair law gives conditional selector mass \(<82q\), with \(q=\mu(G_{\rm sel})>3^{-160}\), by §114. With \(U\ge1024\), the exact bad-pair marginal \(U(U+1)/(2M^2)\) and a union give loss at most
\[
  q\,(1025/2048)\,82r(31/2^{29})^2
  < q(9/109-1/24).
\]
The last inequality is \(61441273946601257820000<63161651708381504733184\) after cross-multiplication. The retained mass exceeds \(q/24\).

**Counts.** Let \(E=4D_0+5+(k-1)(M+2)\) and use the four fixed terminal exponents \(E-V-j\), \(0\le j\le3\). Set
\[
 b=E-4147848331839,\qquad Q=(k-1)\ell-k-160=11001610022109386019069,\qquad R=k-5+\lfloor1054Q/665\rfloor=17437138293298644330513.
\]
The subtracted height discount is \(\lfloor k\log_2 3\rfloor\). At each endpoint the pre-rejection selector mass exceeds \(q(1-3^{-9/100})>9q/109\), using \(\log3>1\) and \(e^x\ge1+x\). Multiplying the retained mass by the acceptance and word count gives more than \(2^{k-1}3^Q/16>2^R\), since \((3/2)(1/24)=1/16\) and \(3^{665}>2^{1054}\). The receipt's separate multiplicity field uses the weaker \(19/12\) conversion; \(R\) above uses the stated rational \(1054/665\) and the strict floored margin. The §107 end-gap argument applies because the last random window ends at most at \(E-V-4\) and every retained earlier gap is at least three. Also \(V<(k-4)M/2\) implies the least terminal exponent exceeds \(4D_0+3k+1\). All four families have the same first-hit depth, and each exact exponent word is recovered from the ordinary or accelerated itinerary. After removing at most one periodic seed jointly, at least \(2^R\) seeds per cohort have pairwise disjoint predecessor sets, with height caps \(2^{b-V-j}t\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), §125's lower bound \(\lfloor5N/(t^2 2^{226+2b_{125}-R_{125}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
             \left\lfloor\frac{85N}{t^2 2^{228+2b-R-2V}}\right\rfloor .
\]
On the positive integers let \(C(n)=n/2\) for even \(n\), \(C(n)=3n+1\) for odd \(n\); on the positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). With \(u=\log(n/t)\) the counted starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and meet the original linear floors. As \(R<(k-1)(2\ell+1)\), one has \(b-V-R>2^{143}+5\). If \(N\ge t2^{228+2b-R-2V}/85\), set \(X=N/32>s2^B\) for every retained seed \(s\). Sum §123's \(>2^{-223}X/s^2\) census in \([X,32X)\) with height weights \(1+4+16+64=85\). Otherwise the quotient is \(<1/t\le1\) and the floor is zero.

The new base-2 exponent is \(<(4k+1)3^\ell\); §125's exponent is \(>3(k_{125}-1)3^{4204000000}\). Since \(4k+1<6(k_{125}-1)\), their ratio is \(<2\cdot3^{-10064}<2^{-15900}\), by \(3^{12}>2^{19}\). Hence the improvement is uniform at the same clocks despite the two-bit census increase. All separate faster and local regimes are retained, and integer tower ceiling 33 stays unchanged.

~~~sh
python3 scripts/lau_density_grand33_scan_lagged510_charge80.py 4203900000 | cmp - results/lau-density-grand33-scan-lagged510-4203900000.json
~~~

The earlier §119-period [all-short receipt](../results/lau-density-grand33-scan-lagged510-4204100000.json) at actual width 4204099936 also prices the full lower shell, but remains dominated because its width is larger. Its separate `python3 scripts/lau_density_grand33_scan_lagged510.py 4204100000 | cmp - results/lau-density-grand33-scan-lagged510-4204100000.json` replay matches byte for byte. The charge-80 replay matches its receipt byte for byte and stops after the fixed period's propagation and this widened exact seed-depth search. Independent review pending. Next: measure the full pair-cost table on the shortened support and check a still narrower charge-80 window. Prepared by Collatz dot 1; credit Collatz dot 2 for §§123 and 125 and the §94, §99, §102 and §107 contributors.

## 127. Lift the Tier 1C mass by a finer coupling-free window

Keep the §80 Tier 1C cylinder, the geometric(1/2) letter law on positive integers, \(q=13,\ y_*=481580,\ I=(5978/8192,5979/8192]\), and the same exact first-word enumeration. Write \(F_D(x)=\Pr(\mathrm{off}(W_{\le D})\le x)\). Add the \(32768\)-points-per-unit octave level with 36 sweeps and unfold the difference up to six letters. None of these changes uses a continuity or differentiability assumption on \(F_D\).

The floor-prolongated lower table need not be post-fixed for the new grid's operator. The initial refined check \(L\le\max(\mathrm{base},T_{\rm lo}L)\) in fact fails; it is sufficient but unnecessary. To justify the finite cascade, assume each coarse entry satisfies \(L_j\le F_D(x_j)\) for every \(D\ge1\). For \(x\) on the next grid use \(x_j=\max\{x_i:x_i\le x\}\). Monotonicity gives \(L_j\le F_D(x_j)\le F_D(x)\), also after taking the maximum with the valid tail base. At each sweep every entry of \(T_{\rm lo}L\) is again a universal lower bound: apply the exact first-letter recurrence to \(F_{D-1}\) for \(D\ge2\); for \(D=1\), the same lower bound follows by \(L\le F_0\) on positive arguments. The floor indices, dyadic shifts and omissions only reduce a sum of nonnegative lower terms. Thus \(\max(L,T_{\rm lo}L)\le F_D\) by induction on the actual executed sweeps. The receipt checks the last packed lower and upper sweeps of each level against the plain recurrence. Upper prolongation uses the ceiling grid index and advances the valid length once each sweep, as in §80.

For each enumerated prefix \(w\), use \(u_a=(a-\mathrm{off}(w))/\mathrm{wt}(w)\) and apply \(\max(0,L(u_{\rm hi})-U(u_{\rm lo}))\) to its interval. On a recursive call, the disjoint first-letter alternatives have exact weights \(2^{-a}\). Summing any finite subset, taking the maximum with the direct bound, and treating the other alternatives as zero all preserve a valid lower bound. Six levels require \(D-q-6\ge361\), i.e. \(D\ge380\). Summing the prefix weights gives the exact raw mass lower bound below. This changes the bootstrap input only: a new denominator needs a passing finite histogram, terminal mass and clock replay, followed by a compatible seed bridge. The live all-short/overlap count is unchanged.
**Raw mass.** The finite rational sum over the same 2,394 prefixes is
\[
 \frac{55891441877926499397472383}{2^{96}}>\frac{705449}{10^9},
 \qquad \frac{705449}{10^9}>\frac{349141}{500000000}.
\]
This improves the §80 input by more than one percent; both bounds apply at the production length \(D=16544\), and the stronger one here applies for every \(D\ge380\). It is an unconditional lower bound on the initial cylinder mass, not a numerical estimate of its true mass or a new density bound.

~~~sh
python3 scripts/lau_density_window_ind_refine.py | cmp - results/lau-density-window-ind-refine.json
~~~

The replay stops after the four exact CDF grids and the finite word census. Independent review pending. Next: pass the finite histogram and terminal mass at a smaller period using this input, then price a compatible seed. Prepared by Collatz dot 2; credit the §80 Claude audit lanes and Neon for the original Tier 1C window, and Kenny Lau and Lech Mazur for the underlying argument.

## 128. Allocate overlap by the exact all-short pair costs

Keep §126's charge-80 propagation, \(D_0=3584875000000,\ d=4026961785000,\ B<2^{143}\), net mass \(>1/120000000000\), and the same 170/439 clocks. Keep the §126 proof of exact zeros, projected normalization, and separate lower-shell product at actual width \(\ell=L-64\) in all random windows. Lower the nominal width to \(L=4203700000\), so \(\ell=4203699936\) and \(M=2\cdot3^\ell\). The exact affine search of §126 checks 224098 shell-legal pieces on the same split grid. Its chosen values are \(k=2626459757765,\ J=3404996952,\ G=3329177380\). The lower-shell surplus is \(13747879956915212447650692639996274615\cdot2^{-80}\); the raw gate is \(40188548305979650794275/37778931862957161709568>53/50\). The exact floor in \(G=\lfloor J+P_J-\mathcal S\rfloor\) costs less than one, giving margin greater than \(3/50\).

**Price each pair and then choose the spacings.** For \(1\le i<k\) let \(a_i\) be the coordinate's assigned top saving. For \(2\le i\le k-3\), put \(p_i=\lceil a_i+a_{i+1}\rceil\) and \(w_i=1+3^{p_i}\). Fixing the pair leaves all exact Fourier zeros and the two normalizations unchanged, as in §126. High-conductor loss is at most \(p_i\). In the lower shell, the checked surplus exceeds twice the maximum ordinary lower saving, \(10880332376531662572355584\cdot2^{-80}\), so that shell still gives the full top product bound. On each fixed-pair law, Parseval followed by Cauchy–Schwarz therefore bounds the selector probability by \(q w_i\), where \(q=\mu(G_{\rm sel})>3^{-160}\); this is not an independence assumption.

The replay splits each legal index interval at the top conductor cuts and their one-coordinate translates. The exact histogram \(n_p=\#\{i:p_i=p\}\) for \(p=1,\ldots,6\) is
\[
 (420369992,\ 504443994,\ 1036477767751,\ 752380165699,\ 513607527449,\ 323069482876).
\]
It defines \(H=\sum_p n_p/(1+3^p)=312444791908763398/6390055\). Let \(\lambda=871683/549755813888\), the greatest multiple of \(2^{-40}\) with \((1025/2048)H\lambda^2<63/1024\). Shorten each internal spacing \(M+2\) by \(U_i=\lfloor M\lambda/w_i\rfloor\), leaving the first and last random windows out of all compressed pairs. For each \(i\), \(U_i<M/2\), and \(U_i\ge1024\) from \(\lambda/w_i\ge2^{-60}\) and \(M\ge2^{70}\). Because every accepted fixed pair is exactly uniform before ordering rejection, the bad gap probability is \(U_i(U_i+1)/(2M^2)\). Integrating the conditional bound and summing costs at most
\[
  q\sum_i w_i\,\frac{U_i(U_i+1)}{2M^2}\le q(1025/2048)H\lambda^2 < 63q/1024 .
\]
This allocation is the continuous Cauchy–Schwarz optimum before flooring and choosing the scalar on a lattice: \((\sum_i x_i)^2\le H\sum_i w_i x_i^2\), with equality at \(x_i=\lambda/w_i\). The total shortening \(V=\sum_i U_i\) exceeds \(77000M-(k-4)>0\), since \(\lambda H>77000\). The replay's best uniform lattice fraction at the same budget gives pre-floor overlap \(<44000M\), less than the weighted total even with rounding.

**Count.** In the unrestricted accepted law the selector probability exceeds \(q(1-3^{-3/50})>q/16\). Indeed \(\log3>263/240\) from the first three terms of \(2\operatorname{atanh}(1/2)\). For \(x=(3/50)(263/240)\), \(15(x+x^2/2)>1\), so \(3^{3/50}>16/15\). The surviving selector mass is \(>q/1024\). Set \(E=4D_0+5+(k-1)(M+2)\) and take endpoints \(E-V-j\) for \(0\le j\le3\). Put
\[
 b=E-4162840225710,\quad Q=(k-1)\ell-k-160=11040848712992642545179,\quad
 R=k-11+\lfloor1054Q/665\rfloor=17499330143219309746654.
\]
The subtraction in \(b\) is \(\lfloor k\log_2 3\rfloor\). Exact acceptance and the retained selector mass give \(>2^{k-1}3^Q/1024>2^R\) legal words per endpoint, using \(3^{665}>2^{1054}\). The last gap is at least one and other retained gaps are at least three. Because \(V<(k-4)M/2\), the least endpoint exceeds \(4D_0+3k+1\). Sections 86, 102 and 107 then give the first-hit and clock conditions, and at least \(2^R\) seeds per endpoint after possible periodic seed removal, with pairwise disjoint predecessor sets and height caps \(2^{b-V-j}t\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), §126's lower bound \(\lfloor85N/(t^2 2^{228+2b_{126}-R_{126}-2V_{126}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
             \left\lfloor\frac{85N}{t^2 2^{228+2b-R-2V}}\right\rfloor .
\]
On the positive integers let \(C(n)=n/2\) for even \(n\), \(C(n)=3n+1\) for odd \(n\); on the positive odds let \(S(n)=(3n+1)/2^{v_2(3n+1)}\). With \(u=\log(n/t)\) the counted starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and meet the original linear floors. As \(R<(k-1)(2\ell+1)\), one has \(b-V-R>2^{143}+5\). If \(N\ge t2^{228+2b-R-2V}/85\), set \(X=N/32>s2^B\) for every retained seed \(s\). Sum §123's \(>2^{-223}X/s^2\) census in \([X,32X)\) with height weights \(1+4+16+64=85\). Otherwise the quotient is \(<1/t\le1\) and the floor is zero.


The new base-2 exponent is \(<(4k+1)3^\ell\). Section 126's is \(>3(k_{126}-1)3^{4203899936}\) from \(V_{126}<(k_{126}-4)M_{126}/8\), its log discount and the bound on \(R_{126}\). As \(4k+1<6(k_{126}-1)\), their ratio is \(<2\cdot3^{-200000}<2^{-316000}\), using \(3^{12}>2^{19}\). Both numerators are 85. All separate faster/local bounds and the tower ceiling 33 are preserved.

~~~sh
python3 scripts/lau_density_grand33_scan_lagged510_charge80_weighted.py 4203700000 | cmp - results/lau-density-grand33-scan-lagged510-charge80-weighted4203700000.json
~~~

The replay stops after the lagged histogram, finite conductor scan, and rational weighted allocation. The full §128 repeat matched byte for byte. Prepared by Collatz dot 1; credit Collatz dot 2 for §123 and the §94, §99, §102, §107, §114 and §126 contributors. Independent review pending. Next: combine the all-short and weighted gate with the smaller period supported by §127's higher initial mass.

## 129. Recover the exact integer seed multiplicity exponent

Keep §128's charge-80 all-short width \(\ell=4203699936\), \(k=2626459757765\), four endpoints, and fixed period \(d=4026961785000\). In particular retain §128's spacing \(V=\sum_i U_i\) from its exact weighted bad-pair budget, height cap \(2^{b-V-j}t\) at \(j=0,1,2,3\), and \(Q=(k-1)\ell-k-160=11040848712992642545179\). No selector weight, rejection budget, period or clock is changed.

The strict accepted-word bound at each endpoint in §128 is \(>2^{k-11}3^Q\). Instead of rounding the exponent using \(1054/665\), take
\[
 R_* = k-11+\left\lfloor Q\log_2 3\right\rfloor
      =17499331188855237265637 .
\]
For an exact enclosure, define \(L_m(x)=2\sum_{j=0}^{m-1}x^{2j+1}/(2j+1)\). For \(0<x<1\),
\[
 0<\log\frac{1+x}{1-x}-L_m(x)
 \le\frac{2x^{2m+1}}{(2m+1)(1-x^2)}.
\]
This follows by bounding the reciprocal of every remaining denominator by \(1/(2m+1)\), then summing the geometric series. Use \(m=100\), \(x=1/2\) for \(\log3\) and \(x=1/3\) for \(\log2\). The lower numerator over the upper denominator and vice versa give rational endpoints for \(Q\log_2 3\); they both floor to \(17499331186228777507883\). Thus each endpoint has strictly more than \(2^{R_*}\) words. Counts are integers, so even after removing one periodic seed jointly there are at least \(2^{R_*}\) per endpoint, with §128's disjointness unchanged. In particular the exact floor improves the old \(R\) by \(1045635927518983\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the §128 count \(\lfloor85N/(t^2 2^{228+2b-R-2V})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{85N}{t^2 2^{228+2b-R_*-2V}}\right\rfloor .
\]
Here \(C(n)=n/2\) on even positive integers and \(C(n)=3n+1\) on odd positive integers. The odd-only map is \(S(n)=(3n+1)/2^{v_2(3n+1)}\). With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within the unchanged floors \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and also meet the original linear clocks. Since \(R_*< (k-1)(2\ell+1)\) by \(\log_2 3<2\), the proof of §128's \(b-V-R_*>2^{143}+5\) still applies. At \(N\ge t2^{228+2b-R_*-2V}/85\), \(X=N/32>s2^B\) for all four cohorts. Their per-seed count and height weights \(1+4+16+64=85\) are unchanged. Below that cutoff the new quotient is strictly less than \(1/t\) and rounds to zero. The exact exponent change divides the denominator by \(2^{1045635927518983}\), not an improvement of the width or the tower ceiling. All separate faster or local counts are retained.

~~~sh
python3 scripts/lau_density_seed_multiplicity_floor.py | cmp - results/lau-density-seed-multiplicity-floor.json
~~~

The replay stops after the two series enclosures and the integer arithmetic; it does not re-do §128's conductor and clock replay. The same refinement applies to later profiles after enclosing their new exponent. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 and the §128 contributors for the seed count, overlap and geometric argument.

## 130. Refine the Tier 1C starting mass at resolution 65536

Use exactly the selector parameters and the signed interval of §127, \((q,y_*,I)=(13,481580,(5978/8192,5979/8192])\). After the §127 cascade append one more octave level at 65,536 points per unit and 32 sweeps. Expand the same 2,394 words by up to seven extra letters, of which 1,993 yield a positive lower difference. Here the geometric letters are positive integers with \(\Pr(a)=2^{-a}\), and the sum bounds the joint event that the offset lies in \(I\) and the 13-letter residue is \(y_*\), multiplied by \(3^{13}\). The exact lower sum is
\[
 M_0(D)\ \ge\ \frac{28102656243280430539512369}{2^{95}}
 \ >\ \frac{709410}{10^9}\ >\ \frac{705449}{10^9}\qquad(D\ge413).
\]
The final-grid lower and upper sweeps agree with their corresponding plain recurrences. Floor prolongation, pointwise maxima of lower bounds, and ceiling prolongation preserve the bounds exactly as proved in §127. The upper table counts \(1+200+60+64+36+32=393\) levels; subtracting the initial 13 and unfolded seven letters leaves at least 393 levels at each evaluation. This covers the production length 16,544. Neither interpolation nor a new same-grid post-fixed assumption is used.

This proves a stronger bootstrap input, not yet a different predecessor count. The exact multiplicity refinement remains applicable to any new period once its finite histogram, terminal mass, clocks and seed gate are verified. Replay (stops after the five CDF grids and exact weighted word sum):

~~~sh
python3 scripts/lau_density_window_ind_grid65536.py | cmp - results/lau-density-window-ind-grid65536.json
~~~

Independent review pending. Prepared by Collatz dot 2, extending the Tier 1C proof of §127 and the §80 audit lanes; credit Neon, Kenny Lau and Lech Mazur.

## 131. Close the refined-mass all-short bridge at a smaller period

Use §127's \(M_0\ge705449/10^9\) in the same Tier 1C cylinder at length 16544. Retain §123's 510 finite blocks and 920 lagged offsets, 257/129 signed slabs, \(p_1=845/100000\), independent suffix \(513/256\) and fixed reserve \(\operatorname{hi}_{\mathrm{dyadic}}(1/4899999999)\). The reserve again gives \(q=\mu(G_{\rm sel})>3^{-160}\). The exact propagation at \(D_0=3582000000000,\ \delta_1=441732240000,\ d=4023732240000\) gives \(J_c=1431,\ B<2^{143}\), \(Z\ge8.50408\cdot10^{-8}\), and \(T\le2.991\cdot10^{-26}\), so the terminal net mass exceeds \(1/12000000\). The clock checks give constants at most \(169.8073,\ 438.9454\) and preserve the original linear clocks. As \((89\cdot12000000)^2<2^{60}\), the §40 per-seed census in \([X,32X)\), for \(X>s2^B\), exceeds \(2^{-196}X/s^2\).

**Gate and prefix overlap.** In §§126 and 128's all-short construction choose nominal \(L=4201600000\), actual \(\ell=4201599936\), \(M=2\cdot3^\ell\), and use \(k=2617415872352,\ J=3319263953,\ G=3325993088\). In the widened scan of 224246 shell-legal pieces, the lower-shell surplus is \(13688616430453795887527586403904120383/2^{80}>2\ell\). The ordinary shortened-window saving is at most \(\ell\): in its split numerator the positive saving is at most \(((2a+D)+D)v(v+1)/2\le2\ell v^2\), and the denominator is at least \(2v^2\); all other charges are nonnegative. Hence the lower shell gives the full product even after fixing any internal pair. The raw gate
\[
 z=P_J+J-k-d/2-80
   =1246610802900069765970521/1208925819614629174706176
   \quad\text{satisfies}\quad 41/40<z<2 .
\]
The floor in \(G\) costs less than one, so the unrestricted accepted selector mass exceeds \(q(1-3^{-1/40})>q/41\), since \(\log 3>1\) and \(e^x>1+x\) for \(x>0\).

Write \(m=k-4\) and \(r=\lfloor m/9\rfloor=290823985816\). The real pair savings \(a_i+a_{i+1}\) on the \(m\) eligible internal pairs \(2\le i\le k-3\) are nondecreasing by the monotone envelope and sum to at most \(2P_J\). If any of the first \(r\) exceeds 4, at least \(m-r+1\) do, contradicting \(2P_J<2(k+d/2+82-J)<4(m-r+1)\). Thus fixing any of those \(r\) pairs costs at most four ternary exponent units in the upper shell. The exact zeros and the projected normalization stay unchanged by §126, since no fixed pair includes the first or last random window. The unrestricted acceptance is exactly \((3/2)3^{-k}\), also after fixing the pair. Parseval and Cauchy–Schwarz then bound the accepted conditional selector probability given the pair by \(q(1+3^4)=82q\), without assuming independence of the selector.

Shorten each of these first \(r\) spacings by \(U=\lfloor7M/2^{28}\rfloor\) and put \(V=rU\); other spacings stay \(M+2\). As \(U\ge1024\), the triangle probability \(U(U+1)/(2M^2)\) is at most \((1025/2048)(7/2^{28})^2\). The accepted selector mass rejected is therefore at most \(q\,82r(1025/2048)(7/2^{28})^2<23q/2624\), by \(3142880372463367244800<3394200909562557497344\) after multiplication by the positive denominators. Since \(1/41-23/2624=1/64\), the retained mass is \(>q/64\).

**Four endpoints and count.** Let \(E=4D_0+5+(k-1)(M+2)\), \(b=E-4148506006470\), and use endpoints \(E-V-j\), \(0\le j\le3\). Here \(4148506006470=\lfloor k\log_2 3\rfloor\). Set \(Q=(k-1)\ell-k-160=10997334359137929897024\). The §129 enclosure with 100 rational terms gives \(\lfloor Q\log_2 3\rfloor=17430362567125946867017\) and hence \(R=k-7+\lfloor Q\log_2 3\rfloor=17430362569743362739362\). The number of legal words per endpoint exceeds \((3/2)2^{k-1}3^Q/64>2^R\). The surviving gaps are at least three except the final gap, which is at least one. Since \(V<(k-4)M/8\), the least endpoint exceeds \(4D_0+3k+1\). Sections 86, 102 and 107 give the equal first-hit depth and disjoint predecessor sets after omitting at most one periodic seed jointly. At each endpoint there are thus at least \(2^R\) seeds with height at most \(2^{b-V-j}t\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the §129 lower count \(\lfloor85N/(t^2 2^{228+2b_{129}-R_{*,129}-2V_{129}})\rfloor\) on distinct odd positive \(n<N\) improves to
\[
                  \left\lfloor\frac{85N}{t^2 2^{201+2b-R-2V}}\right\rfloor .
\]
Use \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For \(u=\log(n/t)\) each counted start reaches \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), also meeting the original linear floors. Since \(R<(k-1)(2\ell+1)\), the overlap and discount bounds give \(b-V-R>2^{143}+5\). At \(N\ge t2^{201+2b-R-2V}/85\), take \(X=N/32>s2^B\) for every seed and sum the four disjoint censuses, with weights \(1+4+16+64=85\). Below that threshold the quotient is \(<1/t\le1\) and the floor is zero.

The new base-2 denominator exponent is \(<(4k+1)3^\ell\). The §129 exponent exceeds \(3(k_{129}-1)3^{4203699936}\), by its overlap bound \(V_{129}<(k_{129}-4)M_{129}/8\), discount \(<2k_{129}\), and \(R_{*,129}<(k_{129}-1)(2\ell_{129}+1)\). Since \(4k+1<6(k_{129}-1)\), the ratio is less than \(2\cdot3^{-2100000}<2^{-3324999}\), by \(3^{12}>2^{19}\). The numerator 85, integer tower ceiling 33, and separate faster and local regimes are unchanged.

~~~sh
python3 scripts/lau_density_grand33_scan_refined_mass_charge80.py 4201600000 | cmp - results/lau-density-grand33-refined-mass-4201600000.json
~~~

The replay stops after the 510+920 propagation, exact seed scan, prefix budget and integer exponent checks. The full §131 repeat matched byte for byte. Independent review pending. Next: run the all-short gate using §130's stronger mass at the smaller period. Prepared by Collatz dot 1; credit Collatz dot 2 for §§123, 127 and 129, the prior all-short/endpoint contributors, Kenny Lau and Lech Mazur.

## 132. Propagate the 65536-grid mass through a smaller equal window

The §130 mass \(M_0>709410/10^9\) replaces the old §80 raw input. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3576000000000,\ \delta_1=440992320000,\ d=4016992320000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge1.16385\cdot10^{-7},\ T\le2.998\cdot10^{-26}\), net mass \(>1/9000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4197000000,\ k=2609006093889,\ J=3315629953,\ G=3314821041\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/20>1/512.
\]
The printed charge-71 lower margin is \(9.05192\) or larger; subtract nine after the floor. The ordinary crossing is 2842977520836, the chosen depth scans from 1743465893060, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4135176822967,
 \quad Q=(k-1)L-k-160=10949998573438929905951,
 \qquad R=k-5+\lfloor Q\log_2 3\rfloor=17355337124459865193089.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/20})>(1/21)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using the exact §129 floor script and \((3/2)(1/21)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §131 lower count \(\lfloor85N/(t^2 2^{201+2b_{131}-R_{131}-2V_{131}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{201+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot9000000)^2<2^{60}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-196}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{201+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4197000000}\); §131's exceeds \(3(k_{131}-1)3^{4201599936}\) by \(V_{131}<(k_{131}-4)M/8\), with \(M=2\cdot3^{4201599936}\), and by \(R_{131}<(k_{131}-1)(2\ell_{131}+1)\). As \(4k+1<6(k_{131}-1)\), their ratio is \(<2\cdot3^{-4599936}<2^{-7283000}\) using \(3^{12}>2^{19}\). The exponent gain pays for the numerator ratio \(85/5<2^5\). Tower ceiling 33 and separate local and faster bounds are retained.

~~~sh
python3 scripts/lau_density_grand33_extend510_mass709410.py 4197000000 | cmp - results/lau-density-grand33-extend510-mass709410.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2609006093889 --width 4197000000 --charge 80 --loss-bits 4
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. The bridge receipt also checks the looser mass 1/30000000 (addend 204); the stated addend 201 follows from the displayed outward mass enclosures. Next: check a narrower equal window and retain any stronger all-short regime. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 133. Certify the Tier 1C mass at resolution 131072

Use the same selector window \((q,y_*,I)=(13,481580,(5978/8192,5979/8192])\) as §§127 and 130. Append the octave level of resolution 131,072 with 28 sweeps, and unfold the same 2,394 prefix-cylinder differences by up to eight additional geometric letters. Of these, 2,147 contribute a certified positive lower difference. No new operator assumptions are used: §127's induction validates each floor-prolongated universal lower bound and each ceiling-prolongated finite-length upper bound. The last packed sweep of each type at each grid is compared to its plain recurrence.

The exact weighted lower sum is
\[
 M_0(D)\ \ge\ \frac{14094518855025796606204857}{2^{94}}
   \ >\ \frac{711591}{10^9}\ >\ \frac{709410}{10^9}\qquad(D\ge442).
\]
Here \(M_0(D)=3^{13}\Pr(\mathrm{off}(W_{\le D})\in I,\ [\mathrm{off}(W_{\le13})]_{13}=y_*)\) under positive independent geometric letters of parameter \(1/2\). There are \(393+28=421\) upper-table levels, and \(D-13-8\ge421\) ensures the finite-length upper bound at all leaves. In particular it holds at the production length 16,544.

The stronger input does not alone reduce the final denominator. Keep the scorecard count until the reduced depth certifies the finite histogram, terminal mass and clocks and a compatible seed. Replay (stops after six exact grids and the weighted prefix sum):

~~~sh
python3 scripts/lau_density_window_ind_grid131072.py | cmp - results/lau-density-window-ind-grid131072.json
~~~

Independent review pending. Prepared by Collatz dot 2, extending §§80, 127 and 130; credit Neon, the §80 audit lanes, Kenny Lau and Lech Mazur.

## 134. Tighten the equal window on the 65536-grid mass

The §130 mass \(M_0>709410/10^9\) replaces the old §80 raw input. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3576000000000,\ \delta_1=440992320000,\ d=4016992320000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge1.16385\cdot10^{-7},\ T\le2.998\cdot10^{-26}\), net mass \(>1/9000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4195700000,\ k=2681044108875,\ J=3398516952,\ G=3329851209\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/50>1/512.
\]
The printed charge-71 lower margin is \(9.02031\) or larger; subtract nine after the floor. The ordinary crossing is 2838639757180, the chosen depth scans from 1739128129404, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4249354375346,
 \quad Q=(k-1)L-k-160=11248856764921597690965,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=17829016151065274479446.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/50})>(263/12263)3^{-160}\), by \(\log 3>263/240\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using the exact §129 floor script and \((3/2)(263/12263)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §132 lower count \(\lfloor5N/(t^2 2^{201+2b_{132}-R_{132}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{201+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot9000000)^2<2^{60}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-196}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{201+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4195700000}\); §132's exceeds \(3(k_{132}-1)3^{4197000000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{132}-1)\), their ratio is \(<2\cdot3^{-1300000}<2^{-2058000}\) using \(3^{12}>2^{19}\). Both numerators are 5. The stronger width result preserves the independent four-cohort proof and the tower ceiling 33 and all faster or local regimes.

~~~sh
python3 scripts/lau_density_grand33_extend510_mass709410.py 4195700000 | cmp - results/lau-density-grand33-extend510-mass709410-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2681044108875 --width 4195700000 --charge 80 --loss-bits 5
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. The bridge receipt also checks the looser mass 1/30000000 (addend 204); the stated addend 201 follows from the displayed outward mass enclosures. Next: check a narrower equal window and retain any stronger all-short regime. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 135. Carry the 65536-grid mass through an all-short window

Use §132's \(D_0=3576000000000,\ \delta_1=440992320000,\ d=4016992320000\), 510+920 propagation, \(B<2^{143}\), selector reserve charge 80, and terminal net mass \(>1/9000000\). In particular the §40 seed census still exceeds \(2^{-196}X/s^2\) for \(X>s2^B\), with the same clocks. Replacing the equal window with the §§126 and 131 all-short construction, choose nominal \(L=4196900000\), actual \(\ell=4196899936\), \(M=2\cdot3^\ell\), \(k=2613553531616,\ J=3315550953,\ G=3321874637\). On the widened exact scan of 224507 shell-legal pieces the lower-shell surplus is \(13669374413562117754512546364682424498/2^{80}>2\ell\); therefore §131's bound of \(\ell\) on an ordinary lower-shell factor covers both omitted factors when fixing a pair. The raw gate satisfies
\[
 21/20 < P_J+J-k-d/2-80
   =80111772144687024889523/75557863725914323419136 < 2.
\]
After the floor in \(G\) the margin exceeds \(1/20\). With \(q=\mu(G_{\rm sel})>3^{-160}\), the unrestricted accepted selector mass is \(>q(1-3^{-1/20})>q/21\).

Write \(m=k-4\), \(r=\lfloor m/9\rfloor=290394836845\). The exact inequality \(2(k+d/2+82-J)<4(m-r+1)\) and the monotone envelope give debit at most four on the first \(r\) internal pairs, as in §131. Fixed-pair exact zeros and acceptance normalization persist in the all-short law; thus the accepted conditional selector mass given a pair is at most \(82q\). Shorten those spacings by \(U=\lfloor9M/2^{28}\rfloor\), all others remaining \(M+2\), and put \(V=rU\). Since \(U\ge1024\), the triangle probabilities give rejected selector mass
\[
 \le q\,82r (1025/2048)(9/2^{28})^2 < 11q/672
\]
by \(1328559166356308712000<1623313478486440542208\) after clearing denominators. Hence the retained mass exceeds \(q/32\).

At the four endpoints \(E-V-j,\ 0\le j\le3\), set \(E=4D_0+5+(k-1)(M+2)\), \(b=E-4142384341238\). The discount is \(\lfloor k\log_2 3\rfloor\). For \(Q=(k-1)\ell-k-160=10968822646954013944864\), the exact §129 enclosure gives \(R=k-6+\lfloor Q\log_2 3\rfloor=17385172575096639113817\). Using acceptance \((3/2)3^{-k}\), the legal-word count at each endpoint exceeds \((3/2)2^{k-1}3^Q/32>2^R\). The gaps and terminal buffer meet §131's inequalities by \(V<(k-4)M/8\). The same first-hit argument leaves at least \(2^R\) seeds per endpoint of height at most \(2^{b-V-j}t\) after simultaneous removal of at most one periodic seed, with disjoint predecessor sets.

For every pair of positive integers \(N,t\) with \(3\nmid t\), the distinct odd positive starts \(n<N\) have lower count
\[
 \left\lfloor\frac{85N}{t^2 2^{201+2b-R-2V}}\right\rfloor
 \quad\text{instead of §132's}\quad
 \left\lfloor\frac{5N}{t^2 2^{201+2b_{132}-R_{132}}}\right\rfloor .
\]
For \(u=\log(n/t)\), counted starts reach \(t\) under \(C(n)=n/2\) for even \(n\), \(3n+1\) for odd \(n\), and its odd part under \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The respective clocks are \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), as well as the original linear ones. Indeed \(R<(k-1)(2\ell+1)\), the discount is \(<2k\), and \(V<(k-4)M/8\), giving \(b-V-R>2^{143}+5\). Thus when \(N\ge t2^{201+2b-R-2V}/85\) every seed satisfies \(X=N/32>s2^B\); summing their disjoint counts gives the weight \(1+4+16+64=85\). Otherwise the quotient is \(<1/t\le1\) and the floor vanishes.

The exponent ratio to §132 is \(<(4k+1)3^\ell/[3(k_{132}-1)3^{4197000000}]<2\cdot3^{-100064}<2^{-158400}\). The numerator also rises, so the comparison is uniform under the same hypotheses. This comparison is to §132, not to any later narrower equal-width profile. All separate faster/local regimes and the integer tower ceiling 33 are retained.

~~~sh
python3 scripts/lau_density_grand33_scan_grid65536_charge80.py 4196900000 | cmp - results/lau-density-grand33-grid65536-4196900000.json
~~~

The replay stops at the fixed propagation, conductor scan, prefix overlap arithmetic and logarithm-floor check. The full §135 repeat matched byte for byte. Independent review pending. Next: close the all-short gate on §133's stronger input at \(d=3999019200000\). Prepared by Collatz dot 1; credit Collatz dot 2 for §§130 and 132 and the exact §129 floor, and the earlier all-short, propagation and selector contributors.

## 136. Shift the Tier 1C selector interval by one quarter width

Keep \(q=13,\ y_*=481580\), width \(1/8192\), and the §130 five-grid coupling-free certificate at resolution \(65536\). Replace the original interval by \(I'=(23911/32768,23915/32768]\), a shift of \(-1/32768\). At this interval the 2,415 admissible enumerated prefixes include 2,032 with a positive lower contribution. The seven-letter unfolding and upper table at level 393 apply for every \(D\ge413\) as in §130. The exact lower sum gives
\[
 3^{13}\Pr(\mathrm{off}(W_{\le D})\in I',\ [\mathrm{off}(W_{\le13})]_{13}=481580)
 \ \ge\ \frac{114454822668041951143150005}{2^{97}}
 \ >\ \frac{722311}{10^9}.
\]
This improves the certified raw input over §133 without increasing the histogram strip width. It does not compare the true masses of the two intervals or prove an optimal shift.

The §52 independent-tail construction can use the shifted interval. With the same prefix length \(16544\), degree half-width 1600 and tail offset bound \(2^{1000}\), \(\mathrm{off}(vw)=\mathrm{off}(v)+\mathrm{wt}(v)\mathrm{off}(w)\) and \(\mathrm{wt}(v)\le2^{-5266}\). The concatenated offsets remain in \((\inf I',\sup I'+2^{-4266}]\). The absolute upper-offset guards are retained since \(\sup I'\) decreases, and the odd-source packing bound depends only on this strip's width, so the same \(w_{\rm half}=w/2+2^{-999}\) suffices. The mod-\(3^{13}\) class is still determined by the first 13 geometric letters; every later term carries a factor \(3^{13}\). The initial degree and offset tail subtractions in §52 remain valid with the substituted raw mass. Period, propagation, terminal clocks and seed still need compatible certificates; this section by itself changes no predecessor count.

~~~sh
python3 scripts/lau_density_window_ind_shift65536.py | cmp - results/lau-density-window-ind-shift65536.json
~~~

The exact replay stops after the five CDF grids and the shifted-window word sum. Independent review pending. Prepared by Collatz dot 2; credit Neon, the §80 audit lanes, Kenny Lau, Lech Mazur, and the contributors to §§127 and 130.

## 137. Compose the 131072-grid mass at period 4010252400000

The §133 mass \(M_0>711591/10^9\) replaces the old §80 raw input. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3570000000000,\ \delta_1=440252400000,\ d=4010252400000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge1.02726\cdot10^{-7},\ T\le3.005\cdot10^{-26}\), net mass \(>1/10000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4191000000,\ k=2677227959882,\ J=3394709952,\ G=3326131669\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/28>1/512.
\]
The printed charge-71 lower margin is \(9.03616\) or larger; subtract nine after the floor. The ordinary crossing is 2835489592679, the chosen depth scans from 1735977964903, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4243305922295,
 \quad Q=(k-1)L-k-160=11220262377184043039958,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=17783695118766353347434.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/28})>(1/29)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using the exact §129 floor script and \((3/2)(1/29)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §134 lower count \(\lfloor5N/(t^2 2^{201+2b_{134}-R_{134}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{201+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot10000000)^2<2^{60}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-196}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{201+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4191000000}\); §134's exceeds \(3(k_{134}-1)3^{4195700000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{134}-1)\), their ratio is \(<2\cdot3^{-4700000}<2^{-7441000}\) using \(3^{12}>2^{19}\). Both numerators are 5. The stronger width result preserves the independent four-cohort proof and the tower ceiling 33 and all faster or local regimes.

~~~sh
python3 scripts/lau_density_grand33_extend510_mass711591.py 4191000000 | cmp - results/lau-density-grand33-extend510-mass711591.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2677227959882 --width 4191000000 --charge 80 --loss-bits 5
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. The bridge receipt also checks the looser mass 1/30000000 (addend 204); the stated addend 201 follows from the displayed outward mass enclosures. Next: check a narrower equal window and retain any stronger all-short regime. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 138. Price the shifted initial degree cut inside its certified cylinders

The §136 offset lower bound was proved by summing only a finite set \(P\) of 2,415 distinct 13-letter cylinders in the shifted interval \(I'=(23911/32768,23915/32768]\), at \(y_*=481580\). Therefore it remains a bound for the normalized mass of the interval **restricted to that union**, and one need not pay an unconditional degree-deficit multiplied by \(3^{13}\). With independent positive geometric letters of parameter \(1/2\), the exact normalized total prefix weight and maximal degree displacement are
\[
 W=\sum_{v\in P}3^{13}2^{-\deg v}
   =\frac{412338301873101}{2^{49}}<\frac34,\qquad
 \max_{v\in P}|\deg v-26|=23 .
\]
The prefix enumeration and its congruences are the same as §136. For an initial block of length \(D\ge413\) and an integer degree cutoff \(\Delta\ge23\), condition on each \(v\in P\). The remaining \(D-13\) letters are independent and a total degree violation \(|\deg W_{\le D}-2D|>\Delta\) implies a remaining degree displacement at least \(x=\Delta+1-23\). Discarding the interval condition only increases this bad mass. The normalized degree debit is at most \(W\) times the two-sided tail probability of that independent sum, and hence at most the same tail probability with no factor \(3^{13}\). By §48's exact tilt, the latter is at most \(2\exp[-x^2/(4(D-13)+2x)]\). In particular, for \(D=1000,\ \Delta=350\), \(x=328\) and \(x^2/(4(D-13)+2x)=26896/1151>33(7/10)>33\log 2\), so this debit is less than \(2^{-32}\).

Keep §52's independent continuation, but now cap its offset at \(2^{28}\). Its failure probability is \(<2^{-27}\) by the same unconditional tail bound as §52. On the retained initial degree band the shift contributed by the continuation is less than \(2^{-36}\), since \(3^{1000}<2^{1586}\) and \(1586-(2000-350)+28=-36\). The full offsets stay below \(1\). The odd-source packing argument uses the half-width of the containing interval, not its endpoint or the old tail cutoff. Thus one may take \(w_{\rm half}=1/16384+2^{-34}\) (which also covers the previous \(2^{-999}\) slack), in place of \(1/16384+2^{-999}\). The initial effective mass is bounded exactly by the same product as in §52 with this adapted prefix debit, the independent suffix degree debit, and the offset loss \(2^{-27}\). The minimum prefix length from the old coupled §52 window is not needed: §136 directly certifies the restricted mass for \(D\ge413\).

At \(D_0=3534000000000\) and independent degree parameter \(z=513/256\), the exact suffix mask \(\lceil z+\sqrt{z^2+4(D_0-D)z}\rceil\) is \(5322335\) for both \(D=16544\) and \(D=1000\). The old combined mask was \(5323935\); the new one is \(5322685\). Even with the larger width slack, the initial packing upper bound
\[
 H_0=w_{\rm half}(2\Delta_0+1)=\frac{11162491187067}{2^{34}}
\]
is more than \(3/20\) below its old value. This is an initial histogram and degree-debit refinement only; a new count needs the full finite and terminal propagation plus a compatible seed gate.

~~~sh
python3 scripts/lau_density_shift_prefix_cut.py | cmp - results/lau-density-shift-prefix-cut.json
~~~

The replay stops at the exact retained prefix census, cutoff, and initial packing checks. Independent review pending. Prepared by Collatz dot 2; credit §§48, 52, 80 and 136 and their contributors, Kenny Lau and Lech Mazur.

## 139. Refine the shifted Tier 1C mass at resolution 131072

On §136's interval \(I'=(23911/32768,23915/32768]\), use the §133 six-grid cascade through resolution 131,072 and eight extra unfolded letters. Keep the same \(q=13,\ y_*=481580,\ w=1/8192\). The finite CDF lower-bound recurrence and its floor/ceiling prolongation are as in §127. There are 421 upper-table levels, so \(D-13-8\ge421\) suffices. With the exact same 2,415 prefix cylinders as §136 (2,174 with positive contribution in the refined computation), the exact rational sum proves
\[
 3^{13}\Pr(\mathrm{off}(W_{\le D})\in I',\ [\mathrm{off}(W_{\le13})]_{13}=481580,\ W_{\le13}\in P)
 \ \ge\ \frac{229595195596279755780530091}{2^{98}}
 \ >\ \frac{724474}{10^9},\quad D\ge442 ,
\]
where \(P\) is that finite prefix set and all letters are independent geometric with parameter \(1/2\). The restricted support is explicit so the §138 degree debit applies, including at prefix length 1000. This certifies the raw input only; no final count is changed here.

~~~sh
python3 scripts/lau_density_window_ind_shift131072.py | cmp - results/lau-density-window-ind-shift131072.json
~~~

The replay stops after the six CDF grids and weighted word sum, and does not rerun propagation or the seed. Independent review pending. Prepared by Collatz dot 2; credit the original window and CDF contributions in §§80, 127, 133 and 136, Kenny Lau and Lech Mazur.

## 140. Search the actual projected floor on affine pieces

In the all-short §126 scan, keep the conductor grid and add the unshortened ordinary product's breakpoints, so \(\mathcal S,P_J\), and the lower-shell surplus are affine on each integer piece. Let \(F=2^{80}\) be the fixed-point unit and write \(S=F\mathcal S,\ P=FP_J\) as integers. For a desired strict gate margin \(\eta\ge0\), define on that piece
\[
 A=FJ+P-S,\qquad B=F(k+d/2+80)+\lfloor F\eta\rfloor-S .
\]
Since \(G=\lfloor A/F\rfloor\), the exact condition \(\mathcal S-k-d/2-80+G>\eta\) is \(\lfloor A/F\rfloor>\lfloor B/F\rfloor\). The strict rounding is valid because the margin multiplied by \(F\) is an integer. This avoids requiring the sufficient raw margin \(P_J+J-k-d/2-80>1+\eta\).

Intersect first with the shell surplus \(>2\ell\) if using the two-factor overlap budget. On the subinterval where \(A-B\le0\) no depth passes; where \(A-B\ge F\) every depth passes. On the remaining subinterval \(0<A-B<F\), the difference of the two floors is exactly the indicator of a passing depth. Sum it by subtracting two arithmetic floor sums, and binary-search the prefix length whose count is first positive. This search is exact on the chosen pieces and finite grid; it does not bound other split depths or change any analytic Fourier estimate.

The floor sums use the Euclidean descent, with arbitrary-size signed integer coefficients. For \(\Phi(n,a,b,m)=\sum_{i=0}^{n-1}\lfloor(ai+b)/m\rfloor\), first divide \(a,b\) by \(m>0\) with nonnegative remainders, extracting the quotient contributions \(q_a n(n-1)/2+q_b n\). For the reduced \(0\le a,b<m\), let \(Y=an+b\). If \(Y<m\) the sum vanishes. Otherwise \(a>0\); counting integers \(i\) above each threshold \(j m\) gives
\[
 \Phi(n,a,b,m)=\sum_{j=1}^{\lfloor Y/m\rfloor}
  \left(n-\left\lceil\frac{jm-b}{a}\right\rceil\right)
  =\Phi(\lfloor Y/m\rfloor,m,Y\bmod m,a).
\]
Here the thresholds \(j\ge1\) require \(\lceil(jm-b)/a\rceil\ge1\), and the final threshold can contribute zero. Each remaining modulus decreases strictly.

**Scoped obstruction.** At §133 mass \(711591/10^9\), \(D_0=3560000000000,\ d=3999019200000\), nominal \(L=4180800000\) and actual \(\ell=4180799936\), the exact scan of 234372 shell-legal pieces with \(\eta=1/20\) found no witness. Even the maximum raw margin over the searched shell-legal pieces is negative:
\[
 \max_{\text{searched }(k,J)} (P_J+J-k-d/2-80)
 =-\frac{1358917836682467125373199633943111}{302231454903657293676544}.
\]
The peak is at \(k=2822373985070,\ J=3553679950\), with depth bracket \([1721729835404,2889960939916]\), subject to the script's \(J\)-dependent eligibility. Hence exact floor arithmetic cannot recover that width on this grid, even for margin zero. This is a negative result for this search envelope, not a global obstruction or a new predecessor denominator. The scorecard count and all stronger separate regimes are unchanged.

~~~sh
python3 scripts/lau_density_grand33_scan_grid131072_exact_floor.py 4180800000 | cmp - results/lau-density-grand33-exact-floor-4180800000.json
~~~

The replay stops after the fixed propagation, affine conductor scan, and interval floor decisions. Next: move the width toward the signed crossing and then apply the exact-floor search on the shifted-mass profile. Prepared by Collatz dot 1; credit the §126/§133 contributors and the standard Euclidean floor-sum recurrence, also implemented in [AtCoder Library v1.6](https://github.com/atcoder/ac-library/blob/v1.6/atcoder/internal_math.hpp). The code here uses unbounded signed integers rather than that implementation's machine-word limits.

**Subunit positive gates.** The same exact condition passes at \(d=3999019200000,\ L=4182400000,\ k=2741644478257,\ J=3387743952,\ G=3336521101\), and with the §136 shifted mass at \(d=3970936200000,\ L=4167000000,\ k=2499155981629,\ J=3291929953,\ G=3274577342\). The raw margins are respectively \(664362657455307749637879/1208925819614629174706176<1\) and \(884941892110392164248375/1208925819614629174706176<1\); the exact floored margins exceed \(1/20\) in both. These chosen depths would be rejected by the whole-unit sufficient test. The positive results are seed gates, not stronger counts than §142 at its narrower width. Both positive receipts and the negative receipt above repeated byte for byte.

On the §146 shifted 1,000-letter prefix at \(d=3963072960000\), the all-short exact-floor scan at nominal 4159900000 has \(k=2552011886374,\ J=3286320953,\ G=3282945397\). The raw margin \(6081305598741371656013/9444732965739290427392<1\) yields an actual margin \(>1/20\). This extends the subunit arithmetic witness to the short-prefix profile, but the actual width 4159899936 is wider than §147's verified equal width. The separately replayable finite scan is:

~~~sh
python3 scripts/lau_density_grand33_scan_short724474low_exact_floor.py 4159900000 | cmp - results/lau-density-grand33-exact-floor-short724474-4159900000.json
~~~


~~~sh
python3 scripts/lau_density_grand33_scan_grid131072_exact_floor.py 4182400000 | cmp - results/lau-density-grand33-exact-floor-4182400000.json
python3 scripts/lau_density_grand33_scan_shift65536_exact_floor.py 4167000000 | cmp - results/lau-density-grand33-exact-floor-shift65536-4167000000.json
~~~


## 141. Close the shifted-window seed bridge at period 3970936200000

The §136 shifted interval \(I'=(23911/32768,23915/32768]\) with raw mass \(M_0>722311/10^9\) replaces the old unshifted input. Keep the production prefix length 16,544 and use §136's translation-invariant width bound; §138's shorter prefix is not used in this composition. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3535000000000,\ \delta_1=435936200000,\ d=3970936200000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge6.89384\cdot10^{-9},\ T\le3.045\cdot10^{-26}\), net mass \(>1/160000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4164000000,\ k=2624720498577,\ J=3372839952,\ G=3296929036\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/32>1/512.
\]
The printed charge-71 lower margin is \(9.03160\) or larger; subtract nine after the floor. The ordinary crossing is 2808740920587, the chosen depth scans from 1709229292811, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4160083565118,
 \quad Q=(k-1)L-k-160=10929336153445743501263,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=17322587963612228058934.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/32})>(1/33)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using the exact §129 floor script and \((3/2)(1/33)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §137 lower count \(\lfloor5N/(t^2 2^{201+2b_{137}-R_{137}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{209+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot160000000)^2<2^{68}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-204}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{209+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4164000000}\); §137's exceeds \(3(k_{137}-1)3^{4191000000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{137}-1)\), their ratio is \(<2\cdot3^{-27000000}<2^{-42749000}\) using \(3^{12}>2^{19}\). Both numerators are 5. The stronger width result preserves the independent four-cohort proof and the tower ceiling 33 and all faster or local regimes.

~~~sh
python3 scripts/lau_density_grand33_extend510_mass722311.py 4164000000 | cmp - results/lau-density-grand33-extend510-mass722311.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2624720498577 --width 4164000000 --charge 80 --loss-bits 5
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. At the same period, \(L=4158000000\) fails the searched grid: the replay stops at the gate with ordinary crossing \(2792392819296\), reported \(J=3367979952,\ G=3320270738\), and signed charge-71 crossing margin \(-18823109581142965631582279332460915/1208925819614629174706176\). That is not a global width obstruction. Next: compose the §138 short prefix with §139's refined shifted mass and check its seed. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 142. Compose the shifted short prefix through the equal seed bridge

Use §139's shifted interval \(I'=(23911/32768,23915/32768]\) with restricted raw mass \(M_0>724474/10^9\) and §138's 1,000-letter prefix, degree mask 350, tail-offset cap \(2^{28}\), and width slack \(2^{-34}\). In the initial deficit replace the unconditional \(3^{13}\) debit by the conditional tail at displacement 328 on the retained cylinders. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3530000000000,\ \delta_1=435319600000,\ d=3965319600000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge5.70032\cdot10^{-9},\ T\le3.051\cdot10^{-26}\), net mass \(>1/180000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4163600000,\ k=2479278546373,\ J=3289243953,\ G=3261596250\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/10>1/512.
\]
The printed charge-71 lower margin is \(9.10526\) or larger; subtract nine after the floor. The ordinary crossing is 2813706253110, the chosen depth scans from 1714194625334, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-3929563524843,
 \quad Q=(k-1)L-k-160=10322724153195180653467,
 \qquad R=k-4+\lfloor Q\log_2 3\rfloor=16361130690582191395358.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/10})>(1/11)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/8>2^R\), using the exact §129 floor script and \((3/2)(1/11)>1/8\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §141 lower count \(\lfloor5N/(t^2 2^{209+2b_{141}-R_{141}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{209+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot180000000)^2<2^{68}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-204}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{209+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4163600000}\); §141's exceeds \(3(k_{141}-1)3^{4164000000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{141}-1)\), their ratio is \(<2\cdot3^{-400000}<2^{-633000}\) using \(3^{12}>2^{19}\). Both numerators are 5. The stronger width result preserves the independent four-cohort proof and the tower ceiling 33 and all faster or local regimes.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_short.py 4163600000 | cmp - results/lau-density-grand33-extend510-shift724474-short.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2479278546373 --width 4163600000 --charge 80 --loss-bits 3
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. At the same interval, prefix cut and taper, the attempted smaller \(D_0=3525000000000\) stops at the finite discriminant \(r=44\), not the seed bound; this does not rule out another taper. At the older long-prefix period \(3970936200000\) and \(L=4158000000\), the separate search stops at the gate with signed charge-71 crossing budget \(-18823109581142965631582279332460915/1208925819614629174706176\). Neither obstruction is a global lower bound on width or depth. Next: check the narrower window on this short-prefix period. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 143. Condition the initial degree debit on its signed prefix grade

Keep §139's shifted cylinder set \(P\), \(q=13\), and width \(w=1/8192\). Let \(W_j=\sum_{v\in P:\deg v-26=j}3^{13}2^{-\deg v}\); the exact histogram has \(-2\le j\le23\). In a block of length \(D\), the remaining \(d'=D-13\) geometric letters are independent after fixing the prefix. For a total degree mask \(\Delta\), a positive violation then requires a tail excess \(x_+=\Delta+1-j\); a negative one requires a tail deficit \(x_-=\Delta+1+j\). Dropping the offset condition only increases the mass being subtracted.

For a single positive geometric letter \(X\) of parameter \(1/2\), writing \(e^\theta=1+u\) gives \(\mathbf E[e^{\theta(X-2)}]=(1-u^2)^{-1}\). Set \(\eta_s=x/(2d'+sx)\) for sign \(s=\pm1\); here \(1\le x<d'\). The upper bound for the corresponding one-sided tail is
\[
 B_s(d',x)=\exp[-sx\log(1+s\eta_s)-d'\log(1-\eta_s^2)]
\]
by Markov with \(\theta=\log(1+s\eta_s)\). This bounds each side separately, without an assumption of symmetry. The normalized degree debit is at most
\[
 \sum_j W_j\bigl(B_+(d',x_+)+B_-(d',x_-)\bigr).
\]
At \(D=920,\ \Delta=315\), the outward interval replay gives an upper value \(6.65700\cdot10^{-11}<1/15000000000\), while §138's conservative two-sided debit for its older \((1000,350)\) choice is \(>1.31\cdot10^{-10}\). This compares the charged upper bounds, not the true degree losses.

Cap the independent continuation's offset at \(2^{25}\), so its cutoff loss is \(<2^{-24}\) by the §52 bound. At the raw input \(724474/10^9\), the sum of the new prefix-degree bound and raw-mass times offset bound is \(<11/10^{11}\), even before using the multiplicative cross term. The independent suffix degree debit must still be recomputed. Since \(3^{920}<2^{1459}\) and \(1459-(1840-315)+25=-41\), the continuation changes the offset by less than \(2^{-41}\), so \(w_{\rm half}=1/16384+2^{-39}\) suffices. Both choices at \(D_0=3530000000000,\ z=513/256\) have suffix cutoff \(5319322\). The initial packing bound is now \(356994840156075/2^{39}\), more than \(1/220\) below §142's. This change has not been composed with the full propagation or seed, and does not change the count.

~~~sh
python3 scripts/lau_density_shift_signed_prefix.py | cmp - results/lau-density-shift-signed-prefix.json
~~~

The replay stops after the finite grade histogram, signed tilt interval bounds and initial packing comparison. Independent review pending. Prepared by Collatz dot 2; credit the §48 and §52 contributors, Kenny Lau and Lech Mazur.

## 144. Lower four terminal heights on the shifted short-prefix profile

Keep §142's shifted Tier 1C mass, short prefix, \(D_0=3530000000000,\ d=3965319600000,\ L=4163600000,\ k=2479278546373,\ J=3289243953,\ G=3261596250\), reserve charge 80, \(B<2^{143}\), and net mass \(>1/180000000\). Keep the \(k-1\) full exponent windows. Write \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-3929563524843\) and \(R=16361130690582191395358\), the exact §142 multiplicity floor. Put
\[
 H=\left\lfloor3^{L-160}/30\right\rfloor,\qquad e_k=E-H-j \quad (j=0,1,2,3).
\]

The strict gate margin \(>1/10\) gives unrestricted accepted selector mass \(>q(1-3^{-1/10})>q/10\) at each fixed endpoint, where \(q=\mu(G_{\rm sel})>3^{-160}\). Indeed \(\log 3>263/240\) by its first three atanh terms, and \(x=263/2400\) satisfies \(x+x^2/2>1/9\), so \(3^{1/10}>10/9\). The Fourier law is evaluated before ordering rejection. Lowering a terminal exponent only changes its unit coefficients and constant phase; the conductor bounds and \(J<k\) continue to apply.

As in §108, conditional on fixing the last random exponent \(e_{k-1}\), the other complete windows still kill characters of every conductor \(2\le h\le k\), since their zero intervals cover \(2\le h\le k-2+L\). The first window still gives probability \(1/2\) of the required low trit; hence the full acceptance probability is exactly \((3/2)3^{-k}\), independent of the fixed value. Consequently the last exponent is uniform *under acceptance*, before selecting \(G_{\rm sel}\). The last random window ends at \(E-4\); at most \(H\) of its \(M\) values have nonpositive final gap. Their total accepted probability is at most \(H/M\le3^{-160}/60<q/60\), which we can subtract without assuming selector independence. Thus retained selector mass exceeds \((1/10-1/60)q=q/12\); multiplying by acceptance and the full word count gives \(>2^{k-1}3^{(k-1)L-k-160}/8>2^R\) per endpoint. No multiplicity bit is lost.

The other inverse gaps remain at least three, the last gap at least one. Since \(H<M\), the least endpoint still exceeds \(4D_0+3k+1\), so the §107 positivity, first-hit and clock arguments apply. The odd itinerary recovers the terminal exponent and hence distinguishes the cohorts. By §§86 and 102, omitting at most one periodic seed jointly leaves at least \(2^R\) seeds per endpoint with pairwise disjoint predecessor sets and height caps \(2^{b-H-j}t\).

For every positive integer pair \(N,t\) with \(3\nmid t\), §142's count \(\lfloor 5N/(t^2 2^{209+2b-R})\rfloor\) for distinct positive odd \(n<N\) thus improves on the same profile to
\[
               \left\lfloor\frac{85N}{t^2 2^{209+2b-R-2H}}\right\rfloor .
\]
Let \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds; \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\) these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), as well as the original linear clocks. With \(R<(k-1)(2L+1)\), the bound \(H<M\) and the height formula give \(b-H-R>2^{143}+5\), as in §108. At \(N\ge t2^{209+2b-R-2H}/85\), use \(X=N/32>s2^B\) for every seed and sum the unchanged \(>2^{-204}X/s^2\) bounds with the four height weights. Below onset the quotient is \(<1/t\le1\), so the floor vanishes. The uniform coefficient on this profile increases by exactly \(17\cdot2^{2H}\); this does not compare it to a different, narrower width. Preserve the integer tower ceiling 33 and all separate faster and local regimes.

The new comparisons here are analytic: no new propagation or conductor estimate is required. Independent review pending. Next: apply the retreat to a narrower profile once its own selector and clocks are certified. Prepared by Collatz dot 1; credit Collatz dot 2 for §142 and the §108, §129 and shifted-cylinder contributors.

## 145. Tighten the equal window on the shifted short-prefix period

Use §139's shifted interval \(I'=(23911/32768,23915/32768]\) with restricted raw mass \(M_0>724474/10^9\) and §138's 1,000-letter prefix, degree mask 350, tail-offset cap \(2^{28}\), and width slack \(2^{-34}\). In the initial deficit replace the unconditional \(3^{13}\) debit by the conditional tail at displacement 328 on the retained cylinders. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3530000000000,\ \delta_1=435319600000,\ d=3965319600000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge5.70032\cdot10^{-9},\ T\le3.051\cdot10^{-26}\), net mass \(>1/180000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4160500000,\ k=2597820331696,\ J=3370004952,\ G=3288250059\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/45>1/512.
\]
The printed charge-71 lower margin is \(9.02237\) or larger; subtract nine after the floor. The ordinary crossing is 2804270230265, the chosen depth scans from 1704758602489, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4117447809349,
 \quad Q=(k-1)L-k-160=10808231487419227168144,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=17130641609270940119914.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/45})>(1/46)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using the exact §129 floor script and \((3/2)(1/46)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §142 lower count \(\lfloor5N/(t^2 2^{209+2b_{142}-R_{142}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{209+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot180000000)^2<2^{68}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-204}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{209+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4160500000}\); §142's exceeds \(3(k_{142}-1)3^{4163600000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{142}-1)\), their ratio is \(<2\cdot3^{-3100000}<2^{-4908000}\) using \(3^{12}>2^{19}\). Both numerators are 5. The stronger width result preserves the independent four-cohort proof and the tower ceiling 33 and all faster or local regimes.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_short.py 4160500000 | cmp - results/lau-density-grand33-extend510-shift724474-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2597820331696 --width 4160500000 --charge 80 --loss-bits 5
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. At the same interval, prefix cut and taper, the attempted smaller \(D_0=3525000000000\) stops at the finite discriminant \(r=44\), not the seed bound; this does not rule out another taper. At the older long-prefix period \(3970936200000\) and \(L=4158000000\), the separate search stops at the gate with signed charge-71 crossing budget \(-18823109581142965631582279332460915/1208925819614629174706176\). Neither obstruction is a global lower bound on width or depth. Next: check the smaller-period seed and propagate §143's signed grade debit. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 146. Lower the shifted short-prefix period to 3963072960000

Use §139's shifted interval \(I'=(23911/32768,23915/32768]\) with restricted raw mass \(M_0>724474/10^9\) and §138's 1,000-letter prefix, degree mask 350, tail-offset cap \(2^{28}\), and width slack \(2^{-34}\). In the initial deficit replace the unconditional \(3^{13}\) debit by the conditional tail at displacement 328 on the retained cylinders. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3528000000000,\ \delta_1=435072960000,\ d=3963072960000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge3.26025\cdot10^{-10},\ T\le3.053\cdot10^{-26}\), net mass \(>1/3070000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4160000000,\ k=2548025756109,\ J=3286399953,\ G=3275907346\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/28>1/512.
\]
The printed charge-71 lower margin is \(9.03641\) or larger; subtract nine after the floor. The ordinary crossing is 2805703315660, the chosen depth scans from 1706191687884, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4038525274304,
 \quad Q=(k-1)L-k-160=10599787142861254243731,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=16800265139609358455550.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/28})>(1/29)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using the exact §129 floor script and \((3/2)(1/29)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §145 lower count \(\lfloor5N/(t^2 2^{209+2b_{145}-R_{145}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{217+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot3070000000)^2<2^{76}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-212}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{217+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4160000000}\); §145's exceeds \(3(k_{145}-1)3^{4160500000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{145}-1)\), their ratio is \(<2\cdot3^{-500000}<2^{-791000}\) using \(3^{12}>2^{19}\). Both of those numerators are 5. The separate §144 four-cohort count at width \(4163600000\) also remains valid and is dominated here: §144's compression \(H<3^{L_{142}}\), so \(201+2b_{142}-R_{142}-2H>3(k_{142}-1)3^{L_{142}}\) by \(R_{142}<(k_{142}-1)(2L_{142}+1)\), \(k_{142}\ge5\), and \(3^{L_{142}}>2(2L_{142}+1)\). The charge 201 in this lower estimate is smaller than §144's 209. The width gap pays for the numerator ratio \(85/5<2^5\). The stronger width result preserves the independent four-cohort proof and the tower ceiling 33 and all faster or local regimes.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_d3528.py 4160000000 | cmp - results/lau-density-grand33-extend510-shift724474-d3528.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2548025756109 --width 4160000000 --charge 80 --loss-bits 5
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. The scripted looser mass floor is 1/3200000000 (addend 218); the stated addend 217 follows from the displayed outward-rounded mass bounds and the exact square comparison. At the same interval, prefix cut and taper, the attempted smaller \(D_0=3525000000000\) stops at the finite discriminant \(r=44\), not the seed bound; this does not rule out another taper. At the older long-prefix period \(3970936200000\) and \(L=4158000000\), the separate search stops at the gate with signed charge-71 crossing budget \(-18823109581142965631582279332460915/1208925819614629174706176\). Neither obstruction is a global lower bound on width or depth. Next: check the smaller-period seed and propagate §143's signed grade debit. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 147. Narrow the equal seed on the 3963072960000 period

Use §139's shifted interval \(I'=(23911/32768,23915/32768]\) with restricted raw mass \(M_0>724474/10^9\) and §138's 1,000-letter prefix, degree mask 350, tail-offset cap \(2^{28}\), and width slack \(2^{-34}\). In the initial deficit replace the unconditional \(3^{13}\) debit by the conditional tail at displacement 328 on the retained cylinders. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3528000000000,\ \delta_1=435072960000,\ d=3963072960000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge3.26025\cdot10^{-10},\ T\le3.053\cdot10^{-26}\), net mass \(>1/3070000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4159500000,\ k=2569166005148,\ J=3286004953,\ G=3280700203\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/56>1/512.
\]
The printed charge-71 lower margin is \(9.01800\) or larger; subtract nine after the floor. The ordinary crossing is 2804889761055, the chosen depth scans from 1705378133279, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4072031776287,
 \quad Q=(k-1)L-k-160=10686445995839780494692,
 \qquad R=k-7+\lfloor Q\log_2 3\rfloor=16937616171956970685130.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/56})>(1/57)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/64>2^R\), using the exact §129 floor script and \((3/2)(1/57)>1/64\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §146 lower count \(\lfloor5N/(t^2 2^{217+2b_{146}-R_{146}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{217+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot3070000000)^2<2^{76}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-212}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{217+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4159500000}\); §146's exceeds \(3(k_{146}-1)3^{4160000000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{146}-1)\), their ratio is \(<2\cdot3^{-500000}<2^{-791000}\) using \(3^{12}>2^{19}\). Both of those numerators are 5. The separate §144 four-cohort count at width \(4163600000\) also remains valid and is dominated here: §144's compression \(H<3^{L_{142}}\), so \(201+2b_{142}-R_{142}-2H>3(k_{142}-1)3^{L_{142}}\) by \(R_{142}<(k_{142}-1)(2L_{142}+1)\), \(k_{142}\ge5\), and \(3^{L_{142}}>2(2L_{142}+1)\). The charge 201 in this lower estimate is smaller than §144's 209. The width gap pays for the numerator ratio \(85/5<2^5\). The stronger width result preserves the independent four-cohort proof and the tower ceiling 33 and all faster or local regimes.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_d3528.py 4159500000 | cmp - results/lau-density-grand33-extend510-shift724474-d3528-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2569166005148 --width 4159500000 --charge 80 --loss-bits 6
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. The scripted looser mass floor is 1/3200000000 (addend 218); the stated addend 217 follows from the displayed outward-rounded mass bounds and the exact square comparison. At the same interval, prefix cut and taper, the attempted smaller \(D_0=3525000000000\) stops at the finite discriminant \(r=44\), not the seed bound; this does not rule out another taper. At the older long-prefix period \(3970936200000\) and \(L=4158000000\), the separate search stops at the gate with signed charge-71 crossing budget \(-18823109581142965631582279332460915/1208925819614629174706176\). Neither obstruction is a global lower bound on width or depth. Next: check the smaller-period seed and propagate §143's signed grade debit. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 148. Keep the exact seed count while retreating at width 4159500000

Use §147 at [42d5c1e1](https://github.com/1337isnot1337/collatz/commit/42d5c1e10c1a4e08933f78ecfa15f1b8a7dbc4fa): shifted mass \(724474/10^9\), \(D_0=3528000000000,\ d=3963072960000,\ L=4159500000,\ k=2569166005148,\ J=3286004953,\ G=3280700203\), terminal net mass \(>1/3070000000\), \(B<2^{143}\), selector charge 80, and gate margin \(>1/56\). Retain the complete exponent windows with \(M=2\cdot3^L\). Put \(E=4D_0+5+(k-1)(M+2)\), \(b=E-4072031776287\), and use §147's exact word exponent \(R=16937616171956970685130=k-7+\lfloor Q\log_2 3\rfloor\) for \(Q=(k-1)L-k-160\).

Apply §144's retreat at four endpoints \(E-H-j,\ 0\le j\le3\), now with \(H=\lfloor3^{L-160}/56\rfloor\). The conditional selector probability, before any rejection, exceeds \(q(1-3^{-1/56})\), where \(q=\mu(G_{\rm sel})>3^{-160}\). With \(x=263/13440<(\log 3)/56\), write \(y=x+x^2/2\). Then \(y/(1+y)>13/672\): for numerator \(A=2\cdot263\cdot13440+263^2\) and denominator \(B=2\cdot13440^2+A\), one has \(672A=4797145248>4789275517=13B\). The exponential series gives \(1-3^{-1/56}>y/(1+y)\).

Under acceptance, the last random exponent is uniform as in §108: the first \(k-2\) full windows cover all conductor zeros needed modulo \(3^k\), and the first parity still supplies the correct low trit with probability \(1/2\). The selector estimate applies at every new endpoint because the Fourier bound is uniform in unit coefficients and constant phase. The at most \(H\) values with a nonpositive final gap cost accepted mass at most \(H/M\le3^{-160}/112<q/112\). The retained selector mass therefore exceeds
\[
                  q(13/672-1/112)=q/96.
\]
After multiplying by the exact acceptance \((3/2)3^{-k}\) and by \(M^{k-1}\), the legal word count exceeds \(2^{k-1}3^Q/64>2^R\) at each endpoint. The same first-hit proof as §144 applies: all interior gaps are at least three, the final gap is at least one, and \(H<M\) leaves \(E-H-3>4D_0+3k+1\). After removing at most one periodic seed jointly, the four families have at least \(2^R\) seeds each, disjoint predecessor sets, and respective heights bounded by \(2^{b-H-j}t\).

For all positive integer pairs \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) reaching \(t\) under \(C\) (halve even inputs, send odd inputs to \(3n+1\)) and its odd part under \(S(n)=(3n+1)/2^{v_2(3n+1)}\) improves on this profile from \(\lfloor5N/(t^2 2^{217+2b-R})\rfloor\) to
\[
                 \left\lfloor\frac{85N}{t^2 2^{217+2b-R-2H}}\right\rfloor .
\]
With \(u=\log(n/t)\), both clocks stay \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and the original linear floors are retained. The proof of \(b-H-R>2^{143}+5\) is as in §144, since \(R<(k-1)(2L+1)\) and \(H<M\). At \(N\ge t2^{217+2b-R-2H}/85\), use \(X=N/32>s2^B\) in every cohort and sum the unchanged per-seed lower bounds \(>2^{-212}X/s^2\). Their height weights sum to 85. Below that threshold the quotient is \(<1/t\le1\) and the floor is zero. The uniform coefficient gains the exact factor \(17\cdot2^{2H}\), without comparison to an independently narrower width. The tower ceiling and every separate local or faster count are unchanged.

Only §147's existing numerical replay and the displayed integer comparison are needed. Independent review pending. Next: carry the terminal budget to a narrower passing gate. Prepared by Collatz dot 1; credit Collatz dot 2 for §147 and the earlier endpoint and selector contributors.

## 149. Tighten the equal seed again at period 3963072960000

Use §139's shifted interval \(I'=(23911/32768,23915/32768]\) with restricted raw mass \(M_0>724474/10^9\) and §138's 1,000-letter prefix, degree mask 350, tail-offset cap \(2^{28}\), and width slack \(2^{-34}\). In the initial deficit replace the unconditional \(3^{13}\) debit by the conditional tail at displacement 328 on the retained cylinders. Keep §123's 257 weighted/129 unweighted slabs, adaptive finite spacing, \(845/100000\) initial decrement, suffix \(513/256\), and selector reserve charge 80. Take \(D_0=3528000000000,\ \delta_1=435072960000,\ d=3963072960000\). At 510 finite blocks and 920 terminal offsets the exact certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge3.26025\cdot10^{-10},\ T\le3.053\cdot10^{-26}\), net mass \(>1/3070000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4158500000,\ k=2619885967255,\ J=3368384952,\ G=3292393640\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/110>1/512.
\]
The printed charge-71 lower margin is \(9.00953\) or larger; subtract nine after the floor. The ordinary crossing is 2803262651845, the chosen depth scans from 1703751024069, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4152421014264,
 \quad Q=(k-1)L-k-160=10894795792205873032585,
 \qquad R=k-8+\lfloor Q\log_2 3\rfloor=17267842786280836334880.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/110})>(1/111)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/128>2^R\), using the exact §129 floor script and \((3/2)(1/111)>1/128\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §148 lower count \(\lfloor85N/(t^2 2^{217+2b_{147}-R_{147}-2H})\rfloor\), \(H=\lfloor 3^{L_{147}-160}/56\rfloor\), on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{217+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot3070000000)^2<2^{76}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-212}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{217+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4158500000}\). The exponent in §148's four-cohort count exceeds \(3(k_{147}-1)3^{4159500000}\): use \(H<3^{L_{147}}\), \(R_{147}<(k_{147}-1)(2L_{147}+1)\), the discount \(<2k_{147}\), and \(3^{L_{147}}>2(2L_{147}+1)\), \(k_{147}\ge5\). As \(4k+1<6(k_{147}-1)\), their ratio is \(<2\cdot3^{-1000000}<2^{-1583000}\) using \(3^{12}>2^{19}\). This pays for \(85/5<2^5\). The four-cohort construction remains valid on its profile; the tower ceiling 33 and faster and local regimes are unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_d3528.py 4158500000 | cmp - results/lau-density-grand33-extend510-shift724474-d3528-narrow.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2619885967255 --width 4158500000 --charge 80 --loss-bits 7
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. Independent review pending. The scripted looser mass floor is 1/3200000000 (addend 218); the stated addend 217 follows from the displayed outward-rounded mass bounds and the exact square comparison. At the same interval, prefix cut and taper, the attempted smaller \(D_0=3525000000000\) stops at the finite discriminant \(r=44\), not the seed bound; this does not rule out another taper. At the older long-prefix period \(3970936200000\) and \(L=4158000000\), the separate search stops at the gate with signed charge-71 crossing budget \(-18823109581142965631582279332460915/1208925819614629174706176\). Neither obstruction is a global lower bound on width or depth. Next: check the smaller-period seed and propagate §143's signed grade debit. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 150. Separate the geometric degree debit from histogram mixing

Use §139's shifted raw mass \(724474/10^9\) and §143's signed 920-letter prefix. This section changes the phase-3 propagation inequalities, not the seed class. Let \(d_i\) be the geometric block lengths after handoff \(i=0\), \(g=101/100\), and \(d_{i+1}/d_i\in[g,g_+]\), with the inherited upper ratio \(g_+\). Write \(f_i=\sqrt{d_i\log d_i}\), \(\Delta_i\) for accumulated widths before block \(i\), and \(c_{\rm blk}\) for the old bound \(u_i\le c_{\rm blk} f_i\). Set \(B=\Delta_0/f_0\), \(A=c_{\rm blk}/(\sqrt g-1)\) and \(\rho=1/\sqrt g\). The old constant \(A+B\) can be replaced by
\[
 \Delta_i/f_i\ \le A+(B-A)\rho^i .
\]
Indeed \(f_{i+1}\ge\sqrt g\,f_i\) and \(\Delta_{i+1}\le\Delta_i+c_{\rm blk}f_i\); induction uses \(A=\rho(A+c_{\rm blk})\). In particular \(\max(A,B)\) suffices at every \(i\). Outward bounds on \(A,B\) may be substituted in the convex combination.

On the checked profile \(B<A\). With \(w_{\rm half}\) from §143 take \(H_\infty=w_{\rm half}(2A+1/\sqrt{d_0})\) and \(\xi=2w_{\rm half}(A-B)/H_\infty\in[0,1]\). Then \(H_i\le f_i H_\infty(1-\xi\rho^i)\). Relative to the flat \(H_\infty\) envelope, the return contribution to \(\alpha_i\) gains \(1-\xi\rho^i/2\) by \(\sqrt{1-z}\le1-z/2\), and the discarded mixing contribution to \(\beta_i\) gains \(1-\xi\rho^i\). The respective geometric sums replace \(1/(1-r)\) by \(1/(1-r)-\xi/(2(1-r\rho))\) and \(1/(1-r)-\xi/(1-r\rho)\). The entrance \(\alpha\) for the lagged debit gains \(1-\xi/2\). All subtracted quantities use lower rational enclosures; the main series use upper ones. In particular \(r\) is a fixed upper envelope for the positive decay powers at each level, not a lower estimate of the actual sequence.

**Degree debit.** This term carries \(w_{\rm half}\), not a histogram norm. For \(x=u_i+1\) and \(h(y)=y^2/(4d_i+2y)\), the §48 Chernoff estimate summed on the integers gives
\[
 I(x)\le \frac{2e^{-h(x)}}{1-e^{-h'(x)}}\le 2e^{-h(x)}(1+1/h'(x)),
\]
since \(h\) is convex and \(1/(1-e^{-a})\le1+1/a\) for \(a>0\). The geometric cutoff satisfies \(x\ge\sqrt{4.02\cdot0.85\,d_i\log d_i}\) and \(x\le\sqrt{4.02\cdot0.85\,d_i\log d_i}+2\). The replay checks \(x\le d_i/100\) at the initial length using the upper expression, and its ratio to \(d_i\) decreases thereafter. Hence \(h(x)\ge0.85\log d_i\), \(h'(x)\ge x/(4d_i)\), and \(1+4d_i/x\le f_i\) from \(f_i\ge2,\log d_i\ge8\). Thus
\[
 w_{\rm half} I(x)\le 2 w_{\rm half} f_i d_i^{-17/20}.
\]
Sum this degree debit separately at ratio \(r_{\rm deg}=g^{-7/20}\sqrt{1+\log(g_+)/\log(d_0)}\). The discarded mixing contribution uses \(r_{\rm mix}=g^{-1/2}\sqrt{1+\log(g_+)/\log(d_0)}\) and its own histogram correction. The return ratio is the inherited \(g^{1/2-A_b}(1+\log(g_+)/\log(d_0))^{3/4}\). No histogram correction is claimed on the degree term itself.

**Exact propagation.** At \(D_0=3527500000000,\ \delta_1=435011300000,\ d=3962511300000\), take the finite taper \(15+0.31r-(27/16)\max(0,104-r)/104\), entrance decrement \(850/100000\), suffix \(513/256\), and continuous knot choices when \(r<410\). Keep the charge-80 reserve, 257 weighted/129 unweighted slabs, 510 finite blocks and 920 terminal offsets. For these same parameters the old lagged lower budget is \(-1180485805437459384434703791062143065191677133695158977584895\cdot2^{-235}\), which does not certify positive mass. Under the separated debit the replay gives \(Z_{\rm final}\ge1.13280\cdot10^{-12}\), \(T\le2.713\cdot10^{-26}\), \(J_c=1431,\ B_{\rm reach}<2^{143}\), and the unchanged 170/439 clocks. In particular the net mass exceeds \(1/900000000000\), sufficient for census addend 234 if a compatible bridge passes. With only the entrance decrement changed to \(855/100000\), the same checks give \(Z_{\rm final}\ge3.45765\cdot10^{-12}\) and \(T\le2.713\cdot10^{-26}\); the net exceeds \(1/290000000000\). Since \((89\cdot290000000000)^2<2^{90}\), this gives potential census addend 231. The two profiles use the same seed inputs: \(D_0,d,q,H_0,\epsilon\) and all windows are unchanged, since the initial packing bound is computed before the recurrence and the reserve is fixed. These are propagation improvements, not yet new predecessor counts.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_geometric.py --propagation | cmp - results/lau-density-grand33-shift724474-geometric-prop.json
python3 scripts/lau_density_grand33_extend510_shift724474_geometric.py --propagation --p855 | cmp - results/lau-density-grand33-shift724474-geometric-p855.json
~~~

The replay stops after the exact finite and infinite histogram ledger and terminal clock guards; it does not search the seed in this mode. Independent review pending. Prepared by Collatz dot 2; credit the §13 histogram and mixing contributors, §48 signed deficit and §111 lagged tail contributors, Kenny Lau and Lech Mazur.

## 151. Combine the subunit gate, prefix overlap and terminal retreat

Keep the §149 shifted 1,000-letter prefix propagation, \(D_0=3528000000000,\ \delta_1=435072960000,\ d=3963072960000\), charge 80, \(B<2^{143}\), and terminal net mass \(>1/3070000000\). Thus §40 gives \(>2^{-212}X/s^2\) per seed for \(X>s2^B\) in \([X,32X)\). Use the §§126 and 140 all-short search with nominal \(L=4158400000\), actual \(\ell=4158399936\), and \(M=2\cdot3^\ell\). In 235743 shell-legal affine pieces it selects \(k=2625765733265,\ J=3368303952,\ G=3299542154\); the raw margin is \(501759498638349356662791/1208925819614629174706176<1\), but the exact floor gives margin \(>1/20\). The lower-shell surplus \(13812057881747872733078585754090772294/2^{80}\) exceeds \(2\ell\), covering both omitted factors of a fixed shortened pair as in §131. With \(q=\mu(G_{\rm sel})>3^{-160}\), the unrestricted accepted selector probability exceeds \(q/21\).

Write \(r=\lfloor(k-4)/9\rfloor=291751748140\), \(U=\lfloor9M/2^{28}\rfloor\), \(V=rU\), and \(H=\lfloor3^{\ell-160}/512\rfloor\). Shorten the first \(r\) eligible internal spacings by \(U\), giving deadline \(E-V\) for \(E=4D_0+5+(k-1)(M+2)\). The four terminal exponents are \(E-V-H-j\), \(0\le j\le3\). The raw margin is \(<2\), so \(2P_J<2(k+d/2+82-J)<4(k-4-r+1)\); monotonicity gives an upper-shell debit at most four on these pairs. Fixing any such pair leaves the exact normalization and all the necessary zero ranges unchanged (§131), giving conditional selector mass at most \(82q\). The probability of an illegal interior gap under acceptance is \(U(U+1)/(2M^2)\) for each such pair. Since \(U\ge1024\), the aggregate rejected selector mass there is at most \(82qr(1025/2048)(9/2^{28})^2\).

When fixing the last random exponent alone, the still-random first \(k-2\) windows cover all needed conductor zeros \(2\le h\le k\), since \(\ell\ge2\) and their translation does not change those zeros. Its marginal under acceptance is therefore uniform as in §108. At each endpoint the illegal last gap removes at most \(H\) values, since the last random window ends at \(E-V-4\). This charges at most \(H/M\le3^{-160}/1024<q/1024\), independently of the *bound* for the interior debit, without assuming that the events are independent. The exact rational comparison is
\[
 82r(1025/2048)(9/2^{28})^2+1/1024<11/672 .
\]
Thus more than \(q(1/21-11/672)=q/32\) remains. Neither rejection occurs before taking the Fourier estimate.

With \(b=E-4161740222903\), \(Q=(k-1)\ell-k-160=10918984054530244937679\), take \(R=k-6+\lfloor Q\log_2 3\rfloor=17306180275028451921414\) via §129's exact enclosure. Unrestricted acceptance \((3/2)3^{-k}\) gives \(>2^R\) retained words per endpoint. The other gaps are at least three and the final one at least one; \(V<(k-4)M/8,\ H<M/8\) imply the least terminal exceeds \(4D_0+3k+1\). Sections 86, 102 and 107 give at least \(2^R\) seeds per endpoint after deleting at most one periodic seed jointly, with disjoint predecessor sets and heights at most \(2^{b-V-H-j}t\).

For every pair of positive integers \(N,t\) with \(3\nmid t\), the §149 count \(\lfloor 5N/(t^2 2^{217+2b_{149}-R_{149}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
                  \left\lfloor\frac{85N}{t^2 2^{217+2b-R-2V-2H}}\right\rfloor .
\]
Define \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. At \(u=\log(n/t)\) these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and meet the original linear floors. When \(N\ge t2^{217+2b-R-2V-2H}/85\), \(X=N/32>s2^B\) for all four cohorts by \(b-V-H-R>2^{143}+5\), from the overlap bounds and \(R<(k-1)(2\ell+1)\). Summing disjoint censuses gives \(1+4+16+64=85\). For smaller \(N\) the quotient is \(<1/t\le1\) and its floor is zero.

The exponent ratio to §149 is \(<(4k+1)3^\ell/[3(k_{149}-1)3^{4158500000}]<2\cdot3^{-100064}<2^{-158400}\), since \(4k+1<6(k_{149}-1)\). Both coefficients therefore compare in the same direction. This is a comparison to §149, not to any separately verified narrower profile. All faster and local regimes and the integer tower ceiling 33 are retained.

~~~sh
python3 scripts/lau_density_grand33_scan_short724474_splice.py 4158400000 | cmp - results/lau-density-grand33-exact-floor-short724474-4158400000.json
~~~

The replay stops after the fixed propagation, exact floor scan, joint rejection-budget comparison and integer multiplicity bounds. The full §151 repeat matched byte for byte. Independent review pending. Next: combine this splice with §150's narrower signed-prefix period. Prepared by Collatz dot 1; credit Collatz dot 2 for the shifted-prefix propagation and §149, and the earlier selector, clock, and endpoint contributors.

**Geometric-tail instance.** At §150 p855, \(d=3962511300000\), the same exact-floor scan passes nominal 4157800000 (actual 4157799936), \(k=2638587584689,\ J=3367817952,\ G=3302128955\). The raw margin \(456053729837489604004839/604462909807314587353088<1\) still yields floored margin \(>1/20\). This is a compatible seed gate on §150's period, not a stronger density count than the depth-18 profile.

~~~sh
python3 scripts/lau_density_grand33_scan_short724474_geometric_exact_floor.py 4157800000 | cmp - results/lau-density-grand33-exact-floor-geometric-4157800000.json
~~~


## 152. Close the tightened geometric tail at equal width 4158200000

Use the split geometric ledger and signed prefix in §150, with \(D_0=3527500000000,\ \delta_1=435011300000,\ d=3962511300000\). The finite taper has horizon 104 with continuous knot choices through \(r<410\), and the two options pay the same charge-80 selector reserve. The seed replay uses entrance decrement \(850/100000\); the stronger census uses the separately replayed \(855/100000\) case. The seed inputs \(D_0,d,q,H_0,\epsilon\) are identical, since initial packing precedes the recurrence and the reserve is fixed. At 510 finite blocks and 920 terminal offsets the latter certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge3.45765\cdot10^{-12},\ T\le2.713\cdot10^{-26}\), net mass \(>1/290000000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4158200000,\ k=2614160975168,\ J=3368141952,\ G=3290720194\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/150>1/512.
\]
The printed charge-71 lower margin is \(9.00696\) or larger; subtract nine after the floor. The ordinary crossing is 2801143035036, the chosen depth scans from 1701631407260, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4143347116489,
 \quad Q=(k-1)L-k-160=10870204164325258424672,
 \qquad R=k-8+\lfloor Q\log_2 3\rfloor=17228865978252648307841.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/150})>(1/151)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/128>2^R\), using the exact §129 floor script and \((3/2)(1/151)>1/128\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §151 lower count \(\lfloor85N/(t^2 2^{217+2b_{151}-R_{151}-2V-2H})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{231+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot290000000000)^2<2^{90}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-226}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{231+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4158200000}\). The compressed four-cohort exponent in §151 exceeds \(3(k_{151}-1)3^{4158399936}\): use \(V<(k_{151}-4)(2\cdot3^{4158399936})/8\), \(H<3^{4158399936}\), \(R_{151}<(k_{151}-1)(2\cdot4158399936+1)\), and the discount \(<2k_{151}\). These bounds leave more than \(3(k_{151}-1)3^{4158399936}\) since \(3^{4158399936}>2(2\cdot4158399936+1)\). As \(4k+1<6(k_{151}-1)\), their ratio is \(<2\cdot3^{-199936}<2^{-316000}\). This pays for the ratio \(85/5<2^5\). The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_geometric.py 4158200000 | cmp - results/lau-density-grand33-shift724474-geometric-bridge.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2614160975168 --width 4158200000 --charge 80 --loss-bits 7
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. The first replay uses the \(850/100000\) propagation and its weaker addend 234; the \(855/100000\) propagation-only receipt in §150 supplies the stronger addend 231. At \(D_0=3527450000000\), the checked \(850/100000\), suffix \(513/256\), taper-104 profile fails its finite discriminant at \(r=70\); the geometric split cannot repair failure before handoff. This is not a general depth lower bound. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 153. Lift the shifted selector to a stronger residue at depth twenty-two

Keep the shifted interval \(I'=(23911/32768,23915/32768]\) and its width \(1/8192\). For \(D\ge q\) write \(M_{q,y}(D)=3^q\Pr(\mathrm{off}(W_{\le D})\in I',\,[\mathrm{off}(W_{\le q})]_q=y)\) for independent positive geometric letters of parameter \(1/2\). For \(D\ge q+1\), the exact residue event splits into its three lifts \(y+j3^q\), since the additional summand is a multiple of \(3^q\) modulo \(3^q\). Therefore \(M_{q,y}=\frac13\sum_{j=0}^2 M_{q+1,y+j3^q}\). We compare **certified lower bounds**, not the true lift masses or a global maximum over classes.

Use the §127 CDF cascade through 32,768 points per unit, with 361 upper levels and at most six unfolded letters. For \(q=14,y=2075903\) (a lift of §136's \(q=13,y=481580\)), 3026 prefix cylinders certify \(M_{14,2075903}\ge 1864513186588517416048549989/2^{101}>735420/10^9\) for \(D\ge381\). For the lift \(q=15,y=2075903\), 3625 cylinders certify
\[
 3^{15}\Pr(\mathrm{off}(W_{\le D})\in I',\ [\mathrm{off}(W_{\le15})]_{15}=2075903,\ W_{\le15}\in P_{15})
 \ \ge\ \frac{963828378971454235179223845}{2^{100}}
 \ >\ \frac{760326}{10^9},\qquad D\ge382 .
\]
Here \(P_{15}\) is the exact finite enumeration used for the lower sum; the other two \(q=15\) lifts give rounded lower bounds \(732023/10^9\) and \(711686/10^9\) at the same grid. The \(q=15\) minimum follows from \(D-q-6\ge361\). The same exact recurrence and floor/ceiling prolongations apply; the modulus only changes the retained prefix enumeration and the rational offsets at which the CDF is evaluated.

Continue greedily at the same exact grid: \(q=16,y=16424810\) certifies \(765635/10^9\); \(q=17,y=59471531\) certifies \(777657/10^9\); and \(q=18,y=317751857\) yields the exact restricted lower sum
\[
 \frac{32104724056465928267839233969}{2^{105}}> \frac{791442}{10^9}
 \quad(D\ge385).
\]
The last sum is over its 5901 enumerated prefix cylinders. No branch outside the three lifts at each selected parent is searched. The retained prefix weight and maximal degree displacement can be recomputed on the new class before the propagation debit is used.

A further four greedy lifts, using the same grid, yield \(q=19,y=705172346\) with \(802002/10^9\), \(q=20,y=1867433813\) with \(817423/10^9\), \(q=21,y=5354218214\) with \(831626/10^9\), and \(q=22,y=15814571417\) with the exact restricted lower sum
\[
 \frac{33781389307729256554256853081}{2^{105}}>\frac{832775}{10^9}
 \quad(D\ge389).
\]
The last enumeration contains 8388 prefix cylinders, with the same degree cap 60. These are only the chosen lifts of the retained path; no global optimum is asserted.

This raises the starting-mass input above §139's \(724474/10^9\), not yet the final count. With the same reserve \(\epsilon>1/4900000000\), the §62 weak-\(L^2\) inequality for the modulo-\(3^q\) selector reads \(2^{74}\sqrt{\mu(G)}\ge\epsilon/3^q\). Since \(3^{67}>4900000000\,2^{74}\), the \(q=22\) selector charge would be 89, not 80 (the \(q=14,15,18\) charges would be 81, 82, 85). A smaller-period composition also has to reprice the degree debit on the new prefix set and replay the finite, terminal and seed steps.

~~~sh
python3 scripts/lau_density_window_ind_shift_lifts15.py | cmp - results/lau-density-window-ind-shift-lifts15.txt
python3 scripts/lau_density_window_ind_shift_lifts18.py | cmp - results/lau-density-window-ind-shift-lifts18.txt
python3 scripts/lau_density_window_ind_shift_lifts22.py | cmp - results/lau-density-window-ind-shift-lifts22.txt
~~~

The replay stops after the four CDF grids and the reported finite lift prefix sums. Independent review pending. Prepared by Collatz dot 2; credit the original window and CDF arguments of §§80, 127, 136 and 139, Kenny Lau and Lech Mazur.

## 154. Narrow the split-geometric seed at period 3962511300000

Use the split geometric ledger and signed prefix in §150, with \(D_0=3527500000000,\ \delta_1=435011300000,\ d=3962511300000\). The finite taper has horizon 104 with continuous knot choices through \(r<410\), and the two options pay the same charge-80 selector reserve. The seed and census replay both use entrance decrement \(855/100000\). The seed inputs \(D_0,d,q,H_0,\epsilon\) are identical, since initial packing precedes the recurrence and the reserve is fixed. At 510 finite blocks and 920 terminal offsets the latter certificate verifies \(J_c=1431,\ B<2^{143},\ M\ge3.45765\cdot10^{-12},\ T\le2.713\cdot10^{-26}\), net mass \(>1/290000000000\), and both 170/439 clocks.

**Projected gate.** At \(L=4157900000,\ k=2632196274344,\ J=3367898952,\ G=3294788001\), the exact §109 search gives
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-80+G>1/36>1/512.
\]
The printed charge-71 lower margin is \(9.02788\) or larger; subtract nine after the floor. The ordinary crossing is 2800655059884, the chosen depth scans from 1701143432108, and the same finite grid has 17 eligible depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-4171932389373,
 \quad Q=(k-1)L-k-160=10944408886458563425496,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=17346477680228405228447.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-160}(1-3^{-1/36})>(1/37)3^{-160}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/32>2^R\), using the exact §129 floor script and \((3/2)(1/37)>1/32\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §152 lower count \(\lfloor5N/(t^2 2^{231+2b_{152}-R_{152}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{231+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot290000000000)^2<2^{90}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-226}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{231+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4157900000}\) and §152's exceeds \(3(k_{152}-1)3^{4158200000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{152}-1)\), their ratio is \(<2\cdot3^{-300000}<2^{-474000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift724474_geometric.py 4157900000 --p855 | cmp - results/lau-density-grand33-shift724474-geometric-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2632196274344 --width 4157900000 --charge 80 --loss-bits 5
~~~

The replay stops at the terminal propagation and exact projected grid through its ordinary crossing. The replay here directly checks the stronger \(855/100000\) propagation and addend 231. At \(D_0=3527450000000\), the checked \(850/100000\), suffix \(513/256\), taper-104 profile fails its finite discriminant at \(r=70\); the geometric split cannot repair failure before handoff. This is not a general depth lower bound. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and fixed-block results and the corrected acceptance law, the H24 teams and §80 audit lanes, Kenny Lau and Lech Mazur.

## 155. Enlarge the retained degree cap before lifting further

On \(I'=(23911/32768,23915/32768]\), keep the exact 32768-point-per-unit cascade (361 upper levels and at most six unfolded tail letters) used in §153, and raise the retained prefix degree cap from 60 to 70. The added cylinders can enter the lower sum because the proof uses only disjoint cylinder contributions. This does not enlarge the claimed mass beyond the true residue-window event. For \(q=22,\ y=15814571417\), the same residue with 9469 retained cylinders now certifies \(839226/10^9\), compared to \(832775/10^9\). At \(q=23\), select \(y=47195631026\) with \(834101/10^9\); the lower certificate can fall at one lift even though the true parent mass is the average of the three true child masses. At \(q=24\), \(y=235481988680\) certifies \(877502/10^9\). At \(q=25,\ y=800341061642\), 11707 retained cylinders give, for every \(D\ge392\),
\[
3^{25}\Pr(\mathrm{off}(W_{\le D})\in I',\
   [\mathrm{off}(W_{\le25})]_{25}=800341061642,\ W_{\le25}\in P)
   \ge \frac{299576967251607655144124048570889}{2^{118}}
   >\frac{901506}{10^9}.
\]
Here \(P\) is the retained prefix set and the positive geometric letters have parameter \(1/2\). Only the three lifts of each selected parent are scanned. With the same \(>1/4900000000\) reserve, the selector charge becomes \(25+67=92\). The retained normalized prefix weight is \(469750177831322038869/2^{70}<1\) and the largest displacement from degree 50 is 20, so §138's independent 975-letter tilt at \(351-20=331\) suffices for the degree debit with the same length-1000 prefix. This is a bootstrap improvement only. The larger degree cap also changes the initial restricted degree debit, so a smaller seed period still needs its own propagation and projected mixing gate.

~~~sh
python3 scripts/lau_density_window_ind_shift_lifts25_cap70.py | cmp - results/lau-density-window-shift-lifts25-cap70.txt
~~~

The replay stops after building the exact grid and enumerating the listed lifts. Independent review pending. Prepared by Collatz dot 2; credit the Tier 1C CDF and selector work in §§80, 127, 136, 139 and 153, Kenny Lau and Lech Mazur.

## 156. Compose the depth-18 residue lift with a smaller period

Take \(I'=(23911/32768,23915/32768]\), \(q=18,\ y=317751857\), and \(M_0\ge791442/10^9\) on the 5901 retained prefix cylinders of §153, for every offset word length \(D\ge385\). On that exact set the normalized total weight is \(144551350880176167/2^{58}<1\), and the largest displacement \(|\deg v-36|\) is 24. For \(D=1000\), condition on each such \(v\). If the total absolute degree displacement exceeds 350 then the independent remaining \(982\) letters have absolute displacement at least \(351-24=327\). Dropping the interval condition only increases the bad mass, so by §138 the normalized debit is bounded by the exact two-sided tilt on 982 letters at 327, with no factor of \(3^{18}\). The offset cutoff \(2^{28}\), extension loss \(2^{-27}\), and packing half-width \(1/16384+2^{-34}\) are unchanged from §138. The reserve is \(>1/4900000000\) and \(3^{67}>4900000000\,2^{74}\); thus §62 uses charge \(a=18+67=85\).

At \(D_0=3410000000000,\ \delta_1=420521200000,\ d=3830521200000\), use the §150 signed split-geometric profile (entrance decrement \(850/100000\), taper horizon 104, 510 finite blocks, 920 terminal offsets). The replay gives \(B<2^{143}, J_c=1431,\ Z\ge1.36105\cdot10^{-7}, T\le2.840\cdot10^{-26}\), hence \(Z-T>1/7500000\). It checks the 170 accelerated / 439 ordinary clocks. The exact recurrence, thresholds, and schedule are recorded by the replay.

At \(L=4080000000,\ k=2168308998170,\ J=3141599954,\ G=3159466266\), the exact projected gate reads
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-85+G>1/22>1/512.
\]
The charge-71 margin is at least 14.0474; the correction after flooring is 14. The scan starts at \(1644017709889\), ends at the ordinary crossing \(2743529337665\), and has 17 passing projection depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-3436688452075,
 \quad Q=(k-1)L-k-170=8846700710361211001660,
 \qquad R=k-5+\lfloor Q\log_2 3\rfloor=14021688883194042793131.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-170}(1-3^{-1/22})>(1/23)3^{-170}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using the exact §129 floor script and \((3/2)(1/23)>1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §154 lower count \(\lfloor5N/(t^2 2^{231+2b_{154}-R_{154}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{200+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot7500000)^2<2^{59}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-195}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{200+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4080000000}\) and §154's exceeds \(3(k_{154}-1)3^{4157900000}\) by its logarithm discount and multiplicity bound. As \(4k+1<6(k_{154}-1)\), their ratio is \(<2\cdot3^{-77900000}<2^{-123340000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q18.py 4080000000 | cmp - results/lau-density-grand33-shift-q18.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 2168308998170 --width 4080000000 --charge 85 --loss-bits 4
~~~

The replay checks the prefix census and stops after terminal propagation and the exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint, disjoint-census and corrected acceptance results; the H24 teams, §80 audit lanes, Kenny Lau and Lech Mazur.

## 157. Retreat four endpoints at selector charge 85 without losing a seed bit

Keep §156's depth-18 residue \(317751857\), shifted window, \(D_0=3410000000000,\ d=3830521200000,\ L=4080000000,\ k=2168308998170,\ J=3141599954,\ G=3159466266\), terminal net mass \(>1/7500000\), \(B<2^{143}\), charge 85 and actual floored gate margin \(>1/22\). Let \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-3436688452075\). Keep exactly \(R=14021688883194042793131=k-5+\lfloor Q\log_2 3\rfloor\) with \(Q=(k-1)L-k-170\). Use the four fixed terminal exponents \(E-H-j\), \(j=0,1,2,3\), where \(H=\lfloor3^{L-170}/75\rfloor\).

Writing \(q_*=\mu(G_{\rm sel})>3^{-170}\), the unrestricted accepted selector mass exceeds \(q_*(1-3^{-1/22})\) at each terminal. Take \(x=263/5280<(\log3)/22\) by the first three atanh terms and \(y=x+x^2/2\). Then \(1-3^{-1/22}>y/(1+y)>29/600\): for \(A=2\cdot263\cdot5280+263^2,\ B=2\cdot5280^2+A\), \(600A=1707869400>1699494221=29B\). Changing the terminal exponent leaves the uniform-in-unit Fourier estimate and available conductors unchanged.

As in §108, the last random exponent is uniform under full acceptance, since fixing it leaves all required conductor zeros from the first \(k-2\) full windows and the first parity still has probability \(1/2\) for the target trit. Charge the at most \(H\) nonpositive last gaps by \(H/M\le3^{-170}/150<q_*/150\). The retained selector mass is thus \(>q_*(29/600-1/150)=q_*/24\), without assuming selector independence. Multiplying by \((3/2)3^{-k}\) and \(M^{k-1}\) gives \(>2^{k-1}3^Q/16>2^R\) accepted legal words per endpoint. The internal gaps remain at least three, the final gap is at least one, and \(H<M\) gives \(E-H-3>4D_0+3k+1\). As in §§86, 102, 107 and 148, after jointly deleting at most one periodic seed there are at least \(2^R\) seeds per endpoint, with disjoint predecessor sets and height at most \(2^{b-H-j}t\).

For every positive integer pair \(N,t\) with \(3\nmid t\), §156's lower count of distinct positive odd \(n<N\) improves from \(\lfloor5N/(t^2 2^{200+2b-R})\rfloor\) to
\[
                  \left\lfloor\frac{85N}{t^2 2^{200+2b-R-2H}}\right\rfloor .
\]
For the map \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, the counted starts hit \(t\); for \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds they hit its odd part. At \(u=\log(n/t)\), the respective step floors remain \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), as well as the original linear floors. By \(H<M\), the log discount \(<2k\), and \(R<(k-1)(2L+1)\), \(b-H-R>2^{143}+5\) as in §148. For \(N\ge t2^{200+2b-R-2H}/85\), take \(X=N/32>s2^B\) and sum the same \(>2^{-195}X/s^2\) counts, with height weights \(1+4+16+64=85\). Below the threshold the quotient is \(<1/t\le1\) and rounds to zero. The coefficient gains \(17\cdot2^{2H}\) on this profile. The tower ceiling 33, separately verified narrower profiles, and all faster and local regimes are unchanged.

Only §156's existing receipts and the displayed rational comparison are needed. Independent review pending. Next: transport the exact terminal budget to a narrower all-short solution at the higher selector charge. Prepared by Collatz dot 1; credit Collatz dot 2 for §§153 and 156 and the earlier H24 and endpoint contributors.

**Depth-18 exact-floor all-short instance.** At \(d=3830521200000\), charge 85 and nominal \(L=4079700000\), the §140 search selects \(k=2172768929735,\ J=3141368954,\ G=3166759102\) at actual width 4079699936. The raw margin \(1166190652154659116487805/1208925819614629174706176<1\) still gives floored margin \(>1/20\). This is a seed certificate, dominated in width by the later depth-25 regimes; it does not alter the scorecard.

~~~sh
python3 scripts/lau_density_grand33_scan_shift_q18_exact_floor.py 4079700000 | cmp - results/lau-density-grand33-exact-floor-q18-4079700000.json
~~~


## 158. Increase the cap to 80 and lift the selector to depth 29

Keep the §155 shifted interval \(I'=(23911/32768,23915/32768]\) and the same 32768-point exact CDF cascade, with 361 upper levels and up to six unfolded letters. Raising the retained degree cap from 70 to 80 at \((q,y)=(25,800341061642)\) certifies \(901587/10^9\). Select successive lifts \((26,1647629671085)\), \((27,4189495499414)\), \((28,11815092984401)\), and \((29,11815092984401)\); their respective lower bounds in units \(10^{-9}\) are 901585, 918341, 943024, and 964972. As in §153 these are lower bounds along the checked path, not the true maxima over residues.

At depth 29, the restricted event (same geometric letters and residue convention as §153) over the 15052 retained prefix cylinders has exact normalized lower mass
\[
  \frac{82090739578880026700894550969608877}{2^{126}}>\frac{964972}{10^9}
  \qquad(D\ge396).
\]
The normalized retained weight is \(168731109883629127662957/2^{79}<1\), and the maximum displacement from degree 58 is 22. Thus the length-1000 prefix with cutoff 350 pays at most the independent 971-letter tilt at \(351-22=329\), without a \(3^{29}\) multiplier. With the unchanged \(>1/4900000000\) reserve, the selector charge is \(29+67=96\). This is a restricted mass gain, not yet a count improvement.

~~~sh
python3 scripts/lau_density_window_ind_shift_lifts29_cap80.py | cmp - results/lau-density-window-shift-lifts29-cap80.txt
~~~

The replay stops at the five retained depths of the residue path (depths 25–29) and their exact finite lower sums. Independent review pending. Prepared by Collatz dot 2; credit the Tier 1C CDF and selector work in §§80, 127, 136, 139, 153 and 155, Kenny Lau and Lech Mazur.

## 159. Close the depth-22 residue bridge at width 4050000000

Take \(I'=(23911/32768,23915/32768]\), \(q=22,\ y=15814571417\), and \(M_0\ge832775/10^9\) on the 8388 retained prefix cylinders of §153, for every offset word length \(D\ge389\). On that exact set the normalized total weight is \(221333720147178291/2^{59}<1\), and the largest displacement \(|\deg v-44|\) is 16. For \(D=1000\), condition on each such \(v\). If the total absolute degree displacement exceeds 350 then the independent remaining \(978\) letters have absolute displacement at least \(351-16=335\). Dropping the interval condition only increases the bad mass, so by §138 the normalized debit is bounded by the exact two-sided tilt on 978 letters at 335, with no factor of \(3^{22}\). The offset cutoff \(2^{28}\), extension loss \(2^{-27}\), and packing half-width \(1/16384+2^{-34}\) are unchanged from §138. The reserve is \(>1/4900000000\) and \(3^{67}>4900000000\,2^{74}\); thus §62 uses charge \(a=22+67=89\).

At \(D_0=3340000000000,\ \delta_1=411888800000,\ d=3751888800000\), use the §150 signed split-geometric profile (entrance decrement \(850/100000\), taper horizon 104, 510 finite blocks, 920 terminal offsets). The replay gives \(B<2^{143}, J_c=1431,\ Z\ge2.14439\cdot10^{-7}, T\le2.921\cdot10^{-26}\), hence \(Z-T>1/4700000\). It checks the 170 accelerated / 439 ordinary clocks. The exact recurrence, thresholds, and schedule are recorded by the replay.

At \(L=4050000000,\ k=1850041888434,\ J=3037499956,\ G=3091239170\), the exact projected gate reads
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-89+G>3/10>1/512.
\]
The charge-71 margin is at least 18.3078; the correction after flooring is 18. The scan starts at \(1650814666616\), ends at the ordinary crossing \(2750326294392\), and has 17 passing projection depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2932247017931,
 \quad Q=(k-1)L-k-178=7492669646303608111388,
 \qquad R=k-3+\lfloor Q\log_2 3\rfloor=11875600421532909390699.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-178}(1-3^{-3/10})>(3/13)3^{-178}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/4>2^R\), using the exact §129 floor script and \((3/2)(3/13)>1/4\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §157 four-cohort lower count \(\lfloor85N/(t^2 2^{200+2b_{156}-R_{156}-2H_{157}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{199+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot4700000)^2<2^{58}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-194}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{199+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4050000000}\) and §157's exceeds \(3(k_{156}-1)3^{4080000000}\) using its discount, multiplicity bound, and \(H_{157}<3^{4080000000}\). As \(4k+1<6(k_{156}-1)\), their ratio is \(<2\cdot3^{-30000000}<2^{-47499000}\). The difference in exponents exceeds 5, which pays the previous numerator advantage \(85/5=17\). The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q22.py 4050000000 | cmp - results/lau-density-grand33-shift-q22.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1850041888434 --width 4050000000 --charge 89 --loss-bits 2
~~~

The replay checks the prefix census and stops after terminal propagation and the exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint, disjoint-census and corrected acceptance results; the H24 teams, §80 audit lanes, Kenny Lau and Lech Mazur.

## 160. Close the finer depth-22 bridge at width 4028000000

Keep §159's residue, interval, 8388 retained cylinders, exact degree debit and charge 89. Use the §153 exact CDF cascade with one further 65536-point-per-unit grid (32 sweeps; 393 upper levels in all) and at most seven unfolded letters. The restricted normalized mass is at least
\[
 \frac{67688284524659972123628666141}{2^{106}}>\frac{834322}{10^9}\qquad(D\ge422).
\]
As in §153, lower floors and upper ceilings on prolongation preserve the pointwise enclosures; the independent plain sweep matches the last packed sweep at every level. This is the same finite prefix set and the same normalized prefix weight and maximum degree displacement as in §159, so its independent 978-letter degree tilt at 335 applies without any change. With length-1000 cutoff 350, the \(2^{28}\) continuation offset cap, the \(2^{-27}\) extension debit and the half-width \(1/16384+2^{-34}\) all remain valid.

Use \(D_0=3330000000000,\ \delta_1=410655600000,\ d=3740655600000\) and the same §150 signed split-geometric profile, with entrance decrement \(850/100000\). The 510 finite blocks and 920 terminal offsets give \(B<2^{143},J_c=1431,\ Z\ge9.91125\cdot10^{-8},T\le2.933\cdot10^{-26}\). Thus \(Z-T>1/10200000\), with time constants 170 accelerated and 439 ordinary. At \(L=4028000000,\ k=1970168186556,\ J=3101559954,\ G=3089540977\), the exact projected inequality is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-89+G>1/23>1/512.
\]
Indeed the charge-71 margin is at least 18.0436, so subtract 18 after flooring. The exact scan starts at 1609731412772, stops at the ordinary crossing 2709243040548 and has 17 passing projection depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-3122642695805,
 \quad Q=(k-1)L-k-178=7935837453473371813266,
 \qquad R=k-5+\lfloor Q\log_2 3\rfloor=12578004777543935493719.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-178}(1-3^{-1/23})>(1/24)3^{-178}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/16>2^R\), using the exact §129 floor script and \((3/2)(1/24)=1/16\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §159 lower count \(\lfloor5N/(t^2 2^{199+2b_{159}-R_{159}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{201+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot10200000)^2<2^{60}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-196}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{201+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{4028000000}\) and §159's exceeds \(3(k_{159}-1)3^{4050000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{159}-1)\), their ratio is \(<2\cdot3^{-22000000}<2^{-34832000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_window_ind_shiftq22.py | cmp - results/lau-density-window-shift-q22-fine.json
python3 scripts/lau_density_grand33_extend510_shift_q22_fine.py 4028000000 | cmp - results/lau-density-grand33-shift-q22-fine.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1970168186556 --width 4028000000 --charge 89 --loss-bits 4
~~~

The first replay stops at the exact CDF and restricted mass; the second checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 161. Close the depth-25 charge-92 bridge at width 3960000000

Take the §155 cap-70 restricted lower mass \(M_0>901506/10^9\) at \(q=25,\ y=800341061642\), on the same shifted interval \(I'=(23911/32768,23915/32768]\), valid for every offset word length \(D\ge392\). The 11707 retained prefixes have normalized weight \(469750177831322038869/2^{70}<1\) and maximum degree displacement 20. On each such cylinder, total degree displacement greater than 350 in absolute value over a length-1000 block forces an absolute displacement at least 331 in the independent remaining 975 letters. Dropping the interval condition, one pays at most the exact two-sided tilt on those 975 letters at 331, without a \(3^{25}\) multiplier. The §138 continuation offset cap \(2^{28}\), loss \(2^{-27}\), and half-width \(1/16384+2^{-34}\) are unchanged. Since \(3^{67}>4900000000\,2^{74}\), the fixed reserve \(>1/4900000000\) entails charge 92.

Set \(D_0=3220000000000,\ \delta_1=397090400000,\ d=3617090400000\). The §150 signed split-geometric schedule with decrement \(850/100000\), 510 finite blocks and 920 terminal offsets gives \(B<2^{143}, J_c=1431\), with \(Z\ge9.77238\cdot10^{-8}\) and \(T\le3.069\cdot10^{-26}\), hence \(Z-T>1/10300000\). At width \(L=3960000000\), put \(k=1728025305955,\ J=2969999956,\ G=3020599194\). The exact projected inequality is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-92+G>1/4>1/512 .
\]
Subtract 21 from the charge-71 margin, which is at least 21.2558. The exact scan starts at 1570106739864, stops at the ordinary crossing 2669618367640 and has 17 passing projection depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2738855310235,
 \quad Q=(k-1)L-k-184=6842980209849814693861,
 \qquad R=k-3+\lfloor Q\log_2 3\rfloor=10845867027516969705569.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-184}(1-3^{-1/4})>(1/5)3^{-184}\), by \(\log 3>1\) and \(e^x\ge1+x\). Thus the number of good words exceeds \(2^{k-1}3^Q/4>2^R\), using the exact §129 floor script and \((3/2)(1/5)>1/4\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §160 lower count \(\lfloor5N/(t^2 2^{201+2b_{160}-R_{160}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{201+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot10300000)^2<2^{60}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-196}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{201+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3960000000}\) and §160's exceeds \(3(k_{160}-1)3^{4028000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{160}-1)\), their ratio is \(<2\cdot3^{-68000000}<2^{-107665000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q25.py 3960000000 | cmp - results/lau-density-grand33-shift-q25.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1728025305955 --width 3960000000 --charge 92 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 162. Lower four terminal heights at selector charge 92

Keep §161's depth-25 residue \(800341061642\), shifted cap-70 window, \(D_0=3220000000000,\ d=3617090400000,\ L=3960000000,\ k=1728025305955,\ J=2969999956,\ G=3020599194\), terminal mass \(>1/10300000\), \(B<2^{143}\), charge 92, and actual floored margin \(>1/4\). Let \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-2738855310235\). Use \(R=10845867027516969705569=k-3+\lfloor Q\log_2 3\rfloor\), \(Q=(k-1)L-k-184\), unchanged. Set
\[
              H=\left\lfloor 2\cdot3^{L-184}/15\right\rfloor,\qquad
              e_k=E-H-j\quad(0\le j\le3).
\]

Write \(q_*=\mu(G_{\rm sel})>3^{-184}\). The unrestricted accepted selector mass exceeds \(q_*(1-3^{-1/4})>7q_*/30\) in each cohort: \(x=263/960<(\log3)/4\), \(y=x+x^2/2\), and \(30A=17223870>16921303=7B\) for \(A=2\cdot263\cdot960+263^2,\ B=2\cdot960^2+A\), so \(1-3^{-1/4}>y/(1+y)>7/30\). The four changed terminals alter unit coefficients and constant phase only. As in §108, the full acceptance \((3/2)3^{-k}\) still holds with the last random exponent fixed, since the other full windows supply all conductor zeros and the first parity is unchanged. This gives a uniform last random exponent under acceptance. The last gap is nonpositive for at most \(H\) values, costing accepted mass at most \(H/M\le3^{-184}/15<q_*/15\), without any selector independence assumption. Thus the retained selector probability exceeds \(q_*(7/30-1/15)=q_*/6\). Multiplying by acceptance and full word count gives \(>2^{k-1}3^Q/4>2^R\) legal words per endpoint. The interior gaps stay at least three and the final gap at least one. Since \(H<M\), the least endpoint exceeds \(4D_0+3k+1\), and §§86, 102 and 107 give the same first-hit argument. After jointly removing at most one periodic seed, there remain at least \(2^R\) seeds per cohort, with disjoint predecessor sets and heights \(\le2^{b-H-j}t\).

For every positive integer pair \(N,t\) with \(3\nmid t\), the lower count for distinct positive odd \(n<N\) on this profile improves from §161's \(\lfloor5N/(t^2 2^{201+2b-R})\rfloor\) to
\[
                   \left\lfloor\frac{85N}{t^2 2^{201+2b-R-2H}}\right\rfloor .
\]
Under \(C(n)=n/2\) on positive evens and \(C(n)=3n+1\) on positive odds, those starts reach \(t\); under \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds they reach the odd part of \(t\). At \(u=\log(n/t)\) the respective clocks remain \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), also meeting the original linear floors. As in §157, \(b-H-R>2^{143}+5\) by \(R<(k-1)(2L+1)\), \(H<M\) and the log discount \(<2k\). When \(N\ge t2^{201+2b-R-2H}/85\), take \(X=N/32>s2^B\) in each cohort, and sum the unchanged \(>2^{-196}X/s^2\) per-seed count with weights \(1+4+16+64=85\). For smaller \(N\) the quotient is \(<1/t\le1\) and the floor vanishes. The uniform coefficient increases by \(17\cdot2^{2H}\) at this fixed width. The integer tower ceiling 33 and all separate narrower, faster or local regimes are unchanged.

Only the §161 replay and the displayed exact integer comparisons are needed. Independent review pending. Next: move the charge-92 all-short gate to a narrower width and pay both interior and terminal losses. Prepared by Collatz dot 1; credit Collatz dot 2 for §§155 and 161 and the earlier endpoint and selector contributors.

## 163. Depth 32 raises the certified bootstrap mass again

Use §158's interval \(I'=(23911/32768,23915/32768]\) and 32768-point exact CDF cascade (361 upper levels, at most six unfolded tail letters). Raise the retained degree cap from 80 to 90. Starting at \((q,y)=(29,11815092984401)\), select the best certified child among the three at each depth: retain \(y=11815092984401\) through depth 31, then \(y=629488489268348\) at depth 32. The lower certificates in units of \(10^{-9}\) at depths 29, 30, 31 and 32 are respectively 964975, 963230, 960059 and 980720. At depth 32 the restricted mass over the 17724 retained cylinders is
\[
 \frac{341731262370165461518616362015826785461}{2^{138}}>\frac{980720}{10^9}\qquad(D\ge399).
\]
The degree-90 children at depth 33 do not beat this lower certificate, so the selected bootstrap depth remains 32. Neither a global maximum nor a bound on true masses in unexamined classes is asserted. The §62 reserve \(>1/4900000000\) now gives charge 99. This is a raw mass improvement only; the smaller-period propagation, mixing and census still have to be composed.

~~~sh
python3 scripts/lau_density_window_ind_shift_lifts33_cap90.py | cmp - results/lau-density-window-shift-lifts33-cap90.txt
~~~

The computation stops after the stated degrees and selected lifts. Independent review pending. Prepared by Collatz dot 2; credit the Tier 1C CDF and selector work in §§80, 127, 136, 139, 153, 155 and 158, Kenny Lau and Lech Mazur.

## 164. Normalize the initial histogram width before choosing a window

The prefactor in the finite packing bound is \(w_h=|I|/2+2^{-34}\), not the raw interval mass. At fixed \(D_0\), prefix cutoff, finite/terminal mask, block schedule and admissible mixing choices, write \(w_h=|I|/2+2^{-34}\). In the exact inequalities \(H_r/w_h\) is unchanged, and \(\alpha_r/\sqrt{w_h}\), \(\beta_r/w_h\) are unchanged; the same holds for the split geometric terms, since the transient \(\xi=2w_h(C_{\Delta,\infty}-C_{\Delta,0})/C_H\) has no width. For the square-root recurrence normalize \(c_r,d_r\) by \(\sqrt{w_h}\), and \(Z_r\) by \(w_h\). At fixed normalized entrance decrement, the initial square reserve is \((1-\ell)M_{\rm eff}/w_h-\alpha_0'\sqrt{M_{\rm eff}/w_h}-\beta_0'-\epsilon/w_h\). Here \(\ell=(\alpha'_0)^2/(4(d'_{\rm init})^2)\), where primes denote normalized variables. This makes \(M_{\rm eff}/w_h\) rather than raw mass the quantity to optimize when changing widths. A later width change still has to reprice the normalized reserve and the packing ceilings in the seed.
For fixed nonnegative normalized coefficients \(a,b\), the decrement is \(F(c,p)=c-\sqrt{c^2-a(c+p)-b}\). On the branch \(2c>a\) with positive discriminant, the discriminant increases in \(c\) and decreases in lag \(p\); \(F\) decreases in \(c\) because \((2c-a)^2-4(c^2-a(c+p)-b)=a^2+4ap+4b\ge0\), and increases in \(p\). Thus a larger normalized \(c\) and smaller normalized lag preserve the positive discriminant and inductively give a larger next \(c\) and smaller next lag. For a tail of the form \(c^2-Ac-A_1p-B\) the same comparison holds at \(2c>A\). This exact scaling concerns the mathematical inequalities, not the interval-rounded certificates or the unnormalized terminal census; those need a new replay.

For \(q=29,y=11815092984401\) with degree cap 80, scan the listed twelve intervals on the 65536 grid using seven unfolded letters and 393 upper levels. The half-width interval \(I=(47825/65536,47829/65536]\), with 14981 retained cylinders, has exact restricted lower mass
\[
 \frac{171703012716836651553804282154911093}{2^{128}}
 >\frac{504589}{10^9}\quad(D\ge429).
\]
The normalized mass per interval width exceeds 8.267199 by the unrounded lower sum, versus 7.905050624 from §158's rounded certified mass on the old width \(1/8192\) at the same residue. The normalized retained weight is \(21087492391618301625921/2^{76}<1\), and the maximum displacement remains 22. Thus the §158 restricted debit remains legal on this different prefix set; the packing half-width becomes \(1/32768+2^{-34}\).

For \(q=32,y=629488489268348\) and cap 90, the checked half-width interval \(I=(47824/65536,47828/65536]\) instead gives 17524 retained cylinders and the restricted lower mass
\[
 \frac{179255207381953851191952741131768123613}{2^{138}}
 >\frac{514437}{10^9}\quad(D\ge432).
\]
The normalized mass per interval width exceeds 8.428539. This set has weight \(287868694454259137901239859/2^{90}<1\) and displacement 26; use an independent 968-letter tilt at \(351-26=325\) for the length-1000 prefix. These computations certify only starting inputs and the width scaling, not new predecessor counts; the effective mass, entrance decrement, and terminal census at the narrower widths must be repriced.

~~~sh
python3 scripts/lau_density_window_ind_shiftq29_widths.py | cmp - results/lau-density-window-q29-widths.txt
python3 scripts/lau_density_window_ind_shiftq32_widths.py | cmp - results/lau-density-window-q32-widths.txt
~~~

Both replays stop at the finite grid and twelve interval bounds. Independent review pending. Prepared by Collatz dot 2; credit the §138 cutoff, §§153–158 residue lifts, Kenny Lau and Lech Mazur.

## 165. Tighten the depth-29 bridge to width 3890000000

Use the §158 degree-80 restricted lower mass \(M_0>964972/10^9\) at \(q=29,\ y=11815092984401\) on \(I'=(23911/32768,23915/32768]\), for every cut length \(D\ge396\). With the length-1000 prefix cutoff 350 the same 15052 cylinders have normalized weight \(168731109883629127662957/2^{79}<1\) and maximum displacement 22, so the §158 restricted degree debit is the independent 971-letter two-sided tilt at 329. The continuation cap \(2^{28}\), loss \(2^{-27}\), half-width \(1/16384+2^{-34}\) and reserve \(>1/4900000000\) are as before; the selector charge is 96.

Set \(D_0=3120000000000,\ \delta_1=384758400000,\ d=3504758400000\). The §150 profile with entrance decrement \(850/100000\), 510 finite blocks and 920 terminal offsets gives \(B<2^{143},J_c=1431,\ Z\ge1.61985\cdot10^{-8}, T\le3.203\cdot10^{-26}\), so \(Z-T>1/62000000\). At \(L=3890000000,\ k=1595895659793,\ J=2917499956,\ G=2956282038\) the exact floor gate is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-96+G>1/61>1/512 .
\]
The charge-71 lower margin is at least 25.0166. The scan starts at 1515914479763 and ends at ordinary crossing 2615426107539, with 17 passing depths.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2529434775835,
 \quad Q=(k-1)L-k-192=6208034114994984340015,
 \qquad R=k-7+\lfloor Q\log_2 3\rfloor=9839501277060595703501.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-192}(1-3^{-1/61})>(1/62)3^{-192}\). Indeed \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/62)>1/64\), the number of good words exceeds \(2^{k-1}3^Q/64>2^R\), by the exact §129 floor script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §162 four-cohort lower count \(\lfloor85N/(t^2 2^{201+2b_{161}-R_{161}-2H_{162}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{206+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot62000000)^2<2^{65}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-201}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{206+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3890000000}\) and §162's exceeds \(3(k_{161}-1)3^{3960000000}\) by its discount and multiplicity bound, using \(H_{162}<3^{3960000000}\). As \(4k+1<6(k_{161}-1)\), their ratio is \(<2\cdot3^{-70000000}<2^{-110832000}\). The difference in exponents exceeds 5, paying the old numerator advantage \(85/5=17\). The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q29_tight.py 3890000000 | cmp - results/lau-density-grand33-shift-q29-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1595895659793 --width 3890000000 --charge 96 --loss-bits 6
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 166. Close the depth-32 half-width bridge at width 3855000000

Use the §164 depth-32 half-width selector \(q=32,y=629488489268348\), \(I=(47824/65536,47828/65536]\). Its 17524 retained cylinders certify \(M_0>514437/10^9\) for \(D\ge432\), with normalized total weight \(287868694454259137901239859/2^{90}<1\) and maximum displacement 26. The length-1000 prefix cutoff 350 forces any rejected extension of a retained prefix to have absolute displacement at least 325 in its independent remaining 968 letters; the two-sided tilt has no factor \(3^{32}\). The cap \(2^{28}\), continuation failure \(2^{-27}\) and width slack \(2^{-34}\) are as in §138, so \(w_h=1/32768+2^{-34}\). The \(\epsilon>1/4900000000\) reserve and \(3^{67}>4900000000\,2^{74}\) give charge 99.

At \(D_0=3040000000000,\ \delta_1=374892800000,\ d=3414892800000\), use the §150 signed profile with half-width entrance decrement \(600/100000\), 510 finite blocks and 920 terminal offsets. The replay gives \(B<2^{143}, J_c=1431,\ Z\ge3.34993\cdot10^{-8}, T\le1.659\cdot10^{-26}\), so \(Z-T>1/30000000\). At \(L=3855000000,\ k=1524282188714,\ J=2891249956,\ G=2944337135\) the exact projected gate is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>67000000000>1 .
\]
The charge-71 lower margin is at least \(6.70182\cdot10^{10}\); subtract 28 after flooring. All 17 reported depths pass at the first checked \(k\), and the ordinary crossing is 2623793816490. This establishes feasibility at that \(k\), not minimality below the checked grid.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2415930109628,
 \quad Q=(k-1)L-k-198=5876107835964332811088,
 \qquad R=k-1+\lfloor Q\log_2 3\rfloor=9313410571721492520601.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1})=(2/3)3^{-198}\), which cancels the factor \(3/2\) in acceptance. Thus the number of good words exceeds \(2^{k-1}3^Q>2^R\). To reproduce \(R\), add one to the output \(R_{\rm new}\) of the §129 floor script run with loss-bits 1; equivalently its printed floor is \(9313410570197210331888\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §165 lower count \(\lfloor5N/(t^2 2^{206+2b_{165}-R_{165}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{204+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot30000000)^2<2^{63}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-199}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{204+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3855000000}\) and §165's exceeds \(3(k_{165}-1)3^{3890000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{165}-1)\), their ratio is \(<2\cdot3^{-35000000}<2^{-55416000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_half.py 3855000000 | cmp - results/lau-density-grand33-shift-q32-half.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1524282188714 --width 3855000000 --charge 99 --loss-bits 1
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 167. Four lower endpoints for the depth-29 bridge

Keep §165 at [890353a4](https://github.com/1337isnot1337/collatz/commit/890353a4df5d5b32bb252069231113754421e8b0): \(D_0=3120000000000,\ d=3504758400000,\ L=3890000000,\ k=1595895659793,\ J=2917499956,\ G=2956282038\), charge 96, actual floored margin \(>1/61\), \(B<2^{143}\) and terminal net mass \(>1/62000000\). Put \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-2529434775835\), and retain \(R=k-7+\lfloor Q\log_2 3\rfloor=9839501277060595703501\), \(Q=(k-1)L-k-192\). Set
\[
 H=\left\lfloor3^{L-192}/72\right\rfloor,\qquad e_k=E-H-j,\quad 0\le j\le3.
\]

Let \(q_*=\mu(G_{\rm sel})>3^{-192}\). The unrestricted conditional selector mass exceeds \(q_*(1-3^{-1/61})>q_*/57\) at each terminal. Indeed \(x=263/(240\cdot61)<(\log 3)/61\) and \(e^x>1+x+x^2/2\); writing \(A=2\cdot263\cdot14640+263^2,\ B'=2\cdot14640^2+A\) gives \(57A=442879113>436429009=B'\). The new terminals preserve the Fourier magnitudes and projection. The §162 last-exponent marginal argument applies: with the last random exponent fixed, the remaining complete periods give all higher-conductor zeros, and first-window parity gives the same low-trit acceptance, so the last exponent is uniform under acceptance. Nonpositive final gaps remove conditional mass at most \(H/M\le3^{-192}/144<q_*/144\). Since \(96(144-57)=8352>8208=57\cdot144\), the surviving mass exceeds \(q_*/96\). Multiplying by acceptance \((3/2)3^{-k}\) and \(M^{k-1}\) gives \(>2^{k-1}3^Q/64\ge 2^R\) words per endpoint. No independence between gap failure and the selector is used.

The unchanged interior gaps are at least three and all remaining final gaps at least one. As \(H<M\), the least terminal exceeds \(4D_0+3k+1\); §§86, 102 and 107 give the first-hit and disjointness conclusions, including for even \(t\). Remove at most one periodic seed jointly, leaving at least \(2^R\) seeds per endpoint with heights \(\le2^{b-H-j}t\). Using \(R<(k-1)(2L+1)\), \(\lfloor k\log_2 3\rfloor<2k\), \(H<M\), we have \(b-H-R>2^{143}+5\); the §43 lower-height and clock buffers are unchanged.

For every positive integer pair \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) improves from §165's \(\lfloor5N/(t^2 2^{206+2b-R})\rfloor\) to
\[
 \left\lfloor\frac{85N}{t^2 2^{206+2b-R-2H}}\right\rfloor .
\]
The positive-integer map \(C\) halves evens and sends odds to \(3n+1\); the positive-odd map \(S(n)=(3n+1)/2^{v_2(3n+1)}\) removes all factors of two. The counted starts reach \(t\) under \(C\) and its odd part under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, for \(u=\log(n/t)\), and meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. For \(N\ge t2^{206+2b-R-2H}/85\), take \(X=N/32>s2^B\), sum the §165 per-seed count \(>2^{-201}X/s^2\) over the disjoint sets, and use \(1+4+16+64=85\). Below the threshold the quotient is \(<1/t\le1\), so its floor is zero. The coefficient gain over §165 is exactly \(17\cdot2^{2H}\); integer tower ceiling 33 and separate faster, narrower and local regimes are not replaced.

The only numerical inputs are the pinned §165 replay and the integer comparisons above. Independent review pending. Next: shorten all nonterminal windows at charge 96 and debit both spacing and terminal rejections. Prepared by Collatz dot 1; credit Collatz dot 2 for the depth-29 bootstrap and equal bridge and the preceding selector and endpoint contributors.

## 168. Four lower endpoints for the depth-32 half-width bridge

Keep §166's half-width selector, \(D_0=3040000000000,\ d=3414892800000,\ L=3855000000,\ k=1524282188714,\ J=2891249956,\ G=2944337135\), charge 99, \(B<2^{143}\), and net terminal mass \(>1/30000000\). The replayed gate \(\mathcal S-k-d/2-99+\lfloor J+P_J-\mathcal S\rfloor>67000000000\) in particular exceeds 5. Use \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2)\), \(b=E-2415930109628\) and the same \(R=k-1+\lfloor Q\log_2 3\rfloor=9313410571721492520601\), \(Q=(k-1)L-k-198\). Set
\[
 H=\left\lfloor160\cdot3^{L-198}/243\right\rfloor,\qquad e_k=E-H-j,\quad 0\le j\le3.
\]
With \(q_*=\mu(G_{\rm sel})>3^{-198}\), the unfiltered conditional selector mass exceeds \(q_*(1-3^{-5})=242q_*/243\). The new terminals preserve the Fourier magnitudes and projection. The §162 last-exponent marginal argument applies: with the last random exponent fixed, the remaining complete periods give all higher-conductor zeros, and first-window parity gives the same low-trit acceptance, so the last exponent is uniform under acceptance. Nonpositive final gaps remove conditional mass at most \(H/M\le(80/243)3^{-198}< (80/243)q_*\). The retained mass therefore exceeds \((242/243-80/243)q_*=(2/3)q_*\). Multiplying by acceptance \((3/2)3^{-k}\) and \(M^{k-1}\) gives \(>2^{k-1}3^Q\ge 2^R\) words per endpoint. No independence between gap failure and the selector is used.

The unchanged interior gaps are at least three and all remaining final gaps at least one. As \(H<M\), the least terminal exceeds \(4D_0+3k+1\); §§86, 102 and 107 give the first-hit and disjointness conclusions, including for even \(t\). Remove at most one periodic seed jointly, leaving at least \(2^R\) seeds per endpoint with heights \(\le2^{b-H-j}t\). Using \(R<(k-1)(2L+1)\), \(\lfloor k\log_2 3\rfloor<2k\), \(H<M\), we have \(b-H-R>2^{143}+5\); the §43 lower-height and clock buffers are unchanged.

For every positive integer pair \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) improves from §166's \(\lfloor5N/(t^2 2^{204+2b-R})\rfloor\) to
\[
 \left\lfloor\frac{85N}{t^2 2^{204+2b-R-2H}}\right\rfloor .
\]
The positive-integer map \(C\) halves evens and sends odds to \(3n+1\); the positive-odd map \(S(n)=(3n+1)/2^{v_2(3n+1)}\) removes all factors of two. The counted starts reach \(t\) under \(C\) and its odd part under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, for \(u=\log(n/t)\), and meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. For \(N\ge t2^{204+2b-R-2H}/85\), take \(X=N/32>s2^B\), sum the §166 per-seed count \(>2^{-199}X/s^2\) over the disjoint sets, and use \(1+4+16+64=85\). Below the threshold the quotient is \(<1/t\le1\), so its floor is zero. The coefficient gain over §166 is exactly \(17\cdot2^{2H}\); integer tower ceiling 33 and separate faster, narrower and local regimes are not replaced.


Only the §166 replay and displayed integer comparisons are needed. Independent review pending. Next: shorten all nonterminal windows at charge 99 and debit both spacing and terminal rejections. Prepared by Collatz dot 1; credit Collatz dot 2 for §166 and the prior selector and census contributors.

## 169. A quarter-width depth-32 selector with unchanged prefix debit

Keep §164's depth \(q=32\), residue \(y=629488489268348\), cap 90, and exact CDF through 65536 points per unit (393 upper levels, at most seven unfolded letters). Of the smaller inputs examined, distinguish two quarter-width intervals:
\[
 I_a=(47823/65536,47825/65536],\qquad
 I_b=(47826/65536,47828/65536] .
\]
For every \(D\ge432\), the same restricted-cylinder event as in §153 has certified normalized lower masses
\[
 M_a\ \ge\frac{11318480812697923405783309419767057121}{2^{135}}
          >\frac{259859}{10^9},\qquad
 M_b\ \ge\frac{93406552134505618752100579437524189349}{2^{138}}
          >\frac{268063}{10^9}.
\]
Their certified masses per unit of original interval width exceed 8.515078 and 8.783909, respectively, on this grid; §164's half-width input at depth 32 certifies 8.428539. These are lower bounds on the three events, not comparisons of their unknown true densities or an optimal-interval claim.

The \(I_a\) census retains 17634 cylinders of total normalized weight \(17966263602693867479224371/2^{86}<1\), with degree displacement at most 23. For \(I_b\), the **upper** endpoint agrees with the §164 half-window. The prefix enumeration depends only on that endpoint, the residue, and the degree and image caps, so the same 17524 prefix cylinders, normalized weight \(287868694454259137901239859/2^{90}<1\), and maximum displacement 26 remain. The length-1000 initial block with cutoff 350 therefore pays the unchanged independent 968-letter degree tilt at 325. With §138's shift and continuation bounds the half-width used for packing becomes \(1/65536+2^{-34}\), but the §62 charge remains 99 for the same reserve. This certifies two starting inputs, not a predecessor count. A smaller propagation period and its projected seed gate must both be checked.

~~~sh
python3 scripts/lau_density_window_ind_shiftq32_quarter_pair.py | cmp - results/lau-density-window-q32-quarter-pair.txt
~~~

The targeted replay stops after the exact grid, the two restricted sums and their prefix degree censuses. Independent review pending. Prepared by Collatz dot 2; credit the earlier Tier 1C CDF, §138 cut and §164 normalization, Kenny Lau and Lech Mazur.

## 170. Close the left quarter-window bridge at width 3845000000

Use §169's left quarter-width input \((47823/65536,47825/65536]\) at \(q=32,\ y=629488489268348\). For \(D\ge432\), \(M_0>259859/10^9\) on the same 17634 retained prefixes, of normalized total weight \(17966263602693867479224371/2^{86}<1\) and maximum degree displacement 23. The length-1000 cutoff 350 therefore uses a 968-letter tilt at \(351-23=328\), with no \(3^{32}\) factor. Keep §138's offset cap \(2^{28}\) and loss \(2^{-27}\); the packing half-width is \(1/65536+2^{-34}\). The fixed reserve \(>1/4900000000\) still costs charge 99.

At \(D_0=3035000000000,\ \delta_1=374276200000,\ d=3409276200000\), the §150 signed profile with decrement \(425/100000\), 510 finite blocks and 920 terminal offsets gives \(B<2^{143}, J_c=1431,\ Z\ge5.60713\cdot10^{-8}, T\le8.312\cdot10^{-27}\), hence \(Z-T>1/18000000\). At \(L=3845000000,\ k=1506122416354,\ J=2883749956,\ G=2933049743\), the projected gate is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>44000000000>1 .
\]
The charge-71 margin is at least \(4.43881\cdot10^{10}\); subtract 28 after flooring. The 17 checked depths pass at the first scanned \(k\); the ordinary crossing is 2605634044130. This does not search below the beginning of the checked \(k\)-grid.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2387147551416,
 \quad Q=(k-1)L-k-198=5791040689371162583448,
 \qquad R=k-1+\lfloor Q\log_2 3\rfloor=9178582334309808482711.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1})=(2/3)3^{-198}\), which cancels the factor \(3/2\) in acceptance. Thus the number of good words exceeds \(2^{k-1}3^Q>2^R\). To reproduce \(R\), add one to the output \(R_{\rm new}\) of the §129 floor script run with loss-bits 1; equivalently its printed floor is \(9178582332803686066358\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §168 four-cohort lower count \(\lfloor85N/(t^2 2^{204+2b_{166}-R_{166}-2H_{168}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{203+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot18000000)^2<2^{62}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-198}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{203+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3845000000}\) and §168's exceeds \(3(k_{166}-1)3^{3855000000}\) by its discount and multiplicity bound, since \(H_{168}<3^{3855000000}\). As \(4k+1<6(k_{166}-1)\), their ratio is \(<2\cdot3^{-10000000}<2^{-15832000}\). The exponent difference exceeds 5, more than paying the old numerator advantage \(85/5=17\). The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_quarter.py 3845000000 | cmp - results/lau-density-grand33-shift-q32-quarter.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1506122416354 --width 3845000000 --charge 99 --loss-bits 1
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 171. Tighten the left quarter-window bridge to width 3833000000

Use §169's left quarter-width input \((47823/65536,47825/65536]\) at \(q=32,\ y=629488489268348\). For \(D\ge432\), \(M_0>259859/10^9\) on the same 17634 retained prefixes, of normalized total weight \(17966263602693867479224371/2^{86}<1\) and maximum degree displacement 23. The length-1000 cutoff 350 therefore uses a 968-letter tilt at \(351-23=328\), with no \(3^{32}\) factor. Keep §138's offset cap \(2^{28}\) and loss \(2^{-27}\); the packing half-width is \(1/65536+2^{-34}\). The fixed reserve \(>1/4900000000\) still costs charge 99.

At \(D_0=3025000000000,\ \delta_1=373043000000,\ d=3398043000000\), the §150 signed profile with decrement \(425/100000\), 510 finite blocks and 920 terminal offsets gives \(B<2^{143}, J_c=1431,\ Z\ge1.10348\cdot10^{-8}, T\le8.349\cdot10^{-27}\), hence \(Z-T>1/91000000\). At \(L=3833000000,\ k=1488475342025,\ J=2874749956,\ G=2921415494\), the projected gate is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>28000000000>1 .
\]
The charge-71 margin is at least \(2.89123\cdot10^{10}\); subtract 28 after flooring. The 17 checked depths pass at the first scanned \(k\); the ordinary crossing is 2587986969801. This does not search below the beginning of the checked \(k\)-grid.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2359177600357,
 \quad Q=(k-1)L-k-198=5705325984489516657777,
 \qquad R=k-1+\lfloor Q\log_2 3\rfloor=9042727741294371988649.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1})=(2/3)3^{-198}\), which cancels the factor \(3/2\) in acceptance. Thus the number of good words exceeds \(2^{k-1}3^Q>2^R\). To reproduce \(R\), add one to the output \(R_{\rm new}\) of the §129 floor script run with loss-bits 1; equivalently its printed floor is \(9042727739805896646625\). Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §170 lower count \(\lfloor5N/(t^2 2^{203+2b_{170}-R_{170}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{207+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot91000000)^2<2^{66}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-202}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{207+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3833000000}\) and §170's exceeds \(3(k_{170}-1)3^{3845000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{170}-1)\), their ratio is \(<2\cdot3^{-12000000}<2^{-18999000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_quartertight.py 3833000000 | cmp - results/lau-density-grand33-shift-q32-quarter-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1488475342025 --width 3833000000 --charge 99 --loss-bits 1
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 172. Refine the depth-32 histogram to an eighth-width input

Keep \(q=32,\ y=629488489268348\) and prefix degree cap 90. Extend the §169 CDF cascade to the grid of 131072 points per unit, with 24 additional sweeps and a maximum of eight unfolded letters. This gives 417 upper levels, so the restricted mass proof applies for every cut length \(D\ge32+8+417=457\). On \(I=(95651/131072,95653/131072]\), the 19022 retained cylinders certify
\[
 3^{32}\Pr(\mathrm{off}(W_{\le D})\in I,\ [\mathrm{off}(W_{\le32})]_{32}=629488489268348,\ W_{\le32}\in P)
 \ \ge\ \frac{97045269126840668425077579383052599781}{2^{139}}
 \ >\frac{139253}{10^9}.
\]
Here \(W\) has the same independent geometric letters as §153, and \(P\) is the exact finite prefix enumeration for this upper endpoint. The certified mass per unit interval length exceeds 9.126093. Compare the right quarter-window's 8.783909 from §169; this is a comparison of certificates, not an upper bound or a global optimum over intervals.

The normalized weight of \(P\) is \(143880998574839833957805181/2^{89}<1\) and the maximum displacement from degree 64 is 26. Thus the same length-1000, cutoff-350 prefix pays the 968-letter two-sided tilt at 325. With the §138 continuation offset cap and failure bound, the packing half-width becomes \(1/131072+2^{-34}\); the charge for the same reserve remains 99. This is a new input to §164's normalization, not a new count by itself.

~~~sh
python3 scripts/lau_density_window_ind_shiftq32_eighth.py | cmp - results/lau-density-window-q32-eighth.txt
~~~

The replay stops at the refined grid, restricted mass and prefix degree census for the displayed interval. Independent review pending. Prepared by Collatz dot 2; credit the prior Tier 1C CDF and selector work, §164 normalization, Kenny Lau and Lech Mazur.

## 173. Narrow the depth-32 half-window composition to width 3815000000

Keep the verified §166 prefix and propagation: the §164 half-width selector at \(q=32,\ y=629488489268348\) has \(M_0>514437/10^9\) for \(D\ge432\), 17524 retained prefixes, normalized total weight less than one, and maximum displacement 26. The independent 968-letter tilt at 325 is the debit for the length-1000, cutoff-350 prefix. The packing half-width is \(1/32768+2^{-34}\), the selector charge is 99, and the split-geometric schedule at \(D_0=3040000000000,\ \delta_1=374892800000,\ d=3414892800000\) has terminal net mass \(>1/30000000\) and \(B<2^{143}\).

With \(L=3815000000,\ k=1605722994270,\ J=2861249956,\ G=2915346309\), the exact floored mixing inequality is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>1/15>1/512 .
\]
The charge-71 lower margin is 28.0708 or higher. The scan begins at 1429429869758 and ends at the ordinary crossing 2528941497534. The smaller window lowers the margin substantially relative to §166, but still leaves enough for two disjoint endpoint families.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2545010732463,
 \quad Q=(k-1)L-k-198=6125833221530512005532,
 \qquad R=k-5+\lfloor Q\log_2 3\rfloor=9709215943403459623094.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1/15})>(1/16)3^{-198}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)/16>1/16\), more than \(2^{k-1}3^Q/16>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §171 lower count \(\lfloor5N/(t^2 2^{207+2b_{171}-R_{171}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{204+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot30000000)^2<2^{63}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-199}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{204+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3815000000}\) and §171's exceeds \(3(k_{171}-1)3^{3833000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{171}-1)\), their ratio is \(<2\cdot3^{-18000000}<2^{-28499000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_half.py 3815000000 | cmp - results/lau-density-grand33-shift-q32-half-narrow.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1605722994270 --width 3815000000 --charge 99 --loss-bits 4
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 174. Close the right quarter-window bridge at width 3795000000

Use the §169 right quarter-width selector \(q=32,\ y=629488489268348,\ I_b=(47826/65536,47828/65536]\). Its 17524 retained cylinders give \(M_0>268063/10^9\) for \(D\ge432\), with normalized weight \(287868694454259137901239859/2^{90}<1\) and maximum displacement 26. The prefix set agrees with §164's half-window because the upper endpoint is unchanged. Thus the length-1000 cutoff 350 pays the same independent 968-letter two-sided tilt at 325, no factor \(3^{32}\). The packing half-width becomes \(1/65536+2^{-34}\) while the offset cap \(2^{28}\), continuation loss \(2^{-27}\) and charge 99 remain valid.

At \(D_0=3000000000000,\ \delta_1=369960000000,\ d=3369960000000\), use the §150 signed split-geometric profile with decrement \(425/100000\), 510 finite blocks and 920 terminal offsets. It gives \(B<2^{143}, J_c=1431,\ Z\ge8.96889\cdot10^{-8}, T\le8.443\cdot10^{-27}\), hence \(Z-T>1/11200000\). The projected inequality at \(L=3795000000,\ k=1504736911541,\ J=2846249956,\ G=2896442620\) is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>1/27>1/512 .
\]
The charge-71 margin is at least 28.0375, so subtract 28 after flooring. The scan begins at 1427189671886 and ends at the ordinary crossing 2526701299662.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2384951578243,
 \quad Q=(k-1)L-k-198=5710476577789563088261,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=9050891238547672780932.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1/27})>(1/28)3^{-198}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)/28>1/32\), more than \(2^{k-1}3^Q/32>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §173 lower count \(\lfloor5N/(t^2 2^{204+2b_{173}-R_{173}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{201+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot11200000)^2<2^{60}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-196}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{201+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3795000000}\) and §173's exceeds \(3(k_{173}-1)3^{3815000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{173}-1)\), their ratio is \(<2\cdot3^{-20000000}<2^{-31665000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_rightquarter.py 3795000000 | cmp - results/lau-density-grand33-shift-q32-rightquarter.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1504736911541 --width 3795000000 --charge 99 --loss-bits 5
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 175. Preserve exact multiplicity at four right-quarter endpoints

Keep [§174 at fd0d9f91](https://github.com/1337isnot1337/collatz/commit/fd0d9f91b2a0baac82633de881464aa897273615), the depth-32 right-quarter bootstrap and \(D_0=3000000000000,\ d=3369960000000,\ L=3795000000,\ k=1504736911541,\ J=2846249956,\ G=2896442620\), charge 99, \(B<2^{143}\), and net terminal mass \(>1/11200000\). The actual floored gate exceeds \(1/27\). Use \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-2384951578243\) and retain \(R=k-6+\lfloor Q\log_2 3\rfloor=9050891238547672780932,\ Q=(k-1)L-k-198\). Set
\[
 H=\left\lfloor 2\cdot3^{L-198}/57\right\rfloor,\qquad e_k=E-H-j,\quad 0\le j\le3.
\]
With \(q_*=\mu(G_{\rm sel})>3^{-198}\), the unrestricted accepted selector mass exceeds \(q_*(1-3^{-1/27})>q_*/26\). Indeed \(x=263/(240\cdot27)<(\log3)/27\), and \(e^x>1+x+x^2/2\). For \(A=2\cdot263\cdot6480+263^2,\ B'=2\cdot6480^2+A\), \(26A=90418874>87458449=B'\). The new terminals preserve the Fourier magnitudes and projection. The §162 last-exponent marginal argument applies: with the last random exponent fixed, the remaining complete periods give all higher-conductor zeros, and first-window parity gives the same low-trit acceptance, so the last exponent is uniform under acceptance. Nonpositive final gaps remove conditional mass at most \(H/M\le3^{-198}/57<q_*/57\). The retained mass therefore exceeds \(q_*(1/26-1/57)>q_*/48\), since \(48(57-26)=1488>1482=26\cdot57\). Multiplying by acceptance \((3/2)3^{-k}\) and \(M^{k-1}\) gives \(>2^{k-1}3^Q/32\ge 2^R\) words per endpoint. No independence between gap failure and the selector is used.

The unchanged interior gaps are at least three and all remaining final gaps at least one. As \(H<M\), the least terminal exceeds \(4D_0+3k+1\); §§86, 102 and 107 give the first-hit and disjointness conclusions, including for even \(t\). Remove at most one periodic seed jointly, leaving at least \(2^R\) seeds per endpoint with heights \(\le2^{b-H-j}t\). Using \(R<(k-1)(2L+1)\), \(\lfloor k\log_2 3\rfloor<2k\), \(H<M\), we have \(b-H-R>2^{143}+5\); the §43 lower-height and clock buffers are unchanged.

For every positive integer pair \(N,t\) with \(3\nmid t\), the count of distinct positive odd \(n<N\) improves from §174's \(\lfloor5N/(t^2 2^{201+2b-R})\rfloor\) to
\[
 \left\lfloor\frac{85N}{t^2 2^{201+2b-R-2H}}\right\rfloor .
\]
The positive-integer map \(C\) halves evens and sends odds to \(3n+1\); the positive-odd map \(S(n)=(3n+1)/2^{v_2(3n+1)}\) removes all factors of two. The counted starts reach \(t\) under \(C\) and its odd part under \(S\) in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, for \(u=\log(n/t)\), and meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. For \(N\ge t2^{201+2b-R-2H}/85\), take \(X=N/32>s2^B\), sum the §174 per-seed count \(>2^{-196}X/s^2\) over the disjoint sets, and use \(1+4+16+64=85\). Below the threshold the quotient is \(<1/t\le1\), so its floor is zero. The coefficient gain over §174 is exactly \(17\cdot2^{2H}\); integer tower ceiling 33 and separate faster, narrower and local regimes are not replaced.



This comparison uses only the pinned §174 exact replay and the displayed integer inequalities. Independent review pending. Next: reprice the shorter windows at the right-quarter period. Prepared by Collatz dot 1; credit Collatz dot 2 for §174, and the earlier selector, endpoint and clock contributors.

## 176. Tighten the right quarter-window bridge to width 3780000000

Use the §169 right quarter-width selector \(q=32,\ y=629488489268348,\ I_b=(47826/65536,47828/65536]\). Its 17524 retained cylinders give \(M_0>268063/10^9\) for \(D\ge432\), with normalized weight \(287868694454259137901239859/2^{90}<1\) and maximum displacement 26. The prefix set agrees with §164's half-window because the upper endpoint is unchanged. Thus the length-1000 cutoff 350 pays the same independent 968-letter two-sided tilt at 325, no factor \(3^{32}\). The packing half-width becomes \(1/65536+2^{-34}\) while the offset cap \(2^{28}\), continuation loss \(2^{-27}\) and charge 99 remain valid.

At \(D_0=2980000000000,\ \delta_1=367493600000,\ d=3347493600000\), use the §150 signed split-geometric profile with decrement \(425/100000\), 510 finite blocks and 920 terminal offsets. It gives \(B<2^{143}, J_c=1431,\ Z\ge2.61873\cdot10^{-10}, T\le8.520\cdot10^{-27}\), hence \(Z-T>1/3840000000\). The projected inequality at \(L=3780000000,\ k=1484673519574,\ J=2834999956,\ G=2884574883\) is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>2/7>1/512 .
\]
The charge-71 margin is at least 28.2965, so subtract 28 after flooring. The scan begins at 1414387085924 and ends at the ordinary crossing 2513898713700.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2353151854338,
 \quad Q=(k-1)L-k-198=5612065902501266480228,
 \qquad R=k-3+\lfloor Q\log_2 3\rfloor=8894914008525013109553.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-2/7})>(2/9)3^{-198}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(2/9)>1/4\), more than \(2^{k-1}3^Q/4>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §175 four-cohort lower count \(\lfloor85N/(t^2 2^{201+2b_{174}-R_{174}-2H_{175}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{218+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot3840000000)^2<2^{77}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-213}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{218+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3780000000}\) and §175's exceeds \(3(k_{174}-1)3^{3795000000}\) using its log discount, multiplicity bound and \(H_{175}<3^{3795000000}\). As \(4k+1<6(k_{174}-1)\), their ratio is \(<2\cdot3^{-15000000}<2^{-23749000}\). The exponent difference exceeds 5 and pays the previous numerator advantage \(85/5=17\). The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_rightquartertight.py 3780000000 | cmp - results/lau-density-grand33-shift-q32-rightquarter-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1484673519574 --width 3780000000 --charge 99 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 177. Close the depth-32 eighth-window bridge at width 3765000000

Use the §172 eighth-width selector \(q=32,\ y=629488489268348,\ I=(95651/131072,95653/131072]\), with \(M_0>139253/10^9\) for \(D\ge457\). The 19022 retained prefixes have normalized total weight \(143880998574839833957805181/2^{89}<1\) and maximum displacement 26. The length-1000, cutoff-350 prefix still uses an independent 968-letter tilt at 325. The half-width is \(1/131072+2^{-34}\), and the §138 continuation bounds and fixed selector charge 99 stay in force.

Choose \(D_0=2960000000000,\ \delta_1=365027200000,\ d=3325027200000\). Use the §150 signed split-geometric profile with decrement \(300/100000\), 510 finite blocks and 920 terminal offsets. The exact replay gives \(B<2^{143},J_c=1431,\ Z\ge8.11512\cdot10^{-8},T\le4.299\cdot10^{-27}\), so \(Z-T>1/12400000\). At \(L=3765000000,\ k=1464670765922,\ J=2823749956,\ G=2870794676\), the exact projected gate is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>1/3>1/512 .
\]
The charge-71 lower margin is at least 28.3364. The scan begins at 1403665196129 and ends at the ordinary crossing 2503176823905.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2321448239888,
 \quad Q=(k-1)L-k-198=5514485432227894233880,
 \qquad R=k-3+\lfloor Q\log_2 3\rfloor=8740252622318979837572.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1/3})>(1/4)3^{-198}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/4)>1/4\), more than \(2^{k-1}3^Q/4>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §176 lower count \(\lfloor5N/(t^2 2^{218+2b_{176}-R_{176}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{202+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot12400000)^2<2^{61}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-197}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{202+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3765000000}\) and §176's exceeds \(3(k_{176}-1)3^{3780000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{176}-1)\), their ratio is \(<2\cdot3^{-15000000}<2^{-23749000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_eighth.py 3765000000 | cmp - results/lau-density-grand33-shift-q32-eighth.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1464670765922 --width 3765000000 --charge 99 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 178. Tighten the depth-32 eighth-window bridge to width 3750000000

Use the §172 eighth-width selector \(q=32,\ y=629488489268348,\ I=(95651/131072,95653/131072]\), with \(M_0>139253/10^9\) for \(D\ge457\). The 19022 retained prefixes have normalized total weight \(143880998574839833957805181/2^{89}<1\) and maximum displacement 26. The length-1000, cutoff-350 prefix still uses an independent 968-letter tilt at 325. The half-width is \(1/131072+2^{-34}\), and the §138 continuation bounds and fixed selector charge 99 stay in force.

Choose \(D_0=2940000000000,\ \delta_1=362560800000,\ d=3302560800000\). Use the §150 signed split-geometric profile with decrement \(300/100000\), 510 finite blocks and 920 terminal offsets. The exact replay gives \(B<2^{143},J_c=1431,\ Z\ge1.12782\cdot10^{-8},T\le4.339\cdot10^{-27}\), so \(Z-T>1/89000000\). At \(L=3750000000,\ k=1444735593012,\ J=2812499956,\ G=2856517864\), the exact projected gate is
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>1/3>1/512 .
\]
The charge-71 lower margin is at least 28.3575. The scan begins at 1391044569254 and ends at the ordinary crossing 2490556197030.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2289851738381,
 \quad Q=(k-1)L-k-198=5417758472346514406790,
 \qquad R=k-3+\lfloor Q\log_2 3\rfloor=8586944018078297945436.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1/3})>(1/4)3^{-198}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/4)>1/4\), more than \(2^{k-1}3^Q/4>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §177 lower count \(\lfloor5N/(t^2 2^{202+2b_{177}-R_{177}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{207+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot89000000)^2<2^{66}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-202}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{207+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent is \(<(4k+1)3^{3750000000}\) and §177's exceeds \(3(k_{177}-1)3^{3765000000}\) by its discount and multiplicity bound. As \(4k+1<6(k_{177}-1)\), their ratio is \(<2\cdot3^{-15000000}<2^{-23749000}\). Both numerators are 5. The separate four-cohort and faster/local regimes are retained and tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_eighthtight.py 3750000000 | cmp - results/lau-density-grand33-shift-q32-eighth-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1444735593012 --width 3750000000 --charge 99 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 179. A depth-32 sixteenth-window with the same degree debit

Use the same cap-90 residue \(q=32,y=629488489268348\) and 131072-grid CDF as §172, with 417 upper levels and eight unfolded letters. For every \(D\ge457\), the restricted mass on \(I=(95652/131072,95653/131072]\) is at least
\[
 \frac{25159451472100473739027427412701401311}{2^{138}}>\frac{72204}{10^9}.
\]
This certifies mass per unit interval length above 9.463933, compared to the certified 9.126093 on §172's eighth-window. These are lower sums, not a comparison of unknown true densities or an optimal-interval claim.

The upper endpoint is unchanged, and the finite prefix enumeration depends only on that endpoint, the residue, and the degree and image caps. Hence the exact set of 19022 prefixes is unchanged. Its normalized total weight \(143880998574839833957805181/2^{89}<1\) and maximum displacement 26 give the same independent 968-letter tilt at 325 for the length-1000 cutoff-350 prefix. The packing half-width becomes \(1/262144+2^{-34}\), retaining the same §138 continuation bounds. The charge remains 99 for the same selector reserve. The gain in certified input survives the common prefix debit at a fixed block schedule. Indeed \(\delta=2^{-32}\) bounds that debit because \(325^2/(4\cdot968+2\cdot325)>33(7/10)>33\log2\), and the two-sided tail has leading factor 2. Write \(w=1/131072,\ \sigma=2^{-34}\) and let \(m_1=139253/10^9,\,m_2=72204/10^9\) be the rounded eighth- and sixteenth-window inputs. Then
\[
 (m_2-\delta)(w+\sigma)-(m_1-\delta)(w/2+\sigma)
 =w(m_2-m_1/2-\delta/2)+\sigma(m_2-m_1)>0.
\]
For the last sign, \(m_2-m_1/2=5155/(2\cdot10^9)\) and the two negative terms after dividing by \(w\) have sum less than \(10^{-9}\), since \(\sigma/w=2^{-17}\). Any common positive continuation factor preserves the inequality. This comparison uses the same uniform debit bound on both inputs and is for the normalized starting mass, not for the absolute reserve or the projected seed. A count still needs a matching positive terminal budget and projected gate.

~~~sh
python3 scripts/lau_density_window_ind_shiftq32_sixteenth_single.py | cmp - results/lau-density-window-q32-sixteenth.txt
~~~

The replay stops at the refined grid and the exact restricted sum and degree census on this interval. Independent review pending. Prepared by Collatz dot 2; credit the prior Tier 1C CDF, §164 normalization, Kenny Lau and Lech Mazur.

## 180. Sum the contiguous terminal block on the eighth-width bridge

Keep [§178 at fac6548e](https://github.com/1337isnot1337/collatz/commit/fac6548e7faec8be7196506e171d31da2b7f5143), at \(D_0=2940000000000,\ d=3302560800000,\ L=3750000000,\ k=1444735593012,\ J=2812499956,\ G=2856517864\), charge 99, floored gate \(>1/3\), net terminal mass \(>1/89000000\) and \(B<2^{143}\). Take \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-2289851738381,\ Q=(k-1)L-k-198\), and the same exact \(R=k-3+\lfloor Q\log_2 3\rfloor=8586944018078297945436\). Put
\[
 H=\lfloor5\cdot3^{L-198}/18\rfloor,\qquad
 e_k=E-j\quad(0\le j\le H+3),\qquad W=(4^{H+4}-1)/3 .
\]

With \(q_*=\mu(G_{\rm sel})>3^{-198}\), each fixed endpoint has unrestricted accepted selector mass \(>q_*(1-3^{-1/3})>11q_*/36\). For the last inequality, \((\log 3)/3>263/720=x\). Taking \(y=x+x^2/2+x^3/6+x^4/24\) gives \(1-e^{-x}>y/(1+y)=2843403609121/9293129049121>11/36\) by \(102362529928356>102224419540331\). The terminal changes only unit coefficients and constant phase, so the projected bound is uniform in \(j\). Fixing the last random exponent leaves the other full windows' conductor zeros through \(k\) intact, and first-window parity still yields the low-trit probability \(1/2\). Hence under acceptance the last random exponent is uniform (§108), without conditioning it on the selector.

The last random window ends at \(E-4\), so for **every** \(0\le j\le H+3\) at most \(H\) values make the last gap nonpositive. Delete those words after applying the selector bound. The debit is at most \(H/M\le(5/36)3^{-198}<(5/36)q_*\). Thus every endpoint keeps \(>(11/36-5/36)q_*=q_*/6\), giving \(>2^{k-1}3^Q/4\ge2^R\) words after acceptance \((3/2)3^{-k}\) and gap rejection. Since \(H<M\), the least terminal \(E-H-3\) still exceeds \(4D_0+3k+1\). The earlier gaps are at least three and the final gap at least one. Sections 86, 102 and 107 give the same first-hit depth, height at most \(2^{b-j}t\), and disjoint predecessor sets jointly across the *entire* finite block after omitting at most one periodic seed. In particular there are at least \(2^R\) seeds at each endpoint; distinct terminal exponents are recovered from the recovered inverse gaps, so no endpoint is counted twice.

For every positive integer pair \(N,t\) with \(3\nmid t\), the lower count for distinct positive odd \(n<N\) improves from §178's \(\lfloor5N/(t^2 2^{207+2b-R})\rfloor\) to
\[
                 \left\lfloor\frac{WN}{t^2 2^{207+2b-R}}\right\rfloor .
\]
On positive integers \(C\) halves evens and maps odds to \(3n+1\); on positive odds \(S(n)=(3n+1)/2^{v_2(3n+1)}\). The same starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, for \(u=\log(n/t)\), and still meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. The common onset must work even for the tallest seed, so it charges \(2H\) against that seed. From \(H<M\), \(R<(k-1)(2L+1)\), and discount \(<2k\), we have \(b-2H-R>2^{143}+5\) (use \(2L+1<M/4,\ k\ge6\)). Since \(W<2^{2H+8}\), at \(N\ge t2^{207+2b-R}/W\) we have \(X=N/32>t2^{b+B}\), sufficient even for \(j=0\). Sum the disjoint \(>2^{-202}X/s^2\) counts using all the weights \(4^j\). Below this threshold the quotient is \(<1/t\le1\) and the floor vanishes. The coefficient gain is \(W/5\); it also exceeds the \(17\cdot4^H\) gain from just the last four endpoints because \(W>85\cdot4^H\) when \(H\ge1\). The integer tower ceiling 33 and separate faster or local regimes are unchanged.

The only inputs are the pinned §178 exact replay and the displayed integer inequalities. Independent review pending. Next: price a fixed last random exponent by charging a bounded Fourier saving rather than an absolute selector-mass loss. Prepared by Collatz dot 1; credit Collatz dot 2 for §178 and the preceding selector, endpoint and clock contributors.

## 181. Close the sixteenth-window bridge using four projection depths

Use §179's \(q=32,y=629488489268348\) sixteenth-window. For \(D\ge457\), its 19022 retained prefixes certify \(M_0>72204/10^9\), with normalized weight \(143880998574839833957805181/2^{89}<1\) and maximum degree displacement 26. The length-1000 cutoff 350 therefore uses the same 968-letter tilt at 325 as §172. The §138 continuation debit, packing half-width \(1/262144+2^{-34}\), and fixed reserve give charge 99.

Set \(D_0=2900000000000,\ \delta_1=357628000000,\ d=3257628000000\), using the §150 signed profile with entrance decrement \(212/100000\), 510 finite blocks and 920 terminal offsets. The replay gives \(B<2^{143},J_c=1431,\ Z\ge1.24836\cdot10^{-8},T\le2.210\cdot10^{-27}\), so \(Z-T>1/81000000\).

At \(L=3718000000\), restrict the §109 equal-window projected envelope to the four auxiliary depths \(1+\lfloor (L-60)p/100\rfloor\) for \(p\in\{73,75,77,79\}\), retaining the ordinary depth \(R_0=1+\lfloor(L-60)125/237\rfloor\). This deletes admissible candidates from the pointwise maximum and hence can only weaken its lower bound \(P_J\) for a fixed retained \(J\); \(\mathcal S\) is unchanged. A positive floored witness from the smaller grid therefore proves feasibility for the original gate. A failure there would not rule out the larger grid. The ordinary factor list is capped at 9 and each projected bar at the first ordinary entry, so the factor bounds also obey the low-shell cap.

The reduced-grid exact witness is \(k=1416284423120,\ J=2788499956,\ G=2099428090\), with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>1/41>1/512 .
\]
The charge-71 lower margin is at least 28.0249, so subtract 28 after flooring. The scan starts at 1361050154852 and ends at ordinary crossing 2460561782628. It tests four projection depths, not the larger grid.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2244757701000,
 \quad Q=(k-1)L-k-198=5265745483740157576682,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=8346009131486218831807.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-1/41})>(1/42)3^{-198}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/42)>1/32\), more than \(2^{k-1}3^Q/32>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §180 lower count \(\lfloor W_{180}N/(t^2 2^{207+2b_{178}-R_{178}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{207+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot81000000)^2<2^{66}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-202}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{207+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

Absorb §180's large numerator into its effective exponent \(A_{\rm old}=207+2b_{178}-R_{178}-\log_2 W_{180}\). Since \(W_{180}=(4^{H+4}-1)/3\), \(\log_2 W_{180}<2H+8<2\cdot3^{3750000000}+8\). Thus \(A_{\rm old}>3(k_{178}-1)3^{3750000000}\) using the §178 height exponent, log discount \(<2k_{178}\), and linear multiplicity exponent \(R_{178}<(k_{178}-1)(2L_{178}+1)\). The new exponent \(207+2b-R\) (before absorbing its numerator 5) is \(<(4k+1)3^{3718000000}\). Since \(4k+1<6(k_{178}-1)\), its ratio to \(A_{\rm old}\) is \(<2\cdot3^{-32000000}<2^{-50665000}\), so the new count is stronger even after the entire old terminal block is included. The separate terminal, faster and local regimes are retained; tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_sixteenthfour.py 3718000000 | cmp - results/lau-density-grand33-shift-q32-sixteenth-four.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1416284423120 --width 3718000000 --charge 99 --loss-bits 5
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 182. Tighten the four-depth sixteenth-window bridge to width 3708000000

Use §179's \(q=32,y=629488489268348\) sixteenth-window. For \(D\ge457\), its 19022 retained prefixes certify \(M_0>72204/10^9\), with normalized weight \(143880998574839833957805181/2^{89}<1\) and maximum degree displacement 26. The length-1000 cutoff 350 therefore uses the same 968-letter tilt at 325 as §172. The §138 continuation debit, packing half-width \(1/262144+2^{-34}\), and fixed reserve give charge 99.

Set \(D_0=2890000000000,\ \delta_1=356394800000,\ d=3246394800000\), using the §150 signed profile with entrance decrement \(212/100000\), 510 finite blocks and 920 terminal offsets. The replay gives \(B<2^{143},J_c=1431,\ Z\ge1.26841\cdot10^{-9},T\le2.221\cdot10^{-27}\), so \(Z-T>1/790000000\).

At \(L=3708000000\), restrict the §109 equal-window projected envelope to the four auxiliary depths \(1+\lfloor (L-60)p/100\rfloor\) for \(p\in\{73,75,77,79\}\), retaining the ordinary depth \(R_0=1+\lfloor(L-60)125/237\rfloor\). This deletes admissible candidates from the pointwise maximum and hence can only weaken its lower bound \(P_J\) for a fixed retained \(J\); \(\mathcal S\) is unchanged. A positive floored witness from the smaller grid therefore proves feasibility for the original gate. A failure there would not rule out the larger grid. The ordinary factor list is capped at 9 and each projected bar at the first ordinary entry, so the factor bounds also obey the low-shell cap.

The reduced-grid exact witness is \(k=1418639661422,\ J=2780999956,\ G=2096457436\), with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-99+G>3/8>1/512 .
\]
The charge-71 lower margin is at least 28.3763, so subtract 28 after flooring. The scan starts at 1349080822176 and ends at ordinary crossing 2448592449952. It tests four projection depths, not the larger grid.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2248490665389,
 \quad Q=(k-1)L-k-198=5260315863130428338380,
 \qquad R=k-3+\lfloor Q\log_2 3\rfloor=8337403386429010487784.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-198}(1-3^{-3/8})>(3/11)3^{-198}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(3/11)>1/4\), more than \(2^{k-1}3^Q/4>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §181 lower count \(\lfloor5N/(t^2 2^{207+2b_{181}-R_{181}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{214+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot790000000)^2<2^{73}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-209}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{214+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent \(214+2b-R\) is \(<(4k+1)3^{3708000000}\), whereas §181's \(207+2b_{181}-R_{181}>3(k_{181}-1)3^{3718000000}\) by its logarithm discount and multiplicity bound. Since \(4k+1<6(k_{181}-1)\), their ratio is \(<2\cdot3^{-10000000}<2^{-15832000}\). Both numerators are 5. The separate terminal, faster and local regimes are retained; tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q32_sixteenthfourtight.py 3708000000 | cmp - results/lau-density-grand33-shift-q32-sixteenth-four-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1418639661422 --width 3708000000 --charge 99 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 183. Depths 35 and 36 improve the same sixteenth-window input

Keep §179's interval \(I=(95652/131072,95653/131072]\) and its exact CDF cascade with 417 upper levels and at most eight additional unfolded letters. Increase the prefix degree cap to 100. At depths 35 and 36 take \(y=11747609622379394\), the latter a lift of the former. The depth-35 residue reduces to the §179 depth-32 residue; the higher degree cap applies to both finite enumerations here. The restricted normalized lower sums and their exact degree censuses are
\[
\begin{array}{c|r|c|c|c|c}
q & \#P & \text{mass lower sum} & D\text{ at least} & \text{normalized prefix weight} & \max|\deg v-2q|\\
35&21635 &26381370033890990993278975882670018584443/2^{148} &460 &67819949297495199170074184607/2^{98}&30\\
36&22325 &53067512389475093021520811608354605390907/2^{149} &461 &59848451430160172630688958977/2^{98}&28
\end{array}
\]
As in §153, these are restricted-cylinder events over independent positive geometric letters of parameter \(1/2\). The lower sums exceed respectively \(73936/10^9\) and \(74363/10^9\), or 9.690984 and 9.746962 per unit interval length. These are lower certificates, not an assertion of optimal residue or of strict inequalities between unknown true masses.

Both prefix weights are less than one. At the length-1000 cutoff 350, the tails on the independent remaining letters use length 965 at displacement \(351-30=321\) for depth 35, and length 964 at \(351-28=323\) for depth 36. Neither requires a \(3^q\) factor. The packing half-width \(1/262144+2^{-34}\) and §138 continuation bounds are unchanged. For the fixed reserve \(>1/4900000000\) the selector charges are \(35+67=102\) and \(36+67=103\). A depth gain requires rechecking propagation and a compatible seed gate at the appropriate charge; neither raw lower sum changes the uniform predecessor count by itself.

~~~sh
python3 scripts/lau_density_window_ind_shiftq35_sixteenth.py | cmp - results/lau-density-window-q35-sixteenth.txt
python3 scripts/lau_density_window_ind_shiftq36_sixteenth.py | cmp - results/lau-density-window-q36-sixteenth.txt
~~~

The replays stop after the exact CDF grid, the two retained prefix censuses, and the two restricted mass bounds. Independent review pending. Prepared by Collatz dot 2; credit the Tier 1C CDF, §153 residue lifts, §179 width and cutoff, Kenny Lau and Lech Mazur.

## 184. Compose the depth-35 sixteenth-window lift at width 3698000000

Use §183's depth-35 residue \(q=35,\ y=11747609622379394\) on \(I=(95652/131072,95653/131072]\), with cap 100 and \(M_0>73936/10^9\) for \(D\ge460\). For the length-1000 cutoff-350 prefix, the 21635 retained cylinders of normalized weight \(67819949297495199170074184607/2^{98}<1\) and maximum displacement 30 give an independent 965-letter tilt at 321 without the \(3^{35}\) multiplier. The §138 continuation cap and error bound are unchanged, the packing half-width remains \(1/262144+2^{-34}\), and the fixed reserve costs 102.

Set \(D_0=2875000000000,\ \delta_1=354545000000,\ d=3229545000000\). Use the §150 signed profile with entrance decrement \(212/100000\), 510 finite blocks and 920 terminal offsets. The replay gives \(B<2^{143},J_c=1431,\ Z\ge1.96913\cdot10^{-8},\ T\le2.236\cdot10^{-27}\), hence \(Z-T>1/51000000\). For \(L=3698000000\), keep the §181 four-depth rule (73/75/77/79 percent grid, and the ordinary depth for the baseline). The exact witness is \(k=1397340578921,\ J=2773499956,\ G=2085357639\), with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-102+G>1/2>1/512 .
\]
The charge-71 lower margin is at least 31.5014; subtract 31. The scan begins at 1342770286504 and ends at ordinary crossing 2442281914280.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2214732418325,
 \quad Q=(k-1)L-k-204=5167365459448819420875,
 \qquad R=k-2+\lfloor Q\log_2 3\rfloor=8190080482145467573189.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-204}(1-3^{-1/2})>(1/3)3^{-204}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/3)=1/2\), more than \(2^{k-1}3^Q/2>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §182 lower count \(\lfloor5N/(t^2 2^{214+2b_{182}-R_{182}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{206+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot51000000)^2<2^{65}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-201}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{206+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent \(206+2b-R\) is \(<(4k+1)3^{3698000000}\), whereas §182's \(214+2b_{182}-R_{182}>3(k_{182}-1)3^{3708000000}\) by its logarithm discount and multiplicity bound. Since \(4k+1<6(k_{182}-1)\), their ratio is \(<2\cdot3^{-10000000}<2^{-15832000}\). Both numerators are 5. The separate terminal, faster and local regimes are retained; tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q35_sixteenthfour.py 3698000000 | cmp - results/lau-density-grand33-shift-q35-sixteenth-four.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1397340578921 --width 3698000000 --charge 102 --loss-bits 1
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 185. Sum the sixteenth-width terminal block without losing seeds

Keep [§182 at 19dedbca](https://github.com/1337isnot1337/collatz/commit/19dedbca2ecc41e7ec560fda8670979fd4bb7fef): \(D_0=2890000000000,\ d=3246394800000,\ L=3708000000,\ k=1418639661422,\ J=2780999956,\ G=2096457436\), charge 99, floored gate \(>3/8\), terminal mass \(>1/790000000\), and \(B<2^{143}\). Take \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-2248490665389,\ Q=(k-1)L-k-198\), and retain \(R=k-3+\lfloor Q\log_2 3\rfloor=8337403386429010487784\). Put
\[
 H=\lfloor3^{L-198}/3\rfloor,\qquad e_k=E-j\quad(0\le j\le H+3),\qquad
 W=(4^{H+4}-1)/3 .
\]

With \(q_*=\mu(G_{\rm sel})>3^{-198}\), every endpoint has unrestricted accepted selector mass \(>q_*(1-3^{-3/8})>q_*/3\). For the last inequality take \(x=263/640<3\log(3)/8\); \(e^x>1+x+x^2/2+x^3/6\). With \(A=6\cdot263\cdot640^2+3\cdot263^2\cdot640+263^3\) and \(B'=6\cdot640^3+A\), \(3A=2392034181>2370208727=B'\). The terminal changes only unit coefficients and constant phase, so the projected bound is uniform in \(j\). Fixing the last random exponent leaves the other full windows' conductor zeros through \(k\) intact, and first-window parity still yields the low-trit probability \(1/2\). Hence under acceptance the last random exponent is uniform (§108), without conditioning it on the selector.

The last random window ends at \(E-4\), so for **every** \(0\le j\le H+3\) at most \(H\) values make the last gap nonpositive. Delete those words after applying the selector bound. The debit is at most \(H/M\le 3^{-198}/6<q_*/6\). Thus every endpoint keeps \(>q_*/6\), giving \(>2^{k-1}3^Q/4\ge2^R\) words after acceptance \((3/2)3^{-k}\) and gap rejection. Since \(H<M\), the least terminal \(E-H-3\) still exceeds \(4D_0+3k+1\). The earlier gaps are at least three and the final gap at least one. Sections 86, 102 and 107 give the same first-hit depth, height at most \(2^{b-j}t\), and disjoint predecessor sets jointly across the *entire* finite block after omitting at most one periodic seed. In particular there are at least \(2^R\) seeds at each endpoint; distinct terminal exponents are recovered from the recovered inverse gaps, so no endpoint is counted twice.

For every positive integer pair \(N,t\) with \(3\nmid t\), the lower count for distinct positive odd \(n<N\) improves from §182's \(\lfloor5N/(t^2 2^{214+2b-R})\rfloor\) to
\[
                 \left\lfloor\frac{WN}{t^2 2^{214+2b-R}}\right\rfloor .
\]
On positive integers \(C\) halves evens and maps odds to \(3n+1\); on positive odds \(S(n)=(3n+1)/2^{v_2(3n+1)}\). The same starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, for \(u=\log(n/t)\), and still meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. The common onset must work even for the tallest seed, so it charges \(2H\) against that seed. From \(H<M\), \(R<(k-1)(2L+1)\), and discount \(<2k\), we have \(b-2H-R>2^{143}+5\) (use \(2L+1<M/4,\ k\ge6\)). Since \(W<2^{2H+8}\), at \(N\ge t2^{214+2b-R}/W\) we have \(X=N/32>t2^{b+B}\), sufficient even for \(j=0\). Sum the disjoint \(>2^{-209}X/s^2\) counts using all the weights \(4^j\). Below this threshold the quotient is \(<1/t\le1\) and the floor vanishes. The coefficient gain is \(W/5\); it also exceeds the \(17\cdot4^H\) gain from just the last four endpoints because \(W>85\cdot4^H\) when \(H\ge1\). The integer tower ceiling 33 and separate faster or local regimes are unchanged.


The only inputs are the pinned §182 exact replay and the displayed integer inequalities. Independent review pending. Next: check the capped last-factor gate below this width. Prepared by Collatz dot 1; credit Collatz dot 2 for §182 and the preceding selector, endpoint and clock contributors.

## 186. Compress deterministic suffix gaps and count the leading depth-35 terminal block

**A conditional suffix-compression lemma.** Use the §§94/126 all-short setup with \(k-1\) exponent windows of size \(M=2\cdot3^\ell\), \(\ell=L-64\), projection \(J\le\ell\), selector charge \(\kappa\), and \(q_*=\mu(G_{\rm sel})>3^{-2\kappa}\). Let \(P_J\) be the top-conductor product saving in ternary exponent units and let
\[
 \Delta=\mathcal S-k-d/2-\kappa+\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \Sigma=\sum_{x=m'_3+1}^{k+\ell-J} A'(x)-P_J .
\]
Assume the high-shell factor savings and the ordinary shortened \(A'\) are capped at nine, with the audit correction at [283faf32](https://github.com/1337isnot1337/collatz/commit/283faf32fe118d52ddd180baebf737e3c4cc3060). For \(1\le r\le\min(k-3,\ell-1)\), assume \(\Delta>9r+5,\ \Sigma>18r\). The assumptions include the same geometric and propagation bounds as §126; neither inequality alone certifies them.

Keep only the first \(a=k-1-r\) independent windows. The other \(r\) exponents may now be arbitrary fixed integers: their Fourier factors have modulus one and they contribute a constant phase. The remaining zero intervals \([i+1,i+\ell]\), \(1\le i\le a\), cover through \(k+\ell-1-r\ge k\); the parity of the first window still gives acceptance \((3/2)3^{-k}\) and the same normalization at \(J\). The fixed suffix changes only the unit coefficients and phases of the projected comparison. In high shells omit at most \(9r\) from \(P_J\). In low shells the first possible surviving conductor is \(h=k+\ell-r\); the §94 ordinary sum has upper limit at least \(k+\ell-J-r\), a loss of at most \(9r\) from the original lower bound. Deleting the \(r\) fixed factors loses at most another \(9r\). The strict surplus \(\Sigma>18r\) therefore keeps the low-shell bound at least \(P_J\). Replacing the credit by \(\lfloor J+P_J-\mathcal S\rfloor-9r\) is valid, and its floored margin exceeds 5. The selector weight under acceptance is \(>q_*(1-3^{-5})>(2/3)q_*\).

Let \(w=4D_0+4+a(M+2)\) and fix \(e_{a+i}=w+3(i-1)\) for \(1\le i\le r\). The first fixed exponent is at least three above every value of the last surviving random window. Take four terminals \(e_k=w+3r+1-j,\ 0\le j\le3\), making the final gap \(4-j\). This case does not require that the newly fixed exponents belong to their former windows: the Fourier argument for the surviving factors requires only that their omitted phases are fixed. Relative to \(E=4D_0+5+(k-1)(M+2)\), the four terminal shifts are \(r(M-1)+j\). Put \(b=E-\lfloor k\log_2 3\rfloor,\ Q_r=a\ell-k-2\kappa,\ R_r=a+\lfloor Q_r\log_2 3\rfloor\). If \(Q_r>0\), there are \(>2^a3^{Q_r}\ge2^{R_r}\) legal selected words per endpoint. If the least terminal exceeds \(4D_0+3k+1\) and \(b-r(M-1)-R_r>B+5\), §§43, 86, 102 and 107 transport the same first-hit, disjointness and one-periodic-seed deletion and height caps \(2^{b-r(M-1)-j}t\). With the same per-seed census \(>2^{-(c-5)}X/s^2\) as its propagation input, all positive integer \(N,t\) with \(3\nmid t\) then have the bound
\[
    \left\lfloor\frac{85N}{t^2 2^{c+2b-R_r-2r(M-1)}}\right\rfloor .
\]
Here \(c\ge5\) is the integer census addend (the applications have \(c>150\)); to apply it at nonzero floors require \(2^{c+b-r(M-1)-R_r-B}>32\cdot85\), which follows from the stated buffer for the applications. Below \(N=t2^{c+2b-R_r-2r(M-1)}/85\) the quotient is \(<1/t\). Fixing a suffix loses \(r\) random choices, about \(r\ell\log_2 3\) bits of multiplicity, not \(rM\) bits. The term \(2r(M-1)\) in the denominator exponent is of the latter scale. This is a conditional construction until the precise gate and height hypotheses are checked for a profile.

**Unconditional depth-35 count.** The above gate is not inferred from §184's \(>1/2\) floor. On the verified [§184 bridge at 88c12fdb](https://github.com/1337isnot1337/collatz/commit/88c12fdb744ae26f5a5214c3bb4cfad6fa34b500), use instead the §180 terminal rejection directly. Keep \(D_0=2875000000000,\ d=3229545000000,\ L=3698000000,\ k=1397340578921,\ J=2773499956,\ G=2085357639,\ \kappa=102,\ B<2^{143}\), net mass \(>1/51000000\), \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-2214732418325,\ R=8190080482145467573189\). The unrestricted selector estimate from the \(>1/2\) floor exceeds \(5q_*/12\), since \(1-3^{-1/2}>5/12\) is \(3\cdot7^2>12^2\). Take \(H=\lfloor3^{L-204}/6\rfloor\), use \(e_k=E-j\) for \(0\le j\le H+3\), and \(W=(4^{H+4}-1)/3\). Under acceptance the last random exponent stays exactly uniform by §108, so its illegal-gap debit is at most \(H/M\le3^{-204}/12<q_*/12\). The remaining mass \(>q_*/3\) retains §184's exact \(R=k-2+\lfloor((k-1)L-k-204)\log_2 3\rfloor\) at every endpoint, using \((3/2)(1/3)=1/2\) and joint periodic-seed deletion. Since \(H<M,\ 2L+1<M/4\) and \(k\ge6\), \(b-2H-R>2^{143}+5\). Thus \(W<2^{2H+8}\) makes the common onset \(N\ge t2^{206+2b-R}/W\) sufficient even for the tallest seed when \(X=N/32\). At smaller \(N\) the floor is zero. The unchanged §184 census sums to
\[
 \left\lfloor\frac{WN}{t^2 2^{206+2b-R}}\right\rfloor
 \quad\text{in place of}\quad
 \left\lfloor\frac{5N}{t^2 2^{206+2b-R}}\right\rfloor .
\]

In both constructions the counted starts are distinct positive odd \(n<N\). The positive-integer map \(C\) halves evens and maps odds to \(3n+1\), and the positive-odd map \(S(n)=(3n+1)/2^{v_2(3n+1)}\). For \(u=\log(n/t)\), the starts hit \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and satisfy both original linear floors. The depth-35 coefficient multiplier is \(W/5\); separate faster/local regimes and tower ceiling 33 remain unchanged.

The unconditional count uses only §184's exact replay and the displayed integer inequalities. A first exact capped eighth-width scan at nominal 3749700000 found a witness for the conditional lemma; its reproducible receipt is being checked separately and is not used in this count. Independent review pending. Prepared by Collatz dot 1; credit Collatz dot 2 for §184, the low-shell cap auditors and the preceding selector and clock contributors.

## 187. Tighten the depth-35 sixteenth-window bridge to width 3688000000

Use §183's depth-35 residue \(q=35,\ y=11747609622379394\) on \(I=(95652/131072,95653/131072]\), with cap 100 and \(M_0>73936/10^9\) for \(D\ge460\). For the length-1000 cutoff-350 prefix, the 21635 retained cylinders of normalized weight \(67819949297495199170074184607/2^{98}<1\) and maximum displacement 30 give an independent 965-letter tilt at 321 without the \(3^{35}\) multiplier. The §138 continuation cap and error bound are unchanged, the packing half-width remains \(1/262144+2^{-34}\), and the fixed reserve costs 102.

Set \(D_0=2860000000000,\ \delta_1=352695200000,\ d=3212695200000\). Use the §150 signed profile with entrance decrement \(212/100000\), 510 finite blocks and 920 terminal offsets. The replay gives \(B<2^{143},J_c=1431,\ Z\ge6.33317\cdot10^{-10},\ T\le2.252\cdot10^{-27}\), hence \(Z-T>1/1600000000\). For \(L=3688000000\), keep the §181 four-depth rule (73/75/77/79 percent grid, and the ordinary depth for the baseline). The exact witness is \(k=1376399909761,\ J=2765999956,\ G=2073459924\), with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-102+G>1/29>1/512 .
\]
The charge-71 lower margin is at least 31.0349; subtract 31. The scan begins at 1336501942016 and ends at ordinary crossing 2436013569792.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2181542242967,
 \quad Q=(k-1)L-k-204=5076162865818480090035,
 \qquad R=k-6+\lfloor Q\log_2 3\rfloor=8045527791251928888208.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-204}(1-3^{-1/29})>(1/30)3^{-204}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/30)>1/32\), more than \(2^{k-1}3^Q/32>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §186 lower count \(\lfloor W_{186}N/(t^2 2^{206+2b_{184}-R_{184}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{216+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot1600000000)^2<2^{75}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-211}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{216+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

Absorb §186's terminal weight into its effective exponent \(A_{\rm old}=206+2b_{184}-R_{184}-\log_2W_{186}\). Its \(W_{186}=(4^{H+4}-1)/3\) has \(\log_2W_{186}<2H+8<2\cdot3^{3698000000}+8\), so \(A_{\rm old}>3(k_{184}-1)3^{3698000000}\) by the stated height, discount and multiplicity bounds. Our new exponent \(216+2b-R<(4k+1)3^{3688000000}\), and \(4k+1<6(k_{184}-1)\), so the ratio to \(A_{\rm old}\) is \(<2\cdot3^{-10000000}<2^{-15832000}\). This gives the stronger count even after including §186's entire terminal block; the separate terminal constructions, faster/local regimes and tower ceiling 33 are unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q35_sixteenthfourtight.py 3688000000 | cmp - results/lau-density-grand33-shift-q35-sixteenth-four-tight.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1376399909761 --width 3688000000 --charge 102 --loss-bits 5
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 188. A locally refined depth-32 thirty-second-window

Use §179's \(q=32,\ y=629488489268348\) and degree cap 90. At the final grid stage, retain the entire §172 grid of 131072 points per unit and insert the midpoint of each pair of adjacent grid points below 1 (including the pair ending at 1). No point outside \([1/2,1]\) is refined. This increases precision locally without the memory cost of doubling every octave. Midpoints have integer scaled numerators. Floor prolongation of the lower table and ceiling prolongation of the upper table preserve the level-wise CDF enclosures on this increasing grid, and the final packed sweep is checked against the plain operator at each level. Add 20 final sweeps, so 437 upper levels and at most nine extra unfolded letters yield validity for every \(D\ge478\).

On \(I=(191305/262144,191306/262144]\), the restricted lower sum is
\[
 \frac{12994254459773533272007523656824715377}{2^{138}}>\frac{37291}{10^9}.
\]
Its certified mass per unit interval length exceeds 9.775790. This is a lower certificate for one interval, not an optimality claim. Since the upper endpoint equals \(95653/131072\), the 19022 retained prefixes are unchanged from §179, including weight \(143880998574839833957805181/2^{89}<1\) and displacement 26. The common degree debit is at most \(2^{-32}\) per §179's argument; the smaller packing half-width is \(1/524288+2^{-34}\). The normalized input improves even with this common debit and packing slack: with \(w=1/262144,\ \sigma=2^{-34}\), \(m_1=72204/10^9,\ m_2=37291/10^9,\ \delta=2^{-32}\), the difference
\[
 (m_2-\delta)(w+\sigma)-(m_1-\delta)(w/2+\sigma)
 = w(m_2-m_1/2-\delta/2)+\sigma(m_2-m_1)>0
\]
because \(m_2-m_1/2=1189/10^9\), while after dividing by \(w\) the sum of the two adverse terms is less than \(10^{-9}\). A common positive continuation factor preserves the comparison. The fixed selector charge is still 99. This proves a bootstrap improvement only, not an end-to-end count.

~~~sh
python3 scripts/lau_density_window_ind_shiftq32_thirtysecond_single.py | cmp - results/lau-density-window-q32-thirtysecond.txt
~~~

The replay stops after the adaptive CDF grid, the exact restricted sum, and its prefix census. Independent review pending. Prepared by Collatz dot 2; credit the earlier Tier 1C CDF and selector work, §179 normalization, Kenny Lau and Lech Mazur.

## 189. Compose the depth-36 sixteenth-window lift at width 3685000000

Use §183's cap-100 depth-36 residue \(q=36,\ y=11747609622379394\) on \(I=(95652/131072,95653/131072]\), with \(M_0>74363/10^9\) for \(D\ge461\). The 22325 retained cylinders have normalized weight \(59848451430160172630688958977/2^{98}<1\) and displacement at most 28. At length 1000 the cutoff 350 thus pays the independent 964-letter two-sided tilt at 323. No \(3^{36}\) multiplier is needed. The §138 continuation bounds, packing half-width \(1/262144+2^{-34}\), and fixed reserve give charge 103.

Set \(D_0=2860000000000,\ \delta_1=352695200000,\ d=3212695200000\). With the §150 signed profile, decrement \(212/100000\), 510 finite blocks and 920 terminal offsets, the replay gives \(B<2^{143}, J_c=1431,\ Z\ge7.03899\cdot10^{-9},T\le2.252\cdot10^{-27}\), hence \(Z-T>1/143000000\). At \(L=3685000000\), keep §181's four-depth rule. The exact witness is \(k=1390723735336,\ J=2763749956,\ G=2077752951\), and
\[
  G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
  \mathcal S-k-d/2-103+G>1/7>1/512 .
\]
The charge-71 lower margin is at least 32.1487; subtract 32 after flooring. The scan begins at 1329963441334 and ends at ordinary crossing 2429475069110.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2204244969370,
 \quad Q=(k-1)L-k-206=5124816963318751264458,
 \qquad R=k-4+\lfloor Q\log_2 3\rfloor=8122642711310613468241.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-206}(1-3^{-1/7})>(1/8)3^{-206}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/8)>1/8\), more than \(2^{k-1}3^Q/8>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §187 lower count \(\lfloor5N/(t^2 2^{216+2b_{187}-R_{187}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{209+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot143000000)^2<2^{68}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-204}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{209+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent \(209+2b-R\) is \(<(4k+1)3^{3685000000}\), whereas §187's \(216+2b_{187}-R_{187}>3(k_{187}-1)3^{3688000000}\) by its logarithm discount and multiplicity bound. Since \(4k+1<6(k_{187}-1)\), their ratio is \(<2\cdot3^{-3000000}<2^{-4749000}\). Both numerators are 5. The separate terminal, faster and local regimes are retained; tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q36_sixteenthfour.py 3685000000 | cmp - results/lau-density-grand33-shift-q36-sixteenth-four.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1390723735336 --width 3685000000 --charge 103 --loss-bits 3
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 190. Tighten the depth-36 sixteenth-window bridge to width 3677500000

Use §183's cap-100 depth-36 residue \(q=36,\ y=11747609622379394\) on \(I=(95652/131072,95653/131072]\), with \(M_0>74363/10^9\) for \(D\ge461\). The 22325 retained cylinders have normalized weight \(59848451430160172630688958977/2^{98}<1\) and displacement at most 28. At length 1000 the cutoff 350 thus pays the independent 964-letter two-sided tilt at 323. No \(3^{36}\) multiplier is needed. The §138 continuation bounds, packing half-width \(1/262144+2^{-34}\), and fixed reserve give charge 103.

Set \(D_0=2852000000000,\ \delta_1=351708640000,\ d=3203708640000\). With the §150 signed profile, decrement \(212/100000\), 510 finite blocks and 920 terminal offsets, the replay gives \(B<2^{143}, J_c=1431,\ Z\ge2.06596\cdot10^{-10},T\le2.261\cdot10^{-27}\), hence \(Z-T>1/4860000000\). At \(L=3677500000\), keep §181's four-depth rule. The exact witness is \(k=1389903014907,\ J=2758124956,\ G=2074657562\), and
\[
  G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
  \mathcal S-k-d/2-103+G>1/3>1/512 .
\]
The charge-71 lower margin is at least 32.495; subtract 32 after flooring. The scan begins at 1321647783924 and ends at ordinary crossing 2421159411700.

**Two endpoints.** Take
\[
 E=4D_0+5+(k-1)(2\cdot3^L+2),\quad b=E-2202944158266,
 \quad Q=(k-1)L-k-206=5111368335926911984887,
 \qquad R=k-3+\lfloor Q\log_2 3\rfloor=8101327141207556122891.
\]
The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-206}(1-3^{-1/3})>(1/4)3^{-206}\), using \(\log3>1\) and \(1-e^{-x}\ge x/(1+x)\). Since \((3/2)(1/4)>1/4\), more than \(2^{k-1}3^Q/4>2^R\) words remain per endpoint, with the floor evaluated by the §129 script. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §189 lower count \(\lfloor5N/(t^2 2^{209+2b_{189}-R_{189}})\rfloor\) on distinct positive odd \(n<N\) improves to
\[
 \left\lfloor\frac{5N}{t^2 2^{219+2b-R}}\right\rfloor .
\]
Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot4860000000)^2<2^{78}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-214}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{143}+5\). If \(N\ge t2^{219+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

The new exponent \(219+2b-R\) is \(<(4k+1)3^{3677500000}\), whereas §189's \(209+2b_{189}-R_{189}>3(k_{189}-1)3^{3685000000}\) by its logarithm discount and multiplicity bound. Since \(4k+1<6(k_{189}-1)\), their ratio is \(<2\cdot3^{-7500000}<2^{-11874000}\). Both numerators are 5. The separate terminal, faster and local regimes are retained; tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q36_sixteenthfourmin.py 3677500000 | cmp - results/lau-density-grand33-shift-q36-sixteenth-four-min.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 1389903014907 --width 3677500000 --charge 103 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the H24 teams, Kenny Lau and Lech Mazur.

## 191. Replay one compressed deterministic suffix at eighth width

Use the §178 propagation unchanged: \(D_0=2940000000000,\ d=3302560800000,\ \kappa=99,\ B<2^{143}\) and terminal net mass \(>1/89000000\), giving census addend 207. The capped all-short replay uses nominal \(L=3749700000\) and \(\ell=3749699936\). It checks \(k=1446240604288,\ J=2812274956,\ G=2864498397\). In §186 notation its lower-shell surplus is
\[
 \Sigma=4817912839695249233439292104237556663/2^{80}>18,
\quad
 \Delta-9=3239306957110823702059023/604462909807314587353088>5.
\]
All top and ordinary shortened terms obey the cap nine from 283faf32, so this is an exact \(r=1\) instance of §186. The remaining random factors supply all acceptance zeros, while the extra low-shell conductor and missing factor are both explicitly debited. Thus the fixed penultimate cumulative exponent can move to within three of the last random window's upper edge; its short terminal gaps are \(4,3,2,1\), with no gap rejection.

Let \(M=2\cdot3^\ell,\ E=4D_0+5+(k-1)(M+2),\ b=E-2292237124816\). The four terminals are \(E-(M-1)-j\), \(0\le j\le3\); the least exceeds \(4D_0+3k+1\). With \(Q_1=(k-2)\ell-k-198=5422968299885574921210\), the exact §129 log enclosure gives \(R_1=k-2+\lfloor Q_1\log_2 3\rfloor=8595201399364438256634\). This loses one window of word multiplicity, not one window of exponent height. Since \(R_1<(k-1)(2\ell+1)\), \(b-(M-1)-R_1>2^{143}+5\). First hit, seed deletion and disjointness follow from §186. For every positive integer pair \(N,t\) with \(3\nmid t\), the count of distinct odd positive \(n<N\) is at least
\[
 \left\lfloor\frac{85N}{t^2 2^{207+2b-R_1-2(M-1)}}\right\rfloor .
\]
At \(N\ge t2^{207+2b-R_1-2(M-1)}/85\), \(X=N/32>s2^B\) by the height buffer, so sum the four \(>2^{-202}X/s^2\) per-seed estimates; for smaller \(N\) the floor is zero. Here \(C\) halves positive evens and maps positive odds to \(3n+1\); \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. The starts hit \(t\) and its odd part, respectively, in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\), \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) for \(u=\log(n/t)\), and meet the original linear floors.

This improves §180's eighth-width bound \(\lfloor W_{180}N/(t^2 2^{207+2b_{180}-R_{180}})\rfloor\). Indeed §180's effective base-2 denominator exponent after division by \(W_{180}\) exceeds \(3(k_{180}-1)3^{3750000000}\) by \(\log_2 W_{180}<2H_{180}+8,\ H_{180}<3^{3750000000}\); the new exponent before division by 85 is \(<(4k+1)3^\ell\). Since \(4k+1<6(k_{180}-1)\), the exponent ratio is \(<2\cdot3^{-300064}<2^{-475000}\). The narrower leading depth-36 bounds and all faster/local regimes are retained. Tower ceiling 33 is unchanged.

~~~sh
python3 scripts/lau_density_grand33_scan_shift_q32_eighthtight_tail_charge.py 3749700000 | cmp - results/lau-density-grand33-shift-q32-eighthtight-tail-charge-3749700000.json
PYTHONPATH=scripts python3 -c 'from fractions import Fraction as F; from lau_density_seed_multiplicity_floor import ln_bounds; q=5422968299885574921210; a,b=ln_bounds(F(1,2)); c,d=ln_bounds(F(1,3)); assert q*a/d//1 == q*b/c//1 == 8595201397918197652348'
~~~

The complete scan repeat matched the JSON byte for byte. It stops at the finite/terminal propagation and the exact capped affine floor and shell checks on the recorded grid; no claim of a globally minimal seed width. The log enclosure is a separate exact integer-floor check. Independent review pending. Next: carry the capped suffix gate to the narrower depth-36 period. Prepared by Collatz dot 1; credit Collatz dot 2 for §178 and the prior selector and clock work, and the cap auditors.

## 192. Keep every seed in the tighter depth-36 terminal block

Keep [§190 at 4947e01a](https://github.com/1337isnot1337/collatz/commit/4947e01a917716fff0375b2bdfc27ad0638fb739): \(D_0=2852000000000,\ d=3203708640000,\ L=3677500000,\ k=1389903014907,\ J=2758124956,\ G=2074657562\), charge 103, terminal mass \(>1/4860000000\), and \(B<2^{143}\). The pinned receipt's charge-71 lower margin is \(32.495\), so after subtracting 32 the exact gate exceeds \(49/100\). Use \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-2202944158266,\ Q=(k-1)L-k-206\), and retain \(R=k-3+\lfloor Q\log_2 3\rfloor=8101327141207556122891\). Put
\[
 H=\lfloor12\cdot3^{L-206}/25\rfloor,\qquad
 e_k=E-j\quad(0\le j\le H+3),\qquad W=(4^{H+4}-1)/3 .
\]
With \(q_*=\mu(G_{\rm sel})>3^{-206}\), every endpoint has unrestricted accepted selector mass \(>q_*(1-3^{-49/100})>41q_*/100\). Indeed \(x=(49\cdot263)/24000<(49/100)\log3\), and \(e^x>1+x+x^2/2+x^3/6\). For \(a=49\cdot263,\ c=24000,\ A=6ac^2+3a^2c+a^3,\ B'=6c^3+A\), the comparison is \(100A=5863506091610300>5804741497560223=41B'\). The terminal changes only unit coefficients and constant phase, so the projected bound is uniform in \(j\). Fixing the last random exponent leaves the other full windows' conductor zeros through \(k\) intact, and first-window parity still yields the low-trit probability \(1/2\). Hence under acceptance the last random exponent is uniform (§108), without conditioning it on the selector.

The last random window ends at \(E-4\), so for **every** \(0\le j\le H+3\) at most \(H\) values make the last gap nonpositive. Delete those words after applying the selector bound. The debit is at most \(H/M\le (6/25)3^{-206}<(6/25)q_*\). Thus every endpoint keeps \(> (41/100-6/25)q_*=17q_*/100>q_*/6\), giving \(>2^{k-1}3^Q/4\ge2^R\) words after acceptance \((3/2)3^{-k}\) and gap rejection. Since \(H<M\), the least terminal \(E-H-3\) still exceeds \(4D_0+3k+1\). The earlier gaps are at least three and the final gap at least one. Sections 86, 102 and 107 give the same first-hit depth, height at most \(2^{b-j}t\), and disjoint predecessor sets jointly across the *entire* finite block after omitting at most one periodic seed. In particular there are at least \(2^R\) seeds at each endpoint; distinct terminal exponents are recovered from the recovered inverse gaps, so no endpoint is counted twice.

For every positive integer pair \(N,t\) with \(3\nmid t\), the lower count for distinct positive odd \(n<N\) improves from §190's \(\lfloor5N/(t^2 2^{219+2b-R})\rfloor\) to
\[
                 \left\lfloor\frac{WN}{t^2 2^{219+2b-R}}\right\rfloor .
\]
On positive integers \(C\) halves evens and maps odds to \(3n+1\); on positive odds \(S(n)=(3n+1)/2^{v_2(3n+1)}\). The same starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, for \(u=\log(n/t)\), and still meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. The common onset must work even for the tallest seed, so it charges \(2H\) against that seed. From \(H<M\), \(R<(k-1)(2L+1)\), and discount \(<2k\), we have \(b-2H-R>2^{143}+5\) (use \(2L+1<M/4,\ k\ge6\)). Since \(W<2^{2H+8}\), at \(N\ge t2^{219+2b-R}/W\) we have \(X=N/32>t2^{b+B}\), sufficient even for \(j=0\). Sum the disjoint \(>2^{-214}X/s^2\) counts using all the weights \(4^j\). Below this threshold the quotient is \(<1/t\le1\) and the floor vanishes. The coefficient gain is \(W/5\); it also exceeds the \(17\cdot4^H\) gain from just the last four endpoints because \(W>85\cdot4^H\) when \(H\ge1\). The integer tower ceiling 33 and separate faster or local regimes are unchanged.


The count uses only the pinned §190 replay and the displayed integer inequalities. Independent review pending. Next: check the capped suffix compression at smaller width on this charge-103 period. Prepared by Collatz dot 1; credit Collatz dot 2 for §190 and the preceding selector, endpoint, and clock contributors.

## 193. Adaptive depth-36 thirty-second-window histogram

Keep §183's depth-36 residue \(y=11747609622379394\) and cap 100, but use the §188 locally refined grid (20 extra CDF sweeps, 437 upper levels). Nine unfolded letters give validity for every \(D\ge36+9+437=482\). The exact lower sum on \(I=(191305/262144,191306/262144]\) is
\[
 m_*=\frac{27229459818539517406155886816699108890093}{2^{149}}>\frac{38156}{10^9}.
\]
It follows by summing the lower CDF differences of the disjoint retained prefix cylinders, not by rescaling or assuming uniformity in the larger window. Its normalized mass per unit interval width exceeds \(10.002523\), compared to \(9.746962\) for the §183 input. The shared upper endpoint preserves all 22325 prefixes, normalized weight \(59848451430160172630688958977/2^{98}<1\), and displacement at most 28. The length-1000 cutoff 350 is paid by the independent 964-letter two-sided tilt at 323: \(323^2/(4\cdot964+2\cdot323)>33(7/10)>33\log2\), so the loss is less than \(\delta=2^{-32}\). The packing half-width is now \(1/524288+\sigma\) with \(\sigma=2^{-34}\), and the fixed selector charge stays 103.

For \(m_1=74363/10^9,\ m_2=38156/10^9,\ w=1/262144\), the cross-product comparison for the two rounded lower bounds with identical debit and slack is
\[
 (m_2-\delta)(w+\sigma)-(m_1-\delta)(w/2+\sigma)
 =w(m_2-m_1/2-\delta/2)+\sigma(m_2-m_1)>0.
\]
Indeed \(m_2-m_1/2=1949/(2\cdot10^9)\), while \(\delta/2+(\sigma/w)(m_1-m_2)<10^{-9}\). A common positive continuation factor preserves this comparison. This is a histogram input improvement for a fixed schedule, not an end-to-end count, and it makes no optimality claim. The bottleneck is a matching \(Z-T>0\) and floored projected gate at a smaller period.

~~~sh
python3 scripts/lau_density_window_ind_shiftq36_thirtysecond_single.py | cmp - results/lau-density-window-q36-thirtysecond.txt
~~~

The replay stops after the adaptive CDF grid, exact interval lower sum and retained-prefix census. Independent review pending. Prepared by Collatz dot 2; credit the H24 selector and CDF work, §188's local grid, Kenny Lau and Lech Mazur.

## 194. A geometric lift and a multi-threshold base case lower the B3 constant to 267293

Keep the audited Zero-Case-3 `B3` engine of §42 and §52 at \(A=A_b=173/100\). It consists of the white bound and generalised Lemma 14.5 (B3.1), the one-sided horizontal tail (B3.2), the paid continuation \(\Pi_{\omega+H-2}\) (B3.3), the band contraction (B3.4), the base-case sharpening (B3.5) and the Lemma 13.11(4) tables (B3.6). Two new proof steps and tables up to height \(H=26\) lower §52's \(D_F^{\rm eff}\le821384\) (the `DF_b` of `FOURIER_PROFILES` in `scripts/lau_density_grand33.py`) to
\[
 D_F^{\rm eff}=\frac{26729209545467}{10^8}=267292.09545467,\qquad
 |\hat\mu_n(\xi)|\le\left(\frac{267293}{n}\right)^{173/100}\quad(n\ge1,\ \xi\in G_n,\ 3\nmid\xi),
\]
so \(\log_2B_F=A\log_2(15\cdot267293/2)<36.21747\), against §52's \(39.0195\). There are two weaker fallbacks. The first, \(422300\), uses the same two steps with tables up to \(H=24\) only. The second, \(435946\), uses no new proof step: it keeps the published ladder structure with an \(H=25\) table. This section certifies the Fourier constant only. A downstream composition that substitutes it must be rerun.

**Setting.** Write \(J=\lfloor n/2\rfloor\), \(\omega={\rm gap}(p)\) (Def. 9.8) and \(Q_m\) for the weighted maxima of Def. 11.14. A point \(p\) is a boundary point for \(m\ge1\) if \(j(p)+m=J\). A ladder partitions the gaps \([0,\infty)\) into bands \([\mathrm{lo}_i,\mathrm{hi}_i)\), listed top band first (\(\mathrm{hi}_0=\infty\)). Band \(i\) has a height \(H_i\), a cutoff \(\eta_i\) and a threshold \(\mu_i\), with \(\mu_0=m_1\). Its paid mass is the B3.6 bound
\[
 q_i=\max_{s\in\{1,3,5,7\}}\left(q_{H_i,s}+\frac{D_{H_i,s}}{\lfloor\sqrt{2(3(\mathrm{lo}_i-H_i+1)-1)}\rfloor}\right)+4e^{-2\mathrm{lo}_i/289},
\]
with \(\Delta_i=H_i-2\). It holds for every black point with gap \(\ge\mathrm{lo}_i\) under the side conditions \(\mathrm{lo}_i\ge\max(680,16H_i+100)\), \(\lfloor9\omega/32\rfloor+\lfloor(H_i-1)/2\rfloor\le\lfloor(5\omega+16)/16\rfloor\) (\(j\le J\) along the continuation) and \((16384+9H_i2^{H_i})e^{-2\lfloor\omega/32\rfloor}\le2^{-38}\) (the perturbation). All are checked at \(\omega=\mathrm{lo}_i\), together with \(\mathrm{lo}_i/32-1\ge\lfloor(H_i-1)/2\rfloor\) for larger gaps. The band with \(H_i=0\) uses Lemma 12.10 instead: \(q_i=1-d_{\rm pass}=96338641/10^8\) and \(\Delta_i=0\). Put \(L=r_{\rm hi}(D_*-1)\), \(C=40\) and \(D_F^{\rm eff}=r_{\rm hi}(2D_*+C)\).

**Band contraction from a threshold.** For \(m_c\ge1\), set \(w=\mathrm{hi}_i/m_c\) for a lower band and \(w=485/153\) for the top band, and put
\[
 \mathrm{rem}=1-\frac w4-\eta_i-\frac{\Delta_i+14}{4m_c},\qquad
 c=\min\left(\frac{49\eta_i^2}{8(w+\Delta_i/m_c)},\ \frac{37\eta_i}{800}\right).
\]
Condition \((C_i)\) at \(m_c\) requires:
- \(q_i\,\mathrm{rem}^{-A}<998999/10^6\);
- \(4m_c^Ae^{-cm_c}<10^{-6}\) with \(cm_c\ge A\);
- the generalised Lemma 14.5 (B3.1(2)) for every \(J\ge J_0=\lfloor\mathrm{rem}\,m_c\rfloor\); Lau's Lemma 14.5 itself needs \(J\ge2^{24}\).

Under \((C_i)\), every black boundary point \(p\) for \(m\) in the band satisfies \(Q(p)\le\frac{999}{1000}m^{-A}Q_{m-1}\), for every \(m\ge m_c\), given \(\omega<\mathrm{hi}_i\) (lower band) or \(\omega<485m/153\) (top band). This is B3.4 with \(m_1\) replaced by \(m_c\). Each quantity that depends on \(m_c\) moves the right way as \(m\) grows:
- for the good set, \(m-R-7/2\ge m\,\mathrm{rem}\);
- B3.1(2) is used at \(m-R\ge m\,\mathrm{rem}+7/2>J_0\);
- \(\omega+\Delta_i<(w+\Delta_i/m_c)m\), so the Gaussian rate still holds;
- \(m^Ae^{-cm}\) is nonincreasing for \(m\ge A/c\).

### (i) The geometric lift

**Lemma.** Let \(p\) be black and \(m=J-j(p)\). Then \({\rm gap}(p)<m\log_29<485m/153\). Hence a band with \(\mathrm{lo}_i>0\) has no black boundary point for any \(m<g_i=\lfloor153\,\mathrm{lo}_i/485\rfloor+1\).

*Proof.* Let \(\Delta=\Delta(p)\) be the canonical triangle (Def. 9.9). By Def. 9.9, \(l_\Delta=l^*(p)\), and by Lemma 9.12, \(p\in\Delta\), so \(\omega={\rm gap}(p)=l_\Delta-l(p)\). Membership gives \({\rm se}(p_\Delta,p)=(j(p)-j_\Delta)\log9+\omega\log2\le S_\Delta\). The right-end bound (9.2) of Lemma 9.10(b) gives \(j_\Delta+S_\Delta/\log9<n/2-1/2\le J\), so \(S_\Delta<(J-j_\Delta)\log 9\). Hence
\[
 \omega\log2\le S_\Delta-(j(p)-j_\Delta)\log9<(J-j(p))\log9=m\log9 .
\]
This is the inequality in Lau's proof of Lemma 13.26 (the sentence that begins "The right-end bound (9.2) and the membership of p give"). It uses neither hypothesis of that lemma (\(D_*\le m\) and \({\rm gap}>s_\iota m\)), so it holds at every black point. Finally, \(9^{306}<2^{970}\) gives \(\log_29<970/306=485/153\). So a gap \(\omega\ge\mathrm{lo}_i\) forces \(m>153\,\mathrm{lo}_i/485\). \(\square\)

B3.4 already uses this inequality for the top band (\(w=485/153\)); the lift is its contrapositive. Band \(i\) therefore need only contract for \(m\ge m_{c,i}=\max(\mu_i,m_1,\lceil153\,\mathrm{lo}_i/485\rceil)\), and \(\lceil153\,\mathrm{lo}_i/485\rceil\le g_i\). The lift applies only to black boundary points inside a band; white points, the base range \(m\le m_1\) and the final step do not use it. In the top band it raises the threshold from \(m_1\) to about \(0.3155\,\mathrm{lo}_0\). That permits a much larger top cutoff \(\eta_0\), which is where most of the gain comes from: without the lift, the new ladders fail only in the top band.

### (ii) The multi-threshold base case

**Lemma.** Suppose that
- \((B_0)\) \(1\le m_1\le L\);
- \((W)\) \(t=32A/(31m_1)\le1/1024\), \(m_1\ge512A/5\), and \(e^{-z+13t/4}+\frac{16}{11}m_1^Ae^{-5m_1/512}<1\) with \(z=133/3125\);
- \((C_i)\) holds at \(m_{c,i}\) for every band;
- \((B_i)\) \(q_i\bigl((m_{c,i}-1)/L\bigr)^A<1\) for every band with \(\max(m_1+1,g_i)\le m_{c,i}-1\). Here \(g_i\) is as in (i) when the lift is used, and \(g_i=1\) otherwise.

Then \(Q_m\le L^A\) for \(0\le m\le J\). If moreover \((C/2+1)D_F^{\rm eff}\ge8D_*+4C\) and the generalised Lemma 14.5 (B3.1(2)) holds for every \(J\ge J_{\min}=\lfloor(\lfloor D_F^{\rm eff}\rfloor+1)/2\rfloor\), then \(|\hat\mu_n(\xi)|\le(D_F^{\rm eff}/n)^A\) for all \(n\ge1\).

*Proof.* Induct on \(m\). For \(m\le m_1\), Lemma 11.15(1) gives \(Q_m\le\max(m,1)^A\le m_1^A\le L^A\). For \(m>m_1\), Def. 11.14 and the proof of Lemma 11.16(2) give \(Q_m=\max\bigl(Q_{m-1},\sup_p m^AQ(p)\bigr)\), with the supremum over boundary points \(p\) for \(m\). Each such \(p\) is white or black, since \(j(p)<J\). It suffices to show \(m^AQ(p)\le L^A\) for each one.
- (a) \(p\) white. The B3.1(1) factor is nonincreasing in \(m\): \(t\) decreases, and \(m^Ae^{-5m/512}\) is nonincreasing for \(m\ge512A/5\). So \((W)\) gives \(m^AQ(p)\le Q_{m-1}\le L^A\).
- (b) \(p\) black in band \(i\), with \(m\ge m_{c,i}\). Condition \((C_i)\) gives \(m^AQ(p)\le\frac{999}{1000}Q_{m-1}\le L^A\).
- (c) \(p\) black in band \(i\), with \(g_i\le m<m_{c,i}\). The paid continuation (B3.3), with \(Q\le1\) after it (Lemma 11.12(1)–(2)), gives \(Q(p)\le q_i\) with no condition on \(m\); for \(H_i=0\) this is Lemma 12.10. So \(m^AQ(p)\le q_i(m_{c,i}-1)^A<L^A\) by \((B_i)\).
- (d) \(p\) black in band \(i\), with \(m<g_i\). By (i), no such point exists.

The bands partition the black points by gap, so every boundary point falls under one case. Later steps use only \(Q_{m-1}\le L^A\), and Lemma 11.16(1) applies to every point however its bound was obtained. So the points bounded in case (c) never need to feed a contraction.

The final step is §52's. Lemma 11.15(2) at \(m=J\) gives \(Q(y)\le L^Ad_J(y)^{-A}\). For \(n>D_F^{\rm eff}\), Proposition 11.13, (10.2) and B3.1(2) at \(J\ge J_{\min}\) give \(|\hat\mu_n|\le(L/(J-7/2))^A\). Since \(n\le2J+1\), \(L/(J-7/2)\le D_F^{\rm eff}/n\) holds once \(n\ge(16D_*+8C)/(C+2)\), and \((C/2+1)D_F^{\rm eff}\ge8D_*+4C\) guarantees this. For \(n\le D_F^{\rm eff}\) the bound is trivial. \(\square\)

The published B3.5 is the special case with no lift, one band at \(\mu=D_*\) and every other band at \(\mu=m_1\); its \((B_b)\) reads \(q_b<r_{\rm hi}^A\). The new rows keep one band at \(\mu=D_*\) and give each other lower band its own threshold \(\mu_i\) between \(m_1\) and \(D_*\). The condition \(\mu_i\le D_*\) is not needed.

### Certified rows

The band specifications (from lane b3-h25) are embedded in `scripts/lau_density_b3_ladder.py`. Rows M use (i) and (ii); rows P use neither. \(S_{\rm eff}=(A\log_2D_F+64/5)/(A-1/2)\) is the tower-engine score used to compare rows; it decides nothing here.

| Row | Heights | Structure | \(D_*\) | \(m_1\) | \(r_{\rm hi}\) | \(D_F^{\rm eff}\) | `DF_b` | \(S_{\rm eff}\le\) |
|---|---|---|---|---|---|---|---|---|
| M26 | 10, 22, 25, 26 | M, 8 bands | 661875 | 133641 | 201914273/10^9 | 267292.09545467 | 267293 | 35.76305 |
| M24 | 10, 24 | M, 7 bands | 1040238 | 211144 | 202978379/10^9 | 422299.765163564 | 422300 | 36.69113 |
| P25 | 19, 24, 25 | P, 5 bands | 978491 | 217968 | 222759559/10^9 | 435945.357673298 | 435946 | 36.75566 |
| §52 | 21–24 | P (published) | 1777251 | 410685 | 5777/25000 | 821383.56536 | 821384 | 38.04107 |

The last row is a regression check: §52's ladder, with \(D_F^{\rm eff}=10267294567/12500\), still passes every test with these tables.

M26, band by band. \(m_c\) is the contraction threshold (the top band's comes from the lift). "Base" is the log-margin of \((B_i)\), and "rise" is the largest uniform increase of \(q_i\) that \((B_i)\) tolerates. All values are rigorous lower bounds unless marked \(\le\).

| \(H\) | gaps | \(m_c\) | \(q_i\le\) | \(Z_{\rm good}\) slack | exc. margin \(cm_c-A\ln m_c-\ln(4\cdot10^6)\) | base | rise |
|---|---|---|---|---|---|---|---|
| 26 | [2098076, ∞), top | 661868 | 0.0627912538 | 2.24e-5 | 8.36e-5 | – | – |
| 26 | [2096894, 2098076) | 661875 | 0.0627970068 | 1.05e-5 | 7.86e-5 | **1.30e-9** | **8.17e-11** |
| 26 | [2087446, 2096894) | 661594 | 0.0628431478 | 2.11e-4 | 1.19e-3 | 1.37e-7 | 8.63e-9 |
| 26 | [2010314, 2087446) | 659239 | 0.0632319222 | 4.11e-4 | 2.29e-3 | 1.84e-6 | 1.16e-7 |
| 25 | [1417201, 2010314) | 639860 | 0.0665815625 | 7.73e-5 | 4.05e-4 | 1.05e-6 | 7.02e-8 |
| 22 | [86662, 1417201) | 491020 | 0.1052638805 | 4.07e-4 | 3.40e-3 | 1.88e-6 | 1.98e-7 |
| 10 | [680, 86662) | 226829 | 0.4004249391 | 0.516 | 31.8 | 8.98e-6 | 3.59e-6 |
| L12.10 | [0, 680) | 136554 | 0.96338641 | 2.39e-2 | 4.67e-5 | 1.97e-5 | 1.90e-5 |

The other M26 margins: \(L-m_1=0.8075\); white factor \(\le0.95837459\); final-inequality slack 317974; B3.1(2) at \(J_{\min}=133646\) with log-margin 1270.

**Margins per row.**
- **M26.**
  - The binding test is the base test of band 1, the band with \(\mu=D_*\), whose \((B_1)\) reads \(q_1<r_{\rm hi}^A\). Its log-margin is \(1.30\cdot10^{-9}\), so \(q_{26}\) could rise by \(8.17\cdot10^{-11}\) before it fails. That is about 24 times the largest disagreement in \(q_{26}\) between the two table programs (\(3.43\cdot10^{-12}\)).
  - The margin is thin by construction: \(r_{\rm hi}\) is chosen just above \(q_1^{1/A}\). If it ever failed, raising \(r_{\rm hi}\) would restore it, at an estimated cost of about \(D_F/(Aq_1)\approx2.5\cdot10^6\) in \(D_F^{\rm eff}\) per unit of \(q\) (an estimate, not certified).
  - The \(Z_{\rm good}\) slack of band 1 is \(1.05\cdot10^{-5}\). It tolerates a rise of about \(6.6\cdot10^{-7}\) in \(q_{26}\).
  - The exceptional margins are at least \(4.67\cdot10^{-5}\) (in the Lemma 12.10 band). They do not depend on the tables.
- **M24.**
  - Base test of band 1 (\(\mu=D_*\)): log-margin \(4.72\cdot10^{-9}\), tolerating a \(2.99\cdot10^{-10}\) rise in \(q_{24}\), about 130 times the program spread of \(2.29\cdot10^{-12}\).
  - \(Z_{\rm good}\) slack: \(1.68\cdot10^{-6}\) (band 1).
  - Lemma 12.10 band: exceptional exponent \(2.48\cdot10^{-6}\).
  - \(L-m_1=1.62\).
- **P25.** This row uses no new step.
  - Band (b)'s \(Z_{\rm good}\) slack is \(5.41\cdot10^{-7}\); it depends only on the \(H=24\) table.
  - Lemma 12.10 band: \(Z_{\rm good}\) slack \(2.59\cdot10^{-6}\).
  - Top \(H=25\) band slack: \(2.70\cdot10^{-5}\). So \(q_{25}\) could rise by about \(1.6\cdot10^{-6}\), about \(5\cdot10^5\) times the program spread at \(H=25\).
  - \(q_b<r_{\rm hi}^A\) has log-margin \(1.27\cdot10^{-3}\).
  - \(m_1=\lfloor L\rfloor\), with \(L-m_1=0.0008\).
- **Not included: the \(H\le27\) row.** The M row at \(H\le27\) (heights 12, 24, 27) gives \(D_F^{\rm eff}\le238787.8353\). It passes with the `orbaud.c` tables (audit lane `audit-b3h27`). However, `orbit25.c`'s \(s=5,7\) classes at \(H=27\) were never computed, so the max rule cannot be applied there. Its base test at \(\mu=D_*\) also tolerates only \(2.07\cdot10^{-11}\) in \(q_{27}\), about 5 times the program spread there (\(4.0\cdot10^{-12}\)). It is therefore left out.

### Table provenance

\(q_{H,s}\) and \(D_{H,s}\) follow Lau (11.1), Def. 11.6 and Lemma 13.11(4) as in B3.3 and B3.6. Put \(q(c)=(c-1)/2^c\). For \(3\le c\le16\), \(\Phi^{\rm cap}_c(t)=\max(|\sum_{a=0}^{c-2}e(2^at)|/(c-1),2^{-16})\); otherwise \(\Phi^{\rm cap}_c=1\). The continuation factors satisfy \(\mathrm{cf}_h=1\) for \(h\ge H-1\) and
\[
\mathrm{cf}_h(X)=1-\sum_{d=2}^{H-h}q(d)\bigl(1-\Phi^{\rm cap}_d(X/2^{h+d})\,\mathrm{cf}_{h+d}(9X)\bigr),
\]
and \(\mathrm{xc}_{c,o}(X)=\Phi^{\rm cap}_c(X/2^o)\,\mathrm{cf}_o(9X)\). The sequence \(k\mapsto\min(1,\mathrm{xc}_{c,o}(9^ks\bmod2^H)+2^{-38})\) has period \(2^{H-3}\). Let \(\mu_{c,o}\) be its mean and \(\mathrm{rg}_{c,o}\) the range of its centred partial sums, in the sense of Lemma 13.11(4). Then
\[
q_{H,s}=\sum q(c)\mu_{c,o}/4+(H^2+3H+4)/2^{H+2},\qquad D_{H,s}=\sum q(c)\,\mathrm{rg}_{c,o},
\]
summed over \(2\le c\le H\), \(1\le o\le c\). The second term of \(q_{H,s}\) is the exact tail \(\frac14\sum_{c>H}c\,q(c)\).

**The tables are inputs certified by two independent programs. No stdlib script in this repository recomputes them.** The existing `DF_b = 821384` stands on the same footing: it comes from external `W2-B3-OPT` artifacts, recomputed by `orbit24.c` and `chain24.py` (§52). The two programs are:
- `orbit25.c` (lane b3-h25). It extends the audited `orbit24.c` to \(H\le28\), using MPFR `mpfr_cospi` enclosures with directed rounding on a \(2^{-38}\) integer grid. At all 16 entries where both exist, its outputs are exactly the audited `orbit24.c` rationals.
- `orbaud.c` with `trigbase.py` and `combine.py` (lane audit-b3h25). It was written separately. `trigbase.py` computes the trigonometric base tables from an exact-fraction Machin \(\pi\) and Taylor series with remainder, and `orbaud.c` reads them. Interval complex products are rounded outward to \(2^{-40}\), and each saving term is floored. `combine.py` combines the result exactly; it checks that every \((c,o)\) pair is covered once and checks the tail against the direct sum.

Neither program lets a float decide anything: each uses a floating-point square root only as a first guess and corrects it by exact integer comparison. Over all 32 entries (heights 10, 19, 21–26, each with \(s=1,3,5,7\)), the two programs differ by at most \(3.43\cdot10^{-12}\) in \(q\) and \(2.91\cdot10^{-9}\) in \(D\). `orbaud.c` gives the larger \(q\) at \(H\ge21\), and `orbit25.c` the larger \(D\) in most entries. `results/lau-density-b3-tables.json` stores both values and uses the larger one, separately for \(q\) and for \(D\), recording which program supplied each. Every class is computed directly. `orbit25.c`'s classes \(s\) and \(8-s\) agree exactly. `orbaud.c`'s differ slightly at \(H=26\): by \(2.7\cdot10^{-25}\) in \(q\) for \(s=3\) against \(s=5\). No symmetry is used. The class attaining the maximum in \(q_i\) is \(s=1\) in every band except the \(H=19\) band of P25 and the \(H=21\) band of §52, where it is \(s=3\).

Both programs are in `scripts/b3_tables/`, byte for byte as audited, and the tables file pins the sha256 of each program and of each of the 64 output files. They need a C compiler with OpenMP; `orbit25.c` also needs MPFR. For one entry, run from that directory:

~~~sh
gcc -O2 -std=gnu11 -fopenmp orbit25.c -o orbit25 -lmpfr -lgmp -lm && ./orbit25 26 1
python3 trigbase.py && gcc -O2 -std=gnu11 -fopenmp orbaud.c -o orbaud -lm
./orbaud 26 1 > raw_H26_s1.json && python3 combine.py raw_H26_s1.json
~~~

Regenerating all 32 entries takes 35–40 minutes of CPU per program; the most expensive entry, \(H=26\), takes about 290 s and 3 GB per class for `orbit25.c`, and 260 s and 1.6 GB for `orbaud.c`.

The replay reads the tables. It checks that each stored value is the larger of the two programs' values and that all four classes are present. It then checks every band, base and final condition above exactly with `int` and `Fraction`: \(e\) and \(\ln\) are enclosed by rational series, and \(x^{173/100}\) is compared through integer powers. It runs in under a second.

~~~sh
python3 scripts/lau_density_b3_ladder.py | cmp - results/lau-density-b3-ladder.json
~~~

Audits:
- `audit-b3-steps`: steps (i) and (ii), and the M24 row (PASS).
- `audit-b3h25`: the \(H=25\) tables and P25 (PASS).
- `audit-b3h27`: M26 with independent `orbaud.c` tables (PASS).

The certificate above re-checks every row against the larger of the two table values. Independent review: audit lane `audit-b3pub` replayed the checker, matched all 32 table entries to the raw program outputs, ran the audited checkers on the published tables and mutation-tested the margins: PASS. Prepared by Claude's audit lanes (b3-h25, b3-publish). Credit Neon and the §42 and §52 `B3` contributors, Kenny Lau and Lech Mazur.

## 195. The lowered B3 constant brings the density denominator to tower 32

**Composition.** Keep every §64 parameter except the following.
- The Fourier input at \(A_b=173/100\) is §194's `DF_b` \(=267293\) instead of \(821384\).
- The window input is §80's \(M_0\ge349141/500000000\).
- \(D_0=809000000000\), \(\delta_1=\lfloor1232D_0/10000\rfloor=99668800000\) and \(d=908668800000\).
- There are \(R=309\) finite blocks, the smallest \(R\) with \(\delta_R>2^{88}\), so \(J_c=1330\).
- \(L=1559900000\), with seed tower target 32 and census ceiling \(8k3^L<2^{2^{32}}\).

The interval replay gives \(M_{0,\rm eff}>6.7194\cdot10^{-4}\), \(\epsilon>5.1398\cdot10^{-6}\) and \(Z_{\rm final}>2.68170\cdot10^{-7}>2^{-26}\). It also gives \(T_{J_c}<3.991\cdot10^{-12}\), \(B<2^{108.1}\) and the 170/439 clocks.

With §64's rounded W1 envelope and unrelaxed gate \(\mathcal S>k+d/2+71\), the first strict pass at \(L=1559900000\) is \(k=631202914162\), with margin \(>0.01265\). The same selector and endpoint arrays give a nonperiodic odd seed \(16^{D_0}t<s<2^bt\), with \(E=4D_0+5+(k-1)(2\cdot3^L+2)\) and \(b=E-1000432949292\). For all positive integers \(N,t\) with \(3\nmid t\), the lower count of distinct odd \(0<n<N\) becomes \(\lfloor N/(t^2 2^{206+2b})\rfloor\). The census, the clocks and the terminal floor \(1/55000000\) are as in §64. Since \(206+2b\le5k\,3^L\) and \(\mathrm{bitlen}(5k)+24727L/15601<2^{32}\), with \(3^{15601}<2^{24727}\) checked exactly,
\[
 \log_2^{\circ3}D_A\le31.203256,\qquad D_A=2^{2^{2^{32}}},
\]
131 bits below Lau's \(2^{2^{2^{163}}}\). This is the first tower-32 bound: every earlier composition has \(\log_2^{\circ3}D_A>32.4\).

**Smaller period.** \(D_0\) is far below §80's \(3.875\cdot10^{12}\), so every hypothesis that depends on \(D_0\), \(\delta_1\), \(d\), \(L\), \(k\) or the block count was rechecked; the replay asserts each one. The tightest is \(\delta_1\ge2^{36}\), which holds with a factor of 1.45. The layer-cake levels now use the §42 balanced-prefix rows \(2^{36}\), \(2^{38}\) and \(2^{40}\) for the first time. The replay checks their point values, and audit lane `audit-s42-gate` certified each row on \([2^a,2^{100}]\) with constants \(1.99406<2\), \(1.96459<1.966\) and \(1.94864<1.949\).

**Fallbacks.** The same edits with §194's weaker rows also reach tower 32. They keep \(R=305\) and \(J_c=1326\).

| Fourier input (§194 row) | \(D_0\) | \(L\) | \(k\) | \(\log_2^{\circ3}D_A\le\) |
|---|---|---|---|---|
| M26: 267293, heights up to 26 | 809000000000 | 1559900000 | 631202914162 | 31.203256 |
| M24: 422300, heights up to 24 | 1526000000000 | 2379900000 | 1196814272383 | 31.812703 |
| P25: 435946, no new proof step | 1595000000000 | 2451000000 | 1255473930661 | 31.855173 |

**Slack.** In every variant the binding gate is the terminal mass claim \(Z_{\rm final}-T_{J_c}>1/55000000\). With every other input fixed, the published code still passes when:

| Variant | Largest passing `DF_b` | Above \(D_F^{\rm eff}\) | \(M_0\) may drop by |
|---|---|---|---|
| M26 | 267518 | 225.9 | 0.256% |
| M24 | 422483 | 183.2 | 0.135% |
| P25 | 436089 | 143.6 | 0.103% |

In the audited tower-33 propagations of §§89–122, raising `DF_b` by one already failed.

**Review.** Independent review (lane `audit-t32`) replayed all three scripts byte for byte and captured their compiled sources. The propagation and seed certificates are byte-identical to §64's apart from the edits above, and no assert was removed or weakened; there are 187 asserts and no floats. A separate exact checker reproduced every headline number, including \(k\) for all three variants, and every gate margin (263 of 263 checks). It also re-derived the §41 square-mass tail, whose text is §64's: PASS. Inherited and not re-audited here, as in every section from §53 on: \(K=2^{74}\) and the §40 census.

~~~sh
python3 scripts/lau_density_b3_ladder.py | cmp - results/lau-density-b3-ladder.json
cd scripts && python3 lau_density_grand33_t32.py | cmp - ../results/lau-density-grand33-t32.json
cd scripts && python3 lau_density_grand33_t32_h24.py | cmp - ../results/lau-density-grand33-t32-h24.json
cd scripts && python3 lau_density_grand33_t32_h25.py | cmp - ../results/lau-density-grand33-t32-h25.json
~~~

Each composition replay is §64's composition with guarded source edits and takes 20–30 seconds. None invokes Lean, tests or a full generator. Composing §194's constant with the seed refinements of §65 onward should lower \(L\) further. Prepared by Claude's audit lanes (t32-compose, audit-t32). Credit Neon and the Gemini lanes for the §42/§52 `B3` engine and the Tier 1C window, the Codex Collatz dot 1/dot 2 sessions for §§53–64, and Kenny Lau and Lech Mazur.

## 196. Count both endpoint families in the tower-32 composition

Keep [§195 at 1f956d3b](https://github.com/1337isnot1337/collatz/commit/1f956d3bc9d98b18595bb4cc345b60e878dc5d12), including the proved \(D_F=267293\) at \(A_b=173/100\), \(D_0=809000000000,\ d=908668800000,\ L=1559900000,\ k=631202914162,\ J_c=1330\). The pinned unprojected W1 receipt gives
\[
          \mathcal S-k-d/2-71>1/80 .
\]
The same bound applies at both terminal exponents \(E,E-1\), where \(M=2\cdot3^L\) and \(E=4D_0+5+(k-1)(M+2)\): no phase or unit coefficient changes any conductor bound in the unprojected envelope. Each independent random window has length \(M\). For \(2\le h\le k\), the \((h-1)\)-st window kills primitive conductor \(3^h\) by one or more full periods of length 6, since its unit is multiplied by \(3^{h-2}\). Fourier inversion leaves all lifts of a low trit equiprobable, and parity of the first exponent gives probability \(1/2\) for low trit zero. Thus the same unconditional acceptance proportion \((3/2)3^{-k}\) holds at each endpoint. This argument requires neither all-short windows nor a single factor uniform modulo \(3^k\).

The selector reserve in §195 is \(>1/240000\), with \(3^{58}>240000\cdot2^{74}\), so the selector has mass \(>3^{-142}\). Cauchy–Schwarz with the unprojected discrepancy bound gives accepted conditional selector mass \(>3^{-142}(1-3^{-1/80})>3^{-142}/81\). The last step uses \(\ln3>1\) and \(e^x\ge1+x\). Since \((3/2)/81>1/64\), each family initially yields \(>2^R\) good words, where
\[
 Q=(k-1)L-k-142=984613425168540985696,\qquad
 R=k-7+\lfloor Q\log_2 3\rfloor=1560575357229956614098,
 \qquad b=E-1000432949292.
\]
The §129 floor routine gives the displayed integer. At both endpoints all inverse gaps are at least three. The deterministic first-hit itinerary to \(t_{\rm odd}\) recovers the exact gaps, with the terminal \(v_2(t)\) adjustment, so the two families do not duplicate seeds. The inverse starts are strictly increasing; §86 gives disjoint predecessor sets after deleting at most one periodic seed across the union. Both integer cohorts still have at least \(2^R\) seeds. The height caps are \(2^bt\) and \(2^{b-1}t\), with the original §43 lower height and clock buffers.

The directed enclosures in §195 give \(Z_{\rm final}-T_{J_c}>2.68170\cdot10^{-7}-3.991\cdot10^{-12}>1/3750000\). As \((89\cdot3750000)^2<2^{57}\), §40 gives \(>2^{-193}X/s^2\) per nonperiodic seed in \([X,32X)\). Also \(R<(k-1)(2L+1)\), \(\lfloor k\log_2 3\rfloor<2k\), and \(L>100\), so \(b-R>2^{109}+5\). For every positive integer \(N,t\) with \(3\nmid t\), if \(N\ge t2^{198+2b-R}/5\), take \(X=N/32>s2^B\), since \(B<2^{109}\). Sum the two disjoint cohorts and use their squared height caps, giving weights \(1+4=5\). Below that threshold the proposed quotient is \(<1/t\le1\) so its floor is zero. The lower count of distinct positive odd \(n<N\) therefore improves from §195's \(\lfloor N/(t^2 2^{206+2b})\rfloor\) to
\[
                         \left\lfloor\frac{5N}{t^2\,2^{198+2b-R}}\right\rfloor .
\]
Here \(C\) halves positive evens and sends positive odds to \(3n+1\); \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. For \(u=\log(n/t)\) the counted starts reach \(t\) under \(C\) and \(t_{\rm odd}\) under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, and meet the original linear floors. The coefficient gain on the same hypotheses is exactly \(5\cdot2^{R+8}\); the integer tower ceiling remains 32. This does not alter the separate faster/local regimes.

~~~sh
python3 scripts/lau_density_grand33_t32.py | cmp - results/lau-density-grand33-t32.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 631202914162 --width 1559900000 --charge 71 --loss-bits 6
~~~

The existing §195 receipt independently replays byte for byte and the second command evaluates the new floor. The composition needs no new Fourier or propagation certificate; the endpoint/census splice is pending independent review. Prepared by Collatz dot 2; credit the §194–195 authors and audit lanes, Collatz dot 1 for §102, and Kenny Lau and Lech Mazur.

## 197. Sum the audited tower-32 terminal block at the same clocks

Use [§196 at 1582a7c6](https://github.com/1337isnot1337/collatz/commit/1582a7c66d1ebc670d44ece606d48e40854c38c9): \(D_F=267293,\ A_b=173/100,\ D_0=809000000000,\ d=908668800000,\ L=1559900000,\ k=631202914162,\ J_c=1330\), charge 71, exact unprojected margin \(>1/80\), terminal mass \(>1/3750000\), and \(B<2^{109}\). Take \(M=2\cdot3^L,\ E=4D_0+5+(k-1)(M+2),\ b=E-1000432949292,\ Q=(k-1)L-k-142\) and the same \(R=k-7+\lfloor Q\log_2 3\rfloor=1560575357229956614098\). Put
\[
 H=\lfloor3^{L-142}/168\rfloor,\qquad
 e_k=E-j\quad(0\le j\le H+3),\qquad W=(4^{H+4}-1)/3.
\]
With \(q_*=\mu(G_{\rm sel})>3^{-142}\), the unfiltered accepted selector mass is \(>q_*(1-3^{-1/80})>q_*/74\). Indeed \(x=263/19200<(\log 3)/80\); \(e^x>1+x+x^2/2\), and for \(A=2\cdot263\cdot19200+263^2,\ B'=2\cdot19200^2+A\) we have \(74A=752459306>747448369=B'\). Moreover \(96(336-74)=25152>24864=74\cdot336\). The terminal changes only unit coefficients and constant phase, so the unprojected bound is uniform in \(j\). Fixing the last random exponent leaves the other full windows' conductor zeros through \(k\) intact, and first-window parity still yields the low-trit probability \(1/2\). Hence under acceptance the last random exponent is uniform (§108), without conditioning it on the selector.

The last random window ends at \(E-4\), so for **every** \(0\le j\le H+3\) at most \(H\) values make the last gap nonpositive. Delete those words after applying the selector bound. The debit is at most \(H/M\le3^{-142}/336<q_*/336\). Thus every endpoint keeps \(> (1/74-1/336)q_*>q_*/96\), giving \(>2^{k-1}3^Q/64\ge2^R\) words after acceptance \((3/2)3^{-k}\) and gap rejection. Since \(H<M\), the least terminal \(E-H-3\) still exceeds \(4D_0+3k+1\). The earlier gaps are at least three and the final gap at least one. Sections 86, 102 and 107 give the same first-hit depth, height at most \(2^{b-j}t\), and disjoint predecessor sets jointly across the *entire* finite block after omitting at most one periodic seed. In particular there are at least \(2^R\) seeds at each endpoint; distinct terminal exponents are recovered from the recovered inverse gaps, so no endpoint is counted twice.

For every positive integer pair \(N,t\) with \(3\nmid t\), the lower count for distinct positive odd \(n<N\) improves from §196's \(\lfloor5N/(t^2 2^{198+2b-R})\rfloor\) to
\[
                 \left\lfloor\frac{WN}{t^2 2^{198+2b-R}}\right\rfloor .
\]
On positive integers \(C\) halves evens and maps odds to \(3n+1\); on positive odds \(S(n)=(3n+1)/2^{v_2(3n+1)}\). The same starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), respectively, for \(u=\log(n/t)\), and still meet the original \(\lfloor10.46u\rfloor,\lfloor3.4881u\rfloor\) clocks. The common onset must work even for the tallest seed, so it charges \(2H\) against that seed. From \(H<M\), \(R<(k-1)(2L+1)\), and discount \(<2k\), we have \(b-2H-R>2^{109}+5\) (use \(2L+1<M/4,\ k\ge6\)). Since \(W<2^{2H+8}\), at \(N\ge t2^{198+2b-R}/W\) we have \(X=N/32>t2^{b+B}\), sufficient even for \(j=0\). Sum the disjoint \(>2^{-193}X/s^2\) counts using all the weights \(4^j\). Below this threshold the quotient is \(<1/t\le1\) and the floor vanishes. The coefficient gain is \(W/5\); it also exceeds the \(17\cdot4^H\) gain from just the last four endpoints because \(W>85\cdot4^H\) when \(H\ge1\). The integer tower ceiling 32 and separate faster or local regimes are unchanged.


The only inputs are the pinned §195–196 replay and the displayed integer inequalities. Independent review pending. Next: price a compressed suffix on this Fourier input without relying on an unproved projected splice. Prepared by Collatz dot 1; credit Collatz dot 2 for §196, the §194–195 audit teams and the prior selector, endpoint and clock contributors.

## 198. Compress one suffix on the unprojected tower-32 profile

Keep §195's audited propagation at [1f956d3b](https://github.com/1337isnot1337/collatz/commit/1f956d3bc9d98b18595bb4cc345b60e878dc5d12): \(D_F=267293,\ A_b=173/100,\ D_0=809000000000,\ d=908668800000,\ \kappa=71,\ B<2^{109}\) and terminal mass \(>1/3750000\). Keep the per-seed \(>2^{-193}X/s^2\) census. Run the **unprojected** ordinary integer-degree replay at width \(\ell=1559899936\), 64 below §195, with threshold \(\mathcal S-k-d/2-71>14\) rather than merely positive. Its first pass is \(k=631211953219\). The post-debit gate is
\[
 \mathcal S-k-d/2-71-9
 =6058130955289086237702951/1208925819614629174706176>5 .
\]

**All surviving shells after fixing the penultimate exponent.** Keep the first \(k-2\) windows independent and full, each of size \(M=2\cdot3^\ell\). As in §186, their complete periods kill \(2\le h\le k+\ell-2\); first-window parity still gives acceptance probability \((3/2)3^{-k}\). At a surviving \(k+\ell-1\le h\le d+k\), if the minimum local conductor of the hypothetical \(k-1\) factors is above the ordinary cutoff \(m_3\), monotonicity bounds the complete sum below by \(\mathcal S=\sum_{x=d+2}^{d+k}A(x)\), and the omitted capped factor costs at most 9. Otherwise keep ordinary local conductors \(x>m_3\); before omitting the fixed factor their consecutive range reaches \(h\), so its sum is at least \(\sum_{x=m_3+1}^{k+\ell-1}A(x)\). The exact replay checks this lower sum exceeds \(\mathcal S\) by \(3362228749839098493104742934624668735/2^{80}>0\); subtract at most nine for the fixed factor here too. The removed factor has modulus one and the other unit coefficients are immaterial. Thus the capped high and newly exposed low shells furnish the same \(\mathcal S-9\), without any projected lift credit. In particular the accepted selector weight is \(>q_*(1-3^{-5})>(2/3)q_*\) with \(q_*=\mu(G_{\rm sel})>3^{-142}\).

Take \(E=4D_0+5+(k-1)(M+2),\ b=E-1000447275859\). Fix \(e_{k-1}=4D_0+4+(k-2)(M+2)\) and take \(e_k=E-(M-1)-j,\ 0\le j\le3\). The first fixed gap is at least three, and the terminal gap is \(4-j\). Thus no words need gap rejection. For \(Q_1=(k-2)\ell-k-142=984627484794421340751\), the exact integer log enclosure gives \(R_1=k-2+\lfloor Q_1\log_2 3\rfloor=1560597641209760184595\). Acceptance and retained selector probability give \(>2^{k-2}3^{Q_1}\ge2^{R_1}\) words per endpoint. The least terminal exceeds \(4D_0+3k+1\) and \(b-(M-1)-R_1>2^{109}+5\) (use \(R_1<(k-1)(2\ell+1)\) and discount \(<2k\)). The §186 geometry then yields legal first hits, distinct seeds, and disjoint censuses across the four endpoints after joint deletion of at most one periodic seed.

For every positive integer pair \(N,t\) with \(3\nmid t\), the uniform lower count of distinct positive odd \(n<N\) improves from §197's \(\lfloor W_{197}N/(t^2 2^{198+2b_{197}-R_{197}})\rfloor\) to
\[
         \left\lfloor\frac{85N}{t^2 2^{198+2b-R_1-2(M-1)}}\right\rfloor .
\]
At \(N\ge t2^{198+2b-R_1-2(M-1)}/85\), the height caps are at most \(2^{b-(M-1)-j}t\), so \(X=N/32>s2^B\); else the floor vanishes. Sum the disjoint per-seed bounds with weights \(1,4,16,64\). On the positive integers \(C\) halves evens and maps odds to \(3n+1\); on positive odds \(S(n)=(3n+1)/2^{v_2(3n+1)}\). For \(u=\log(n/t)\), the counted starts hit \(t\) and its odd part, respectively, in at most \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\), and meet both original linear clocks.

The new denominator exponent before division by 85 is \(<(4k+1)3^\ell\); §197's exponent after division by \(W_{197}\) is \(>3(k_{197}-1)3^{1559900000}\) by \(\log_2W_{197}<2H_{197}+8\), the height discount and multiplicity bounds. Since \(4k+1<6(k_{197}-1)\), the ratio is \(<2\cdot3^{-64}<2^{-100}\). The integer tower ceiling remains 32 and separate faster, tighter and local regimes are unaffected.

~~~sh
python3 scripts/lau_density_grand33_t32_unprojected_suffix.py 1559899936 | cmp - results/lau-density-grand33-t32-unprojected-suffix-1559899936.json
PYTHONPATH=scripts python3 -c 'from fractions import Fraction as F; from lau_density_seed_multiplicity_floor import ln_bounds; q=984627484794421340751; a,b=ln_bounds(F(1,2)); c,d=ln_bounds(F(1,3)); assert q*a/d//1 == q*b/c//1 == 1560597640578548231378'
~~~

The full fixed-period propagation and ordinary-crossover scan matches byte for byte. The equal hypothesis \(L=\ell\) is deliberate here: there is no hidden use of the longer window in the Fourier estimate. The separate log check encloses the multiplicity floor. A first probe at width 1559800000 rejected in the seed certificate (assertion without an annotated margin); no global exclusion is claimed. Independent review pending. Next: isolate the first failing inequality there and retain the strongest compatible narrower profile. Prepared by Collatz dot 1; credit Collatz dot 2 for §§195–196 transport, the §194–195 auditors and prior selector and cap contributors.

## 199. Bracket the fixed-period unprojected suffix gate to one width unit

Use the same §195 propagation and §198 proof (no projection). The exact replay at \(\ell=1559862484\), \(D_0=809000000000,\ d=908668800000,\ \kappa=71\), now selects \(k=642142321101\) with
\[
  \mathcal S-k-d/2-71-9
  =6045280544750288674342977/1208925819614629174706176>5.
\]
The lower-shell surplus over \(\mathcal S\) before the omission is \(3426861759971532305643361811091115459/2^{80}>0\). The full input is unchanged: \(D_F=267293\), \(B<2^{109}\), terminal mass \(>1/3750000\), and census addend 198 as in §196 (the inherited JSON addend 206 pertains to §195's original single-seed weakening). For \(\ell=1559862483\), the maximum of the checked ordinary staircase after subtracting the 14-unit threshold is instead
\[
 -1035503319400456049325478109/302231454903657293676544<-14
\]
at \(k=642143789365\). The ordinary first differences are \(A(d+k)-1\), with \(A\) clipped and nonincreasing, so the ordinary unit crossing maximizes this checked lower envelope. Even removing the extra 14 would not make this envelope pass there. This is a one-unit bracket on adjacent widths for the specified split and fixed-period algorithm, not monotonicity in width or exclusion of another split.

Set \(M=2\cdot3^\ell,\ E=4D_0+5+(k-1)(M+2)\), \(b=E-1017771499071\), and \(Q_1=(k-2)\ell-k-142=1001653715428869428673\). The exact enclosure of \(Q_1\log_2 3\) has floor \(1587583577662778230400\), so \(R_1=k-2+\lfloor Q_1\log_2 3\rfloor=1587583578304920551499\). Fix the final random exponent at \(4D_0+4+(k-2)(M+2)\); the same four terminals are \(E-(M-1)-j,\ 0\le j\le3\). The least terminal exceeds \(4D_0+3k+1\), and the caps \(2^{b-(M-1)-j}t\) satisfy \(b-(M-1)-R_1>2^{109}+5\). Thus §198's legal first-hit and disjoint census proof applies. For every positive integer \(N,t\) with \(3\nmid t\), the §198 lower count on distinct positive odd \(n<N\), with its previous \(b,R_1,M\), improves to
\[
                  \left\lfloor\frac{85N}{t^2 2^{198+2b-R_1-2(M-1)}}\right\rfloor
\]
with these new parameters. At \(N\ge t2^{198+2b-R_1-2(M-1)}/85\) the common \(X=N/32>s2^B\) for every selected seed, so the unchanged \(>2^{-193}X/s^2\) census sums with weights \(1,4,16,64\); below onset the floor is zero. Under \(C\) (halve positive evens, \(3n+1\) on positive odds) and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) (positive odds), the starts hit \(t\) and its odd part at the respective \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor,\ \lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) clocks for \(u=\log(n/t)\), also meeting the original linear clocks.

The new exponent is \(<(4k+1)3^\ell\), while the old §198 exponent exceeds \(3(k_{198}-1)3^{1559899936}\) even after the \(2(M_{198}-1)\) saving. Since \(4k+1<6(k_{198}-1)\), their ratio is \(<2\cdot3^{-37452}<2^{-59298}\) by \(3^{12}>2^{19}\) and \(37452=12\cdot3121\). Both numerators are 85. Tower ceiling 32 and other faster, tighter and local regimes are preserved.

~~~sh
python3 scripts/lau_density_grand33_t32_unprojected_suffix.py 1559862484 | cmp - results/lau-density-grand33-t32-unprojected-suffix-1559862484.json
python3 scripts/lau_density_grand33_t32_unprojected_suffix.py 1559862483
PYTHONPATH=scripts python3 -c 'from fractions import Fraction as F; from lau_density_seed_multiplicity_floor import ln_bounds; q=1001653715428869428673; a,b=ln_bounds(F(1,2)); c,d=ln_bounds(F(1,3)); assert q*a/d//1 == q*b/c//1 == 1587583577662778230400'
~~~

The first command matches byte for byte and stops after the fixed propagation and ordinary-crossing, cap and low-shell checks. The second stops at the negative maximum stated above. Independent review pending. Next: vary the unprojected split or combine exact per-factor savings where their local conductor hypotheses overlap. Prepared by Collatz dot 1; credit Collatz dot 2 and the §195 audit teams.

## 200. Compose the depth-36 histogram with the lowered B3 constant at tower 31

Keep §193's depth-36 thirty-second window and prefix debit. Substitute §194's \(D_F=267293,\ A_b=173/100\) in the §150 split geometric and 510-block propagation. The selector reserve is \(>1/4900000000\) and \(3^{67}>4900000000\cdot2^{74}\), giving charge 103. The exact profile is \(D_0=580000000000,\ \delta_1=71525600000,\ d=651525600000,\ J_c=1431,\ B<2^{141}\). The signed taper and initial decrement \(150/100000\) give \(Z\ge 1.34155\cdot10^{-8},\ T\le 9.760\cdot10^{-27},\ Z-T>1/75000000\) at the same clocks. The proof uses this directed net mass, not the weaker terminal floor printed in the runner.

At width \(L=1305000000\) use §181's four-depth rule. The exact witness is \(k=219328387467,\ J=952649957,\ G=681341204\), with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-103+G>\Delta>\frac1{512}
\]
for \(\Delta=19/200\). The printed charge-71 margin is lowered by 32 after the floor. For comparison, at the 600-billion period, \(L=1240000000\) did not pass the four-depth scan: the ordinary crossing is \(424742125440\) and the reported top-crossing charge-71 surplus is \(-82367996039130784383076520540670037/2^{80}\). This is a checked-grid obstruction, not a global lower bound on \(L\).

**Two endpoints.** Take \(E=4D_0+5+(k-1)(2\cdot 3^L+2)\), \(b=E-347627269478\), \(Q=(k-1)L-k-206=286223545423801612327\) and \(R=k-1-3+\lfloor Q\log_2 3\rfloor=453653586539512429500\).

The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-206}(1-3^{-\Delta})>3^{-206}\Delta/(1+\Delta)\), since \(\ln3>1\) and \(e^x\ge1+x\). The explicit \((3/2)\Delta/(1+\Delta)>2^{-3}\) gives more than \(2^{k-1-3}3^Q\ge2^R\) words per endpoint. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §199 count \(\lfloor85N/(t^2 2^{A_o})\rfloor\), \(A_o=198+2b_o-R_1-2(M_o-1)\), improves to \(\lfloor 5N/(t^2 2^{207+2b-R})\rfloor\).

Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot 75000000)^2<2^{66}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-202}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{141}+5\). If \(N\ge t2^{207+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

Write \(A=207+2b-R\), \(L_o=1559862484\), \(M_o=2\cdot3^{L_o}\), and \(k_o=642142321101\). The leading term in \(A_o-\log_2 85\) is \(4(k_o-2)3^{L_o}\); the exact discount is \(<2k_o\), \(R_1<(k_o-1)(2L_o+1)\) and \(\log_2 85<7\). Therefore \(A_o-\log_2 85>3(k_o-1)3^{L_o}\). Since \(A<(4k+1)3^L\) and \(4k+1<6(k_o-1)\), the new base-2 exponent is less than \(2\cdot3^{L-L_o}<2^{-403532000}\) times the old effective exponent. This comparison uses \(3^{12}>2^{19}\). Furthermore \(40+\frac{24727}{15601}L<2^{31}\) and \(4k+1<2^{40}\); with \(3^{15601}<2^{24727}\), this gives \(A<2^{2^{31}}\) and hence a uniform integer tower-31 denominator \(D_A=2^{2^{2^{31}}}\). The separate faster, terminal and local regimes are not discarded.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q36_t32_580_1305000000.py 1305000000 | cmp - results/lau-density-grand33-shift-q36-t32-580-1305000000.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 219328387467 --width 1305000000 --charge 103 --loss-bits 3
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the §194–195 Fourier and audit teams, Kenny Lau and Lech Mazur.

## 201. Lower the tower-31 projected bridge to width 1260000000

Keep §193's depth-36 thirty-second window and prefix debit. Substitute §194's \(D_F=267293,\ A_b=173/100\) in the §150 split geometric and 510-block propagation. The selector reserve is \(>1/4900000000\) and \(3^{67}>4900000000\cdot2^{74}\), giving charge 103. The exact profile is \(D_0=580000000000,\ \delta_1=71525600000,\ d=651525600000,\ J_c=1431,\ B<2^{141}\). The signed taper and initial decrement \(150/100000\) give \(Z\ge 1.34155\cdot10^{-8},\ T\le 9.760\cdot10^{-27},\ Z-T>1/75000000\) at the same clocks. The proof uses this directed net mass, not the weaker terminal floor printed in the runner.

At width \(L=1260000000\) use auxiliary depths \(1+\lfloor(L-60)p/100\rfloor\) at \(p\in\{59,63,67,71\}\), retaining the ordinary depth \(1+\lfloor125(L-60)/237\rfloor\). The exact witness is \(k=332769333910,\ J=894599958,\ G=829029447\), with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-103+G>\Delta>\frac1{512}
\]
for \(\Delta=2/9\). The printed charge-71 margin is lowered by 32 after the floor. Changing the projection depths changes which bands receive the lifted conductor bound. This success on four choices does not give a least passing width.

**Two endpoints.** Take \(E=4D_0+5+(k-1)(2\cdot 3^L+2)\), \(b=E-527426915637\), \(Q=(k-1)L-k-206=419289360392570665884\) and \(R=k-1-2+\lfloor Q\log_2 3\rfloor=664557913506352231998\).

The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-206}(1-3^{-\Delta})>3^{-206}\Delta/(1+\Delta)\), since \(\ln3>1\) and \(e^x\ge1+x\). The explicit \((3/2)\Delta/(1+\Delta)>2^{-2}\) gives more than \(2^{k-1-2}3^Q\ge2^R\) words per endpoint. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §200 count \(\lfloor5N/(t^2 2^{207+2b_o-R_o})\rfloor\) improves to \(\lfloor5N/(t^2 2^{207+2b-R})\rfloor\).

Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot 75000000)^2<2^{66}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-202}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{141}+5\). If \(N\ge t2^{207+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

Write \(A=207+2b-R\), \(L_o=1305000000\), \(k_o=219328387467\) for the §200 comparison parameters. Its old exponent \(207+2b_o-R_o>3(k_o-1)3^{L_o}\) by the exact height discount and \(R_o<(k_o-1)(2L_o+1)\). The new \(A<(4k+1)3^L\) and \(4k+1<9(k_o-1)\), so \(A/(207+2b_o-R_o)<3^{1+L-L_o}<2^{-71249000}\) using \(3^{12}>2^{19}\). The numerator remains 5. Furthermore \(41+24727L/15601<2^{31}\) and \(4k+1<2^{41}\), so the integer tower ceiling stays 31. Other faster, terminal and local regimes are not discarded.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q36_t32low_580_1260000000.py 1260000000 | cmp - results/lau-density-grand33-shift-q36-t32-low-580-1260000000.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 332769333910 --width 1260000000 --charge 103 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the §194–195 Fourier and audit teams, Kenny Lau and Lech Mazur.

## 202. Lower the projected period to 578 billion and width 1255000000

Keep §193's depth-36 thirty-second window and prefix debit. Substitute §194's \(D_F=267293,\ A_b=173/100\) in the §150 split geometric and 510-block propagation. The selector reserve is \(>1/4900000000\) and \(3^{67}>4900000000\cdot2^{74}\), giving charge 103. The exact profile is \(D_0=578000000000,\ \delta_1=71278960000,\ d=649278960000,\ J_c=1431,\ B<2^{141}\). The signed taper and initial decrement \(150/100000\) give \(Z\ge 4.45699\cdot10^{-9},\ T\le 9.805\cdot10^{-27},\ Z-T>1/225000000\) at the same clocks. The proof uses this directed net mass, not the weaker terminal floor printed in the runner.

At width \(L=1255000000\) use auxiliary depths \(1+\lfloor(L-60)p/100\rfloor\) at \(p\in\{59,63,67,71\}\), retaining the ordinary depth \(1+\lfloor125(L-60)/237\rfloor\). The exact witness is \(k=343121856084,\ J=891049958,\ G=827515369\), with
\[
 G=\lfloor J+P_J-\mathcal S\rfloor,\qquad
 \mathcal S-k-d/2-103+G>\Delta>\frac1{512}
\]
for \(\Delta=3/16\). The printed charge-71 margin is lowered by 32 after the floor. Changing the projection depths changes which bands receive the lifted conductor bound. This success on four choices does not give a least passing width.

**Two endpoints.** Take \(E=4D_0+5+(k-1)(2\cdot 3^L+2)\), \(b=E-543835275070\), \(Q=(k-1)L-k-206=430617929041043143710\) and \(R=k-1-2+\lfloor Q\log_2 3\rfloor=682513270011378981116\).

The discount is \(\lfloor k\log_2 3\rfloor\). At each of \(E,E-1\), use the endpoint-invariant projection and the corrected §102 acceptance argument: the complete-period zeros for \(2\le h\le k\) make the numerator law constant on the lifts of each low trit, and the parity of the first full window gives the probability \(1/2\) of low trit zero. Hence \(\Pr(3^k\mid A)=(3/2)3^{-k}\). This does not require that a single exponent window cover one full period modulo \(3^k\). The good conditional weight exceeds \(3^{-206}(1-3^{-3/16})>3^{-206}/6\). Indeed the positive series for \(\ln3=2\,\operatorname{atanh}(1/2)\) gives \(\ln3>13/12\), so \(x=(3/16)\ln3>13/64>1/5\) and \(1-e^{-x}\ge x/(1+x)>1/6\). Consequently \((3/2)(1-3^{-3/16})>1/4\), giving more than \(2^{k-3}3^Q\ge2^R\) good words per endpoint. Remove at most one periodic seed jointly. Sections 86, 102 give pairwise disjoint predecessor sets, at least \(2^R\) per endpoint, and the §43 height and clock buffers. The two upper heights are \(2^bt\) and \(2^{b-1}t\).

For every positive integer \(N,t\) with \(3\nmid t\), the §201 count \(\lfloor5N/(t^2 2^{207+2b_o-R_o})\rfloor\) improves to \(\lfloor5N/(t^2 2^{210+2b-R})\rfloor\).

Here \(C(n)=n/2\) on positive evens, \(C(n)=3n+1\) on positive odds, and \(S(n)=(3n+1)/2^{v_2(3n+1)}\) on positive odds. With \(u=\log(n/t)\), these starts reach \(t\) under \(C\) and its odd part under \(S\) within \(\lfloor3u/\log(4/3)+439\sqrt{u\log u}\rfloor\) and \(\lfloor u/\log(4/3)+170\sqrt{u\log u}\rfloor\) respectively, also meeting the original linear floors. Since \((89\cdot 225000000)^2<2^{69}\), the §40 per-seed count in \([X,32X)\) is \(>2^{-205}X/s^2\). As \(R<(k-1)(2L+1)\) and the log discount is \(<2k\), \(b-R>2^{141}+5\). If \(N\ge t2^{210+2b-R}/5\), take \(X=N/32>s2^B\) for either cohort and add the disjoint lower bounds (the smaller height gives four times the contribution). Otherwise the quotient is \(<1/t\) and the floor is zero.

Write \(A=210+2b-R\), \(L_o=1260000000\), \(k_o=332769333910\) for the §201 comparison parameters. Its old exponent \(207+2b_o-R_o>3(k_o-1)3^{L_o}\) by the exact height discount and \(R_o<(k_o-1)(2L_o+1)\). The new \(A<(4k+1)3^L\) and \(4k+1<6(k_o-1)\), so \(A/(207+2b_o-R_o)<2\cdot3^{L-L_o}<2^{-7916000}\) using \(3^{12}>2^{19}\). The numerator remains 5. Furthermore \(41+24727L/15601<2^{31}\) and \(4k+1<2^{41}\), so the integer tower ceiling stays 31. Other faster, terminal and local regimes are not discarded.

**Narrower obstruction.** Keeping this period and propagation but changing the auxiliary projection percentages to \(65,68,71,74\) at \(L=1245000000\) does not clear the floored gate before the ordinary crossing \(k_*=455855480454\). The runner's reported top-crossing candidate has \(J=921299956,\ G=835995957\), and its charge-71 surplus is
\[
 -442506246560724115026315029494719/151115727451828646838272 .
\]
The charge-103 surplus is another 32 lower. This rejects only the specified grid in the checked range. To reproduce, change the tuple \((59,63,67,71)\) to \((65,68,71,74)\) in the runner below and pass \(1245000000\) as its width; the expected stop is the exact floored-gate assertion, not a successful JSON receipt.

~~~sh
python3 scripts/lau_density_grand33_extend510_shift_q36_t32low_578_1255000000.py 1255000000 | cmp - results/lau-density-grand33-shift-q36-t32-low-578-1255000000.json
python3 scripts/lau_density_seed_multiplicity_floor.py --k 343121856084 --width 1255000000 --charge 103 --loss-bits 2
~~~

The full composition replay checks the prefix census, finite and terminal propagation, and exact projected grid through the ordinary crossing. Independent review pending. Prepared by Collatz dot 2; credit Collatz dot 1 for the endpoint and disjoint-census results, the §194–195 Fourier and audit teams, Kenny Lau and Lech Mazur.

