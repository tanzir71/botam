# Website

A maker should be able to judge Botam in a few minutes, check their own hardware, and know what to do next. Readers are phone makers, design houses, firmware engineers and people who like to open things.

The look is in [04-design.md](04-design.md) under "Landing page". The words are in `data/site/`. This file says how the pages are built and how they behave.

## Pages

| Page | Address | Words | Sky | Figma, desktop and phone | Pictures of the design |
|---|---|---|---|---|---|
| Overview | `/` | `overview.json` | day | `48:2187`, `49:2522` | [desktop](../design/landing/landing-desktop.png), [phone](../design/landing/landing-phone.png) |
| Hardware | `hardware/` | `hardware.json`, `fit.json` | morning | `65:1105`, `70:1803` | [desktop](../design/site/pages/hardware-desktop.png), [phone](../design/site/pages/hardware-phone.png) |
| Port it | `port/` | `port.json` | night | `66:1427`, `70:2278` | [desktop](../design/site/pages/port-desktop.png), [phone](../design/site/pages/port-phone.png) |
| Road | `road/` | `road.json`, `status.json` | dusk | `68:1861`, `71:2194` | [desktop](../design/site/pages/road-desktop.png), [phone](../design/site/pages/road-phone.png) |
| Try it | `try/` | `try.json` | dawn | `69:1717`, `71:2617` | [desktop](../design/site/pages/try-desktop.png), [phone](../design/site/pages/try-phone.png) |
| Menu on a phone | | `site.json` | | `70:2435` | [open](../design/site/pages/menu-open-phone.png) |

**No Figma access is needed.** `design/site/measure/` has one text file for each page with every box, text size and colour. Use it for spacing, and the picture for the whole.

## How it is built

- `site/build.py` uses the Python standard library only. It writes plain HTML, one stylesheet and one small script to `build/site/`. No npm, no framework, nothing from another server.
- `python3 site/build.py --serve` shows it at `http://localhost:8000/botam/`. The `/botam/` part is on purpose. The live site sits under it, so a link that starts with `/` breaks there and must break here too.
- Every link and file address is relative. Full addresses appear only in the tags for search and link previews, and come from `url` in `site.json`.
- Words never go into a template. If a sentence has to change, change it in `data/site/`.

In the data, an address can be a page (`port/`), a place on a page (`#chips`), or one of the short forms explained at the end of `site.json`: `repo:`, `issue:`, `private`, `copy:`.

### Files to copy

| From | To | Note |
|---|---|---|
| `design/site/screens-2x/*.png` | `img/screens/` | Every screen at twice its size, plus `hero-*.png`. Always write the real `width` and `height`, which are half |
| `design/site/photos/*.webp` | `img/photos/` | Already cooled, cropped and small |
| `design/site/pictures/*.png` | `img/` | Three brands, and the Shobuj screens. Both are at twice their size, on the raised grey `#EAF0F0` of their sections |
| `design/site/phone-body.svg`, `small-phone-body.svg` | `img/` | The drawn phones. `phone-keys.json` has the place of the screen and of every key |
| `design/site/link-previews/`, `share/` | `img/previews/`, `share/` | 1200 by 630, and 1200 square |
| `design/site/fonts/*.woff2` | `fonts/` | See the [README](../design/site/fonts/README.md) there |
| `design/logo/*.svg` | `img/` | `mark-dark-ground.svg` on a sky, `mark-light-ground.svg` elsewhere, `app-icon.svg` for the browser tab |

## Style

Take colours from the day column of `design/tokens.json` and the skies from `sky` in the same file. On the site, "focus" `#07323B` is the dark button.

| Width | Layout |
|---|---|
| 1200 and up | 1120 of content, as drawn at 1440. 88 above and below each section |
| 720 to 1199 | 40 at the sides. Four columns become two, two stay two, the hero phone stays. Type as on the desktop |
| Below 720 | As drawn at 390. 24 at the sides, 56 above and below |

- Type sizes are in [04-design.md](04-design.md). Body is Anek Bangla 400, names and headings 600, buttons and links 500. Code is IBM Plex Mono 13 on 22, and 11 on 18 on a phone.
- Sections alternate between white and `#EAF0F0`. A screen on white gets a hairline edge of `#D3DDDE`.
- No cards, shadows, gradients, italics, icons beside headings, or movement on scroll.

### Parts

| Part | Behaviour |
|---|---|
| Header | Clear, on the hero's sky. 2 px line under the current page, and `aria-current`. Below 720 the links become "Menu", which opens the night page with the same links and "Close". Escape closes it |
| Table | A real `<table>` from 720 up. Below that each row becomes a name with its values under it, as drawn. The joining words there are "Then" for "You can then", "If not," for "If the answer is no", and "Source:" for sources. Write them in the template, with the first letter after them in lower case |
| Row of screens | Four columns, then two. Below 720 one row that swipes sideways, with the next screen showing at the edge. It can be reached with Tab and scrolled with the arrow keys |
| Code | Scrolls inside its own box |
| Actions | One button and one plain link, never two buttons |
| Drawn phone | The body picture with a screen picture laid over it at the place in `phone-keys.json`, all scaled together. On a sky it has a 1 px white outline that follows its corners, 36 px round on the large body and 34 on the small. It may run off the bottom of the hero |
| Screen on a photo | A dark frame `#041C20` around a small screen, set into the left of the photo. Sizes are in the measurement files |

## Pages that do something

**Overview, the day line.** Six moments in `day.moments`. The page opens at the last moment that has passed on the visitor's clock. Left, right, a tap or Tab moves the sun. The screen, the hero's colour and the sentence change together, with no animation beyond a 150 ms fade, and none with reduced motion. With JavaScript off it stays at 1:36.

**Overview, chapters.** `type` says how to draw each one: `screens`, `routines`, `start`, `languages`, `river`. Give each section its `id`, because the footer links to it. The sixteen words need a `lang` on each, and `dir="rtl"` on Urdu and Arabic.

**Hardware, "Check yours".** Four groups of radio buttons drawn as choices. The answer is the first rule in `fit.json` whose every condition matches. It changes at once and is announced politely. The choices go into the address, such as `hardware/#check=16,128x160,4g,kit`, so a person can send their answer to a maker. Nothing is stored or sent.

**Port it.** The terminal shows real output. Run the command again before each release.

**Road.** Change only `here` in `data/site/status.json` to the ID of a stop proved in `PROGRESS.md`. The sun, the Today column and the four stops on Overview follow it. Earlier stops are done, the following one is next, and only later stops show their optional `later` notes. The file also supplies goals and the footer date. If `paused` is true, the line under "Nothing is hidden" becomes `paused_line`.

**Try it.** With `open` set, every page links to `try/` and the build requires
WebAssembly. With `open` off, `development.ready` allows an unlinked, `noindex`
preview. See [build instructions](build.md).

- The phone is the drawn body with the WebAssembly core on its screen. Keys on the picture, the computer's keyboard and touch all work. Holding a key is a hold.
- "Any screen" starts the core again at that size. 128 by 160 uses the small body. The other sizes sit in the main body, centred, with the rest of its glass dark.
- Two colours and a name come from the same rules as `theme` in `tools/reference/botam_ref.py`. A pair that is hard to read is refused, with the reason. "Save the product file" makes `product.json` on the visitor's own computer.
- An event, or a thing to try, shows only when its `ready` is true. If none is ready, leave its whole part out.
- The WebAssembly file loads when the page opens, never on other pages.

## What stays hidden

| Hidden | Until |
|---|---|
| Try it, in the header, the footer and the sitemap | `open` in `try.json` is true |
| Each event and each thing to try | Its own `ready` |
| বাংলা | `bn.json` has `reviewed` or the owner's explicit `publish` approval. English is the default. The switch stays on the same page. No IP lookup. |

Do not show "coming soon". The Road page already says what is next.

## Speed and access

- First view of any page under 400 KB, Try it under 2 MB. Pictures below the first view load when they come near.
- Load two fonts early, Latin 400 and 600. `font-display: swap`.
- Works with the keyboard alone. Focus is always visible. Text reads at least 4.5 to 1.
- The alternative text of a screen is its name and its sentence. Photos behind a screen have none.
- No cookies, no tracking, no fonts or scripts from elsewhere. The page says that nothing leaves it, so that must be true.

## Found and shared

Each page has a title, a description, a canonical address, and the tags `og:title`, `og:description`, `og:image`, `og:image:alt`, `og:url` and `twitter:card` with `summary_large_image`, all from `site.json`. `og:image` must be a full address. Add `sitemap.xml`, `robots.txt` and `404.html`. The 404 page sits at any depth, so its links use full addresses.

## Going live

Needs `gh` signed in as the owner. On Windows use `py -3` where this says `python3`.

```
git init -b main
gh api user --jq '"\(.id)+\(.login)@users.noreply.github.com"'      # use this as user.email, in this repository only
python3 tools/check_public.py
git add -A
git commit -s -m "Botam: design, contracts and handover"
gh repo create tanzir71/botam --public --source . --remote origin --push
gh api -X POST repos/tanzir71/botam/pages -f build_type=workflow
gh api -X PUT repos/tanzir71/botam/private-vulnerability-reporting
gh repo edit tanzir71/botam --enable-wiki=false --enable-projects=false
gh api repos/tanzir71/botam/pages --jq .html_url
```

If the last address is not the `url` in `site.json`, correct `site.json`. If the name `tanzir71/botam` is taken, stop and ask.

`.github/workflows/pages.yml`. The versions come from GitHub's own [starter file](https://github.com/actions/starter-workflows/blob/main/pages/static.yml), read on 18 December 2026. Look again on the day.

```yaml
name: Website
on:
  push:
    branches: [main]
    paths: ["site/**", "data/**", "design/site/**", "design/logo/**", "core/**", "ports/sim/**", ".github/workflows/pages.yml"]
  workflow_dispatch:
permissions:
  contents: read
  pages: write
  id-token: write
concurrency:
  group: pages
  cancel-in-progress: false
jobs:
  deploy:
    runs-on: ubuntu-latest
    environment:
      name: github-pages
      url: ${{ steps.deployment.outputs.page_url }}
    steps:
      - uses: actions/checkout@v4
      - run: python3 site/build.py
      - uses: actions/configure-pages@v5
      - uses: actions/upload-pages-artifact@v3
        with:
          path: build/site
      - id: deployment
        uses: actions/deploy-pages@v5
```

From Day 2 the WebAssembly build runs before `site/build.py` in the same job. Keep the last good one in the site if the new one fails to build.

GitHub asks for less than 100 GB of traffic a month and a site under 1 GB ([limits](https://docs.github.com/en/pages/getting-started-with-github-pages/github-pages-limits)). The whole site should be under 15 MB.

## The light check

Once at the end of a day that touched the site. A headless browser is enough.

1. Every page at 1440 and 390, side by side with the design. Look for cut text, overlap and wrong spacing.
2. No sideways scroll at 390, 360, 768 and 1200.
3. Every link on every page answers.
4. Tab through one page. Open and close the phone menu with the keyboard.
5. The day line and "Check yours" work, and the page still reads with JavaScript off.
6. Paste the live address into a chat app and look at the preview.
