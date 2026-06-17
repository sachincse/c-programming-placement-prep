#!/usr/bin/env bash
# Compile every C program under src/ with strict warnings.
# Usage:  bash scripts/compile_all.sh
# Exit code is non-zero if any file fails to compile.

set -u
cd "$(dirname "$0")/.." || exit 1

CC="${CC:-gcc}"
FLAGS="-std=c11 -Wall -Wextra"

total=0
fail=0
failed_files=""

while IFS= read -r -d '' file; do
  total=$((total + 1))
  out="${file%.c}.out"
  if "$CC" $FLAGS -o "$out" "$file" -lm 2> /tmp/cc_err.txt; then
    printf "  OK   %s\n" "$file"
    rm -f "$out"
  else
    printf "  FAIL %s\n" "$file"
    sed 's/^/        /' /tmp/cc_err.txt
    fail=$((fail + 1))
    failed_files="$failed_files\n  $file"
  fi
done < <(find src -name '*.c' -print0 | sort -z)

echo "---------------------------------------------"
echo "Compiled $total file(s); $fail failed."
if [ "$fail" -ne 0 ]; then
  printf "Failed files:%b\n" "$failed_files"
  exit 1
fi
echo "All programs compiled cleanly. ✅"
