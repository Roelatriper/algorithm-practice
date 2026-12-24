#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 1 ]]; then
  echo "用法: ./scripts/build.sh <source.cpp|source.c>" >&2
  exit 2
fi

source_file="$1"
if [[ ! -f "$source_file" ]]; then
  echo "找不到源文件: $source_file" >&2
  exit 2
fi

repo_root="$(git rev-parse --show-toplevel 2>/dev/null || pwd)"
build_dir="$repo_root/.build"
file_name="$(basename "$source_file")"
base_name="${file_name%.*}"
ext="${file_name##*.}"
output_file="$build_dir/$base_name"

mkdir -p "$build_dir"

if [[ "$ext" == "c" ]]; then
  compiler="${CC:-cc}"
  echo "编译器: $compiler (C99)" >&2
  "$compiler" \
    -std=c99 \
    -Wall \
    -Wextra \
    -Wpedantic \
    -O2 \
    "$source_file" \
    -o "$output_file"
else
  compiler="${CXX:-c++}"
  echo "编译器: $compiler (C++17)" >&2
  "$compiler" \
    -std=c++17 \
    -Wall \
    -Wextra \
    -Wpedantic \
    -O2 \
    "$source_file" \
    -o "$output_file"
fi

echo "$output_file"
