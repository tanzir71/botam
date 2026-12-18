# Where things stand

| | |
|---|---|
| Last worked on | 18 December 2026 |
| Last finished day | Day 1, W01–W08. Website live. Owner confirmed Botam, Apache-2.0 and the public repository |
| Next | [Day 2: Home and the menu](days/day-02.md), T001–T006. Start only on the next instruction |
| Started at | Day 2, 2026-12-18 20:18:36 +06:00 |
| Live site | [Overview](https://tanzir71.github.io/botam/) · [Hardware](https://tanzir71.github.io/botam/hardware/) · [Port it](https://tanzir71.github.io/botam/port/) · [Road](https://tanzir71.github.io/botam/road/) |
| Repository | [tanzir71/botam](https://github.com/tanzir71/botam), public. Push straight to `main`. Pages uses Actions |

## Continue from here

- Read [AGENTS.md](AGENTS.md), [PLAN.md](PLAN.md) and the day file. Record the new start time. Keep `try/` unlinked and বাংলা hidden.
- Start from `main`, which includes the W05 correction after `day-01`. In `data/site/status.json`, `here` is `website`. Change only that ID when a new stop is proved. It drives the sun, Today column and Overview together.
- No phone core, simulator or hardware test yet. Start with `spike/text-proof/README.md` and the frozen contract. The screen images are design targets. The port template passed 67 checks, skipped 8 and caught 13 of 13 broken ports in Actions.
- Preview: `py -3 site/build.py --serve` at `http://localhost:8000/botam/`. Words and status: `data/site/`. Screenshots and failures: [Day 1 log](PROGRESS.md).
- Before pushing: `py -3 tools/check_handover.py`, `py -3 tools/check_public.py`, `node tests/site/fit.js`, `py -3 tests/site/status.py` and the checks for what changed. No C compiler on this Windows PATH; Actions ran the C tests. Keep downloaded tools in `build/`.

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
