#include "SearchTree.hpp"
#include "test_framework.hpp"

static void counts_by_hand() {
    SearchTree t;
    heritage::TreeMetrics m;
    int out = 0;

    t.insert(1, 10, m);
    t.insert(2, 20, m);
    t.insert(3, 30, m);
    CHECK(m.key_compares == 2);
    CHECK(m.rotations == 2);
    CHECK(m.node_allocs == 3);
    CHECK(m.max_depth == 2);

    CHECK(t.find(1, out, m));
    CHECK(m.key_compares == 5);
    CHECK(m.rotations == 4);
    CHECK(m.max_depth == 3);

    CHECK(t.find(1, out, m));
    CHECK(!t.find(0, out, m));
    CHECK(m.key_compares == 7);
    CHECK(m.rotations == 4);

    t.insert(3, 31, m);
    CHECK(m.key_compares == 10);
    CHECK(m.rotations == 6);
    CHECK(m.node_allocs == 3);

    heritage::TreeMetrics fresh;
    t.insert(1, 11, fresh);
    CHECK(fresh.key_compares == 3);
    CHECK(fresh.rotations == 2);
    CHECK(fresh.node_allocs == 0);
    CHECK(fresh.max_depth == 3);
    CHECK(fresh.peak_aux_bytes == 0);
}

void test_metrics() {
    counts_by_hand();
}
