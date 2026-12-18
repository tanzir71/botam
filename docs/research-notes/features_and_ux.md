# Smart features and interface design for keypad phones in South and South East Asia

Research date: 18 December 2026. Figures carry the date of the data, not of the article, where both were known. "Opinion" and "anecdote" labels are explicit. Most pages were read through an automated page reader, so treat wording as paraphrase and re-open the link before quoting anything verbatim.

Labels used in Inferences: **[design call]** = my recommendation, not a sourced fact.

## Which features belong in the OS (ranked), and which interface rules follow?

### Takeaway
Build the phone around calls, alarms, SMS, torch/radio/music and mobile money by USSD, then add on-device intelligence over calls and SMS. Social and video belong in the browser, and WhatsApp cannot be promised. The interface must work with digits, one list at a time, visible softkey labels and audio, because field studies show text menus and scrolling fail for low-literacy users.

### Cited Findings
Evidence that drives the ranking (details and more sources in the sections below):
- What feature phone owners in big Indian cities say they use: calls 87%, alarms 72%, texting 62%, weather 47%, news 34%, social media 24% (CMR, 2,000+ mobile users, published 5 April 2024) — [CMR](https://cmrindia.com/?p=29789)
- Reasons for choosing one in the same survey: long battery life 78%, ease of use 74%, affordability 57% — [CMR](https://cmrindia.com/?p=29789)
- About 60% of Bangladesh's mobile banking transactions were said to run on feature phones (speakers at Bangladesh Fintech Summit, 8 November 2025; no dataset named, so treat as a claim) — [Financial Express](https://thefinancialexpress.com.bd/trade/60pc-of-mobile-banking-transactions-done-via-feature-phones)
- Text-only USSD banking was completed by 0 of 20 non-literate and semi-literate testers in Bangalore; voice by 13 of 18; graphics plus voice by 20 of 20 (CHI 2009) — [Microsoft Research](https://microsoft.com/en-us/research/wp-content/uploads/2016/02/medhi_chi2009.pdf)
- Every low-income feature phone user in a Dhaka text-entry study was dissatisfied with typing (70 feature phone users, 2017) — [Arif et al.](http://www.asarif.com/pub/Arif_SMC2017_Low-Income.pdf)

### Inferences
**Ranked feature list [design call].** Ranking weighs reach, strength of evidence, works with no data, and feasibility on weak hardware. Evidence: A = regional usage data or a controlled study; B = shipping products or repeated reporting; C = plausible, no demand data found.

| Rank | Feature | Where it lives | Evidence | Why / notes |
|---|---|---|---|---|
| 1 | Reliable calls, number-first dialler, call log, VoLTE | OS core | A | Top use at 87%. VoLTE is mandatory: 2G is closed in Vietnam and being phased out in Bangladesh |
| 2 | Battery life measured in days, alarms that always ring | OS core | A | Battery is the top reason to own one (78%); alarms are second most used (72%). Missed alarms are a known KaiOS fault |
| 3 | Money: USSD shortcuts with slots (amount, number) | OS core | A/B | bKash *247# needs no data. The OS saves number and amount, never the PIN |
| 4 | SMS with threads, big text, read-aloud | OS core | A/B | 62% use. Read-aloud already ships on a Rs 1,499 phone (itel Care) |
| 5 | Torch, FM radio, MP3 from card | OS core | B | Standard on Tk 900-1,000 phones in Bangladesh; buyers will see absence as a defect |
| 6 | Scam and spam guard: block list, allow list, unknown-number warning, SMS scam flags | OS core, on device | A (problem), C (solution on keypad) | About 1 in 10 MFS users reported fraud in Bangladesh (2022) |
| 7 | Smart T9 dial, favourites, photo contacts, suggested people | OS core | A | Low-literacy users dial only 35% of calls from contacts and struggle to search names |
| 8 | Money ledger built from bKash / Nagad / bank SMS | OS core, on device | B/C | Demand for ledgers shown by TallyKhata on smartphones; no keypad trial found |
| 9 | Emergency: cell broadcast alerts, SOS key | OS core | A/B | India live since 2 May 2026. SOS pattern proven in itel Care |
| 10 | Voice notes and voice reminders | OS core | C | Sidesteps typing; no local field trial found |
| 11 | Recharge, balance and data pack codes | OS core (same engine as 3) | C | Same slots and data file as money codes |
| 12 | Family guard: who may call, location share | OS option | B | JioBharat Safety Shield (October 2025) |
| 13 | Backup and move contacts (SD card, Bluetooth, QR, SMS) | OS core | C | No cloud needed. WhatsApp on KaiOS ended with no backup or restore, a warning against locked-in data |
| 14 | Hotspot | OS core | B (anecdote) | Praised and used as a modem; KaiOS stops it when the phone sleeps |
| 15 | Prayer times, Hijri date, qibla by angle | Bundled, offline | C | Computed from coordinates, no data. Off by default, chosen at set-up |
| 16 | Weather | Bundled, small data | A | 47% of surveyed Indian feature phone owners use weather |
| 17 | Unit and land converter, calculator, offline dictionary | Bundled, offline | C | Cheap to build. No demand evidence found |
| 18 | Show a QR; scan where a camera exists | Bundled | B | PhonePe feature phone app scans QR only on camera models |
| 19 | Facebook, YouTube, news, cricket scores | Browser pins | A | Video calls and online calls lead weekly mobile internet use, but these are sites, not OS work |
| 20 | WhatsApp, imo, Telegram | Browser pins, "may not work" label | A (demand), weak feasibility | See the app status section |

**Interface rules [design call, sources in the design section].**
1. Every screen has three visible labels at the bottom: left = Options, centre = the main action, right = Back. Labels never disappear and never swap sides.
2. Centre key always does the obvious thing. End key always goes home. Back deletes a character in a filled field, otherwise goes up one level.
3. One focus at a time, filled bar across the full row, not a thin outline. Restore focus on return.
4. Lists move up/down only and wrap. Holding speeds up, then stops at the end.
5. Digits 1-9 pick the visible item directly. Show the digit beside the row. This cuts scrolling, which 48 of 90 low-literacy users did not understand.
6. Keep top-level choices on one screen: at most 9 in a 3x3 grid or 5 to 6 rows. Two levels deep at most for daily tasks.
7. Left/right switches tabs from anywhere. Do not put a grid inside a tabbed view.
8. Anything typed should be a digit where possible. Offer voice, a saved value or a picked contact before letters.
9. Any row can be read aloud with one held key. Icons always carry words; words always carry audio.
10. Size text by millimetres, not pixels. See the pixel table in the design section.
11. High contrast, dark theme available, no motion longer than needed, no advertising or notices from a store.
12. Destructive or money actions show amount and recipient in large type and ask once with the centre key.
13. Slow work shows a result within the same screen; alarms, calls and SMS never depend on an app staying in memory.
14. Square screen (240x240): drop the header line and keep the softkey bar. 128x160: four rows, no subtitles.

### Gaps
- No 2025-2026 survey was found that ranks feature needs among feature phone owners in Bangladesh, Pakistan or South East Asia. The ranking leans on one 2024 Indian urban survey plus indirect evidence.
- Ranks 8, 10, 11, 13, 15 and 17 need a quick user check before engineering time is spent.

## Who uses feature phones in the region, and why?

### Takeaway
Bangladesh, India and Pakistan hold the real volume: around 60 million handsets in Bangladesh, 200 million or more in India and 29% of active devices in Pakistan. Users skew older, rural, poorer and female; battery life, simplicity and price lead the reasons. South East Asia is a thinner, mostly 4G, niche market.

### Cited Findings
**Bangladesh**
- Adults owning a basic or feature phone in 2025: men 18% basic plus 24% feature, women 17% basic plus 23% feature (GSMA Consumer Survey 2025) — [GSMA Mobile Gender Gap Report 2026](https://www.gsma.com/wp-content/uploads/2026/07/The-Mobile-Gender-Gap-Report-2026.pdf)
- Own any mobile: 89% of men, 71% of women. Use mobile internet: 43% and 26%. The smartphone gender gap, 40%, is the widest of the surveyed countries (2025) — [GSMA](https://www.gsma.com/wp-content/uploads/2026/07/The-Mobile-Gender-Gap-Report-2026.pdf)
- April-June 2026, people aged 5+: 89.6% use a mobile, 65.6% own one, 59.2% use the internet. 75.1% of households have a smartphone (BBS ICT survey, 61,632 households) — [Daily Star](https://thedailystar.net/news/technology/news/mobile-phone-use-reaches-896-bangladesh-bbs-4278021)
- Radio is present in 15.3% of households (April-June 2026) — [Financial Express](https://thefinancialexpress.com.bd/trade/ict-use-rises-as-smartphone-tv-ownership-expands)
- 61.3 million SIM subscribers use 2G handsets, most without VoLTE (BTRC estimate, 2026) — [bdnews24](https://bdnews24.com/business/hs5cvldp2i)
- Other shares in circulation: 46% of people on button phones (ICT Division secretary, 28 November 2025) — [bdnews24](https://bdnews24.com/bangladesh/b3b0eb88f712); 35-40% of subscribers, with 80% of voice traffic on 2G (AMTOB, 9 December 2026) — [UNB](https://unb.com.bd/category/Bangladesh/phasing-out-2g-networks-does-not-mean-end-of-feature-phones-adviser/202430)
- Local output January-August 2026: 12.07 million 2G feature phones, 66% of handsets. Buyers keep one for 1-3 years — [Financial Express](https://thefinancialexpress.com.bd/trade/btrc-prepares-2g-sunset-plan-by-2029). The monthly share then dropped from 69.3% in June to 51.0% in September 2026 — [BSS](https://www.bssnews.net/news/446267)
- Price: Tk 950-1,000 for a 2G button phone against about Tk 9,500 for an entry 4G smartphone (2026) — [Dhaka Tribune](https://www.dhakatribune.com/feature/tech/423989/the-future-of-60m-button-phones-in-bangladesh). A VoLTE feature phone costs Tk 2,000-2,500 (December 2026) — [UNB](https://unb.com.bd/category/Bangladesh/phasing-out-2g-networks-does-not-mean-end-of-feature-phones-adviser/202430)
- **2G closure, sources conflict.** BTRC roadmap: no new 2G models approved after December 2026, manufacture barred after 31 March 2027, sales after 30 June 2027, service ends December 2029 — [bdnews24](https://bdnews24.com/business/hs5cvldp2i). UNB reports a BTRC proposal aimed at 2031 and no final government plan (9 December 2026) — [UNB](https://unb.com.bd/category/Bangladesh/phasing-out-2g-networks-does-not-mean-end-of-feature-phones-adviser/202430). The responsible adviser calls it a policy intention without a fixed date; feature phones may stay if they run on 4G (10 December 2026) — [Financial Express](https://thefinancialexpress.com.bd/trade/govt-plans-to-phase-out-2g-networks-retain-feature-phones-ict-adviser)
- Elderly and self-taught users who struggle with touchscreens are named as the group at risk — [bdnews24](https://bdnews24.com/business/hs5cvldp2i)

**India**
- Size estimates vary: 200 million+ (PhonePe, 31 August 2026) — [PhonePe](https://www.phonepe.com/press/phonepe-launches-upi-payments-for-indias-feature-phone-users); 300-350 million (CloudMosa executive, vendor claim, June 2026) — [Digital Terminal](https://digitalterminal.in/amp/story/interview/cloud-enabled-feature-phones-address-indias-affordability-challenge-directly); over 400 million (RBI, 2022) — [Open](https://openthemagazine.com/business/can-phonepe-make-indias-dumb-phones-smart-again)
- Smartphone share among mobile owners aged 15+ (January-March 2025): rural men 79.2%, rural women 75.6%, urban men 89.4%, urban women 86.2%. Only 48.4% of rural women own any mobile — [NSS survey, PIB](https://static.pib.gov.in/WriteReadData/specificdocs/documents/2025/may/doc2025529560001.pdf)
- Jio reports over 175 million JioPhone and JioBharat units sold, 35 million of them JioBharat 4G. JioBharat buyers skew towards women and rural areas; about 80% of those who move to a smartphone do so after about three years (GSMA article, undated) — [GSMA](https://www.gsma.com/solutions-and-impact/connectivity-for-good/mobile-for-development/blog/how-jio-is-improving-handset-affordability-and-access-for-the-underserved-in-india/)
- About three in four feature phone owners were interested in a Rs 6,000-8,000 smartphone; drawbacks named were camera 62%, missing apps 56%, limited internet 53% (April 2024) — [CMR](https://cmrindia.com/?p=29789)

**Pakistan**
- 2G phones are 29% of active devices, smartphones 71% (PTA figure in an October 2026 article, exact date not given); 12 million of 20.08 million phones assembled January-September 2026 were 2G — [PhoneWorld](https://www.phoneworld.com.pk/pakistan-mobile-phone-manufacturing-20-million-2026/)
- Own a mobile: 93% of men, 68% of women; 28% of women who use mobile internet do so only on someone else's phone, against 4% of men (2025) — [GSMA](https://www.gsma.com/wp-content/uploads/2026/07/The-Mobile-Gender-Gap-Report-2026.pdf)
- Second phone against theft: Karachi sellers say younger buyers carry button phones outdoors; police liaison data shows about 13,213 snatchings in the first nine months of 2025. Interviews are anecdotal — [Dawn, 16 January 2026](https://www.dawn.com/news/1965796)

**Nepal and Sri Lanka**
- Nepal: 85.1% of households have a smartphone; among ages 15-49, 85.3% own a mobile and 76.7% own a smartphone (Multi-Indicator Survey 2024/25) — [Kantipur](https://ekantipur.com/business/2026/02/10/8515-of-nepals-households-have-smartphones-and-825-have-internet-access-55-54.html)
- Sri Lanka: 78% of urban and 69% of rural adults own an internet-enabled handset (2025) — [GSMA State of Mobile Internet Connectivity 2026](https://www.gsma.com/somic/wp-content/uploads/2026/09/The-State-of-Mobile-Internet-Connectivity-2026.pdf)

**South East Asia**
- Indonesia: 86% of men and 79% of women own a mobile; 74% and 70% use mobile internet (2025) — [GSMA](https://www.gsma.com/wp-content/uploads/2026/07/The-Mobile-Gender-Gap-Report-2026.pdf)
- Philippines: 10.2% of respondents also owned a feature phone, 99.2% a smartphone (Q3 2023; appears to be an online panel, so it under-counts offline people) — [Statista](https://statista.com/statistics/1252970/apac-mobile-phone-ownership-by-country-and-type)
- Vietnam closed 2G on 15 September 2026 apart from island and offshore areas. Basic phones remained in northern mountain provinces, valued for price and multi-day battery — [VietnamNet](https://vietnamnet.vn/en/vietnam-to-shut-down-all-2g-networks-from-september-15-2026-2533864.html)
- Across developing Asia-Pacific, 4% of mobile internet subscribers use feature phones (2025) — [ADB](https://www.adb.org/sites/default/files/publication/1183946/closing-mobility-connectivity-gap-developing-asia-pacific.pdf)

**Barriers and lifestyle use**
- Literacy and digital skills rank as the first barrier to mobile internet in Bangladesh, India and Pakistan; safety and security is first in Indonesia (2025) — [GSMA](https://www.gsma.com/wp-content/uploads/2026/07/The-Mobile-Gender-Gap-Report-2026.pdf)
- Digital detox evidence is mostly American: one US seller reports 15,000 phones in its first year, average buyer aged 24 (December 2026) — [AFP via The Star](https://www.thestar.com.my/tech/tech-news/2026/12/04/dumbphones-offer-gen-z-solution-to-039ai-fatigue039)

### Inferences
- Design for an older or rural first user in Bangla, Hindi and Urdu, and let detox or second-phone users follow. The regional evidence for detox is thin.
- 2G-only hardware is a dead end for a new project. Target 4G with VoLTE even though 2G phones still dominate local assembly in Bangladesh and Pakistan.
- In Bangladesh the national totals fit together: GSMA's roughly 40% of adults, AMTOB's 35-40% of subscribers and BTRC's 61 million handsets describe the same group.
- Shared phones are normal for women, so privacy features (hidden threads, locked ledger) matter more than accounts.

### Gaps
- No usable feature phone share was found for Myanmar, Cambodia, Indonesia or Vietnam (2025-2026). BPS Telecommunication Statistics 2025 (released 31 August 2026) was located but not read.
- No age split for feature phone owners was found in any official survey.

## What do people do, or want to do, on these phones?

### Takeaway
Calls, alarms, texts, mobile money and entertainment offline come first. Money is the strongest "smart" use already working today, through USSD, SMS and pre-installed payment apps. Online, people want calls, video and news.

### Cited Findings
**Money**
- bKash runs on *247# without internet. The same menu handles five fee-free "Priyo" numbers (up to Tk 25,000 a month) and sending to people without an account, who have 72 hours to claim it — [bKash](https://www.bkash.com/en/products-services/send-money)
- Bangladesh moved an average Tk 5,883 crore a day through mobile financial services in 2025; bKash claims 42 million active users, Nagad 28.2 million — [Daily Star, July 2026](https://www.thedailystar.net/business/news/tk-6000cr-moves-daily-not-every-wallet-winning-4220811)
- India: PhonePe launched UPI 123PAY on 31 August 2026 as an SMS-based app pre-installed on Nokia, HMD, Lava and itel phones. It covers transfers, merchant payments, balance and history, with QR scanning on camera models and a voice helpline in 13 languages — [PhonePe](https://www.phonepe.com/press/phonepe-launches-upi-payments-for-indias-feature-phone-users)
- The RBI judged the older *99# service clumsy and unpopular. 123PAY, launched March 2022, stayed little known; discovery, trust in late SMS alerts and fear of fake support staff are the obstacles listed — [Open, August 2026](https://openthemagazine.com/business/can-phonepe-make-indias-dumb-phones-smart-again)
- About 80% of UPI payments made from feature phones happen on JioBharat devices (Jio figure via GSMA, undated) — [GSMA](https://www.gsma.com/solutions-and-impact/connectivity-for-good/mobile-for-development/blog/how-jio-is-improving-handset-affordability-and-access-for-the-underserved-in-india/)
- Philippines: providers moved from SMS and USSD to apps as internet use grew; GCash launched its app in 2012 — [GSMA, December 2025](https://www.gsma.com/solutions-and-impact/connectivity-for-good/mobile-for-development/wp-content/uploads/2025/12/The-Philippines-Pioneering-Mobile-Money-Growth.pdf)

**Entertainment and tools**
- Bangladeshi button phones at Tk 900-1,000 carry a torch, music and FM radio, with limited internet on some (2026) — [bdnews24](https://bdnews24.com/business/hs5cvldp2i)
- JioBharat bundles live TV, cricket streaming, music, chat and UPI, in 23 Indian languages — [GSMA](https://www.gsma.com/solutions-and-impact/connectivity-for-good/mobile-for-development/blog/how-jio-is-improving-handset-affordability-and-access-for-the-underserved-in-india/)
- itel Care (5 October 2026, Rs 1,499, 2.0-inch) shows what a maker thinks seniors want: SOS key that texts and calls five contacts, spoken menus and messages, dual torch, FM with recording, photo contacts — [FoneArena](https://www.fonearena.com/blog/494129/itel-care-price-specifications.html)
- HMD's July 2026 Nokia 200, 210, 215 and 235 4G put an assistant key in the D-pad; it handles torch, alarms, reminders and calls by voice, free for 180 days and then paid through a smartphone — [GSMArena](https://m.gsmarena.com/hmd_announces_four_new_nokia_feature_phones_with_ai-news-73560.php), [ProPakistani](https://propakistani.pk/2026/07/03/nokia-launches-four-keypad-phones-with-ai-and-video-calls/)
- HMD also announced a wallet for sending money home, India first, at MWC in March 2026 — [Tom's Guide](https://www.tomsguide.com/phones/android-phones/even-feature-phones-cant-escape-ai-heres-hmds-plan-to-bring-more-smartphone-features-to-their-most-basic-devices)

**Online use (all mobile internet users, mostly smartphones, weekly, 2025, men / women)**

| Use | Bangladesh | India | Indonesia | Pakistan |
|---|---|---|---|---|
| Online calls | 76 / 76 | 75 / 71 | 94 / 94 | 79 / 61 |
| Video calls | 82 / 80 | 73 / 71 | 90 / 87 | 75 / 68 |
| News | 40 / 25 | 57 / 45 | 53 / 44 | 26 / 17 |
| Banking or mobile money | 28 / 23 | 52 / 39 | 27 / 24 | 30 / 11 |
| Government services | 23 / 17 | 50 / 36 | 24 / 19 | 21 / 12 |

Source: [GSMA Mobile Gender Gap Report 2026, Figure 23](https://www.gsma.com/wp-content/uploads/2026/07/The-Mobile-Gender-Gap-Report-2026.pdf)

**Farming, alerts, government**
- A randomised trial in Odisha, India (13,675 rice farmers recruited 2021) found weekly voice advice raised total harvest 4.1% and cut severe crop loss by about 10%; 94% of farmers accessed it in year one. Profit effects in year one were not significant — [VoxDev, July 2025](https://voxdev.org/topic/agriculture/customised-agricultural-advice-scale-how-digital-extension-helps-indian-farmers)
- India launched nationwide cell broadcast disaster alerts on 2 May 2026 — [IANS](https://ianslive.in/govt-launches-cell-broadcast-alert-system-for-real-time-disaster-warnings--20260502131531)
- Bangladeshi officials say button phone users miss government programmes because those assume internet access (28 November 2025, official opinion) — [bdnews24](https://bdnews24.com/bangladesh/b3b0eb88f712)

### Inferences
- A USSD engine with a per-country data file is the most valuable original feature: it works on every network, needs no partner and no data. It should treat menus as changeable, because operators reorder them.
- UPI 123PAY apps need a bank or NPCI partner, so an open OS can offer the dial and IVR routes but not its own UPI app at launch.
- Voice call services matter more than apps for farmers. A "services" list of verified call-in numbers costs almost nothing.

### Gaps
- Only *247# was confirmed on an official page. The codes given in the brief for Nagad (*167#), Rocket (*322#), JazzCash, Easypaisa and eSewa were **not** verified. Check each with the provider before shipping.
- No 123PAY or *99# volumes for 2025-2026 were found; government releases on UPI leave them out.
- No split of bKash traffic between app and USSD was found.
- No usage data for cricket scores, prayer times or remittances on feature phones was found.

## What is the late-2026 status of WhatsApp, YouTube and other big apps on keypad phones?

### Takeaway
WhatsApp is gone from KaiOS and no official replacement for keypad phones was found. Cloud-rendered browsers carry YouTube, Facebook and TikTok on 4G feature phones. Treat WhatsApp Web on a keypad browser as an experiment, never as a selling point.

### Cited Findings
- WhatsApp confirms KaiOS support has ended, with no backup or restore from those devices — [WhatsApp help](https://faq.whatsapp.com/420008397294796/?helpref=hc_fnav)
- Timeline: new sign-ins stopped 25 June 2024, existing users lost access in early 2025 — [HMD support](https://www.hmd.com/en_gb/support/topics/apps-and-app-settings/do-kaios-based-feature-phones-have-whatsapp). A community source gives the cut-off as 10 January 2025, 08:00 UTC — [nokia-leo](https://bmndc.github.io/nokia-leo/news/2024/07/03/the-end-of-whatsapp.html)
- WhatsApp Web sends mobile browsers to web.whatsapp.com/mobile unless the desktop user agent is set. An unofficial Firefox add-on adapts the page for small screens by posing as a PC; 135 users, updated 25 September 2026 — [Mozilla Add-ons](https://addons.mozilla.org/en-US/android/addon/wa-web-mobile-adapter)
- One guide calls WhatsApp Web in the KaiOS browser undependable, citing compatibility, sign-in and connection problems (secondary source) — [iTechGuides](https://www.itechguides.com/whatsapp-stopped-working-on-kaios-phones-what-happened-and-what-to-do-now/)
- Google Assistant support on KaiOS ended 30 June 2021, and the optimised YouTube app left the store around version 2.5.4 (blog, updated May 2025) — [keiaa-75](https://keiaa-75.github.io/posts/knock-knock-kaios)
- Google Maps on a Nokia 6300 4G lists directions without live navigation (reviewer, October 2024) — [dumbph](https://dumbph.pages.dev/nokia-6300-4g-review)
- KaiOS 4.0 (May 2025) moved to the Gecko 123 engine on an Android 14 base; first device TCL Flip 4 — [Wikipedia](https://en.wikipedia.org/wiki/KaiOS)
- Cloud Phone (CloudMosa) runs HTML5 widgets on 4G feature phones from Nokia, HMD, itel and others — [Cloud Phone FAQ](https://developer.cloudfone.com/faq/). Its device list names 36 brands, including Symphony, itel, Lava and Viettel, and mentions YouTube, Facebook, TikTok and X — [Cloud Phone devices](https://developer.cloudfone.com/device/). WhatsApp is not mentioned on either page
- HMD's own answer to messaging is Xpress Chat, with video calls between keypad phones and smartphones that install it (July 2026) — [ProPakistani](https://propakistani.pk/2026/07/03/nokia-launches-four-keypad-phones-with-ai-and-video-calls/)
- Other keypad phones that ran WhatsApp in October 2024 were Android based, such as the AGM M7 and Cat S22 — [TechCrunch](https://techcrunch.com/2024/10/05/5-dumbphones-that-can-still-run-whatsapp)

**Own quick probe, 18 December 2026.** One request per site from a cloud server, with the user agent set by hand to a KaiOS 2.5 phone. No real device, no login, no playback.
- [web.whatsapp.com](https://web.whatsapp.com/): redirected to /mobile/, which matches the add-on's description.
- [m.youtube.com](https://m.youtube.com/): page served, about 70 KB compressed and 357 KB of HTML before scripts.
- [web.imo.im](https://web.imo.im/): page served and it ships a "legacy" script bundle for old browsers.
- [web.telegram.org/k](https://web.telegram.org/k/): page shell served; the code contains a "browser not supported" message for all browsers, so this proves nothing either way.

### Inferences
Likely result in an on-device browser [my judgement, needs device tests]:

| Site | Modern engine, 512 MB+ RAM | Old engine or 256 MB RAM | 4-48 MB phones (S30+ class) |
|---|---|---|---|
| Facebook basic pages, news, scores | Likely | Possible | Only through a cloud browser |
| YouTube mobile site | Likely, needs hardware video decode | Poor | Only through a cloud browser |
| WhatsApp Web | Possible with desktop user agent and a layout adapter; fragile | No | No |
| Telegram, imo web | Possible | Unclear | No |

- WhatsApp Web links to an account that normally lives on a smartphone, so it suits second-phone users, not people whose only phone is a keypad phone.
- Posing as a desktop browser and restyling WhatsApp's page can break at any update and may breach its terms. Let users pin the site, but do not ship an adapter as a headline feature.
- Cloud rendering is a closed, third-party service that sees user traffic. It conflicts with an open, private OS, so it should be optional.

### Gaps
- WhatsApp's current supported-browser list could not be opened, so minimum versions are unconfirmed.
- JioBharat's operating system is unclear. The GSMA article appears to say KaiOS; other Jio coverage mentions only a Unisoc processor. Do not rely on it.
- No confirmed 2026 status for the Facebook app or YouTube app on KaiOS 2.5 devices in Asia.

## Which offline or on-device smart features are feasible and valued?

### Takeaway
Call and SMS intelligence, saved USSD steps, read-aloud and SOS are feasible on weak hardware and answer documented problems. Evidence for ledgers, reminders by voice, converters and prayer times on keypad phones is indirect or missing.

### Cited Findings
**Fraud and blocking**
- 9.3% of 7,279 Bangladeshi MFS users reported being defrauded, average loss about Tk 9,000; about 56% of victims named PIN compromise or impersonation. 32% of non-users stay away for fear of fraud (PRI survey, March 2022) — [Daily Star](https://www.thedailystar.net/node/2994376)
- Focus groups with 313 people across all eight divisions describe callers posing as officials or MFS staff to get PINs and OTPs. The authors suggest warnings, pending transactions and private reporting (data 2020-2022, published 2025) — [Abeer et al.](https://orca.cardiff.ac.uk/id/eprint/177758/1/3723041.pdf)
- India's network caller-name service (CNAP) leaves out 2G: the telecom department says those networks cannot be patched (October 2025) — [Storyboard18](https://www.storyboard18.com/how-it-works/caller-name-display-pilot-to-begin-this-week-on-mobile-networks-2g-users-left-out-83313.htm)
- JioBharat V4 (October 2025, from Rs 799) lets a guardian choose who can call or message, block unknown numbers and follow location, through a smartphone app — [Business Standard](https://www.business-standard.com/technology/tech-news/imc-2025-reliance-jio-introduces-jiobharat-phones-with-new-safety-features-125100800772_1.html)

**Contacts and dialling**
- Low-literacy users in Pakistan held 101 contacts on average against 609 for others. 35.5% of their entries had unintelligible names, and 35% of outgoing numbers came from contacts against 71%. 78% of testers found saving a contact hard. The authors propose a short list of likely people by frequency, recency and time of day — [PMC8638994](https://www.ncbi.nlm.nih.gov/pmc/articles/PMC8638994/)

**Voice and read-aloud**
- Read-aloud already runs on a phone with 4 MB RAM and 4 MB storage: itel Care's "King Voice" speaks menus, messages and calls in English and Hindi — [FoneArena](https://www.fonearena.com/blog/494129/itel-care-price-specifications.html)
- An audible Bangla keypad method needed only 61 sound files; five visually impaired testers wrote about two words a minute with 7.24% errors (2009, tiny sample) — [ICCIT 2009](https://enamulh.github.io/papers/bangla_text_entry.pdf)

**Typing**
- 131 low-income mobile users in Dhaka (70 on feature phones): 72.9% wrote Bengali in Latin letters, 27.1% in Bengali script. "Takes too long" was the commonest feature phone complaint, 35.7% — [Arif et al., 2017](http://www.asarif.com/pub/Arif_SMC2017_Low-Income.pdf)

**Ledger**
- TallyKhata, a free Bangladeshi credit ledger that works offline and texts customers their balance, reported 500,000 small businesses within about four months (November 2020, smartphone only) — [Business Standard BD](https://www.tbsnews.net/feature/panorama/tallykhata-digitising-culture-buying-and-selling-credit-154465)

**Prayer times**
- Nokia shipped prayer, Suhour and Iftar alerts on Middle East handsets in 2008 — [Nokia blog archive](https://blogs.windows.com/devices/2008/08/13/nokia-embraces-ramadan-on-devices/)

### Inferences
Feasibility on weak hardware [design call]:

| Feature | How | Cost on device | Main risk |
|---|---|---|---|
| Call blocking, allow list, "not in contacts" screen | Lookup before ringing | Trivial | Must fail open for emergency and first-time callers |
| SMS scam flags | Rules first: sender is an ordinary number but the text imitates bKash or a bank; asks for PIN or OTP; link plus urgency | Very low | Wrong flags. Show the reason, never delete |
| Money ledger | Template per sender ID, kept as an updatable text file | Very low | Formats change; show the source SMS beside each entry |
| USSD shortcuts with slots | Saved steps plus live session fallback | Very low | Menu reorder sends money to the wrong step. Stop and show the raw menu on any mismatch. Never store a PIN |
| Smart T9 dial | Digit index over names and numbers, Latin and native script | Low | Name transliteration |
| Read-aloud | Recorded clips for menus, digits, amounts; synthesis only on stronger chips | Low to medium | Clip storage per language |
| Voice notes, voice reminders | Record, attach to a time or contact | Low | Storage |
| Prayer times, Hijri date | Sun position from district list | Trivial | Method and Hijri offset must be user-set |
| Cell broadcast | Modem feature plus full-screen alert and siren | Low | Needs modem firmware support on each chipset |
| SOS | Hold key two seconds, text then call up to five contacts | Low | Accidental presses |
| Backup by QR / SMS / Bluetooth / card | vCard export; QR chunks for small sets | Low | QR is slow beyond about 100 contacts |

- On unknown money messages, the safest single rule is "real credit changes your balance": the OS can offer the USSD balance check next to a "cash in" SMS.
- Default input in Bangladesh should offer Latin letters, Bengali script and voice on one key, since most users in the Dhaka study wrote Bengali in Latin.

### Gaps
- No field trial of on-device SMS scam detection, SMS ledgers or USSD shortcuts on keypad phones was found.
- Whether Bangladesh has live cell broadcast in December 2026 was not confirmed. Sources describe planning and workshops only.
- No evidence on demand for offline dictionary, land converter or QR contact transfer.

## What do interface guidelines and research say about keypad design?

### Takeaway
KaiOS and Cloud Phone agree on the skeleton: header, one-focus list, three softkeys, wrap-around lists. Research adds what vendors skip: no deep menus, no hidden scrolling, few softkey changes, digits over letters, and audio. Asian scripts need more size and line height than the vendors' Latin figures.

### Cited Findings
**KaiOS**
- Type scale for a 140 ppi, 2.8-inch QVGA screen: header and primary text 17 px, secondary, tab and softkey text 14 px, smallest 12 px. Open Sans, with Noto Sans for other languages — [KaiOS typography](https://developer.kaiostech.com/docs/design-guide/typography)
- Screens are 240x320 or 320x240; apps should adapt to both — [KaiOS](https://developer.kaiostech.com/docs/getting-started/main-concepts/supporting-multiple)
- Softkeys need a visible label whenever they do something. Back deletes a character in a filled field, otherwise goes up a level. End closes a call or leaves the app. Holding a direction repeats and speeds up — [KaiOS keys](https://developer.kaiostech.com/docs/design-guide/key)
- Tabs switch with left/right from below the header. A sudden full-screen notice is discouraged unless action is urgent and holds about 90 characters — [KaiOS components](https://developer.kaiostech.com/docs/design-guide/ui-component)
- Lists wrap, but holding stops at the end. Grids continue to the next row and never skip a short last row. Switching tabs from anywhere rules out grids inside tabs — [Design at Kai](https://medium.com/design-at-kai/basic-navigation-for-smart-feature-phones-e0dff7c75fbe)
- KaiOS designers use one background behind status bar, header and softkeys, and keep red for critical actions — [Design at Kai](https://medium.com/design-at-kai/design-exploration-for-ui-components-in-kaios-smart-feature-phones-85f211603ed0)

**Cloud Phone**

| Item | 128x160 | 240x320 |
|---|---|---|
| Header height | 20 px | 40 px |
| Screen margin | 4 | 8 |
| Title length | 16-20 characters | 20-24 characters |
| Header / headline / body / footnote type | 14 / 12 / 12 / 10 | 24 / 16 / 16 / 12 |

- Also: one clear focus colour, restore focus on return, full-screen options menu on the left softkey, right softkey as back, marquee long titles, dark mode advised — all from [Cloud Phone design guide](https://developer.cloudfone.com/docs/guides/cloud-phone-design/)

**Nokia S30+ habits buyers already know**
- Repeated presses cycle letters, 0 is space, * opens symbols, # changes case, holding a digit types the digit, end key goes home, torch sits under the quick shortcuts — [Nokia 105 4G (2024) guide](https://www.hmd.com/en_in/support/nokia-105-4g-2024-user-guide/keypad)
- The home screen's lower-left key opens an editable shortcut list, and a zoomed menu view uses only up and down — [Nokia 110 4G guide](https://www.hmd.com/en_gb/support/api/pdf/nokia-110-4g-user-guide)

**Low literacy research (Medhi and colleagues)**
- Of 90 low-literacy people in India, Kenya, the Philippines and South Africa, 56 could not use layered menus and 48 did not grasp vertical scrolling. Up to 45 struggled with softkeys that change meaning. 24 of 27 voice-only users could not type a word — [ToCHI 2011](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/02/ToCHI2711_Medhi.pdf)
- Their advice: graphics, voice, local language, shallow menus, digits only, no scrolling, few softkey changes, and a human helper at the start — [CHI 2009](https://microsoft.com/en-us/research/wp-content/uploads/2016/02/medhi_chi2009.pdf)
- Graphics with voice had the best completion (100%) but took about 13 minutes against 5.2 for voice alone — [ToCHI 2011](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/02/ToCHI2711_Medhi.pdf)
- Women in India, Pakistan and Bangladesh manage shared phones with locks, deletion, private modes and avoidance — [Google Research](https://research.google/pubs/privacy-is-not-for-me-its-for-those-rich-women-performative-privacy-practices-on-mobile-phones-by-women-in-south-asia/)

**Script size and line height**
- Material Design classes Bengali, Hindi, Urdu, Burmese, Khmer, Thai, Sinhala and others as "tall": one size step (1 px) larger from title to caption and 0.1 em more line height — [Material Design 1](https://m1.material.io/style/typography.html)
- India's government design system sets Hindi line height at 1.8, body at 16 px and a floor of 12 px (written for ordinary screens, not 167 ppi keypads) — [UX4G](https://www.ux4g.gov.in/foundations/typography)
- Google Fonts warns that Devanagari's very tall and deep glyphs can need more than 130% of the em to avoid lines colliding — [Google Fonts guide](https://googlefonts.github.io/gf-guide/metrics.html)
- Nastaliq text clips under default Android text boxes and needs its own vertical offset — [ProAndroidDev](https://proandroiddev.com/taming-noto-nastaliq-fixing-urdu-font-rendering-issues-in-android-c65e83b40b34)
- Studies of older readers used 8 pt for a spacing task on a feature phone (Chinese, mean age 66) and 10.5 pt for search, 13 pt for reading on a smartphone (Chinese, ages 57-70) — [Review, 2022](https://pmc.ncbi.nlm.nih.gov/articles/PMC9376262/)

### Inferences
**Physical size (own arithmetic from screen size and resolution).** KaiOS sizes assume 2.8 inches. On the common 2.4-inch panel the same pixels are about 16% smaller, so 17 px there should become about 20 px.

| Screen | ppi | 12 px | 14 px | 17 px | 20 px | 22 px | 24 px |
|---|---|---|---|---|---|---|---|
| 240x320, 2.8 in | 143 | 2.1 mm | 2.5 mm | 3.0 mm | 3.6 mm | 3.9 mm | 4.3 mm |
| 240x320, 2.4 in | 167 | 1.8 mm | 2.1 mm | 2.6 mm | 3.0 mm | 3.4 mm | 3.7 mm |
| 128x160, 1.8 in | 114 | 2.7 mm | 3.1 mm | 3.8 mm | 4.5 mm | 4.9 mm | 5.4 mm |

**Starting sizes for design [design call, must be tested on real panels].** Values are font size / line height in px.

| Script | 240x320 at 2.4 in, body | Secondary | 128x160, body |
|---|---|---|---|
| Latin (English, Indonesian, Filipino) | 20 / 24 | 16 / 20 | 14 / 17 |
| Vietnamese | 20 / 26 | 16 / 21 | 14 / 18 |
| Bangla, Devanagari, Sinhala | 22 / 30 | 18 / 25 | 16 / 22 |
| Thai, Khmer, Burmese | 22 / 32 | 18 / 27 | 16 / 24 |
| Urdu Nastaliq | 24 / 44 | 20 / 36 | Use Naskh style, 16 / 24 |

- Row height follows the script, not the reverse. Single-line rows of about 40 px give five to six rows on 240x320 with a 28-40 px header and 28-30 px softkey bar; Nastaliq gets four to five.
- Never set any Indic, Khmer, Burmese or Thai text below 16 px, and avoid bold at body size: strokes fill in. This is judgement, not a measured threshold.
- Offer two sizes, Normal and Large. Large drops to four rows.
- Vendors' "left = Escape" and "right = Back" mapping matches what Nokia and KaiOS users expect. Keep it.
- Vendor guides accept scrolling lists; research says novices miss hidden rows. Compromise: show a partly cut next row, a "3 of 12" count, and speak it.

### Gaps
- **No published minimum pixel height** for Bangla, Devanagari, Nastaliq, Burmese, Khmer or Thai at 114-167 ppi was found. The size table needs a bench test with real readers.
- KaiOS component heights (status bar, header, softkey, list row) exist only in images on the official pages and were not extracted.
- Nokia's original S40 non-touch style guide was not found in readable form.
- The Medhi studies are from 2009-2011. Principles hold up, but users have more phone experience now.

## What do people complain about on KaiOS phones?

### Takeaway
Slowness, missed alarms and late notifications, poor typing, store adverts and lost WhatsApp. Most trace to too little memory and background killing, so they are engineering requirements for a new OS. The evidence is mostly from forums and reviews.

### Cited Findings
- Maintainer notes for the Nokia 6300 4G and 8000 4G (community, read November 2026): old 2016 browser engine fails on some sites; apps killed after minutes, delaying notifications and calls; alarms late or missed; hotspot stops in sleep; predictive text resets in each field; keys register twice or not at all — [nokia-leo](https://github.com/bmndc/nokia-leo)
- Same notes: the store pushes advert notifications, and battery falls from 3-5 days on standby to about 18 hours with data on — [nokia-leo](https://github.com/bmndc/nokia-leo)
- Best Buy buyers of the Nokia 6300 4G: 65 reviews, 69% recommend. Praise for dual SIM, battery and price; complaints about lag, doubled characters and software that cannot be removed (read November 2026) — [Best Buy](https://www.bestbuy.com/site/reviews/nokia-6300-4g-4gb-unlocked-powder-white/6459345)
- One reviewer after a month: occasional lag, repeated # presses to get predictive text, unremovable apps, average store; battery up to a week with light use (October 2024, opinion) — [dumbph](https://dumbph.pages.dev/nokia-6300-4g-review)
- A Nokia 2720 owner called it very slow, with key presses acted on out of order (18 October 2023, anecdote) — [GSMArena](https://www.gsmarena.com/nokia_2720_flip-reviews-9836.php)
- A blogger lists missed calls, unreliable alarms, weak calendar sync, slow T9, many adverts and no notes app (December 2023, opinion) — [keiaa-75](https://keiaa-75.github.io/posts/knock-knock-kaios)
- Praise to keep: the 2720's 4G hotspot was rated fast enough for laptop use (June 2025, anecdote) — [GSMArena](https://www.gsmarena.com/nokia_2720_flip-reviews-9836.php)

### Inferences
Turn each complaint into a test [design call]:
- Alarm, call and SMS run outside the web layer. Test: 100 of 100 alarms ring with the browser open and memory full.
- Key press to screen change under 100 ms in dialler, menu and lists; key events never reorder.
- Key debounce tunable per device, with a hidden test screen.
- Input mode remembered per language, not reset per field.
- No store, no adverts, no push notices by design. Pre-loaded web pins can all be removed.
- Hotspot holds a wake lock and shows battery cost.

### Gaps
- r/KaiOS and r/dumbphones could not be read (access check), so complaint frequency is not quantified.
- Almost all reviews are from US or European buyers. Complaints from JioPhone owners in India were not sampled.
