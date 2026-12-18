# Contributing

You can help without writing C. The most useful things come from people with a real SIM and a real phone.

| You have | You can add | Where |
|---|---|---|
| A button phone | Its model and chip | [This form](https://github.com/tanzir71/botam/issues/new?template=phone.yml) |
| A phone or a board you can test on | A device file with test results | `data/devices/` |
| A local SIM | A checked USSD recipe | `data/money/`, rules in [docs/06-money.md](docs/06-money.md) |
| Scam texts you received | A rule with examples, all names and numbers changed | `data/guard/` |
| One of the 16 languages | A read through of the draft, then move it out of `draft/` | `data/strings/draft/` |
| Another language | Strings and a key map | `data/strings/`, `data/keymaps/` |
| A chip kit | A port | [docs/12-maker-guide.md](docs/12-maker-guide.md) |
| C | A card from a later day in [PLAN.md](PLAN.md). Say so in an issue first, because the current day changes quickly | `tasks/` |

The owner and Codex push straight to `main`. Everyone else sends a pull request, and a person reads it.

## Before you send a change

1. Run `python3 tools/check_handover.py` and `python3 tools/check_public.py`, and the tests for the part you changed.
2. Start each new source file with `SPDX-License-Identifier: Apache-2.0`.
3. Sign off each commit with `git commit -s`. That line says you wrote the change, or may pass it on, under the [Developer Certificate of Origin](https://developercertificate.org). There is no other agreement to sign.
4. Say where data came from and on what date you checked it. Do not guess a USSD menu, a key code or a test result.

## What we cannot take

- Chip maker or phone maker source that was not published for reuse, firmware dumps, or keys.
- Code copied from GPL or AGPL projects. Makers need to be able to link Botam with closed modem software.
- Anything that changes an IMEI, gets around a carrier or theft lock, or weakens an emergency call.
- Adverts, tracking, or a feature that needs an account.

## Changing the port contract

`core/include/botam/port.h` is the one file every maker depends on.

1. Open an issue that names the phone, what it cannot do today, and the smallest change that fixes it.
2. Within version 1, only additions are possible: a new group at the end of `bt_port`, or a new value at the end of an enum.
3. Anything else waits for version 2. When version 2 comes, version 1 ports keep building for at least 12 months.

## Being decent

Be kind, assume good faith, and talk about the work. The maintainers may remove comments or people that make others unwelcome.
