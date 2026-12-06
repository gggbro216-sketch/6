#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"
emcc calc_wasm.cpp calc_core.cpp calc_wasm_bindings.cpp \
  -O2 -std=c++17 \
  -sMODULARIZE=1 \
  -sEXPORT_ES6=1 \
  -sENVIRONMENT=web \
  -sEXPORTED_FUNCTIONS='["_calc_result","_free","_malloc"]' \
  -o calc.js
echo "OK: wasm/calc.js + calc.wasm"
