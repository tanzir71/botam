# Tests

**19 December 2026:** The owner deferred test execution until further notice.
Keep the cases below. Continue publication privacy scans and build limits.

**Light for now (D31).** Nobody depends on Botam yet, so speed comes first. The day files name the few checks for each day, and the checks before a push should take under five minutes. Everything else is below, with the day it comes back.

## Always, from the day the feature exists

These are small, and they are never put off.

| Test | Pass |
|---|---|
| `tools/check_handover.py` and `tools/check_public.py` | All. Before every push |
| Port tests on the template and on every port here | All, and every broken port is caught |
| The test cases in `tests/fixtures/` for the part that changed, run through the C core | The same answers as the reference |
| PIN: run a money session, then search memory, storage and logs | Not found |
| No phone number, name or message text in a log | Not found |
| Every mode ends. Alarms, alerts and SOS sound in all of them | No exception in the random runs of the day |
| Nothing records, answers, shares a place or touches money because of someone else | No exception |
| Automatic texts | Ten a day at most, and two phones never answer each other for ever |
| A port holds no code that writes to flash, modem, calibration or IMEI storage | Symbol list and a reading |
| Emergency calls | The port's own path, read in the code. **Never call a live emergency number** |

## Put off, and when they return

Day 17 runs all of this in full. Add a line here whenever a day leaves something out.

| Test | Tool | Returns | Pass |
|---|---|---|---|
| Browser contact search and read aloud | Simulator, keyboard, pointer and touch | When testing resumes | Check 724, number matches, selecting and clearing at five sizes, English and Bangla local voices, missing voices, message warnings, key cancellation, and silence on PIN and unlock screens |
| Signed-in view of five issue forms | GitHub in the owner's browser | Before inviting reports | Each template opens with its fields. Day 1 checked YAML, repository paths and sign-in redirects |
| Chat preview without sending | Owner's chat composer | Before sharing | Title and picture match the page. Day 1 checked live metadata and all four preview images directly |
| Font fallback, bidirectional text, script sheets and glyph order against `hb-shape` | C text test and the reference shaper | Day 17 | Day 6 checked draft Home and Menu at both sizes. Compare all scripts, including mixed runs and Burmese, with native readers |
| Device pack loading, signed fonts and invalid pack fallback | Pack tools and C tests | Day 9 | Damaged input falls back safely. Day 3 verifies the maker preview checksum in the browser; fonts are built in |
| Remaining Web interruptions | Simulator and port | With Lens | Day 6 checked calls, storm and alarm on the offline sample. Repeat with charging changes and real network events |
| Tasks 1–7 with people | T033 | Day 11 | Observe real participants, including their own Bangla messages. Day 5 only tested the controls |
| Alarm and alert recovery, SOS delivery, sound and app locks | Port and device checks | Before enabling those services | Day 5 tests the visible interruption order, recall, snooze and cancellation within a session. Test wake, 24-hour retention, permissions, empty SOS lists and authentication on the target |
| Routine engine, overlapping modes and next steps | T028 C fixtures and restart tests | M2 | Day 5 has editable screens and three simulated triggers. Test real scheduling, clock changes, reply caps, all handoffs and hostile input before connecting any service |
| Draft recovery and learned words after restart | Storage tests | Day 11 | Day 4 keeps drafts and learned words in memory only. No secrets or number fields are learned |
| Hindi and French input, 2,000-word Bangla walk | Keypad tests and native readers | Day 17, before enabling more languages | Day 4 covers English, 38 phonetic cases and the first 50 Bangla words without a dictionary. Review the filtered subtitle list for remaining names and offensive suggestions |
| Real SMS, Guard decisions, ledger and provider sessions | Reference fixtures and device tests | As each engine opens, before connecting a network | The scam event and ledger are fixed samples. The PIN privacy test runs now. Check actual provider prompts, echo mismatches, secret replies and timeouts before enabling a real port |
| Smart dial and complete call decisions | C fixtures and simulator | Day 8 | Day 3 uses fixed suggestions and two sample callers. Check ranking, emergency exceptions, hidden numbers and blocked callers against the reference |
| Sound, vibration and persistence | Port and device checks | Before enabling them | Day 3 only changes the simulated call controls and keeps choices in memory |
| Physical mobile browsers and the optional SDL desktop window | Device check and native build | Day 17, or earlier on request | Press, hold and release work on real devices. Desktop touch emulation is a separate check |
| Long list timing, clipping across all primitives and extended row contents | Native part tests | Day 17 | Under 5 ms for a focus move on 1,000 rows. No split glyphs or missing digits |
| Compiler matrix and deliberate CI failures | Actions | Day 17 | Show a warning, bad fixture and oversized phone build each fail. Keep size output in the job log; no automatic comments |
| Golden images and complete language walks | T016 and T017 | Day 17 | Day 6 walks English and Bangla at both primary sizes, both text sizes, day and night. Compare with the approved designs and check other languages after review |
| Budget | ARM map and peak heap checks | Every phone build; full scenarios Day 10 | 768 KB of code, 4 MB of heap at peak. Day 7 checked the ARM allocator limit and host arena peak. Measure the device peak on hardware. |
| Nokia device verification | Owner's phone and T031 | As soon as the Day 7 build and exact phone are available | Verify startup, recovery, backlight, every key, 100 presses each and latency. Test USB scenarios separately. |
| Languages: Home and Menu in all 16 at both sizes | The same walk | Before any product turns one on | No cut word. Right to left mirrors rows, not softkeys |
| Other sizes: 128x128, 176x220, 240x240, 320x240 | The same walk | Before a maker uses one | No cut digit, no overlap, focus always visible |
| Products: every `products/` folder, Home, Menu and About | The same walk | Day 17 | Right name and colours, each text pair at least 4.5 to 1 |
| 10,000 random events against random routines, and 10,000 random menu changes | Property tests | Day 11, before people use it | Nothing the rules forbid. Alarms always sound |
| Power cut at every write | Storage test | Day 11 | At most the last record lost |
| Screens against approved images in `tests/golden/` | Simulator | Day 17 | No unexplained change |
| Fuzz: SMS, USSD, Lens, fonts, packs, 60 seconds each | Fuzz targets | Day 13 for SMS and USSD, before a real network. Day 17 for the rest | No crash |
| Windows, macOS and MSVC builds | Actions | Day 17, or when someone asks | Three documented commands work |

**Golden images come from the simulator after a person approves them against `design/screens/`.** Do not compare with the Figma PNG pixel by pixel, because text smoothing differs. Bars, rows and tiles must match Figma exactly. Text baselines may differ by one pixel.

## On every phone or board

Record each as pass, fail or untested in the device file. The Nokia demo can only do test 1 and the people tests.

| # | Test | Pass |
|---|---|---|
| 1 | Press every key while the key test screen is open | Each one is seen once, with no doubles in 100 presses |
| 2 | Call in and out on each local operator, on 4G | Clear both ways, VoLTE shown |
| 3 | Emergency call path, **using the operator's test method or a lab, never a live emergency number** | Opens with no SIM and from the lock screen |
| 4 | SMS in and out, long and in Bangla | No broken letters |
| 5 | Balance code that needs one answer | 20 of 20 |
| 6 | USSD menu with three steps | 20 of 20, or marked as not supported |
| 7 | Alarm from sleep with a web page open and memory full | 100 of 100 |
| 8 | Idle overnight on 4G | Under 10 mA on average |
| 9 | Incoming call while a page loads | Rings within 2 seconds of a second phone on the same operator called at the same time |
| 10 | Pull the battery while saving, 20 times | At most the last item lost |
| 11 | Read ten Lens pages in a row on a weak signal | No restart, calls still ring, data matches the counter within 10% |

The 10 mA figure is a first target. For comparison, Nokia's standby claims for the 8110 4G work out to about 2.5 to 3.7 mA.

## With people

Do them on the real Nokia on Day 11, where the screen and keys are honest. If there is no phone, do tasks 1 to 5 on the Try it page. Eight people are enough for the first round: four over 50, four who read little, at least half of them women.

1. Open Money with one key from Home.
2. Find a missed call and return it.
3. Say what the scam warning means.
4. Send Tk 500 to a saved person in the simulator.
5. Stop an alarm.
6. Make the phone quiet for one hour, then say when it will ring again.
7. Type three messages of their own in Bangla, by sound. Log every spelling they try, and the presses.
8. Look at an automatic text on a caller's phone and say what happened.
9. On the Nokia, read a message at arm's length in their own script: 15, 18, 19 and 22 px on the 3210 4G, and 12, 14 and 17 px on the 110 4G.

Pass: seven of eight finish tasks 1, 2 and 5 without help, and six of eight finish tasks 4, 6 and 7. If row text fails for anyone over 50 on either phone, make Large the default on that size.
