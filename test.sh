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

./huff compress README.md "$dir/full.huff" > /dev/null
head -c 2100 "$dir/full.huff" > "$dir/truncated.huff"
head -c 3000 /dev/zero | tr '\0' '\377' > "$dir/junk.huff"
head -c 100 "$dir/full.huff" > "$dir/short.huff"

for f in truncated junk short; do
    timeout 5 ./huff decompress "$dir/$f.huff" "$dir/$f.out" > /dev/null 2>&1
    if [ $? -eq 1 ] && [ ! -e "$dir/$f.out" ]; then
        echo "pass  $f rejected"
    else
        echo "FAIL  $f not rejected"
        failed=1
    fi
done

exit $failed
