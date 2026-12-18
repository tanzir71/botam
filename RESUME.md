# Where things stand

| | |
|---|---|
| Last worked on | 18 December 2026 |
| Last finished day | Day 3, T007, T008, T010, T064 preparation. Try it is public. Untested on hardware |
| Next | [Day 4](days/day-04.md). Start only on the next instruction |
| Started at | Day 4, 2026-12-18 21:04:51 +06:00 |
| Live site | [Overview](https://tanzir71.github.io/botam/) · [Try it](https://tanzir71.github.io/botam/try/) · [Road](https://tanzir71.github.io/botam/road/) |
| Repository | [tanzir71/botam](https://github.com/tanzir71/botam), public. Push straight to `main`. Pages uses Actions |

## Continue from here

- Read [AGENTS.md](AGENTS.md), [PLAN.md](PLAN.md) and the day file. Record the new start time.
- `data/site/try.json` is `open: true`. Header, footer and sitemap include Try it. `status.json` is at `browser`. Keep বাংলা hidden. Enable events and tips only after testing them. Leave “7 2 4” hidden until real smart dial.
- Enter opens Menu; 1, 3 and 9 open Calls, a sample contact and About. C opens the log. E goes back or clears one digit. Esc ends a call or goes Home. The two incoming events end after eight seconds. Five sizes and maker settings work; [pack instructions](docs/12-maker-guide.md#make-it-yours).
- Start at `core/src/apps/home.c` and `calls.c`. The call overlay preserves the stack. `core/src/core.c` accepts keys and simulated call states only. No SMS text or borrowed pointers are kept. Repeat interruption checks once Messages and Web replace placeholders. No network, audio or persistence. Release the current core before initializing another one.
- [Build guide](docs/build.md): use Debian or Ubuntu with CMake and Emscripten. Windows has Docker but no native compiler on PATH. Build the WebAssembly target before `py -3 site/build.py --require-try --serve`. Local URL: `http://localhost:8000/botam/try/`.
- Before pushing run `py -3 tools/check_handover.py`, `py -3 tools/check_public.py`, `node tests/site/fit.js`, `py -3 tests/site/status.py`, native tests and the WebAssembly build. [Day 3 results](PROGRESS.md#day-3-checks) and [deferred tests](docs/10-tests.md).

## Owner only

| What | When |
|---|---|
| Decide whether to use the [Show HN draft](docs/16-launch.md#show-hn) or [maker letter and five companies](docs/16-launch.md#a-letter-to-a-maker). Record decisions and replies in `PROGRESS.md` | Optional. Nothing sent |
| Set Settings → Social preview to `design/site/link-previews/overview.png` | After Day 1 |
| Check the signed-in issue forms and chat preview. Read the Bangla draft before using it. [Launch drafts](docs/16-launch.md) remain unsent | Before sharing |
| Choose a private address for makers. The site uses tanziro.com until then | Any time |
| Say yes or no to the hobby board, D33 in [docs/01-decisions.md](docs/01-decisions.md) | Before Day 10 |
| Write to Quectel about the licence (T040). The answer takes time | Any time before Day 12 |
| A Nokia from the buying note | Before Day 11 |

## Questions from outside

No issues, pull requests or comments at handover. No outreach or posts.
