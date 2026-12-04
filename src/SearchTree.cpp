#include "SearchTree.hpp"

void SearchTree::rotate(Node* x, heritage::TreeMetrics& m) const {
    Node* p = x->parent;
    Node* g = p->parent;

    if (x == p->left) {
        p->left = x->right;
        if (x->right != nullptr) {
            x->right->parent = p;
        }
        x->right = p;
    } else {
        p->right = x->left;
        if (x->left != nullptr) {
            x->left->parent = p;
        }
        x->left = p;
    }

    p->parent = x;
    x->parent = g;

    if (g == nullptr) {
        root = x;
    } else if (g->left == p) {
        g->left = x;
    } else {
        g->right = x;
    }

    ++m.rotations;
}

void SearchTree::splay(Node* x, heritage::TreeMetrics& m) const {
    while (x->parent != nullptr) {
        Node* p = x->parent;
        Node* g = p->parent;

        if (g == nullptr) {
            rotate(x, m);
        } else if ((x == p->left) == (p == g->left)) {
            rotate(p, m);
            rotate(x, m);
        } else {
            rotate(x, m);
            rotate(x, m);
        }
    }
}
