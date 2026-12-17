#!/usr/bin/env bash
set -euo pipefail

tests_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
build_dir="$(mktemp -d "${tests_dir}/.build.XXXXXXXX")"
trap 'rm -f -- "${build_dir}/voice_core_test" && rmdir -- "${build_dir}"' EXIT

compiler_flags=(-std=c++17 -Wall -Wextra -Wpedantic -Werror)
if [[ "${VOICE_CORE_SANITIZE:-0}" == 1 ]]; then
    compiler_flags+=(-g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-pie -no-pie)
fi
"${CXX:-c++}" "${compiler_flags[@]}" "${tests_dir}/voice_core_test.cpp" -o "${build_dir}/voice_core_test"
"${build_dir}/voice_core_test"
