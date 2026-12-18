# Building the simulator

On Debian 12 or Ubuntu 24.04 install `cmake ninja-build g++ emscripten
python3-fonttools python3-cairosvg python3-pil libxcb1-dev ca-certificates`.
The Python packages are build tools only. From the checkout:

```
python3 tools/fonts.py
sh tools/build.sh sim
sh tools/build.sh wasm
```

The first command verifies cached downloads too. For an SDK install, set
`EMSCRIPTEN` to the directory containing `cmake/Modules/Platform/Emscripten.cmake`.
For the native address and undefined behaviour checks use `sh tools/build.sh test`.
