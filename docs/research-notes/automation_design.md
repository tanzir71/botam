# Designing routines ("when this happens, do that") for a 12 key phone

How to read these notes:
- **Evidence** = a study with people. **Shipping practice** = what a product does, which is not proof that it works. **Judgement** = my own reasoning.
- Figures were extracted from each linked page or PDF by a page-reading tool, not checked line by line against the original tables. Re-check any figure that will be quoted publicly.
- No source below tested routines on a keypad phone. Every step from these studies to a 12 key phone is an inference.

## 1. Shipping products: triggers, actions, presets, usage

### Takeaway
Products converge on a few named modes (sleep, driving, work, do not disturb) started by hand, time, place or an app. I found no vendor figures on which presets people use most.

### Cited Findings
- iOS 15 (shipping practice): the preset list has Do Not Disturb, Driving, Personal, Sleep and Work, with further options including Fitness, Gaming, Mindfulness and Reading — [Apple, set up a Focus](https://support.apple.com/en-kg/guide/iphone/set-up-a-focus-iphd6288a67f/15.0/ios)
- iOS 15: start methods are manual, voice, time, location, app, and a "smart" option that reads cues such as place and app use. Choosing a second Focus switches off the first, which implies one active at a time — [Apple, turn a Focus on or off](https://support.apple.com/guide/iphone/turn-a-focus-on-or-off-iph5c3f5b77b/15.0)
- Android (some steps need Android 14+): Do Not Disturb, Bedtime and Driving are the named examples, and custom modes can be added. Bedtime can follow a schedule or charging; Driving can start by itself — [Google Android Help](https://support.google.com/android/answer/9069335)
- Samsung: ready-made routines cover commuting to work, leaving work and getting ready for sleep. Its Customised Services feature analyses usage and can propose conditions such as waking, sleeping, driving and travelling abroad — [Samsung UK](https://www.samsung.com/uk/support/mobile-devices/how-to-use-routines-on-your-samsung-galaxy-device/)
- Samsung separates Modes (on/off from quick settings, can silence and restrict apps) from Routines (smaller if/then actions such as muting, Wi-Fi or brightness) — [Samsung US](https://www.samsung.com/us/support/answer/ANS10002538/)
- Nokia Situations (2010, Symbian) is the closest precedent for a Nokia-style phone. It sensed time, day, GPS, cell ID, known Wi-Fi and nearby Bluetooth, and could change the profile, open an app or bookmark, save power or switch Bluetooth off — [Nokia blog, 2010](https://blogs.windows.com/devices/2010/11/29/mobiles-get-smarter-nokia-situations/)
- IFTTT scale, not phone-specific: a September 2015 scrape held 224,590 shared programs from over 100,000 users, and copying other people's programs was common — [Ur et al., CHI 2016, abstract](https://www.doi.org/10.1145/2858036.2858556)
- IFTTT, earlier scrape: 67,169 recipes by 35,295 authors; the single most-used recipe had 25,200 activations — [Ur et al., CHI 2014](https://scispace.com/pdf/practical-trigger-action-programming-in-the-smart-home-3k8docpusg.pdf)

### Inferences
- Copying was common on IFTTT, which supports leading with ready-made routines rather than a blank builder.
- Time, cell ID, known Bluetooth device, charger and incoming call are triggers that can work offline. Cell ID is coarse, so "near home" should be described as approximate (judgement).
- One active mode at a time, as on iOS, removes most mode-versus-mode conflicts.

### Gaps
- No usage data by preset found for any product.
- Not researched: iOS Shortcuts automations, Tasker, MacroDroid, Moto Actions and Assist, Google Assistant Routines. I did not open their documentation.
- Samsung's two support pages do not list all triggers and actions, or say whether settings are restored when a routine ends. The Nokia page is also silent on how a situation ends.
- The Apple pages are the iOS 15 guide; later versions may differ. Android 15/16 differences were not confirmed.

## 2. Can ordinary people write rules, and what goes wrong?

### Takeaway
Most people can write a one-trigger, one-action rule, even without programming experience. Understanding drops sharply with two triggers, with rules that should switch themselves off, and with rules that interact.

### Cited Findings
**Ability**
- Evidence: 226 people did 10 tasks each; 72.1% had never programmed. At least 80% solved most tasks. Programming experience made no significant difference (p = .497), while older participants did worse (p = .040) — [Ur et al., CHI 2014](https://scispace.com/pdf/practical-trigger-action-programming-in-the-smart-home-3k8docpusg.pdf)
- Evidence: only 26% recognised that one of those tasks (Task G) could not be done as a single rule — [same paper](https://scispace.com/pdf/practical-trigger-action-programming-in-the-smart-home-3k8docpusg.pdf)
- Evidence: 318 people proposed 1,590 smart-home behaviours. 995 (62.6%) needed programming, and 77.9% of those needed just one trigger and one action — [same paper](https://scispace.com/pdf/practical-trigger-action-programming-in-the-smart-home-3k8docpusg.pdf)

**Event versus state** (an event is a moment, such as 10:00; a state lasts, such as "between 3 and 4")
- Evidence, 60 people: 75.8% expected an event rule to start at the moment of the event, but only 36.7% expected a state rule to start when the state began — [Huang and Cakmak, UbiComp 2015](https://hcrlab.cs.washington.edu/assets/pdfs/2015/huang2015ubicomp.pdf)
- Evidence, 42 people: asked for a rule joining "arrive at work" and "9:00 am", 50% built a wrong one and 21% built the intended one. With one event plus one state, 71% were right — [same paper](https://hcrlab.cs.washington.edu/assets/pdfs/2015/huang2015ubicomp.pdf)

**Rules that never turn off**
- Evidence, 42 people: 33 wrote a rule to switch heating on, and only 6 also wrote one to switch it off — [same paper](https://hcrlab.cs.washington.edu/assets/pdfs/2015/huang2015ubicomp.pdf)
- Evidence, same group: on whether a thermostat would switch off when the snow stopped, opinion split 64% no, 36% yes — [same paper](https://hcrlab.cs.washington.edu/assets/pdfs/2015/huang2015ubicomp.pdf)

**Bugs people fail to predict.** Evidence, 153 online participants. Percent who correctly predicted what the rules would do — [Brackenbury et al., CHI 2019](https://www.academia.edu/53339751/How_Users_Interpret_Bugs_in_Trigger_Action_Programming)

| Problem | Correct, fixed rules | Correct, buggy rules |
|---|---|---|
| Two near-simultaneous events, order matters | 83.6% | 22.4% |
| Action takes time and fires again | 47.6% | 19.0% |
| Priority between rules | 59.5% | 40.5% |
| Infinite loop | 59.9% | 46.1% |
| Opposing actions alternate | 60.5% | 48.7% |
| Event and state swapped | 82.7% | 60.9% |
| No rule to undo the action | 86.2% | 63.8% |

- The same authors advise flagging risky rules while they are being made, simulating outcomes, and avoiding "not", which participants misread — [Brackenbury et al.](https://www.academia.edu/53339751/How_Users_Interpret_Bugs_in_Trigger_Action_Programming)
- Huang and Cakmak advise blocking rules with several events, warning when an action will not undo itself, and wording lasting rules as "while". They proposed these fixes but did not test them — [Huang and Cakmak](https://hcrlab.cs.washington.edu/assets/pdfs/2015/huang2015ubicomp.pdf)

### Inferences
How a simple system can avoid each mistake (judgement built on the findings above):

| Mistake | Design that prevents it |
|---|---|
| Event versus state confusion | The phone sorts them, not the user. Moments use "When"; lasting things use "While". |
| Rule never turns off | Every lasting change must have an end, chosen on the same screen as the start. |
| Two events joined | Allow one trigger only. Offer days of the week as a filter, not as a second trigger. |
| Conflict between rules | One mode at a time. At save, name the clash and ask which wins. |
| Loops | A routine's action can never start another routine. |
| Repeated firing | Fire once each time the trigger begins, with a short rest before it can fire again. |
| "Not" | Do not offer it. Use positive pairs such as "arrive" and "leave". |

### Gaps
- Work after 2019 was not read. Search surfaced a 2023 paper on how trigger wording is understood ([arXiv 2310.06509](https://arxiv.org/pdf/2310.06509)), which I did not open.
- Exact per-task success rates in Ur et al. are only in a chart.
- None of these papers, as extracted, reports results by reading level. Success among people who read little may well be lower. No figure found.

## 3. How should a mode end?

### Takeaway
iOS and Android both offer timed endings at the moment of switching on. I found no study measuring how often phones are left silent by mistake, so the case for mandatory endings rests on the "never turns off" findings in section 2.

### Cited Findings
- iOS 15 offers three endings when Do Not Disturb is switched on: one hour, until evening, or until leaving the current place — [Apple](https://support.apple.com/guide/iphone/turn-a-focus-on-or-off-iph5c3f5b77b/15.0)
- Android lets the quick-settings switch run until turned off, run for a set time (for example 15 minutes or 2 hours), or ask each time. Time rules also have an alarm override — [Google](https://support.google.com/android/answer/9069335)
- **Repeated callers:** iOS lets through a second call from the same person within **3 minutes** — [Apple](https://support.apple.com/en-kg/guide/iphone/set-up-a-focus-iphd6288a67f/15.0/ios). Android uses **15 minutes** — [Google](https://support.google.com/android/answer/9069335). Samsung also uses 15 — [AARP](https://www.aarp.org/personal-technology/smartphone-focus-and-dnd-settings/)
- **Favourites:** iOS can admit everyone, no one, favourites or all contacts — [Apple](https://support.apple.com/en-kg/guide/iphone/set-up-a-focus-iphd6288a67f/15.0/ios)
- Opinion, consumer advice: AARP warns that people forget which Focus is on and so miss calls — [AARP](https://www.aarp.org/personal-technology/smartphone-focus-and-dnd-settings/)
- Evidence, abstract only: people change ringer mode to avoid interruption, to avoid disturbing others, and to catch important alerts. Without a signal they are less likely to attend to notifications straight away — [Chang and Tang, MobileHCI 2015](https://www.microsoft.com/en-us/research/?p=168706)
- Evidence, 34 Android users in Taiwan over 14 days: 57.1% of 168,262 notifications arrived on vibrate, 38.3% on normal, 4.6% on silent. Participants had been told to limit silent mode to eight hours a day, so 4.6% is not a natural rate — [Chang et al., MobileHCI 2019](https://people.cs.nycu.edu.tw/~armuro/pubs/chang-et-al-2019-mobilehci.pdf)

### Inferences
- Make a timed ending the default, with "until I turn it off" last in the list.
- Vibrate is a safer default than full silence for a meeting mode, since some signal remains.
- "Until I leave" depends on cell ID on a phone without GPS. Always pair it with a latest end time (judgement).
- Alarms should always sound, whatever the mode (judgement).
- No source compares 3 and 15 minutes. 15 is kinder to a slow redialler but lets more unwanted calls through. Where people ring and hang up as a signal, either window may trigger falsely. Test this locally.

### Gaps
- **Whether repeated callers is on by default is not stated on any Apple, Google or AARP page I read.** From memory, unverified: both platforms ship with it on. Check on a device before relying on it.
- "Until the next alarm" was not confirmed as an ending on either platform; Google documents only the alarm override on time rules.
- No measured rate of phones left on silent by mistake was found.

## 4. Suggesting a routine without nagging

### Takeaway
One small field trial found people accepted just over half of the rules their phone proposed. It asked for consent in plain words and offered Yes, Not now and Never.

### Cited Findings
- Evidence: PrefMiner proposed 179 notification rules over 15 days and 102 (56.98%) were accepted. 18 people joined and 16 were analysed; one of the two left out had dismissed every rule, so true acceptance is somewhat lower — [Mehrotra et al., UbiComp 2016](https://research.birmingham.ac.uk/files/29201286/PrefMiner_Mining_User_s_Preferences_for_Intelligent_Mobile_Notification_Managemen.pdf)
- Evidence: acceptance varied from roughly 20% to 80% per person, and about 70% of people accepted at least half. "Not now" brought a rule back at the next daily run; "Never" blocked it for good — [same paper](https://research.birmingham.ac.uk/files/29201286/PrefMiner_Mining_User_s_Preferences_for_Intelligent_Mobile_Notification_Managemen.pdf)
- Rules were computed once a day while the phone was charging and idle. A pattern had to appear at least once in two days — [Mehrotra et al., GetMobile](https://discovery-pp.ucl.ac.uk/id/eprint/10051130/1/Mehrotra_PrefMiner_GetMobile.pdf)
- The team favoured being right over being complete: at 80% confidence, precision was above 90% while recall was about 35% — [same article](https://discovery-pp.ucl.ac.uk/id/eprint/10051130/1/Mehrotra_PrefMiner_GetMobile.pdf)

### Inferences
- Copy the three answers, but bring "Not now" back after weeks, not the next day (judgement).
- "Same thing three days running" is a sensible starting threshold, not an evidenced one.
- Ask straight after the person does the action by hand, when the reason is obvious, and never during a call or typing (judgement).

### Gaps
- PrefMiner filtered notifications on smartphones; it did not propose modes or use a keypad.
- Interruption cost was not researched. I have no sourced figure for it.
- No acceptance data from Apple, Samsung or Google was found.

## 5. Showing what ran and why, undo, and pausing everything

### Takeaway
Products show that a mode is on; the pages I read say little about why it started. Researchers recommend after-the-fact explanations, but I found no test of them on phones.

### Cited Findings
- iOS puts the active Focus icon in the status bar and on the Lock Screen, where holding it gives a way to turn it off. Contacts can see that notifications are silenced — [Apple](https://support.apple.com/guide/iphone/turn-a-focus-on-or-off-iph5c3f5b77b/15.0)
- Samsung shows the active mode on the lock screen, posts a notification for a running routine that opens its details, and lists running routines in the app — [Samsung UK](https://www.samsung.com/uk/support/mobile-devices/how-to-use-routines-on-your-samsung-galaxy-device/)
- Brackenbury et al. recommend tools that explain afterwards why an unwanted behaviour fired — [CHI 2019](https://www.academia.edu/53339751/How_Users_Interpret_Bugs_in_Trigger_Action_Programming)

### Inferences (all judgement)
- Idle screen: icon plus end time, for example "Silent until 7:00".
- When a routine runs: one line giving what and why, for example "Silent. It is 22:00", with one soft key to undo.
- Undo restores the earlier settings and skips the routine until its next start. After repeated undos, offer to delete it.
- "Pause all routines" sits first in the routines list and shows on the idle screen while on.
- Keep a short plain list of recent runs; missed calls during a mode should be marked as such.

### Gaps
- No evidence found on undo, pause-all or history screens. MacroDroid, Tasker and IFTTT logs were not checked.

## 6. Low-literacy users, older users and feature phones

### Takeaway
I found no study of automation or programming by example with low-literacy users or on feature phones. The nearest evidence is about menus: long flat lists beat deep ones.

### Cited Findings
- Evidence: with non-literate users in Bangalore, a 40-item list spread over seven pages was faster and more accurate than a menu four levels deep — [Microsoft Research, list vs hierarchical UIs](https://microsoft.com/en-us/research/?p=164808)
- Evidence: older participants had lower success at writing rules (p = .040) — [Ur et al., CHI 2014](https://scispace.com/pdf/practical-trigger-action-programming-in-the-smart-home-3k8docpusg.pdf)

### Inferences
- Put all routines in one flat, numbered list with an icon each, not under categories.
- Spoken prompts for the current line are worth testing (judgement; not evidenced here).
- Programming by example could be limited to "Do this again every day?" after a manual action, which needs no rule-writing.

### Gaps
- Only one search covered this whole question, so absence of results is weak evidence that nothing exists.
- The Microsoft page is an abstract with no sample size or percentages.

## 7. Rules for a 12 key phone

| # | Rule | Basis |
|---|---|---|
| 1 | Ship a short list of ready-made routines (sleep, meeting, driving, do not disturb) that people switch on and adjust. No blank builder on the first screen. | Evidence (copying was common) plus shipping practice |
| 2 | One trigger per routine. No "and", "or" or "not". | Evidence: 50% got two events wrong; "not" was misread |
| 3 | Every lasting change has an end, set on the same screen. Timed is the default. | Evidence: only 6 of 33 wrote the off rule |
| 4 | Say "When" for moments and "While" for periods. The phone chooses the word. | Evidence for the confusion; the wording fix is untested |
| 5 | One mode at a time. A new one replaces the old and says so. | Shipping practice (iOS); evidence that priority is misread |
| 6 | Routines cannot start other routines, and each fires once per start. | Evidence: only 46% predicted loops, 19% re-firing |
| 7 | If a request cannot be done, say so and offer the nearest routine. | Evidence: 26% spotted an impossible task |
| 8 | Favourites and repeated callers can get through silence. Alarms always sound. | Shipping practice for callers; judgement for alarms |
| 9 | Suggest only after a clear pattern, one at a time, with Yes, Not now and Never. | Evidence, 16 people; timing is judgement |
| 10 | Always show the active mode, why it started and when it ends, with one key to undo. | Shipping practice for the icon; the rest is judgement |
| 11 | "Pause all routines" is the first item in the list. | Judgement |
| 12 | One flat numbered list, with icons. No nested menus. | Evidence, non-literate users, sample size not seen |

Test first with target users: rule 3 (do people accept a forced end?), rule 4 (do "When" and "While" survive translation?) and rule 8 (3 versus 15 minutes).
