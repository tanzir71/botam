# Botam for Nokia and HMD button phones

**Untested on hardware.** Each ARM program runs from RAM. It has
no phone service, including emergency calling, no audio, sleep or persistent
storage. Use a spare phone without a SIM. Keep a working phone available.

## Choose the exact type

The archive contains separate RAM images. Match the TA number on the label
under the battery, including the digits. Never substitute a similar model.
These are temporary second-stage programs, not firmware updates. Do not
flash them. No loader or private maps are bundled.

| Phone | Image | Screen | Panel |
|---|---|---|---|
| Nokia 110 4G | `nokia-110-4g-ta1543.bin` | 128×160 | ST7735P3 |
| Nokia 106 4G | `nokia-106-4g-ta1553.bin` | 128×160 | ST7735P3 |
| Nokia 3210 4G | `nokia-3210-4g-ta1618.bin` | 240×320 | ST7789P3 |
| Nokia 215 4G | `nokia-215-4g-ta1278.bin` | 240×320 | GC9305 |
| HMD 2660 Flip | `hmd-2660-flip-ta1711.bin` | 240×320 | GC9307, main display only |

Each image selects the SPI mode, backlight channels and LCD ID for one
model. The flip also requires a GPIO table in its own pin map. The 215 uses
the GC9305 configuration shared with the 225 in the upstream driver. See
`manifest.json` for file sizes, SHA-256 hashes and memory limits.
Keep the archive local. The following owner procedure is specific to TA-1543.

## Before buying or connecting

Ask the seller to confirm **TA-1543**, a removable battery, a working USB data
port and a return option. Check the type on the box and on the label under
the battery with the phone off and unplugged. Keep the IMEI and serial private.
The [upstream list and model notes][models] also mention the 106 TA-1553,
3210 TA-1618, 215 TA-1278 and HMD 2660 Flip TA-1711. Those need their own
checks. A matching shop name or screen size is insufficient.

## Owner only: first test and recovery

1. Back up the phone, charge it, power off, unplug and remove the SIM and
   memory card. Confirm normal startup before testing. Use a USB data cable.
2. Use only your own legally obtained, matching kernel image. With the
   [upstream UMS9117 instructions][usb], run `fphelper_t117 kernel.bin extract`
   locally in a private folder outside the checkout. Put only `pinmap.bin`
   and `keymap.bin` in an empty private work directory for `libc_server`.
   Never share these, a dump, or the loader. Stop if you lack the right
   files or if access would require bypassing a lock.
3. Try the upstream `fptest` first, built with `T117=1`. Use only the USB
   RAM load described in [the upstream guide][usb]. The listed connection
   key is `*` while connecting the powered-off TA-1543. The temporary first
   stage is `t117_fdl1.bin` at `0x6200`, followed by `fptest.bin` at
   `0x80100000`. In the private directory, use
   `libc_server -- --bl_extra rgb=0xe fptest display keypad`. Check the
   pattern and keys. Never select write, erase, unlock or update options.
   If refused, blank, or different from these instructions, stop.
4. **Recovery after each test:** disconnect USB, remove and reinsert the
   battery, then power on without holding a key. Verify normal startup and
   keypad operation. If either fails, stop and seek manufacturer support.
5. Only after the first test and recovery pass, repeat the RAM load using
   `build/handheld/botam.bin` as the second stage. Run `libc_server -- botam`
   from the private directory. Leave it connected. Expect an upright Home,
   Centre → Menu, arrows to move, right softkey → Home. Repeat recovery.

Record the TA number, display, brightness, each key, missed or double presses,
latency and recovery separately. Do not enter private data. Physical End/power,
the upstream debounce setting of 16 (register value), 100 presses per key and
the 100 ms target still need verification. No USB call or message scenarios.

## Build and limits

In the checkout follow [the build guide](https://github.com/tanzir71/botam/blob/main/docs/build.md#nokia-arm-build).
The pinned
[public-domain driver][license] supplies startup, USB, keypad and LCD support.
The adapter expects UMS9117, RGB565 and the selected [panel settings][panel].
A mismatched panel, missing Centre or missing right softkey stops
startup. All service capability bits are clear. The timer measures elapsed
milliseconds; wall time is unknown.

The [linker layout][layout] reserves `0x80000000`–`0x800fffff` for startup
tables and stack. The single-stage DHTB image is fixed at `0x80100000`;
execution starts after its 512-byte header. Code, data and zeroed BSS must
fit the next 3 MiB. The allocator after BSS is capped at 4 MiB total,
including driver allocations, the aligned 40,960 or 153,600-byte panel buffer, core
state and a 3,840 KiB arena containing the drawing buffer. The build checks
the code limit before fonts and other data. The host test measures only the
core arena. An on-device peak has not been measured.

[models]: https://github.com/ilyakurdyukov/fpdoom/blob/0311a6d5166a94066463ce65bad0d214daa394ed/README.md
[usb]: https://github.com/ilyakurdyukov/fpdoom/blob/0311a6d5166a94066463ce65bad0d214daa394ed/ums9117/README.md
[license]: https://github.com/ilyakurdyukov/fpdoom/blob/0311a6d5166a94066463ce65bad0d214daa394ed/LICENSE
[panel]: https://github.com/ilyakurdyukov/fpdoom/blob/0311a6d5166a94066463ce65bad0d214daa394ed/ums9117/lcd_config.h#L766-L814
[layout]: https://github.com/ilyakurdyukov/fpdoom/blob/0311a6d5166a94066463ce65bad0d214daa394ed/ums9117/ums9117_fdl2.ld
