# Day 8: It thinks: people, scams and money

| | |
|---|---|
| Milestone | M2 Smart features |
| Live at the end | Finding a name by digits, the real scam rules and the real money engine |
| Needs from the owner | Nothing |
| Cards | T020, T021, T022, T023 |

Today the pretend data starts to go through real logic. `tools/reference/botam_ref.py` is the specification, and its test cases are the proof.

## Order

1. **T020.** Storage, on the port's `store`, with the browser's own storage behind it. Push.
2. **T021.** Smart dial. "7 2 4" goes live.
3. **T022.** Guard, with its reasons in both languages. Push.
4. **T023.** The money engine against a pretend provider that can change its menu. Push.

## Light checks

- Checker, port tests, `dial.json`, `call_guard.json`, `sms_guard.json`, `ussd.json`
- Keep the Nokia target building. Repeat the code, memory and symbol checks. Storage on the handheld stays in RAM.
- The PIN test again, now on the real engine
- 1,000 random menu changes, none of them answered by guess
- A power cut while saving, at ten places

## Not today

- 10,000 random runs, every power-cut place, 2,000 stored messages

## If time runs short, drop in this order

1. vCard import and export
2. "Not a scam" memory across restarts

## End of the day

Follow "Ending a day" in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
