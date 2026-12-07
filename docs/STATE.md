# Research state

The target is to show that for each integer $n>1$ there exists a shortcut iterate strictly below $n$. The time may depend on $n$. The reduction to the ordinary conjecture and the obstruction to a common time limit are checked in Lean. The depth-12 residue classification is checked in Python. These are elementary starting points for the project. [Proof note](../research/first-descent.md) · [Lean source](../Collatz.lean) · [Certificate](../results/descent-depth-12.json)

## What happens after an all-odd prefix?

An odd start has a unique expression $n=2^a u-1$ with $a\ge1$ and $u$ odd. After exactly $a$ odd shortcut steps its value is $3^a u-1$, which is even. Write $b=v_2(3^a u-1)$, the largest exponent of 2 dividing that value. After the next $b$ halvings, the next odd start is

$$
m = \frac{3^a u-1}{2^b}.
$$

For $n=15$, the prefix rises to 80, then four halvings bring it to 5. For $n=7$, the prefix rises to 26 and one halving leaves 13, still above 7. A second block reaches 5. These examples give a test for any argument about successive blocks. It must allow an individual block to end above its input.

A first research target is a sufficient arithmetic condition on successive pairs $(a,b)$ that forces the final odd value below the original start. State which odd starts satisfy the condition, and track the additive offsets when composing blocks. To obtain universal descent by this route, one must also prove that every odd start greater than 1 eventually encounters such a sequence. The even starts descend in one step. [Background on stopping times and density](SOURCES.md)

The 226 surviving residue classes at depth 12 give concrete test inputs. In particular, $2^k-1$ for $k\ge2$ forces $k$ initial odd steps. A proposed fixed-depth criterion can be tested directly against that family. [Depth-12 survivors](../results/descent-depth-12.json)
