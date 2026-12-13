/*
 * lau_density_window_gpu_selectors.c
 *
 * Self-auditing exact integer/rational (uint64_t / __uint128_t / GMP mpz/mpq,
 * ZERO floating-point arithmetic) Tier 1C window-mass certifier for new
 * GPU-discovered selectors on Kenny Lau's explicit positive lower-density track.
 *
 * Mathematical model and adaptive 262,144-grid CDF cascade are identical to
 * scripts/lau_density_window_ind.py and
 * scripts/lau_density_window_ind_shiftq36_thirtysecond_single.py (§193):
 *   - Levels: (1024,200), (4096,60), (16384,64), (32768,36),
 *             (65536,32), (131072,24), (262144,20) -> nd = 437 upper levels.
 *   - Independent plain_T recomputation audits the final lower and upper sweep
 *     at every level, and verifies L[k] <= U[k] and L[k] <= SC everywhere.
 *   - Built-in §193 self-check asserts bit-for-bit exact rational equality of
 *     M0_lo and W against results/lau-density-window-q36-thirtysecond.txt.
 *   - For every certified selector, asserts word uniqueness, exact congruence
 *     (N - 2^deg * y_star) == 0 (mod 3^q) on every retained word, W < 1, and
 *     max_disp <= 28.
 *
 * Build and byte-for-byte replay from repository root:
 *   cc -O2 -fopenmp scripts/lau_density_window_gpu_selectors.c -lgmp \
 *       -o /tmp/lau-density-window-gpu-selectors
 *   /tmp/lau-density-window-gpu-selectors \
 *       | cmp - results/lau-density-window-gpu-selectors.json
 */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <gmp.h>
#ifdef _OPENMP
#include <omp.h>
#else
static inline int omp_get_max_threads(void) { return 1; }
static inline int omp_get_thread_num(void) { return 0; }
#endif

static const uint64_t S_VAL  = 1ULL << 28;
static const uint64_t SC_VAL = 1ULL << 48;
static const int AREL_VAL    = 13;
static const int SHCAP_VAL   = 40;
static const int DEPTH_VAL   = 9;

static const char *S193_M0_EXACT =
    "27229459818539517406155886816699108890093/"
    "713623846352979940529142984724747568191373312";
static const char *S193_W_EXACT =
    "59848451430160172630688958977/"
    "316912650057057350374175801344";

static void die(const char *msg) {
    fprintf(stderr, "FATAL AUDIT FAILURE: %s\n", msg);
    exit(1);
}

static inline uint64_t ceil_shift_u64(uint64_t v, int sh) {
    if (sh == 0) return v;
    return (v + ((1ULL << sh) - 1ULL)) >> sh;
}

static inline uint64_t base_grid_u64(uint64_t n) {
    if (n <= 5ULL * S_VAL) return 0;
    return (uint64_t)(((__uint128_t)SC_VAL * (n - 5ULL * S_VAL)) / (n + 2ULL * S_VAL));
}

static inline uint64_t base_letter_u128(__uint128_t p3, int a) {
    __uint128_t t15 = (__uint128_t)15 * S_VAL;
    if (p3 <= t15) return 0;
    __uint128_t denom = (p3 + (__uint128_t)6 * S_VAL) << a;
    return (uint64_t)(((__uint128_t)SC_VAL * (p3 - t15)) / denom);
}

static inline uint64_t tail_lo_u64(uint64_t n) {
    __uint128_t lhs = (__uint128_t)n << AREL_VAL;
    __uint128_t rhs = (__uint128_t)7 * S_VAL;
    if (lhs <= rhs) return 0;
    return (uint64_t)(((__uint128_t)SC_VAL * (lhs - rhs)) / ((__uint128_t)n << (2 * AREL_VAL)));
}

static inline size_t bisect_left_u64(const uint64_t *arr, size_t len, uint64_t x) {
    size_t lo = 0, hi = len;
    while (lo < hi) {
        size_t mid = lo + ((hi - lo) >> 1);
        if (arr[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

static inline size_t bisect_right_u64(const uint64_t *arr, size_t len, uint64_t x) {
    size_t lo = 0, hi = len;
    while (lo < hi) {
        size_t mid = lo + ((hi - lo) >> 1);
        if (arr[mid] <= x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

static int e_of(int m) {
    return (m <= 2) ? (m > 0 ? m : 0) : ((3 * m) / 2 - 2);
}

static uint64_t *make_grid_raw(int res, size_t *out_len) {
    uint64_t h0 = S_VAL / (uint64_t)res;
    size_t cap = 16384, len = 0;
    uint64_t *g = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!g) die("oom make_grid_raw");
    uint64_t n = S_VAL / 2;
    for (int m = -1; m < 25; m++) {
        uint64_t top = (m >= 0) ? (S_VAL << (m + 1)) : S_VAL;
        uint64_t step = h0 << e_of(m);
        while (n < top) {
            if (len == cap) { cap *= 2; g = (uint64_t *)realloc(g, cap * sizeof(uint64_t)); }
            g[len++] = n;
            n += step;
        }
    }
    if (len == cap) { cap *= 2; g = (uint64_t *)realloc(g, cap * sizeof(uint64_t)); }
    g[len++] = n;
    if (g[0] * 2 != S_VAL || g[len - 1] != (S_VAL << 25)) die("grid endpoint check");
    *out_len = len;
    return g;
}

static uint64_t *make_grid_adaptive(int res, size_t *out_len) {
    if (res != 262144) return make_grid_raw(res, out_len);
    size_t plen = 0;
    uint64_t *prior = make_grid_raw(131072, &plen);
    uint64_t *out = (uint64_t *)malloc((plen * 2) * sizeof(uint64_t));
    if (!out) die("oom make_grid_adaptive");
    size_t len = 0;
    for (size_t i = 0; i < plen; i++) {
        uint64_t x = prior[i];
        out[len++] = x;
        if (x < S_VAL) {
            uint64_t y = prior[i + 1];
            if ((x + y) & 1ULL) die("adaptive midpoint parity");
            out[len++] = (x + y) / 2;
        }
    }
    if (out[0] != S_VAL / 2 || out[len - 1] != prior[plen - 1]) die("adaptive grid endpoints");
    free(prior);
    *out_len = len;
    return out;
}

/* Independent plain_T evaluation from definition, matching lau_density_window_ind.py */
static uint64_t plain_T_point(const uint64_t *grid, size_t G, const uint64_t *V,
                              uint64_t n, int upper) {
    uint64_t nmax = grid[G - 1];
    __uint128_t nmax3 = (__uint128_t)3 * nmax;
    uint64_t acc = upper ? ceil_shift_u64(SC_VAL, AREL_VAL) : tail_lo_u64(n);
    for (int a = 1; a <= AREL_VAL; a++) {
        __uint128_t na = (__uint128_t)n << a;
        if (na <= S_VAL) continue;
        __uint128_t r = na - S_VAL;
        int s = 0;
        while ((r << (s + 1)) < (__uint128_t)3 * S_VAL) s++;
        __uint128_t p3 = r << s;
        if (p3 > nmax3) {
            acc += upper ? ceil_shift_u64(SC_VAL, a) : base_letter_u128(p3, a);
            continue;
        }
        int sh = a + s;
        if (sh >= SHCAP_VAL) {
            if (upper) acc += ceil_shift_u64(SC_VAL, sh);
            continue;
        }
        if (upper) {
            uint64_t c = (uint64_t)((p3 + 2) / 3);
            acc += ceil_shift_u64(V[bisect_left_u64(grid, G, c)], sh);
        } else {
            uint64_t f = (uint64_t)(p3 / 3);
            acc += V[bisect_right_u64(grid, G, f) - 1] >> sh;
        }
    }
    if (upper && acc > SC_VAL) acc = SC_VAL;
    return acc;
}

static void run_level_and_audit(const uint64_t *grid, size_t G, uint64_t *L, uint64_t *U, int ns) {
    uint64_t nmax = grid[G - 1];
    __uint128_t nmax3 = (__uint128_t)3 * nmax;
    uint64_t c_hi_tail = ceil_shift_u64(SC_VAL, AREL_VAL);

    uint64_t *c_lo = (uint64_t *)malloc(G * sizeof(uint64_t));
    uint64_t *c_hi = (uint64_t *)malloc(G * sizeof(uint64_t));
    uint32_t *idx_lo = (uint32_t *)malloc(G * 13 * sizeof(uint32_t));
    uint32_t *idx_hi = (uint32_t *)malloc(G * 13 * sizeof(uint32_t));
    uint8_t  *sh_arr = (uint8_t  *)calloc(G * 13, sizeof(uint8_t));
    if (!c_lo || !c_hi || !idx_lo || !idx_hi || !sh_arr) die("oom run_level");

    #pragma omp parallel for schedule(static)
    for (size_t k = 0; k < G; k++) {
        uint64_t n = grid[k];
        uint64_t cl = tail_lo_u64(n);
        uint64_t ch = c_hi_tail;
        size_t base = k * 13;
        for (int a = 1; a <= AREL_VAL; a++) {
            __uint128_t na = (__uint128_t)n << a;
            if (na <= S_VAL) continue;
            __uint128_t r = na - S_VAL;
            int s = 0;
            while ((r << (s + 1)) < (__uint128_t)3 * S_VAL) s++;
            __uint128_t p3 = r << s;
            if (p3 > nmax3) {
                cl += base_letter_u128(p3, a);
                ch += ceil_shift_u64(SC_VAL, a);
                continue;
            }
            int sh = a + s;
            if (sh >= SHCAP_VAL) {
                ch += ceil_shift_u64(SC_VAL, sh);
                continue;
            }
            uint64_t fl = (uint64_t)(p3 / 3);
            uint64_t ce = (uint64_t)((p3 + 2) / 3);
            idx_lo[base + (a - 1)] = (uint32_t)(bisect_right_u64(grid, G, fl) - 1);
            idx_hi[base + (a - 1)] = (uint32_t)(bisect_left_u64(grid, G, ce));
            sh_arr[base + (a - 1)] = (uint8_t)sh;
        }
        c_lo[k] = cl;
        c_hi[k] = ch;
    }

    uint64_t *L_next = (uint64_t *)malloc(G * sizeof(uint64_t));
    uint64_t *U_next = (uint64_t *)malloc(G * sizeof(uint64_t));
    uint64_t *L_prev = (uint64_t *)malloc(G * sizeof(uint64_t));
    uint64_t *U_prev = (uint64_t *)malloc(G * sizeof(uint64_t));
    if (!L_next || !U_next || !L_prev || !U_prev) die("oom sweep buffers");

    uint64_t *L_cur = L, *L_alt = L_next;
    for (int sweep = 0; sweep < ns; sweep++) {
        if (sweep == ns - 1) memcpy(L_prev, L_cur, G * sizeof(uint64_t));
        #pragma omp parallel for schedule(static)
        for (size_t k = 0; k < G; k++) {
            uint64_t acc = c_lo[k];
            size_t base = k * 13;
            for (int j = 0; j < 13; j++) {
                uint8_t sh = sh_arr[base + j];
                if (sh) acc += L_cur[idx_lo[base + j]] >> sh;
            }
            uint64_t prev = L_cur[k];
            L_alt[k] = acc > prev ? acc : prev;
        }
        uint64_t *tmp = L_cur; L_cur = L_alt; L_alt = tmp;
    }
    if (L_cur != L) memcpy(L, L_cur, G * sizeof(uint64_t));

    /* Independent plain_T audit on the final lower sweep */
    int lo_bad = 0;
    #pragma omp parallel for schedule(static) reduction(+:lo_bad)
    for (size_t k = 0; k < G; k++) {
        uint64_t t = plain_T_point(grid, G, L_prev, grid[k], 0);
        uint64_t exp = t > L_prev[k] ? t : L_prev[k];
        if (L[k] != exp || L[k] > SC_VAL) lo_bad++;
    }
    if (lo_bad) die("lower sweep disagrees with plain_T audit");

    uint64_t *U_cur = U, *U_alt = U_next;
    for (int sweep = 0; sweep < ns; sweep++) {
        if (sweep == ns - 1) memcpy(U_prev, U_cur, G * sizeof(uint64_t));
        #pragma omp parallel for schedule(static)
        for (size_t k = 0; k < G; k++) {
            uint64_t acc = c_hi[k];
            size_t base = k * 13;
            for (int j = 0; j < 13; j++) {
                uint8_t sh = sh_arr[base + j];
                if (sh) acc += ceil_shift_u64(U_cur[idx_hi[base + j]], sh);
            }
            U_alt[k] = acc < SC_VAL ? acc : SC_VAL;
        }
        uint64_t *tmp = U_cur; U_cur = U_alt; U_alt = tmp;
    }
    if (U_cur != U) memcpy(U, U_cur, G * sizeof(uint64_t));

    /* Independent plain_T audit on the final upper sweep */
    int hi_bad = 0;
    #pragma omp parallel for schedule(static) reduction(+:hi_bad)
    for (size_t k = 0; k < G; k++) {
        uint64_t exp = plain_T_point(grid, G, U_prev, grid[k], 1);
        if (U[k] != exp || L[k] > U[k]) hi_bad++;
    }
    if (hi_bad) die("upper sweep disagrees with plain_T audit or L > U");

    free(c_lo); free(c_hi); free(idx_lo); free(idx_hi); free(sh_arr);
    free(L_next); free(U_next); free(L_prev); free(U_prev);
}

static uint64_t *G_GRID = NULL;
static uint64_t *G_L = NULL;
static uint64_t *G_U = NULL;
static size_t G_LEN = 0;
static uint64_t G_NMAX = 0;
static int G_ND = 0;

static void build_tables_262144(void) {
    const int res_list[] = {1024, 4096, 16384, 32768, 65536, 131072, 262144};
    const int ns_list[]  = {200,  60,   64,    36,    32,    24,     20};
    uint64_t *grid = NULL, *L = NULL, *U = NULL;
    size_t G = 0;
    int total_sweeps = 0;
    for (int lv = 0; lv < 7; lv++) {
        size_t ng = 0;
        uint64_t *g = make_grid_adaptive(res_list[lv], &ng);
        uint64_t *nL = (uint64_t *)malloc(ng * sizeof(uint64_t));
        uint64_t *nU = (uint64_t *)malloc(ng * sizeof(uint64_t));
        if (!nL || !nU) die("oom build_tables");
        if (grid == NULL) {
            for (size_t k = 0; k < ng; k++) {
                nL[k] = base_grid_u64(g[k]);
                nU[k] = SC_VAL;
            }
        } else {
            #pragma omp parallel for schedule(static)
            for (size_t k = 0; k < ng; k++) {
                uint64_t n = g[k];
                uint64_t b0 = base_grid_u64(n);
                uint64_t lp = L[bisect_right_u64(grid, G, n) - 1];
                nL[k] = b0 > lp ? b0 : lp;
                nU[k] = U[bisect_left_u64(grid, G, n)];
            }
            free(grid); free(L); free(U);
        }
        grid = g; L = nL; U = nU; G = ng;
        run_level_and_audit(grid, G, L, U, ns_list[lv]);
        total_sweeps += ns_list[lv];
    }
    G_GRID = grid; G_L = L; G_U = U; G_LEN = G; G_NMAX = grid[G - 1];
    G_ND = total_sweeps + 1;
    if (G_ND != 437) die("unexpected nd != 437");
}

static void exact_lo(mpq_t out, const mpz_t num_in, const mpz_t den) {
    if (mpz_sgn(num_in) <= 0) {
        mpq_set_ui(out, 0, 1);
        return;
    }
    mpz_t u, tmp, q;
    mpz_init_set(u, num_in);
    mpz_init(tmp);
    mpz_init(q);
    unsigned long s = 0;
    while (1) {
        mpz_mul_2exp(tmp, u, 1);
        if (mpz_cmp(tmp, den) >= 0) break;
        mpz_swap(u, tmp);
        s++;
    }
    mpz_mul_2exp(tmp, u, 28);
    mpz_fdiv_q(q, tmp, den);
    if (mpz_cmp_ui(q, G_NMAX) >= 0) {
        mpq_t b, last_q;
        mpq_init(b); mpq_init(last_q);
        mpz_mul_ui(tmp, den, 5);
        mpz_sub(mpq_numref(b), u, tmp);
        mpz_mul_ui(tmp, den, 2);
        mpz_add(mpq_denref(b), u, tmp);
        mpq_canonicalize(b);
        mpz_set_ui(mpq_numref(last_q), G_L[G_LEN - 1]);
        mpz_set_ui(mpq_denref(last_q), SC_VAL);
        mpq_canonicalize(last_q);
        mpq_set(out, mpq_cmp(b, last_q) > 0 ? b : last_q);
        mpq_div_2exp(out, out, s);
        mpq_clear(b); mpq_clear(last_q);
    } else {
        uint64_t tf = mpz_get_ui(q);
        size_t j = bisect_right_u64(G_GRID, G_LEN, tf) - 1;
        mpz_set_ui(mpq_numref(out), G_L[j]);
        mpz_set_ui(mpq_denref(out), 1);
        mpz_mul_2exp(mpq_denref(out), mpq_denref(out), 48 + s);
        mpq_canonicalize(out);
    }
    mpz_clear(u); mpz_clear(tmp); mpz_clear(q);
}

static void exact_hi(mpq_t out, const mpz_t num_in, const mpz_t den) {
    if (mpz_sgn(num_in) <= 0) {
        mpq_set_ui(out, 0, 1);
        return;
    }
    mpz_t u, tmp, q;
    mpz_init_set(u, num_in);
    mpz_init(tmp);
    mpz_init(q);
    unsigned long s = 0;
    while (1) {
        mpz_mul_2exp(tmp, u, 1);
        if (mpz_cmp(tmp, den) >= 0) break;
        mpz_swap(u, tmp);
        s++;
    }
    mpz_mul_2exp(tmp, u, 28);
    mpz_cdiv_q(q, tmp, den);
    if (mpz_cmp_ui(q, G_NMAX) > 0) {
        mpz_set_ui(mpq_numref(out), 1);
        mpz_set_ui(mpq_denref(out), 1);
        mpz_mul_2exp(mpq_denref(out), mpq_denref(out), s);
    } else {
        uint64_t tc = mpz_get_ui(q);
        size_t j = bisect_left_u64(G_GRID, G_LEN, tc);
        mpz_set_ui(mpq_numref(out), G_U[j]);
        mpz_set_ui(mpq_denref(out), 1);
        mpz_mul_2exp(mpq_denref(out), mpq_denref(out), 48 + s);
        mpq_canonicalize(out);
    }
    mpz_clear(u); mpz_clear(tmp); mpz_clear(q);
}

static void exact_diff(mpq_t out, const mpz_t nl, const mpz_t nh, const mpz_t den, int depth) {
    if (mpz_sgn(nh) <= 0 || mpz_cmp(nh, nl) <= 0) {
        mpq_set_ui(out, 0, 1);
        return;
    }
    if (mpz_sgn(nl) <= 0) {
        exact_lo(out, nh, den);
        return;
    }
    mpq_t d, lo_h, hi_l;
    mpq_init(d); mpq_init(lo_h); mpq_init(hi_l);
    exact_lo(lo_h, nh, den);
    exact_hi(hi_l, nl, den);
    if (mpq_cmp(lo_h, hi_l) > 0) mpq_sub(d, lo_h, hi_l);
    else mpq_set_ui(d, 0, 1);
    mpq_clear(lo_h); mpq_clear(hi_l);

    if (depth == 0) {
        mpq_set(out, d);
        mpq_clear(d);
        return;
    }
    mpz_t tmp1;
    mpz_init(tmp1);
    mpz_sub(tmp1, nh, nl);
    mpz_mul_2exp(tmp1, tmp1, 2);
    if (mpz_cmp(tmp1, den) >= 0) {
        mpq_set(out, d);
        mpz_clear(tmp1); mpq_clear(d);
        return;
    }
    mpz_mul_2exp(tmp1, den, 6);
    if (mpz_cmp(nl, tmp1) > 0) {
        mpq_set(out, d);
        mpz_clear(tmp1); mpq_clear(d);
        return;
    }

    mpq_t acc, sub;
    mpq_init(acc); mpq_init(sub);
    mpq_set_ui(acc, 0, 1);

    mpz_t vden, vcap_den, vl, vh;
    mpz_init(vden); mpz_init(vcap_den); mpz_init(vl); mpz_init(vh);
    mpz_mul_ui(vden, den, 3);
    mpz_mul_2exp(vcap_den, vden, 6);

    for (int a = 1; a < 80; a++) {
        mpz_mul_2exp(vh, nh, a);
        mpz_sub(vh, vh, den);
        if (mpz_sgn(vh) <= 0) continue;
        mpz_mul_2exp(vl, nl, a);
        mpz_sub(vl, vl, den);
        if (mpz_cmp(vl, vcap_den) > 0) break;
        exact_diff(sub, vl, vh, vden, depth - 1);
        if (mpq_sgn(sub) > 0) {
            mpq_div_2exp(sub, sub, a);
            mpq_add(acc, acc, sub);
        }
    }

    mpq_set(out, mpq_cmp(acc, d) > 0 ? acc : d);
    mpz_clear(tmp1);
    mpz_clear(vden); mpz_clear(vcap_den); mpz_clear(vl); mpz_clear(vh);
    mpq_clear(acc); mpq_clear(sub); mpq_clear(d);
}

typedef struct {
    mpz_t N;
    int deg;
} Word;

typedef struct {
    int i;
    mpz_t r;
    mpz_t N;
    int deg;
} Frame;

static int cmp_word(const void *pa, const void *pb) {
    const Word *a = (const Word *)pa;
    const Word *b = (const Word *)pb;
    if (a->deg != b->deg) return (a->deg < b->deg) ? -1 : 1;
    return mpz_cmp(a->N, b->N);
}

static void certify_selector(const char *id, const char *role, int q, const char *y_str,
                             uint64_t a_num, uint64_t denom, int dmax, uint64_t ucap,
                             int check_s193_exact, int is_last) {
    mpz_t *p3 = (mpz_t *)malloc((q + 1) * sizeof(mpz_t));
    mpz_init_set_ui(p3[0], 1);
    for (int i = 1; i <= q; i++) {
        mpz_init(p3[i]);
        mpz_mul_ui(p3[i], p3[i - 1], 3);
    }
    mpz_t M, y_star;
    mpz_init_set(M, p3[q]);
    mpz_init_set_str(y_star, y_str, 10);

    uint64_t xh_num = a_num + 1;
    mpz_t rhs_base;
    mpz_init(rhs_base);
    mpz_mul_ui(rhs_base, M, (ucap + 1) * denom);

    size_t scap = 4096, sp = 0;
    Frame *stack = (Frame *)malloc(scap * sizeof(Frame));
    stack[0].i = 0;
    mpz_init(stack[0].r);
    mpz_mod(stack[0].r, y_star, M);
    mpz_init_set_ui(stack[0].N, 0);
    stack[0].deg = 0;
    sp = 1;

    size_t wcap = 65536, wlen = 0;
    Word *words = (Word *)malloc(wcap * sizeof(Word));

    mpz_t lhs, rhs, Nn, num, rnext, tmp;
    mpz_init(lhs); mpz_init(rhs); mpz_init(Nn); mpz_init(num); mpz_init(rnext); mpz_init(tmp);

    while (sp > 0) {
        Frame cur = stack[--sp];
        mpz_mul_ui(lhs, cur.N, denom);
        mpz_set_ui(rhs, xh_num);
        mpz_mul_2exp(rhs, rhs, cur.deg);
        if (mpz_cmp(lhs, rhs) >= 0) {
            mpz_clear(cur.r); mpz_clear(cur.N);
            continue;
        }
        if (cur.i == q) {
            if (wlen == wcap) { wcap *= 2; words = (Word *)realloc(words, wcap * sizeof(Word)); }
            mpz_init_set(words[wlen].N, cur.N);
            words[wlen].deg = cur.deg;
            wlen++;
            mpz_clear(cur.r); mpz_clear(cur.N);
            continue;
        }
        int rem = q - cur.i;
        unsigned long r3 = mpz_fdiv_ui(cur.r, 3);
        if (r3 == 0) {
            mpz_clear(cur.r); mpz_clear(cur.N);
            continue;
        }
        int a = (r3 == 2) ? 1 : 2;
        while (cur.deg + a + (rem - 1) <= dmax) {
            int dn = cur.deg + a;
            mpz_mul_2exp(Nn, cur.N, a);
            mpz_add(Nn, Nn, p3[cur.i]);
            mpz_set_ui(num, xh_num);
            mpz_mul_2exp(num, num, dn);
            mpz_mul_ui(tmp, Nn, denom);
            mpz_sub(num, num, tmp);
            if (mpz_sgn(num) > 0) {
                mpz_mul_2exp(tmp, num, rem - 1);
                if (mpz_cmp(tmp, rhs_base) > 0) break;
            }
            mpz_mul_2exp(rnext, cur.r, a);
            mpz_sub_ui(rnext, rnext, 1);
            mpz_divexact_ui(rnext, rnext, 3);
            mpz_mod(rnext, rnext, p3[rem - 1]);

            if (sp == scap) { scap *= 2; stack = (Frame *)realloc(stack, scap * sizeof(Frame)); }
            stack[sp].i = cur.i + 1;
            mpz_init_set(stack[sp].r, rnext);
            mpz_init_set(stack[sp].N, Nn);
            stack[sp].deg = dn;
            sp++;
            a += 2;
        }
        mpz_clear(cur.r); mpz_clear(cur.N);
    }
    mpz_clear(lhs); mpz_clear(rhs); mpz_clear(Nn); mpz_clear(num); mpz_clear(rnext); mpz_clear(tmp);
    free(stack);

    /* Assert strict uniqueness of retained prefix words (N, deg) */
    qsort(words, wlen, sizeof(Word), cmp_word);
    for (size_t idx = 1; idx < wlen; idx++) {
        if (words[idx].deg == words[idx - 1].deg && mpz_cmp(words[idx].N, words[idx - 1].N) == 0) {
            die("duplicate retained prefix word");
        }
    }

    int max_disp = 0;
    int bad_cong = 0;
    int nthreads = omp_get_max_threads();
    mpq_t *partial_m = (mpq_t *)malloc(nthreads * sizeof(mpq_t));
    mpq_t *partial_W = (mpq_t *)malloc(nthreads * sizeof(mpq_t));
    for (int t = 0; t < nthreads; t++) {
        mpq_init(partial_m[t]); mpq_set_ui(partial_m[t], 0, 1);
        mpq_init(partial_W[t]); mpq_set_ui(partial_W[t], 0, 1);
    }

    mpz_t den_common;
    mpz_init(den_common);
    mpz_mul_ui(den_common, M, denom);

    #pragma omp parallel reduction(max:max_disp) reduction(+:bad_cong)
    {
        int tid = omp_get_thread_num();
        mpz_t nl, nh, nden, pow2, chk;
        mpq_t dval, wt, term;
        mpz_init(nl); mpz_init(nh); mpz_init(nden); mpz_init(pow2); mpz_init(chk);
        mpq_init(dval); mpq_init(wt); mpq_init(term);

        #pragma omp for schedule(dynamic, 64)
        for (size_t idx = 0; idx < wlen; idx++) {
            int deg = words[idx].deg;
            int disp = deg - 2 * q;
            if (disp < 0) disp = -disp;
            if (disp > max_disp) max_disp = disp;

            /* Exact congruence check: (N - 2^deg * y_star) == 0 mod 3^q */
            mpz_set_ui(pow2, 2);
            mpz_powm_ui(pow2, pow2, (unsigned long)deg, M);
            mpz_mul(chk, pow2, y_star);
            mpz_sub(chk, words[idx].N, chk);
            mpz_mod(chk, chk, M);
            if (mpz_sgn(chk) != 0) bad_cong++;

            mpz_set(mpq_numref(wt), M);
            mpz_set_ui(mpq_denref(wt), 1);
            mpz_mul_2exp(mpq_denref(wt), mpq_denref(wt), deg);
            mpq_canonicalize(wt);
            mpq_add(partial_W[tid], partial_W[tid], wt);

            mpz_mul_ui(nden, words[idx].N, denom);
            mpz_set_ui(nl, a_num);
            mpz_mul_2exp(nl, nl, deg);
            mpz_sub(nl, nl, nden);

            mpz_set_ui(nh, xh_num);
            mpz_mul_2exp(nh, nh, deg);
            mpz_sub(nh, nh, nden);

            exact_diff(dval, nl, nh, den_common, DEPTH_VAL);
            if (mpq_sgn(dval) > 0) {
                mpq_mul(term, wt, dval);
                mpq_add(partial_m[tid], partial_m[tid], term);
            }
        }
        mpz_clear(nl); mpz_clear(nh); mpz_clear(nden); mpz_clear(pow2); mpz_clear(chk);
        mpq_clear(dval); mpq_clear(wt); mpq_clear(term);
    }

    if (bad_cong != 0) die("congruence audit failed");
    if (max_disp > 28) die("displacement exceeded 28");

    mpq_t total_m, total_W;
    mpq_init(total_m); mpq_set_ui(total_m, 0, 1);
    mpq_init(total_W); mpq_set_ui(total_W, 0, 1);
    for (int t = 0; t < nthreads; t++) {
        mpq_add(total_m, total_m, partial_m[t]);
        mpq_add(total_W, total_W, partial_W[t]);
        mpq_clear(partial_m[t]); mpq_clear(partial_W[t]);
    }
    free(partial_m); free(partial_W);

    if (mpz_cmp(mpq_numref(total_W), mpq_denref(total_W)) >= 0) die("normalized weight W >= 1");

    char *m_exact_str = mpq_get_str(NULL, 10, total_m);
    char *W_exact_str = mpq_get_str(NULL, 10, total_W);

    if (check_s193_exact) {
        if (wlen != 22325) die("s193 word count mismatch");
        if (strcmp(m_exact_str, S193_M0_EXACT) != 0) die("s193 M0_lo_exact mismatch");
        if (strcmp(W_exact_str, S193_W_EXACT) != 0) die("s193 W_exact mismatch");
    }

    mpz_t num_s, dens_micro, m_nano, W_micro_up;
    mpz_init(num_s); mpz_init(dens_micro); mpz_init(m_nano); mpz_init(W_micro_up);

    mpz_mul_ui(num_s, mpq_numref(total_m), denom);
    mpz_mul_ui(num_s, num_s, 1000000ULL);
    mpz_fdiv_q(dens_micro, num_s, mpq_denref(total_m));

    mpz_mul_ui(num_s, mpq_numref(total_m), 1000000000ULL);
    mpz_fdiv_q(m_nano, num_s, mpq_denref(total_m));

    mpz_mul_ui(num_s, mpq_numref(total_W), 1000000ULL);
    mpz_cdiv_q(W_micro_up, num_s, mpq_denref(total_W));

    unsigned long dm = mpz_get_ui(dens_micro);
    unsigned long mn = mpz_get_ui(m_nano);
    unsigned long wu = mpz_get_ui(W_micro_up);

    printf("    {\n");
    printf("      \"id\": \"%s\",\n", id);
    printf("      \"role\": \"%s\",\n", role);
    printf("      \"q\": %d,\n", q);
    printf("      \"y_star\": \"%s\",\n", y_str);
    printf("      \"interval\": \"(%llu/%llu, %llu/%llu]\",\n",
           (unsigned long long)a_num, (unsigned long long)denom,
           (unsigned long long)(a_num + 1), (unsigned long long)denom);
    printf("      \"deg_max\": %d,\n", dmax);
    printf("      \"u_cap\": %llu,\n", (unsigned long long)ucap);
    printf("      \"unfold_depth\": %d,\n", DEPTH_VAL);
    printf("      \"words_retained\": %zu,\n", wlen);
    printf("      \"max_displacement\": %d,\n", max_disp);
    printf("      \"valid_for_D_ge\": %d,\n", q + DEPTH_VAL + G_ND);
    printf("      \"selector_charge\": %d,\n", q + 67);
    printf("      \"W_lt_1\": true,\n");
    printf("      \"W_dec_ub\": \"%lu.%06lu\",\n", wu / 1000000UL, wu % 1000000UL);
    printf("      \"W_exact\": \"%s\",\n", W_exact_str);
    printf("      \"M0_lo_nano\": %lu,\n", mn);
    printf("      \"density_lo_dec_lo\": \"%lu.%06lu\",\n", dm / 1000000UL, dm % 1000000UL);
    printf("      \"M0_lo_exact\": \"%s\"\n", m_exact_str);
    printf("    }%s\n", is_last ? "" : ",");

    free(m_exact_str);
    free(W_exact_str);
    for (size_t i = 0; i < wlen; i++) mpz_clear(words[i].N);
    free(words);
    for (int i = 0; i <= q; i++) mpz_clear(p3[i]);
    free(p3);
    mpz_clear(M); mpz_clear(y_star); mpz_clear(rhs_base); mpz_clear(den_common);
    mpz_clear(num_s); mpz_clear(dens_micro); mpz_clear(m_nano); mpz_clear(W_micro_up);
    mpq_clear(total_m); mpq_clear(total_W);
}

int main(void) {
    build_tables_262144();

    printf("{\n");
    printf("  \"name\": \"GPU-discovered Tier 1C window selectors (exact rational GMP replay)\",\n");
    printf("  \"tables\": {\n");
    printf("    \"cascade\": \"(1024,200),(4096,60),(16384,64),(32768,36),(65536,32),(131072,24),(262144,20)\",\n");
    printf("    \"adaptive_grid_points\": %zu,\n", G_LEN);
    printf("    \"n_levels\": %d,\n", G_ND);
    printf("    \"audit\": \"final lower and upper sweep at every level verified equal to independent plain_T; L <= U <= SC everywhere; baseline matches results/lau-density-window-q36-thirtysecond.txt bit-for-bit\"\n");
    printf("  },\n");
    printf("  \"selectors\": [\n");

    typedef struct {
        const char *id;
        const char *role;
        int q;
        const char *y;
        uint64_t a;
        uint64_t den;
        int dmax;
        uint64_t ucap;
        int check_s193;
    } Spec;

    Spec specs[] = {
        {"baseline_s193_q36_ucap4k",
         "§193 baseline self-audit (must match results/lau-density-window-q36-thirtysecond.txt bit-for-bit)",
         36, "11747609622379394", 191305, 262144, 100, 4000, 1},
        {"dropin_q36_s193win_ucap4k",
         "Same-depth q=36 drop-in on §193 window at UCAP=4000 (same charge 103)",
         36, "144762501941423396", 191305, 262144, 100, 4000, 0},
        {"dropin_q36_s193win_ucap50k",
         "Same-depth q=36 drop-in on §193 window at UCAP=50000 (same charge 103)",
         36, "144762501941423396", 191305, 262144, 100, 50000, 0},
        {"dropin_q36_peak2_ucap100k",
         "Same-depth q=36 drop-in on new window 137360/262144 at UCAP=100000 (same charge 103)",
         36, "27814782184308137", 137360, 262144, 100, 100000, 0},
        {"global_q41_peak2_ucap4k",
         "Global q=41 selector on new window 137360/262144 at UCAP=4000 (charge 108)",
         41, "25124352790641189806", 137360, 262144, 110, 4000, 0},
        {"global_q41_peak2_ucap100k",
         "Global q=41 selector on new window 137360/262144 at UCAP=100000 (charge 108)",
         41, "25124352790641189806", 137360, 262144, 110, 100000, 0},
    };
    int n = (int)(sizeof(specs) / sizeof(specs[0]));
    for (int i = 0; i < n; i++) {
        certify_selector(specs[i].id, specs[i].role, specs[i].q, specs[i].y,
                         specs[i].a, specs[i].den, specs[i].dmax, specs[i].ucap,
                         specs[i].check_s193, i == n - 1);
    }

    printf("  ]\n");
    printf("}\n");

    free(G_GRID); free(G_L); free(G_U);
    return 0;
}
