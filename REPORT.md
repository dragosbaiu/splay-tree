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

## Implementation

## Testing

## Complexity analysis

## Experimental evaluation

## Legacy and real-world use