#include <cstddef>
#include <initializer_list>
#include <vector>

#include "test_framework.hpp"
#include "tree_inspector.hpp"

static void plant(SearchTree& t, int key) {
    Node* parent = nullptr;
    Node** link = &TreeInspector::root_slot(t);
    while (*link != nullptr) {
        parent = *link;
        link = key < parent->key ? &parent->left : &parent->right;
    }
    *link = new Node{key, key, nullptr, nullptr, parent};
}

static void preorder(const Node* n, std::vector<int>& keys) {
    if (n == nullptr) {
        return;
    }
    keys.push_back(n->key);
    preorder(n->left, keys);
    preorder(n->right, keys);
}

static void check_splay(std::initializer_list<int> before, int target,
                        const std::vector<int>& after, std::size_t rotations) {
    SearchTree t;
    for (int key : before) {
        plant(t, key);
    }

    heritage::TreeMetrics m;
    int out = 0;
    CHECK(t.find(target, out, m));

    std::vector<int> keys;
    preorder(TreeInspector::root(t), keys);
    CHECK(keys == after);
    CHECK(m.rotations == rotations);
    CHECK(TreeInspector::valid(t, before.size()));
}

void test_rotations() {
    check_splay({20, 10}, 10, {10, 20}, 1);
    check_splay({10, 20}, 20, {20, 10}, 1);

    check_splay({60, 40, 70, 20, 50, 10, 30}, 20,
                {20, 10, 40, 30, 60, 50, 70}, 2);
    check_splay({20, 10, 40, 30, 60, 50, 70}, 60,
                {60, 40, 20, 10, 30, 50, 70}, 2);

    check_splay({60, 20, 70, 10, 40, 30, 50}, 40,
                {40, 20, 10, 30, 60, 50, 70}, 2);
    check_splay({20, 10, 60, 40, 70, 30, 50}, 40,
                {40, 20, 10, 30, 60, 50, 70}, 2);
}
