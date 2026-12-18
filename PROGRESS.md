# Progress

Newest entry first. One entry for each day, with what failed as well as what worked.

| Date | Task | Result | Code, KB | Heap, KB | Notes |
|---|---|---|---|---|---|
| 2026-12-19 | Day 7 · T030, T031, W09 | [Nokia 110 4G TA-1543 RAM build](ports/handheld/README.md), host adapter test and English/Bangla website switch. | 167.0 KiB ARM | 4,096 KiB cap; device peak unknown | [Checks](#day-7-checks). Untested on hardware. |
| 2026-12-18 | Day 6 · T013, T016, T017 | Offline Web sample, link navigation, text view, large text, night colours, English and Bangla interface and 14 simulator previews for Home and Menu. | ARM unmeasured | Web tested at five sizes, including calls, storm and alarm. | No network or real pairing. Untested on hardware. Native review pending. |
| 2026-12-18 | Day 5 · T014, T015, T019 | Clock, Tools, Settings, SOS and storm drills, timed modes, eleven routine previews and next steps in [Try it](https://tanzir71.github.io/botam/try/). | ARM unmeasured | 309 KiB native Menu scenario | [Checks](#day-5-checks). Silent simulation. No real alerts, recordings, calls or texts. Untested on hardware. |
| 2026-12-18 | Day 4 · T011, T012, T018 | Messages, reading marks, key hints, English drafts, a sample scam warning, pretend bKash and Bangla typing in [Try it](https://tanzir71.github.io/botam/try/). | ARM unmeasured | | 38 phonetic cases passed. Separate 20,000-word pack. In memory only. No sending, real payments or audio. Untested on hardware. |
| 2026-12-18 | Day 3 · T007, T008, T010, T064 | [Try it](https://tanzir71.github.io/botam/try/) in the site menu. Five sizes, colours, name, SVG, product file, start replay, About and simulated calls. Five maker contacts and unsent drafts. | ARM unmeasured | 319 KiB native call scenario | [Day 3 checks](#day-3-checks). Untested on hardware. |
| 2026-12-18 | Day 2 · T001–T006 | [Development preview](https://tanzir71.github.io/botam/try/): the C core draws Home and Menu at 240×320 and 128×160 in a browser and in the headless simulator. | ARM unmeasured | 309 KiB peak in the native Menu scenario | [Checks and limits](#day-2-checks). Untested on hardware. |
| 2026-12-18 | Day 1 · W01–W08 | [Website live](https://tanzir71.github.io/botam/) on GitHub Pages from public `main`. Overview has a day line and 16 design chapters. Hardware checks four answers locally. Port it shows real template results. Road reads the project status. Four share downloads, previews, sitemap and 404 included. | | | [Checks, screenshots and limitations](#day-1-checks). Untested on hardware. No posts. |
| 2026-12-18 | Website pages and a plan by day | Four more pages drawn at two widths: Hardware, Port it, Try it, Road. Every word, size, font and picture for them is in `data/site/` and `design/site/`. The plan is cut into 17 days, website first, straight to `main`, with light tests. New: day files, `RESUME.md`, road to production, launch kit, issue forms, "Check yours" logic with 81 cases, a privacy check | | | The website is drawn, not built. The GitHub workflow has not run yet. Nothing has run on a phone |
| 2026-12-18 | Modes, routines, sound typing, languages, landing page | Rules and test cases for modes, routines, the sky clock and Bangla by sound. New mark and start screen. 16 languages drawn, 14 as drafts. Landing page as a case study for makers, with every screen. Cards T008, T018, T019 and T028 are new. The old T028 is now T029 | | | No study of automatic features on button phones was found, so people must test them. Typing figures are a best case by computer. Nothing has run on a phone |
| 2026-12-18 | Open to makers | Port template, port tests, layout and theme rules, product file, licences and maker guide added. Contract: `struct_size`, `BT_E_NOT_FOUND` and three optional keys added before any build | | | Template and tests build with GCC and Clang. 13 broken ports, 13 caught. Nothing has run on a phone |
| 2026-12-18 | Scope change | Android dropped, button phones only. Contract trimmed before any build: local browser calls removed from `port.h` | | | Figma has a full 128x160 set |
| 2026-12-18 | Handover | Contracts checked | | | Text proof: 284 KB of code on x86-64, see `spike/text-proof/README.md` |

## Day 7 checks

Landing page follow-up: both languages now link directly to the five RAM
images in `botam-devices.zip` at the top and under In your hand. The model
list and release notes remain linked. No images changed. Testing deferred.

Browser follow-up, 19 December: **In your browser · Done**. [Try it](https://tanzir71.github.io/botam/try/)
now includes the last two examples. From Home, 7 2 4 filters sample contacts
by Latin keypad spelling and number. Hold `*` or press Read aloud for screen
labels, the selected menu tile or an open sample message. Speech requires
a matching browser voice marked local. PIN and unlock screens are excluded.
Both landing pages link directly to the simulator under the completed milestone.

Built the WebAssembly phone target. No application, browser interaction or
hardware tests run for this update, by owner request. [Deferred checks](docs/10-tests.md).
The directory is a sample; stored contacts, full Bangla phonetic search and
phone audio remain separate. The five released device images are unchanged
and untested on hardware.

Owner follow-up, 19 December: built five UMS9117 ARM images for Nokia 110
TA-1543, 106 TA-1553, 3210 TA-1618, 215 TA-1278 and HMD 2660 Flip TA-1711
(main screen). Each image is 967,488 bytes. Code is 171,072 bytes on Nokia
and 171,096 bytes on HMD; the heap cap remains 4 MiB. The ZIP includes a
manifest and licences. No private maps or firmware. No tests run for this
batch, by owner request. **In your hand: Done · Untested on hardware** means
the builds are complete. No phone, participant, latency or recovery result.
The earlier browser-only status below describes the first single-model build.

The owner disabled automated testing and project workflows. GitHub Pages
publishes the static files committed under `docs/` on `main`.

Owner approved publishing the Bangla pages on GitHub Pages before native review.
English remains the default. The switch links the corresponding pages worldwide.
Verified the live links and canonical URLs on all five pairs. Both GitHub jobs
passed for `day-06` and `ef948ad`. A live language check during deployment saw
the previous version. After deployment all 16 choices passed at both sizes.

- T030: checked the upstream TA-1543 listing, ST7735P3 panel, RGB backlight setting, UMS9117 USB route and public-domain licence. [Buying, first test and recovery](ports/handheld/README.md). No device files in Git. The privacy scan rejected a simulated forced addition of a dump under `build/`.
- T031: built the real C core with ARM GCC 12.2.1, driver startup, display, keypad, clock and backlight. ELF load address `0x80100000`. Code including header 171,056 bytes; RAM image including fonts and data 967,488 bytes; zeroed BSS 14,108 bytes. Checked the map, symbols, allocator call and image header. No flash, protected storage or modem drivers linked. Reviewed the pin and panel initialization. No simulator drafts or preview fonts.
- The allocator is capped at 4,194,304 bytes including both framebuffers. The host core arena peaked at 195,376 bytes in Home → Menu → Home. This excludes driver overhead and does not measure the ARM peak. The initial clock test exposed a changed Home hint after returning. Fixed the elapsed clock origin and tested counter wrap, display stride, backlight, absent keys, mismatched panel, navigation and the port contract.
- The first Ubuntu CI link pulled in a second `fclose` and `fflush` via newlib 4.4. Supplied a single-thread errno slot for libm and added a check for newlib file state. An incremental Debian rebuild produced identical bytes (SHA-256 `17c42671a3091ef9f5d44bab6829d483f1c5cc083e11b6f45c3dc1a67dd8d9bb`). The handheld fixture passed on the host with and without sanitizers.
- Native and sanitizer suites passed 6/6 each, including safety checks. All 13 broken ports caught. WebAssembly built; 79 screens plus overlays, 16 walks, zero failures. Bangla pages passed at 390 and 1440 pixels.
- Device startup, recovery, every physical key, latency, debounce, USB scenarios and full memory measurements remain [deferred](docs/10-tests.md). No calls, audio, sleep, permanent installation or hardware operation. Status stays at `browser`.

## Day 6 checks

Started 18 December 2026, finished 19 December in Dhaka.

- T013: tested the offline Padma Bridge sample at all five browser sizes, including four-way link navigation, text only, address shortcuts, unsupported addresses and return after a call, storm or alarm. No browser service, network traffic or real pairing.
- T016/T017: 79 screen IDs plus overlays at 240×320 and 128×160, English and Bangla, regular and large, day and night. The walk checks missing glyphs, label bounds and overlapping text pixels. It caught an extra About row and high Thai marks. Fixed those and missing accented letters. The browser switched through 16 languages at both sizes. The 14 drafts cover Home, Menu and their softkeys only. A draft Urdu product was rejected.
- Native tests, PIN and event safety checks, 13 broken ports, WebAssembly and sanitizers. An overlapping rebuild left executables unavailable for one sanitizer run; a separate run passed. The local browser also exercised the existing 55 states at all five sizes.
- W09: five local Bangla pages at 390 and 1440 pixels, with 670 translation entries. The default build omits them. Owner review of the website and interface is pending. No hardware, participant testing, full mixed-script validation or golden images. See [deferred checks](docs/10-tests.md).
- Owner changed priority: Day 7 starts the RAM-only Nokia build, provisionally TA-1543. Days 8–10 retain the smart features in dependency order. No phone build was attempted on Day 6.

## Day 5 checks

Started at 21:35:51 +06:00. `status.json` was already dated 18 December.
The project remains at “In your browser”. Untested on hardware.

- [Clock and Tools](https://github.com/tanzir71/botam/actions/runs/50329554882):
  edit, expiry, ten-minute snooze and stop passed on both primary sizes.
  Music, FM, hotspot and recording are silent examples. Notes holds one
  draft. The calculator adds and subtracts.
- [Settings and safety](https://github.com/tanzir71/botam/actions/runs/50330577505):
  six colour pairs, sky and night previews, message size, typing language,
  quick key, Guard detail, SOS people, demo lock, About and licences. A storm
  covers a call or SOS. Dismissal restores the caller or countdown. SOS is
  cancellable and excluded during typing and calls. No real messages or calls.
- [Modes and routines](https://github.com/tanzir71/botam/actions/runs/50332889538):
  hold # then centre gives one hour. Six timed modes expired with the alarm,
  SOS and storm controls available. Eleven routines start off; tests changed,
  enabled and disabled each. Prayer, loss of charging and stopping the alarm
  have sample triggers. The torch timed out after two minutes. A test counts
  three teaching hints and checks the fourth visit uses names. No automatic
  texts. The log holds routine IDs. [Full engine and people tests](docs/10-tests.md)
  remain for T028 and Day 11.
- Native and sanitizer suites passed 5/5 each. Template: 67 passed, 8 skipped,
  13/13 broken ports caught. The Windows checker skips C; Docker covers it.
  The first build ran before compiler installation finished. A helper name
  conflicted with the port type and was renamed. Two overlapping builds left
  a test binary busy; a separate run passed. An early live check saw the
  previous Pages deployment. The repeat found the storm button and passed.
- [Final public build](https://github.com/tanzir71/botam/actions/runs/50332889358):
  checked 55 screen states per size at all five sizes. On a 390 px emulated
  touch screen, holding # then pressing centre showed “Silent to 11:42” at
  10:42. A silent call returned after the storm, the alarm stopped and SOS
  cancelled. Calls, maker export, messages, pretend Money and Bangla typing
  passed again. All five public pages matched the build. Links and nine
  preview and share pictures passed. [Launch draft](docs/16-launch.md#day-5-quiet-hour)
  remains unsent.

## Day 4 checks

Started at 21:04:51 +06:00. The site remains at “In your browser”. The date in
`data/site/status.json` was already 18 December. Untested on hardware.

- [Messages](https://github.com/tanzir71/botam/actions/runs/50323482179): sample inbox,
  previous and next hints, the last-message notice, reading marks, block and unblock,
  replies, English multi-tap and symbols. A call restores the draft. Deleting a
  Bangla conjunct takes one press. The warning opens a fixed example. No live
  scam classification, speech or SMS. Drafts reset on reload or size change.
- [Money](https://github.com/tanzir71/botam/actions/runs/50324352429): editable sample
  number and amount, note choices, confirmation, pretend PIN, changed-menu stop
  and two sample ledger entries. The PIN screen counts presses, displays dots
  and reports “PIN field, not read” to accessibility tools. No PIN string or
  USSD request is made. The synthetic marker was absent from the core, heap,
  simulator, display and stores after a run. Zero log calls. A call interrupted
  PIN entry without submitting it. No real provider menus were assumed.
- All 38 phonetic cases passed in C (20 spelling, 9 choices, 9 one-press).
  The separate CC BY-SA 4.0 pack is 118,640 bytes for 20,000 words. The
  [keypad test](tests/core/sim.c) entered “আমি বাসে। ৮টায় পৌঁছাব” at both main
  sizes, checked learning and clearing, then entered the first 50 words using the
  manual picker without the pack. Slowest key in one native run: 3.63 ms CPU.
  Spelling still worked with a deliberately corrupted browser pack.
- Native and ASan/UBSan suites passed 5/5 each. Port template: 67 passed,
  8 skipped, 13/13 broken ports caught. Simulator: 43 passed and 2 skipped
  per size. The Windows checker skips C; Docker and Actions cover those checks.
- [Live deployment](https://github.com/tanzir71/botam/actions/runs/50325984757)
  and [C checks](https://github.com/tanzir71/botam/actions/runs/50325984731):
  opened Try it from the public menu and clicked the phone keys to type
  “আমি বাসে”. Chromium exercised Messages, Money and typing at all five sizes.
  An emulated touch run returned to the same Bangla draft after a call. First
  load: 693,238 bytes. The live word pack matched the local SHA-256, the credit
  was readable, and all five pages, links and nine preview/share images passed.
  [Launch copy](docs/16-launch.md#day-4-typing-demo) is unsent.
- Emscripten rejected pointer arithmetic on a string literal; array indexing
  fixed it. Early browser checks reached the preceding Pages builds. One request
  for `site.css` failed transiently; the stylesheet and the repeated checks passed.
  [Deferred tests](docs/10-tests.md) include restart recovery, Hindi and French
  typing, the 2,000-word walk and native review of the subtitle suggestions.

## Day 3 checks

Started at 20:44:29 +06:00. Chromium opened Try it from the desktop and mobile
menus. Local first view with calls: at most 1,250,314 bytes. Mouse, keyboard and emulated touch
worked. Checked all five sizes, three colour pairs, refusal of light ink, SVG
import, schema validation of exported files and loading the example `system.btp`.
The C fixtures passed all 5 key, 8 layout, 6 theme and 26 sky cases.
Home has a sample clock. Start uses the local hour with Dhaka daylight hours.

The [menu deployment](https://github.com/tanzir71/botam/actions/runs/50319736734)
put Try it in the header and footer of all five pages and in the sitemap. Road
and Overview now say “In your browser”. The first deployment transferred 603,227
bytes in Chromium. Calls use the simulator only. The dial screen has fixed sample
suggestions, Calls has a sample log, and Contacts opens a sample contact. The
two events show a known caller and a first-call warning. Both end after eight
seconds. Tested answer, silence, rejection, speaker, mute, blocking, ending and
restoring an interrupted dial field. No audio, vibration, messaging, money,
smart name matching or storage between visits. The sample emergency path refuses
a connection. No real calls or device tests.

- [Calls deployment](https://github.com/tanzir71/botam/actions/runs/50321211297):
  614,767 bytes transferred on the first live Try it view at 1440 and 390 px.
  All five public pages matched the build. Read Try it and Road against the
  working controls. Inactive tips and events stayed hidden. Verified the
  eight-second hang-up, return to the same dial pixels and a long touch on 0.
- [Check](https://github.com/tanzir71/botam/actions/runs/50321211136): 3,901 handover
  checks, 779 files with zero privacy findings, 81 hardware cases, 13 of 13 broken
  ports caught. Simulator: 43 passed and 2 skipped per size. Native and sanitizer
  suites: 5 of 5 each. The native call scenario peaked at 326,832 and 203,568 arena
  bytes. Actions built 1,011,553 bytes of WebAssembly. No ARM measurement.
- Early local runs started before the tool installation or link finished. They
  failed on missing tools and a temporarily non-executable test. Both suites
  passed after the build completed. The first live call check still saw the
  previous deployment; repeated successfully after Pages published `d889365`.
- [Maker list, letter and Show HN](docs/16-launch.md#show-hn): checked five
  company channels and linked model evidence. The owner decides whether to send.
  Nothing posted or sent. No replies. [Deferred checks](docs/10-tests.md).

## Day 2 checks

Started at 20:18:36 +06:00. The [deployment](https://github.com/tanzir71/botam/actions/runs/50317588906)
served the development page and its 984,206-byte WebAssembly file with HTTP 200.
The four public pages still match the build and the sitemap contains only those four.
`try/` has `noindex`. The date in `status.json` was already 18 December. Keep `here`
at `website` until the full public browser milestone is proved.

- [Actions](https://github.com/tanzir71/botam/actions/runs/50317588864): 3,802 handover checks,
  770 files with zero privacy findings, 81 hardware cases. The template suite passed 67,
  skipped 8 and caught 13 of 13 broken ports. The simulator passed 43 at each size,
  with SMS and USSD skipped. Its storage, call and alarm services are in-memory simulations.
  The port has no network, hardware storage, logging or live emergency dial path.
- Native and sanitizer runs passed all five tests. The C fixture runner matched 5 key,
  8 layout and 6 theme cases. The two-row redraw test flushed 5,888 pixels. Latin and Bangla
  use three compiled Anek weights. The text test released all arena allocations after shutdown.
- Compared Home and Menu beside the four design PNGs and adjusted the clock, icons and labels.
  Repeating Menu produced identical PNGs at each size. The native scenarios peaked at
  316,416 and 194,480 arena bytes, including the framebuffer. The local WebAssembly file
  was 982,802 bytes. No ARM cross-compiler was available for a phone code measurement.
- Fixed a workflow YAML parse failure, a stale default-language pointer on arena replacement
  found by AddressSanitizer, and touch clicks delivering an extra press. Desktop Chromium
  and WebKit passed keyboard, pointer, emulated touch, hold and size-switch checks.
- The [build guide](docs/build.md) covers the two targets and JSON key scenarios.
  Home uses sample data. Apps show their names only. No real calls, messages, payments,
  public simulator launch, extra scripts, SDL window or device tests. See the
  [postponed checks](docs/10-tests.md). No posts.

## Day 1 checks

Started at 19:13:20 +06:00. The owner confirmed Botam, Apache-2.0 and a public repository. The Website stop and 18 December date in `status.json` were already correct. The browser simulator is still next.

W05 correction after `day-01`: the original build could move the sun while leaving old text on Road and Overview. One `here` ID now determines the sun, the Today column and the four Overview entries. Changed only `here` in an isolated copy from `website` to `browser`. At 1440 and 390 all three displays moved together. The regression check also covers the final stop, with no next stop. The public value remains `website`. Use `main` for this correction; the published tag is unchanged.

| Page | 1440 design | 1440 browser | 390 design | 390 browser |
|---|---|---|---|---|
| Overview | [Design](design/landing/landing-desktop.png) | [Screenshot](docs/day-01/overview-desktop.png) | [Design](design/landing/landing-phone.png) | [Screenshot](docs/day-01/overview-phone.png) |
| Hardware | [Design](design/site/pages/hardware-desktop.png) | [Screenshot](docs/day-01/hardware-desktop.png) | [Design](design/site/pages/hardware-phone.png) | [Screenshot](docs/day-01/hardware-phone.png) |
| Port it | [Design](design/site/pages/port-desktop.png) | [Screenshot](docs/day-01/port-desktop.png) | [Design](design/site/pages/port-phone.png) | [Screenshot](docs/day-01/port-phone.png) |
| Road | [Design](design/site/pages/road-desktop.png) | [Screenshot](docs/day-01/road-desktop.png) | [Design](design/site/pages/road-phone.png) | [Screenshot](docs/day-01/road-phone.png) |

- Privacy and handover checks passed. All 81 cases passed in the site's own JavaScript and in Chromium, including checking the address for each combination. A shared answer reopened correctly. No local C compiler on PATH. Actions built the template: 67 passed, 0 failed, 8 skipped, 13 of 13 broken ports caught.
- Compared both widths. No page overflow at 360, 390, 768, 1200 or 1440. Tab, arrow keys, the phone menu, Escape and screen rows worked. Without JavaScript the day stays at 1:36 and the requirements remain visible. Some phone tables run longer than the drawings because they retain more text. The first Overview row swipes like the other chapters.
- Checked all four live pages, links, metadata, share pictures and the nested 404. The first Port it deploy could not find its uploaded artifact. A rerun succeeded; build and deploy now run as separate jobs. Some regulatory sites refused requests, timed out or redirected to a general page. Those links now go to the [cited notes](docs/15-road-to-production.md#what-only-a-maker-can-do). Two GitHub links returned 429 once and 200 on recheck.
- Native lazy loading fetched photos early and exceeded the first-view budget. Deferring six photos reduced the observed Overview load from 648,210 to 241,311 encoded bytes, with no third-party requests. The no-script version uses regular images. Local checks also caught a missing checker data key and an assertion looking for a deliberately hidden heading. Both were corrected.
- No phone core, hardware, SIM, Try it or Bangla site today. The [launch copy](docs/16-launch.md) is a draft. The authenticated GitHub API confirmed all five YAML files, but the issue chooser required browser sign-in. WhatsApp Web and Telegram Web also required login. Signed-in forms and an unsent chat preview remain [owner checks](docs/10-tests.md). No message was sent.

## What the owner has looked at

Nobody waits for this. It is a record.

| Day | Date | What he said |
|---|---|---|
| 1 | 2026-12-18 | Confirmed Botam, Apache-2.0, the public `tanzir71/botam` repository, Pages and direct pushes to `main`. No posting. |
| 7 | 2026-12-19 | Publish the Bangla website with English as the default and a language switch. Keep GitHub Pages. |

## Contract requests

None.

## Blocked

Day 7 device verification: the ARM build and computer fixtures are available.
The owner's exact phone and private maps are unavailable. Is the spare phone
a TA-1543? Only the owner can verify USB startup and recovery on that unit.
