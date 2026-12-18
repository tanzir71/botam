#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
set -eu
case "${1:-sim}" in
    wasm) export EMSCRIPTEN="${EMSCRIPTEN:-/usr/share/emscripten}" ;;
    sim|test) ;;
    *) exit 2 ;;
esac
target=${1:-sim}
python3 tools/tokens.py
python3 tools/wordlist.py
python3 tools/icons.py
cmake --preset "$target"
cmake --build --preset "$target" --parallel 3
if [ "$target" = wasm ]; then
    wc -c build/wasm/*.wasm
else
    ctest --test-dir "build/$target" --output-on-failure
fi
