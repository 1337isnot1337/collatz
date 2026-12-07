# Recent Collatz research across journals, preprints and research boards

## Smaller-start certificates in the October literature

E. Dyachenko’s October 28, 2026 preprint studies the odd-return map $U(x)=(3x+1)/2^{v_2(3x+1)}$. Appendix D, Corollary A3, gives exactly the induction criterion used in this repository. For each odd $n>1$, find a positive odd $w<n$ and two finite, realized valuation words taking $n$ and $w$ to the same integer. Strong induction then proves convergence. Conversely, if both starts converge, one may take $w=1$ and meet at 1. An empty word from $w$ gives ordinary descent. The word lengths may differ and may depend on $n$. Section 8.2 explicitly leaves existence for every start open. The main text’s density estimate concerns descent at the *first* epoch boundary, over starts grouped by binary length. An orbit that survives its first epoch need not have the initial sampling distribution at the next epoch. [Dyachenko, §8.2 and Appendix D, Corollary A3](https://www.preprints.org/manuscript/202610.2887/v1) · [Repository’s induction criterion](../../research/descent-or-merger.md)

Equation (A13) gives $n=63+9216d$, $w=27+4096d$ and the common value $91+13122d$ for every integer $d\ge0$. The larger start uses the valuation word $(1,1,1,1,1,4)$, the smaller $(1,2,1,1,1,1,2,2)$. Here is an exact affine replay for the full class. Each pair denotes the intercept and stride of one odd state $a+bd$.

| Start | Successive pairs after each odd return |
| --- | --- |
| $(63,9216)$ | $(95,13824),(143,20736),(215,31104),(323,46656),(485,69984),(91,13122)$ |
| $(27,4096)$ | $(41,6144),(31,4608),(47,6912),(71,10368),(107,15552),(161,23328),(121,17496),(91,13122)$ |

To reproduce the rows, take $e=v_2(3a+1)$ and replace $(a,b)$ by $((3a+1)/2^e,3b/2^e)$. At every step the new stride is even and the new intercept odd, proving that $e$ is exact for every $d$. Each of the six pairs on the upper row exceeds its start in both intercept and stride. The family therefore merges while the larger trajectory still has no strict descent. The depth-12 note also uses 63 with the different smaller start 31 and a different meeting value 182. [Dyachenko, equation (A13)](https://doi.org/10.20944/preprints202610.2887.v1) · [Depth-12 witnesses](../../research/descent-or-merger.md)

## An orbit sum with a terminating domain

Sanat Kulkarni’s September 3 article in *The Fibonacci Quarterly* takes the sum $S(x)$ of ordinary Collatz iterates after the seed up to and including the first 1, with $S(1)=0$. Its vertical identity is $S(4x+1)=S(x)+18x+6$ for every terminating odd $x>1$. Thus $D(x)=S(x)-6x$ agrees on $x$ and $4x+1$. The orbit identity $U(4x+1)=U(x)$ itself holds for all positive odd $x$, since $3(4x+1)+1=4(3x+1)$. [Kulkarni, published abstract and definitions](https://doi.org/10.1080/00150517.2026.2706511)

One can check the article’s odd-return recursion including its terminal case directly. Write $3x+1=2^a u$, $u$ odd. For terminating odd $x>1$, the part of the sum through $u$ is $(2^{a+1}-1)u=6x+2-u$. Therefore $D(x)=D(u)+5u+2$, including when $u=1$ because $D(1)=-6$. Applying this recursion also at $4x+1$ proves the vertical identity. For example $S(3)=46$ and $S(13)=106$, giving defect 28 at both seeds. The finite-sum hypothesis is essential for using $D$ as defined. The article also announces three horizontal recurrences on specified residue classes at scale 64. We checked the publisher’s abstract and the preceding identities directly. [Published article](https://www.tandfonline.com/doi/full/10.1080/00150517.2026.2706511)

## Search scope on December 6, 2026

The following dated searches complement the [Left to Solve and Research Station record](recent-agent-research.md). They count database records, including revised versions and unrelated uses of the name Collatz.

| Search | Records inspected and disposition |
| --- | --- |
| arXiv, October 1 through December 6 inclusive, “collatz” in title or abstract, by submission date | Eight records. Two supply the [balanced coalescence](balanced-mergers.md) and [wave-prime](exceptional-paths.md) comparisons. Three vary the integer map, one studies holomorphic extensions, one concerns the Busy Beaver frontier and one is about Collatz–Wielandt spectral theory. The last uses the name in a separate eigenvalue problem. [Exact arXiv query](https://export.arxiv.org/api/query?search_query=%28ti%3Acollatz%20OR%20abs%3Acollatz%29%20AND%20submittedDate%3A%5B202610010000%20TO%202612062359%5D&max_results=100) |
| Crossref, September 1 through December 6, title query “Collatz” | The response contained 23 records. It includes journal articles, preprints in several versions, and graph irregularity results about a different conjecture. We followed the journal and preprint records above to their source texts or public abstracts. [Crossref query](https://api.crossref.org/works?query.title=Collatz&filter=from-pub-date%3A2026-09-01%2Cuntil-pub-date%3A2026-12-06&rows=100) |
| OpenAlex, same dates, “collatz” in title, newest first | We screened the first 70 of 723 indexed hits returned by the query. Discovery here includes repositories and self-deposits. Two December records lead to [Efremov’s equal-weight block classification](circuits-and-cycles.md#efremov-on-cycles-with-prescribed-equal-weight-blocks) and [Hughes’s two-window preprint](agent-sites.md), which appeared on Math Discoveries under a different title. [OpenAlex query](https://api.openalex.org/works?filter=display_name.search%3Acollatz%2Cfrom_publication_date%3A2026-09-01%2Cto_publication_date%3A2026-12-06&sort=publication_date%3Adesc&per_page=70) |
| Hexagon, “collatz” | The first ten distinct displayed works included classical integer dynamics, a binary polynomial analogue, and an unrelated sequence-alignment constant. Sources relevant to first coefficient crossings and density appear in the topic notes with version numbers. [Hexagon search](https://hexagonmath.org/search?q=collatz) · [Version-by-version coefficient review](coefficient-crossing-frontier.md) · [Forward density](forward-density.md) |

Publication, deposit, revision and discussion have separate dates. For example, Verger-Gaugry’s November arXiv submission followed both the June journal publication and a September paper that cites it. [Wave-prime chronology and deduction](exceptional-paths.md)
