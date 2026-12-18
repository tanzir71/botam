# RTOS-class feature phone hardware, embeddable engines and cloud browsing

Research date: 2026-12-18. Repository dates were read directly with `git clone --depth 1` and `git log -1` on that date. "Own measurement" marks numbers produced in this session; the method is given beside them and they are not published figures.

## 1. What open code already boots on these chips, and which peripherals work?

### Takeaway
Bare-metal open code runs today on SC6530, SC6531, SC6531E and UMS9117 (T117) phones, with LCD, keypad and SD card working on more than 100 tested models. No repository found gives audio or modem on those chips, and no mainline RTOS (Zephyr, NuttX, RT-Thread) contains a port for any of the chips in scope.

### Cited Findings

Repository status table:

| Project | Chips | Licence | Last commit | What works | Source |
|---|---|---|---|---|---|
| ilyakurdyukov/fpdoom | SC6530, SC6531, SC6531E, UMS9117 | Public domain (Unlicense text) | 2026-11-13, 250 commits since 2022-12-20 | LCD, keypad, FAT32 SD, USB, NOR flash, backlight. Runs from USB RAM load or SD boot | [repo](https://github.com/ilyakurdyukov/fpdoom) |
| ilyakurdyukov/spreadtrum_flash (spd_dump) | SC6530, SC6531DA, SC6531E, UMS9117, T107, T127 (dumping), smartphones | Public domain | 2026-10-07 | Firmware dump, custom first-stage loaders, pinmap and keymap extraction | [repo](https://github.com/ilyakurdyukov/spreadtrum_flash) |
| TomKing062/spreadtrum_flash (fork) | Wider Unisoc range | No licence file | 2026-11-28 | Flash read and write | [repo](https://github.com/TomKing062/spreadtrum_flash) |
| ilyakurdyukov/mediatek_flash | MT6260, MT6261 | Public domain | 2026-08-03 | Flash dump, payload run through boot ROM | [repo](https://github.com/ilyakurdyukov/mediatek_flash) |
| xobs/fernly | MT6260 | BSD style (Sean Cross) | 2016-01-25 (dormant) | Register-level shell, USB loader, SPI flash | [repo](https://github.com/xobs/fernly) |
| osmocom/osmocom-bb | TI Calypso mainly; mt62xx board folder exists | GPL v2 or later in file headers | 2026-12-11 | GSM layer 1 on Calypso; MT62xx is a stub (see section 2) | [repo](https://github.com/osmocom/osmocom-bb) |
| PMAOS-Official/pmaos | T107, T117, T127, ASR3602, ASR3603, ASR3605 | No licence file | 2026-11-30 | Documentation only, no source code | [repo](https://github.com/PMAOS-Official/pmaos) |

- The fpdoom tested list has more than 100 models. Models that matter for South and South East Asia include Nokia 105 (TA-1174, TA-1203, TA-1575), Nokia 110, Nokia 110 4G, 106 4G, 215 4G and 3210 4G, HMD 130 Music, 150 Music and 2660 Flip, itel it5626, it5615, it2160, it2161R and it2163A, Samsung B310E and E1200R, and Micromax X705 — [fpdoom README](https://github.com/ilyakurdyukov/fpdoom)
- The UMS9117 port cannot read NAND flash yet, and it needs the pinmap and keymap extracted from each phone's own firmware — [fpdoom ums9117 README](https://github.com/ilyakurdyukov/fpdoom/blob/main/ums9117/README.md)
- SD boot on UMS9117 is blocked on phones with Secure Boot, because the loader must be signed — [fpdoom sdboot_t117 README](https://github.com/ilyakurdyukov/fpdoom/blob/main/sdboot_t117/README.md)
- SD boot on SC6530/SC6531 is a small patch placed in free space of the vendor firmware; holding a key at power-on starts the SD program, otherwise the stock phone boots — [fpdoom sdboot README](https://github.com/ilyakurdyukov/fpdoom/blob/main/sdboot/README.md)
- The common NOR flash size on SC6531 phones is 4 MB, with 8 and 16 MB on higher models — [fpdoom sdboot README](https://github.com/ilyakurdyukov/fpdoom/blob/main/sdboot/README.md)
- SC6531 runs at 312 MHz and SC6530/SC6531E at 208 MHz — [fpdoom snes9x README](https://github.com/ilyakurdyukov/fpdoom/blob/main/snes9x/README.md)
- The fpdoom source tree holds LCD, SDIO, SPI flash, USB and keypad files. A file-name search found no audio, SIM or modem driver — [fpdoom tree](https://github.com/ilyakurdyukov/fpdoom)
- The Fernvale team ported NuttX to MT6260 with a minimal peripheral set, and described Fernly as a compact command shell and not an operating system — [bunnie's blog](https://www.bunniestudios.com/blog/?p=4297)
- A search of the current Zephyr, NuttX and RT-Thread trees for SC6531, UMS9117, Unisoc, Spreadtrum, MT6260, MT6261, ASR16xx, ASR36xx, UIS8910 and EC718 returned no match. RT-Thread has only a board port for the Luat Air105 — [Zephyr](https://github.com/zephyrproject-rtos/zephyr), [NuttX](https://github.com/apache/nuttx), [RT-Thread](https://github.com/RT-Thread/rt-thread)

Chip facts:
- T107: Arm A7 at 1 GHz, LTE Cat 1 plus WCDMA and GSM, VoLTE, dual SIM, Bluetooth, FM, QVGA, 2 MP camera, Mocor RTOS. The page gives 64 MB LPDDR2 in one place and 384 Mb (48 MB) in another — [Unisoc T107](https://www.unisoc.com/en/product/FeaturePhoneUS/T107)
- Unisoc's feature phone menu lists T107, T127, UIS8910FF-L and UIS8910FF-S — [Unisoc T107 page](https://www.unisoc.com/en/product/FeaturePhoneUS/T107)
- HMD 101 4G and 102 4G use the Unisoc 8910 FF-S with 16 MB storage and the S30+ RTOS, at Rs 1,899 and Rs 2,199 — [FoneArena](https://www.fonearena.com/blog/464165/hmd-vibe-5g-hmd-101-hmd-102-price-india-specifications.html)
- ASR3603: Cortex-R5 at 832 MHz, embedded PSRAM and flash, dual VoLTE, LTE Cat 1 plus WCDMA and GSM — [chip document copy on a forum, weak source](https://bbs.ntpcb.com/read-htm-tid-182835.html)

MRE (MediaTek) and apps inside vendor firmware:

| Project | Licence | Last commit | Note | Source |
|---|---|---|---|---|
| raspiduino/mre-sdk | No licence file; archive of MediaTek's SDK | 2023-03-20 | Redistribution right unclear | [repo](https://github.com/raspiduino/mre-sdk) |
| XimikBoda/MREmu | GPL v2 | 2026-12-17 | Desktop and web emulator for VXP | [repo](https://github.com/XimikBoda/MREmu) |
| XimikBoda/TinyMRESDK | MIT | 2026-06-18 | Packing tools only, clean alternative | [repo](https://github.com/XimikBoda/TinyMRESDK) |
| gtrxAC/peanut.vxp | MIT | 2026-02-15 | Real native app; works on Nokia 215, 230, 3310 2G and others | [repo](https://github.com/gtrxAC/peanut.vxp) |

- On Series 30+ phones a VXP file must be signed to the IMSI of the user's SIM card before it runs — [peanut.vxp README](https://github.com/gtrxAC/peanut.vxp)
- VXP is tied to MediaTek MAUI phones. Series 30+ models moved to Mocor on Unisoc from 2019 — [Series 30+ article](https://worddisk.com/wiki/Series_30+)
- A 2025 write-up shows a loader patched into vendor firmware on an Explay B240 (SC6500L, 208 MHz ARM9, 4 MB PSRAM, 4 MB NOR). It loads programs from microSD inside the running vendor RTOS and forwards window events to them. The author used a Spreadtrum source archive for reference — [Habr 910498](https://habr.com/ru/articles/910498)

### Inferences
- fpdoom is the best open hardware abstraction layer for these chips: public domain, active, and broad. It supports an offline device (clock, notes, media viewer, games, reader), not a phone.
- MRE is a shrinking target. New Asian 4G models are Unisoc or ASR, so MRE suits a legacy demo only.
- Any work based on a leaked Mocor or Spreadtrum source archive would taint an open project. Register facts should come from own reverse engineering, as Fernvale did.

### Gaps
- No open code found for SC6533G, T127 or ASR1603/1606/3601 beyond firmware dumping notes for T127.
- No authoritative source found on public Mocor SDK leaks. Treat any such archive as unlicensed vendor property.
- The exact current home of the Fernvale NuttX port was not found.

## 2. Can open firmware give calls, SMS and data? What are the integration routes?

### Takeaway
No source shows calls, SMS or data from open firmware on any chip in scope. The vendor baseband must stay. The realistic legal routes are a certified module whose vendor SDK lets you write the application, or a separate application processor driving a module, or an ODM licence.

### Cited Findings
- The Fernvale authors wrote that a blob-free GSM call implementation may never be possible, because calls run on an undocumented DSP. They moved GSM to a separate module — [bunnie's blog](https://www.bunniestudios.com/blog/?p=4297)
- A 2016 OsmocomBB thread describes MT626x work as planned: basic registers and an initial radio power-on routine were written but untested — [baseband-devel, October 2016](https://lists.osmocom.org/pipermail/baseband-devel/2016-October/005093.html)
- The OsmocomBB tree still has only small `mediatek` and `mt62xx` board folders and no Unisoc or ASR board — [osmocom-bb](https://github.com/osmocom/osmocom-bb)
- The Fernvale legal approach was to extract facts (register offsets) and express them in new headers and a new script language. The authors state this is their belief and not legal advice — [bunnie's blog](https://www.bunniestudios.com/blog/?p=4297)

Route A, application inside a vendor module RTOS (strongest match to real phones):
- The Unisoc 8910DM used for modules has dual Cortex-A5 at 500 MHz, 64 Mb NOR, 128 Mb PSRAM, LTE Cat 1 bis plus GSM, VoLTE, SPI QVGA display and 0.3 MP camera — [Unisoc 8910DM](https://www.unisoc.com/en/product/WA-IoT/8910DM)
- Quectel publishes helios-sdk: last commit 2026-09-30, Apache 2.0 licence file, C headers for LCD, keypad, SMS and voice call, and a prebuilt `kernel.pac` for EC600U-CN and EG915U-EC. The build sets SOC 8910 — [helios-sdk](https://github.com/QuecPython/helios-sdk)
- Memory limits in that SDK: 16 MB RAM and 8 MB flash in total. EC600U-CN gives the application 6.5 MB RAM and a 768 KB application image. EG915U-EC gives 4 MB RAM and an 832 KB image — [helios-sdk hal_config.h](https://github.com/QuecPython/helios-sdk)
- The SDK platform list names 66 Unisoc 8910 board builds, including VOLTE builds for EC200U-EU, EC200U-AU, EC600U-EU and EC600U-CN, and 63 ASR1606 builds, including EC600M, EC800M and EG810M with VoLTE — [helios-sdk platform.json](https://github.com/QuecPython/helios-sdk)
- Licence conflict to clear: `helios_keypad.h` carries both an Apache header and a Quectel "Proprietary and Confidential" banner, and the linker script carries an RDA notice that grants no licence — [helios-sdk](https://github.com/QuecPython/helios-sdk)

Route B, separate processor plus module over AT commands:
- MuditaOS is a complete open feature phone OS on FreeRTOS: calls, call log, messages, phonebook, calendar, alarm, calculator, notes, music, settings, VoLTE and tethering. Licence GPL v3. Last commit 2025-09-25, and that commit concerned the Harmony alarm clock, not the phone — [MuditaOS](https://github.com/mudita/MuditaOS), [feature list](https://github.com/mudita/MuditaOS/blob/master/products/PurePhone/ProductKeyFeatures.md)
- MuditaOS includes an AT command parser, a modem multiplexer and a Linux simulator target — [MuditaOS](https://github.com/mudita/MuditaOS)
- openvela (Xiaomi, NuttX based, Apache 2.0) publishes a telephony framework and a quick-app runtime, both last committed 2026-06-02 — [telephony](https://github.com/open-vela/frameworks_connectivity_telephony), [quickapp](https://github.com/open-vela/frameworks_runtimes_quickapp)

Route C, ODM or chip vendor licence:
- PMAOS states it runs on T107, T117, T127 and ASR3602/3603/3605, with a regular minimum of 8 MB RAM and 16 MB flash. These are company claims and the product is closed — [PMAOS](https://github.com/PMAOS-Official/pmaos)

Route D, loader inside vendor firmware: shown on one old SC6500L phone (see section 1) — [Habr 910498](https://habr.com/ru/articles/910498)

Security of the vendor baseband:
- An August 2026 report describes an unpatched Unisoc modem flaw that gives modem code access to all physical memory. Named chips are T606, T612 and T7250; feature phone chips are not mentioned either way — [The Hacker News](https://thehackernews.com/2026/08/unisoc-volte-video-call-exploit-chain.html)
- SC6531E phones running Mocor allow a lock-code bypass with physical access (CVE-2023-3630) — [ONEKEY](https://onekey.com/blog/security-advisory-unisoc-mocor-fault-injection-security-bypass)

### Inferences
- The UIS8910 family appears both in Quectel modules and, as 8910 FF-S, in the HMD 101 4G and 102 4G. An application layer proven on an EC600U or EG915U board is therefore the closest legal prototype for a real low-cost Asian 4G phone. Binary compatibility between the two variants is unproven.
- Suggested order: build on Route A first, keep a thin telephony interface so Route B works with the same UI, and use Route C to reach retail phones.
- MuditaOS code is useful for design study, but GPL v3 would bind any product that reuses it.

### Gaps
- Price, terms and minimum order of a Unisoc or ASR feature phone SDK licence were not found in public sources.
- It is unproven that a third party can replace the application on a retail HMD, itel or Jio phone while keeping the modem working.

## 3. Which LTE Cat 1 bis modules and boards suit a legal keypad phone?

### Takeaway
Quectel EG915U and EC600U have the best mix of open application SDK, matrix keypad, display, analog audio, VoLTE builds and export bands. Luat Air780EHV has the best open software, but it is a mainland China module. VoLTE must be tested per operator.

### Cited Findings

| Module | Chip | LTE bands | Keypad and display | VoLTE evidence | Source |
|---|---|---|---|---|---|
| EC200U-EU | UIS8910 (inferred: memory sizes match and the SDK lists it under Unisoc) | FDD 1/3/5/7/8/20/28, TDD 38/40/41, GSM 2/3/5/8 | 4x6 keypad, SPI LCD to 320x240, MIPI option, SD, camera | VOLTE build in SDK list | [spec](https://python.quectel.com/en/wp-content/uploads/sites/2/2024/11/Quectel_EC200U_Series_LTE_Standard_Specification_V1.4.pdf), [hardware design](https://python.quectel.com/en/wp-content/uploads/sites/2/2024/11/Quectel_EC200U_Series_QuecOpen_Hardware_Design_V1.0.pdf) |
| EC600U-EU | UIS8910 | FDD 1/3/5/7/8/20/28, TDD 38/40/41, GSM 2/3/5/8 | 5x6 keypad, LCD, camera, 2 analog in, 3 analog out | Listed as optional | [spec](https://developer.quectel.com/wp-content/uploads/2024/09/Quectel_EC600U系列_LTE_Standard_模块产品规格书_V1.5.pdf) |
| EG915U-EU | UIS8910 (read from the EG915U-EC board config) | Not verified here | LCD and keypad headers in SDK | Quectel staff say the firmware supports it | [forum](https://forums.quectel.com/t/eg915u-eu-voice-call-support-in-lte-mode/29961) |
| EC600M, EC800M, EG810M | ASR1606 | Not verified here | Keypad header covers ASR1606 | VOLTE builds in SDK list | [helios-sdk](https://github.com/QuecPython/helios-sdk) |
| Air780EHV | EC718 family | FDD 1/3/5/8, TDD 34/38/39/40/41 | LCD yes, keypad not stated | Yes, with built-in audio codec | [Luat product page](https://docs.openluat.com/air780ehv/product/) |
| A7670E | Not stated | FDD 1/3/5/7/8/20, GSM 900/1800, no TDD | No LCD or keypad listed; PCM optional | Not stated | [SIMCom](https://cn.simcom.com/product/A7670X.html) |
| A7670C | Not stated | FDD 1/3/5/8, TDD 34/38/39/40/41 | Same as above | Not stated | [SIMCom](https://cn.simcom.com/product/A7670X.html) |

- The QuecOpen framework lets the module act as the main processor and unlocks the LCD, keypad and camera interfaces — [EC200U QuecOpen hardware design](https://python.quectel.com/en/wp-content/uploads/sites/2/2024/11/Quectel_EC200U_Series_QuecOpen_Hardware_Design_V1.0.pdf)
- Quectel documents voice calls for EC200U-EU/AU, EC600U-EU/EC/LA and EG915U-EU/LA, and says calls on most series need customised firmware — [QuecPython voice guide](https://developer.quectel.com/doc/quecpython/Application_guide/en/network-comm/phone.html)
- India warning signs: a Quectel engineer says EG800AK firmware has no VoLTE and advises EG915U for Airtel — [forum](https://forums.quectel.com/t/eg800ak-cn-firmware-no-volte-ims-support-incoming-calls-show-busy-on-airtel-india/61603). An EC200U user could not send SMS on Jio until LTE-only mode was forced (May 2026) — [forum](https://forums.quectel.com/t/ec200u-unable-to-send-sms-with-jio-sim-works-with-other-operators/57361). VoLTE firmware for EC200U-CN on Jio was offered as a beta file in June 2024 — [forum](https://forums.quectel.com/t/latest-volte-supported-ec200u-quecpython-firmware/34813)
- QuecPython publishes a wearable solution with LVGL and call screens (Apache 2.0, last commit 2025-05-13) and a push-to-talk solution with a keypad driver (2025-05-15) — [solution-wearable](https://github.com/QuecPython/solution-wearable), [solution-POC](https://github.com/QuecPython/solution-POC)
- LuatOS is MIT licensed, last commit 2026-12-12, and supports Air780Exx, Air8000 and Air8101 — [LuatOS](https://github.com/openLuat/LuatOS)
- LuatOS contains a VoLTE call library (`cc`: dial, accept, hang up, record), SMS, an LVGL 9 based UI layer called AirUI, and tested call demos for Air780EHV — [LuatOS components](https://github.com/openLuat/LuatOS/tree/master/components)
- Air780EHV has 8 MB RAM (about 4 MB for Lua, 3 MB for the system) and 8 MB flash. Firmware variants give 384 KB to 1 MB of script space, and not all include AirUI — [Luat firmware list](https://docs.openluat.com/air780ehv/luatos/firmware/version/)
- Air780EHV supports LuatOS development only, with no AT commands, and is described as a domestic module. Overseas models are Air780EHN and EHU — [Luat product page](https://docs.openluat.com/air780ehv/product/)
- DFRobot sells the older Air780E (same LTE bands as EHV) for China, India and South East Asia — [DFRobot wiki](https://wiki.dfrobot.com/TEL0179)
- The only module price confirmed: A7670E-LASE from USD 9.05 on LCSC — [LCSC](https://www.lcsc.com/product-detail/C5362211.html)

ESP32-S3 plus LTE projects:
- LILYGO T-Deck Pro: ESP32-S3, 8 MB PSRAM, 16 MB flash, 320x240 e-paper, QWERTY keyboard, A7682E modem, about USD 115 — [CNX Software](https://www.cnx-software.com/2025/04/03/lilygo-t-deck-pro-esp32-s3-lora-messenger-e-paper-touch-display-keyboard-and-4g-lte-or-audio-codec-option/). Repository is GPL v3, last commit 2026-08-11 — [repo](https://github.com/Xinyuan-LilyGO/T-Deck-Pro)
- MAKERphone 2.0: ESP32-S3, 4 MB PSRAM, 160x128 screen, 12-key pad, LTE Cat 1 with 2G fallback. Shipping is estimated for July to August 2027, so it is not available now — [It's FOSS](https://itsfoss.com/news/makerphone-2-annoucement/)
- A March 2026 ESP32-S3 phone with A7682E was an alpha prototype with no repository yet — [Hackaday](https://hackaday.com/2026/03/04/neither-android-nor-ios-diy-smartphone-runs-on-esp32)
- PaxOS 9 (ESP32 phone OS) is AGPL v3, last commit 2025-09-19 — [repo](https://github.com/paxo-phone/PaxOS-9)

### Inferences
- Recommended boards, in order: (1) EC600U-EU or EG915U QuecOpen board with an ST7789 240x320 panel and a key matrix; (2) an Air780EHV board for the fastest open demo with real VoLTE, used where its bands fit; (3) ESP32-S3 plus an EG915U module for the split design.
- A7670E lacks TDD bands 40 and 41, which makes it a weak choice wherever an operator depends on them.

### Gaps
- Prices for EC200U, EC600U, EG915U and Air780EHV were not confirmed.
- Operator VoLTE approval for Bangladesh, Pakistan, Sri Lanka, Nepal, Indonesia, Vietnam, Thailand, Myanmar and the Philippines was not found for any module.
- VoLTE on A7670 and A7682E is not stated in the SIMCom pages read. A commenter on Hackaday says A7682E falls back to 2G; this is unverified.
- No ESP32-P4 phone project with working LTE calls was confirmed.
- Operator band plans per country were not researched here.

## 4. Which UI, script and text engines fit the memory?

### Takeaway
LVGL 9 plus MicroQuickJS fits in roughly 300 to 400 KB of flash and well under 1 MB of RAM. Complex scripts are the costly part: LVGL has no general shaper, and a small HarfBuzz build adds about 300 KB of code.

### Cited Findings

| Engine | Flash | RAM | Licence | Last commit | Source |
|---|---|---|---|---|---|
| LVGL (latest tag 9.6.1) | 200 to 300 KB typical; 64 KB minimum, 180 KB or more advised | About 100 KB typical UI; heap above 48 KB advised; buffer of 10 lines or 1/10 screen | MIT | 2026-12-17 | [README](https://github.com/lvgl/lvgl), [requirements](https://github.com/lvgl/lvgl/blob/master/docs/src/introduction/requirements.mdx) |
| MicroQuickJS | About 100 KB ARM Thumb-2 | From 10 KB | MIT style | 2026-11-21 | [repo](https://github.com/bellard/mquickjs) |
| JerryScript | 258 KB Thumb-2 build; README also claims under 200 KB devices | Under 64 KB | Apache 2.0 | 2025-10-08 | [repo](https://github.com/jerryscript-project/jerryscript) |
| quickjs-ng | About 520 KB (own measurement) | Not measured | MIT | 2026-12-18 | [repo](https://github.com/quickjs-ng/quickjs) |
| mJS | About 50 KB | Under 1 KB | GPL v2 badge in README | 2026-11-30 | [repo](https://github.com/cesanta/mjs) |
| Duktape | Not confirmed | Not confirmed | MIT | 2026-09-05 | [repo](https://github.com/svaarala/duktape) |
| HarfBuzz, HB_TINY | About 303 KB (own measurement) | Not measured | Old MIT | 2026-12-17 | [repo](https://github.com/harfbuzz/harfbuzz) |
| HarfBuzz, HB_LEAN | About 498 KB (own measurement) | Not measured | Old MIT | 2026-12-17 | [repo](https://github.com/harfbuzz/harfbuzz) |
| kb_text_shape.h | About 474 KB (own measurement) | Not measured | zlib | 2026-12-13 | [repo](https://github.com/JimmyLefevre/kb) |

Method for own code-size measurements: clang 18.1.3, ARMv7-A Thumb-2, soft float, `-Os`, object file total before link-time removal of unused functions. Final linked size should be lower. KB here means 1,024 bytes.

- MicroQuickJS supports a strict subset close to ES5: `var` only, no direct eval, `Date.now()` only, ASCII-only case conversion. It allocates from one fixed buffer and can run precompiled bytecode from ROM — [MicroQuickJS README](https://github.com/bellard/mquickjs)
- LVGL handles bidirectional text and Arabic and Persian letter forms, for labels but not for text input, and only with fonts that carry presentation forms — [LVGL RTL docs](https://github.com/lvgl/lvgl/blob/master/docs/src/main-modules/fonts/rtl.mdx)
- LVGL's bundled library folder has FreeType and TinyTTF but no HarfBuzz — [LVGL src/libs](https://github.com/lvgl/lvgl/tree/master/src/libs)
- LVGL's font callback works on one Unicode letter plus the next letter, not on shaped glyph runs — [LVGL font engine docs](https://github.com/lvgl/lvgl/blob/master/docs/src/main-modules/fonts/new_font_engine.mdx)
- TinyTTF (stb_truetype) can stream a font from a file and caches up to 256 glyphs by default — [LVGL TinyTTF docs](https://github.com/lvgl/lvgl/blob/master/docs/src/libs/font_support/tiny_ttf.mdx)
- HarfBuzz documents size reduction through `-Os`, link-time optimisation and the HB_TINY and HB_LEAN profiles; its internal Unicode data is about 40 to 60 KB — [HarfBuzz CONFIG.md](https://github.com/harfbuzz/harfbuzz/blob/main/CONFIG.md)
- kb_text_shape.h shows working Arabic, Hindi, Khmer and Myanmar shaping with stb_truetype — [repo](https://github.com/JimmyLefevre/kb)

Font sizes, own measurement from hinted Noto Sans Regular files in [notofonts/noto-fonts](https://github.com/notofonts/noto-fonts), subset with fontTools 4.67 to the script block plus ASCII, all layout features kept, hinting removed:

| Script | Original | Subset | Glyphs |
|---|---|---|---|
| Bengali | 195 KB | 113 KB | 606 |
| Devanagari | 214 KB | 124 KB | 829 |
| Myanmar | 191 KB | 99 KB | 479 |
| Arabic | 235 KB | 64 KB | 671 |
| Khmer | 111 KB | 54 KB | 318 |
| Tamil | 73 KB | 37 KB | 214 |
| Thai | 37 KB | 17 KB | 127 |

### Inferences
- On EC600U-class hardware the default application image is 768 KB. LVGL (200 to 300 KB), MicroQuickJS (about 100 KB) and HB_TINY (about 300 KB) total about 600 to 700 KB before any application code or font. Fonts must live in the file system or external flash, or the flash layout must change.
- A cheaper text plan for 4 to 8 MB devices: ship UI strings pre-shaped at build time as glyph runs, and let the server shape web content. On-device shaping is then needed only for typed text, contacts and SMS.
- One font per market (Bangla, Hindi, Burmese and so on) keeps the font cost near 55 to 125 KB per weight.
- MicroQuickJS is the best script engine for small native widgets. quickjs-ng fits only the 48 to 64 MB T107/T117/T127 class.

### Gaps
- HarfBuzz RAM use and shaping speed on Cortex-A5 or ARM9 were not measured.
- No published LVGL plus HarfBuzz integration for Bangla, Burmese or Khmer on a microcontroller was confirmed.
- Duktape and Espruino footprint numbers were not confirmed.

## 5. How does cloud browsing work, and what would an open version cost?

### Takeaway
CloudMosa runs Chromium on its servers and sends vector drawing commands to a thin client on phones with as little as 16 MB RAM. Open tools can copy the idea with image tiles now. Plan for about 5 to 20 KB per QVGA screen and 100 to 200 MB of server RAM per active page.

### Cited Findings

CloudMosa Cloud Phone:
- The firmware client draws from Puffin Vector Graphics Language and sends key input back; the server runs current Chromium — [architecture docs](https://developer.cloudfone.com/docs/guides/architecture/)
- It runs on phones with 16 MB RAM costing about USD 12. Peak rate is about 20 frames per second on good 4G, so fast games work poorly — [architecture docs](https://developer.cloudfone.com/docs/guides/architecture/)
- Screens are mostly 240x320 and 128x160 with D-pad and soft keys; the HMD Touch 4G is the touch exception — [FAQ](https://developer.cloudfone.com/faq/)
- Text entry opens a full-screen prompt and pages receive no single key events from it. Widgets cannot work offline, and alarms, FM and contacts are not available — [kaios.dev](https://kaios.dev/2024/06/a-developers-introduction-to-cloudmosas-cloud-phone/)
- Named devices include Nokia 106 4G, 110 4G, 215, 225, 235, 220 4G and 3210 4G, itel Super Guru 4G, and several Indian and Vietnamese brands — [kaios.dev](https://kaios.dev/2024/06/a-developers-introduction-to-cloudmosas-cloud-phone/). The device directory has 7 pages of 12, so up to about 84 devices — [device list](https://developer.cloudfone.com/device/)
- Markets named in the December 2025 update include India, Vietnam, the Philippines and Bangladesh (Grameenphone MyGP) — [update](https://developer.cloudfone.com/blog/cloud-phone-december-2025-updates/)
- Widgets are ordinary HTTPS web apps hosted by the developer, then reviewed by CloudMosa — [FAQ](https://developer.cloudfone.com/faq/)
- Web apps see CloudMosa data centre addresses; the user's address arrives in `X-Forwarded-For` — [networking docs](https://developer.cloudfone.com/docs/reference/networking/)

Opera Mini:
- Opera servers fetch and compress pages into a binary markup (OBML). Scripts run on the server for up to two seconds before the page is sent, and later script events need a round trip. HTTPS pages are decrypted at the proxy, so there is no end-to-end security — [Wikipedia](https://en.wikipedia.org/wiki/Opera_Mini)

Open source options:

| Project | Method | Licence | Last commit | Fit | Source |
|---|---|---|---|---|---|
| tenox7/wrp | Chrome to GIF, PNG or JPG plus click map; simple HTML; compact image types; key events | Apache 2.0 | 2026-12-10 | Best base | [repo](https://github.com/tenox7/wrp) |
| tenox7/archaic | Small native client for WRP with prefetch and automatic codec choice | Apache 2.0 | 2026-12-11 | Best client model | [repo](https://github.com/tenox7/archaic) |
| ttalvitie/browservice | CEF to PNG or JPEG, JavaScript client | MIT | 2026-09-11 | Marked unmaintained on that date, with a security warning | [repo](https://github.com/ttalvitie/browservice) |
| m1k1o/neko | Full desktop browser by WebRTC | Apache 2.0 | 2026-12-10 | Too heavy: advises 4 to 6 cores and 3 to 4 GB for 720p | [quick start](https://github.com/m1k1o/neko/blob/master/webpage/docs/quick-start.md) |
| browsh-org/browsh | Browser to text | LGPL 2.1 | 2026-12-10 | Text fallback idea | [repo](https://github.com/browsh-org/browsh) |
| kasmtech/KasmVNC | VNC style stream | GPL v2 | 2026-12-15 | Desktop focus | [repo](https://github.com/kasmtech/KasmVNC) |
| servo/servo | Embeddable engine | MPL 2.0 | 2026-12-18 | Possible later route to vector commands | [repo](https://github.com/servo/servo) |

- Chrome DevTools Protocol offers `Page.startScreencast`, which emits frames that the client must acknowledge — [cdproto docs](https://pkg.go.dev/github.com/chromedp/cdproto/page)

Server memory, published: 100 to 300 MB per headless instance plus 50 to 150 MB per open page — [WebScraping.AI](https://webscraping.ai/faq/headless-chromium/what-are-the-resource-requirements-for-running-headless-chromium-at-scale)

Own measurement (one headless Chromium, 240x320 viewport, 8 live pages, proportional memory from `/proc`, each page left open):
- Idle browser 112 MB; total with 8 pages 1,328 MB, so about 150 MB per page. The spread was wide: 17 MB (Hacker News, CNN Lite) to 598 MB (weather.com). Wikipedia, BBC Bangla and Prothom Alo took 118 to 199 MB.
- First screen size: 64-colour PNG 5.0 to 12.7 KB; WebP quality 50 4.3 to 13.3 KB; JPEG quality 50 7.2 to 15.4 KB; 24-bit PNG 14 to 40 KB.
- After scrolling down one screen: 64-colour PNG 5 to 21 KB.
- A 40-pixel scroll sent as changed 16x16 tiles without a scroll command cost 2.6 to 17 KB.
- Origin pages transferred 12 KB to 6.8 MB for the same views.
- Limits of this test: one run, small sample, the Bangla Wikipedia request returned HTTP 429, and some pages may have shown consent screens.

Privacy:
- CloudMosa's policy lists IMEI, MAC address, serial number, location, IP address, request times and URLs. Raw logs are kept 180 days. Session data is stored encrypted on servers with a device identifier as key — [privacy policy](https://www.cloudfone.com/privacy)
- CloudMosa says caches last only for the session and are never shared between users — [networking docs](https://developer.cloudfone.com/docs/reference/networking/)

### Inferences
- The server sees page content in clear text by design, including passwords typed into pages. An open version should say this in the UI, support self-hosting, block or warn on banking sites, keep no URL log by default, and not use IMEI as an identifier.
- Ten screens of reading cost about 50 to 200 KB with 64-colour PNG, against 1 to 7 MB for heavy news pages fetched directly.
- For 1,000 concurrent active pages, plan 100 to 200 GB of RAM before tab suspension. Own hosted light web apps at 15 to 50 MB each would cut this sharply, which favours a curated set of first-party web apps over open browsing.
- Protocol design to copy: key events up; scroll, copy-rectangle, fill, text-run and palette-tile commands down; full-screen text prompt on the device; focus map sent ahead so D-pad moves are drawn locally without a round trip.
- WRP plus Archaic is the shortest path to a working prototype. A vector protocol is a second phase.

### Gaps
- CloudMosa publishes no protocol specification and no data-use figures. Savings claims of 80 to 90 percent are unverified — [kaios.dev](https://kaios.dev/2024/06/a-developers-introduction-to-cloudmosas-cloud-phone/)
- Latency on 2G and weak 4G in the target countries was not measured.
- No open project was found that sends vector draw commands from Chromium to a microcontroller client.
