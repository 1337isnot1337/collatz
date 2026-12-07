# Descent or a merger with a smaller start

Let $T$ be the shortcut map, with odd step $(3n+1)/2$. Suppose a positive $n>1$ satisfies $T^j(n)=T^i(w)$ for a positive $w<n$ and $i,j\ge0$. If all smaller starts reach 1, the deterministic orbit from $w$ reaches the cycle $1,2$, and the common tail reaches 1. This argument works even if the common value is larger than $n$, or $w$ has already visited 1 before the meeting. It gives a second way to discharge an induction case. It is equivalent to Collatz to ask for some such merger for every $n>1$, since an ordinary strict descent is the special case $i=0$. [Hercher, Lemma 9](https://arxiv.org/pdf/2201.00406) · [Angeltveit, §2](https://arxiv.org/abs/2602.10466v1)

## Applying three existing tests to the 226 survivors

For $r$ in the existing certificate write $n=r+4096q$ with $q\ge0$. At each shortcut time $0\le j\le12$ write $T^j(n)=v_j+s_jq$. Initially $(v_0,s_0)=(r,4096)$. The shortcut map sends the pair to $(v_j/2,s_j/2)$ on an even step and $((3v_j+1)/2,3s_j/2)$ on an odd step. The stride is even through all input positions $j<12$, so those parities hold for the whole class. Each test below uses a single witness formula valid on a whole binary class or one of its nine ternary lifts. [Depth-12 certificate](../results/descent-depth-12.json) · [Terras, Theorems 1.1–1.2](https://matwbn.icm.edu.pl/ksiazki/aa/aa30/aa3034.pdf)

1. **An odd run followed by two halvings.** Let $x=T^j(n)=2^a u-1$ be odd, with $a\ge1$, $u$ odd. If $3^a u-1$ is divisible by 4, the next $a$ odd steps and two even steps send $x$ to $(3^a u-1)/4$. Starting at $w=(x-1)/2=2^{a-1}u-1$, take $a-1$ odd steps to $3^{a-1}u-1$, one even step and one odd step. This gives the same value because $3^{a-1}u\equiv3\pmod4$. Use this witness if $w<n$. The script checks the strict inequality at $q=0$ and compares slopes, and requires $j+a+2\le12$. For example $T^8(63)=T^7(31)=182$. The first block from 63 ends at $91>63$. [Hercher’s Lemma 9](https://cs.uwaterloo.ca/journals/JIS/VOL26/Hercher/hercher5.pdf) · [Angeltveit’s Lemma 2.9](https://arxiv.org/abs/2602.10466v1)
2. **A smaller odd predecessor of a later value.** For $y=T^j(n)\equiv2\pmod3$, its positive odd predecessor is $(2y-1)/3$. If $(2y-1)/3<n$, this is a merger. For $1\le j\le12$, the script requires $v_j\equiv2\pmod3$, $3\mid s_j$, $2v_j-1<3r$ and $2s_j\le3\cdot4096$. These are precisely the congruence and two affine comparisons needed to license the witness on the whole class. For instance $T^{11}(155)=T(111)=167$. [Angeltveit’s Lemmas 2.7–2.8](https://arxiv.org/abs/2602.10466v1)
3. **A smaller predecessor of the original start.** If $n\equiv2\pmod3$ use $(2n-1)/3$. If $n\equiv4\pmod9$, the smaller start $(8n-5)/9$ reaches $n$ in three shortcut steps. Thus the four classes $2,4,5,8\bmod9$ are excluded for a least counterexample. Each binary residue has all nine lifts modulo $9\cdot4096$ by the Chinese remainder theorem. This rule acts on the initial start independently of the two prefix tests. [Angeltveit’s Lemma 2.6](https://arxiv.org/abs/2602.10466v1)

| Test on a depth-12 survivor | Whole binary classes with a witness |
| --- | ---: |
| Odd run and two halvings at the initial start | 44 |
| Odd run and two halvings at any eligible prefix position, including the initial start | 72 |
| Smaller odd predecessor of a later value | 34 |
| Both of the preceding two tests | 24 |
| Either prefix test | **82** |
| No witness from those two prefix tests | **144** |

Of the original $226\cdot9=2034$ mixed classes, the two prefix tests cover $82\cdot9=738$. The initial preimage rule covers a further $144\cdot4=576$. Exactly **720** classes modulo **36,864** remain in this particular search, namely the 144 listed binary residues paired with $0,1,3,6,7\bmod9$. Thus the three tests together with the original first-descent certificate confine a possible **least** counterexample to $720/36864=5/256$ of all residue classes. Every original member of the 226 survivor classes still stays at or above its own start for twelve steps. [Machine-readable result](../results/merger-depth-12.json) · [Generator](../scripts/merger_sieve.py)

From the repository root, reproduce the committed certificate with the following command. The generator reads the original depth-12 file, uses each of its 226 whole survivors and stops the forward search after 12 shortcut steps. The separate check during review computed trajectories for both $r$ and $r+4096$, used their difference to recover the slope, and verified the witness comparisons and the nine lifts of every survivor. [Review check at revision ccfe39f](https://github.com/1337isnot1337/collatz/blob/ccfe39f1f29e0b5e98b44a3a6d2e86708cf9069c/tests/test_merger_sieve.py)

```sh
python3 scripts/merger_sieve.py | cmp - results/merger-depth-12.json
```

## Arbitrarily many complete blocks can grow

For any $r\ge1$ put $n=2\cdot8^r-5$. For $0\le i\le r$, the $i$th block endpoint is
$$
x_i=2\cdot9^i8^{r-i}-5.
$$
Indeed $x_0=n$, and for $i<r$ we have $x_i\equiv11\pmod{16}$. This forces $a=2$ and $b=1$, since writing $x_i=16t+11$ gives the even peak $36t+26\equiv2\pmod4$. The next endpoint is $(9x_i+5)/8$, so $x_{i+1}+5=9(x_i+5)/8$. All $r$ endpoints strictly increase, and the intermediate values in each block are at least its smaller endpoint. Thus an arbitrary fixed number of three-step blocks can pass without a strict drop below the initial value. The cofactor $u$ varies in this construction. Campbell's stronger fixed-cofactor claim has additional hypotheses and analytic inputs. [Terras’s parity classes](https://doi.org/10.4064/aa-30-3-241-252) · [Block-map literature](../docs/prior-art/stopping-times.md) · [Campbell, chapter 17](https://doi.org/10.5281/zenodo.24482756)

De Jesús's Proposition 12 already gives the repeated shortcut word $(110)^r$ and its realizers $8^r t-5$. The example above takes $t=2$. Its endpoint after $3r$ steps is odd, so it cannot continue with the extra zero bits in the proposition’s first-crossing conclusion. The published prefix calculation applies here even though that continuation does not. [Proposition 12, v4](https://hexagonmath.org/pdf/2611.00459v4#page=7) · [Detailed comparison and numerical examples](../docs/prior-art/coefficient-crossing-frontier.md)

The remaining mathematical step is to find, for each start in the residual classes, a finite orbit-specific strict descent or a common iterate with a smaller positive start. The fixed-block example explains why increasing a common horizon alone cannot finish the first-descent route. [Research state](../docs/STATE.md)
