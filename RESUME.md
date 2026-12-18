# Where things stand

| | |
|---|---|
| Last worked on | 18 December 2026 |
| Last finished day | Day 5, T014, T015, T019. Clock, tools, settings, SOS, alerts, modes and routine previews. Untested on hardware |
| Next | [Day 6](days/day-06.md). Start only on the next instruction |
| Started at | Day 5, 2026-12-18 21:35:51 +06:00 |
| Live site | [Overview](https://tanzir71.github.io/botam/) · [Try it](https://tanzir71.github.io/botam/try/) · [Road](https://tanzir71.github.io/botam/road/) |
| Repository | [tanzir71/botam](https://github.com/tanzir71/botam), public. Push straight to `main`. Pages uses Actions |

## Continue from here

- Read [AGENTS.md](AGENTS.md), [PLAN.md](PLAN.md) and the day file. Record the new start time.
- `data/site/try.json` has seven live events. `status.json` stays at `browser`. The website translation needs owner review. Language and First setup currently select the typing language for empty drafts. Keep draft translations out of builds.
- Enter opens Menu. 4 is still a Web placeholder. 6 Music, 7 Clock, 8 Tools, 9 Settings. Press 1 in Settings for About. Hold 2 at Home for Money, hold # then Enter for one quiet hour. [Controls](docs/build.md#clock-tools-and-settings). Reload or change size to reset.
- In `core/src/apps/`, `home.c` routes screens, `day.c` handles timers, `safety.c` puts storm warnings above calls and SOS, and `flow.c` previews modes and routines. `ports/sim/sim.c` and `site/try/keys.js` connect the buttons. Keep the safety and PIN tests in `tests/core/sim.c`. No real network, audio, locks or persistence. T028 owns the full routine engine.
- [Build guide](docs/build.md): use Debian or Ubuntu with CMake and Emscripten. Windows has Docker but no native compiler on PATH. Build the WebAssembly target before `py -3 site/build.py --require-try --serve`. Local URL: `http://localhost:8000/botam/try/`.
- Before pushing run `py -3 tools/check_handover.py`, `py -3 tools/check_public.py`, `node tests/site/fit.js`, `py -3 tests/site/status.py`, native tests and the WebAssembly build. [Day 5 results](PROGRESS.md#day-5-checks) and [deferred tests](docs/10-tests.md).

## Owner only

| What | When |
|---|---|
| Read the Bangla site and strings before enabling the translation. | Day 6, when available |
| Review the [typing demo](docs/16-launch.md#day-4-typing-demo) and word suggestions. The automated filters may miss names or offensive words. | Before sharing or shipping |
| Decide whether to use the [Show HN draft](docs/16-launch.md#show-hn) or [maker letter and five companies](docs/16-launch.md#a-letter-to-a-maker). Record decisions and replies in `PROGRESS.md` | Optional. Nothing sent |
| Set Settings → Social preview to `design/site/link-previews/overview.png` | After Day 1 |
| Check the signed-in issue forms and chat preview. Read the Bangla draft before using it. [Launch drafts](docs/16-launch.md) remain unsent | Before sharing |
| Choose a private address for makers. The site uses tanziro.com until then | Any time |
| Say yes or no to the hobby board, D33 in [docs/01-decisions.md](docs/01-decisions.md) | Before Day 10 |
| Write to Quectel about the licence (T040). The answer takes time | Any time before Day 12 |
| A Nokia from the buying note | Before Day 11 |

## Questions from outside

No issues, pull requests or comments at handover. No outreach or posts.
