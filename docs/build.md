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

## Run Home and Menu

```
build/sim/botam-sim --scenario tests/scenarios/home.json --shot build/home.png
build/sim/botam-sim --scenario tests/scenarios/menu.json --size 128x160 --shot build/menu.png
python3 site/build.py --require-try --serve
```

The headless launcher accepts `{"events":[[0,"down","centre"],[90,"up","centre"]]}`.
Times are monotonic milliseconds. Key names are the names in `design/site/phone-keys.json`
plus `up`, `down`, `left`, `right` and `centre`. The Python launcher decodes JSON and
encodes PNG. `bt_native` draws every pixel in C, through the simulator's display port.
The default size is 240x320.

Open `http://localhost:8000/botam/try/` after the WebAssembly build. Press Enter, use
the arrows, then E to go back. The browser forwards key down/up events to the same
core. Home has a fixed sample date and notifications. Try C for Calls, E for
Contacts or Enter then 9 for About. The two incoming events can also be used in
a headless scenario: `[0,"ring","known"]` or `[0,"ring","unknown"]`. Both end
after eight seconds. The dial suggestions are fixed samples. Other apps show
their names only. Choosing a size resets the simulated phone.
The simulator never connects to a phone network.
