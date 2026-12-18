# Where things stand

| | |
|---|---|
| Last worked on | 19 December 2026 |
| Last finished day | Day 7. First Nokia ARM image and host port test. Untested on hardware. English and Bangla websites live |
| Next | [Day 8: storage, smart dial, Guard and Money](days/day-08.md). Start only on the next instruction |
| Started at | Day 7, 2026-12-19 00:03:32 +06:00 |
| Live site | [Overview](https://tanzir71.github.io/botam/) · [Try it](https://tanzir71.github.io/botam/try/) · [Road](https://tanzir71.github.io/botam/road/) |
| Repository | [tanzir71/botam](https://github.com/tanzir71/botam), public. Push straight to `main`. Pages uses Actions |

## Continue from here

- Read [AGENTS.md](AGENTS.md), [PLAN.md](PLAN.md) and the day file. Record the new start time.
- Day 8: T020 storage first, then T021–T023. Use the existing reference logic and fixtures. Keep private data out of logs. Keep drafts, numbers and PINs out of test reports. No live network or SIM.
- [ARM build](docs/build.md#nokia-arm-build): `python3 tools/handheld.py` produces `build/handheld/botam.bin` locally for the provisional Nokia 110 4G TA-1543. Run with `sim` and `test` for the host fixtures. Keep maps and binaries local, check budgets every build. Only the owner runs the [device and recovery test](ports/handheld/README.md).
- `status.json` stays at `browser`. Enter, 4, 1 opens the Web sample. Enter, 9, 3 selects the language. English and Bangla cover the UI. Other languages preview Home and Menu only. Exclude `preview_fonts.c` and the simulator draft tables from phone builds. [Controls](docs/build.md#web-and-languages).
- In `core/src/apps/`, `home.c` routes screens, `day.c` handles timers, `safety.c` puts storm warnings above calls and SOS, and `flow.c` previews modes and routines. `ports/sim/sim.c` and `site/try/keys.js` connect the buttons. Keep the safety and PIN tests in `tests/core/sim.c`. No real network, audio, locks or persistence. T028 owns the full routine engine.
- [Build guide](docs/build.md): use Debian or Ubuntu with CMake and Emscripten. Windows has Docker but no native compiler on PATH. Build the WebAssembly target before `py -3 site/build.py --require-try --serve`. Local URL: `http://localhost:8000/botam/try/`.
- Keep checks brief. Run the required handover, public, safety and touched-part tests; show summaries and failures. [Day 7 results](PROGRESS.md#day-7-checks) and [deferred tests](docs/10-tests.md).

## Owner only

| What | When |
|---|---|
| Bangla publication approved separately from language review. English stays default and the switch is available worldwide. | Native review optional |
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
