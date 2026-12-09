# Splay Trees

## Sources

**Primary source**

D. D. Sleator and R. E. Tarjan. Self-Adjusting Binary Search Trees.
Journal of the ACM, 32(3):652–686, July 1985. https://doi.org/10.1145/3828.3835
Free copy: https://www.cs.cmu.edu/afs/cs/user/sleator/www/papers/Self-Adjusting.htm

**Earlier conference version**

D. D. Sleator and R. E. Tarjan. Self-Adjusting Binary Trees.
Proceedings of the 15th ACM Symposium on Theory of Computing (STOC), Boston, April 1983, pp. 235–245.
https://doi.org/10.1145/800061.808752

The 1983 paper presented self-adjusting heaps and self-adjusting search trees together.
The journal versions split them: the search trees (splay trees) went into the JACM paper
above, and the heaps (skew heaps) into "Self-Adjusting Heaps", SIAM Journal on Computing
15(1), 1986. The JACM paper itself says that some of its results first appeared in
preliminary form in a conference paper.

## History and context

### Authors and context

**The authors.** Both papers are by Daniel Sleator and Robert Tarjan, who were
at Bell Laboratories in Murray Hill, New Jersey. The journal paper was received
in February 1984 and published in July 1985.

**Part of a larger program.** The 1985 paper presents itself as a continuation
of the authors' research on amortized complexity and self-adjusting data
structures, which included an amortized analysis of the move-to-front rule for
lists and a self-adjusting heap. Both papers also use splaying to simplify the
authors' earlier data structure for dynamic trees (link/cut trees): the 1983
paper announces it, and the 1985 paper works it out.

**Concerns of the time.** Storage mattered. Memory on the personal computers of
the time was measured in kilobytes: the Osborne 1 of 1981, the first
mass-produced portable computer, had 64 KB, and the Apple Lisa of 1983 came
with 1 MB of RAM (Computer History Museum,
https://www.computerhistory.org/timeline/1981/ and
https://www.computerhistory.org/timeline/1983/). The papers reflect this. The
first advantage the 1983 paper lists is that self-adjusting trees save at least
one bit per node, because no balance information is stored. The 1985 paper
makes the same point against balanced trees, and when it discusses parent
pointers it explains how to get the same effect without extra space, in case
space is expensive.

### What existed before

Both papers open by explaining which search trees already existed and why the
authors were not satisfied with them.

**Balanced trees.** AVL trees (Adel'son-Vel'skii and Landis, 1962), weight-balanced trees, also called trees of bounded balance (Nievergelt and Reingold, 1973) and B-trees (Bayer and
McCreight, 1972) guarantee O(log n) time per operation in the worst case, by
keeping an explicit balance condition. Besides the extra space for balance
information mentioned above, the authors point out that their algorithms have
many cases, and that they are not as efficient as they could be when some
items are accessed much more often than others.

**Optimum and biased trees.** Optimum search trees (Knuth, 1971) give the
minimum average access time, but only if the access probabilities are fixed,
known in advance and independent, and insertions and deletions are very
expensive. Biased search trees (Bent, Sleator and Tarjan) combine fast average
access with fast updates, but their structural constraints are even more
complicated than those of balanced trees. Finger search trees allow fast access
near one or more "fingers", at the cost of extra pointers in every node.

**A different goal.** All of these structures are designed to make each single
operation fast in the worst case. The authors argue that what matters in
practice is the total time of a sequence of operations, so the better goal is a
small amortized time. Earlier attempts to rearrange a tree as it is used are
described under "Earlier heuristics" below.

### From the conference paper to the journal paper

| | 1983 (STOC) | 1985 (JACM) |
|---|---|---|
| Scope | Self-adjusting heaps and search trees | Search trees only, plus lexicographic trees and link/cut trees |
| Central operation | `splay(i, s)` on an item; access, insert, delete, join and split are all built from it | Splaying at a node; the same operations are defined with it |
| Insert | Split at i, then make i the new root | The same, plus "BST insert, then splay the new node", which is the version we use |
| Analysis | Credits stored on the nodes, with rank r(x) = ⌊lg tw(x)⌋ and weights ≥ 1 | A potential function with r(x) = log s(x), using the continuous logarithm, which makes the bound tighter by a factor of two |
| Results | O(m log n) for any sequence; within a constant factor of any static tree plus O(n²); a "log(Δt)" theorem stated without proof | Balance, static optimality, static finger, working set and a unified theorem |
| Variants | "Move half way to the root", items in external nodes, ranks stored in the nodes | Semi-splaying (also top-down) and conditional splaying |
| Dynamic optimality | Stated informally; a rigorous version promised for the full paper | Formal conjecture, plus the dynamic finger and traversal conjectures |

### Terminology and curiosities

**The paper's vocabulary.** Some of the paper's terms differ from the ones
used in our report and code.

| In the paper | Meaning | In our report and code |
|---|---|---|
| item | an element of an ordered set, stored in a node | `key` with its `value` |
| symmetric order | smaller items on the left, larger on the right | BST order; `inorder` visits it |
| access | search for an item, then splay | `find` |
| splaying | moving a node to the root with rotations in a fixed pattern | `splay` |
| zig, zig-zig, zig-zag | the three cases of a splaying step | the three branches of `splay` |
| self-adjusting | restructures itself while it is used, with no explicit balance rule | no balance fields in `Node` |
| amortized time | time per operation averaged over a worst-case sequence | used for all our bounds |
| size, rank, potential | quantities used only in the analysis | not stored in the tree |

**The name.** The paper introduces "splay tree" and "splaying" but we found no
explanation of why the word "splay" was chosen.

**Earlier heuristics.** Moving accessed items up was not new. The paper
discusses single rotation and the "move to root" rule studied by Allen and
Munro and by Bitner, and explains that neither is efficient in the amortized
sense. Allen and Munro (1978) started from Rivest's work on self-organizing lists, and
showed that move to root is efficient on average when the access
probabilities are fixed and accesses are independent; still, for both
heuristics some access sequences take Θ(n) time per access. What changes in splaying is the order of the rotations, above all in
the zig-zig case.

**Logarithms.** All logarithms in the paper's analysis are binary.

**Independent discovery.** The paper credits Huddleston with independently
obtaining some of the bounds for the update operations.

**Open questions.** The authors did not only prove bounds: they also left
conjectures, the best known being dynamic optimality.

**Recognition.** In 1999 Sleator and Tarjan received the ACM Paris Kanellakis
Theory and Practice Award for the invention of the splay tree
(https://awards.acm.org/award-recipients/tarjan_1092048).

## Reconstruction and pseudocode

### Splaying

The paper defines splaying through rotations and three cases (zig, zig-zig,
zig-zag), described in words and figures. We write it as pseudocode in the
style of CLRS. Each node has fields `key`, `left`, `right` and `p` (parent);
`T.root` is the root of the tree.

**Rotation.** Moves x one level up, above its parent, keeping the symmetric
order of the keys.

    ROTATE(T, x)
        p = x.p
        g = p.p
        if x == p.left
            p.left = x.right
            if x.right != NULL
                x.right.p = p
            x.right = p
        else
            p.right = x.left
            if x.left != NULL
                x.left.p = p
            x.left = p
        p.p = x
        x.p = g
        if g == NULL
            T.root = x
        elseif g.left == p
            g.left = x
        else
            g.right = x

**Splay.** Moves x to the root.

    SPLAY(T, x)
        while x.p != NULL
            p = x.p
            g = p.p
            if g == NULL                                // zig
                ROTATE(T, x)
            elseif (x == p.left) == (p == g.left)      // zig-zig
                ROTATE(T, p)
                ROTATE(T, x)
            else                                       // zig-zag
                ROTATE(T, x)
                ROTATE(T, x)

**From the paper:** the rotation, the three cases and the order of the
rotations in each case (in zig-zig the parent is rotated first, which is
what gives splaying its guarantees).

**Our choices:** the paper notes that bottom-up splaying needs a way back up
the access path. We use parent pointers, because the node structure given
by the course has a parent field. Updating `T.root`, the test that
separates zig-zig from zig-zag, and writing it as a loop are also ours.
Every call to ROTATE counts as one rotation in the metrics.

### Access and insert

The paper describes access and two versions of insert. Each node also has a
field `value`, because the course interface stores a value with each key.

**Access.** Normal BST search. If the key is found, that node is splayed.
If not, the last node visited is splayed, so even an unsuccessful search
restructures the tree. This is what `find` does.

    ACCESS(T, k)
        x = T.root
        last = NULL
        while x != NULL
            last = x
            if k == x.key
                SPLAY(T, x)
                return x
            elseif k < x.key
                x = x.left
            else
                x = x.right
        if last != NULL
            SPLAY(T, last)
        return NULL

**Insert.** Normal BST insert, then the new node is splayed to the root.
If the key is already in the tree, its value is replaced and that node is
splayed instead.

    INSERT(T, k, v)
        y = NULL
        x = T.root
        while x != NULL
            y = x
            if k == x.key
                x.value = v
                SPLAY(T, x)
                return
            elseif k < x.key
                x = x.left
            else
                x = x.right
        z = new node with key k, value v, left = right = NULL
        z.p = y
        if y == NULL
            T.root = z
        elseif k < y.key
            y.left = z
        else
            y.right = z
        SPLAY(T, z)

**From the paper:** splaying the last node visited when the key isn't
found, and the "BST insert, then splay" version of insert (the paper also
gives a version based on splitting the tree, which we don't use).

**Our choices:** if the key already exists, insert updates its value and
splays the node, so the tree never contains the same key twice (like
`std::map`). The `value` field comes from the course interface. Every key
comparison in the loops counts as one comparison in the metrics.

### Ambiguities and our choices

The paper leaves some details open, and the course interface adds a few
constraints. These are our decisions.

| Question | What the paper says | Our choice |
|---|---|---|
| Inserting a key that is already in the tree | Not covered (it treats items as distinct) | Update the value and splay that node, so a key appears only once |
| Which node to splay when the key is not found | The last node visited | Same as the paper |
| Bottom-up or top-down splaying | Both, with the same amortized bounds | Bottom-up, because the course `Node` has a parent pointer. Top-down is the optional #24 |
| `find` is `const` in the course interface, but splaying changes the tree | Not applicable (the paper doesn't deal with C++) | The root pointer is `mutable` |

**About `const find`.** Splaying never changes the set of keys and values,
only the shape of the tree, so `find` is still const from the user's point
of view. Inside a const method the root pointer itself can't be reassigned,
but the nodes it points to can still be modified, so rotations work. The
only thing that needs `mutable` is reassigning the root. We chose this over
`const_cast` (a hack that hides the problem), over not splaying in `find`
(which would break the paper's guarantees) and over removing `const` (which
would change the course interface).

## Implementation

The code is in `include/SearchTree.hpp` and `src/SearchTree.cpp`, in C++20.

**Interface.** We implement the interface given by the course. A `Node` holds
an `int` key, an `int` value and three pointers: left child, right child and
parent. `SearchTree` offers four operations:

- `insert(key, val, m)` inserts a key with its value, or updates the value if
  the key is already present;
- `find(key, out, m)` returns whether the key is present and, if so, writes its
  value to `out`; otherwise `out` is left unchanged;
- `inorder(out_buf, cap)` writes up to `cap` keys in increasing order;
- `clear()` deletes all nodes.

`insert` and `find` take a `heritage::TreeMetrics` to record their cost.

**From the paper and ours.** The algorithm is the paper's: bottom-up splaying
with its three cases, access that splays the last node visited when the key is
missing, and insertion as a normal BST insert followed by a splay of the new
node. The engineering choices below are ours; the reasoning behind the main
ones is under Reconstruction and pseudocode.

**Parent pointers.** Bottom-up splaying must walk back up the access path. We
use the parent pointer of the course `Node` for this, so `rotate` and `splay`
need no stack. `rotate` keeps all three pointers consistent and updates the
root when the rotated node reaches the top.

**Duplicate keys.** The paper treats items as distinct. When `insert` finds a
key that is already present, it overwrites the value and splays that node, so
each key appears at most once, as in `std::map`.

**`const find`.** The course declares `find` as `const`, but splaying changes
the shape of the tree. Since the keys and values never change, only their
arrangement, we keep `find` const and declare the root pointer `mutable`: it is
the only member that splaying has to reassign. `rotate` and `splay` are `const`
for the same reason, as they only modify nodes through pointers.

**No recursion.** A splay tree can become a path of n nodes, for example after
inserting keys in sorted order, so any recursive function on the tree could
overflow the stack. Every function is iterative. `inorder` starts at the
leftmost node and moves to each successor using the parent pointers: the
leftmost node of the right subtree if there is one, otherwise the first
ancestor of which the node is in the left subtree. It stops after `cap` keys,
uses constant extra memory and does not splay, so it does not change the tree.
`clear` also uses constant extra memory: while the current node has a left
child it rotates that child up, and when there is no left child it deletes the
node and continues to the right. Every node is deleted exactly once, without a
stack.

**Memory ownership.** The tree owns its nodes. Each insertion of a new key
allocates exactly one node with `new`, and nodes are freed only by `clear`,
which the destructor calls. `clear` sets the root back to null, so the tree
can be reused, and calling it twice is safe. Because the tree holds raw
pointers, copying it would make two trees share, and later delete, the same
nodes; the copy constructor and copy assignment are therefore deleted. As the
destructor is user-declared, no move operations are generated either, so a
tree can be neither copied nor moved. The tree itself uses no standard
containers or smart pointers.

**Metrics.** `insert` and `find` add to the `TreeMetrics` they receive; the
caller resets it when needed.

- `key_compares`: one per node visited. The code tests `==` and then `<`, but
  we count this as a single three-way comparison.
- `rotations`: one per call to `rotate`, so zig counts 1 and zig-zig and
  zig-zag count 2. This is the paper's cost measure for splaying.
- `max_depth`: the deepest level reached by a search, counting the root as 1;
  for a new key, the level where its node is created.
- `node_allocs`: one per `new Node`, so updating an existing key counts 0.
- `peak_aux_bytes`: always 0, because no operation uses auxiliary memory.
- `elapsed_us`: not set by the tree; the benchmarks measure it.

## Testing

The tests are in `tests/`. `make test` builds and runs them all and exits with a
non-zero status if any check fails; `make asan` runs the same tests compiled
with AddressSanitizer. The checks use a small `CHECK` macro that prints the file
and line of every failure and counts them, so one failure does not hide the
others.

**Invariant checker.** After an operation, the checker walks the whole tree
without recursion and verifies that the keys are in BST order (every key lies
strictly between the bounds inherited from its ancestors), that each child's
parent pointer points back to its parent, that the root has no parent, and that
the number of nodes is the expected one. It reads the tree's private fields
through a test-only friend class, `TreeInspector`.

**Random tests against `std::map`.** For 20 fixed seeds, the test performs 5000
random operations, half insertions and half searches, with keys between −200
and 200, and applies each one both to the splay tree and to a `std::map`, used
as an oracle. After every operation it checks that `find` gives the same answer
and value as the map, that an inserted key ends up at the root, that the
invariants hold and that `inorder` returns exactly the map's keys. If a check
fails, the seed is printed so the run can be repeated.

**Rotation cases.** For each case of a splaying step, zig, zig-zig and zig-zag,
and for its mirror image, the test builds a small tree without splaying,
accesses one node, and compares the exact shape of the result (its preorder)
with the shape worked out by hand. It also checks that the step counted 1
rotation for zig and 2 for the other cases.

**Edge cases.** An empty tree (searches fail and leave the output unchanged,
`inorder` writes nothing, `clear` can be called twice), a single node,
inserting an existing key (the value is updated and no node is allocated), the
keys `INT_MIN` and `INT_MAX`, `inorder` with a capacity of zero, smaller or
larger than the tree, reusing a tree after `clear`, and `find` through a
`const` reference.

**Large input.** Inserting 10⁶ keys in increasing order, and again in
decreasing order, turns the tree into a path of 10⁶ nodes. The test checks the
invariants and the order of `inorder` on this path, accesses the deepest key
(depth 10⁶), and clears it; another test lets the destructor free such a path.
These tests would overflow the stack if any of these functions were recursive.

**Metrics.** On a tree of three keys, the test checks the exact values of
`key_compares`, `rotations`, `max_depth`, `node_allocs` and `peak_aux_bytes`
after each operation, against counts worked out by hand.

**Memory.** Under `make asan`, AddressSanitizer reports invalid memory accesses
and, on Linux, memory leaks. All tests pass under it with no errors and no
leaks.

**Limitations.**

- The tests check correctness, not running time: the amortized bounds are
  measured by the benchmarks, not by the tests.
- The random tests use small trees (at most 401 keys). Large trees are only
  tested with sorted insertions, the worst case for the shape.
- The metric counts are checked by hand only on a very small tree.
- Leak detection does not work on macOS, so `make asan` must be run on Linux
  to check for leaks.
- Running out of memory in `new` is not tested.
- The tree is not safe to use from several threads at once: even `find`, which
  is `const`, restructures the tree.
## Complexity analysis

### Amortized analysis

**Potential.** The paper measures the cost of a splay by the number of
rotations it does, or 1 if there are none. To bound the cost of a whole
sequence of operations, it assigns a potential Φ to every possible tree and
defines the amortized cost of an operation as its actual cost plus the change
in potential. Summing over a sequence of operations, the potential terms
cancel out:

    total actual cost = total amortized cost + Φ(initial tree) − Φ(final tree)

so a bound on the amortized costs, together with a bound on how much the
potential can drop, bounds the actual total.

**Weights, sizes and ranks.** Each item i gets a weight w(i) > 0, arbitrary
but fixed. The weights are parameters of the analysis, not of the algorithm:
the tree never stores them, and they are not the keys or values. The size s(x)
of a node is the total weight of the items in its subtree, its rank is
r(x) = log s(x), and the potential of the tree is the sum of the ranks of all
its nodes. Intuitively, an unbalanced tree has high potential, and a splay
that flattens it releases potential that pays for the rotations.

**Access lemma.** The amortized cost of splaying a node x in a tree with root t
is at most

    3 (r(t) − r(x)) + 1 = O(log(s(t) / s(x)))

**Proof sketch.** Consider one splay step, with y the parent of x and z the
grandparent, and let r and r′ be the ranks just before and just after the step.
Only x, y and z can change rank, because every other subtree stays the same.
The proof shows that a step costs at most 3(r′(x) − r(x)) + 1 if it is a zig,
and at most 3(r′(x) − r(x)) otherwise.

- Zig: one rotation. y's subtree shrinks and x's grows, so r′(y) ≤ r(y) and
  r′(x) ≥ r(x), which gives the bound directly.
- Zig-zig: two rotations. After the step x has exactly z's old subtree, so
  r′(x) = r(z); also r′(x) ≥ r′(y) and r(y) ≥ r(x). This leaves a cost of at
  most 2 + r′(x) + r′(z) − 2r(x), and it remains to show that
  2r′(x) − r(x) − r′(z) ≥ 2. x's old subtree and z's new subtree are disjoint
  parts of x's new subtree, so s(x) + s′(z) ≤ s′(x). Since log a + log b ≤ −2
  whenever a, b > 0 and a + b ≤ 1, it follows that r(x) + r′(z) − 2r′(x) ≤ −2,
  which is the inequality needed.
- Zig-zag: the same argument, using s′(y) + s′(z) ≤ s′(x), gives an even
  smaller bound of 2(r′(x) − r(x)).

Adding up the steps of a splay, each step's r′(x) is the next step's r(x), so
the sum telescopes to 3(r(t) − r(x)), because at the end x is the root. A zig
can only be the last step of a splay, so the + 1 appears at most once. The
paper notes that zig-zig is the expensive case, and that halving the depths
along the access path seems to require treating zig-zig and zig-zag
differently.

**From the lemma to total time.** If the weights do not change, the size of the
node holding item i is always between w(i) and the total weight W, so over a
whole sequence the potential can drop by at most Σ log(W / w(i)). The access
lemma together with this bound gives the total time of any sequence of
accesses. The theorems obtained by choosing the weights are in the next
section.

### Theorems and worst case

**Choosing the weights.** The access lemma holds for any positive weights, so
each choice of weights gives a different bound. Consider a sequence of m
accesses on a tree with n items.

- Balance theorem. With every weight equal to 1/n, the total access time is
  O((m + n) log n + m), so O(log n) per access on a long enough sequence, as
  in a balanced tree.
- Static optimality theorem. Let q(i) be the number of times item i is
  accessed. With weights q(i)/m, if every item is accessed at least once the
  total time is O(m + Σ q(i) log(m / q(i))). Any fixed search tree needs at
  least this much time for the same accesses, so a splay tree is as efficient,
  up to a constant factor, as the optimum fixed tree for those frequencies,
  without knowing them.
- Static finger theorem. Fix any item f, and number the items 1 to n in
  symmetric order. With weights 1/(|i − f| + 1)², the total time is
  O(n log n + m + Σ log(|i_j − f| + 1)), where i_j is the item of the j-th
  access: accesses close to f are cheap, as in finger search trees.
- Working set theorem. Let t(j) be the number of different items accessed
  since the last access to the item of access j. With weights that are
  reassigned after each access, the total time is O(n log n + m + Σ log(t(j) + 1)):
  recently used items are cheap to access.

The paper combines the four into a unified theorem, at the cost of a constant
factor, and extends the balance theorem to sequences that also contain
insertions and deletions: a sequence of m operations takes
O(m + Σ log n_j), where n_j is the number of items involved in operation j.

**One operation can take Θ(n).** These bounds are amortized: a single splay at
a node of depth d takes Θ(d) time. For example, inserting the keys 1, 2, …, n
in increasing order costs only one rotation per insertion, because each new key
becomes the right child of the root, but it leaves the tree as a path of n
nodes with n at the root and 1 at the bottom. Accessing key 1 then takes n
comparisons and n − 1 rotations. This does not contradict the theorems: the
cheap insertions increased the potential, and the long splay releases it,
roughly halving the depth of every node on the path. Our tests build exactly
this tree with 10⁶ keys and check that the access reaches depth n.

**Space.** A splay tree stores n nodes and no balance information. Our nodes
hold the key, the value and three pointers (left, right and parent). With
parent pointers, splaying needs only constant extra space, and so do our
iterative `inorder` and `clear`; this is why `peak_aux_bytes` stays at 0 in
our metrics. As mentioned under "Concerns of the time", the paper also shows
how to avoid the parent pointer, storing two pointers per node at the cost of
reaching a node's parent in up to two steps.

### Variants and open problems

**Top-down splaying.** Bottom-up splaying first walks down to the node and then
rotates on the way back up. The paper also gives a top-down version that splays
during the search, in a single pass and without parent pointers. While it
descends, it keeps the items already known to be smaller than the target in a
left tree and those known to be larger in a right tree; at the end the target
becomes the root, with the left and right trees as its subtrees. A simplified
version treats the zig-zag case like a zig. The access lemma holds for both
with the same constant 3. The paper considers top-down more efficient when
splaying follows an access, and bottom-up appropriate when there is already a
pointer to the node to splay, but adds that experiments are needed to find the
most practical method.

**Semi-splaying.** To reduce the amount of restructuring, semi-splaying changes
only the zig-zig case: after rotating the parent with the grandparent, it does
not rotate x but continues from the parent. The accessed node does not always
reach the root, but every node on the path still ends up at about half its
depth, and the access lemma holds with constant 2 instead of 3. The paper
expects semi-splaying to do better when the access pattern is stable, and full
splaying to adapt much faster when it changes.

**Conditional splaying.** Another way to restructure less is to splay only
sometimes. If the tree is splayed only when the access path is long, the total
time spent splaying no longer depends on the number of accesses; however,
deciding when a path is long needs the item weights in advance, which the paper
calls antithetical to self-adjustment. Alternatively, splaying can be stopped
completely at a random moment and the tree used as a static tree from then on:
if the access probabilities are fixed and accesses are independent, the
resulting tree is expected to be within a constant factor of the optimum.

**Other applications.** The paper uses splaying in two more elaborate
structures: lexicographic search trees, for sets of strings, and the link/cut
trees mentioned above. Link/cut trees maintain a forest of rooted trees under
operations such as link, cut and finding the minimum cost on a path to the
root, and are used in network optimization algorithms such as maximum flow.
Using splay trees in place of biased trees gives a much simpler structure with
O(log n) amortized time per operation.

**Open problems.** The paper ends with three conjectures, which it could not
prove:

- Dynamic optimality: on any sequence of accesses, splaying is within a
  constant factor (plus O(n)) of any algorithm that accesses items by walking
  down from the root and may rotate the tree in any way between accesses, even
  one that knows the whole sequence in advance.
- Dynamic finger: accessing an item is cheap if it is close, in key order, to
  the item accessed just before.
- Traversal: accessing the items in the preorder of any other tree with the
  same items takes O(n) time in total.

The authors base their belief in dynamic optimality on the corresponding result
they proved for the move-to-front rule on lists, and note that it would imply
the other two. They proved one special case of the traversal conjecture,
accessing all items in symmetric order, which takes O(n) time in total.

**What happened later.** According to Iacono's survey (2013), the dynamic
finger conjecture was proved by Cole and others in 2000, but dynamic optimality
is still open: no binary search tree, splay tree or otherwise, is known to be
dynamically optimal. The best known guarantee comes from Tango trees (Demaine,
Harmon, Iacono and Pătraşcu), a different structure built to be within a
factor O(log log n) of the optimum.

## Experimental evaluation

## Legacy and real-world use
