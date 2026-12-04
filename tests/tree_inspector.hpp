#pragma once

#include <cstddef>
#include <vector>

#include "SearchTree.hpp"

struct TreeInspector {
    static const Node* root(const SearchTree& t) { return t.root; }
    static Node*& root_slot(SearchTree& t) { return t.root; }

    static bool valid(const SearchTree& t, std::size_t expected_size) {
        struct Item {
            const Node* node;
            long long low;
            long long high;
        };

        if (t.root == nullptr) {
            return expected_size == 0;
        }
        if (t.root->parent != nullptr) {
            return false;
        }

        std::vector<Item> stack{{t.root, -3000000000LL, 3000000000LL}};
        std::size_t count = 0;

        while (!stack.empty()) {
            const Item it = stack.back();
            stack.pop_back();
            const Node* n = it.node;
            ++count;

            if (n->key <= it.low || n->key >= it.high) {
                return false;
            }
            if (n->left != nullptr) {
                if (n->left->parent != n) {
                    return false;
                }
                stack.push_back({n->left, it.low, n->key});
            }
            if (n->right != nullptr) {
                if (n->right->parent != n) {
                    return false;
                }
                stack.push_back({n->right, n->key, it.high});
            }
        }
        return count == expected_size;
    }
};
