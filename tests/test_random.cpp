#include <iostream>
#include <map>
#include <random>
#include <vector>

#include "test_framework.hpp"
#include "tree_inspector.hpp"

static bool same_keys(const SearchTree& t, const std::map<int, int>& ref) {
    std::vector<int> keys(ref.size());
    t.inorder(keys.data(), keys.size());
    std::size_t i = 0;
    for (const auto& entry : ref) {
        if (keys[i++] != entry.first) {
            return false;
        }
    }
    return true;
}

static void run_seed(unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> key_dist(-200, 200);
    std::bernoulli_distribution do_insert(0.5);

    SearchTree t;
    std::map<int, int> ref;
    heritage::TreeMetrics m;
    const int before = failures;

    for (int op = 0; op < 5000 && failures == before; ++op) {
        const int key = key_dist(rng);

        if (do_insert(rng)) {
            t.insert(key, op, m);
            ref[key] = op;
            CHECK(TreeInspector::root(t)->key == key);
        } else {
            int out = -1;
            const bool found = t.find(key, out, m);
            const auto it = ref.find(key);
            CHECK(found == (it != ref.end()));
            CHECK(out == (it != ref.end() ? it->second : -1));
        }

        CHECK(TreeInspector::valid(t, ref.size()));
        CHECK(same_keys(t, ref));
    }

    if (failures != before) {
        std::cerr << "random test failed with seed " << seed << "\n";
    }
}

void test_random() {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        run_seed(seed);
    }
}
