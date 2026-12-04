#include <climits>

#include "SearchTree.hpp"
#include "test_framework.hpp"

static void empty_tree() {
    SearchTree t;
    heritage::TreeMetrics m;
    int out = 7;
    int buf[1] = {99};

    CHECK(!t.find(1, out, m));
    CHECK(out == 7);
    t.inorder(buf, 1);
    CHECK(buf[0] == 99);
    t.clear();
    t.clear();
}

static void single_node() {
    SearchTree t;
    heritage::TreeMetrics m;
    int out = 0;

    t.insert(5, 50, m);
    CHECK(t.find(5, out, m));
    CHECK(out == 50);
    CHECK(!t.find(4, out, m));
    CHECK(!t.find(6, out, m));
    CHECK(out == 50);
}

static void duplicate_key() {
    SearchTree t;
    heritage::TreeMetrics m;
    int out = 0;
    int buf[2] = {99, 99};

    t.insert(5, 50, m);
    t.insert(5, 51, m);
    CHECK(m.node_allocs == 1);
    CHECK(t.find(5, out, m));
    CHECK(out == 51);
    t.inorder(buf, 2);
    CHECK(buf[0] == 5);
    CHECK(buf[1] == 99);
}

static void extreme_keys_and_cap() {
    SearchTree t;
    heritage::TreeMetrics m;
    int buf[4] = {99, 99, 99, 99};

    t.insert(INT_MAX, 1, m);
    t.insert(0, 2, m);
    t.insert(INT_MIN, 3, m);

    t.inorder(buf, 0);
    CHECK(buf[0] == 99);
    t.inorder(buf, 2);
    CHECK(buf[0] == INT_MIN);
    CHECK(buf[1] == 0);
    CHECK(buf[2] == 99);
    t.inorder(buf, 4);
    CHECK(buf[2] == INT_MAX);
    CHECK(buf[3] == 99);
}

static void reuse_after_clear() {
    SearchTree t;
    heritage::TreeMetrics m;
    int out = 0;

    t.insert(1, 10, m);
    t.clear();
    CHECK(!t.find(1, out, m));
    t.insert(2, 20, m);
    const SearchTree& view = t;
    CHECK(view.find(2, out, m));
    CHECK(out == 20);
}

void test_edge_cases() {
    empty_tree();
    single_node();
    duplicate_key();
    extreme_keys_and_cap();
    reuse_after_clear();
}
