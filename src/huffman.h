#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

using FreqTable = std::array<uint64_t, 256>;
using CodeTable = std::array<std::string, 256>;

struct Node {
    uint64_t freq;
    uint8_t byte;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

FreqTable count_frequencies(const std::vector<uint8_t>& data);
std::unique_ptr<Node> build_tree(const FreqTable& freq);
CodeTable build_codes(const Node* root);
std::vector<uint8_t> encode(const std::vector<uint8_t>& data, const CodeTable& codes);
