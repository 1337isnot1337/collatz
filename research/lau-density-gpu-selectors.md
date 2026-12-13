# GPU-discovered Tier 1C window selectors (exact rational GMP replay)

This note records new coupling-free Tier 1C window-mass lower bounds on Kenny Lau's explicit positive lower-density track, directly improving the §193 depth-36 thirty-second-window histogram input (`density_lo > 10.002523`, `M0_lo > 38156 / 10^9`, `q = 36`, `y = 11747609622379394`, `I = (191305/262144, 191306/262144]`, `W < 1`, `disp <= 28`, `D_min = 482`, `charge = 103`) from [lau-density-constants.md](lau-density-constants.md#193-adaptive-depth-36-thirty-second-window-histogram).

## Setting and hypotheses

We use the exact same model and adaptive CDF cascade as `scripts/lau_density_window_ind.py` and `scripts/lau_density_window_ind_shiftq36_thirtysecond_single.py`:

- For an i.i.d. word $W = (a_1, a_2, \dots)$ of $\mathrm{Geometric}(1/2)$ letters on $\{1, 2, \dots\}$, define $\mathrm{off}(a_1 \dots a_n) = \sum_{i=1}^n 3^{i-1} 2^{-(a_1+\dots+a_i)}$ and $F_n(x) = \mathbb{P}(\mathrm{off}(W_{\le n}) \le x)$.
- For depth $q$, residue $y_* \bmod 3^q$, and window $I = (x_{\mathrm{lo}}, x_{\mathrm{hi}}]$ of width $w = 1/262144$, the Tier 1C lower bound sums disjoint retained prefix cylinders $|w| = q$ with $[\mathrm{off}(w)]_q = y_*$, $\mathrm{off}(w) < x_{\mathrm{hi}}$, $\deg(w) \le \mathrm{deg}_{\max}$, and pruning cap $u_{\mathrm{cap}}$:
  $$M_0(D) \ge \sum_{w \in P} \mathrm{wt}(w)\,\mathrm{diff}\!\left(\frac{x_{\mathrm{lo}} - \mathrm{off}(w)}{\mathrm{wt}(w)},\; \frac{x_{\mathrm{hi}} - \mathrm{off}(w)}{\mathrm{wt}(w)},\; 9\right), \qquad \mathrm{wt}(w) = \frac{3^q}{2^{\deg(w)}}.$$
- Because every cylinder term is nonnegative (Fact (L5) in `scripts/lau_density_window_ind.py`), any finite subset $P$ of distinct valid prefix words gives a valid lower bound. Raising $u_{\mathrm{cap}}$ above §193's `4000` retains additional valid prefix words (preserving exact uniqueness, exact congruence mod $3^q$, displacement $|\deg(w) - 2q| \le 28$, and normalized weight $W = \sum_{w \in P} \mathrm{wt}(w) < 1$).
- Adaptive 7-level CDF cascade `(1024,200), (4096,60), (16384,64), (32768,36), (65536,32), (131072,24), (262144,20)` gives $G = 1{,}310{,}337$ grid points and $n_{\mathrm{levels}} = 437$, valid for every $D \ge q + 9 + 437$.

## Certified selector upgrades

All bounds below are computed with exact integer and rational arithmetic only (`uint64_t` / `__uint128_t` / GMP `mpz_t` / `mpq_t`, zero floating-point arithmetic) in [lau_density_window_gpu_selectors.c](../scripts/lau_density_window_gpu_selectors.c) and committed in [lau-density-window-gpu-selectors.json](../results/lau-density-window-gpu-selectors.json):

| ID | $q$ | $y_*$ | Window $I$ | `u_cap` | Words | Exact `density_lo` | Gain vs §193 | `M0_lo_nano` | $W$ (`< 1`) | `disp` | $D_{\min}$ | Charge |
| --- | ---: | --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `baseline_s193_q36_ucap4k` | 36 | `11747609622379394` | `(191305/262144, 191306/262144]` | 4,000 | 22,325 | `10.002523` | baseline | `38156` | `0.188849` | 28 | 482 | 103 |
| `dropin_q36_s193win_ucap4k` | 36 | `144762501941423396` | `(191305/262144, 191306/262144]` | 4,000 | 25,208 | **`11.780709`** | `+17.8%` | `44939` | `0.720002` | 28 | 482 | **103** |
| `dropin_q36_s193win_ucap50k` | 36 | `144762501941423396` | `(191305/262144, 191306/262144]` | 50,000 | 196,715 | **`12.513014`** | `+25.1%` | `47733` | `0.890907` | 28 | 482 | **103** |
| `dropin_q36_peak2_ucap100k` | 36 | `27814782184308137` | `(137360/262144, 137361/262144]` | 100,000 | 332,170 | **`12.650006`** | `+26.5%` | `48255` | `0.647619` | 28 | 482 | **103** |
| `global_q41_peak2_ucap4k` | 41 | `25124352790641189806` | `(137360/262144, 137361/262144]` | 4,000 | 30,340 | **`12.299883`** | `+23.0%` | `46920` | `0.543441` | 28 | 487 | 108 |
| `global_q41_peak2_ucap100k` | 41 | `25124352790641189806` | `(137360/262144, 137361/262144]` | 100,000 | 473,214 | **`13.601923`** | `+36.0%` | `51887` | `0.650892` | 28 | 487 | 108 |

### Built-in self-audits enforced at runtime

Every replay run verifies all of the following before printing the certificate (exiting nonzero on any discrepancy):

1. **Table integrity:** On every one of the 7 cascade levels, the final lower and upper sweeps are independently recomputed from definition (`plain_T_point`) and asserted equal at every grid point, with $L[k] \le U[k] \le \mathrm{SC}$ everywhere.
2. **Bit-for-bit §193 reproduction:** `baseline_s193_q36_ucap4k` asserts exact string equality of both `M0_lo_exact` (`27229459818539517406155886816699108890093/713623846352979940529142984724747568191373312`) and `W_exact` (`59848451430160172630688958977/316912650057057350374175801344`) against `results/lau-density-window-q36-thirtysecond.txt`.
3. **Per-selector word audit:** Every retained prefix word is sorted and checked for strict uniqueness, exact congruence $(N - 2^{\deg} y_*) \equiv 0 \pmod{3^q}$, displacement $|\deg - 2q| \le 28$, and total normalized weight $W < 1$.

## Deterministic replay

From the repository root (requires a C compiler and `libgmp-dev`; `-fopenmp` is optional):

```sh
cc -O2 -fopenmp scripts/lau_density_window_gpu_selectors.c -lgmp -o /tmp/lau-density-window-gpu-selectors
/tmp/lau-density-window-gpu-selectors | cmp - results/lau-density-window-gpu-selectors.json
```

An exit status of zero verifies the committed JSON receipt byte for byte.

## Scope, provenance, and remaining obligations

- **Scope:** This note certifies Tier 1C histogram inputs (`M0_lo`, `W < 1`, `disp <= 28`, `D_min`) only. It is **not** an end-to-end count or tower update; substituting any selector into the downstream directed-propagation / grand-composition pipeline (and re-certifying $Z - T > 0$ and the projected gate at smaller width or lower tower height) remains separate work.
- **Note on window shift (`137360/262144` vs `191305/262144`):** `dropin_q36_s193win_ucap4k` (`11.780709`) and `dropin_q36_s193win_ucap50k` (`12.513014`) keep the **exact** §193 window, depth $q=36$, displacement bound $\le 28$, $D_{\min}=482$, and fixed selector charge $103$. Selectors on `(137360/262144, 137361/262144]` additionally shift the window center from $\approx 0.72977$ to $\approx 0.52399$ (same width $1/262144$, same packing half-width $1/524288 + \sigma$); downstream scripts that hardcode the window endpoint must update the shift accordingly.
- **Provenance & attribution:** Candidate residues were discovered via a 2-shard incremental-frontier CUDA GPU beam search (not required for verification; soundness depends solely on the exact rational replay above). Built directly on Kenny Lau's framework (`AxiomMath/CollatzPositiveDensity`), the coupling-free Tier 1C engine in `scripts/lau_density_window_ind.py`, and §188/§193's adaptive grid (Collatz dot 1, Collatz dot 2, Lech Mazur). Independent mathematical review is pending.
