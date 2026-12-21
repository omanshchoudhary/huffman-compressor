#include "huffman.h"

#include "bitio.h"

#include <queue>
#include <unordered_map>

FreqTable count_frequencies(const std::vector<uint8_t>& data) {
    FreqTable freq{};
    for (uint8_t b : data) freq[b]++;
    return freq;
}

struct Heavier {
    bool operator()(const Node* a, const Node* b) const {
        return a->freq > b->freq;
    }
};

std::unique_ptr<Node> build_tree(const FreqTable& freq) {
    std::priority_queue<Node*, std::vector<Node*>, Heavier> pq;

    for (int b = 0; b < 256; b++) {
        if (freq[b] > 0) pq.push(new Node{freq[b], static_cast<uint8_t>(b), nullptr, nullptr});
    }
    if (pq.empty()) return nullptr;

    while (pq.size() != 1) {
        Node* left = pq.top();
        pq.pop();
        Node* right = pq.top();
        pq.pop();

        Node* parent = new Node{left->freq + right->freq, 0, nullptr, nullptr};
        parent->left.reset(left);
        parent->right.reset(right);
        pq.push(parent);
    }

    return std::unique_ptr<Node>(pq.top());
}

static void assign_codes(const Node* node, const std::string& path, CodeTable& codes) {
    if (!node->left) {
        codes[node->byte] = path;
        return;
    }
    assign_codes(node->left.get(), path + "0", codes);
    assign_codes(node->right.get(), path + "1", codes);
}

CodeTable build_codes(const Node* root) {
    CodeTable codes{};
    if (!root) return codes;

    if (!root->left) {
        codes[root->byte] = "0";
        return codes;
    }

    assign_codes(root, "", codes);
    return codes;
}

std::vector<uint8_t> encode(const std::vector<uint8_t>& data, const CodeTable& codes) {
    BitWriter writer;
    for (uint8_t b : data) {
        for (char c : codes[b]) writer.write_bit(c == '1');
    }
    return writer.finish();
}

std::vector<uint8_t> decode(const std::vector<uint8_t>& bytes, size_t start, const CodeTable& codes, uint64_t total) {
    std::unordered_map<std::string, uint8_t> lookup;
    for (int b = 0; b < 256; b++) {
        if (!codes[b].empty()) lookup[codes[b]] = static_cast<uint8_t>(b);
    }

    std::vector<uint8_t> out;
    BitReader reader(bytes, start);
    std::string current;
    while (out.size() < total) {
        current += reader.read_bit() ? '1' : '0';
        auto match = lookup.find(current);
        if (match != lookup.end()) {
            out.push_back(match->second);
            current.clear();
        }
    }
    return out;
}
