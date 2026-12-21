#include "huffman.h"

#include <algorithm>
#include <utility>

FreqTable count_frequencies(const std::vector<uint8_t>& data) {
    FreqTable freq{};
    for (uint8_t b : data) freq[b]++;
    return freq;
}

namespace {

bool heavier(const std::unique_ptr<Node>& a, const std::unique_ptr<Node>& b) {
    return a->freq > b->freq;
}

std::unique_ptr<Node> pop_smallest(std::vector<std::unique_ptr<Node>>& heap) {
    std::pop_heap(heap.begin(), heap.end(), heavier);
    std::unique_ptr<Node> node = std::move(heap.back());
    heap.pop_back();
    return node;
}

void assign_codes(const Node* node, std::string& path, CodeTable& codes) {
    if (!node->left) {
        codes[node->byte] = path;
        return;
    }

    path.push_back('0');
    assign_codes(node->left.get(), path, codes);
    path.back() = '1';
    assign_codes(node->right.get(), path, codes);
    path.pop_back();
}

}

std::unique_ptr<Node> build_tree(const FreqTable& freq) {
    std::vector<std::unique_ptr<Node>> heap;
    for (int b = 0; b < 256; b++) {
        if (freq[b] == 0) continue;
        heap.push_back(std::make_unique<Node>(Node{freq[b], static_cast<uint8_t>(b), nullptr, nullptr}));
    }
    if (heap.empty()) return nullptr;

    std::make_heap(heap.begin(), heap.end(), heavier);

    while (heap.size() != 1) {
        std::unique_ptr<Node> left = pop_smallest(heap);
        std::unique_ptr<Node> right = pop_smallest(heap);
        uint64_t sum = left->freq + right->freq;
        heap.push_back(std::make_unique<Node>(Node{sum, 0, std::move(left), std::move(right)}));
        std::push_heap(heap.begin(), heap.end(), heavier);
    }

    return std::move(heap.front());
}

CodeTable build_codes(const Node* root) {
    CodeTable codes{};
    if (!root) return codes;

    if (!root->left) {
        codes[root->byte] = "0";
        return codes;
    }

    std::string path;
    assign_codes(root, path, codes);
    return codes;
}
