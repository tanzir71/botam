# Let the phone act, then explain

> Research of 18 December 2026. Where this and [01-decisions.md](01-decisions.md) differ, the decisions win. The differences: a second call gets through only if the first was a full ring, the reply goes out once in two hours instead of once in one, and it can also work outside a mode.

**Build silent modes that end by themselves and put the ringer back, and build them first.** They need no network and have already shipped on button phones. Next come a call log that offers the next step, a screen that dims at night, and quiet hours that let chosen people ring through. Automatic text replies to missed calls are worth including, but off by default, because each one spends the owner's money. A dark theme at sunset is fine as a look, but it will not save battery on these screens. No incoming call or text may ever open the microphone, send a location, pay or erase, because sender numbers can be faked. For Bangla, let people press each sound once on the normal a-to-z keys and let a word list choose the letters. For the direction keys, keep small arrows and a counter on screen for good. One warning covers everything below: **this research found no study that tested automatic features on a button phone, or with people who read little, and almost nothing from South East Asia.** The design rules come from smartphones, computers and old phone manuals.

## 1. Timed silent leads; most automation is unproven

How to read the grades. **Strong**: measured with people or instruments. **Some**: shipped on a button phone, or a small or indirect study. **None yet**: an idea only. The ranking is my judgement of need, cost and risk.

| # | Feature | Evidence | What it rests on, and the limits |
|---|---|---|---|
| 1 | **Silent with an end time**, then back to the earlier sound | Some | The [Nokia 6310i](https://www.manualslib.com/manual/112159/Nokia-6310i.html?page=60) did this for up to 24 hours. I found no count of phones left silent by mistake. |
| 2 | **Call log that offers the next step**: save, call back, remind me | Strong for the problem, none yet for the fix | In Pakistan, 35.5% of low-literate users' contact names were unreadable, against 0.48% for others ([30 people per group, 2021, smartphones](https://www.ncbi.nlm.nih.gov/pmc/articles/PMC8638994/)). In a Dhaka trial, 22 of 63 help requests were to save a contact ([10 rickshaw pullers given smartphones, 2018](https://ecommons.cornell.edu/server/api/core/bitstreams/e441977a-123e-41b2-8d31-41166e37088e/content)). |
| 3 | **Light screen by day, the same screen dimmed at night** | Strong for light, some for dimming | See "Day and night colours" below. |
| 4 | **Quiet hours** that repeat, with chosen people let through | Some | Standard on [iPhone](https://support.apple.com/en-kg/guide/iphone/set-up-a-focus-iphd6288a67f/15.0/ios) and [Android](https://support.google.com/android/answer/9069335). Two owners of a simple phone asked for it in [one 2026 forum thread](https://forum.mudita.com/t/feature-request-do-not-disturb/13119). No button phone confirmed. |
| 5 | **Prayer silent**, worked out offline | Some | One app that silences the phone for prayer shows [1M+ installs and 4.5 stars](https://play.google.com/store/apps/details?id=com.athanotify). Global and Android only; no Bangladesh figure. |
| 6 | **Automatic text reply to missed calls** | Some | The [Samsung SGH-A737](https://www.manualsdir.com/manuals/423149/samsung-sgh-a737hbaatt.html?page=85) keypad phone had an auto reply to calls or texts. No evidence of demand in South Asia. |
| 7 | **Headset or charger starts a mode** | Some for headset, none yet for charger | The [Micromax X225](https://www.manualslib.com/manual/990278/Micromax-X225.html?page=20) changed profile when a headset went in. |
| 8 | **Reminders that stay until marked done** | Some | Only 35.5% of 575 women using a Bangladeshi pregnancy and baby service listened carefully to every call ([2019 paper](https://pmc.ncbi.nlm.nih.gov/articles/PMC6727538)). Those were voice messages, not phone reminders. |
| 9 | **"Do this every night?"** after you do it by hand | Some | People accepted 102 of 179 rules their phone proposed ([16 people, 15 days, 2016, smartphones](https://research.birmingham.ac.uk/files/29201286/PrefMiner_Mining_User_s_Preferences_for_Intelligent_Mobile_Notification_Managemen.pdf)). One person who refused every rule was left out of the count. |
| 10 | **Scheduled power on and off** | Some | Shipped on the [Micromax X225](https://www.manualslib.com/manual/990278/Micromax-X225.html?page=20). Current phones not confirmed. |
| 11 | **Power-cut mode**, and an alarm that lights the torch | None yet | The cuts are real: rural Rajshahi lost power for [6 to 8 hours a day in August 2026](https://www.tbsnews.net/bangladesh/power-crisis-deepens-rural-areas-face-hours-long-load-shedding-1513056), a hot month. No source links cuts to phone habits. |
| 12 | **A meaning for a contact's missed call**, such as "Father: arrived" | None yet | The habit is documented in [Bangladeshi fieldwork from about 2007 to 2009](https://epicpeople.org/?p=70855). How common it is now is unknown. |
| 13 | **Themes that follow the hour, season or festival** | None yet | Only a [2003 Sony Ericsson patent](https://patents.google.com/patent/US7224963). No phone confirmed to have shipped it. |
| 14 | **Modes by place**, using the phone mast | None yet | Nokia tried it on smartphones and called it [experimental](https://blogs.windows.com/devices/2010/11/29/mobiles-get-smarter-nokia-situations/). |

**Popular ideas with no evidence yet.** The research found nothing on whether people want sunset dark themes, place-based modes or scheduled texts on these phones, or whether anyone records voice notes on them. It also found nothing on which ready-made modes people use most, or on modes for exams, night shifts, hospitals and shops. These are untested needs, not disproved ones, so do not pitch them as findings.

**What the phone can sense.** On one documented chip family (Quectel modules on the Unisoc 8910), the clock, keys, charger, headset, battery level, incoming calls and phone mast are all readable ([hardware manual](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf), [network calls](https://developer.quectel.com/doc/quecpython/API_reference/en/iotlib/net.html)). No public document confirms this for the T107, T117, T127 or ASR chips in popular phones, so ask the maker. Assume no light or motion sensor. The charger line only shows whether 5 volts is present, so **the phone cannot tell a power cut from an unplugged cable**. Dim quietly when charging stops; never announce "power cut".

## 2. Give each routine one start, one end, one undo

Ordinary people can handle simple rules. In one study, 72.1% of 226 people had never programmed, yet at least 80% solved most tasks ([2014, smart-home rules](https://scispace.com/pdf/practical-trigger-action-programming-in-the-smart-home-3k8docpusg.pdf)). Trouble starts when rules combine or never stop.

| Rule for the build | Why |
|---|---|
| Ship ready-made routines with an on/off switch. No blank rule builder. | Copying other people's rules was common on [IFTTT](https://www.doi.org/10.1145/2858036.2858556), a web service for such rules (2015 data) |
| One trigger per routine. Days of the week are a filter. No "and", "or", "not". | 21 of 42 people wrote the wrong rule when asked to join a place and a time ([2015, US online workers](https://hcrlab.cs.washington.edu/assets/pdfs/2015/huang2015ubicomp.pdf)) |
| Every mode has an end, set on the same screen as the start. "Until I turn it off" comes last. | In the same study 33 people wrote a rule to set the heating, and only 6 added the rule to turn it off |
| At the end, restore the sound that was on before, not a fixed default. | Nokia guides differ: the [6310i](https://www.manualslib.com/manual/112159/Nokia-6310i.html?page=60) restored the earlier profile, the [6100](https://www.manualsdir.com/manuals/490102/nokia-6100.html?page=99) a default. The first respects the owner. |
| Let the phone choose the word: "When" for a moment, "While" for a period. | 75.8% of answers expected a moment rule to act at once; far fewer did for a period rule ([60 people, same study](https://hcrlab.cs.washington.edu/assets/pdfs/2015/huang2015ubicomp.pdf); its text and chart disagree on the second figure). The wording fix is untested. |
| One mode at a time. A routine can never start another, and fires once per start. | Only 46.1% predicted an endless loop and 19.0% a repeat firing ([153 online participants, 2019](https://www.academia.edu/53339751/How_Users_Interpret_Bugs_in_Trigger_Action_Programming)) |
| Show what, why and until when: "Silent until 7:00. It is 22:00." One softkey undoes it. | My judgement; untested |
| "Pause all routines" is the first line of one flat, numbered list. | Flat lists beat deep menus for [people who could not read](https://microsoft.com/en-us/research/?p=164808) (abstract only, sample not shown). The pause line is my judgement. |
| Suggest one routine at a time, with Yes, Not now, Never. | The answers used in the [16-person trial](https://research.birmingham.ac.uk/files/29201286/PrefMiner_Mining_User_s_Preferences_for_Intelligent_Mobile_Notification_Managemen.pdf) above |

Each routine then needs only five fields: trigger, days, actions, end, and the settings to restore. These six starters cover the idea. All times are my starting values, not findings.

| Routine | Starts | Does | Ends |
|---|---|---|---|
| Night | 22:00 | Silent, dim screen, favourites ring | 06:00 |
| Prayer | Each prayer, on or off, shifted by minutes | Silent | After 20 minutes |
| Meeting or class | By hand | Vibrate | 30 minutes, 1 hour or 2 hours |
| Riding | By hand | Silent, optional text reply | 1 hour |
| Headset | Plug in | Headset sound level | Pull out |
| Low battery | 15% left | Dim, shorter screen time | Charger connected |

Hold # on the home screen to enter **and leave** silent. The Micromax X225 used hold # for silent, and one Nokia 8110 owner [edited system files](https://groups.google.com/g/bananahackers/c/qDQF0kxya7c) to get a one-key way out. Make "ring if the same person calls twice" a choice, not a default, because people who ring and hang up as a signal would set it off.

**Joined-up apps should offer, never act.** After an event, show up to three next steps. A missed call offers call back, text, or remind me. An unknown number that has called several times offers to be saved, with a spoken name. A stopped alarm offers the torch. A finished call offers a voice note. Only saving contacts has evidence behind its need.

### Missed-call replies need a spending cap

There is precedent. Samsung's keypad phone answered calls or texts with a message the owner wrote, though its guide does not say which calls. The [Aspera F26](https://www.manualslib.com/manual/1219187/Aspera-F26.html?page=26) could reject a call and send a text. In the closest study, [12 people](https://par.nsf.gov/servlets/purl/10379281) used an automatic replier for two weeks (2022, message replies on smartphones, not missed calls). Most liked it and felt less pressure to answer. They disliked replies sent by mistake, and some reasons guessed from sensors came across as creepy.

Two local facts change the design. Texts cost money: in 2021 a Bangla-script SMS cost 25 paisa and an English one 50, before tax ([Dhaka Tribune](https://www.dhakatribune.com/bangladesh/239111/sms-in-bangla-to-now-cost-only-25-paisa); 2026 prices not checked). A missed call can also be a complete message, so a reply is often pointless.

So build it this way. It is off until the owner turns it on, and it works only while a mode is running. It answers saved contacts only, which keeps out [one-ring fraud](https://www.gsma.com/solutions-and-impact/technologies/security/scams/scam-advice-wangiri-one-ring-fraud/), where strangers want their missed calls returned. It waits for a full ring of about 10 seconds, replies once per person per hour, and stops at 10 a day. It never answers texts, so two phones cannot reply to each other forever. The default text is fixed, in the cheaper Bangla script, and gives no reason or place: "I cannot answer now. I will call later." Every reply appears in Sent and in the count when the mode ends. The limits are my starting values.

### Day and night colours: dim the light, keep the contrast

Dark text on a light ground read faster even in a dim room: 85 milliseconds of viewing against 119 ([48 people, 2016, desktop monitor, English text](https://pmc.ncbi.nlm.nih.gov/articles/PMC5213401)). A [review of several studies](https://www.nngroup.com/articles/dark-mode/) also advises against dark as the default, though seven people with cloudy eyes read faster with light on dark. I found no such test in Bangla or on a small phone screen.

Dark does not save power on an LCD. On one 2010 phone a black screen used 74.2 mW and a white one 33.1 mW, while the backlight ran from 7.8 mW at its lowest to 414 mW at full ([measured, one smartphone](https://www.usenix.org/legacy/event/usenix10/tech/full_papers/Carroll.pdf)). **The honest battery feature is lower backlight and a shorter screen time.**

Ship a light look, the same look dimmed after sunset, and an optional dark look with larger, bolder text. Let dynamic themes change only the wallpaper and one accent colour, never text contrast. Sunset and prayer times can be worked out offline to [about a minute in theory](https://gml.noaa.gov/grad/solcalc/calcdetails.html), and [Adhan](https://github.com/batoulapps/Adhan) does prayer times under an MIT licence. Store a place per district, because times differ by up to 24 minutes across Bangladesh on the same day (the researcher's own calculation). Ask for the date after a battery swap, before any timed mode runs.

## 3. A faked number must never do harm

Caller numbers and sender names prove nothing. Illegal transmitters called SMS blasters can set any sender, and the GSMA lists unofficial reports of them in [Bangladesh, India, Pakistan and Vietnam](https://www.gsma.com/solutions-and-impact/technologies/security/wp-content/uploads/2019/03/FS.67-SMS-Blasters-Briefing-Paper.pdf). "Contacts only" therefore cuts nuisance but is not security. The warning case is a panic-button tracker for children and older people, with about 10,000 in the UK by the researchers' estimate. A text returned its location, and [a call silently opened its microphone](https://techcrunch.com/2019/05/10/gps-trackers-flaw/?guccounter=1).

| Action | Rule |
|---|---|
| Open the microphone, record, answer silently | Never automatic. Recording starts by key press, with a tone and a sign on every screen |
| Send location or phone mast | Only by key press on this phone |
| Pay, dial a USSD code, recharge, erase, change SIM or call forwarding | Never automatic |
| Place a call or send a text | Never automatic, except the capped reply above |
| SOS | Starts from a held key, then calls and texts a preset list. Doro's elder phone uses [3 seconds, then 5 seconds to cancel](https://www.doro.com/globalassets/inriver/resources/manual_doro_7010_en_v30_r20107.pdf) |
| Auto answer | Off by default. Chosen numbers only, after loud rings and a connect tone, with "Auto answer on" on the home screen. Doro ships a [list of up to 20](https://www.doro.com/globalassets/inriver/resources/manual_doro_780x_iup_en_v23_r21713.pdf) |
| Silence alarms, SOS or disaster alerts | Never, in any mode |
| Switch the phone on by schedule | Easy to suspend. Micromax warned owners about [aircraft](https://www.manualslib.com/manual/990278/Micromax-X225.html?page=20) |
| Hide a routine or its log | No setting may allow this |
| Change sound, vibration, brightness or wallpaper; show a note | Safe to automate |

"Start a voice note when this person calls" fails the first line, because someone else would decide when the microphone opens. It also matches the [warning signs of stalkerware](https://stopstalkerware.org/information-for-tech-companies/). Offer "Save a voice note about this call?" after hanging up instead. One legal explainer site says that secretly recording other people's calls is an offence in [Bangladesh](https://www.recordinglaw.com/world-laws/world-recording-laws/bangladesh-recording-laws/) and, with dishonest intent, in [Pakistan](https://www.recordinglaw.com/world-laws/world-recording-laws/pakistan-recording-laws/), and is treated as unlawful in [India](https://www.recordinglaw.com/world-laws/world-recording-laws/india-recording-laws/). The laws themselves were not read, so have a lawyer check.

## 4. Press each Bangla sound once

Phonetic is your decision, and the evidence leans the same way without proving it. In a Dhaka study, **72.9% of 131 low-income phone users wrote Bangla in Latin letters** ([2017; 70 used feature phones](http://www.asarif.com/pub/Arif_SMC2017_Low-Income.pdf)). No survey comparing phonetic with fixed layouts was found, and neither was any published Bangla phonetic T9 with measured results.

Avro, the common phonetic system, uses capitals to separate pairs such as ত and ট. A keypad has no easy capitals, but **both letters of each pair already sit on the same key**. The word list can choose between them.

| Key | Sounds | With 4 (h) pressed next |
|---|---|---|
| 2 abc | আ, ব, চ | ছ, ভ |
| 3 def | দ ড, এ, ফ | ধ ঢ |
| 4 ghi | গ, হ, ই ঈ | ঘ |
| 5 jkl | জ, ক, ল | খ, ঝ |
| 6 mno | ম, ন ণ, অ ও | (64 is also ng: ং ঙ ঞ) |
| 7 pqrs | প, র ড়, স | ফ, শ ষ, ঢ় |
| 8 tuv | ত ট, উ ঊ, ভ | থ ঠ |
| 9 wxyz | য, য়, ya-phala, ba-phala | |

The sounds come from [Avro's rule data](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/pyavrophonetic/resources/avrodict.json); the digits were added for this project. This table shows the main sounds only. The full one, with joined letters, is in section A1 of [the notes](research-notes/phonetic_bangla_and_key_hints.md); give that to the coding agent. As examples, 8864 gives তুমি, and 264 gives আমি first, then বই and আনি.

**Build three layers.** First, one press per sound, with the best word shown at once. Second, up to five choices in a row, picked with left and right; 0 accepts and adds a space. Third, a spell-it mode for names, where repeated presses cycle the letters on a key (8: ত থ ট ঠ). In Bangla mode, let # swap the last letter for its twin, since it normally [changes case](https://www.hmd.com/en_in/support/nokia-105-4g-2024-user-guide/keypad) and Bangla has none. Put hasanta, chandrabindu, bisarga and ৎ on key 1. Always offer "keep as typed" for people who want Latin letters. The swap key and spell-it mode are proposals; no study of them was found.

These figures are the researcher's own best-case estimates, not user results. They assume everyone spells as expected and uses only listed words.

| 20,000-word list | Right word first | In the top five |
|---|---|---|
| One spelling per word | 92.8% | 99.9% |
| With common spelling variants | 88.8% | 99.2% |

Variants still matter, because people write ভালো as [bhalo, balo or vlo](https://aclanthology.org/2024.findings-emnlp.859.pdf). Accept bh, v and b for ভ, ph and f for ফ, ee and i for ঈ, and dropped vowels, and rank the plain spelling first. A 20,000-word list covered about 90% to 95% of words in film subtitles (own calculation from [this list](https://raw.githubusercontent.com/hermitdave/FrequencyWords/master/content/2018/bn/bn_full.txt) and [this one](https://raw.githubusercontent.com/rspeer/wordfreq/master/wordfreq/data/large_bn.msgpack.gz)). Roughly one word in ten to twenty will be missing, so learning new words is needed from the first release.

**Licences.** For code, the cleanest source is [avro.py](https://raw.githubusercontent.com/hitblast/avro.py/main/pyproject.toml) (MIT or Apache, by its own statement). Keep the GPL [pyAvroPhonetic](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/LICENSE) code and [bn_BD](https://raw.githubusercontent.com/LibreOffice/dictionaries/master/bn_BD/COPYING) word list out of a permissive build. The rule table above was read from a pyAvroPhonetic file, so check it against avro.py and take the shipped rules from there. The [subtitle list](https://raw.githubusercontent.com/hermitdave/FrequencyWords/master/README.md) is CC BY-SA 4.0, so ship it as a separate, credited data file. The same method extends to Hindi: the open T9 keyboard TT9 already puts [त थ ट ठ together on key 8](https://raw.githubusercontent.com/sspanak/tt9/master/app/languages/definitions/Hindi.yml).

## 5. Arrows stay; worded hints come and go

New users do need help here. Of 90 low-literacy people in India, Kenya, the Philippines and South Africa, 48 did not understand scroll bars at first and 45 struggled with softkeys whose meaning changed ([2011](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/02/ToCHI2711_Medhi.pdf)). Nokia's [2001 Series 60 guide](https://dn760008.eu.archive.org/0/items/manualsonline-id-96b24367-0348-49d3-8aee-040c28cbf7d6/96b24367-0348-49d3-8aee-040c28cbf7d6.pdf) offers the clearest model: arrows appear only when there is more that way.

```
‹  Message 3/12  ›      both arrows: more each way
   Message 1/12  ›      first item: left arrow gone
   ...
▶ Next message          worded hint, early visits only
Options   Reply   Back  softkeys, always labelled
```

Give left and right one job per screen, and show it.

| Screen | Left and right | Mark |
|---|---|---|
| Open message, photo, day | Previous, next | ‹ 3/12 › in the title |
| List with tabs | Change tab | Arrows at the tab ends; [six tabs at most](https://docs.huihoo.com/symbian/nokia-symbian3-developers-library-v0.8/GUID-76FD2A71-E8A3-4C82-9704-3F7F6AD4DFD8.html) |
| Volume, brightness, time | Less, more | ‹ value › beside the setting |
| Typing | Choose a word | Arrows on the word row itself |
| Home | Two shortcuts the owner picks | Small icon at each screen edge |

A press that does nothing should say why, such as "Last message". Offer a spoken hint too. In a computer test with 42 adults, shortcut use was 66.6% when the key was spoken and 28.9% with normal menus, while extra visual cues did no better in a five-person pilot ([2007](https://www.dgp.toronto.edu/~ravin/papers/chi2007_learninghotkeys.pdf)).

**Nothing found proves that hints should fade.** In the one prototype that removed them after use, ten students said the removal did not help them remember ([2020, computers](https://vbn.aau.dk/ws/files/438685057/HCII2020_cameraready.pdf)). My starting rule is to show the worded hint on three visits, drop it once the key has been used twice, and bring it back from a help key. The arrows and counter never fade.

## Conclusion

Automation alone will not make this phone feel smart. Nokia phones could go silent on a timer long ago. None of the button phone guide pages read here describes a plain line saying what changed, why, and when it ends. That line is the original part, and the part to get right in Figma before adding routines.

Because the evidence is borrowed, test before adding more. Ask ten target users whether they accept a forced end, and whether "when" and "while" survive translation into Bangla. Have them type 20 real messages phonetically and log every spelling. Show callers the automatic reply and ask what they think happened. On a sample phone, measure the backlight current at each step, and confirm that headset and charger events reach your software. If they do not, the Headset routine drops out, Low battery ends on battery level instead, and the rest still stands.

The main figures on rule-writing, reading speed, screen power, contacts and rule suggestions were checked again at their source for this report. The rest come from notes made with a page-reading tool, so open the link before quoting one in public.
