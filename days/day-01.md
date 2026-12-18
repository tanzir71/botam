# Day 1: The website is live

| | |
|---|---|
| Milestone | W Website |
| Live at the end | Overview, Hardware, Port it and Road at `https://tanzir71.github.io/botam/`, in a public repository with this handover inside |
| Needs from the owner | `gh` signed in as `tanzir71`. The Day 1 message from [CODEX-START.md](../CODEX-START.md), which confirms the name, the licence and the public repository |
| Cards | W01, W02, W03, W04, W05, W06, W07, W08 |

This day matters most. Everything a maker needs to judge Botam is on these four pages, and the project can pause after it without looking broken. All words, pictures, sizes and fonts are ready in `data/site/` and `design/site/`. Nothing has to be invented.

## Order

1. **W01.** Privacy check, first commit, public repository, Pages switched on. Push.
2. **W02.** Builder, stylesheet, header, footer, and a first deploy with only the Overview hero. Push, and open the live address. From here on every push is public, so keep each one whole.
3. **W03.** Hardware, with "Check yours". It is the page a maker will be sent. Push.
4. **W04.** Port it. Push.
5. **W05.** Road. Push.
6. **W06.** Overview: the hero with the day line, then the chapters from the top down. Push after every four.
7. **W07.** Titles, link previews, sitemap, 404, icons, share pictures. Push.
8. **W08.** The light check, the claims check, the posts. Push, and tag `day-01`.

## Light checks

- `tools/check_handover.py` and `tools/check_public.py`
- All 81 answers of "Check yours" in the page's own code
- The light check in [docs/14-website.md](../docs/14-website.md), once
- The port tests run in Actions, so that the "passed 67" on the page is true

## Not today

- Try it and the Bangla site. Their links stay hidden
- Any C code
- Cross-browser tests beyond one headless run, Lighthouse scores, visual regression

## If time runs short, drop in this order

1. The keyboard and touch on the day line. Leave it at 1:36
2. The row of night colours under "The screen follows the sun"
3. Overview chapters, from "Web without a browser" upward. Never drop money, quiet, typing or calls
4. The 720 to 1199 layout. Use the phone layout there

## Likely trouble

| If | Then |
|---|---|
| `tanzir71/botam` exists already | Stop and ask. Do not pick another name |
| `gh` is signed in as someone else | Stop and ask |
| Pages answers 404 after the first deploy | Wait ten minutes, then check that the source is "GitHub Actions" |
| A picture or link works at home and not live | It starts with `/`. Run `--serve`, which uses the same path |
| The privacy check stops on a file | Do not push. Remove the line or the file, and say so in the day's entry |

## End of the day

Follow "Ending a day" in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
