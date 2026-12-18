# Open source code bases for an open KaiOS alternative (Linux-class keypad phones, 256 MB to 1 GB RAM, 240x320, D-pad + T9, no touch)

Method note for the writer. Repository dates marked "(git, 2026-12-18)" are the HEAD commit date of the default branch (or the named branch), read directly with `git fetch --depth 1` on 18 Dec 2026. Nothing was compiled for this research. "Buildable" below always means one of: (a) published build steps exist, (b) every repository in the manifest resolves, or (c) a distributor ships binaries. The label says which. The postmarketOS wiki, MozillaWiki memory pages, the Osmocom wiki and (for git) Codeberg refused automated access, so facts from those were taken from git packages or other pages instead.

## 1. What is the state of KaiOS (company, versions 2.5 / 3.x / 4.x), and is any published source buildable?

### Takeaway
KaiOS Technologies still exists but is US- and merchant-focused; its public engine source stopped in August 2024 at Gecko 123. The engine, API daemon and AOSP glue are published under open licences with emulator build steps. The modern Gaia apps, the store, and the vendor modem/IMS blobs are not published.

### Cited Findings
**Company and product**
- The company site carries a 2026 copyright, no dated news, and now gives equal billing to a merchant SoftPOS product line beside the phone platform — [kaiostech.com](https://www.kaiostech.com/)
- No report of insolvency, sale or shutdown turned up in searches; a Nov 2026 copy of Wikipedia still lists the OS as current, and names TCL as largest shareholder — [Wikipedia](https://en.wikipedia.org/wiki/KaiOS)
- Community view (opinion, Oct 2025): BananaHackers volunteers describe a wind-down of their KaiOS work, citing Meta pulling WhatsApp and Facebook, 3.x/4.x being mostly US-only, rare OEM updates, ageing Gecko, and Fabrice Desré leaving KaiOS for Apple — [BananaHackers thread](https://groups.google.com/g/bananahackers/c/m3RO71OKf2A)
- WhatsApp itself confirms that KaiOS support has ended (no date on page) — [WhatsApp FAQ](https://faq.whatsapp.com/420008397294796/?helpref=hc_fnav)

**Versions** (table from kaios.dev, an independent developer site, updated Jan 2026)

| Version | Gecko | Market | Notes |
|---|---|---|---|
| 2.5.x | 48 | Global | no PWA, asm.js only, about 1300 apps, debug on some models |
| 3.0 / 3.1 | 84 | US only | PWA, WASM, about 420 apps, no sideloading |
| 4.0 | 123 | US only | Android 14 base, SM4635 5G, no sideloading |

  — [kaios.dev FAQ](https://kaios.dev/faq/); [kaios.dev on 4.0](https://kaios.dev/2024/12/whats-coming-in-kaios-4.0/)
- First 4.0 device is the TCL Flip 4, with 1 GB RAM — [Notebookcheck](https://www.notebookcheck.net/TCL-Flip-4-takes-on-Nokia-2660-Flip-with-15-day-battery-life-and-KaiOS.1024729.0.html). KaiOS's own table lists 2 GB as the 5G minimum, so the two sources disagree — [KaiOS hardware page](https://developer.kaiostech.com/docs/introduction/hardware)
- KaiOS minimums for the 2.5/2.6 line: 256 MB RAM / 512 MB flash on 3G, 512 MB RAM / 4 GB flash on 4G; QVGA only; listed 4G chips are Unisoc 9820E and 8521, MediaTek 6731 and 6739, Qualcomm 8905, 8909 and 215 — [KaiOS hardware page](https://developer.kaiostech.com/docs/introduction/hardware)
- The 3.1 phone Nokia 2780 Flip shipped with 512 MB RAM on QM215, which proves Gecko 84 fits that class — [GSMArena](https://m.gsmarena.com/nokia_2780_flip-11973.php)

**What is published, and its status**

| Repo | Licence | Last commit (git, 2026-12-18) | Content | Build status |
|---|---|---|---|---|
| [kaiostech/gecko-b2g](https://github.com/kaiostech/gecko-b2g) | MPL-2.0 | 2024-08-15 | Full Gecko 123.0 tree plus `dom/b2g` (telephony, SMS, SIM, IMS registration, Wi-Fi, FM, camera, input method, virtual cursor) and `dom/system/gonk/radio` | Steps published; not verified by me |
| [kaiostech/api-daemon](https://github.com/kaiostech/api-daemon) | Apache-2.0 | 2023-07-05 | Rust websocket daemon: apps, contacts, settings, power, telephony, tcpsocket, libsignal, FOTA, accounts | Cargo project; ARMv7 prebuilts mentioned in README |
| [kaiostech/manifests](https://github.com/kaiostech/manifests) | none seen | 2021-02-12 | repo manifests for the Android 10 emulator | All listed kaiostech repos resolve |
| [kaiostech/B2G](https://github.com/kaiostech/B2G) | Apache-2.0 | 2023-02-28 | Top-level build scripts; emulator-10 steps | Steps published, emulator only |
| [kaiostech/gonk-misc](https://github.com/kaiostech/gonk-misc) | LICENSE present | 2022-01-26 | init scripts, low-memory killer daemon, b2g-info/procrank | Part of manifest |
| [kaiostech/gonk-binder](https://github.com/kaiostech/gonk-binder) | not checked | 2024-01-11 | AIDL bridge, includes VoLTE/WFC interfaces | Part of manifest |

- The Gecko fork ships a build config that switches on IMS, RIL, Bluetooth, FM and camera, and it expects a Gaia directory (`GAIADIR`) that is not in the repository; no `kaiostech/gaia` or kernel repo resolved — [gecko-b2g](https://github.com/kaiostech/gecko-b2g)
- The build needs KaiOS's patched NDK. Its download host still answered HTTP 200 on 18 Dec 2026, and the README also documents rebuilding that NDK — [capyloon/B2G README](https://github.com/capyloon/B2G)
- MozillaWiki documents the same emulator route and asks for 120 GB of disk; last edited Dec 2020 — [MozillaWiki KaiOS](https://wiki.mozilla.org/KaiOS)
- 4.0 moves the KaiOS RIL to AIDL compatible with Android 14, adding VoNR, VoWiFi and eSIM — [KaiOS 4.0 overview](https://developer.kaiostech.com/docs/sfp-4.0/introduction/overview)
- Kernel drops come from OEMs, not KaiOS. HMD's page currently lists only the Nokia 6300 4G and 8000 4G among KaiOS models — [HMD open source](https://hmd.com/en_int/opensource). The 8110 4G drop covered a Linux 3.10 kernel, B2G and some libraries, without Qualcomm's proprietary parts — [BananaHackers wiki mirror](https://bmndc.github.io/wiki/devices/nokia-argon)
- KaiOS 3.x retail phones can now be opened in some cases: "JScalated" (June to Oct 2026) goes from the browser address bar to authorised ADB on affected firmware, but not root — [kaios.dev post](https://github.com/Tombarr/kaios-dev-blog/blob/main/content/posts/Jscalated-KaiOS-3.x.md)

### Inferences
- gecko-b2g is the best public reference for how a web feature phone OS talks to an Android RIL, but as an engine it has missed every Gecko security fix since about 123 (Feb 2024). Firefox main is at 164. Shipping it as is would be unsafe.
- Missing from a bootable product: system UI and apps, any device tree other than the emulator, vendor RIL/IMS blobs, firmware. The store is also closed, but the user does not need it.
- The 2.5 line (Gecko 48), which is what Asian phones run, has no modern public source beyond OEM GPL/MPL drops.

### Gaps
- No 2026 shipment, headcount or funding data found.
- Whether anyone outside KaiOS has built gecko-b2g at its Aug 2024 HEAD is unverified.
- The "no longer actively maintained" banner on the 4.0 docs looks like a stock documentation-site banner, so do not read it as an end-of-life notice.

## 2. What is the state of the descendants (B2G OS, Gaia, GerdaOS, Capyloon, others), and is there any new open feature phone OS?

### Takeaway
Every B2G descendant is dormant. Capyloon is the most complete and most modern, but stopped in August 2024 and targets touch phones. Gaia v2.5/v2.6 remains the only complete, Apache-licensed set of web phone apps. No open, web-based, keypad OS launched in 2025 or 2026 was found.

### Cited Findings

| Project | Licence | Last commit (git, 2026-12-18) | Gives you | Missing | Verdict |
|---|---|---|---|---|---|
| [mozilla-b2g/gaia](https://github.com/mozilla-b2g/gaia) | Apache-2.0 | master 2016-09-20; v2.6 2016-07-29; v2.5 2016-05-24; v1.3t 2015-03-12 | v2.5/v2.6: dialer/contacts (communications), SMS, email, calendar, clock, FM, music, camera, settings, WAP push, emergency call, cell broadcast, cost control | Touch UI; needs old `navigator.moz*` APIs; master kept only 8 app folders | Reuse logic and test cases (phone numbers, MMS, vCard, STK), not the UI |
| [mozilla-b2g/B2G](https://github.com/mozilla-b2g/B2G), [mozilla-b2g/gecko-b2g](https://github.com/mozilla-b2g/gecko-b2g) | Apache-2.0 / MPL-2.0 | 2016-09-06 / 2016-08-10 | History | Everything current | Archive only |
| [capyloon/nutria](https://github.com/capyloon/nutria) | AGPL-3.0 | 2024-08-14 | System UI, homescreen, dialer, messages, contacts, settings, keyboard, camera, files, media; runs on Linux desktop too | Touch layouts | Reference; AGPL affects reuse |
| [capyloon/gecko-b2g](https://github.com/capyloon/gecko-b2g) | MPL-2.0 | 2024-08-01 | Gecko 123.0 with Linux, Mobian and PinePhone configs besides Gonk | Security updates | Best starting point if reviving B2G |
| [capyloon/B2G](https://github.com/capyloon/B2G) + [manifests](https://github.com/capyloon/manifests) | Apache-2.0 / none seen | 2023-12-26 / 2023-09-18 | Android 10 and 13 builds: emulator, Pixel 3a, Pixel 6a, OnePlus X, arm32 and arm64 GSI (Android 10), arm64 GSI (Android 13) | See below | Partly broken |
| [capyloon/api-daemon](https://github.com/capyloon/api-daemon) | Apache-2.0 | 2023-07-04 | Fork with added services | - | Reusable in part |
| [project-pris/system (GerdaOS)](https://gitlab.com/project-pris/system) | not checked | 2020-05-04 | Patched KaiOS 2.5 system for Nokia 8110 4G | Proprietary KaiOS base | Not a base |
| [jan-os/janos](https://github.com/jan-os/janos) | not checked | 2015-03-09 | Headless B2G idea | All | Archive only |
| [Mudita/MuditaOS](https://github.com/Mudita/MuditaOS) | custom licence file, read before use | 2025-09-25 | Open source, non-Linux, e-ink keypad phone OS | Not Linux-class, no browser | Design reference |
| [SudoMaker/Notkia](https://github.com/SudoMaker/Notkia) | none seen | 2022-10-23 | Replacement Linux board in a Nokia shell | Niche hardware | Not a base |

- Capyloon manifests: in the Android 13 GSI manifest, 19 of the 20 repositories checked resolve and one does not (`platform_frameworks_native`), so that target cannot sync as written. The Android 13 base manifest used by device builds resolves fully — [capyloon/manifests](https://github.com/capyloon/manifests), checked by git on 2026-12-18
- GerdaOS's last roadmap tells users with serious problems to go back to rooted stock v17 firmware, and drops full images in favour of patchers — [GerdaOS issue 51](https://gitlab.com/project-pris/system/-/issues/51)
- The `b2g-community`, `openGiraffes` and several guessed BananaHackers repositories did not resolve by git on 2026-12-18 (absent, renamed or private).
- New 2026 keypad phones do not fill the gap. Commodore's Callback 8020 uses Jolla's Sailfish OS, 4 GB RAM and a $499 price — [It's FOSS](https://itsfoss.com/news/commodore-callback-8020-launch/)

### Inferences
- "Fork B2G" means adopting a two-year-dormant engine and writing a new keypad UI anyway. The durable value is in the API design, api-daemon, RIL code and Gaia's phone logic.
- AGPL on Nutria means a fork of its UI must stay AGPL. Gaia (Apache-2.0) is freer for OEM use.

### Gaps
- H5OS (Acadine): no public source found; treat as closed and defunct.
- Codeberg blocked git access, so chooj and other Codeberg-hosted KaiOS apps were not checked.

## 3. What Linux or Android alternatives exist, and which web engine is realistic in 256 MB and 512 MB?

### Takeaway
For telephony, a trimmed AOSP / low-RAM Android base with vendor modem blobs is the practical route. Mainline Linux is strong only on some Qualcomm chips, and the feature phone ports were archived. For the engine, GeckoView (current, 32-bit ARM still built) is the safest pick for 512 MB on 32-bit chips. WPE WebKit is the best pick on 64-bit. No patched general web engine has published evidence of working well in 256 MB.

### Cited Findings
**Operating system bases**

| Base | Licence | Last activity | Fit for keypad phones | Verdict |
|---|---|---|---|---|
| AOSP / Android Go + keypad shell | Apache-2.0 + vendor blobs | active | Vendor BSPs exist for feature phone chips; modem and VoLTE come with the blobs | **Best practical base** |
| [TrebleDroid device_phh_treble](https://github.com/TrebleDroid/device_phh_treble) (generic images) | not seen | 2026-10-14 | Quick bring-up on Treble devices | Useful for prototypes |
| [LineageOS](https://github.com/LineageOS/android) | mostly Apache-2.0 | 2026-12-12 | No feature phone target found | Source of patches |
| postmarketOS, renamed Nura in Sept 2026 | mixed | [pmaports](https://gitlab.postmarketos.org/postmarketOS/pmaports) 2026-12-18 | See next list | Developer track only |
| [Buildroot](https://github.com/buildroot/buildroot) | GPL-2.0 | 2026-12-18 | Packages WPE 2.50.5, Cog 0.18.5, oFono 2.18, ModemManager 1.24.2 | Good for an emulator or appliance image |
| [Igalia/meta-webkit](https://github.com/Igalia/meta-webkit) (Yocto) | MIT | 2026-12-15, at WPE 2.54.5 | Freshest WPE recipes | Best embedded Linux recipe source |
| [LuneOS](https://github.com/webOS-ports/meta-webos-ports) | not seen | 2026-12-02 | 23 touch or QWERTY targets, Yocto + Halium + Qt6 | Too heavy; good Halium reference |
| [webOS OSE](https://github.com/webosose/build-webos) | not seen | 2025-03-27 (2.28.0) | Raspberry Pi class, Chromium 120 | No |
| [Sxmo](https://git.sr.ht/~mil/sxmo-utils) | not checked | 2026-12-10 | Button-driven menus on Linux phones, no web shell | Interaction ideas |
| [Ubuntu Touch / Lomiri](https://gitlab.com/ubports/development/core/lomiri) | not checked | 2026-12-16 | Touch, high RAM | No |

- postmarketOS is now called Nura — [Nura blog banner](https://nura.eco/blog/2026/05/08/q6voice-project/); [It's FOSS](https://itsfoss.com/news/postmarketos-nura-rebranding/)
- **Feature phone ports are archived.** Five KaiOS Nokias (all 240x320) have packages, and all five sit in `device/archived`: 8110 4G (`argon`, MSM8905), 6300 4G (`leo`, MSM8909), 8000 4G (`sparkler`, MSM8909) and 2780 Flip (`weeknd`, QM215) on near-mainline kernels, and 2720 Flip (`beatles`) on a device-specific kernel. The 8110 and 2780 packages are labelled unmaintained. Panel init sequences for those two are in the packages and reusable — [pmaports archived devices](https://gitlab.postmarketos.org/postmarketOS/pmaports/-/tree/main/device/archived)
- No JioPhone or LYF device package appears in the repository listing — [pmaports](https://gitlab.postmarketos.org/postmarketOS/pmaports)
- A generic MSM8905/8909 device package is still in `testing`, on a 6.12.1 near-mainline kernel — [device-qcom-msm8909](https://gitlab.postmarketos.org/postmarketOS/pmaports/-/tree/main/device/testing/device-qcom-msm8909). Kernel tree last touched 2026-04-13 — [msm8916-mainline/linux](https://github.com/msm8916-mainline/linux). It holds device trees for the Nokia 8110 4G, 6300 4G and 8000 4G. Bootloader [lk2nd](https://github.com/msm8916-mainline/lk2nd) (2026-12-15) carries MSM8905 and MSM8909 reference boards, but no KaiOS phone in its 8909 list
- QM215/MSM8917 work continues in [msm89x7-mainline/linux](https://github.com/msm89x7-mainline/linux) (2026-12-09), which holds a Nokia 2780 Flip device tree. So the distro packages are archived, but the kernel support for four KaiOS Nokias still exists in live trees. What works on each (modem, audio, Wi-Fi) could not be read, because the wiki blocks automated access
- For Unisoc, the only SoC packages in `testing` are for UMS9230, a smartphone chip. None target SC9820E, SC9832E or T107/T117 — [pmaports](https://gitlab.postmarketos.org/postmarketOS/pmaports)
- Android RAM floors: 512 MB for 8.1 Go, 1 GB for 11 Go, 2 GB for 13 Go — [Wikipedia, Android Go](https://en.wikipedia.org/wiki/Android_Go). These bind Google-certified devices
- No maintained open launcher built for D-pad and no touch was found on F-Droid. Nearest are text-first launchers ([BetterLauncher](https://f-droid.org/en/packages/com.pierspad.betterlauncher/), GPL-3.0, Dec 2026), whose pages do not claim D-pad support

**Web engines: status**

| Engine | Licence | Last commit (git, 2026-12-18) | 32-bit ARM | Security patched? |
|---|---|---|---|---|
| [Gecko / GeckoView](https://github.com/mozilla-firefox/firefox) | MPL-2.0 | 2026-12-18 (164.0a1) | Yes: `android-arm` build jobs are in the tree; Mozilla said in Sept 2025 that 32-bit ARM stays supported, with Android 8.0 as minimum — [Mozilla](https://blog.mozilla.org/futurereleases/2025/09/15/raising-the-minimum-android-version-for-firefox/); the Dec 2026 tree still sets minimum SDK 26 (Android 8.0) | Yes |
| [Sailfish Gecko](https://github.com/sailfishos/gecko-dev) + [browser](https://github.com/sailfishos/sailfish-browser), embedded on Linux/Qt | MPL-2.0 (browser) | 2026-08-20 / 2026-12-14 | Not checked | ESR 115 based, so behind current Gecko |
| [WPE WebKit](https://github.com/WebKit/WebKit) | LGPL-2.1+ and BSD | 2.54 branch 2026-12-17; 2.52 branch 2026-12-16 | **Degrading, see below** | Yes, with published advisories — [WPE FAQ](https://wpewebkit.org/about/faq.html) |
| [WPE Android](https://github.com/Igalia/wpe-android) | LGPL-2.1 | 2026-12-17 | Not checked | WebView-like library; packaging still a TODO in its README |
| [RDK WPEWebKit fork](https://github.com/WebPlatformForEmbedded/WPEWebKit) | WebKit licences | 2026-12-16 | Used on set-top boxes | Vendor-driven |
| Chromium / Android WebView | BSD | active | ARM listed — [Chromium docs](https://chromium.googlesource.com/chromium/src.git/+/HEAD/docs/supported_platforms.md) | Yes, but Android 10+ only since Chrome 139 (Aug 2025) — [chromium-dev](https://groups.google.com/a/chromium.org/g/chromium-dev/c/vEZz0721rUY) |
| [Servo](https://github.com/servo/servo) | MPL-2.0 | 2026-12-18 (0.9.0, 11 Dec) | Android armv7 target in build script | Pre-1.0 |
| [Ladybird](https://github.com/LadybirdBrowser/ladybird) | BSD-2 | 2026-12-18 | Alpha, 23 Nov 2026, macOS and Linux desktop only — [Phoronix](https://phoronix.com/news/Ladybird-Browser-Alpha) | Alpha |
| [NetSurf](https://github.com/netsurf-browser/netsurf) | GPL-2.0 | 2026-12-17; last release 3.11, Dec 2023 | Yes | Cannot run modern web apps; limited Duktape JS |
| [QtWebKit](https://github.com/qtwebkit/qtwebkit) | LGPL/BSD | 2023-03-21 | - | Dead |
| [litehtml](https://github.com/litehtml/litehtml) (BSD), [Lexbor](https://github.com/lexbor/lexbor) (Apache-2.0) | - | 2026-12-16 / 2026-12-17 | Yes | Parser/layout libraries, no JS engine or web APIs |
| [QuickJS](https://github.com/bellard/quickjs) (MIT), [quickjs-ng](https://github.com/quickjs-ng/quickjs) (MIT), [Escargot](https://github.com/Samsung/escargot) (LGPL-2.1) | - | 2026-12-16 / 18 / 18 | Yes | JS engines only |

- **32-bit WebKit warning.** Igalia's 2026 plan says 2.52 is the last release with a 32-bit JIT, and that 2.54 onward runs on 32-bit only through the slow CLoop interpreter, without WebAssembly — [Igalia slides](https://speakerdeck.com/mariospr/igalia-and-webkit-status-update-and-plans-2026). Source check: WebKit main has no ARMv7 JIT files at all. The 2.54 branch is in between: ARMv7 assembler files and the CMake default remain, while the 32-bit WebAssembly JIT is gone and `PlatformEnable.h` no longer enables the JIT for Thumb-2. Test a real 32-bit 2.54 build before relying on either reading — [WebKit repo](https://github.com/WebKit/WebKit)
- Arch Linux ARM ships a WPE 2.54.2 binary for armv7h, so it does compile for 32-bit — [Arch Linux ARM](https://archlinuxarm.org/packages/armv7h/wpewebkit)
- WPE's supported hardware page names one Qualcomm part (APQ8017, Adreno 306) and no Unisoc or MediaTek — [WPE hardware](https://wpewebkit.org/about/supported-hardware.html)

**Published memory numbers** (different pages, devices and metrics; do not compare as a benchmark)

| Engine / system | Number | Context | Source |
|---|---|---|---|
| Firefox OS 1.x | b2g 57.6 MB + apps 21.7 and 14.1 MB PSS; all processes 105.7 MB | GeeksPhone Keon, 2013 | [Mozilla blog](https://blog.mozilla.org/nnethercote/2013/12/17/system-wide-memory-measurement-for-firefox-os/) |
| Firefox OS at 256 MB | modem about 100 MB, usable about 150 MB, non-B2G processes about 60 MB, free under 5 MB | Bug report | [Bug 995931](https://bugzilla.mozilla.org/show_bug.cgi?id=995931) |
| Gecko 84 (KaiOS 3.1) | whole phone in 512 MB | Nokia 2780 | [GSMArena](https://m.gsmarena.com/nokia_2780_flip-11973.php) |
| Gecko 123 (KaiOS 4.0) | whole phone in 1 GB | TCL Flip 4 | [Notebookcheck](https://www.notebookcheck.net/TCL-Flip-4-takes-on-Nokia-2660-Flip-with-15-day-battery-life-and-KaiOS.1024729.0.html) |
| WPE 2.50.6 web process | 222 to 237 MB RSS, stable with JIT off; grew about 30 MB/hour with JIT on | Cog on Raspberry Pi 5, one kiosk user | [WPE issue 1569](https://github.com/WebPlatformForEmbedded/WPEWebKit/issues/1569) |
| WPE 2.38 | user caps of 140 MB (web process) and 182 MB (total) | i.MX8 Plus | [WPE issue 1569](https://github.com/WebPlatformForEmbedded/WPEWebKit/issues/1569) |
| WPE apps on Comcast X1 | 190 MB cap per app | Set-top box rule | [Comcast docs](https://docs.developer.comcast.com/docs/memory-monitor) |
| Chromium, embedded Linux | 1 GB RAM needed; 272 MB on disk against 74.5 MB for Cog | Avnet boards | [Avnet](https://embedded.avnet.com/simple/latest/sources/simplecore-distro/docs/simplecore-distro/appnotes/browser-comparison.html) |
| Android WebView renderer | about 55 MB PSS after light use; 133 MB RSS | Pixel 10 Pro Fold demo, excludes host app | [Android docs](https://developer.android.com/topic/performance/memory/guide/webview-memory?authuser=1) |
| Servo 0.9.0 | 1,063 MB average, 1,255 MB peak | Speedometer 3.1 on a laptop | [Servo blog](https://servo.org/blog/2026/12/11/servo-0.9.0-release/) |
| QuickJS | 367 KiB code for hello world | x86 | [bellard.org](https://bellard.org/quickjs/) |

### Inferences
- **512 MB, 32-bit Cortex-A7 (MSM8905/8909 class): GeckoView on a low-RAM Android 8.1 to 11 base**, one content process, no background tabs. It keeps 32-bit ARM support and runs on Android 8+, where current WebView needs Android 10+. KaiOS 3.1 shows an older Gecko fits 512 MB, but current Gecko in 512 MB is unproven and must be measured first.
- **1 GB, or 64-bit (Cortex-A53) chips:** either GeckoView, WPE Android, or WPE + Cog on Linux. WPE keeps its JIT on 64-bit.
- **256 MB: do not promise general web apps.** About 100 MB can go to the modem, and one WPE page process in the field uses 140 to 240 MB. Realistic options are a native shell (for example [LVGL](https://github.com/lvgl/lvgl), MIT, 2026-12-17) with QuickJS mini-apps, or server-side rendering.
- A small engine abstraction in the shell (load URL, inject JS, key events, permissions) lets the project move between GeckoView, WPE and WebView. That protects against the 32-bit risk.

### Gaps
- No published memory figure for current Gecko or WPE on a 512 MB, 240x320 ARMv7 phone. This is the most important measurement to take before committing.
- NetSurf, litehtml, Lexbor: no trustworthy published RAM figures found.
- LineageOS and Android Go builds specifically for keypad phones: no maintained public project found.

## 4. Which open telephony stacks exist, and what works with VoLTE in 2026?

### Takeaway
2G/3G calls, SMS and data are solved in open source (oFono, ModemManager, B2G RIL). VoLTE is not solved for feature phone chips. The only dependable VoLTE in this class comes from vendor blobs behind the Android radio and IMS interfaces.

### Cited Findings

| Component | Licence | Last commit (git, 2026-12-18) | Role | VoLTE state |
|---|---|---|---|---|
| Android IRadio + vendor IMS | Vendor blob | - | Standard on every shipping Android or KaiOS phone | Works where the carrier approved the device |
| [B2G RIL in gecko-b2g](https://github.com/kaiostech/gecko-b2g) | MPL-2.0 | 2024-08-15 | JS/C++ client for Android radio HAL, with IMS registration and video call hooks | Depends on the vendor IMS |
| [oFono](https://git.kernel.org/pub/scm/network/ofono/ofono.git) | GPL-2.0 | 2026-05-20 | Telephony daemon with D-Bus API | No general IMS stack |
| [ModemManager](https://gitlab.freedesktop.org/mobile-broadband/ModemManager) | GPL-2.0+/LGPL-2.0+ | 2026-11-17 | Modem control on Linux | Relies on helpers such as 81voltd |
| [81voltd](https://gitlab.postmarketos.org/modem/81voltd) | GPL-2.0 | 2026-11-23 | Answers the Qualcomm modem's request for an IMS data connection, so the modem's own IMS stack can register | Packaged by Nura for Qualcomm devices and by [Debian](https://tracker.debian.org/81voltd) |
| [OpenIMSd](https://gitlab.postmarketos.org/modem/openimsd/openimsd) | GPL-3.0 | 2025-03-02 | Configures Qualcomm baseband for IMS over QMI | IMS registration ticked in roadmap, voice service not. Research posts continue to 8 Dec 2026 — [openimsd.de](https://www.openimsd.de/). NLnet grant began June 2024 — [NLnet](https://nlnet.nl/project/VoLTE-Qualcom/) |
| [imsd (Van Assche)](https://codeberg.org/DylanVanAssche/imsd) | GPL-3.0 | 2024-04-07 (from web page) | Reverse engineering notes and proof of concept | Not a product |
| [phhusson/ims](https://github.com/phhusson/ims) | GPL-2.0 | 2025-01-15 | Open Android IMS app | Dormant; no support matrix published |
| [doubango](https://github.com/DoubangoTelecom/doubango) | GPL-3.0 (not re-checked) | 2019-04-30 | SIP/IMS framework | Dormant; once proposed for Ubuntu Touch — [UBports](https://ubports.com/blog/1/post/first-steps-in-volte-support-for-ubuntu-touch-3768) |
| [callaudiod](https://gitlab.com/mobian1/callaudiod) | GPL-3.0+ | 2026-12-03 | Call audio switching | **Deprecated**; its README points to WirePlumber |
| q6voice / q6voiced | GPL-2.0 kernel patches | in distro kernels | Routes Qualcomm call audio | Out of tree since 2020; funded replacement inside the kernel announced May 2026 — [Nura blog](https://nura.eco/blog/2026/05/08/q6voice-project/) |
| [libhybris](https://github.com/libhybris/libhybris) | Apache-2.0/BSD | 2026-06-24 | Uses Android blobs from glibc Linux | Enabler for Halium |

- Working reports in 2026: one developer had two-way VoLTE calls with audio on a Fairphone 6 under postmarketOS, tested on KPN only, with kernel patches still landing — [Lemmy post](https://lemmy.world/comment/25003426). Forum users report OnePlus 6 working with occasional faults, and mixed or broken results on Pixel 3a and OnePlus 6T — [UBports forum](https://forums.ubports.com/post/90936)
- On MediaTek phones, much of the IMS signalling runs on the application processor inside a closed vendor component, so a Qualcomm-style helper does not transfer — [UBports blog](https://ubports.com/blog/1/post/first-steps-in-volte-support-for-ubuntu-touch-3768)

### Inferences
- A pure Linux build cannot be sold for daily use on VoLTE-only networks. India's Jio is the key case: it has no 2G/3G fallback (background knowledge, confirm with the networks researcher).
- The portable layer is the stable Android radio/IMS interface, not a modem driver. Build against AOSP's telephony framework or port the B2G RIL; keep oFono/ModemManager as a second backend for development boards.
- For Qualcomm mainline experiments, 81voltd is the most mature piece. It is unproven on MSM8905/8909.

### Gaps
- No evidence for or against 81voltd on MSM8909/QM215 modems.
- No open VoLTE path found for Unisoc, the chip family behind many budget feature phones.

## 5. Which open input methods and word lists cover the target languages?

### Takeaway
TT9 (Apache-2.0, active) is the best T9 engine and already covers Hindi, Hinglish, Gujarati, Indonesian, Vietnamese, Thai and Filipino. Bangla, Urdu, Nepali, Sinhala, Tamil, Burmese and Khmer keypad maps must be created. Good word lists exist for most of them, but many are GPL or CC-BY-SA.

### Cited Findings
- [sspanak/tt9](https://github.com/sspanak/tt9): Apache-2.0, last commit 2026-12-07, Java Android IME for physical keypads, tested on phones such as Qin F21 Pro+ and CAT S22 Flip. Dictionary storage runs from 5 to 6 MB for small languages up to 100 to 170 MB for large ones; the full app needs 265 MB or more, the lite app 6 to 8 MB
- Language definitions present in TT9 for this region: Hindi, Hinglish, Gujarati, Indonesian, Vietnamese, Thai, Filipino, Chinese. Not present: Bengali, Urdu, Nepali, Sinhala, Tamil, Burmese, Khmer — [definitions folder](https://github.com/sspanak/tt9/tree/master/app/languages/definitions)
- TT9's key maps are small YAML files (digit to letters), easy to convert to JSON. Word list licences vary: Hindi mixes GPL, CC-BY-SA and CC-100 data; Indonesian is public domain; Thai has an MIT list; Vietnamese is mixed — [dictionary readmes](https://github.com/sspanak/tt9/tree/master/docs/dictionaries)

| Language | TT9 | Word list or engine candidates (entries) | Licence |
|---|---|---|---|
| Bangla | No | [Indic Keyboard dictionaries](https://github.com/jishnu7/dictionaries) bn (392,080, with frequencies); [LibreOffice](https://github.com/LibreOffice/dictionaries) bn_BD (87,640); [riti](https://github.com/OpenBangla/riti) engine in Rust (2026-12-13) | GPL-2.0; GPL-2.0; MPL-2.0 |
| Hindi | Yes | Indic Keyboard hi (202,945); LibreOffice hi_IN (207,695) | GPL-2.0; GPL |
| Urdu | No | Indic Keyboard ur (221,601); [AnySoftKeyboard](https://github.com/AnySoftKeyboard/AnySoftKeyboard) Urdu pack | GPL-2.0; Apache-2.0 code |
| Nepali | No | Indic Keyboard ne (105,978); LibreOffice ne_NP (39,925) | GPL-2.0; LGPL-2.1 |
| Sinhala | No | LibreOffice si_LK (30,320); [FrequencyWords](https://github.com/hermitdave/FrequencyWords) si (12,188); AnySoftKeyboard pack | GPL-3.0; CC-BY-SA-4.0; Apache-2.0 code |
| Tamil | No | Indic Keyboard ta (368,277); LibreOffice ta_IN (83,607) | GPL-2.0; MPL-1.1 |
| Indonesian | Yes | TT9 list; LibreOffice id (46,906); FrequencyWords id (357,441) | Public domain; LGPL-3.0; CC-BY-SA-4.0 |
| Vietnamese | Yes | FrequencyWords vi (94,644); LibreOffice vi (6,632 syllables) | CC-BY-SA-4.0; GPL |
| Thai | Yes | TT9 list; LibreOffice th_TH (50,447); Keyman srla.th.ct5k | MIT in part; LGPL; MIT repo |
| Burmese | No | Layouts only: Gaia `my.js` and Myanmar IME, Indic Keyboard Burmese layout. No word list found | Apache-2.0 |
| Khmer | No | [Keyman lexical models](https://github.com/keymanapp/lexical-models) sil.km.cnd and sil.km.ggc (2026-12-14) | MIT repo |

- Gaia contains JavaScript IMEs and layouts for Bangla (Avro phonetic and Probhat), Hindi, Tamil, Telugu, Thai, Vietnamese (Telex) and Burmese, under Apache-2.0; they are touch layouts but the transliteration code is plain JS — [Gaia keyboard](https://github.com/mozilla-b2g/gaia/tree/master/apps/keyboard/js)
- [Indic Keyboard](https://gitlab.com/indicproject/indic-keyboard): Apache-2.0 app, last commit 2026-11-16, 23 languages, with per-language word data rebuilt from Wikipedia under a separate GPL-2.0 repo (2026-09-28)

### Inferences
- If the base is Android, ship TT9 and contribute the missing YAML maps upstream. If the IME must run in the web layer, write a small JS/WASM trie engine that reads TT9's YAML and the lists above.
- Keep word lists as separately downloadable data packs with their own licence files, so that GPL and CC-BY-SA data does not mix with the shell's licence. Get a licence check before bundling.
- For abugida scripts, offer multi-tap plus Latin transliteration (Avro style for Bangla, Hinglish for Hindi) at launch. Predictive T9 can follow.

### Gaps
- KaiOS's own keypad IME appears to rely on a closed engine (the Gecko fork has a `--enable-touchpal` switch). No open KaiOS T9 keyboard for these languages was found.
- No user-tested standard 12-key map for Bangla, Sinhala, Khmer or Burmese was found in open code.

## 6. What compatibility layer would let KaiOS packaged apps and PWAs run?

### Takeaway
The gap between KaiOS 2.5 and 3.x/4.x is well documented, so a shim is feasible: a manifest converter, a localhost app server, softkey events and a small set of `navigator.b2g` / `navigator.moz*` adapters. No maintained library does this today.

### Cited Findings
**API mapping** — [KaiOS API change table](https://developer.kaiostech.com/docs/sfp-4.0/api/api-change)

| KaiOS 2.5 | KaiOS 3.x / 4.x | Where to implement |
|---|---|---|
| `mozApps`, `mozContacts`, `mozSettings`, `mozPower` | api-daemon services over websocket | Host service, or reuse api-daemon |
| `mozAlarms`, `mozAudioChannelManager`, `mozBluetooth`, `mozCameras`, `mozFMRadio`, `mozInputMethod`, `mozMobileConnection(s)` | `navigator.b2g.*` equivalents | JS bridge to platform |
| `mozSetMessageHandler` | Service-worker system messages | Shell event bus |
| `mozTCPSocket` | Name unchanged | Host service |
| `MozActivity` (DOMRequest style) | `WebActivity` (Promise) — [kaios.dev](https://kaios.dev/2023/07/common-kaios-apis-and-interfaces/) | Shell intents |

**Manifest mapping** — [KaiOS manifest change](https://developer.kaiostech.com/docs/sfp-4.0/api/manifest-change)
- `manifest.webapp` becomes `manifest.webmanifest`; `launch_path` becomes `start_url`; the icon map becomes an array; `default_locale` becomes `lang`; `permissions`, `developer`, `subtitle`, `version` and `origin` move under `b2g_features`
- Origins change from `app://name` to `http://name.localhost` — [KaiOS 4.0 overview](https://developer.kaiostech.com/docs/sfp-4.0/introduction/overview)

**Keys**
- Apps listen for `SoftLeft`, `SoftRight`, `Call`, `EndCall`, `Backspace`, arrows, `Enter`, digits and flip events — [kaios.dev](https://kaios.dev/2023/07/common-kaios-apis-and-interfaces/)

**Reusable pieces**

| Piece | Licence | Last activity | Use |
|---|---|---|---|
| [kaiostech/api-daemon](https://github.com/kaiostech/api-daemon) | Apache-2.0 | 2023-07-05 | Service contract (SIDL) and Rust code |
| [Tombarr/kaios-types](https://github.com/Tombarr/kaios-types) | Apache-2.0 | 2025-11-24 | TypeScript definitions of the 2.5 APIs; good spec for the shim |
| [Mte90/moz-polyfills](https://github.com/Mte90/moz-polyfills) | MIT (per README) | Archived Nov 2017 | Old polyfills for activities and alarms |
| [KaiUI](https://github.com/leocs2417/KaiUI) | not checked | 2021-02-22 | React components with softkeys |
| [kaios.dev resource list](https://kaios.dev/2024/01/kaios-open-source-resources/) | page CC-BY-4.0 | 2024 | About 100 open apps for test material |

### Inferences
- Tier the work. Tier 1: PWAs with softkey and D-pad focus support. Tier 2: open 2.5 packaged apps, through a manifest converter and stubs for contacts, settings, alarms and wake lock. Tier 3: certified telephony APIs, only for first-party apps.
- Closed KaiStore apps are a poor target. The big names have left, and redistributing them raises licence issues.
- Many 2.5 apps were written for Gecko 48 and should parse fine in a newer engine; `mozSystem` cross-origin requests and `app://` assumptions are the likely breakages.

### Gaps
- No usage data on which `navigator.moz*` APIs open KaiOS apps call most. A quick grep over the kaios.dev list would settle the shim's scope.

## 7. Which base should the project choose?

### Takeaway
Use a low-RAM Android base with the vendor radio stack, a thin open shell and GeckoView as the first engine, with the KaiOS-style API shim on top. Treat B2G code as a parts bin and mainline Linux + WPE as a second, experimental target.

### Cited Findings

| Option | Calls and VoLTE | Engine security | Fits 512 MB? | Portability | Verdict |
|---|---|---|---|---|---|
| A. Low-RAM AOSP + shell + GeckoView | Vendor blobs | Current Gecko, 32-bit ARM kept ([Mozilla](https://blog.mozilla.org/futurereleases/2025/09/15/raising-the-minimum-android-version-for-firefox/)) | Android 8.1 Go floor is 512 MB ([Wikipedia](https://en.wikipedia.org/wiki/Android_Go)); must be measured with the engine | Any chip with an Android BSP | **Recommended** |
| B. Revive B2G (Capyloon fork) | Vendor blobs via B2G RIL | Stuck at 123, dormant since Aug 2024 ([capyloon/gecko-b2g](https://github.com/capyloon/gecko-b2g)) | Gecko 84 did ([GSMArena](https://m.gsmarena.com/nokia_2780_flip-11973.php)) | Android 10 and 13 bases | Parts only |
| C. Mainline Linux + WPE/Cog | No proven VoLTE on these chips | Current WebKit; weak on 32-bit ([Igalia](https://speakerdeck.com/mariospr/igalia-and-webkit-status-update-and-plans-2026)) | Unmeasured | Some Qualcomm only; phone ports archived ([pmaports](https://gitlab.postmarketos.org/postmarketOS/pmaports)) | Experimental |
| D. Native shell + QuickJS mini-apps | Depends on base | Small attack surface | Yes, also the 256 MB route | High | Fallback for 256 MB |

### Inferences
- Because the shell is web code behind an engine and platform interface, the same UI can run on a desktop simulator, option A and option C. That is the "easily portable" requirement.
- First two spikes for Codex: (1) GeckoView in a full-screen shell on an Android 8.1 to 11 low-RAM image limited to 512 MB, measuring PSS with three sample web apps; (2) the same shell on WPE/Cog for comparison. Set a go/no-go figure before starting.
- Risks to record: old Android bases stop getting platform patches; vendor BSP source is usually under NDA; locked bootloaders limit retrofit installs; 32-bit ARM support may shrink further in every engine.

### Gaps
- Nothing here was compiled or run on hardware. The recommendation rests on published code, shipped products and licences.
