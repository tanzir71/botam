# Build one phone layer, two runtimes

**The best-selling 4G keypad phones in South and South East Asia have 16 to 64 MB of RAM and cannot host a browser engine.** An open KaiOS that runs web apps on the phone itself therefore cannot reach the phones most people buy; KaiOS asks for 512 MB on 4G ([KaiOS hardware page](https://developer.kaiostech.com/docs/introduction/hardware)). The design that fits your brief is one set of smart features in portable C, shipped two ways. On Android keypad phones with 1 GB or more, it runs beside a normal web engine. On 16 to 64 MB phones, it runs as a small native shell, and a server you can host yourself draws the web pages. Start on the Android phones, because a first version installs as an ordinary app with no flashing. The popular phones come second and need a maker or chip vendor, since no source shows calls working from open firmware on their chips. Nothing in this report was run on a phone, and section 5 lists the 12 tests that could change the plan.

## 1. The popular phones stop at 64 MB, and a browser starts above it

The 4G keypad market runs on two chip families. CloudMosa's device directory covers 52 distinct 4G models sold in India, Bangladesh, Pakistan and Vietnam. **27 use Unisoc T107, T117 or T127, and 25 use ASR 3602 or 3603.** Every listing for Bangladesh, Pakistan and Vietnam is Unisoc, while ASR takes 25 of India's 39 ([Cloud Phone directory, counted 18 December 2026](https://developer.cloudfone.com/device/)).

| Class | Typical chips | RAM | Example phones | On-device browser engine |
|---|---|---|---|---|
| Android keypad | T137, MT6739, MT6737 | 1 to 3 GB | [Symphony Q100](https://www.mobiledokan.com/mobile/symphony-q100), [iKall K333](https://www.smartprix.com/mobiles/ikall-k333-4g-ppd1isgl57rv), [Geo T30](https://www.bdstall.com/details/geo-t30-feature-phone-127186) | Yes |
| KaiOS | MSM8905, MSM8909, QM215, SC9820, MT6731 | 512 MB | [JioPhone](https://en.wikipedia.org/wiki/JioPhone), [Symphony PD1 4G](https://www.mobiledokan.com/mobile/symphony-pd1-4g) | Old engines proven; current ones unmeasured |
| **Mainstream 4G** | T107, T117, T127 | **48 to 64 MB** | [HMD 110 4G](https://www.hmd.com/en_int/hmd-110-4g/specs), [Symphony Evo 10](https://developer.cloudfone.com/device/symphony_evo_10/) | **No** |
| **Low-cost 4G** | ASR3603 and similar | **About 16 MB** | [Radisys ASR3603 design](https://www.radisys.com/sites/default/files/2023-03/Reach_phone_lite_specification_V1.pdf), [JioBharat B3](https://www.smartprix.com/mobiles/feature_phone-type/with-4g) | **No** |
| 2G | SC6531E, MT6261D | 4 MB (SC6531E) | [itel i2163](https://github.com/amorphousneon/itel-i2163-gamesideload) | No |

The gap is too wide for tuning to close. Firefox OS needed about **106 MB across all processes** on a 2013 phone ([Mozilla](https://blog.mozilla.org/nnethercote/2013/12/17/system-wide-memory-measurement-for-firefox-os/)). One Android WebView page process takes about 55 MB after light use, before counting the app around it ([Android docs](https://developer.android.com/topic/performance/memory/guide/webview-memory?authuser=1)). A WPE WebKit page process measured in the field used 222 to 237 MB ([WPE issue 1569](https://github.com/WebPlatformForEmbedded/WPEWebKit/issues/1569)). The strongest counter-argument is that the Cortex-A7 in the T107 family could boot Linux with a tiny renderer such as [NetSurf](https://github.com/netsurf-browser/netsurf). That would show simple pages, but not web apps. CloudMosa's answer is telling: its client works on 16 MB phones because Chromium runs on its servers ([architecture](https://developer.cloudfone.com/docs/guides/architecture/)).

**How sure is "best-selling"?** No research firm publishes keypad sales by chip or RAM, so the claim rests on model mix, spec sheets and Jio's volumes. Jio reports 35 million JioBharat phones sold ([GSMA](https://www.gsma.com/solutions-and-impact/connectivity-for-good/mobile-for-development/blog/how-jio-is-improving-handset-affordability-and-access-for-the-underserved-in-india/)), and one price site lists the B2 and B3 at 36 and 16 MB ([Smartprix](https://www.smartprix.com/mobiles/feature_phone-type/with-4g)). Some retail pages give JioBharat models 512 MB. I treat that as a listing error, because it does not fit the [T107's built-in memory](https://www.unisoc.com/en/product/FeaturePhoneUS/T107). RAM for the ASR3602 is unpublished. In South East Asia only Vietnam has model-level evidence, and I found no keypad shipment data for any country there.

2G phones sell in larger numbers still, but they are a dead end. In Q3 2026 Indian 4G keypad shipments fell 46% while 2G rose 3% ([CMR](https://cmrindia.com/2026/11/18/india-smartphone-shipments-fall-20-in-q3-2026-premium-segment-bucks-the-trend-cmr/)). Feature phones were 61% to 66% of Bangladesh's output in January to August 2026, depending on the report ([Daily Star](https://www.thedailystar.net/business/news/handset-industry-squeezed-multiple-fronts-4283546), [Financial Express](https://thefinancialexpress.com.bd/trade/btrc-prepares-2g-sunset-plan-by-2029)). Vietnam has now switched 2G off ([VietnamNet](https://vietnamnet.vn/en/vietnam-to-shut-down-all-2g-networks-from-september-15-2026-2533864.html)). Bangladesh's regulator proposes ending 2G production after March 2027 and service in December 2029 ([bdnews24](https://bdnews24.com/business/hs5cvldp2i)), although the responsible adviser says no date is fixed ([Financial Express](https://thefinancialexpress.com.bd/trade/govt-plans-to-phase-out-2g-networks-retain-feature-phones-ict-adviser)). Target 4G with VoLTE, plus 2G fallback.

## 2. Android underneath beats reviving KaiOS's ancestors

| Base | Calls and VoLTE | Web engine | Reach | Verdict |
|---|---|---|---|---|
| **A. Shell as an app on stock Android** | Maker's own stack, untouched | Current WebView or GeckoView | Any Android keypad phone | **Build first** |
| **B. Own system image on the maker's Android base** | Maker's closed modem files stay. VoLTE worked this way on the [Qin F21 Pro](https://github.com/phhusson/treble_experimentations/wiki/DouQin-Qin-F21Pro) | Same as A | Phones that can be unlocked | **Build second** |
| **C. Native shell on a small real-time system** | Works inside vendor module kits | None; server draws pages | The 16 to 64 MB mass market | **Build in parallel as a prototype** |
| D. Revive B2G, KaiOS's open ancestor | Needs the same closed files | Frozen at Gecko 123 since [August 2024](https://github.com/kaiostech/gecko-b2g) | Emulator steps only; system apps not published | Use for parts |
| E. Mainline Linux with WPE WebKit | Calls unproven on keypad phones | Current, but 32-bit ARM is [losing its fast JavaScript path](https://speakerdeck.com/mariospr/igalia-and-webkit-status-update-and-plans-2026) | A few discontinued Nokias | Research only |

Option A works because Android 10 and later let an ordinary app ask the user for the home screen, dialler, SMS and call-screening roles ([Android docs](https://developer.android.com/reference/android/app/role/RoleManager)). It has one serious limit. **Android's public USSD call handles single codes, not multi-step menus** such as a full mobile money transfer, according to developers who tried it ([Stack Overflow, mirrored](https://kaweah.freedombox.rocks/kiwix/stackoverflow.com_en_all_2023-11/a/50977125)). On option A the money feature can therefore dial and check balances, but guided transfers probably need option B.

Option D looks closest to your request, yet it offers the least. The public KaiOS engine is more than two years behind on security fixes, and its most complete descendant, Capyloon, stopped in the [same month](https://github.com/capyloon/gecko-b2g) with a touch interface. You would still have to write the keypad interface. Option E stumbles on basics: the Linux ports for the Nokia 6300 4G and 8110 4G were archived in June 2026, and calls are untested on the [6300](https://wiki.nura.eco/wiki/Nokia_6300_4G_(nokia-leo)) and partial on the [8110](https://wiki.nura.eco/wiki/Nokia_8110_4G_(nokia-argon)).

**My recommendation is to write the shell in C with LVGL, not as a web page.** KaiOS drew everything in its browser engine, and community maintainers report apps killed after minutes, late alarms and delayed calls ([nokia-leo notes](https://github.com/bmndc/nokia-leo)). A web shell would also shut out every phone in the mass market. C costs more effort and leaves one hard problem: LVGL has no general shaping for scripts such as Bangla or Burmese ([LVGL font docs](https://github.com/lvgl/lvgl/blob/master/docs/src/main-modules/fonts/new_font_engine.mdx)). If that test fails, share only the feature logic and draw the Android screens natively.

For web pages on Android 10 and later, use the system WebView first. Keep GeckoView as the second engine behind the same small interface, since Mozilla still supports [32-bit ARM on Android 8 and up](https://blog.mozilla.org/futurereleases/2025/09/15/raising-the-minimum-android-version-for-firefox/) while Chrome now requires [Android 10](https://groups.google.com/a/chromium.org/g/chromium-dev/c/vEZz0721rUY). On small phones, plan for 50 to 150 MB of server memory per open page ([WebScraping.AI](https://webscraping.ai/faq/headless-chromium/what-are-the-resource-requirements-for-running-headless-chromium-at-scale)). A thousand open pages would need roughly 50 to 150 GB, which rules out shared hosting and favours a short list of light pages. The server also sees everything typed, passwords included, so say so on screen, let people run their own, and keep no address log.

### Reusable code, checked by git on 18 December 2026

| Project | Use it for | Licence | Last commit | Caution |
|---|---|---|---|---|
| [LVGL](https://github.com/lvgl/lvgl) | Shell interface | MIT | 2026-12-17 | No complex script shaping |
| [HarfBuzz](https://github.com/harfbuzz/harfbuzz) | Bangla, Hindi, Urdu, Burmese, Khmer text | Old MIT | 2026-12-17 | Joining it to LVGL is unproven |
| [MicroQuickJS](https://github.com/bellard/mquickjs) | Mini-apps on small phones | MIT | 2026-11-21 | Older JavaScript subset |
| [TT9](https://github.com/sspanak/tt9) | T9 typing on Android; key maps elsewhere | Apache-2.0 | 2026-12-07 | No Bangla, Urdu, Nepali, Sinhala, Tamil, Burmese or Khmer |
| [riti](https://github.com/OpenBangla/riti) | Bangla typing | MPL-2.0 | 2026-12-13 | Not built for 12 keys |
| [Indic dictionaries](https://github.com/jishnu7/dictionaries) | Bangla, Urdu, Nepali, Tamil words | GPL-2.0 | 2026-09-28 | Ship as separate data packs |
| [Gecko / GeckoView](https://github.com/mozilla-firefox/firefox) | Second web engine | MPL-2.0 | 2026-12-18 | Unmeasured at 512 MB |
| [WPE Android](https://github.com/Igalia/wpe-android) | Engine option on 64-bit chips | LGPL-2.1 | 2026-12-17 | Packaging unfinished |
| [WRP](https://github.com/tenox7/wrp) | Server that draws web pages | Apache-2.0 | 2026-12-10 | Sends images, not drawing commands |
| [Archaic](https://github.com/tenox7/archaic) | Model for the phone-side client | Apache-2.0 | 2026-12-11 | Needs a port |
| [helios-sdk](https://github.com/QuecPython/helios-sdk) | Calls, SMS, screen and keys on Quectel modules | Apache-2.0 file | 2026-09-30 | Several headers also say "Proprietary and Confidential"; get this cleared |
| [LuatOS](https://github.com/openLuat/LuatOS) | Fast demo with VoLTE calls | MIT | 2026-12-12 | Module aimed at mainland China |
| [fpdoom](https://github.com/ilyakurdyukov/fpdoom) | Screen and keypad drivers for Unisoc phones | Public domain | 2026-11-13 | No modem or audio |
| [TrebleDroid](https://github.com/TrebleDroid/device_phh_treble) | Building the system image | No licence file found | 2026-10-14 | Ask before reuse |
| [lk2nd](https://github.com/msm8916-mainline/lk2nd) | Boot stage for the Qualcomm Nokias | MIT and BSD mix | 2026-12-15 | Check licences per file |
| [mtkclient](https://github.com/bkerler/mtkclient) | Backup and recovery on MediaTek | GPL-3.0 | 2026-11-25 | Use as a tool; do not bundle |
| [Gaia 2.5](https://github.com/mozilla-b2g/gaia) | Phone number, MMS and contact logic | Apache-2.0 | 2016-05-24 (branch) | Touch interface, old APIs |
| [gecko-b2g](https://github.com/kaiostech/gecko-b2g) | Reference for talking to the radio | MPL-2.0 | 2024-08-15 | Missing security fixes |
| [api-daemon](https://github.com/kaiostech/api-daemon) | Service design reference | Apache-2.0 | 2023-07-05 | Dormant |
| [Nutria](https://github.com/capyloon/nutria) | Reading only | AGPL-3.0 | 2024-08-14 | Copying binds your licence |
| [MuditaOS](https://github.com/mudita/MuditaOS) | Design of a full keypad phone OS | GPL-3.0, some proprietary parts | 2025-09-25 | Copying binds your licence |

## 3. Port first where a phone can be opened, then chase volume

The obvious target, the T107 family, has the reach but no open door. Ranking on reach alone would put it first. I rank on both reach and proof that the port can be done.

| Rank | Target | Proof it can be done | Reach | What blocks it |
|---|---|---|---|---|
| 1 | **iKall K333** (MT6739, 2 GB, Android 12) | [Written guide](https://github.com/TrebleDroid/treble_experimentations/wiki/IKALL-K333): standard unlock, then flash a generic image | One Indian model, [out of stock](https://www.smartprix.com/mobiles/ikall-k333-4g-ppd1isgl57rv) | One person's report; no kernel source found; VoLTE after flashing not stated |
| 2 | **Symphony Q100** (T137, 1 GB) and **Geo T30** (MT6737, 1 to 2 GB) | Both run Android, so the app route should apply | On sale in Bangladesh at about [Tk 5,999](https://www.mobiledokan.com/mobile/symphony-q100) and [Tk 3,899](https://mobiledokan.org/blog/best-4g-feature-phones-in-bangladesh) to [4,790](https://www.bdstall.com/details/geo-t30-feature-phone-127186) | Unlocking unknown; both have touch screens, and the Q100 has a QWERTY keypad; T30 specs differ between sellers |
| 3 | **Quectel EC600U or EG915U board** (Unisoc 8910) | [Vendor kit](https://github.com/QuecPython/helios-sdk) exposes calls, SMS, keypad and screen | Same chip family as the [HMD 101 4G](https://www.fonearena.com/blog/464165/hmd-vibe-5g-hmd-101-hmd-102-price-india-specifications.html) | A board, not a phone; the kit ships ready-made files for the EC600U-CN and EG915U-EC, so confirm the EU versions; VoLTE varies by operator |
| 4 | **T107, T117, T127 phones** | Screen, keypad and SD card work in [fpdoom](https://github.com/ilyakurdyukov/fpdoom) | **27 of 52 models** | No open modem; [Secure Boot](https://github.com/ilyakurdyukov/fpdoom/blob/main/sdboot_t117/README.md) blocks some units |
| 5 | **Nokia 6300 4G, 8000 4G, 8110 4G** (512 MB) | [Root guide](https://bmndc.github.io/nokia-leo/root) and [kernel source](https://www.hmd.com/en_int/opensource) for the 6300 and 8000 | Discontinued | Calls not confirmed on mainline Linux |
| 6 | **ASR3602, ASR3603 phones** | None found in open code | 25 of 39 Indian models | Vendor kit needed; about 16 MB |
| 7 | **JioPhone, Qualcomm versions** | Modified boot image ran on an [F220B](https://sivaplaysmc.github.io/posts/doom-on-jiophone) | About [135 million](https://telecomtalk.info/reliance-jio-sells-135million-units-of-jiophone/985265/) sold, all versions | About 20 hardware versions; lock state today unknown |
| Skip | SC6531E, MT6261D | fpdoom runs on many SC6531E phones | Largest class by volume | 4 MB and 2G only |

Ranks 4 and 6 are where the volume is, and engineering alone will not open them. The team behind the open Fernvale phone board concluded that calls without closed code may never be possible on such chips, because an undocumented signal processor runs them ([bunnie's blog](https://www.bunniestudios.com/blog/?p=4297)). A licence does exist in practice: PMAOS, a closed commercial system, claims to run on all these chips in 8 MB of RAM ([PMAOS](https://github.com/PMAOS-Official/pmaos)). I found no public price or terms. Rank 3 matters because it gives you working calls on a close relative of a real phone chip, which is what you would show a maker.

**Portability comes from a fixed budget and a data folder per phone.** In Quectel's kit, the EC600U-CN gives an app 6.5 MB of RAM and a 768 KB program image, and the EG915U-EC gives 4 MB and 832 KB ([helios-sdk](https://github.com/QuecPython/helios-sdk)). Hold the shared core to the tighter figure of each, **4 MB and 768 KB**, from the first commit, and it will fit both boards and everything larger. Fonts and sound clips then live in separate storage. Each phone then adds data only: screen size, key codes, softkey map, audio route and test results. The K333 guide shows how small that can be, with two missing key codes, a density setting and two audio switches.

Two rules protect the project. Never write to modem, calibration or IMEI partitions, since India punishes IMEI tampering with up to three years in prison ([FoneArena](https://www.fonearena.com/blog/469059/dot-imei-registration-guidelines-tampering-penalties.html/amp)). And treat disaster alerts as core work, because India's cell broadcast rules name handset OS developers as well as makers ([SCC Online](https://www.scconline.com/blog/post/2023/04/11/ministry-of-communications-notified-indian-wireless-telegraphy-cell-broadcasting-service-for-disaster-alerts-rules-legal-research-legal-update-legal-news/)).

## 4. The smart features need kilobytes, not a browser

Almost every feature worth building works offline in the small runtime, which is why the 64 MB ceiling hurts less than it seems. The order below is my judgement. It leans on one Indian urban survey from April 2024 ([CMR](https://cmrindia.com/?p=29789)), because I found no recent equivalent for Bangladesh, Pakistan or South East Asia. Grade A means usage data or a controlled study, B means products already shipping, and C means plausible but untested demand.

| Rank | Feature | Kind | Grade | Why it sits here |
|---|---|---|---|---|
| 1 | Calls, number-first dialler, VoLTE | Must work | A | Calls used by 87% of surveyed owners |
| 2 | Alarms that always ring, battery for days | Must work | A | Alarms used by 72%; battery is the top reason to buy, at 78% |
| 3 | **USSD money shortcuts** that remember number and amount, never the PIN | Smart | A/B | bKash runs on [*247# without internet](https://www.bkash.com/en/products-services/send-money) |
| 4 | SMS threads with read-aloud | Smart | A/B | Texting 62%; read-aloud ships on the Rs 1,499 [itel Care](https://www.fonearena.com/blog/494129/itel-care-price-specifications.html) |
| 5 | Torch, FM radio, music from card | Must work | B | Standard on [Tk 900 to 1,000 phones](https://bdnews24.com/business/hs5cvldp2i) |
| 6 | **Scam and spam guard** for calls and SMS | Smart | A for the problem, C for the fix | 9.3% of surveyed mobile money users in Bangladesh [had been defrauded](https://www.thedailystar.net/node/2994376) |
| 7 | **Smart T9 dialling**, likely people, photo contacts | Smart | A | Low-literacy users in Pakistan took only [35% of dialled numbers from contacts](https://www.ncbi.nlm.nih.gov/pmc/articles/PMC8638994/) |
| 8 | SOS key and disaster alerts | Smart | A/B | India's alerts went live on [2 May 2026](https://ianslive.in/govt-launches-cell-broadcast-alert-system-for-real-time-disaster-warnings--20260502131531) |
| 9 | Money ledger built from payment SMS | Smart | B/C | [TallyKhata](https://www.tbsnews.net/feature/panorama/tallykhata-digitising-culture-buying-and-selling-credit-154465) proved demand on smartphones only |
| 10 | Family guard: who may call | Smart | B | [JioBharat](https://www.business-standard.com/technology/tech-news/imc-2025-reliance-jio-introduces-jiobharat-phones-with-new-safety-features-125100800772_1.html) sells it |
| 11 | Weather | Smart, little data | A | Used by 47% |
| 12 | Voice notes and voice reminders | Smart | C | Avoids typing |
| 13 | Recharge and balance codes | Smart | C | Reuses the USSD engine |
| 14 | Contact backup by card, Bluetooth or QR | Smart | C | No account needed |
| 15 | Hotspot that stays on | Utility | B | KaiOS [drops it in sleep](https://github.com/bmndc/nokia-leo) |
| 16 | Prayer times, converters, dictionary | Smart | C | Cheap, offline, off by default |
| 17 | Web pins: news, scores, YouTube, Facebook | Browser | A | On-device with 1 GB or more; server-drawn below |

WhatsApp is not on the list on purpose. It has [ended KaiOS support](https://faq.whatsapp.com/420008397294796/?helpref=hc_fnav), and I found no official keypad replacement. Let people pin WhatsApp Web on Android models, but do not promise it.

**The interface has to rescue the best feature from its own format.** In a Bangalore study, 0 of 20 low-literacy testers finished a banking task by text-only USSD, against 20 of 20 with pictures plus voice ([Microsoft Research](https://microsoft.com/en-us/research/wp-content/uploads/2016/02/medhi_chi2009.pdf)). Wrapping USSD steps in pictures, spoken amounts and saved recipients is therefore the clearest original contribution here. If a menu changes, stop and show the raw text. A later four-country study found that 48 of 90 low-literacy users did not grasp vertical scrolling and 56 could not use layered menus ([ToCHI 2011](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/02/ToCHI2711_Medhi.pdf)). For Figma that means one focused row, at most nine choices per screen, number keys that pick items directly, and softkey labels that never move. Draw 240x320 first and 128x160 second, since 44 of the 52 directory models use the larger size. In Bangladesh, offer Latin letters and Bangla script on one key: 73% of low-income users in a Dhaka study wrote Bangla in Latin letters ([Arif et al.](http://www.asarif.com/pub/Arif_SMC2017_Low-Income.pdf)).

Only bKash's *247# was confirmed on an official page. Check the Nagad, Rocket, JazzCash, Easypaisa and eSewa codes with each provider before shipping them.

## 5. Twelve questions only a phone in hand can answer

The pass marks are my proposals. The first four decide the architecture, so make them the first tasks in the handover.

| # | Question | Test and pass mark | Device | If it fails |
|---|---|---|---|---|
| 1 | Can one app own home, calls and SMS, and see every key? | All keys logged, including CALL, END, * and # | Q100, T30 or K333 | Go straight to a system image |
| 2 | Do multi-step USSD menus hold? | bKash balance check completes 20 of 20 times on a real SIM | Same phones, app and then image | Offer dial-only shortcuts |
| 3 | Does a current web engine fit? | Three sample pages open for 10 minutes; calls still ring; log memory | Q100 at 1 GB, then a 512 MB limit | Draw pages on the server at 512 MB too |
| 4 | Can LVGL show Bangla, Hindi, Urdu and Burmese correctly? | Native readers find no broken words; fits the 768 KB image | Desktop, then EC600U | Share logic only; native Android screens |
| 5 | Can the Q100 and T30 be unlocked, and what is the T137? | Read-only probe of chip, boot lock and partitions | Q100, T30 | They stay app-only |
| 6 | Does VoLTE survive our image? | Calls both ways on each main operator | K333 | Keep the stock system under the app |
| 7 | Which operators accept the Quectel board's VoLTE? | Calls and SMS on each target SIM | EC600U-EU, EG915U | Change module |
| 8 | Do alarms and calls wake a sleeping phone? | 100 of 100 alarms; idle under 10 mA on LTE | Every port | No release on that phone |
| 9 | Which retail T107 and T127 units have Secure Boot on? | Boot a test program from SD on each model | Nokia 3210 4G, itel, Symphony Evo 10 | Maker route only |
| 10 | How much RAM do ASR3602 and JioBharat phones really have? | Teardown or firmware read | JioBharat V4, B2, one small Indian brand | Adjust the small budget |
| 11 | How small can each script be on a 2.4-inch screen? | Readers aged 50 and over read SMS at arm's length | Any 240x320 panel | Larger type, fewer rows |
| 12 | Is server-drawn browsing bearable on weak 4G? | Key press to new screen, and data per page | Any Android phone running the small client | Offer fixed text services instead |

Vendor evidence already hints at trouble on question 7. A Quectel engineer told one developer that the firmware on another of its modules lacked VoLTE and recommended the EG915U for Airtel India ([Quectel forum](https://forums.quectel.com/t/eg800ak-cn-firmware-no-volte-ims-support-incoming-calls-show-busy-on-airtel-india/61603)). One question needs a meeting, not a phone: what Unisoc or ASR charges for a feature phone kit, and whether its terms allow an open-source layer on top.

## Conclusion

The thing worth owning here is not an operating system. Modems, drivers and web engines will stay in other hands on every route studied. What nobody publishes openly is the layer above them: USSD steps per operator, payment SMS patterns, scam rules, 12-key maps for Bangla, Urdu and Burmese, and clips that speak amounts aloud. Kept as plain data files, that layer moves to any phone, outlives any chip, and gives a maker a reason to open the door to the 16 to 64 MB phones.

For the handover, I would freeze three decisions: a C core held to 4 MB of RAM and a 768 KB image, a screen set at 240x320 and 128x160, and a narrow platform interface for calls, SMS, USSD, alarms, keys and web pages. Give Codex a desktop simulator as its first deliverable, then the Android app, then the Quectel board. Buy a Q100 or T30 and one EC600U board now, because the first four tests can still overturn the plan cheaply.
