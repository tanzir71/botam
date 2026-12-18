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
after eight seconds. The dial suggestions are fixed samples. Choosing a size
resets the simulated phone, including drafts and learned words.

## Messages, Money and Bangla typing

From Home, Enter then 2 opens Messages. Use Q then 1 for a draft. Enter then 5
from Home opens pretend bKash. Use made-up digits only. The PIN screen counts
presses and draws dots. No phone network, message submission or money service
is connected. Reading marks are silent. Hold * on a message to toggle them.

The build runs `python3 tools/wordlist.py`. On first use it fetches the pinned
FrequencyWords Bangla list into `build/`, checks its SHA-256, normalizes and
combines entries, filters and ranks them. Keep `bn-credit.txt` with `bn.words`
(CC BY-SA 4.0). Each byte indexes one Bangla token from `tools/sounds.py`;
the high bit ends a word. The program and word pack are separate. Run native
commands from the checkout so they can find `build/bn.words`. The browser
checks the pack digest before use. With no list, Spell it still works.

In a new English draft, press # to switch to বাংলা. `264 0` gives আমি and a
space. Press `2273`, Right three times, then Enter for বাসে. Press 1 for ।,
0 for a space, hold 8 for ৮. `829`, Right twice, Enter, 0, then `7682422` and
Enter finish the sample sentence. The key sequence is in `tests/core/sim.c`.
Q then 1 toggles Spell it: tap a key repeatedly for its Latin letter, use
Left and Right for variants and Enter to learn the word. Q then 4 forgets
learned words. Press * to pick individual Bangla letters and marks. Left and
Right move one place; Up and Down move five. Enter inserts the selection.
