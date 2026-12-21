#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int compress_file(const fs::path& in, const fs::path& out) {
    std::cout << "compress " << in << " -> " << out << "\n";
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
