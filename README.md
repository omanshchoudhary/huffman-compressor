# Huffman Compressor

Compresses a file with Huffman coding and decompresses it back to the exact original bytes. Frequent bytes get short bit codes and rare bytes get long ones, so the total number of bits shrinks.

## Implementation

- **Frequency count:** One pass over the input fills a 256-entry table, using each byte value directly as its index.
- **Tree:** A min-heap of nodes ordered by frequency. The two least frequent nodes are merged under a new parent until one root remains. Children are owned by `std::unique_ptr`, so the tree frees itself.
- **Codes:** Each byte's code is its path from the root, with left as 0 and right as 1. Every byte sits at a leaf, so no code is a prefix of another and the bit stream needs no separators.
- **Bit packing:** Codes are written one bit at a time into bytes, and the last byte is padded with zeros.
- **File format:** A 2048-byte header holds the frequency table, followed by the packed bits. The decoder rebuilds the same tree from the table and sums the frequencies to get the original byte count, which tells it to stop before the padding.
- **Decoding:** The decoder rebuilds the code table, then reads bits one at a time into a growing prefix. As soon as the prefix matches a code, it emits that byte and starts a new prefix. Because the codes are prefix-free, the first match is always correct.

## Build and run

Requires a C++17 compiler and GNU Make.

```bash
make
./huff compress   input.txt  input.huff
./huff decompress input.huff output.txt
cmp input.txt output.txt
```

`cmp` prints nothing when the round trip is byte-for-byte identical. Use `make clean` to remove the generated executable.

`./test.sh` round-trips an empty file, single-symbol files, text, a binary and random bytes, and fails if any output differs from its input. It also checks that truncated and junk `.huff` files are rejected.

## Example results

`compress` reports the entropy of the input, the average Huffman code length, and the compressed size as a percentage of the original:

```text
file                 size   compressed   entropy   huffman   ratio
GPL-3 license text  35149        22300     4.573     4.609   63.4%
huff executable     53168        36695     5.153     5.213   69.0%
random bytes       200000       202048     7.999     8.000  101.0%
```

Entropy is the lower bound in bits per byte for any code that encodes one byte at a time, and Huffman stays within 0.06 bits of it. The ratio sits above `huffman / 8` because of the 2048-byte frequency table in the header. Random bytes have no pattern to exploit, so they grow by the size of the header.

## Edge cases

- **Empty file:** compresses and decompresses to an empty file.
- **One distinct byte**, such as `aaaa`: the tree is a single leaf whose path is empty, so that byte is given a 1-bit code.
- **Binary files:** input is read as raw bytes in binary mode, so any file round-trips, not just text.

## Limitations

The whole input is read into memory, so very large files are not streamed. The header stores the full frequency table rather than canonical code lengths, which makes it larger than necessary for small files.

## License

Released under the [MIT License](LICENSE). Part of [square-one](https://github.com/omanshchoudhary/square-one), a collection of systems and CS projects.
