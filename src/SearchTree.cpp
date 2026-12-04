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

void SearchTree::insert(int key, int val, heritage::TreeMetrics& m) {
    Node* parent = nullptr;
    Node* x = root;
    std::size_t depth = 0;

    while (x != nullptr) {
        parent = x;
        ++depth;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        ++m.key_compares;
        if (key == x->key) {
            x->value = val;
            splay(x, m);
            return;
        }
        x = key < x->key ? x->left : x->right;
    }

    Node* node = new Node{key, val, nullptr, nullptr, parent};
    ++m.node_allocs;
    if (depth + 1 > m.max_depth) {
        m.max_depth = depth + 1;
    }

    if (parent == nullptr) {
        root = node;
    } else if (key < parent->key) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    splay(node, m);
}

void SearchTree::clear() noexcept {
    Node* x = root;
    while (x != nullptr) {
        if (x->left != nullptr) {
            Node* l = x->left;
            x->left = l->right;
            l->right = x;
            x = l;
        } else {
            Node* r = x->right;
            delete x;
            x = r;
        }
    }
    root = nullptr;
}

SearchTree::~SearchTree() {
    clear();
}

bool SearchTree::find(int key, int& out, heritage::TreeMetrics& m) const {
    Node* last = nullptr;
    Node* x = root;
    std::size_t depth = 0;

    while (x != nullptr) {
        last = x;
        ++depth;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        ++m.key_compares;
        if (key == x->key) {
            out = x->value;
            splay(x, m);
            return true;
        }
        x = key < x->key ? x->left : x->right;
    }

    if (last != nullptr) {
        splay(last, m);
    }
    return false;
}

void SearchTree::inorder(int* out_buf, std::size_t cap) const {
    Node* x = root;
    while (x != nullptr && x->left != nullptr) {
        x = x->left;
    }

    for (std::size_t i = 0; x != nullptr && i < cap; ++i) {
        out_buf[i] = x->key;

        if (x->right != nullptr) {
            x = x->right;
            while (x->left != nullptr) {
                x = x->left;
            }
        } else {
            while (x->parent != nullptr && x == x->parent->right) {
                x = x->parent;
            }
            x = x->parent;
        }
    }
}
