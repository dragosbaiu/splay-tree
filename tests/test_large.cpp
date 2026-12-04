#include <cstddef>
#include <vector>

#include "test_framework.hpp"
#include "tree_inspector.hpp"

static void sorted_keys(bool ascending) {
    constexpr int n = 1000000;
    SearchTree t;
    heritage::TreeMetrics m;

    for (int i = 0; i < n; ++i) {
        t.insert(ascending ? i : n - 1 - i, i, m);
    }
    CHECK(TreeInspector::valid(t, n));

    std::vector<int> keys(n);
    t.inorder(keys.data(), keys.size());
    bool in_order = true;
    for (int i = 0; i < n; ++i) {
        in_order = in_order && keys[i] == i;
    }
    CHECK(in_order);

    int out = -1;
    CHECK(t.find(ascending ? 0 : n - 1, out, m));
    CHECK(out == 0);
    CHECK(m.max_depth == static_cast<std::size_t>(n));
    CHECK(TreeInspector::valid(t, n));

    t.clear();
    CHECK(TreeInspector::valid(t, 0));
}

static void destroy_chain() {
    SearchTree t;
    heritage::TreeMetrics m;
    for (int i = 0; i < 1000000; ++i) {
        t.insert(i, i, m);
    }
}

void test_large() {
    sorted_keys(true);
    sorted_keys(false);
    destroy_chain();
}
