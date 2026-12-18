# Safety limits, display evidence and hardware signals for automatic features on a button phone

Labels used below: **[measured]** = experiment or instrument reading; **[vendor]** = maker's own document; **[secondary]** = news or explainer, not the law text or paper itself; **[own calc]** = calculated for these notes. Legal points are orientation, not legal advice. Research date 18 December 2026.

## 1. SMS and call triggers: can the sender be faked, and have SMS commands been abused?

### Takeaway
A sender name or caller number is not proof of who is calling or texting in any of the three countries. An incoming SMS or call may change harmless local settings, but it must never open the microphone, reveal location, answer, send, pay or erase. SMS-commanded trackers and SMS-controlled apps have already been abused in exactly these ways.

### Cited Findings

**Faking the sender**
- An SMS blaster lets its operator set any sender, name or number, along with the message text. It poses as a 4G cell, pushes the phone down to 2G and delivers the SMS there — [GSMA FS.67](https://www.gsma.com/solutions-and-impact/technologies/security/wp-content/uploads/2019/03/FS.67-SMS-Blasters-Briefing-Paper.pdf)
- 2G has no mutual authentication and ciphering is optional, so 2G-only devices can be hit with no downgrade step — [GSMA FS.67](https://www.gsma.com/solutions-and-impact/technologies/security/wp-content/uploads/2019/03/FS.67-SMS-Blasters-Briefing-Paper.pdf)
- GSMA names Bangladesh, Pakistan, India and Vietnam among countries with unofficial reports of blasters being shown, used or sold. It gives no case details for them — [GSMA FS.67](https://www.gsma.com/solutions-and-impact/technologies/security/wp-content/uploads/2019/03/FS.67-SMS-Blasters-Briefing-Paper.pdf)
- GSMA advises device makers to flag SMS that arrived over an unencrypted link and to offer a 2G off switch — [GSMA FS.67](https://www.gsma.com/solutions-and-impact/technologies/security/wp-content/uploads/2019/03/FS.67-SMS-Blasters-Briefing-Paper.pdf)
- India: a government system launched 22 October 2024 blocked about 1.35 crore (13.5 million) calls in its first 24 hours. These were 90% of international calls arriving with Indian numbers. The release admits fraudsters may still get through by other means — [PIB](https://pib.gov.in/PressReleasePage.aspx?PRID=2067113)
- Bangladesh: in October 2016 BTRC said gangs were calling from copies of its own landline and mobile numbers, and that some SMS went out under its name — [Dhaka Tribune](https://www.dhakatribune.com/bangladesh/crime/7543/btrc-asks-citizens-to-be-aware-of-fraud-calls-or)
- Bangladesh, September 2026: the Chief Whip told parliament he received money requests (Tk 25,000 to 50,000) that appeared to come from three MPs' numbers. The method (hack, clone or spoof) was not established — [Prothom Alo](https://en.prothomalo.com/bangladesh/politics/lsjv4jgzcr)

**SMS commands that were abused or created risk**
- Closest precedent: a white-label panic-button tracker for children and older people, about 10,000 units in the UK (researchers' estimate). A keyword SMS returned live location, a call opened the microphone with no alert, and another command cut the cell signal — [TechCrunch, May 2019](https://techcrunch.com/2019/05/10/gps-trackers-flaw/?guccounter=1)
- The PIN on that tracker was off by default, and a remote reset worked without it. The researchers said only a recall could fix it — [TechCrunch](https://techcrunch.com/2019/05/10/gps-trackers-flaw/?guccounter=1)
- Cerberus (Android) used SMS to lock, unlock, photograph or wipe a lost phone. Google's SMS permission rules shut out security and device-locator apps (January 2019) — [Android Authority](https://www.androidauthority.com/google-sms-calling-permissions-cerberus-940353/)
- Cerberus has since been named as stalkerware in academic and industry reporting. Listed functions include silent photos, audio recording, and triggers on boot, unlock, network change and geofence — [GBHackers, May 2026, secondary](https://gbhackers.com/cerberus-stalkerware-hits-google-play/amp/)
- Button phones can carry hidden SMS behaviour from the factory. A 2021 test of five cheap models found one (DEXP SD2810) sending premium SMS and intercepting the confirmation SMS, one (Irbis SF63) running commands fetched from a server, one (F+ Flip 3) texting its IMEI and IMSI to hardcoded numbers, and one (itel it2160) reporting IMEI and base station at activation. The Inoi 101 was clean — [The Record](https://therecord.media/malware-found-preinstalled-in-classic-push-button-phones-sold-in-russia)

**Safeguards real products used**
- ESET's SMS commands carry a password in the message text. ESET advised a separate SMS password rather than the main one. A forum user noted the commands can be visible on the target phone — [ESET forum](https://forum.eset.com/topic/9287-android-mobile-security-sms-remote-commands/)
- Doro reverses the direction. The phone's owner holds a key for about 3 seconds, and only then does the phone text and call a preset list. A 5-second delay allows cancelling — [Doro 7010 manual, vendor](https://www.doro.com/globalassets/inriver/resources/manual_doro_7010_en_v30_r20107.pdf)

### Inferences
- "Contacts only" is a nuisance filter, not a security check, because a forged sender matches the contact entry.
- A PIN in an SMS is plain text, stays in the sender's sent box, and can be reused by anyone who sees it. A one-time code would be safer but is hard to use on a keypad.
- Suggested rule, by what happens if the sender is forged:

| Action started by an incoming call or SMS | Harm if sender is forged | Suggested rule |
|---|---|---|
| Change ringtone, loudness, vibration, screen or theme; show a saved note; raise a reminder | Nuisance | Allow |
| Ring through silent mode for chosen contacts | Nuisance, noise at a bad time | Allow, owner opts in per contact, with a limit such as two per hour |
| Fixed auto-reply text ("I am driving") | SMS cost, reveals the person is busy | Allow for contacts, one reply per sender per hour, shown in the sent box |
| Loud ring to find a lost phone | Nuisance | Allow with a keyword, shows who asked |
| Send location or cell ID | Stalking | Block as an SMS trigger; allow only from a key press on the phone |
| Open the microphone, record, auto answer without a list | Covert listening | Block |
| Erase, change SIM or call-forward settings, USSD, mobile money | Loss of data or money | Block |

- The firmware should keep a visible log of every automatic action, because past button-phone malware worked by staying silent.

### Gaps
- No PTA (Pakistan) notice on caller ID spoofing was opened. Only the GSMA listing covers Pakistan here.
- No measured rate of SMS sender spoofing was found for any of the three countries.
- Samsung's old SMS remote controls and Mobile Tracker were not checked.
- No public case was found of SMS command abuse on a South Asian button phone specifically.

## 2. Covert audio: law, stalkerware rules, and the "voice note when X calls or texts" idea

### Takeaway
Recording your own call sits in a grey or mostly tolerated zone in all three countries. Recording other people's talk without their knowledge does not. A recording that starts because someone else called or texted matches the working definition of stalkerware unless the phone's holder sees it and agrees each time. Replace it with a prompt the holder must accept by key press.

### Cited Findings

**Bangladesh** (from one legal explainer, last checked by it 30 September 2026; law texts not opened)
- Telecommunication Act 2001, section 71, as rewritten by Act No. 51 of 2026: eavesdropping by telecom apparatus on two or more *other* people. Up to 2 years, a fine up to Tk 1.5 crore, or both — [RecordingLaw Bangladesh, secondary](https://www.recordinglaw.com/world-laws/world-recording-laws/bangladesh-recording-laws/)
- The same page reads section 71 as not covering someone recording their own call, and says no court ruling settles it — [RecordingLaw Bangladesh](https://www.recordinglaw.com/world-laws/world-recording-laws/bangladesh-recording-laws/)
- Article 43 of the Constitution protects privacy of communication. The Personal Data Protection Act 2026 treats voice as personal data (section 5) but exempts personal and household use (section 24) — [RecordingLaw Bangladesh](https://www.recordinglaw.com/world-laws/world-recording-laws/bangladesh-recording-laws/)
- The 2026 telecom amendment act does exist: rights groups criticised its section 97A (state interception) in July 2026. Their letter does not cover section 71 — [HRW](https://www.hrw.org/news/2026/07/28/joint-letter-to-prime-minister-tarique-rahman-re-surveillance-and-interception-in)

**India**
- A participant may record their own call under case law (*R.M. Malkani*, 1973; *Rayala*, AP High Court 2008). Recording a conversation you are not part of is treated as unlawful interception — [RecordingLaw India, secondary](https://www.recordinglaw.com/world-laws/world-recording-laws/india-recording-laws/)
- Contradicting view: the Chhattisgarh High Court held on 5 October 2023 (*Aasha Lata Soni v. Durgesh Soni*) that a husband's secret recording of his wife's phone conversation breached Article 21 privacy, and refused its use — [LiveLaw](https://www.livelaw.in/high-court/chattisgarh-high-court/chhattisgarh-high-court-ruling-recording-telephonic-conversations-without-consent-violates-privacy-right-article-21-240133)
- Bharatiya Nyaya Sanhita 2023, section 78 (stalking) covers monitoring electronic communications. Up to 3 years on first conviction — [RecordingLaw India](https://www.recordinglaw.com/world-laws/world-recording-laws/india-recording-laws/)

**Pakistan**
- PECA 2016, section 19: unauthorised interception by technical means with dishonest intention. Up to 2 years, a fine up to Rs 500,000, or both — [RecordingLaw Pakistan, secondary](https://www.recordinglaw.com/world-laws/world-recording-laws/pakistan-recording-laws/)
- PECA section 24 (cyber stalking) covers monitoring or spying on a person to coerce or harass. Up to 3 years, a Rs 1 million fine, or both — [RecordingLaw Pakistan](https://www.recordinglaw.com/world-laws/world-recording-laws/pakistan-recording-laws/)
- Press reports of 10 March 2026 say the Supreme Court found that secretly recording a private conversation and using it in court violated Article 14. The reports do not say whether a participant's own recording is covered — [RecordingLaw Pakistan](https://www.recordinglaw.com/world-laws/world-recording-laws/pakistan-recording-laws/)

**Stalkerware rules**
- The Coalition Against Stalkerware looks at two things: the device user's consent, and explicit, persistent notice. Knowing the passcode or holding the phone does not count as consent — [Coalition Against Stalkerware](https://stopstalkerware.org/information-for-tech-companies/)
- Its warning signs include recording activity or remote control without continuous knowledge, hiding that the app is installed, and blank or random names — [Coalition Against Stalkerware](https://stopstalkerware.org/information-for-tech-companies/)
- Google Play requires a persistent notification and a clear icon for monitoring apps, and bans cloaked tracking. Tracking a spouse is barred even with their agreement. Only parental and enterprise tools are exempted — [Google Play policy](https://support.google.com/googleplay/android-developer/answer/10065487?hl=en)

### Inferences
- "Start a voice note when X calls or texts" fails on three counts. X's number can be forged (section 1). The trigger lets a person outside the phone decide when the microphone opens, which is how the 2019 tracker was misused. It may also record bystanders who never agreed.
- A safe replacement: after a call with X ends, show "Save a voice note about this call?" Recording starts only on a key press, with a start tone, a red bar on every screen, the key light on, and a time limit.
- Call recording, if offered at all: started by hand on each call, spoken or tone notice to both sides, no "record all" setting, and off by default. It should be a build option so a maker can remove it for a given country.
- No hidden mode of any kind: no setting should be able to remove the recording sign or the log entry.
- A shared or gifted phone is a real risk. If any monitoring feature exists (for example SOS contacts), show it on the home screen of the phone being monitored.

### Gaps
- Act texts were not read directly; a local lawyer should confirm every section above. For India, check the penalty for private interception in the Telecommunications Act 2023 directly, since the explainer says it found no direct private offence.
- Apple's policy on hidden recording was not opened.
- The ProPakistani report of the March 2026 Supreme Court judgment could not be opened, so the case name and reasoning are missing.

## 3. Auto answer: where it exists and its risks

### Takeaway
Auto answer is a normal function that the phone modules already support, and an elder-care maker ships it. The safe form answers only numbers on a short list the owner sets, in loud speaker mode, after audible ringing.

### Cited Findings
- Doro 780X (IUP) answers automatically, in speaker mode, only for numbers on a list of up to 20. The owner sets the ringing time first — [Doro 780X manual, vendor](https://www.doro.com/globalassets/inriver/resources/manual_doro_780x_iup_en_v23_r21713.pdf)
- Doro warns that speaker mode can be extremely loud, so the phone must not be held to the ear — [Doro 780X manual](https://www.doro.com/globalassets/inriver/resources/manual_doro_780x_iup_en_v23_r21713.pdf)
- The Doro 7010 manual has no auto answer in the part that was read (about 80% of it), so the function is not on every elder phone — [Doro 7010 manual](https://www.doro.com/globalassets/inriver/resources/manual_doro_7010_en_v30_r20107.pdf)
- Quectel's voice API has an auto-answer call. On EC600U and EG915U its value counts rings (0 to 255). For VoLTE, 0 is off and any other value is on — [QuecPython voiceCall, vendor](https://developer.quectel.com/doc/quecpython/API_reference/en/iotlib/voiceCall.html)
- A call that opened the microphone silently is the flaw that made the 2019 trackers listening devices — [TechCrunch](https://techcrunch.com/2019/05/10/gps-trackers-flaw/?guccounter=1)

### Inferences
- Auto answer equals a remote microphone if it is silent. A forged caller number gets past a list, so the ring and loud connect tone are the real protection, not the list.
- Suggested limits: off by default; chosen numbers only; never for hidden numbers; not allowed in silent mode; at least three audible rings; a connect tone and full-screen "Call connected"; ends by itself after a set time; home screen shows "Auto answer on".
- A modes menu should tie auto answer to a plug state (headset or charger connected), so it switches off when the cable is pulled out.
- Do not offer a "baby monitor" mode. It needs silent answering, which is the unsafe form.

### Gaps
- No published injury or privacy case data on auto answer itself was found.
- Car-mode auto answer on current Nokia, itel or Symphony button phones was not checked.

## 4. Dark or light: reading evidence and LCD power

### Takeaway
Dark text on a light ground reads better for most people of all ages, including in dim rooms and most of all at small sizes. On an LCD a dark theme saves no meaningful power and can cost slightly more; backlight level is what matters. So make light the default, dim the backlight at night, and offer dark as a choice.

### Cited Findings

**Reading [measured]**

| Study | People | Light | Result | Source |
|---|---|---|---|---|
| Piepenbrock et al. 2013 | 18 to 33 and 60 to 85 years; total not shown (a vocabulary test reports N = 168 after data loss) | Dark lab | Dark-on-light better for both ages, in acuity and proofreading; acuity gain smaller in older adults; no fatigue difference | [abstract](https://informahealthcare.com/doi/abs/10.1080/00140139.2013.790485), [NN/g](https://www.nngroup.com/articles/dark-mode/), [While and Sarvghad](https://www.arxiv.org/pdf/2409.10841) |
| Piepenbrock, Mayr and Buchner 2014 | not shown in abstract | not shown | Pupils smaller and proofreading better with dark-on-light | [abstract](https://informahealthcare.com/doi/abs/10.1080/00140139.2014.948496) |
| Font-size study, same group | not shown | not shown | The benefit of dark-on-light grows as text gets smaller; readers did not notice it | [NN/g](https://www.nngroup.com/articles/dark-mode/) |
| Glance reading, *Ergonomics* 2016 | Study I: 48 analysed of 67, about 20 to 75 years; Study II: 32 of 48 | About 23 lux, monitor at lowest brightness | Dark-on-light words needed about 39% less viewing time | [PMC5213401](https://pmc.ncbi.nlm.nih.gov/articles/PMC5213401) |
| Dobres et al. 2017 | not shown | Simulated day and night | Day: no difference. Night: dark-on-light better, and small light-on-dark text much harder | [NN/g](https://www.nngroup.com/articles/dark-mode/) |
| While and Sarvghad 2024 | 104 analysed (52 under 60, 52 aged 60 or over) | Not controlled, online, desktop charts | No consistent overall winner; people's stated preference often did not match their best result | [arXiv 2409.10841](https://www.arxiv.org/pdf/2409.10841) |
| Legge et al. 1985 | 7 low-vision readers with cloudy eyes (for example cataract) | CRT screens | These 7 read faster with light-on-dark | [NN/g](https://www.nngroup.com/articles/dark-mode/) |

- NN/g's advice is not to make dark the default for the general public, but to let people switch — [NN/g](https://www.nngroup.com/articles/dark-mode/)

**Power**
- On a phone with a 480 x 640 LCD (Openmoko Freerunner, 2010 paper), a white screen took 33.1 mW and a black one 74.2 mW. Black cost about 41 mW more **[measured]** — [Carroll and Heiser, USENIX 2010](https://www.usenix.org/legacy/event/usenix10/tech/full_papers/Carroll.pdf)
- Backlight on the same phone: about 7.8 mW at minimum, 75 mW at the middle level, 414 mW at maximum. The whole phone took 68.6 mW suspended and 268.8 mW idle with the backlight off **[measured]** — [Carroll and Heiser](https://www.usenix.org/legacy/event/usenix10/tech/full_papers/Carroll.pdf)
- OLED differs: dark mode saved about 3 to 9% at 30 to 50% brightness and 39 to 47% at full brightness, across four phones and six apps **[measured]** — [Purdue](https://engineering.purdue.edu/ECE/News/2021/dark-mode-may-not-save-your-phones-battery-life-as-much-as-you-think-but-there-are-a-few-silver-linings)
- Phones in scope use TFT LCDs, for example the Nokia 3210 4G with a T107, 2.4-inch TFT and 1,450 mAh battery — [GSMArena](https://www.gsmarena.com/nokia_3210-12990.php)
- The EC600U has a backlight driver pin rated up to 200 mA — [Quectel hardware manual V1.3, vendor, p. 60](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf)

### Inferences
- An "automatic dark theme at sunset to save battery" claim would be false on these phones. The honest feature is "night dimming": backlight to its lowest readable step and a shorter screen timeout.
- Rough scale **[own calc]**: 75 mW at 3.7 V is about 20 mA. The EC600U sleeps at 2.05 mA (section 6). So a lit screen costs roughly ten times the sleeping radio, and shortening the timeout beats any theme change.
- The white-versus-black gap depends on the panel type, so a newer 2.4-inch panel may show a smaller or opposite gap. The safe statement is "no useful saving".
- If a dark theme is offered, use larger or bolder text in it, since small light-on-dark text loses most. Keep it easy to reach for people with cataract.
- A high-contrast light theme suits outdoor use. That is judgement: no outdoor sunlight study was found here.

### Gaps
- No published backlight current for a T107, UIS8910 or ASR3603 button phone. Measure it on a sample phone with a USB power meter at each backlight step.
- Full sample sizes and light levels for the Piepenbrock papers were behind a bot check and were not obtained.
- All studies used Latin-script text. Nothing was found for Bangla, Hindi or Urdu on small LCDs.

## 5. Sunrise, sunset and prayer times calculated offline

### Takeaway
This is safe, cheap and accurate enough: about one minute in theory at South Asian latitudes, from the city's latitude and longitude alone. Adhan (MIT licence) covers prayer times and includes the Karachi method and Hanafi Asr.

### Cited Findings
- NOAA's method follows Jean Meeus's *Astronomical Algorithms* and puts sunrise and sunset within one minute in theory between 72° north and south. Real air conditions can shift what people see — [NOAA](https://gml.noaa.gov/grad/solcalc/calcdetails.html)
- It assumes a 0.833° correction at the horizon. NOAA says its spreadsheets hold for 1901 to 2099, and that the calculator is for research and recreation and no longer actively maintained. No software licence is stated — [NOAA](https://gml.noaa.gov/grad/solcalc/calcdetails.html)
- Adhan also uses the Meeus equations and is MIT licensed, with Swift, JavaScript and Kotlin versions, shared test data, and third-party C, Rust and other ports — [Adhan README](https://github.com/batoulapps/Adhan)
- Adhan's Karachi method uses 18° for both Fajr and Isha. Asr defaults to the Shafi rule, with Hanafi as a setting. Each prayer can be nudged by minutes — [Adhan methods guide](https://github.com/batoulapps/adhan-js/blob/master/METHODS.md)

**Seasonal range for 2026, from NOAA-style equations [own calc]**

| City | Sunrise, earliest to latest | Sunset, earliest to latest |
|---|---|---|
| Dhaka | 05:11 to 06:43 | 17:11 to 18:50 |
| Delhi | 05:23 to 07:15 | 17:24 to 19:23 |
| Karachi | 05:42 to 07:19 | 17:42 to 19:26 |
| Lahore | 04:57 to 07:03 | 16:59 to 19:12 |

### Inferences
- One time for a whole country is not good enough. Chapainawabganj and Teknaf differ by up to 24 minutes on the same day **[own calc]**. A district list is enough: 30 km east or west changes the time by about 1.2 minutes **[own calc]**.
- A district table needs only a latitude and longitude per place, a few bytes each, so it fits every chip in scope. The sums run once a day.
- Let the owner choose the method, the Asr rule and a plus or minus minutes setting, then compare with the local mosque. Default to Karachi and Hanafi for Bangladesh, Pakistan and much of India. That default is a judgement to check with users.
- Prayer mode should silence the ringer for a set time, then always restore the earlier setting. Alarms and SOS must stay audible.
- The phone needs a correct clock and date. After a battery swap, ask for the date or take it from the network before running any timed mode.

### Gaps
- Not compared with the Islamic Foundation Bangladesh timetable or any other official table.
- The licence of the third-party C port was not checked. Writing the sums fresh from the published equations avoids the question.

## 6. Which signals a basic phone really has

### Takeaway
Clock alarm, charger, headset plug, battery level, SIM and network state, cell ID, keys, and incoming call and SMS are all realistic triggers. Light and motion sensors should be assumed absent.

### Cited Findings
Public documents exist only for the Quectel modules on the UIS8910 family (EC600U, EG915U). Chip documents for T107, T117, T127 and ASR3602/3603 are not public.

| Signal | Evidence | Status |
|---|---|---|
| Clock alarm (RTC) | Can start a module that is shut down, using a set alarm; allow about 1 s for setup on some modules — [Quectel power guide](https://developer.quectel.com/doc/quecpython/Application_guide/en/system/power-manager.html) | Available |
| Power key, short and long press | Told apart by a software timer, 1 s in the example — [Quectel power guide](https://developer.quectel.com/doc/quecpython/Application_guide/en/system/power-manager.html) | Available |
| Keypad | 5 x 6 key matrix on the EC600U, p. 60 — [hardware manual](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf) | Available |
| Charger plug | Pin 28 senses the 5 V supply; charge control is marked as still in development, p. 61 — [hardware manual](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf). EG915U has built-in charging control — [power guide](https://developer.quectel.com/doc/quecpython/Application_guide/en/system/power-manager.html) | Available |
| Headset plug | Pin 142 detects insertion; pin 93 detects the headset mic and button, p. 59 — [hardware manual](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf) | Available |
| Battery level | 12-bit voltage reading, pp. 64 to 65 — [hardware manual](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf) | Available, coarse |
| Cell ID, area code, signal, neighbours | Returned by the network calls, with serving and neighbour cells — [QuecPython net](https://developer.quectel.com/doc/quecpython/API_reference/en/iotlib/net.html) | Available, rough place only |
| Network state | Voice and data registration state — [QuecPython net](https://developer.quectel.com/doc/quecpython/API_reference/en/iotlib/net.html) | Available |
| Incoming call and number | Delivered in a callback — [QuecPython voiceCall](https://developer.quectel.com/doc/quecpython/API_reference/en/iotlib/voiceCall.html) | Available |
| Light or motion sensor | The sensor line is empty for the Nokia 3210 4G (T107) and the Nokia 2780 Flip — [GSMArena 3210](https://www.gsmarena.com/nokia_3210-12990.php), [GSMArena 2780](https://m.gsmarena.com/nokia_2780_flip-11973.php) | Assume absent |

- One exception on motion: the Doro 780X, an elder-care phone, has a fall ("mandown") function — [Doro 780X manual](https://www.doro.com/globalassets/inriver/resources/manual_doro_780x_iup_en_v23_r21713.pdf)
- EC600U-CN draws 2.05 mA asleep on LTE and 33 µA switched off **[vendor]** — [hardware manual, p. 80](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf)

### Inferences
- "At home" or "at work" can use a small learned set of cell IDs. It will be wrong at times, because one place sees several cells and a cell can cover kilometres. Use it only for harmless changes such as ring volume, and ask the owner to confirm the place.
- Cell ID history is location data. Keep it on the phone, show it, and let the owner erase it.
- With no light sensor, automatic brightness must come from the clock and sunset time, plus a one-key override.
- Reading cell ID while the radio is already awake adds little drain. Polling on a timer would keep waking the phone, so triggers should react to events.
- A flip switch is normally just one input pin, so "open" and "close" are cheap triggers on flip models.
- Every mode needs an owner-visible state and an automatic end, because a missed event (charger pulled while the phone was off) would leave the phone silent.

### Gaps
- The helios-sdk repository was not opened in this session because access was refused; the findings rest on Quectel's public web documents. The earlier notes file rtos_and_cloud.md records that the SDK has keypad, SMS and voice call headers.
- Nothing public confirms that T107, T117, T127 or ASR phones pass headset, charger and cell events to a third-party layer. Ask the phone maker.
- The flip-open input and SIM removal event were not confirmed in a document.
- Empty spec lines on GSMArena suggest, but do not prove, that no sensor is fitted.

## 7. Torch: power draw and cut-off

### Takeaway
No published torch current was found for any button phone. The hardware limit allows a drain that could empty a small battery in hours, so a timed cut-off is sensible, but it is a design choice rather than an industry rule.

### Cited Findings
- The EC600U has a torch driver pin rated up to 240 mA, marked as still in development **[vendor limit, not typical use]** — [hardware manual, p. 30](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_QuecOpen_硬件设计手册_V1.3.pdf)
- The Doro 7010 torch is turned on and off from the menu. No automatic cut-off is described in the part of the manual that was read — [Doro 7010 manual](https://www.doro.com/globalassets/inriver/resources/manual_doro_7010_en_v30_r20107.pdf)

### Inferences
- Upper bound **[own calc]**: 240 mA would drain a full 1,000 mAh battery in about 4 hours, and a 1,450 mAh one in about 6. Real torches on cheap phones are probably far below that limit, but this was not measured.
- Suggested practice: torch off after 10 minutes unless a key is pressed, with a warning blink first; a "stay on" choice for power cuts; forced off at about 10% battery to protect calls; a small torch icon on every screen.
- No incoming SMS or call should switch on the torch by default. A blinking torch for calls can be an opt-in aid for people with hearing loss.

### Gaps
- Torch current, LED heat and battery hours need measuring on sample phones.
- No standard or regulator rule on phone torch cut-off was found.
