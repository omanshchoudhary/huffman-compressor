#pragma once

#include <cstdint>
#include <vector>

class BitWriter {
public:
    void write_bit(bool bit) {
        buffer = static_cast<uint8_t>((buffer << 1) | bit);
        count++;
        if (count == 8) {
            out.push_back(buffer);
            buffer = 0;
            count = 0;
        }
    }

    std::vector<uint8_t> finish() {
        while (count != 0) write_bit(false);
        return out;
    }

private:
    std::vector<uint8_t> out;
    uint8_t buffer = 0;
    int count = 0;
};
