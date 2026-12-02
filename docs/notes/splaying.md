# Notes: splaying and its analysis

Source: Sleator & Tarjan 1985, Section 2.

## Rotation

A rotation moves a node x up one level, above its parent p, without
breaking the BST order. If x is the left child of p:

- x's left subtree stays with x
- p becomes x's right child
- x's old right subtree becomes p's left child (it holds the keys
  between x and p, so it's the only part that changes parent)
- p's right subtree stays with p

If x is a right child it's the mirror image. The left-to-right order of
the keys (the paper calls it symmetric order) doesn't change, so the tree
is still a valid BST.

## Splaying

After accessing a node x we splay it: we move x to the root with rotations,
looking at x, its parent p and its grandparent g at each step.

- zig: p is the root. Rotate x with p. Only happens as the last step.
- zig-zig: x and p are both left children (or both right). Rotate p with g
  first, then x with p. The path x-p-g flips: x ends up on top, then p,
  then g.
- zig-zag: x is a left child and p a right child (or the opposite). Rotate x
  with p, then x with g. x ends up on top with p and g as its two children.
  x's subtrees get split: the left one goes to whichever of p and g is now
  on x's left, the right one to the other.

In all cases the subtrees just follow the rotation rule above, so the
symmetric order is kept.

The order in zig-zig is what makes splaying different from plain
"move to root" (rotating x up one level at a time). Move to root can leave
a long path almost as long as before. Splaying roughly halves the depth of
every node on the access path.

Cost of a splay = number of rotations (or 1 if x is already the root).

## Potential function

One splay can be slow (on a chain it takes about n rotations), but over a
sequence of operations the average is fast. The paper proves this with
amortized analysis, using a potential function as a kind of bank account.

- every item i gets a weight w(i) > 0. The weights are only used in the
  proof, the algorithm doesn't know about them. Choosing them in different
  ways gives the different theorems.
- size s(x) = total weight of the nodes in x's subtree (x included)
- rank r(x) = log2 s(x)
- potential = sum of the ranks of all nodes

amortized cost = real cost (rotations) + change in potential

An unbalanced tree has high potential. A long splay flattens the tree, so
the potential drops and pays for the rotations.

## Access lemma

The amortized cost of splaying x in a tree with root t is at most

    3 (r(t) - r(x)) + 1

so it depends on how small x's subtree is compared to the whole tree.
Over a sequence, real cost = amortized cost + (start potential - end
potential), and the paper bounds the second term, so the amortized bound
also bounds the real total.

## Theorems

Each theorem is the access lemma with a different choice of weights.
n = number of items, m = number of accesses.

- Balance: all weights equal. m accesses cost O((m + n) log n), so about
  log n per access, like a balanced tree but without storing any balance
  info.
- Static optimality: weight = how often the item is accessed (q(i) times).
  If every item is accessed at least once, the total is
  O(m + sum of q(i) log(m / q(i))), which is the cost of the best fixed
  tree for those frequencies. The splay tree gets there without knowing
  them.
- Static finger: fix any item f. Accessing an item d positions away from f
  costs about log d (plus O(n log n) once). Accesses close to some point
  are cheap.
- Working set: if t different items were accessed since the last access
  to x, accessing x costs about log t. Working on a small set of k items
  costs about log k per access, not log n.

The paper also combines them into one unified theorem.

These are the claims our benchmarks test: uniform (balance), Zipf (static
optimality), sequential (finger), working set.