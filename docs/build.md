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

## Nokia ARM build

Run the font and `sim` build above first to generate the shared files. On
Debian 12 install `gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-dev`.
The first build used GCC 12.2.1 for Cortex-A7, Thumb, soft float. No phone
files are needed to build. The driver archive is pinned by revision and
SHA-256 in `tools/handheld.py`. If the generated files already exist, build
all five physical targets without running a simulator or tests:

```
python3 tools/handheld.py all
```

`build/handheld/botam-devices.zip` contains one named image per TA number,
the manifest and device notes. To build one model, use the filename without
`.bin` as the argument. TA-1543 remains the default at `build/handheld/`;
other boards have their own directories there. The build enforces the code
and heap limits, RAM layout and excluded symbols. All images remain untested
on hardware. The following commands include the optional host tests:

```
python3 tools/handheld.py
python3 tools/handheld.py sim
sh tools/build.sh test
UBSAN_OPTIONS=halt_on_error=1 python3 tools/handheld.py test
```

The first command writes `botam.elf`, `botam.map`, `symbols.txt` and the
fixed-address `botam.bin` under `build/handheld/`. It checks the ARM header,
load address, sections, allocator, budgets and symbols. The other commands
exercise the port against host fixtures, including the sanitizer build.
Keep binaries local. Read the [TA-1543 test and recovery guide](../ports/handheld/README.md)
before connecting a phone. Untested on hardware.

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
Contacts or Enter, 9, 1 for About. The two incoming events can also be used in
a headless scenario: `[0,"ring","known"]` or `[0,"ring","unknown"]`. Both end
after eight seconds. Choosing a size resets the simulated phone, including
drafts and learned words.

From Home, press 7 2 4 for Rahim, Saima and a number containing 724. The
sample directory searches the start of each word using Latin keypad spellings
in both languages, then digits anywhere in the number. Use Down and Q to open
a match, Enter to simulate calling it, E to delete a digit or Esc to go Home.

Hold `*` or choose **Read aloud** below the phone. The browser needs a voice
it reports as local for the language selected on the simulated phone. If none
is available, the page explains why. Any phone key stops playback. In Menu
you hear the selected tile. In an open message you hear the whole sample,
including the warning for the scam example. PIN and unlock screens are excluded.

## Clock, Tools and Settings

- Enter, 6 opens Music. Enter, 7 opens Clock. On an alarm, 0 advances the
  hour and Left or Right changes minutes. Centre saves. When it rings, Centre
  stops it and another short press snoozes for ten minutes. Time starts at
  10:42 on the sample day. Keep the browser open. The alarm is silent.
- Enter, 8 opens Tools. Use Up and Down to reach other pages of a list;
  digits select the rows you see. Voice notes, hotspot and radio are mock
  controls. The calculator adds and subtracts. Notes holds one short draft.
- Enter, 9 opens Settings. The first item is About. Use its left softkey for
  licences. Up from the first item opens the last row, First setup. The
  language choice also sets input for empty messages. The demo lock is an
  extra Open prompt and provides no security.
- Hold 5 for three seconds outside calls and text or number entry. Cancel
  with E during the countdown. This cannot contact anyone. A storm covers
  the call, alarm or SOS. Enter dismisses it. In Messages press # to reread.

## Web and languages

Enter, 4, 1 opens an offline sample. Choose a simulated server to see the
Padma Bridge page. Use the arrows to move, Enter to follow a link and Q for
text only. Enter stops loading. In the address editor, * inserts `www.` and
# inserts `.com`. Only `bridge.example` opens. Nothing goes to a server.

Enter, 9, 3 opens Language. Use Up or Down, then Enter and Esc. English and
Bangla cover the interface. Fourteen draft languages preview Home, Menu and
their softkeys in the simulator only. In Settings, move down five times for
Text size or six for Night colours. Press Enter, Right and Enter to enable.

Run `python3 tools/fonts.py` again after changing the draft scripts. It
checks the downloads and subsets Anek and Noto for the simulator. Run
`build/sim/walk` after the native build to repeat the layout checks.

## Bangla website review

For local website review run `python3 site/build.py --preview-bn --serve`
and open `http://localhost:8000/botam/bn/`. This writes `build/review/`,
separate from the Pages output. The owner approved publication before native
review. `publish` in `data/site/bn.json` records that choice separately from
`reviewed`. English is the default and `/bn/` opens Bangla.

## Quiet and routines

Hold # at Home, then Enter. Starting at 10:42, Home shows Silent to 11:42.
Hold # again or use the right softkey to return to Ring. Hold 2 for Money
unless you changed that quick key. All six alternatives to Ring have an end.

Enter, 8, 2 opens Routines. All eleven start off. Open one, use Left or
Right to change the days and Q to toggle. The two SMS examples require a
second confirmation. The simulator cannot send texts. Q on the list pauses
or resumes all. The example date is a Friday. Prayer, loss of charging and
stopping the alarm can demonstrate their matching routines. The other
eight are editable previews. Up from the first Tools row reaches the run
log; Up again reaches Next steps. The eight-second offers include playing
a voice note later and setting a reminder from the second sample message.

## Messages, Money and Bangla typing

From Home, Enter then 2 opens Messages. Use Q then 1 for a draft. Enter then 5
from Home opens pretend bKash. Use made-up digits only. The PIN screen counts
presses and draws dots. No phone network, message submission or money service
is connected. The native simulator still shows silent reading marks.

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
