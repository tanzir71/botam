# Maker guide

For a phone maker, a design house, or one person with a board. You bring the hardware, its software kit and a C compiler. Botam brings everything a person sees.

**Nothing has run on a phone yet.** The contract, the port template and the port tests run on a computer. [RESUME.md](../RESUME.md) says how far the core is today. For a first look, [check your hardware](https://tanzir71.github.io/botam/hardware/) in four questions.

## What your phone needs

| Part | Needed | Note |
|---|---|---|
| Screen | Colour, 128 to 320 wide, 128 to 400 high | The core draws in RGB565 |
| RAM | 4 MB free for Botam | The picture buffer is inside that |
| Code space | 768 KB | Our own limit for every phone build |
| Storage | About 1 MB for fonts and data, and room for messages | 435 KB of fonts for Bangla with Latin |
| Keys | 0 to 9, `*`, `#`, up, down, centre, two softkeys, call, end | Left, right, SOS, torch, camera, volume and flip are optional |
| Modem | Calls and SMS | Guided money also needs USSD replies inside an open session |
| Compiler | C11, and C++ for HarfBuzz | No exceptions or RTTI |

An operating system is not required. One thread that can wait on a queue is enough.

## Who owns what

| Yours, and it can stay private | Shared, and open |
|---|---|
| The port, in `ports/yourname/` or in your own repository | The core in `core/` |
| Modem software, drivers, calibration, signing keys | The contract, `port.h` |
| Your product file, logo and packaging | USSD recipes, scam rules, strings, key maps |

The licence is Apache-2.0. You may change Botam and sell phones with it, and you do not have to publish your changes. You must keep the licence and `NOTICE`, mark the files you changed, and show the notices in About. This is a summary. The licence text decides.

## Port it in five steps

Copy `ports/template/` and rename it. It builds and passes the port tests from the first minute, because every feature is off.

```
cc -std=c11 -Icore/include ports/template/*.c tests/port/*.c -o porttest && ./porttest -v
```

| Step | Fill in | You can then | Proof |
|---|---|---|---|
| 1 | `display`, the clock in `sys`, key events | See and use every screen | Port tests. Every key seen once |
| 2 | `store` | Restart without losing anything | Port tests. Pull the battery while saving |
| 3 | `sms`, `tel` | Use it as a phone | Device tests 2, 3 and 4 in [10-tests.md](10-tests.md) |
| 4 | Alarms, `audio`, `ussd` | Wake up, hear it, send money | Device tests 5 to 8 |
| 5 | Torch, radio, vibration, hotspot, `net` | Use what your hardware has | Each entry in Tools |

There are 44 functions. Leave out what you do not have and keep its `BT_CAP_` bit off. Botam hides that feature. **Turn a bit on only when its block works.**

`tests/port/bt_port_check.c` can also run on the phone itself. Call `bt_port_check` once and send its lines to your debug port. It never places a call, sends a text, opens a USSD code or uses the network.

## The main loop

```c
bt_port port;
my_port_init(&port, &my_state);
bt_core *core = my_alloc(bt_core_size());
bt_core_init(core, &port, my_heap, port.device.core_heap_bytes);

for (;;) {
    uint32_t wait = bt_core_step(core);          /* draws what changed */
    bt_event ev;
    while (my_queue_get(&ev, wait)) {            /* sleeps until an event or the time */
        bt_core_post(core, &ev);
        wait = 0;
    }
}
```

Interrupts, the modem task and the keypad put events in your queue. Only this thread calls Botam. Text inside an event must stay valid until `bt_core_post` returns.

## Any screen size

You write no layout code. `width` and `height` in your port choose it. The rules are in `layout` in `tools/reference/botam_ref.py`, with expected numbers in `tests/fixtures/layout.json`.

- **Main form** from 220x220 up, **small form** below that. Text sizes do not scale.
- Bars keep their height. Tiles are a third of the width and a third of the height.
- List rows move by up to 3 px, so that part of the next row always shows.
- Home shows as many rows as fit, up to four. The clock takes the rest.

Set `ppi` to the real figure. Show the phone to a few people over 50 at arm's length. If they struggle, start with `"text_size": "large"`.

## Make it yours

One file per phone: `products/your-phone/product.json`. Copy `products/example/`.

| Field | What it does |
|---|---|
| `theme` | A dark `ink` and a bright `mark`. The other colours are worked out for day and night. A pair that would be hard to read, or that looks like the red used for SOS, is refused with the reason |
| `logo` | One-colour SVG for the start screen and About |
| `start_credit` | Shows "Built with Botam" on the start screen. Optional |
| `countries`, `languages`, `default_language` | Which recipes, rules, alerts and strings go in. English and Bangla are complete, 14 more are drafts to check |
| `text_size` | `regular` or `large` at first start |
| `features_off` | Extras to leave out, from a fixed list. Routines, auto text, the sky clock and extra colours can go |
| `pins` | Up to nine web pages, over https |
| `lens_server` | A web server you run. It is offered as a choice, and the person still picks it |
| `support` | Your phone number or page in About |

`python3 tools/check_handover.py` checks it. Figma page "For makers" shows three invented brands.

Try the [simulator](https://tanzir71.github.io/botam/try/). Save both `product.json`
and `logo.svg` in `products/preview/`. For another folder, change `id` to its name.
Use a plain one-colour SVG made of shapes, with a viewBox, under 64 KiB. Run
`python3 tools/pack.py preview` (or `py -3 tools/pack.py preview` on Windows) with
the same `jsonschema` package as the checker. For the supplied example use `example`.
Choose `build/system.btp` in the maker panel to see that model. The preview reads
the size, two colours, short model name and logo locally. Press Centre then 9 for
About. No settings survive a reload.

The preview format begins with `BTP` and version byte 1, then SHA-256 of the
payload. It carries the two screen dimensions, lengths, day and night colour pairs,
product metadata and SVG. The checksum detects damage. It does not authenticate
an update. Device loading, signing and language packs are separate work.

Modes and routines are files too: change `data/modes.json` and `data/routines.json`. The checker refuses a mode with no end, and a routine that lets someone else's call or text do more than ring, reply, read aloud or remind.

**Not settings, on purpose:** emergency calls, alerts, alarms, Guard, the Money confirm screen, PIN handling and read aloud. [NAME.md](../NAME.md) says what the Botam name promises.

## Languages and money for your market

- A language is one strings file, one key map and a font subset. See [09-languages.md](09-languages.md).
- A money service is one recipe file. It stays marked "not checked" until someone runs it on a real SIM. See [06-money.md](06-money.md).

## Before you sell it

These are yours, because they depend on the finished phone and the country:

- Radio and type approval, SAR, battery and charger safety.
- VoLTE approval with each operator.
- Emergency call tests in a lab or with the operator. **Never call a live emergency number to test.**
- Disaster alert rules. India names makers of handset operating systems. See [11-safety-and-licences.md](11-safety-and-licences.md).
- Codec and radio patents, which usually come with your chip or module contract.
- Updates: who signs them, how they arrive, and for how long.

## Tell people it works

Send a device file to `data/devices/` with each test marked pass, fail or untested. You can list a phone and keep its port private: use `"port": "maker"`. A phone is **release** only when calls, VoLTE, SMS, alarm from sleep, emergency call and idle current all pass.
