# Exhaustive Collatz verification on CUDA

The verifier checks every positive start below $2^N$ by strict descent or merger with a smaller positive start. The default bound is $2^{50}$. It builds its sieves from scratch on each invocation. The implementation adapts Vigleik Angeltveit's recursive binary sieve, adding ternary predecessor tables, batched affine lifts and exact 16-step jumps. [Correctness argument](../../research/exhaustive-verifier.md) · [Angeltveit’s algorithm](https://arxiv.org/html/2602.10466v1) · [Upstream revision](https://github.com/vigleik0/collatz/tree/414cf394bedfd7739afd2430988b77bb0687fff5)

## Measured on the GTX 1080 Ti

| Full positive range | Implementation | Wall time |
| --- | --- | ---: |
| Below $2^{50}$ | Angeltveit CUDA, eight workers on one GPU | 236.44 s |
| Below $2^{50}$ | This verifier, one process on the same GPU | 44.87 s median |

The three optimized runs took 44.63, 44.87 and 44.88 seconds, measured from process start to exit with `/usr/bin/time -f %e ./collatz-verify`. The median gives a **5.27× speedup** over the fresh upstream control and about **25.1 trillion starts covered per second**. Each run sent 393,369,434,107 starts to the final calculation and returned checksum `622DA198`. The other starts were covered by the sieve. [Machine-readable timings and audit](../../results/cuda-gtx1080ti.json)

Experimental builds for selected classes at 60 and 72 bits have also been compared with the upstream verifier. [Higher-bound measurements and source changes](scaling/README.md)

## Build and run

From the repository root on a Linux NVIDIA host with CUDA and the GMP C++ development headers and libraries, build for the GPU's compute capability. The GTX 1080 Ti uses `sm_61`, and CUDA 12.9 supports that target. On homelab, `nvcc` is in `/usr/local/cuda/bin`. The CUDA source and its CPU replay are distributed under GPLv3. [License](COPYING)

```sh
nvcc -std=c++17 -O3 -arch=sm_61 verification/cuda/verify.cu -lgmpxx -lgmp -o collatz-verify
./collatz-verify
./collatz-verify --audit
```

The full run prints the bound, the number of surviving starts handed to the final trajectory calculation, the XOR of their terminal shifted endpoints (low 32 bits), the number of high starts replayed with GMP, and elapsed seconds. A GMP replay contributes the low 32 bits of the original start to the checksum. The program stops with an error if its queue of 4,096 high starts fills beyond capacity. Treat the count and checksum together as replay diagnostics. The audit reconstructs all predecessor scores by a reverse recurrence and compares four entire residue classes with direct scalar CPU iteration. It also exercises the GPU-to-GMP handoff at a known high endpoint.

Use `-DVERIFY_BITS=49`, for example, to build for another bound. This implementation specializes in $40\le N\le54$. Larger bounds change the resource requirements. For selected work from Angeltveit's case files, run `./collatz-verify --cases /path/to/cases_tiny`. The input supplies six integers per row as in upstream, with prefix depth at most $D=N-22$. The output identifies a case-file run as selected work. With the supplied 55-case partition, its total reproduces the full-root count and checksum.

## Reproduce the upstream timing

Both implementations run on one GPU. The upstream driver follows the author's recommendation to share it between eight processes. It times all 55 cases, checks the upstream checksum, and replays any large starts it reports. Compilation is outside both timings. Runtime initialization and sieve construction are inside both.

```sh
git clone https://github.com/vigleik0/collatz.git /tmp/angeltveit-collatz
git -C /tmp/angeltveit-collatz checkout --detach 414cf394bedfd7739afd2430988b77bb0687fff5
sed 's/const u32 MAXBITS = 45;/const u32 MAXBITS = 50;/' /tmp/angeltveit-collatz/collatz_cudav7.cu > /tmp/angeltveit-50.cu
nvcc -std=c++17 -O3 -arch=sm_61 -maxrregcount=34 /tmp/angeltveit-50.cu -o /tmp/angeltveit-50
python3 scripts/benchmark_cuda_reference.py /tmp/angeltveit-50 /tmp/angeltveit-collatz/cases_tiny
```

The upstream code records a rolling hash during each trajectory and reports starts crossing a peak threshold. The optimized code produces a convergence checksum and only replays high endpoints needed for its arithmetic. The comparison measures exhaustive convergence from 1 on the stated hardware. [Measured runs and replay values](../../results/cuda-gtx1080ti.json)
