# Ports

## Targets

| Order | Target | Screen | What works there | Route |
|---|---|---|---|---|
| 1 | Simulator | Both | Everything, with a fake network | SDL2 and WASM |
| 2 | **Nokia 110 4G** (TA-1543), **3210 4G** (TA-1618) | 128x160, 240x320 | Screen, keys, backlight. No calls, sound or sleep | Public domain fpdoom code, loaded into memory over USB |
| 3 | **Quectel EC600U or EG915U board** (UIS8910) | Either, wired by us | Calls, SMS, USSD, speech, alarms, sleep, by the kit's headers | Quectel's C kit |
| 4 | Any maker's phone: T107, T117, T127, UIS8910, ASR3602, ASR3603 and others | 128x128 to 320x400 | Whatever the maker connects | `ports/template/` with the maker's own kit |

Skip SC6531E and MT6261D phones. They have 4 MB of RAM and no 4G.

**Support is per board, never per shop name.** The itel i2163 and i2163S look the same and use different chips.

## Handheld port: a real Nokia, no calls

The [RAM builds](../ports/handheld/README.md) target TA-1543, TA-1553,
TA-1618, TA-1278 and TA-1711. Untested on hardware. The first owner guide
is specific to TA-1543.

What it is for: judging text size, contrast, key feel and speed on the real thing, and showing it to people and makers.

- Base: [fpdoom](https://github.com/ilyakurdyukov/fpdoom), public domain, last commit 13 November 2026. Its tested list includes the Nokia 110 4G TA-1543, 106 4G TA-1553, 3210 4G TA-1618 and 215 4G TA-1278, and the HMD 2660 Flip TA-1711.
- The program loads into memory over USB and runs until the battery is pulled. **The port must not contain any code that writes to flash.**
- It needs two small files, `pinmap.bin` and `keymap.bin`, taken from the owner's own phone. They come from the maker's firmware, so **never commit them or the firmware dump.**
- Phones with Secure Boot refuse the SD card route. Expect the same over USB on some units. Buy one of the exact type numbers above and check it before buying a second.
- The adapter uses the template for unsupported services. USB scenario playback is deferred.

## Board port: calls

Read from [helios-sdk](https://github.com/QuecPython/helios-sdk), commit of 30 September 2026. **Nothing here has been run.**

| `port.h` | Kit | State |
|---|---|---|
| Screen, keys | `helios_lcd.h`, `helios_keypad.h` | Present |
| Calls, VoLTE events | `helios_voicecall.h` | Present |
| SMS | `helios_sms.h` | Present |
| USSD start, cancel, session state | `helios_ussd.h` | Present |
| USSD answer inside a session | `CFW_SsSendUSSD`, option 3, in `cfw.h` | Documented. Test first |
| Cell broadcast | `EV_CFW_CB_MSG_IND` in `cfw_event.h` | Event exists. How to switch it on is not shown |
| Speech | `Helios_TTS_` functions | Present. Languages unknown, so expect to use clips |
| Alarm, sleep | `helios_rtc.h`, `helios_lpm.h` | Present |
| FM radio | None found | Leave `BT_CAP_FM` off. Phone chips have it |

- **Licence first (T040).** The kit has an Apache-2.0 file, but `helios_ussd.h`, `helios_voicecall.h`, `helios_sms.h` and others also say "Proprietary and Confidential".
- The kit holds board files for **EC600U-CN and EG915U-EC only.** Shops outside China mostly sell the EU versions. Ask Quectel for the right files before buying.
- EG915U-EU covers LTE bands 1, 3, 5, 7, 8, 20 and 28, with no TDD bands. EC600U-EU adds 38, 40 and 41. Check them against your operators.
- The program image is limited to 768 KB on the EC600U-CN and 832 KB on the EG915U-EC. Fonts and packs go in the module's file system.
- HarfBuzz is C++. Build it without exceptions or RTTI, and check the kit's compiler accepts it in the first hour.
- A board is not a phone. Battery, charging, speaker, antenna and approval are separate work.

## Maker port

The main route to a phone people can buy. Everything a maker needs is in [12-maker-guide.md](12-maker-guide.md), `ports/template/` and `tests/port/`. Their side is 44 functions, and many can stay empty behind capability bits. They keep their modem software and signing keys, and this repository holds none of their secrets. A port can live in a private repository and use the core as a submodule.

## Adding a phone

1. Copy a file in `data/devices/`, fill it in, and validate it with the checker.
2. Map keys. Only `BT_KEY_` names are allowed.
3. Run `tests/port/`, then the device tests in [10-tests.md](10-tests.md). Record pass, fail or untested.
4. A phone is **release** only when calls, VoLTE, SMS, alarm from sleep, emergency call and idle current all pass. **works** means known gaps are listed. Anything else is **experiment**. The Nokia demo can never be more than experiment.
