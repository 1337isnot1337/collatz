# Universal threshold after one rising odd block

Use (T(x)=x/2) for even (x) and (T(x)=(3x+1)/2) for odd (x). Let (a,b\ge1), (u\ge1) odd, and (n=2^a u-1). The first (a) steps are odd and give (T^a(n)=3^a u-1). If this state is divisible by (2^b), the next (b) steps are halvings and end at (y=(3^a u-1)/2^b).

## Exact criterion

Direct subtraction gives
\[
2^b(n-y)=(2^{a+b}-3^a)u-(2^b-1)=:D_{a,b}(u).
\]
Thus (y<n) exactly when (D_{a,b}(u)>0). Define
\[
b_*(a)=\min\{b\ge1:2^{a+b}-3^a-2^b+1>0\}.
\]
For (b\ge b_*(a)), (D_{a,b}(1)>0) and (2^{a+b}-3^a>0), so (D_{a,b}(u)=D_{a,b}(1)+(u-1)(2^{a+b}-3^a)>0) for every odd (u\ge1). Hence every legal complete ((a,b)) block descends uniformly in its cofactor. The first values for (a=1,\ldots,12) are (2,2,2,3,3,4,5,5,6,6,7,8), and the defining inequalities give (b_*(a)=a\log_2(3/2)+O(1)).

## Remaining implication

This proves only a complete rising odd block followed by pure halvings. The next parity can be odd, and later mixed suffixes carry several affine offsets. The open step is to obtain an analogous start-dependent inequality for mixed suffixes, or to prove every hypothetical non-descending orbit eventually realizes a pure block covered above. A coefficient crossing alone does not handle those offsets.
