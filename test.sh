#!/usr/bin/env bash
set -u

make -s || exit 1

dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT

: > "$dir/empty"
printf 'a' > "$dir/one-byte"
printf 'aaaaaaaa' > "$dir/one-symbol"
printf 'abracadabra' > "$dir/abracadabra"
cp README.md "$dir/text"
cp huff "$dir/binary"
head -c 100000 /dev/urandom > "$dir/random"

failed=0
for f in empty one-byte one-symbol abracadabra text binary random; do
    ./huff compress "$dir/$f" "$dir/$f.huff" > /dev/null
    ./huff decompress "$dir/$f.huff" "$dir/$f.out" > /dev/null
    if cmp -s "$dir/$f" "$dir/$f.out"; then
        echo "pass  $f"
    else
        echo "FAIL  $f"
        failed=1
    fi
done

exit $failed
