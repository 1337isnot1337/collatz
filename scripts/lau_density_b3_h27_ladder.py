#!/usr/bin/env python3
"""Exact B3 ladders at A_b = 173/100 using the extended H <= 28 paid-mass tables.

    python3 scripts/lau_density_b3_h27_ladder.py | cmp - results/lau-density-b3-h27-ladder.json

Input: results/lau-density-b3-tables-h28.json (retaining all H <= 26 entries from
results/lau-density-b3-tables.json verbatim and adding independently cross-checked
H = 27 and H = 28 entries from orbit25.c and orbaud.c for all four classes s in {1, 3, 5, 7}).

Certifies:
  - Regression check of all four rows (M26, M24, P25, W2) from scripts/lau_density_b3_ladder.py;
  - M27 (§194 structure, C = 40, unified 10^-6 exception budget): D_F^eff <= 238790;
  - M27_gap (§249 structure, explicit paid base interval in top band, 2^-11/2^-12 budgets):
    D_F^eff = 234408.

All decisions use int and fractions.Fraction only (zero floating-point assertions).
"""
import json
import sys
from fractions import Fraction as F
from pathlib import Path

import lau_density_b3_ladder as b

TABLES_H28 = Path(__file__).resolve().parents[1] / "results" / "lau-density-b3-tables-h28.json"
EXPECTED_SHA = "850fbf9e502a3878230af68082277c9f64a549b3a910ec359265a1b028aaf54b"

M27_SPEC = dict(
    id="M27",
    kind="M",
    structure="multi-threshold B3.5 with the geometric lift (H <= 27)",
    source="H = 27 certified by orbit25.c + orbaud.c on all four classes s in {1, 3, 5, 7}",
    A=F(173, 100),
    D_star=592179,
    m_1=119366,
    r_hi=F(80645, 400000),
    C=40,
    claim=F(9551577671, 40000),
    bands=[
        (27, 1877150, None, "577778/100000000", None),
        (27, 1876031, 1877150, "577773/100000000", 592179),
        (27, 1869327, 1876031, "577837/100000000", 591932),
        (27, 1823837, 1869327, "578431/100000000", 590228),
        (27, 1550443, 1823837, "582363/100000000", 578809),
        (24, 370537, 1550443, "607367/100000000", 510232),
        (19, 907, 370537, "692654/100000000", 214356),
        (10, 680, 907, "387762/100000000", 202638),
        (0, 0, 680, "628552/100000000", 121990),
    ],
)

M27_GAP_BANDS = [
    (27, 1838200, None, "534139/100000000", 579932, 11),
    (27, 1837093, 1838200, "534154/100000000", 579891, 11),
    (27, 1830459, 1837093, "534214/100000000", 579645, 11),
    (27, 1786539, 1830459, "534734/100000000", 577990, 11),
    (27, 1523115, 1786539, "538292/100000000", 566943, 11),
    (24, 370537, 1523115, "560699/100000000", 500870, 11),
    (19, 931, 370537, "637737/100000000", 212052, 11),
    (10, 680, 931, "327371/100000000", 198920, 11),
    (0, 0, 680, "540459/100000000", 119752, 12),
]


def certify_m27_gap(table):
    LB = F(117200, 1)
    Ds = M27_GAP_BANDS[0][4]
    spec = dict(
        b.ROWS[0],
        D_star=Ds,
        m_1=117190,
        r_hi=LB / (Ds - 1),
        C=42,
        bands=[v[:5] for v in M27_GAP_BANDS],
    )
    initials = b.contraction, b.G_GOOD, b.LN_4E6_HI
    budget = {r: bits for _, _, r, _, _, bits in M27_GAP_BANDS}

    def contraction(A, mc, hi, Delta, q, eta):
        bits = budget[hi]
        b.G_GOOD = 1 - F(1, 2**bits)
        b.LN_4E6_HI = b.ln_hi(2 ** (bits + 2))
        return initials[0](A, mc, hi, Delta, q, eta)

    b.contraction = contraction
    try:
        ok, result = b.check_row(spec, table, True, explicit_top=True)
    finally:
        b.contraction, b.G_GOOD, b.LN_4E6_HI = initials

    assert ok and result["L"] == LB
    D = 2 * LB + 8
    J = (int(D) + 1) // 2
    final, margin = b.lemma145(spec["A"], J)
    assert D == F(234408, 1) and J == 117204 and final
    assert result["bands"][0]["base_range"] == [579886, 579931]
    lb = b.ln_bounds(F(15, 2) * 234408)
    l2 = b.ln_bounds(D)
    A = spec["A"]
    return dict(
        id="M27_gap",
        structure="§249-style paid base interval in top band (H <= 27)",
        A=str(A),
        L_B=str(LB),
        D_F_eff=str(D),
        D_F=234408,
        J_min=J,
        m_1=spec["m_1"],
        log2_D_F_eff=[b.dec(l2[0] / b.LN2[1], 6), b.dec(l2[1] / b.LN2[0], 6, True)],
        log2_B_F_at_D_F=[b.dec(A * lb[0] / b.LN2[1], 5), b.dec(A * lb[1] / b.LN2[0], 5, True)],
        exception_bits=list(budget.values()),
        final_lemma_14_5_margin=b.sci(margin),
        bands=result["bands"],
    )


def main():
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else TABLES_H28
    T, sha, spread = b.load_tables(path)
    assert sha == EXPECTED_SHA, (sha, EXPECTED_SHA)
    assert 27 in T and 28 in T

    # Verify all four existing regression rows from §194 remain valid
    reg = [b.certificate(spec, T) for spec in b.ROWS]
    assert all(r["all_ok"] for r in reg)

    m27 = b.certificate(M27_SPEC, T)
    assert m27["all_ok"] and m27["DF_b"] == 238790

    m27_gap = certify_m27_gap(T)
    assert m27_gap["D_F"] == 234408

    out = dict(
        claim="Exact H <= 27 B3 ladders at A_b = 173/100 from the completed H <= 28 tables",
        tables=dict(
            file=path.name,
            sha256=sha,
            heights=sorted(T),
            rule="each value = max(orbit25.c, orbaud.c); all four classes",
            spread_between_programs=spread,
        ),
        regression_DF_b={r["id"]: r["DF_b"] for r in reg},
        M27=m27,
        M27_gap=m27_gap,
    )
    print(json.dumps(out, indent=2))


if __name__ == "__main__":
    main()
