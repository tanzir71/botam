# Where things stand

| | |
|---|---|
| Last worked on | 18 December 2026 |
| Last finished day | Day 2, T001–T006. Home and Menu run in the headless simulator and WebAssembly. Untested on hardware |
| Next | [Day 3](days/day-03.md). Start only on the next instruction |
| Started at | Day 2, 2026-12-18 20:18:36 +06:00 |
| Live site | [Overview](https://tanzir71.github.io/botam/) · [Hardware](https://tanzir71.github.io/botam/hardware/) · [Port it](https://tanzir71.github.io/botam/port/) · [Road](https://tanzir71.github.io/botam/road/) |
| Repository | [tanzir71/botam](https://github.com/tanzir71/botam), public. Push straight to `main`. Pages uses Actions |

## Continue from here

- Read [AGENTS.md](AGENTS.md), [PLAN.md](PLAN.md) and the day file. Record the new start time.
- [Development preview](https://tanzir71.github.io/botam/try/): press Enter, move with arrows, E goes back. Both phone bodies work. `data/site/try.json` stays `open: false`, with `development.ready: true`. No public links or indexing. `status.json` stays at `here: website`. Keep বাংলা hidden.
- Start at `core/src/core.c`, `core/src/apps/home.c`, `ports/sim/` and `site/try/`. Only key events reach the UI. Time, notifications and app names are samples. The simulator has no phone network. Release the current core before initializing another one.
- [Build guide](docs/build.md): use Debian or Ubuntu with CMake and Emscripten. Windows has Docker but no native compiler on PATH. Build the WebAssembly target before `py -3 site/build.py --require-try --serve`. Local URL: `http://localhost:8000/botam/try/`.
- Before pushing run `py -3 tools/check_handover.py`, `py -3 tools/check_public.py`, `node tests/site/fit.js`, `py -3 tests/site/status.py`, native tests and the WebAssembly build. [Day 2 results](PROGRESS.md#day-2-checks) and [deferred tests](docs/10-tests.md).

## Owner only

| What | When |
|---|---|
| Set Settings → Social preview to `design/site/link-previews/overview.png` | After Day 1 |
| Check the signed-in issue forms and chat preview. Read the Bangla draft before using it. [Launch drafts](docs/16-launch.md) remain unsent | Before sharing |
| Choose a private address for makers. The site uses tanziro.com until then | Any time |
| Say yes or no to the hobby board, D33 in [docs/01-decisions.md](docs/01-decisions.md) | Before Day 10 |
| Write to Quectel about the licence (T040). The answer takes time | Any time before Day 12 |
| A Nokia from the buying note | Before Day 11 |

## Questions from outside

No issues, pull requests or comments at handover. No outreach or posts.
