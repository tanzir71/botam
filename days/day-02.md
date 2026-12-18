# Day 2: Home and the menu, drawn by the real core

| | |
|---|---|
| Milestone | M0 Walking skeleton |
| Live at the end | A development page at `try/` that is not linked yet: press keys and move through Home and the menu |
| Needs from the owner | Nothing |
| Cards | T001, T002, T003, T004, T005, T006 |

The first C. Aim for one path that works from `port.h` to pixels, then widen it. Look at `spike/text-proof/` first, because it already draws Bangla.

## Order

1. **T001.** One build for a test program on the computer and one for WebAssembly. Actions builds both.
2. **T002.** Text: Latin and Bangla only. Push.
3. **T003.** The six drawing parts, icons and tokens as C headers.
4. **T004.** Layout, theme, focus and keys, with `keys.json` and `layout.json` passing. Push.
5. **T005.** The simulator port: a program with no window that takes a scenario and writes a PNG, and the WebAssembly one. No desktop window today.
6. **T006.** Home and Menu at both sizes. Put the page in the site, unlinked, with `noindex`. Push.

## Light checks

- Checker, port tests, and the fixtures for keys, layout and theme
- Home and Menu beside their PNG at both sizes, looked at once
- Size of the WebAssembly file, and of `core/` built for ARM if the compiler is at hand

## Not today

- Windows and macOS builds in Actions, MSVC, fuzzing, golden images
- Hindi, Urdu, Thai and the rest. They come on Day 6
- The SDL window

## If time runs short, drop in this order

1. The ARM size report
2. 176x220 and the other sizes
3. The small phone body on the page. The small screen itself stays

## End of the day

Follow "Ending a day" in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
