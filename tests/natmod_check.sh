#!/bin/bash
# svgio's tests against a native .mpy on a stock Unix port: the API test and
# the turned renders, both checked against resvg, the example, and the LVGL
# decoder calls on a build without LVGL. MICROPYTHON is the port and
# NATMOD_RUN the folder holding svgio.mpy; the release workflow sets both.
set -euo pipefail
export MICROPYPATH="$NATMOD_RUN"
mkdir -p "$NATMOD_RUN/out" "$NATMOD_RUN/angle"
timeout 300 "$MICROPYTHON" -X heapsize=32M tests/test_svgio.py --out "$NATMOD_RUN/out"
timeout 300 "$MICROPYTHON" -X heapsize=32M tests/test_svgio_angle.py --out "$NATMOD_RUN/angle"
timeout 120 python3 tests/check_svgio_references.py "$NATMOD_RUN/out"
timeout 120 python3 tests/check_svgio_angle.py "$NATMOD_RUN/angle"
timeout 60 "$MICROPYTHON" examples/svgio_simpletest.py
timeout 60 "$MICROPYTHON" tests/test_svgio_lvgl.py | tee "$NATMOD_RUN/lvgl.out"
grep -q 'register_lvgl_decoder() -> RuntimeError' "$NATMOD_RUN/lvgl.out"
grep -q 'lvgl_decoders() == ()' "$NATMOD_RUN/lvgl.out"
grep -q '^SKIP' "$NATMOD_RUN/lvgl.out"
