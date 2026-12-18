# Safety, law and licences

This is an engineer's summary, not legal advice. Check it with someone qualified before selling a phone.

## Phones and networks

- **Leave modem firmware, calibration and IMEI alone.** In India, changing an IMEI can bring up to three years in prison. Bangladesh, Pakistan, Nepal and India keep registers that follow the IMEI, so replacing only the system should not affect them. No regulator was found that says so directly.
- **India's 2023 cell broadcast rules name makers of handset operating systems**, and cover feature phones: show the alert until it is read, keep it 24 hours, use sound, vibration and light. Botam follows this everywhere.
- A maker who ships Botam will probably need a new type approval or a change notice.
- Emergency numbers come from the SIM and network first, then a table per country.

- **Recording.** A legal explainer site says that secretly recording other people's calls is an offence in Bangladesh, and limited in India and Pakistan. The laws themselves were not read. Botam has no call recording. Voice notes start with a key press, with a sound and a sign on the screen.
- **Faked senders.** The GSMA lists unofficial reports of equipment that sends texts under any name in Bangladesh, India, Pakistan and Vietnam. So being in Contacts cuts nuisance, but proves nothing. This is why D21 is so strict.

## Licences

**Why a maker can use this beside closed modem software:** nothing that ships on the phone is GPL, LGPL or AGPL. Keep it that way. A maker must pass on the licence texts and `NOTICE`, mark the files they changed, and show the list in About. They need not publish their port or their changes.

| Part | Licence | Note |
|---|---|---|
| Botam code and data | Apache-2.0 | `LICENSE`. Includes a patent grant |
| Documents, screen pictures | CC-BY-4.0 | `LICENSES/CC-BY-4.0.txt` |
| Botam name | Not under the code licence | [NAME.md](../NAME.md) |
| HarfBuzz | Old MIT | Bundle |
| stb_truetype | MIT or public domain | Not safe on hostile fonts. Load only our own signed fonts |
| Anek, Noto | Open Font Licence | Keep the licence file. Do not sell the font alone |
| Bangla word list | CC BY-SA 4.0 | Separate pack with its credit. Not part of the program |
| Landing page photos | Unsplash licence | `design/landing/photos/`. Free to use on the site. Not ours to relicense |
| Phosphor icons | MIT | In `design/icons/LICENSE` |
| fpdoom parts | Public domain | Handheld port only. Credit it anyway |
| Quectel helios-sdk | Unclear | Apache-2.0 file, but some headers say "Proprietary and Confidential". Do not copy or publish any of it until T040 is answered |
| Chromium, on the server | BSD and others | Installed beside Lens, not bundled |
| SDL2 | zlib | Simulator only |

**Read for ideas only, copy nothing:** MuditaOS (GPL-3.0), Capyloon Nutria (AGPL-3.0), mtkclient (GPL-3.0). **Do not use at all:** leaked Mocor or MediaTek source, and the MRE kit, which has no licence for reuse.

Firmware dumps, `pinmap.bin` and `keymap.bin` come from a maker's software. Use them only with the phone they came from, and never publish them.

## Names

"T9" is a brand too. Say "smart dial" and "multi-tap". KaiOS is a trademark of its owner. Say "works with KaiOS style key events", never "KaiOS version". Provider names such as bKash appear only to label their own service, in plain text, with no logo.

## Privacy

Everything stays on the phone. The only things that leave it are calls, texts, USSD replies, pages a person opens, weather for a chosen town if turned on, and SOS texts. Crash reports are a file the person can choose to send. They hold no numbers, names or text.
