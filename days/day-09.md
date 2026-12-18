# Day 9: It remembers, wakes and speaks

| | |
|---|---|
| Milestone | M2 Smart features |
| Live at the end | The ledger, alarms that survive, read aloud and SOS logic |
| Needs from the owner | Nothing |
| Cards | T024, T025, T026, T027 |

The parts people rely on. An alarm that fails once is worse than a feature that is missing.

## Order

1. **T024.** Ledger from payment texts. Push.
2. **T025.** Alarms, reminders, prayer times. Push.
3. **T026.** Read aloud. In the browser it may use the browser's own voice, marked as such. "Hold *" goes live. Push.
4. **T027.** SOS and alerts. Push.

## Light checks

- Checker, port tests, `ledger.json`
- Rebuild the Nokia target and repeat the memory, code and symbol checks. Keep unsupported services disabled.
- The next alarm is set after a restart, a clock change and with storage full
- Read aloud never speaks a PIN field
- Prayer times for Dhaka on two dates against a named table

## Not today

- Karachi and Jakarta tables, recorded Bangla clips

## If time runs short, drop in this order

1. Totals in the ledger
2. Hijri date settings
3. Prayer times. Keep alarms and reminders

## End of the day

Follow "Ending a day" in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
