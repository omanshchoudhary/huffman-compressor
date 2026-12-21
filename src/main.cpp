#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "huffman.h"

namespace fs = std::filesystem;

std::optional<std::vector<uint8_t>> read_file(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return std::nullopt;

    std::error_code ec;
    auto size = fs::file_size(path, ec);
    if (ec) return std::nullopt;

    std::vector<uint8_t> data(size);
    file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size));
    if (!file && size > 0) return std::nullopt;

    return data;
}

int compress_file(const fs::path& in, const fs::path& out) {
    auto data = read_file(in);
    if (!data) {
        std::cerr << "cannot read " << in << "\n";
        return 1;
    }

    FreqTable freq = count_frequencies(*data);
    for (int b = 0; b < 256; b++) {
        if (freq[b] > 0) std::cout << b << ": " << freq[b] << "\n";
    }

    std::cout << "read " << data->size() << " bytes from " << in << " -> " << out << "\n";
    return 0;
}

int decompress_file(const fs::path& in, const fs::path& out) {
    std::cout << "decompress " << in << " -> " << out << "\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "usage: huff compress|decompress <input> <output>\n";
        return 1;
    }

    std::string mode = argv[1];
    if (mode == "compress") return compress_file(argv[2], argv[3]);
    if (mode == "decompress") return decompress_file(argv[2], argv[3]);

    std::cerr << "unknown mode: " << mode << "\n";
    return 1;
}
