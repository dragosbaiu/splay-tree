#pragma once

#include <cstddef>

#include "ADS_metrics.hpp"

struct Node {
    int key{0};
    int value{0};
    Node* left{nullptr};
    Node* right{nullptr};
    Node* parent{nullptr};
};

class SearchTree {
    friend struct TreeInspector;

public:
    SearchTree() = default;
    ~SearchTree();

    SearchTree(const SearchTree&) = delete;
    SearchTree& operator=(const SearchTree&) = delete;

    void insert(int key, int val, heritage::TreeMetrics& m);
    bool find(int key, int& out, heritage::TreeMetrics& m) const;
    void inorder(int* out_buf, std::size_t cap) const;
    void clear() noexcept;

private:
    void rotate(Node* x, heritage::TreeMetrics& m) const;
    void splay(Node* x, heritage::TreeMetrics& m) const;

    mutable Node* root{nullptr}; //mut bcs find is const, but splaying can change root
};
