#pragma once

#include <cstddef>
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

class BitReader {
public:
    BitReader(const std::vector<uint8_t>& bytes, size_t start) : bytes(bytes), pos(start) {}

    bool at_end() const {
        return pos >= bytes.size();
    }

    bool read_bit() {
        if (at_end()) return false;
        bool bit = (bytes[pos] >> (7 - count)) & 1;
        count++;
        if (count == 8) {
            count = 0;
            pos++;
        }
        return bit;
    }

private:
    const std::vector<uint8_t>& bytes;
    size_t pos;
    int count = 0;
};
