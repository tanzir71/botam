# Decisions

Research sources and dates are in [research-report.md](research-report.md). That report came before D4 changed. "Judgement" means no source settles it.

| # | Decision | Why | What would change it |
|---|---|---|---|
| D1 | **Do not fork KaiOS or B2G.** | The public KaiOS engine stopped at Gecko 123 in August 2024. Its system apps were never published. It needs 512 MB on 4G. | Nothing found |
| D2 | **One C core, thin ports.** | 27 of 52 listed 4G keypad models use Unisoc T107, T117 or T127 with 48 to 64 MB. 25 use ASR 3602 or 3603, and the one published ASR3603 design has 16 MB. Only native code fits all of them. | Nothing found |
| D3 | **Own renderer, no LVGL.** | The design uses flat rectangles, text and icons. LVGL costs 200 to 300 KB and has no shaper for Bangla, Hindi or Burmese. The proof draws Bangla correctly in 284 KB, shaper included. | The design gains scrolling media or animation |
| D4 | **Button phones only. No Android.** Owner's decision, 18 December 2026. | Android keypad phones are few and cost Tk 3,899 to 5,999 in Bangladesh, against about Tk 2,010 to 2,555 for a 4G button phone. At that price people buy a smartphone. | Android keypad phones near Tk 2,500 |
| D5 | **We prove it twice, then any maker can ship it.** A Nokia without calls, a board with calls, then makers on their own hardware. | See "What D4 costs" below. | A maker joins early |
| D6 | **Web pages come from a server (Lens).** There is no browser on the phone. | No engine fits. CloudMosa's Cloud Phone works the same way on these phones, but it is closed. | |
| D7 | **Smart features are data files.** | USSD menus, SMS wording and scam patterns change often and differ by country. People can fix a recipe without writing C. | |
| D8 | **No mini-app engine, no store.** | The brief says web apps are enough. | |
| D9 | **240x320 and 128x160 are equals.** | 44 of the 52 models are 240x320 and 8 are 128x160. The small size is on the cheapest and best known ones, such as the Nokia 110 4G and HMD 101 4G. | |
| D10 | **4G with VoLTE only,** with 2G fallback for calls. | Vietnam closed 2G in September 2026. Bangladesh has a proposal to stop making 2G phones in 2027. No date is final. | |
| D11 | **WhatsApp and video are never promised.** | WhatsApp ended KaiOS support and no official keypad route was found. A server that sends still pictures cannot play video. | |
| D12 | **Lens is self hosted and says what it can see.** | The server sees everything a person reads and types. | |
| D13 | **Anek Bangla is the base typeface.** | Tested against Hind Siliguri, Noto Sans Bengali and Baloo Da 2 at 12 to 18 px. It stays clear and fits the most text per line. Open Font Licence. | Reader tests |
| D14 | **Open source, so any maker can adapt it to their hardware.** Owner's decision, 18 December 2026. | Makers hold the modem software and the signing keys, so they are the only ones who can finish a phone. | |
| D15 | **Apache-2.0 for code and data, CC-BY-4.0 for documents and pictures.** | A maker can link it with closed modem software and keep the port private. It includes a patent grant. One licence for everything that ships on the phone means one thing for their lawyers to read. The cost: a maker may also keep improvements private. | The owner prefers that improvements come back. MPL-2.0 would ask for changed files only |
| D16 | **Tests decide whether a port is right, not us.** The kit has a template that builds at once, and tests that name what is wrong. | Makers cannot wait for us, and we cannot see their hardware. | |
| D17 | **The code is free, the name has conditions.** | Nobody can be stopped from removing emergency calls in their own copy. They can be asked not to call it Botam. See [NAME.md](../NAME.md). | |
| D18 | **One set of layout rules for 128x128 to 320x400.** | Makers choose screens by price. The two designed sizes follow the same rules. | Tests on a real panel |
| D19 | **Every quiet mode knows when it ends.** One at a time, and a person's choice beats a routine. | A phone left silent by mistake misses calls. See [13-modes-and-routines.md](13-modes-and-routines.md) | People who refuse an end time in T033 |
| D20 | **Routines are one sentence, ready made, and off at first.** | Half of the people in one study wrote the wrong rule when they had to join a place and a time. | Nothing found |
| D21 | **A call or text from someone else can ring, reply, read aloud or remind. Nothing more.** | Sender numbers can be faked. A tracker that obeyed texts let strangers listen in. | Nothing. This is a safety rule |
| D22 | **Text back to missed calls is included, off at first, with limits.** Owner's request, 18 December 2026. | It costs an SMS each time, and a short missed call is often a message already. | Use in T033 |
| D23 | **Bangla is typed by sound, on the a to z keys.** Owner's decision, 18 December 2026. | In a 2017 Dhaka study 72.9% of 131 low-income phone users wrote Bangla in Latin letters. Every language uses the same method, so people learn it once. | A typing test where the old map wins |
| D24 | **Typing needs its word list from the first release.** | With rules alone, 21 of 50 common words came out right. With the list, 46 of 50. | |
| D25 | **Light colours by default, with a sky clock.** Dark is a choice. | Dark text on white read faster in the one study found, and dark does not save power on an LCD. | Reader tests |
| D26 | **The mark is a symbol: a key, a ring and a sun.** The sun sits at the real hour. Owner's request, 18 December 2026. | It needs no alphabet, so it works in all 16 languages. | |
| D27 | **16 languages are drafted.** A draft cannot ship until a native reader has checked it. | 13 are the ones HMD lists for read aloud on the [Nokia 110 4G](https://www.hmd.com/en_eg/nokia-110-4g-2021). Urdu, Thai and Swahili were added for Pakistan, Thailand and East Africa. | |
| D28 | **The landing page is a case study for makers and tech enthusiasts.** Every screen and feature, in calm chapters with small type and generous space. Owner's request, 18 December 2026. | They decide whether this reaches a phone. | |
| D29 | **Website first, then the system. The plan is cut into days of 24 hours.** Owner's decision, 18 December 2026. | Only makers can finish a phone, so being seen by them comes before code. Each day ends live and can be followed by a pause of any length. | A maker joins and their hardware sets the order |
| D30 | **Everything goes straight to `main` in a public repository, with the handover inside.** Owner's decision, 18 December 2026. | One person and one agent work on it, and a log anyone can read is part of the argument. A privacy check runs before each push. | A second regular contributor |
| D31 | **Light tests for now.** Owner's decision, 18 December 2026. | Speed matters while nobody depends on it. The safety tests stay, and the rest is listed in [10-tests.md](10-tests.md) with the day it returns. | The first person who uses it as their phone |
| D32 | **The website has five pages:** Overview, Hardware, Port it, Try it, Road. | A maker asks three things in this order: does it fit, how much work is it, how real is it. Plain HTML from a small script, because it has to survive a pause with no upkeep. | |
| D33 | **A hobby board, ESP32-S3, is the first thing people can hold.** Proposed by the planner. **The owner may remove it.** | Anyone can buy one, and it needs nobody's permission. It cannot call, and says so. It takes part of Day 10. | The owner says no, or a Nokia or a maker's phone comes first |
| D34 | **Show HN waits until people can press the keys.** | Its rules ask for something to try, and a second chance is hard to get. | |
| D35 | **The website counts nothing.** | It says that nothing leaves the page. The repository's own figures are enough. | The owner wants numbers, and the page then says so |

## What D4 costs, and what it buys

**Cost: nobody can install Botam on a shop phone by themselves and make calls.** No open code gives calls on these chips, and some phones accept only the maker's signed software. This is why D14 puts makers first. The Android app was the one route that needed no one's permission.

**Gain 1: guided money fits better here.** Ordinary Android apps reportedly cannot answer USSD menus. Quectel's public kit for the Unisoc 8910 documents both starting a session and returning an answer to one (`CFW_SsSendUSSD`, option 3, in `cfw.h`), and the firmware image holds USSD code. This was read, not tested.

**Gain 2: one target.** Two screen sizes, one budget, no second web engine, no Android permissions.

**Gain 3: timing.** Bangladesh's proposal would push makers from 2G to 4G button phones from 2027. They will need new software for them anyway.

## Costs found so far

| Item | Figure | Source, read 18 December 2026 |
|---|---|---|
| 4G button phone, shop price | From Tk 2,010 | [Ryans](https://www.ryans.com/category/feature-phone-4g) |
| Nokia 4G button phone, shop price | Around Tk 6,000 in Bangladesh | [MobileDokan](https://mobiledokan.org/blog/best-4g-feature-phones-in-bangladesh) |
| EG915U-EU test board | USD 37 to 42.40 | [Eicut](https://eicut.com/product/eg915u-eu-quectel-evaluation-board/) |

## Open questions for the owner

1. Is **Botam** the final name? A quick web search found no phone system using it. That is not a trademark check.
2. Is D15 right? It is easy to change before the first public commit, and hard after it. Day 1 makes that commit.
3. Who reviews the Bangla strings and tests USSD recipes on a real SIM? Who can read through the other 14 drafts?
4. Is `tanzir71/botam` the right place? The plan assumes it, because the owner's other projects are there.
5. Do you know anyone at a maker or a design house who could try the port?
6. Keep D33, the hobby board?
7. Which private address should makers write to? The site uses tanziro.com until there is one.
