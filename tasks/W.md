# W Website

Goal: a maker finds Botam, understands it in a few minutes, checks their own hardware and knows what to do next. Read `docs/14-website.md` before any of these cards.

## W01 Public repository
Needs: none
Read: `docs/14-website.md` under "Going live", `.github/`

- `git init` here, branch `main`. Use the owner's GitHub no-reply address for commits, so no private address is published.
- Run `tools/check_public.py`, then make the first commit, create `tanzir71/botam` as a public repository and push.
- Description, website address and topics from `docs/16-launch.md`. Labels `phone`, `port`, `language`, `money`, `bug`.
- Turn on GitHub Pages with Actions as the source, issues, and private security reports. Wiki and projects stay off.

Done when:
- [ ] The repository is public, `main` holds this package, and the check workflow is green.
- [ ] `git log --format=%ae` shows only the no-reply address.
- [ ] Each issue form opens from a link such as `issues/new?template=phone.yml`.

## W02 Builder, shared parts and first deploy
Needs: W01

- `site/build.py` with the Python standard library only. It reads `data/site/`, copies the files named in `docs/14-website.md` and writes `build/site/`. `--serve` shows it under `/botam/`, the same path as the live site.
- One stylesheet from the tokens, one small script. Header, phone menu, footer, buttons, tables that stack on a phone, swipe rows, screens with their size set.
- `.github/workflows/pages.yml` from the same document.

Done when:
- [ ] The live address answers with the header, the Overview hero and the footer. **Push this early,** then improve it in public.
- [ ] No link or file address starts with `/`.

## W03 Hardware
Needs: W02

From `data/site/hardware.json` and `fit.json`. "Check yours" answers at once, with no button to press, and keeps the choices in the address after `#`, so a maker can send their answer to someone.

Done when:
- [ ] All 81 combinations in `tests/fixtures/fit.json` give the same answer in the page's own JavaScript.
- [ ] The page reads well with JavaScript off: the questions are hidden and the table stays.

## W04 Port it
Needs: W02

From `data/site/port.json`. The terminal text is real output. Run the command and correct the text if a number has changed.

Done when:
- [ ] Code can be selected, copied and scrolled sideways on a phone without moving the page.

## W05 Road
Needs: W02

From `data/site/road.json` and `status.json`. The sun sits at the stop marked `here`.

Done when:
- [ ] Changing one word in `status.json` moves the sun, the table and the Overview status together.
- [ ] Every duty links to its source.

## W06 Overview
Needs: W02

From `data/site/overview.json`: the hero with the day line, then 16 chapters, the maker section, the promises and the status.

Done when:
- [ ] Left, right, tap and Tab move the day line. The screen, the sky and the sentence change together. It opens at the visitor's own hour.
- [ ] Every chapter is there on both widths, and on a phone each row of screens swipes.

## W07 Found and shared
Needs: W03, W04, W05, W06

Titles, descriptions, link previews, `sitemap.xml`, `robots.txt`, `404.html`, icons. `share/` with the four pictures to download.

Done when:
- [ ] Each page has its own title, description and picture, with full addresses.
- [ ] The wrong address page says what happened and links home.

## W08 Look, then hand over
Needs: W07
Read: `docs/16-launch.md`

- The light check in `docs/14-website.md`, once, at both widths. Fix what is broken or unreadable. Leave the rest as a list.
- Read every sentence on the live site against `PROGRESS.md`. Nothing may claim more than has happened.
- Put the real address into the posts in `docs/16-launch.md`. **Do not post anything.** Posting is the owner's job.

Done when:
- [ ] Screenshots of all pages at 1440 and 390 are beside the design in the day's entry.
- [ ] `RESUME.md` and `PROGRESS.md` are up to date, and the tag `day-01` is pushed.

## W09 The site in Bangla
Needs: W08, T017

Write `data/site/bn.json` with every string of the site, in the plain words of `data/strings/bn.json`. It starts with `"reviewed": false`, so nobody sees it.

Done when:
- [ ] The pages build at `bn/` on the owner's computer, with no clipped line at either width.
- [ ] The owner has read it and set `reviewed` to true. Only then does the বাংলা link appear.
