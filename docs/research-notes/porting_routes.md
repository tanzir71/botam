# Porting routes for an open source OS on keypad phones in South and South East Asia

Checked 18 December 2026. Scope: installs by a phone's owner, and work with phone makers. Network locks, IMEI changes and theft/FRP locks are out of scope and not covered.

How to read the evidence:
- "Wiki, live" = raw page text pulled directly on 18 Dec 2026. "Stored copy" = a cached fetch; date given where the tool reported one, otherwise "date unknown".
- postmarketOS renamed itself Nura in late September 2026. Old postmarketos.org links redirect to nura.eco, so both names refer to the same project ([It's FOSS](https://itsfoss.com/news/postmarketos-nura-rebranding/), [Notebookcheck](https://www.notebookcheck.net/postmarketOS-is-now-Nura-after-nearly-a-decade-of-bringing-Linux-to-phones.1410027.0.html)).
- "Unverified" = no source found that states it. No hardware was tested for these notes.

## Headline: ranked list of first-port targets

| Rank | Target | Why this position | Owner flashing evidence | Kernel source | Main risk |
|---|---|---|---|---|---|
| 1 (product path) | iKall K333 class: MT6739, Android 12, keypad + QVGA touch | Only target found that is an in-region model, unlocks with the standard fastboot command, and has a written generic-system-image (GSI) install | [TrebleDroid wiki, 4 Dec 2024](https://github.com/TrebleDroid/treble_experimentations/wiki/IKALL-K333): OEM-unlock toggle, then `fastboot flashing unlock`, then flash system | Not found | One contributor's report; stock shown as out in Dec 2026; hardware batches may change |
| 2 (open path) | Nokia 6300 4G / 8000 4G, non-US: MSM8909, 512 MB | Vendor kernel still on HMD's site; lk2nd supported; mainline boots with Wi-Fi, BT, data, SMS | [bmndc root guide](https://bmndc.github.io/nokia-leo/root), [lk2nd device list](https://github.com/msm8916-mainline/lk2nd/blob/main/Documentation/devices.md) | Yes, [HMD page](https://www.hmd.com/en_int/opensource) | Discontinued; Nura port archived June 2026; calls untested on mainline |
| 3 (lab reference) | Nokia 8110 4G: MSM8905, 512 MB | Widest mainline feature coverage of any keypad phone found, including partial calls | [Nura wiki](https://wiki.nura.eco/wiki/Nokia_8110_4G_(nokia-argon)): EDL, ADB or fastboot | Yes, via mirrors (no longer on HMD's list) | 2018 phone, second-hand only |
| 4 | Qin F21 Pro: MT6761, 3–4 GB | Written GSI report with voice, data and VoLTE working | [phh wiki, 13 Sep 2023](https://github.com/phhusson/treble_experimentations/wiki/DouQin-Qin-F21Pro), [unlock guide](https://kaveet.github.io/dumbphones/qin-f21-pro/guides/unlocking-bootloader.html) | Not found | Grey import; a second SoC (MT8766) is sold under the same name |
| 5 | JioPhone, Qualcomm variants (F220B, F30C, F120B and others) | Very large installed base; modified boot images reported to boot | [F220B write-up](https://sivaplaysmc.github.io/posts/doom-on-jiophone), [group thread 2019](https://groups.google.com/g/bananahackers/c/jNrz5gquOwQ) | Not found | 18 hardware variants; half are Spreadtrum; no Nura port |
| 6 | Nokia 2720 Flip, Nokia 800 Tough: MSM8905 | Modified boot/system images demonstrated | [Nura wiki](https://wiki.nura.eco/wiki/Nokia_2720_Flip_(nokia-beatles)), [SkyOS](https://github.com/AshiVered/SkyOS) | Not on HMD's current list | Modem and Wi-Fi not working in the 2720 Linux port |
| 7 (maker partnership) | QM215 phones: JioPhone Prima 2 and similar | Best Linux support of any chip in KaiOS phones, and a phone on sale in India now | None for Prima 2. The same chip was opened on [Nokia 2780](https://wiki.nura.eco/wiki/Nokia_2780_Flip_(nokia-weeknd)) | Not found for Prima 2 | Needs the maker; owner route unverified |
| Not a target | T107 / T117 / T127 phones (Nokia 110 4G type, many 4G bar phones) | 48–64 MB RAM and an RTOS | Firmware can be read ([spreadtrum_flash](https://github.com/ilyakurdyukov/spreadtrum_flash)) | n/a | Cannot hold a browser-based OS |

The ranking is a judgement from the evidence below, not a published list.

## Which keypad phones with Linux-class hardware can be flashed by the owner today?

### Takeaway
Two routes are proven by documentation: a GSI on unlocked MediaTek Android keypad phones (iKall K333, Qin F21 Pro / F22 Pro), and lk2nd plus mainline Linux on Qualcomm KaiOS phones (Nokia 8110 4G, 6300 4G, 8000 4G, 2780). The Qualcomm phones are better documented but discontinued. The bestselling type of cheap 4G bar phone runs an RTOS and is not a candidate.

### Cited Findings

**iKall K333 (India)**
- MT6739WA, 32-bit userland with 64-bit binder, 240x320, shipped with Android 12, VNDK not in lite mode. The contributor unlocks through the developer-options OEM toggle and `fastboot flashing unlock`, then flashes the system partition. `*` and CALL keys need keylayout entries (codes 227 and 231); Bluetooth needs A2DP offload off; calls may need a routing option; mtkclient is named as the recovery tool. Page dated 4 Dec 2024 — [TrebleDroid wiki](https://github.com/TrebleDroid/treble_experimentations/wiki/IKALL-K333)
- 2 GB RAM, 16 GB storage, 3000 mAh removable battery, VoLTE. Lowest listing ₹2,729 (Amazon) and ₹2,874 (Flipkart), both out of stock in the Dec 2026 listing — [Smartprix](https://www.smartprix.com/mobiles/ikall-k333-4g-ppd1isgl57rv)

**Nokia 6300 4G (leo) and 8000 4G (sparkler)**
- MSM8909, quad Cortex-A7, 512 MB / 4 GB. The wiki marks USB networking, flashing, screen, Wi-Fi, Bluetooth, battery, mobile data and SMS as working on the 6300 4G; calls, audio, camera and 3D are blank (untested). Category: archived — [Nura wiki, live, edited 17 Dec 2026](https://wiki.nura.eco/wiki/Nokia_6300_4G_(nokia-leo))
- 8000 4G: same board apart from display and keypad wiring; the screen fails on kernels 6.11 and newer, so the wiki advises release 24.06 or older — [Nura wiki, live](https://wiki.nura.eco/wiki/Nokia_8000_4G_(nokia-sparkler))
- Rooting by patching the boot partition works on non-US units through EDL with a signed loader. The loader takes one command per session, and stock firmware can restore its own recovery if SELinux is enforcing — [bmndc guide, stored copy, date unknown](https://bmndc.github.io/nokia-leo/root)
- US model TA-1324 uses a different signing key hash for EDL and has no public loader. Variants: TA-1286, 1287 (China), 1291, 1294, 1307, 1324 — [nokia-leo repo, stored 1 Nov 2026](https://github.com/bmndc/nokia-leo)
- Kernel source: HMD still lists `Nokia_6300_4G_20.00.17.01_OSS` and the 8000 4G equivalent — [HMD open source page, dated 7 Oct 2026](https://www.hmd.com/en_int/opensource). It is Linux 4.9 plus B2G parts, without the proprietary code — [nokia-leo repo](https://github.com/bmndc/nokia-leo)
- India: last known price ₹5,999, permanently discontinued — [91mobiles, 18 Dec 2026](https://www.91mobiles.com/nokia-6300-4g-price-in-india)

**Nokia 8110 4G (argon)**
- MSM8905, dual Cortex-A7, 512 MB / 4 GB. Working: USB networking, flashing, screen, Wi-Fi, disk encryption, battery, Bluetooth, GPS, mobile data, SMS. Calls partial. Audio and camera blank. lk2nd goes in the boot partition. Category: archived — [Nura wiki, live, edited 27 Sep 2026](https://wiki.nura.eco/wiki/Nokia_8110_4G_(nokia-argon))
- Documented flashing options are EDL with a community-hosted loader, root ADB, or fastboot (reached when recovery is invalid) — [same page](https://wiki.nura.eco/wiki/Nokia_8110_4G_(nokia-argon))
- Audio works with an out-of-tree kernel branch — [User:Ybon notes, live](https://wiki.nura.eco/wiki/User:Ybon)
- HMD published the 3.10 kernel and B2G parts; community mirrors exist — [bmndc device page, stored copy](https://bmndc.github.io/wiki/devices/nokia-argon). The 8110 is not on the list dated 7 Oct 2026 — [HMD](https://www.hmd.com/en_int/opensource)

**Nokia 2720 Flip (beatles) and 800 Tough**
- 2720 Flip: MSM8905. A downstream 3.10.49 port boots from the recovery partition with root filesystem on microSD. Fastboot is locked, so flashing is from rooted KaiOS. Main screen works; outer screen, Wi-Fi connection and modem do not — [Nura wiki, live](https://wiki.nura.eco/wiki/Nokia_2720_Flip_(nokia-beatles))
- The Verizon 2720 V Flip rejects patched boot images — [bmndc device list, stored copy](https://bmndc.github.io/wiki/devices.html)
- 800 Tough: SkyOS 0.1, a modified KaiOS v40 build, installs boot and system images over EDL, which shows that altered images boot — [SkyOS](https://github.com/AshiVered/SkyOS)
- HMD brought the 800 Tough back in October 2025; the page does not state chipset or OS — [GSMArena, 8 Oct 2025](https://m.gsmarena.com/newscomm-69848.php)
- Neither phone is on HMD's current source list — [HMD](https://www.hmd.com/en_int/opensource)

**Nokia 2780 Flip (weeknd)**
- QM215, 512 MB. Boots lk2nd and a close-to-mainline kernel. Working: screen, battery, audio, Bluetooth, mobile data, SMS. Partial: Wi-Fi (802.11n off), camera. 3D not working. Calls blank. Archived — [Nura wiki, live](https://wiki.nura.eco/wiki/Nokia_2780_Flip_(nokia-weeknd))
- The bootloader is locked; the wiki documents a vendor fastboot command that lifts the restriction for the session, plus a custom verified-boot key. Recovery is the recommended slot because stock firmware write-protects most partitions when started from boot — [same page](https://wiki.nura.eco/wiki/Nokia_2780_Flip_(nokia-weeknd))

**JioPhone family**
- Qualcomm: F30C, F90M, F120B, F50Y, F250Y, F220B, F10Q, LF2403, LF2403N, F300B. Spreadtrum: F101K, F61F, F81E, F41T, F211S, LF2401, LF2402, F221S, F271I — [BananaHackers mirror, live](https://ivan-hc.github.io/bananahackers/Jio%20Phone.html). F320B is not on this list.
- F220B (stated as MSM8909): the author repacked and flashed a boot image over EDL and the added service ran at boot — [Doom on JioPhone, stored copy, date unknown](https://sivaplaysmc.github.io/posts/doom-on-jiophone)
- F30C and F120B: a user reported that adb-root boot and recovery images worked (March 2019). The thread warns that this holds only where boot-chain verification is off; otherwise the phone loops — [BananaHackers thread](https://groups.google.com/g/bananahackers/c/jNrz5gquOwQ)
- F30C recovery accepts only packages signed with a private release key; F50Y accepted AOSP test keys (2018) — [BananaHackers thread](https://groups.google.com/g/bananahackers/c/4kq32Eanasw)
- JioPhone Prima 2: 512 MB / 4 GB, KaiOS 2.5.3, 2000 mAh, ₹2,799, price last changed 7 Dec 2026 — [Smartprix](https://www.smartprix.com/mobiles/jio-jiophone-prima-2-4g-ppd119j2utsd). Launch coverage says Qualcomm processor — [NewsX](https://www.newsx.com/tech-and-auto/reliance-jio-launches-jiophone-prima-2-4g-smart-feature-phone-with-qualcomm-processor-check-out-the-price-here/). Sold as tied to Jio's network — [Reliance Digital](https://reliancedigital.in/product/jiophone-prima-2-4g-keypad-phone-with-youtube-facebook-google-voice-assist-jiotv-jiocinema-jio-chat-jiosaavn-jiopay-upi-powerful-battery-with-2000mah-led-torch-digital-camera-luxe-blue-locked-for-jionetwork-m0xvcg-8590634)

**Qin phones**
- F21 Pro: MT6761, 3/32 and 4/64 GB. Stock ROM ships locked — [kaveet guide, stored 18 Dec 2026](https://kaveet.github.io/dumbphones/qin-f21-pro/software-variants.html). Unlock uses mtkclient and wipes the phone; MT8766 units need different handling — [unlock guide](https://kaveet.github.io/dumbphones/qin-f21-pro/guides/unlocking-bootloader.html)
- F21 Pro under a GSI: camera, speaker, mic, Wi-Fi, SIM, data, voice and VoLTE work; the keypad is partial and needs the stock keylayout files; headset and Bluetooth audio need patches — [phh wiki, 13 Sep 2023](https://github.com/phhusson/treble_experimentations/wiki/DouQin-Qin-F21Pro)
- F22 Pro: LineageOS 20 arm64 GSI reported as running without hardware problems; a data-restriction setting had to be cleared and a T9 keyboard added — [binboupan, 24 Dec 2023](https://binboupan.github.io/2023/12/qin-f22-pro-gsi)
- F22: seller listing gives MTK6739 with 2 GB / 16 GB — [eBay listing](https://ebay.com/itm/315077716503). No GSI report found for this model.

**Other KaiOS phones**
- CAT B35: owners flashed patched boot images through EDL in 2019 — [BananaHackers thread](https://groups.google.com/g/bananahackers/c/Nen8rXcBlso). On the lk2nd list — [lk2nd](https://github.com/msm8916-mainline/lk2nd/blob/main/Documentation/devices.md)
- Alcatel MyFlip (Go Flip 2): not booting; only the international version accepts the known loader, not the Tracfone one — [Nura wiki, live](https://wiki.nura.eco/wiki/Alcatel_MyFlip_(alcatel-gflip2))
- Community list by debug access (not boot-image status): Energizer E241, E241s, E280s, H280s open; E242s, E282sc locked; TCL Flip Pro locked. Region models listed: BKAV C85 and Viettel V6504 (Vietnam), Jazz Digit 4G (Pakistan), myPhone Up Smart (Philippines), itel it9200 4G and it9300 — [bmndc device list, stored copy](https://bmndc.github.io/wiki/devices.html). Country labels for Viettel, Jazz and myPhone are from brand knowledge, not the page.
- Cat S22 Flip (QM215, 2 GB, Android 11): on the lk2nd list; Nura page has boot log data only, not booting — [lk2nd](https://github.com/msm8916-mainline/lk2nd/blob/main/Documentation/devices.md), [Nura wiki](https://wiki.nura.eco/wiki/Cat_S22_Flip_(cat-s22-flip))

**What KaiOS itself requires**
- 4G CPUs: Unisoc 9820E, 8521; MTK 6731, 6739; Qualcomm 8905, 8909, 215. Minimum for 4G is 512 MB RAM and 4 GB flash; for 3G 256 MB and 512 MB. The page says eFuse, bootloader lock and secure boot are available on every supported CPU — [KaiOS developer site, live](https://developer.kaiostech.com/docs/introduction/hardware)

**RTOS phones (excluded)**
- T107: one Cortex-A7 at 1 GHz, Mocor RTOS, 64 MB memory in one place and 384 Mb (48 MB) in another — [Unisoc, stored 17 Dec 2026](https://www.unisoc.com/en/product/FeaturePhoneUS/T107)
- An open tool can read firmware from T117, T107 and T127 phones; its author describes T117 as the most common 4G feature phone chip — [spreadtrum_flash README, live](https://github.com/ilyakurdyukov/spreadtrum_flash)

### Inferences
- KaiOS's CPU list and the Android keypad phones overlap on one chip: MT6739. A vendor-partition approach there could cover both Android 12 keypad phones and, with maker help, MTK KaiOS phones.
- Secure boot is a per-model fuse decision by the maker. Same-chip phones differ (Nokia 2720 Flip vs 2720 V Flip; 6300 4G TA-1307 vs TA-1324), so each model number must be checked.
- T107/T117 phones could still be served by a server-rendered "cloud browser" client or by the maker's RTOS, not by this OS.

### Gaps
- No kernel source found for iKall K333, Qin F21 Pro/F22, any JioPhone, or JioPhone Prima 2. GPLv2 entitles owners to ask; no evidence of requests or answers was found.
- No owner route found for: JioPhone Next, JioPhone Prima 2, F320B, TCL Flip, Sonim XP3800, Kyocera flip phones, Freetel, itel Android keypad phones, MT6731 phones.
- Current secure-boot state of JioPhones after later updates is unknown; the reports are from 2018–2019 except the undated F220B post.
- No reliable regional prices found for the Qin phones, Nokia 8110 4G, 2720 Flip or 800 Tough. Tokopedia listings for the 2720 Flip exist, but were not opened.

## What is the status of mainline Linux / Nura on these chips?

### Takeaway
QM215/MSM8917 is the healthiest mainline family; MSM8905/8909 boots with data and SMS but lacks display-controller, GPU and merged audio support; MT6739 and SC9820E have no usable mainline port. No keypad phone has a documented full set of calls, audio and suspend on mainline.

### Cited Findings
- **Archiving.** In March 2026 the project said packages without a maintainer would move to `device/archived` after release 26.06; a port returns once someone maintains it — [project post, 24 Mar 2026](https://postmarketos.org/devel/2026/03/24/archiving-unmaintained-devices/). Page histories show the 8110 4G, 6300 4G and 8000 4G were archived on 23 June 2026 — [8110 history](https://wiki.nura.eco/index.php?title=Nokia_8110_4G_(nokia-argon)&action=history)
- **MSM8905/8909.** Mainline is "experimental" with 32-bit kernels. The text says Wi-Fi, Bluetooth and modem work, although the page's own summary box marks Bluetooth and modem "N" and audio "N". Phones with DSI panels depend on the bootloader framebuffer because the MDP3 display block is unsupported; SPI panels (as on the 8110 4G) work through a generic driver. GPU and audio exist only as out-of-tree branches — [Nura wiki, live, edited 27 Sep 2026](https://wiki.nura.eco/wiki/Qualcomm_Snapdragon_210_(MSM8909))
- **8110 4G port origin.** October 2022 submission with keypad, Wi-Fi, Bluetooth, charging, display and backlight working — [merge request 3527](https://gitlab.com/postmarketOS/pmaports/-/merge_requests/3527)
- **Suspend on the related MSM8916.** Disabled in the kernel since v6.1 because some phones did not wake; incoming calls do not wake the phone — [Nura wiki, live, edited 14 Nov 2026](https://wiki.nura.eco/wiki/Qualcomm_Snapdragon_410/412_(MSM8916)#Suspend)
- **QM215.** Marked working: display, GPU, audio, Wi-Fi, Bluetooth, camera, thermal, USB, storage. Modem partial; suspend and GPS not working. Sister chip MSM8917 is marked with suspend working and modem partial. SDM439: display, GPU and audio partial, modem not working — [Nura wiki, live, edited 1 Dec 2026](https://wiki.nura.eco/wiki/Qualcomm_Snapdragon_425/427/430/435_(MSM8917/MSM8920/MSM8937/MSM8940))
- **QM215 kernel activity.** The msm89x7 kernel fork was updated 26 Nov 2026; its lk2nd fork is archived — [GitHub org, stored 27 Nov 2026](https://github.com/msm89x7-mainline). The wiki now points to Codeberg for this community — [Nura wiki](https://wiki.nura.eco/wiki/Qualcomm_Snapdragon_425/427/430/435_(MSM8917/MSM8920/MSM8937/MSM8940))
- **VoLTE on mainline Qualcomm.** Provided by the 81voltd service; some carriers need a manual switch of the modem's carrier profile — [Nura Modem page, live, edited 14 Dec 2026](https://wiki.nura.eco/wiki/Modem)
- **MT6739.** Mainline: no. Every status field is empty — [Nura wiki, live, edited 5 May 2026](https://wiki.nura.eco/wiki/MediaTek_MT6739)
- **SC9820E / SL8521E.** A downstream 4.4 kernel boots without display output; mainline untested. GPU is Mali-T820, which Panfrost covers — [Nura wiki, live, edited 27 Sep 2026](https://wiki.nura.eco/wiki/Spreadtrum_SC9820E)
- **SC9863A.** Some mainline support but no phone ported; the page records that itel signs bootloaders with its own keys — [Nura wiki, live](https://wiki.nura.eco/wiki/Spreadtrum_SC9863A)
- **UMS512 (T610/T618).** T610 marked working for display, GPU, audio, USB and storage; Wi-Fi, Bluetooth and modem blank — [Nura wiki, live, edited 26 Nov 2026](https://wiki.nura.eco/wiki/Unisoc_Tiger_T610/T618_(UMS512))
- **Best Unisoc case.** Jolla C2 (UMS9230): display and GPU working Dec 2024, data and SMS early 2025, VoLTE and suspend June 2025, calls reported reliable Dec 2025 — [Sailfish forum thread](https://forum.sailfishos.org/t/mainline-linux-kernel-for-the-jolla-c2/21382)

### Inferences
- The Jolla C2 timeline suggests roughly a year of one skilled developer's work to bring a new chip from first display to reliable calls. Planning a mainline MT6739 port for a first release is not realistic.
- A phone without suspend fails as a feature phone, whatever else works. On MSM8909 and QM215, use the vendor kernel for daily use and keep mainline as a research branch.
- The archived Nokia ports need only a maintainer to return, which is a cheap early contribution for this project.

### Gaps
- SC7731E and MT6731 have no wiki page. No status found.
- No measurement of suspend, idle current or call quality on any keypad phone under mainline was found.
- The Nura GitLab instance returned an access-denied page to automated fetches, so current package files and merge request 8883 were not read. Archive dates come from wiki histories.

## How do portable phone OS projects keep ports cheap, and would a GSI work on keypad phones?

### Takeaway
Yes, a GSI works on at least one 32-bit MT6739 keypad phone and on two 64-bit Qin phones, with keylayout and density fixes as the main per-device work. Ready-made images are mostly 64-bit, so the project should plan to build its own 32-bit system image.

### Cited Findings
- **Treble / GSI.** See the K333, F21 Pro and F22 Pro reports above. Per-device work recorded: keylayout entries, screen density, Bluetooth offload and call routing switches — [K333](https://github.com/TrebleDroid/treble_experimentations/wiki/IKALL-K333), [F21 Pro](https://github.com/phhusson/treble_experimentations/wiki/DouQin-Qin-F21Pro)
- The K333 page gives a system-only flash. The F21 Pro needed a repacked super image written with the vendor's flash tool — same pages
- **32-bit supply.** Google's Android 16 GSIs come for ARM64 and x86_64 only and need a phone launched on Android 9 or later — [Android developers, updated 11 Dec 2026](https://developer.android.com/about/versions/16/gsi-release-notes). A June 2025 request for a 32-bit A/B image got no exact match, only an a64 one — [e.foundation forum](https://community.e.foundation/t/i-need-arm32-binder64-ab-version-of-gsi/71098/2)
- AndyYan's LineageOS GSIs remain active (folders updated Nov–Dec 2026) and name a64 as 32-bit ARM with 64-bit binder; only folder names were visible, so current 32-bit builds are unverified — [SourceForge](https://sourceforge.net/projects/andyyan-gsi/files/)
- **Halium.** Ubuntu Touch ports combine a Halium kernel, a root filesystem and a prebuilt Halium GSI, which removes most per-device vendor integration. The documented prebuilt is arm64; Halium older than 9 is no longer accepted for new ports — [UBports docs, live](https://docs.ubports.com/en/latest/porting/introduction/Intro.html). An older Halium page asks for 1 GB RAM to start, 2 GB recommended, and public kernel source — [Halium docs](https://docs.halium.org/en/latest/porting/first-steps.html)
- **lk2nd.** Adds a common fastboot and boot interface behind the stock bootloader, so the next stage is the same across phones. Its MSM8909 build lists the Nokia 6300 4G, 8000 4G, 8110 4G and CAT B35; its MSM8952 build lists the Cat S22 Flip and Redmi Go — [lk2nd device list, live](https://github.com/msm8916-mainline/lk2nd/blob/main/Documentation/devices.md)
- **Generic chip port.** Nura's `qcom-msm8909` target is meant to cover all MSM8909 devices with one experimental package, installed through lk2nd — [Nura wiki, live](https://wiki.nura.eco/wiki/Qualcomm_MSM8909_(qcom-msm8909))
- **MediaTek tooling.** mtkclient treats MT6739, MT6731 and MT8765 as one chip entry, so backup and recovery work carries across them — [mtkclient source, live](https://github.com/bkerler/mtkclient/blob/main/mtkclient/config/brom_config.py)
- **Why KaiOS has no such route.** Its vendor layer (Gonk) is per-device and often closed, with nothing comparable to Treble — [bmndc, 6 Aug 2024](https://bmndc.github.io/nokia-leo/news/2024/08/06/kaios-rom.html)

### Inferences: suggested port structure
1. **One system image per architecture:** arm32 with binder64 first, arm64 second. Keep the stock kernel, vendor partition and modem firmware. This is the cheapest way to keep calls and VoLTE.
2. **A small per-device folder:** device facts (screen size, density, second screen), keylayout file, softkey map, audio route switches, partition names, test results. Aim for data only, with no code.
3. **Second back end for Qualcomm KaiOS phones:** lk2nd, vendor or mainline kernel, same UI. Keep telephony behind one interface with two drivers: Android radio HAL, and ModemManager.
4. **Port tiers:** Tier 1 = calls, SMS, data, alarm from sleep, emergency call and idle drain all tested; Tier 2 = boots with known gaps.
5. **Hardware probe first:** a read-only script that prints chip, ABI, VNDK version, A/B layout, dynamic partitions and key codes, so a new phone can be classed before anything is flashed.

### Gaps
- No documented GSI on a keypad phone with 1 GB RAM or less. The K333 has 2 GB. This is the main open question for cheap phones.
- No documented GSI on an MT6739 KaiOS phone, and KaiOS phones may not have a Treble vendor partition at all.
- Whether a minimal system image without the full Android framework can drive the vendor radio and audio layers on the K333 needs a hands-on test.

## What power, memory and boot figures are typical?

### Takeaway
Published figures are thin. Vendor standby claims and platform RAM floors exist; measured idle drain, free RAM after boot and boot time do not.

### Cited Findings
- Nokia 8110 4G: 1500 mAh; up to 408 h standby and up to 11 h talk in one row, up to 600 h (3G) in the other — [GSMArena, live](https://m.gsmarena.com/nokia_8110_4g-9089.php)
- Android Go floor: 512 MB for Android 8.1 to 10, 1 GB for 11 and 12, 2 GB for 13 — [Android developers, stored 17 Dec 2026](https://developer.android.com/guide/topics/androidgo)
- KaiOS floor for 4G: 512 MB — [KaiOS](https://developer.kaiostech.com/docs/introduction/hardware)
- Nokia 6300 4G: 1500 mAh, 512 MB — [91mobiles](https://www.91mobiles.com/nokia-6300-4g-price-in-india)

### Inferences
- 1500 mAh over 408 h is about 3.7 mA average; over 600 h it is 2.5 mA. These are calculated from vendor claims and are best-case targets, not measurements. A reasonable first target is under 10 mA idle with LTE registered.
- 512 MB phones match Android 10 at the newest, so an Android 12 base needs 1 GB or more. This supports the K333 (2 GB) as the first product target and a lighter Linux stack for 512 MB phones.

### Gaps
- No measured free-RAM-after-boot, boot time or idle current for KaiOS, Android Go or Nura on any of these phones. Codex should log these on day one of hardware work.

## Regulatory matters

### Takeaway
IMEI registers in the region key on the handset's identity, not its OS, so replacing the OS while leaving modem firmware and IMEI untouched should not change registration. No regulator page was found that says this outright. Selling phones with the OS preinstalled brings maker duties, above all India's cell broadcast rules.

### Cited Findings

**Device registers**
- **Bangladesh (NEIR):** not enforcing. The January 2026 start did not happen and BTRC was waiting for government approval — [bdnews24, 29 Oct 2026](https://bdnews24.com/business/m3tw408h11). BTRC has proposed 1 January 2027, possibly a few weeks later; phones already on networks would be registered automatically and new illegal imports blocked — [Dhaka Tribune, stored 18 Dec 2026](https://www.dhakatribune.com/bangladesh/426735/illegal-mobile-phones-face-network-ban-in-early)
  - Source conflict: January 2026 headlines say NEIR went live on 1 January ([Digi Bangla](https://digibanglatech.news/162603)) and reported odd registrations ([Prothom Alo](https://en.prothomalo.com/science-technology/p9goxuzu0q)); only the titles were seen. The later October and December 2026 reports say it is not enforcing, and are followed here.
- **Pakistan (DIRBS):** an unapproved phone gets 60 days from first use with a local SIM; the count is tied to the IMEI, so a factory reset does not restart it. Invalid or duplicate IMEIs are non-compliant — [TechJuice 2026 guide](https://www.techjuice.pk/guides/pta-approval-in-2026-how-to-dodge-the-imei-block-and-save-your-wallet/) (secondary source)
- **India:** makers and importers must register IMEIs on the Device Setu portal before sale, testing or R&D. Altering an IMEI, or knowingly holding an altered device, carries up to 3 years in prison, a fine up to ₹50 lakh, or both. Devices with programmable IMEIs are treated as tampered — [FoneArena on DoT guidance](https://www.fonearena.com/blog/469059/dot-imei-registration-guidelines-tampering-penalties.html/amp)
- **India, Sanchar Saathi app:** the preinstall order of 28 Nov 2025 — [PIB](https://pib.gov.in/PressReleasePage.aspx?PRID=2197140) — was withdrawn days later — [GSMArena, 3 Dec 2025](https://www.gsmarena.com/india_backs_down_stops_requiring_smartphone_makers_to_preinstall_staterun_app-news-70546.php)
- **Nepal (MDMS):** bar phones were charged Rs 200 to register; unregistered phones were not being blocked as of the December 2023 article — [NepaliTelecom](https://www.nepalitelecom.com/mdms-phone-registration-cost). 2026 status unverified.

**Emergency alerts (India)**
- The 2023 rules cover smartphones and feature phones: alerts in English and Hindi, kept on screen until acknowledged, stored at least 24 hours, with sound, vibration and light. Handset OS developers are named alongside makers for phones sold in the previous four years — [SCC Online](https://www.scconline.com/blog/post/2023/04/11/ministry-of-communications-notified-indian-wireless-telegraphy-cell-broadcasting-service-for-disaster-alerts-rules-legal-research-legal-update-legal-news/)
- The September 2024 amendment adds spoken alerts in Hindi, English and four more languages, growing by four a year. Industry said 2G feature phones lack the memory, while 4G ones such as Jio's can manage — [Business Standard, 24 Sep 2024](https://business-standard.com/industry/news/new-challenge-feature-phone-companies-likely-to-red-flag-dot-mandate-124092401033_1.html)

**VoLTE**
- LineageOS states that Android has no standard open IMS implementation and vendor ones are closed, so VoLTE is missing on affected builds — [LineageOS wiki](https://wiki.lineageos.org/quirks/ims/)
- Nepal Telecom's VoLTE worked on phones tested jointly with makers, and custom or regional firmware lowered the odds — [NepaliTelecom, 2021, modified June 2026](https://nepalitelecom.com/2021/05/reason-why-ntc-volte-is-not-working-phones.html)
- GSI evidence: VoLTE worked on the Qin F21 Pro except in Israel — [phh wiki](https://github.com/phhusson/treble_experimentations/wiki/DouQin-Qin-F21Pro)

### Inferences
- Design rules for the project: never write to modem, NV, persist or IMEI partitions; ship installers that refuse to touch them; back them up before the first flash; never include IMEI tools. This keeps the project clear of India's tampering rules and protects calibration data.
- Emergency calling must work without a SIM and from the locked screen, and belongs in the Tier 1 test gate. The region's emergency numbers should come from the SIM/network plus a country table.
- Cell broadcast receive, persistent display, 24-hour storage and text-to-speech should be in the core design, since India names OS developers.
- Jio runs a 4G network without 2G/3G voice fallback (general knowledge, not sourced here). Without working VoLTE, a phone on Jio cannot make normal calls. This favours keeping the vendor IMS stack.
- A maker preloading this OS would probably need fresh type approval or a variant filing, because software is part of the approved configuration. Confirm with a test lab.
- GPL: publishing images with a vendor kernel means publishing the matching kernel source. For the K333 and Qin phones the stock kernel can stay in place (not redistributed) until source is obtained. Vendor blobs should be reused from the phone, not shipped.

### Gaps
- No regulator statement was found on user OS replacement in any country.
- Indonesia: registration applies to imported phones, but no 2026 primary text was read. Sri Lanka and Myanmar are introducing IMEI registers ([Eleos](https://eleoscompliance.com/en/article/sri-lanka-sri-lanka-mandatory-imei-registration--dirbs-system), [BNI](https://www.bnionline.net/en/node/113788)); details unread. Philippines, Vietnam, Thailand and Malaysia not covered.
- No published VoLTE handset whitelist was found for Jio, Airtel, Grameenphone, Robi or Banglalink; Robi's page returned "not found". Test on real SIMs.
- Type approval rules were not read in primary form.
