#!/bin/bash
# Test the supplied writer independently of the student's program.
set -eu
dir=$(mktemp -d)
trap 'rm -f "$dir/tower" "$dir/out"; rmdir "$dir"' EXIT
./granny.sh "$dir/tower" 1 &
writer=$!
for i in {1..100}; do
    if [[ -p "$dir/tower" ]]; then break; fi
    sleep 0.02
done
test -p "$dir/tower"
cat "$dir/tower" > "$dir/out"
wait "$writer"
grep -Eq '^[0-9]{2}:.+' "$dir/out"
test ! -e "$dir/tower"
echo "FIFO writer and cleanup passed."
