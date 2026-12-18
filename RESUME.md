# Where things stand

| | |
|---|---|
| Last worked on | 19 December 2026 |
| Last finished day | Day 6. Offline Web, text sizes, night, language previews, screen walk and hidden Bangla site. Untested on hardware |
| Next | [Day 7: Nokia ARM build](days/day-07.md). Start only on the next instruction |
| Started at | Day 6, 2026-12-18 23:24:11 +06:00 |
| Live site | [Overview](https://tanzir71.github.io/botam/) · [Try it](https://tanzir71.github.io/botam/try/) · [Road](https://tanzir71.github.io/botam/road/) |
| Repository | [tanzir71/botam](https://github.com/tanzir71/botam), public. Push straight to `main`. Pages uses Actions |

## Continue from here

- Read [AGENTS.md](AGENTS.md), [PLAN.md](PLAN.md) and the day file. Record the new start time.
- Owner priority: build actual Nokia software next. T030 then T031, provisionally Nokia 110 4G TA-1543. Cross-compile the existing core and handheld adapters for RAM. No flash writes, no bypasses, no device files in Git. Check code and heap on the first build. Only the owner tests hardware. Smart features moved to Days 8–10; ESP32 optional.
- `status.json` stays at `browser`. Enter, 4, 1 opens the Web sample. Enter, 9, 3 selects the language. English and Bangla cover the UI. Other languages preview Home and Menu only. Exclude `preview_fonts.c` and the simulator draft tables from phone builds. [Controls](docs/build.md#web-and-languages).
- In `core/src/apps/`, `home.c` routes screens, `day.c` handles timers, `safety.c` puts storm warnings above calls and SOS, and `flow.c` previews modes and routines. `ports/sim/sim.c` and `site/try/keys.js` connect the buttons. Keep the safety and PIN tests in `tests/core/sim.c`. No real network, audio, locks or persistence. T028 owns the full routine engine.
- [Build guide](docs/build.md): use Debian or Ubuntu with CMake and Emscripten. Windows has Docker but no native compiler on PATH. Build the WebAssembly target before `py -3 site/build.py --require-try --serve`. Local URL: `http://localhost:8000/botam/try/`.
- Keep checks brief. Run the required handover, public, safety and touched-part tests; show summaries and failures. [Day 6 results](PROGRESS.md#day-6-checks) and [deferred tests](docs/10-tests.md).

## Owner only

| What | When |
|---|---|
| Run `py -3 site/build.py --preview-bn --serve`, open `http://localhost:8000/botam/bn/`, review `data/site/bn.json` and `data/strings/bn.json`. Only the owner sets `reviewed` true. | When available |
| Review the [typing demo](docs/16-launch.md#day-4-typing-demo) and word suggestions. The automated filters may miss names or offensive words. | Before sharing or shipping |
| Decide whether to use the [Show HN draft](docs/16-launch.md#show-hn) or [maker letter and five companies](docs/16-launch.md#a-letter-to-a-maker). Record decisions and replies in `PROGRESS.md` | Optional. Nothing sent |
| Set Settings → Social preview to `design/site/link-previews/overview.png` | After Day 1 |
| Check the signed-in issue forms and chat preview. Read the Bangla draft before using it. [Launch drafts](docs/16-launch.md) remain unsent | Before sharing |
| Choose a private address for makers. The site uses tanziro.com until then | Any time |
| Say yes or no to the hobby board, D33 in [docs/01-decisions.md](docs/01-decisions.md) | Before Day 10 |
| Write to Quectel about the licence (T040). The answer takes time | Any time before Day 12 |
| Confirm the TA number and test the RAM build on your own Nokia when ready | Before claiming a hardware result |

## Questions from outside

No issues, pull requests or comments at handover. No outreach or posts.
