# Botam

![Botam on a button phone: prayer until 1:50, three missed calls, two people got a text](design/site/link-previews/overview.png)

Botam (বোতাম, "button") is an open source system for **button phones**. The designs cover scam warnings, guided mobile money, quiet modes, typing Bangla by sound, reading aloud and web pages. No store, no account, no adverts.

**[Try it in your browser](https://tanzir71.github.io/botam/try/).** Press Enter, 2, Q, 1 to start a message. Press # for বাংলা, then 2 6 4 for আমি. You can also simulate a call, check a pretend bKash transfer or try your own colours and logo. Use made-up digits only. Untested on hardware. [RESUME.md](RESUME.md) says where it stands today.

**Website:** https://tanzir71.github.io/botam/

## I make phones

1. [Check your hardware](https://tanzir71.github.io/botam/hardware/). It needs a colour screen, number keys and 4 MB of memory to spare.
2. Read the [maker guide](docs/12-maker-guide.md), and build the template and its tests:

```
cc -std=c11 -Icore/include ports/template/*.c tests/port/*.c -o porttest && ./porttest -v
```

3. Copy `products/example/`, put in your name and two colours, and run `python3 tools/check_handover.py`.

You keep your modem software, your signing keys and your port private if you want to. The licence is Apache-2.0. Questions: [ask in the open](https://github.com/tanzir71/botam/issues/new?template=port.yml), or [write in private](https://tanziro.com).

## I want to help

The three most useful things need no code: [tell us what is inside your button phone](https://github.com/tanzir71/botam/issues/new?template=phone.yml), read one of the fourteen draft languages, or check a money menu on your own SIM. [CONTRIBUTING.md](CONTRIBUTING.md) has the rest.

## I want to build it

[Download the first five ARM builds](https://github.com/tanzir71/botam/releases/tag/handheld-01)
or [build them locally](docs/build.md#nokia-arm-build). Temporary RAM programs
for specific Nokia and HMD models. **Untested on hardware.** No calls or
permanent installation. Read the [device notes](ports/handheld/README.md) first.

1. People: [RESUME.md](RESUME.md), [PLAN.md](PLAN.md), [docs/01-decisions.md](docs/01-decisions.md), then the [Figma file](https://www.figma.com/design/aBE76T7uIB1SwRd7lKko74/KaiOS).
2. Codex: [CODEX-START.md](CODEX-START.md) and [AGENTS.md](AGENTS.md).

## Four facts

1. **Button phones only.** A 4G button phone starts near Tk 2,010 in Bangladesh. Android keypad phones cost Tk 3,899 to 5,999, close enough to a smartphone that people buy the smartphone.
2. **Most 4G button phones have 16 to 64 MB of RAM and no Linux.** This comes from 52 listed models in four countries. Nobody publishes sales by chip. So Botam is one small C core with a thin port for each chip.
3. **Web pages are drawn by a server** you can run yourself. The phone shows the picture or the text.
4. **A shop phone needs its maker.** The modem software is closed and signed. We plan to prove Botam on a real Nokia without calls, then on a board with calls. Makers do the rest with the kit here. See [the road to production](docs/15-road-to-production.md).

## What is in here

| Path | What it holds |
|---|---|
| `RESUME.md`, `PLAN.md`, `days/`, `tasks/`, `PROGRESS.md` | Where it stands, the plan by day, the cards, the log |
| `core/include/botam/port.h` | The frozen line between the core and a phone: 44 functions |
| `ports/template/`, `tests/port/` | A port to copy, and the tests that say what is wrong with it |
| `products/` | One file per phone: name, logo, two colours, languages, extras |
| `data/` | Money menus, scam rules, SMS patterns, modes, routines, key maps, colours, strings (2 languages complete, 14 drafts), device files, the words of the website |
| `design/` | Tokens, every screen at exact size, the mark, icons, the website pages with their measurements |
| `docs/` | Decisions, guides and research |
| `tools/reference/`, `tests/fixtures/` | The smart logic, layout and colour rules as runnable code, with test cases |
| `spike/text-proof/` | Proof that Bangla draws correctly in a tiny renderer |

[docs/research-report.md](docs/research-report.md) was written before the Android route was dropped. Where it and `docs/01-decisions.md` differ, the decisions win.

The planning, the design files and the code so far were made by one designer working with AI tools.

## Licence

Code and data: [Apache-2.0](LICENSE). Documents and pictures: [CC-BY-4.0](LICENSES/CC-BY-4.0.txt). Work by others is listed in [NOTICE](NOTICE). The name has its own short rules in [NAME.md](NAME.md). Security reports: [SECURITY.md](SECURITY.md).
