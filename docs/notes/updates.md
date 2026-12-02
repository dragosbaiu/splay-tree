# Notes: update operations and variants

Source: Sleator & Tarjan 1985, Sections 3 and 4.

## Operations

Everything is built from splaying plus two helpers, join and split.

- access(i): normal BST search for i. If found, splay that node. If not,
  splay the last node visited before falling off the tree.
- join(t1, t2) (all keys in t1 smaller than all keys in t2): splay the
  largest item of t1. It becomes the root with no right child, so t2 is
  attached as its right child.
- split(i, t): access(i), then cut the root's left or right link so we get
  one tree with keys <= i and one with keys > i.
- insert(i): split at i, then make i the new root with the two parts as
  children.
- delete(i): access(i), remove the root, join its two subtrees.

The paper also gives the more usual versions: insert = normal BST insert
then splay the new node; delete = normal BST delete then splay the parent
of the removed node. Both cost O(log n) amortized.

The course interface only has insert and find, so we need access and
insert. Which insert version we use is decided in #15.

## Top-down splaying

The splaying in splaying.md is bottom-up: go down to find x, then go back
up doing rotations. That's two passes and needs parent pointers or a stack.

Top-down splaying (Section 4) splays during the search, in one pass. It
keeps three trees: a left tree L (keys known to be smaller), a right tree R
(keys known to be bigger) and the middle tree still being searched. Going
down two levels at a time, the parts passed are cut off and attached to L
or R (zig-zig also does one rotation first). At the end the target becomes
the root, its left and right parts go under L and R, and L and R become its
subtrees.

The simplified version handles zig-zag like a zig, which saves one case.

Same O(log n) amortized cost, usually faster in practice (one pass, no
parent pointers). We use bottom-up for now because the course Node has a
parent pointer; top-down is the optional issue #24 (decision in #15).

## Variants

Section 5 looks at doing less restructuring while keeping the guarantees.

- Semi-splaying: only part of the rotations are done (in zig-zig only p is
  rotated with g, then we continue from p), so x doesn't always reach the
  root. Depths still shrink, less aggressively. The constant in the access
  lemma goes from 3 to 2 and there's a top-down version too. Full splaying
  adapts faster when the access pattern changes; semi-splaying changes the
  tree less.
- Conditional splaying: splay only when the access path is long, or stop
  splaying at some point (even a random one) and keep the tree fixed from
  then on. This reduces the main downside of splay trees, which restructure
  even on lookups.

Section 6 applies splaying to other structures: multidimensional
(lexicographic) search trees and link/cut trees (dynamic forests, used in
network flow algorithms). Useful for #45 and #46.

## Open problems in the paper

- Dynamic optimality conjecture: splay trees are within a constant factor
  of any BST algorithm that uses rotations, even one that knows the whole
  access sequence in advance. If true, splay trees are the best possible
  BST.
- Dynamic finger conjecture: accessing an item costs about the log of its
  distance (in key order) from the previously accessed item.
- Traversal conjecture: accessing the items in the preorder of any other
  BST takes linear time in total.

Later status (to check with real sources in #46): dynamic finger was
proved around 2000 (Cole et al.); sequential access in order was proved by
Tarjan (1985); dynamic optimality is still open, related work includes
Tango trees (Demaine et al., 2004).