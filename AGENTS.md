# AGENTS.md

- Tests need a MicroPython with svgio in it, built from v1.29.0 with `USER_C_MODULES=<this folder>` ([README](README.md#build-it-into-firmware)). Run `tests/test_svgio.py --out DIR` and `tests/test_svgio_angle.py --out DIR` with `-X heapsize=32M`, then `python3 tests/check_svgio_references.py DIR` and `python3 tests/check_svgio_angle.py DIR` (need numpy, Pillow and resvg-py).
- `tests/check_svgio_references.py` compares against the PNGs in `tests/references/`. Regenerate them with `tests/make_references.py` only when a case or an SVG changes, never to make a failing render pass.
- A folder named `svgio` in the current directory imports as an empty package, so run tests from somewhere that has none.
- `src/mod_svgio.c` is both the firmware binding and the native module's: keep the module tables that only firmware uses under `#if !MICROPY_ENABLE_DYNRUNTIME`, and see the [kit's traps](https://github.com/PyDevices/micropython-natmod) before adding statics.
- The LVGL decoder (`src/lvgl_decoder.c`) builds only when `USER_C_MODULES` also names omnipython-lvgl's `ports/micropython`; `micropython.mk` and `micropython.cmake` both detect it, so change them together.
- `third_party/nanosvg/` is patched: list any change in its `ORIGIN.txt`.
- The native build needs `MPY_DIR`, pyelftools and `ar`; `NATMOD_KIT_REF` in `natmod/Makefile` pins the kit.
- On a board, a frozen `svgio` wins over `/lib` on MicroPython.
- Releases are tagged `vX.Y.Z` and each new one is marked latest.
- Examples follow one style. Start a file under `examples/` with the three REUSE licence lines, then a docstring: a one-line imperative summary, a short paragraph on what it shows, then `Needs:`, `Run it:` and `Tested on:` in that order, naming only where it ran. Put settings under `# Change these to match your setup.` and a full-sentence comment above each step. Leave out issue numbers, bench port names and session history. A style-only rewrite never changes behaviour.
