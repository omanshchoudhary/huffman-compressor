#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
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

bool write_file(const fs::path& path, const std::vector<uint8_t>& header, const std::vector<uint8_t>& body) {
    std::ofstream file(path, std::ios::binary);
    if (!file) return false;
    file.write(reinterpret_cast<const char*>(header.data()), static_cast<std::streamsize>(header.size()));
    file.write(reinterpret_cast<const char*>(body.data()), static_cast<std::streamsize>(body.size()));
    return static_cast<bool>(file);
}

int compress_file(const fs::path& in, const fs::path& out) {
    auto data = read_file(in);
    if (!data) {
        std::cerr << "cannot read " << in << "\n";
        return 1;
    }

    FreqTable freq = count_frequencies(*data);
    std::unique_ptr<Node> root = build_tree(freq);
    CodeTable codes = build_codes(root.get());
    std::vector<uint8_t> bits = encode(*data, codes);

    std::vector<uint8_t> header(sizeof(FreqTable));
    std::memcpy(header.data(), freq.data(), sizeof(FreqTable));

    if (!write_file(out, header, bits)) {
        std::cerr << "cannot write " << out << "\n";
        return 1;
    }

    size_t compressed = header.size() + bits.size();
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "size     " << data->size() << " -> " << compressed << " bytes\n";
    std::cout << "entropy  " << entropy(freq) << " bits/byte\n";
    std::cout << "huffman  " << average_code_length(freq, codes) << " bits/byte\n";
    if (!data->empty()) {
        std::cout << "ratio    " << 100.0 * static_cast<double>(compressed) / static_cast<double>(data->size()) << "%\n";
    }
    return 0;
}

int decompress_file(const fs::path& in, const fs::path& out) {
    auto data = read_file(in);
    if (!data) {
        std::cerr << "cannot read " << in << "\n";
        return 1;
    }
    if (data->size() < sizeof(FreqTable)) {
        std::cerr << in << " is not a huff file\n";
        return 1;
    }

    FreqTable freq;
    std::memcpy(freq.data(), data->data(), sizeof(FreqTable));

    uint64_t total = 0;
    for (uint64_t f : freq) total += f;

    std::unique_ptr<Node> root = build_tree(freq);
    CodeTable codes = build_codes(root.get());
    auto original = decode(*data, sizeof(FreqTable), codes, total);
    if (!original) {
        std::cerr << in << " is corrupt\n";
        return 1;
    }

    if (!write_file(out, {}, *original)) {
        std::cerr << "cannot write " << out << "\n";
        return 1;
    }

    std::cout << data->size() << " -> " << original->size() << " bytes\n";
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
