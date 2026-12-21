#pragma once

#include <array>
#include <cstdint>
#include <vector>

using FreqTable = std::array<uint64_t, 256>;

FreqTable count_frequencies(const std::vector<uint8_t>& data);
