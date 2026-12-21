#include "huffman.h"

FreqTable count_frequencies(const std::vector<uint8_t>& data) {
    FreqTable freq{};
    for (uint8_t b : data) freq[b]++;
    return freq;
}
