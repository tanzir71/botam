# Where things stand

| | |
|---|---|
| Last worked on | 18 December 2026 |
| Last finished day | Day 4, T011, T012, T018. Messages, pretend bKash and Bangla typing. Untested on hardware |
| Next | [Day 5](days/day-05.md). Start only on the next instruction |
| Started at | Day 5, 2026-12-18 21:35:51 +06:00 |
| Live site | [Overview](https://tanzir71.github.io/botam/) · [Try it](https://tanzir71.github.io/botam/try/) · [Road](https://tanzir71.github.io/botam/road/) |
| Repository | [tanzir71/botam](https://github.com/tanzir71/botam), public. Push straight to `main`. Pages uses Actions |

## Continue from here

- Read [AGENTS.md](AGENTS.md), [PLAN.md](PLAN.md) and the day file. Record the new start time.
- `data/site/try.json` is public. `status.json` stays at `browser`. Bangla typing is live. Keep the Bangla website translation hidden pending owner review. Enable events and tips only after testing them.
- Enter opens Menu. 1 Calls, 2 Messages, 3 a sample contact, 5 pretend bKash, 9 About. Esc ends a call or goes Home. In Messages use Q, 1, #, 264 for আমি. [Typing and pack instructions](docs/build.md#messages-money-and-bangla-typing). Drafts and learned words reset on resize or reload.
- See `core/src/apps/`, `ports/sim/` and `site/try/keys.js`. The two incoming calls interrupt drafts and PIN entry. The scam button opens a fixed message. Money counts presses only. No real SMS, USSD, network, audio or persistence. Keep the PIN scan in `tests/core/sim.c`. Release the current core before initializing another one.
- [Build guide](docs/build.md): use Debian or Ubuntu with CMake and Emscripten. Windows has Docker but no native compiler on PATH. Build the WebAssembly target before `py -3 site/build.py --require-try --serve`. Local URL: `http://localhost:8000/botam/try/`.
- Before pushing run `py -3 tools/check_handover.py`, `py -3 tools/check_public.py`, `node tests/site/fit.js`, `py -3 tests/site/status.py`, native tests and the WebAssembly build. [Day 4 results](PROGRESS.md#day-4-checks) and [deferred tests](docs/10-tests.md).

## Owner only

| What | When |
|---|---|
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
