#!/usr/bin/env bash
# Chay tu ban sao ma nguon. Moi tep save chi duoc tao trong thu muc tam.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
game="$(cd "$here/../.." && pwd)"
tmp="$(mktemp -d)"
trap 'rm -rf -- "$tmp"' EXIT
if [[ -z "${RAYLIB_CFLAGS:-}" ]]; then RAYLIB_CFLAGS="$(pkg-config --cflags raylib egl)"; fi
if [[ -z "${RAYLIB_LIBS:-}" ]]; then RAYLIB_LIBS="$(pkg-config --libs raylib egl)"; fi
read -ra flags <<<"$RAYLIB_CFLAGS"
read -ra libs <<<"$RAYLIB_LIBS"
files=()
for f in "$game"/src/*.cpp; do
    if [[ "${f##*/}" != main.cpp ]]; then files+=("$f"); fi
done
cd "$tmp"
"${CXX:-g++}" -std=c++17 -O1 -I"$game/include" -I"$game/src" "${flags[@]}" \
    "$here/test_input_linux.cpp" "${files[@]}" "${libs[@]}" -o test_input
EGL_PLATFORM=surfaceless ./test_input
