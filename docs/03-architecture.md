# Architecture

```
            data/ (recipes, rules, key maps, strings, fonts)
                              |
  +---------------------------v----------------------------+
  |  core/  C11, one thread                                 |
  |  apps     home dial calls messages money web clock tools|
  |  smart    ussd ledger guard dial type modes speech sos  |
  |  ui       screen stack, focus, keys, parts              |
  |  gfx/text RGB565 renderer, HarfBuzz, stb_truetype       |
  |  store    contacts, log, messages, ledger, settings     |
  +---------------------------+----------------------------+
                              |  port.h, frozen
     +-----------+-------------+--------------+------------+
     | ports/sim | ports/      | ports/       | maker's    |
     | SDL, WASM | handheld    | quecopen     | own port   |
     |           | real Nokia, | board with   | shop phone |
     |           | no calls    | calls        |            |
     +-----------+-------------+--------------+------------+
                              |
                 lens/  server in Go, drives Chromium
```

## Folders to create

| Path | Content |
|---|---|
| `core/src/{gfx,text,ui,apps,smart,store,lens}/` | The core |
| `core/third_party/` | HarfBuzz and stb_truetype, pinned by commit, with licences |
| `ports/sim/`, `ports/handheld/`, `ports/quecopen/` | Ports, beside `ports/template/`, which is already here |
| `lens/` | Server |
| `web/focus.js` | Link focus script that Lens runs in each page |
| `tools/` | Font subset, icon bake, data pack, golden images, size check |
| `site/` | The website and its small builder, with the simulator under `try/`. See [14-website.md](14-website.md) |

## Rules that keep ports small

1. **Everything a person sees is drawn by the core,** web pages included. They arrive from Lens as tiles or text.
2. **The port reports, the core decides.** The port posts "incoming call from X". Guard, ringing and layout are core work.
3. **One event queue.** Ports with many threads push into a queue, and one thread calls `bt_core_post` and `bt_core_step`.
4. **Capabilities, not device checks.** The core never asks which phone it is on.
5. **A new phone is a data file first.** See [05-ports.md](05-ports.md).

6. **Every port passes `tests/port/`.** The simulator port too.

## Any screen

The core works out every size once at start, with the `layout` rules in the reference. Screen code names a part and never asks for the screen size. A maker sets `width` and `height` and nothing else.

## Product files

`products/<id>/product.json` holds what differs between two phones with the same port: names, two colours, logo, languages, countries, extras left out. `tools/pack.py` checks it and bakes it into the data pack with the derived colours. The core reads the pack from `system.btp` in the port's private root. If that file is missing or damaged, the core starts with the built-in colours, English and no recipes, so calls still work.

## C library subset for the core

`string.h`, `stdint.h`, `stddef.h`, `stdbool.h`, `limits.h`, plus `snprintf`. No `malloc` (use the arena given to `bt_core_init`), no files, no time, no locale, no floating point in UI code. HarfBuzz and stb_truetype take the arena through their allocator hooks.

## Rendering

- One RGB565 framebuffer: 150 KB at 240x320, 40 KB at 128x160.
- Six primitives: rectangle, 4 px rounded rectangle, circle, A8 icon, shaped text, RGB565 image.
- Redraw by dirty rows, then one `flush` per dirty band.
- Glyph cache of 96 KB, keyed by font, size and glyph. Evict least recently used.
- Build HarfBuzz with `HB_TINY`. The proof in `spike/text-proof/` shows the calls needed.

## Data packs

`tools/pack.py` turns `data/` into one binary file per country and language, checked against the schemas at build time. The core reads packs, never JSON. Packs carry a version and a SHA-256. Later updates arrive as a signed file over the web or an SD card.

**Word lists are separate packs.** The 20,000 commonest Bangla words take about 80 KB with a simple prefix coding and one byte for rank, by our own estimate. The pack is CC BY-SA, so it is its own file with its own credit, never linked into the program. Without it, typing falls back to the rules and "Spell it".

## Storage

Append-only logs with a small index rebuilt at start, one file each for contacts, calls, messages and ledger. Every record has a length and CRC32, so a power cut loses at most the last record. Limits: 1,000 contacts, 500 calls, 2,000 messages, 2,000 ledger entries. Oldest calls drop first. Messages are never dropped without asking.

## Budgets

| | Every phone |
|---|---|
| Code | 768 KB |
| Core heap, framebuffer included | 4 MB |
| Fonts | Medium and SemiBold, 435 KB for Bangla with Latin. Regular adds 220 KB where storage allows |
| Key to screen | 100 ms |
| Cold start to Home | 3 s |

The 4 MB and 768 KB limits are the tighter figures of the two Quectel boards. The time figures are targets, not measurements.
