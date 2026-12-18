# Design

Figma: [KaiOS file](https://www.figma.com/design/aBE76T7uIB1SwRd7lKko74/KaiOS). Page 1 is the main phone at 240x320, page 2 the small phone at 128x160, then the parts, night mode and languages, For makers, Modes and routines, the Landing page, Languages, the Website and the Share pictures. Values live in [tokens.json](../design/tokens.json). If Figma and a PNG differ, Figma wins.

## The idea

**The keypad is the interface.** Every list row, tile and menu entry shows the digit that opens it. The menu is the keypad: nine tiles in the places of keys 1 to 9.

**Focus is the darkest thing on screen.** It is a solid petrol bar with white text, more than 13 to 1 against white, so it survives sunlight and cheap panels seen from the side. At night it turns white.

**Marigold is scarce.** It marks a new item, the digit on the focused row, the sun, or something live such as the speaker. It never fills an area except a warning or a first key hint, in its pale form.

**The sky is the only decoration, and it tells the time.** The band behind the clock follows the sun. See [13-modes-and-routines.md](13-modes-and-routines.md).

## The mark

A key, a ring and a small sun. It is a symbol, not letters, so it is the same in every language. Files are in `design/logo/`, numbers in `tokens.json` under `mark`.

- **The sun sits at the real hour** on the start screen: noon at the top, midnight at the bottom. The background is that hour's sky. Anywhere else it rests at 38 degrees.
- Under 40 px, use the small drawing. Its ring is thicker and its sun is bigger.
- On the start screen it is 38% of the width and nothing else is there, except a maker's logo if they have one.
- About one second in all, and it never waits: if Home is ready, Home shows. This is the only animation in the system.
- A maker's own logo replaces it on the start screen. The mark then stays in About.

| Start | PNG | Figma |
|---|---|---|
| First, the key alone | [png](../design/screens/start-1.png) | `31:1117` |
| The ring draws | [png](../design/screens/start-2.png) | `31:1127` |
| The sun arrives | [png](../design/screens/start-3.png) | `31:1137` |
| Done. This one is `start` | [png](../design/screens/start.png) | `21:1165` |
| At dawn | [png](../design/screens/start-dawn.png) | `31:1147` |
| At dusk | [png](../design/screens/start-dusk.png) | `31:1157` |
| At night | [png](../design/screens/start-night.png) | `31:1162` |

Figma parts: the mark in five forms `25:1150`, direction keys `25:1186`, key hint `26:1118`, small key hint `26:1136`, key cap `26:1137`.

## Layout at 240x320

| Part | Height | Notes |
|---|---|---|
| Status bar | 20 | Signal, operator, time, battery. Same background as the screen |
| Title | 30 | Name on the left, position such as "1 of 23" on the right |
| Content | 242 | 272 without a title. On Home: four rows, and the clock takes the other 120 |
| Softkey bar | 28 | Hairline above, on light screens only |

One-line rows are 38 px and two-line rows are 50 px. Lists therefore end in a cut row, which shows there is more. Keep that effect. Side margin is 10, gap is 8, and the digit column is 9 wide.

## Layout at 128x160

This is a design of its own, not a shrunken copy. It is the screen on the Nokia 110 4G and HMD 101 4G.

| Part | Height | Notes |
|---|---|---|
| Status bar | 14 | Carries the screen name in SemiBold. There is no title bar |
| Content | 127 | On Home: three rows, and the clock takes the other 58 |
| Softkey bar | 19 | 12 px text. "More" replaces "Options" so the centre label has room |

- One-line rows are 23 px and two-line rows are 36 px, so lists still end in a cut row. Rows have no icons.
- On two-line rows the time sits beside the title, so the second line gets the full width.
- Menu tiles are 42 px with no labels. The focused tile's name shows in the status bar.
- **A phone number or an amount is never cut.** Drop the time first. If it still does not fit, use the next smaller style.
- The preview of a payment text is built from the ledger pattern, such as "Received ৳ 2,000", so the amount is never cut.
- Use the `_short` strings where they exist.
- Pages and messages use Body, 13 on 17. Text only pages and messages being read use Row, 14 on 19.

## Any other screen

Two sizes are drawn by hand. The rest follow the rules in `layout` in `tools/reference/botam_ref.py`, checked by `tests/fixtures/layout.json`.

- 220x220 and up uses the main form. Anything smaller uses the small form. Text never scales with the screen.
- Bars keep their height. Rows move by up to 3 px so that part of the next one shows.
- A small form tile of 54 px or more has room for its label. The status bar then says "Menu" in place of the focused name.
- With no left and right keys, changing the tab or provider is a row in Options.

| Screen | Home | Menu | Messages |
|---|---|---|---|
| 176x220 | [png](../design/screens/s176x220-home.png) | [png](../design/screens/s176x220-menu.png) | [png](../design/screens/s176x220-messages.png) |
| 240x240 | [png](../design/screens/s240x240-home.png) | [png](../design/screens/s240x240-menu.png) | [png](../design/screens/s240x240-messages.png) |
| 320x240 | [png](../design/screens/s320x240-home.png) | [png](../design/screens/s320x240-menu.png) | [png](../design/screens/s320x240-messages.png) |

Other sizes, such as 128x128 and 240x400, are checked by numbers only. Nobody has drawn or looked at them yet.

## A maker's colours

A maker gives two colours: a dark **ink** and a bright **mark**. `theme` in the reference works out the rest for day and night. Every text pair is at least 4.5 to 1, and focus is at least 10 to 1 on white. Colours near the alert red are refused. The petrol and marigold in `tokens.json` are drawn by hand and stay the default. See [makers-page.png](../design/makers-page.png).

## Parts

| Part | Main | Small | States and rules |
|---|---|---|---|
| Status bar | `5:16` | `15:1048` | Screen, Stage. On a red screen it is red |
| Title bar | `5:17` | none | Count is optional |
| Softkey bar | `5:32` | `15:1061` | Screen, Stage, Danger. Centre label is SemiBold |
| Row | `5:67` | `15:1088` | Rest or Focus, one or two lines. Digit, icon, meta and new dot can each be hidden. Cut long text with an ellipsis |
| Menu tile | `5:80` | `15:1099` | Rest, Focus. The small one has an optional label. The small bar under 5 copies the raised mark on the key |
| Field | `5:87` | `15:1106` | Rest is a filled box. Focus is a 2 px outline with a marigold caret |
| Notice | `5:88` | `15:1107` | Icon and one or two sentences: what is wrong, then why |
| Key hint | `26:1118` | `26:1136` | Teach: one sentence on the pale strip, shown three times for 6 seconds. Names: what is on each side, always there. Never covers a row |
| Options sheet | in `7:433` | in `17:1419` | Rises from the softkey bar, 2 px line on top, at most 5 rows, the list stays visible above |

## Focus and keys

- Up and down move one row and wrap. Holding repeats, then stops at the end without wrapping.
- A digit opens its visible row at once. Rows past 9 have no digit, and the digits shift with the list so the first visible row is always 1.
- Left and right have one job per screen: next and previous in a message or photo, the tab in a list with tabs, less and more on a setting, the word while typing. The key hint or an arrow always says which.
- A press that does nothing says why, such as "This is the last message".
- Going back puts focus where it was.
- A press acts on release. A hold acts at 600 ms and cancels the press. Times are in `tokens.json`.

| Key | Press | Hold |
|---|---|---|
| Left softkey | Options for this screen | |
| Centre | The main action | |
| Right softkey | Back, or delete while typing | Clear the line while typing |
| Call | Call the focused name or number. On Home: call log | |
| End | Hang up, or go to Home | Power off, done by the platform |
| 1 to 9 | Open that row or tile. On Home: start dialling | On Home: call that quick key, except 5 |
| 5 | Money, in the menu | Three seconds on any screen: SOS |
| 0 | Space while typing | On Home: torch. While dialling: + |
| `*` | Symbols while typing | Read this screen aloud |
| `#` | Change typing language | On Home: "Quiet until". In a quiet mode: ring again |

Holding a digit while typing enters the digit itself. SOS on 5 is off while typing and during a call.

## Type

Anek Bangla covers Latin and Bangla. Use Anek Devanagari for Hindi and Nepali, Anek Tamil for Tamil, and Noto Sans for Arabic script, Thai, Khmer, Burmese and Sinhala. Sizes are in `tokens.json`. **They are a starting point from a pixel test, not from readers.** The reader test in [10-tests.md](10-tests.md) decides the final sizes. Text size has two settings, Regular and Large.

Give each script its own line height. Use the larger of the token value and the font's own ascent plus descent.

**Menu labels.** If a label is wider than 74 px at 15 px, use `menu_label_long`, 13 on 19. German, Italian and Russian need it. Never shorten a word with a dot.

**Line scripts up by their baseline**, not by the line box. Hindi sits higher than Latin in the same box.

## Right to left

Urdu mirrors the row: digit and icon on the right, time on the left. **Softkeys do not mirror**, because they sit above real keys. Numbers stay left to right.

## Screens

Every screen exists in both sizes. Build both in the same task.

| Screen | Main | Figma | Small | Figma |
|---|---|---|---|---|
| home | [png](../design/screens/home.png) | `6:2` | [png](../design/screens/s128-home.png) | `17:1017` |
| menu | [png](../design/screens/menu.png) | `6:66` | [png](../design/screens/s128-menu.png) | `17:1053` |
| dial | [png](../design/screens/dial.png) | `6:147` | [png](../design/screens/s128-dial.png) | `17:1127` |
| incoming-call | [png](../design/screens/incoming-call.png) | `6:204` | [png](../design/screens/s128-incoming-call.png) | `17:1166` |
| unknown-caller | [png](../design/screens/unknown-caller.png) | `6:223` | [png](../design/screens/s128-unknown-caller.png) | `17:1184` |
| in-call | [png](../design/screens/in-call.png) | `6:247` | [png](../design/screens/s128-in-call.png) | `17:1202` |
| calls | [png](../design/screens/calls.png) | `6:269` | [png](../design/screens/s128-calls.png) | `17:1221` |
| contact | [png](../design/screens/contact.png) | `6:349` | [png](../design/screens/s128-contact.png) | `17:1270` |
| messages | [png](../design/screens/messages.png) | `7:290` | [png](../design/screens/s128-messages.png) | `17:1312` |
| message-read-aloud | [png](../design/screens/message-read-aloud.png) | `7:356` | [png](../design/screens/s128-message-read-aloud.png) | `17:1353` |
| message-scam | [png](../design/screens/message-scam.png) | `7:378` | [png](../design/screens/s128-message-scam.png) | `17:1372` |
| message-write | [png](../design/screens/message-write.png) | `7:400` | [png](../design/screens/s128-message-write.png) | `17:1389` |
| options | [png](../design/screens/options.png) | `7:433` | [png](../design/screens/s128-options.png) | `17:1419` |
| money | [png](../design/screens/money.png) | `7:505` | [png](../design/screens/s128-money.png) | `17:1470` |
| money-send | [png](../design/screens/money-send.png) | `7:581` | [png](../design/screens/s128-money-send.png) | `17:1525` |
| money-confirm | [png](../design/screens/money-confirm.png) | `7:607` | [png](../design/screens/s128-money-confirm.png) | `17:1547` |
| money-session-pin | [png](../design/screens/money-session-pin.png) | `7:628` | [png](../design/screens/s128-money-session-pin.png) | `17:1565` |
| money-menu-changed | [png](../design/screens/money-menu-changed.png) | `7:657` | [png](../design/screens/s128-money-menu-changed.png) | `17:1583` |
| money-ledger | [png](../design/screens/money-ledger.png) | `7:681` | [png](../design/screens/s128-money-ledger.png) | `17:1600` |
| web | [png](../design/screens/web.png) | `8:582` | [png](../design/screens/s128-web.png) | `18:1482` |
| web-loading | [png](../design/screens/web-loading.png) | `19:2056` | [png](../design/screens/s128-web-loading.png) | `18:1527` |
| web-page | [png](../design/screens/web-page.png) | `8:643` | [png](../design/screens/s128-web-page.png) | `18:1544` |
| web-text-only | [png](../design/screens/web-text-only.png) | `19:2076` | [png](../design/screens/s128-web-text-only.png) | `18:1565` |
| web-server-choice | [png](../design/screens/web-server-choice.png) | `8:668` | [png](../design/screens/s128-web-server-choice.png) | `18:1583` |
| web-pair | [png](../design/screens/web-pair.png) | `19:2095` | [png](../design/screens/s128-web-pair.png) | `18:1616` |
| web-error | [png](../design/screens/web-error.png) | `8:713` | [png](../design/screens/s128-web-error.png) | `18:1636` |
| alarm-ringing | [png](../design/screens/alarm-ringing.png) | `8:732` | [png](../design/screens/s128-alarm-ringing.png) | `18:1653` |
| clock | [png](../design/screens/clock.png) | `8:750` | [png](../design/screens/s128-clock.png) | `18:1671` |
| radio | [png](../design/screens/radio.png) | `8:816` | [png](../design/screens/s128-radio.png) | `18:1716` |
| tools | [png](../design/screens/tools.png) | `8:864` | [png](../design/screens/s128-tools.png) | `18:1754` |
| alert | [png](../design/screens/alert.png) | `8:943` | [png](../design/screens/s128-alert.png) | `18:1803` |
| sos | [png](../design/screens/sos.png) | `8:961` | [png](../design/screens/s128-sos.png) | `18:1822` |
| first-run-language | [png](../design/screens/first-run-language.png) | `8:978` | [png](../design/screens/s128-first-run-language.png) | `18:1838` |
| settings | [png](../design/screens/settings.png) | `8:1050` | [png](../design/screens/s128-settings.png) | `18:1887` |
| settings-guard | [png](../design/screens/settings-guard.png) | `8:1116` | follow the list rules | |
| about | [png](../design/screens/about.png) | `21:1100` | [png](../design/screens/s128-about.png) | `21:2106` |
| start | [png](../design/screens/start.png) | `21:1165` | [png](../design/screens/s128-start.png) | `21:2151` |

### Modes, routines, next steps, sky, hints, typing

| Screen | Main | Figma | Small | Figma |
|---|---|---|---|---|
| quiet-until | [png](../design/screens/quiet-until.png) | `28:1096` | [png](../design/screens/s128-quiet-until.png) | `28:1157` |
| home-quiet | [png](../design/screens/home-quiet.png) | `28:1202` | [png](../design/screens/s128-home-quiet.png) | `28:1261` |
| while-quiet | [png](../design/screens/while-quiet.png) | `28:1299` | [png](../design/screens/s128-while-quiet.png) | `28:1345` |
| modes | [png](../design/screens/modes.png) | `28:1382` | [png](../design/screens/s128-modes.png) | `28:1448` |
| mode-sleep | [png](../design/screens/mode-sleep.png) | `28:1493` | [png](../design/screens/s128-mode-sleep.png) | `28:1559` |
| reply-text | [png](../design/screens/reply-text.png) | `30:2671` | [png](../design/screens/s128-reply-text.png) | `30:2728` |
| routines | [png](../design/screens/routines.png) | `28:1606` | [png](../design/screens/s128-routines.png) | `28:1672` |
| routine-text-back | [png](../design/screens/routine-text-back.png) | `28:1717` | [png](../design/screens/s128-routine-text-back.png) | `28:1775` |
| routine-when | [png](../design/screens/routine-when.png) | `28:1814` | [png](../design/screens/s128-routine-when.png) | `28:1893` |
| routine-suggest | [png](../design/screens/routine-suggest.png) | `28:1942` | [png](../design/screens/s128-routine-suggest.png) | `28:1962` |
| power-cut | [png](../design/screens/power-cut.png) | `28:1979` | [png](../design/screens/s128-power-cut.png) | `28:1996` |
| routine-log | [png](../design/screens/routine-log.png) | `28:2013` | [png](../design/screens/s128-routine-log.png) | `28:2069` |
| after-call | [png](../design/screens/after-call.png) | `29:1861` | [png](../design/screens/s128-after-call.png) | `29:1915` |
| say-name | [png](../design/screens/say-name.png) | `29:1954` | [png](../design/screens/s128-say-name.png) | `29:1972` |
| message-remind | [png](../design/screens/message-remind.png) | `29:1990` | [png](../design/screens/s128-message-remind.png) | `29:2023` |
| voice-reminder | [png](../design/screens/voice-reminder.png) | `29:2051` | [png](../design/screens/s128-voice-reminder.png) | `29:2069` |
| good-morning | [png](../design/screens/good-morning.png) | `29:2087` | [png](../design/screens/s128-good-morning.png) | `29:2138` |
| missed-call-means | [png](../design/screens/missed-call-means.png) | `30:2767` | [png](../design/screens/s128-missed-call-means.png) | `30:2825` |
| sky-dawn | [png](../design/screens/sky-dawn.png) | `29:2182` | [png](../design/screens/s128-sky-dawn.png) | `29:2241` |
| sky-morning | [png](../design/screens/sky-morning.png) | `29:2277` | [png](../design/screens/s128-sky-morning.png) | `29:2336` |
| sky-dusk | [png](../design/screens/sky-dusk.png) | `29:2372` | [png](../design/screens/s128-sky-dusk.png) | `29:2431` |
| sky-night | [png](../design/screens/sky-night.png) | `29:2467` | [png](../design/screens/s128-sky-night.png) | `29:2519` |
| colours | [png](../design/screens/colours.png) | `29:2553` | [png](../design/screens/s128-colours.png) | `29:2619` |
| colours-try | [png](../design/screens/colours-try.png) | `29:2664` | [png](../design/screens/s128-colours-try.png) | `29:2727` |
| key-hint-first | [png](../design/screens/key-hint-first.png) | `29:2773` | [png](../design/screens/s128-key-hint-first.png) | `29:2806` |
| key-hint | [png](../design/screens/key-hint.png) | `29:2836` | [png](../design/screens/s128-key-hint.png) | `29:2863` |
| home-hint | [png](../design/screens/home-hint.png) | `29:2887` | [png](../design/screens/s128-home-hint.png) | `29:2955` |
| write-bangla | [png](../design/screens/write-bangla.png) | `29:3003` | [png](../design/screens/s128-write-bangla.png) | `29:3042` |
| write-bangla-next | [png](../design/screens/write-bangla-next.png) | `29:3076` | [png](../design/screens/s128-write-bangla-next.png) | `29:3116` |
| write-bangla-spell | [png](../design/screens/write-bangla-spell.png) | `29:3151` | [png](../design/screens/s128-write-bangla-spell.png) | `29:3188` |

### Languages

All 16, with the menu on the main phone and Home on the small one. The words are drafts.

| Language | Menu | Figma | Small Home | Figma |
|---|---|---|---|---|
| English | [png](../design/screens/menu-en.png) | `40:1097` | [png](../design/screens/s128-home-en.png) | `40:1167` |
| Bangla | [png](../design/screens/menu-bn.png) | `40:1206` | [png](../design/screens/s128-home-bn.png) | `40:1276` |
| Hindi | [png](../design/screens/menu-hi.png) | `40:1313` | [png](../design/screens/s128-home-hi.png) | `40:1383` |
| Urdu | [png](../design/screens/menu-ur.png) | `40:1420` | [png](../design/screens/s128-home-ur.png) | `40:1490` |
| Arabic | [png](../design/screens/menu-ar.png) | `40:1527` | [png](../design/screens/s128-home-ar.png) | `40:1597` |
| French | [png](../design/screens/menu-fr.png) | `40:1634` | [png](../design/screens/s128-home-fr.png) | `40:1704` |
| Spanish | [png](../design/screens/menu-es.png) | `40:1741` | [png](../design/screens/s128-home-es.png) | `40:1811` |
| Portuguese | [png](../design/screens/menu-pt.png) | `40:1848` | [png](../design/screens/s128-home-pt.png) | `40:1918` |
| German | [png](../design/screens/menu-de.png) | `40:1955` | [png](../design/screens/s128-home-de.png) | `40:2025` |
| Italian | [png](../design/screens/menu-it.png) | `40:2062` | [png](../design/screens/s128-home-it.png) | `40:2132` |
| Russian | [png](../design/screens/menu-ru.png) | `40:2169` | [png](../design/screens/s128-home-ru.png) | `40:2239` |
| Indonesian | [png](../design/screens/menu-id.png) | `40:2276` | [png](../design/screens/s128-home-id.png) | `40:2346` |
| Vietnamese | [png](../design/screens/menu-vi.png) | `40:2383` | [png](../design/screens/s128-home-vi.png) | `40:2453` |
| Thai | [png](../design/screens/menu-th.png) | `40:2490` | [png](../design/screens/s128-home-th.png) | `40:2560` |
| Chinese, simplified | [png](../design/screens/menu-zh.png) | `40:2597` | [png](../design/screens/s128-home-zh.png) | `40:2667` |
| Swahili | [png](../design/screens/menu-sw.png) | `40:2704` | [png](../design/screens/s128-home-sw.png) | `40:2774` |

Typing in three scripts: English [png](../design/screens/write-en.png), Hindi [png](../design/screens/write-hi.png), French [png](../design/screens/write-fr.png), and `s128-write-` for the small phone.

### Night, large text, first language tests

| Screen | PNG | Figma |
|---|---|---|
| night-home | [png](../design/screens/night-home.png) | `10:1183` |
| night-menu | [png](../design/screens/night-menu.png) | `10:1195` |
| night-messages | [png](../design/screens/night-messages.png) | `10:1211` |
| night-money-confirm | [png](../design/screens/night-money-confirm.png) | `10:1221` |
| night-web-page | [png](../design/screens/night-web-page.png) | `10:1231` |
| night-unknown-caller | [png](../design/screens/night-unknown-caller.png) | `10:1246` |
| lang-bn-menu | [png](../design/screens/lang-bn-menu.png) | `10:1257` |
| lang-bn-money | [png](../design/screens/lang-bn-money.png) | `10:1327` |
| lang-hi-menu | [png](../design/screens/lang-hi-menu.png) | `10:1397` |
| lang-th-menu | [png](../design/screens/lang-th-menu.png) | `10:1467` |
| lang-ur-messages | [png](../design/screens/lang-ur-messages.png) | `10:1537` |
| large-messages | [png](../design/screens/large-messages.png) | `10:1646` |
| s128-night-home | [png](../design/screens/s128-night-home.png) | `18:1934` |
| s128-night-menu | [png](../design/screens/s128-night-menu.png) | `18:1944` |
| s128-night-messages | [png](../design/screens/s128-night-messages.png) | `18:1960` |
| s128-night-money-confirm | [png](../design/screens/s128-night-money-confirm.png) | `18:1968` |
| s128-bn-messages | [png](../design/screens/s128-bn-messages.png) | `18:1977` |
| s128-bn-money | [png](../design/screens/s128-bn-money.png) | `18:2022` |
| s128-bn-money-confirm | [png](../design/screens/s128-bn-money-confirm.png) | `18:2077` |
| s128-bn-unknown-caller | [png](../design/screens/s128-bn-unknown-caller.png) | `18:2095` |

## Landing page

A case study for makers and tech enthusiasts. It shows every screen and feature, in chapters.

| | Figma | PNG |
|---|---|---|
| Desktop, 1440 | `48:2187` | [png](../design/landing/landing-desktop.png) |
| Phone, 390 | `49:2522` | [png](../design/landing/landing-phone.png) |
| The other five moments of the day line | `78:7552` | `hero-0515`, `-0958`, `-1315`, `-1705`, `-2230` in `design/site/screens-2x/` |

Frames named "Not used" in Figma were rejected. Do not build from them.

**The look.** Small type, few kinds of element, generous space. The owner asked for this twice, so hold to it.

| Style | Desktop | Phone |
|---|---|---|
| Headline, once | 44 on 50 SemiBold | 32 on 37 |
| Chapter heading | 28 on 34 SemiBold | 23 on 29 |
| Line under it | 16 on 25 | 15 on 23 |
| Caption name | 15 on 22 SemiBold | 14 on 20 |
| Caption text, menu, buttons | 14 on 21 | 13 on 19, buttons 14 |

- Content is 1120 wide, with 88 above and below each chapter. On a phone the margin is 24, with 56 above and below.
- **One pattern for every chapter:** a heading, one line, a row of four screens at 240 wide, each with a name and one sentence. No cards, no numbers, no icons, no rules between columns.
- Chapters alternate between white and the raised grey. On white, a screen gets a hairline edge.
- On a phone, each chapter is one row that swipes sideways, with the next screen showing at the edge.
- **Photos are calm street and river scenes from South Asia,** with a real screen set into them. Never use a strongly warm or saturated photo: look for mist, rain, shade, blue hour and night, then cool and quieten whatever is left. As a check, the average colour strength (chroma in LAB) stays under 16 and the average yellow (b) under 5. No product shots, no circuit boards, no lone lamp posts, no stock technology pictures.
- The day line in the hero works with left and right. The screen, the sky and the sentence change with it, and it opens at the visitor's own hour.
- "Sixteen languages" shows words, not small copies of the menu. A change nobody can read is not worth showing.
- Screens are PNG at exact size, or live text in HTML where that is easy. Load each chapter's pictures only when it is near.
- Nothing on the page claims more than `PROGRESS.md` does. Links to "Try it" stay hidden until it works.
- Photo credits are in the footer and in `NOTICE`. Nobody in the photos is presented as a user.

### The other pages

Same look, same parts. Built and described in [14-website.md](14-website.md), which has the Figma nodes, the words and the measurements.

| Page | One job | Sky |
|---|---|---|
| Hardware | Does it fit my phone? | Morning |
| Port it | How much work is it? | Night |
| Try it | What is it like? | Dawn |
| Road | How real is it, and how can I help? | Dusk |

- Each page has its own hour of the sky, so they belong together and can still be told apart.
- Tables are plain, with hairlines, and at most four columns.
- Share pictures (`67:1094` to `67:1233`) carry "Design preview" until the same thing can be pressed in the browser. Then make new ones from the real screen.
