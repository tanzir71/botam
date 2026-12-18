# Day 10: Routines and the full phone budget

| | |
|---|---|
| Milestone | M2 Smart features |
| Live at the end | Modes, routines and next steps for real, and a table of memory and code size |
| Needs from the owner | Nothing |
| Cards | T028, T029, T034 |

Keep the Day 7 Nokia build working with the new logic. Device tests remain owner-only.

## Order

1. **T028.** Modes, routines, next steps. `routines.json` first. Push.
2. **T029.** The phone build in an ARM emulator, a table by module, and cuts if it is over. Put the figures on Hardware and Port it. Push.
3. Read the maker guide against what was built, and correct it.
4. **T034.** Only if the owner wants the ESP32-S3 and time remains after the Nokia checks. Follow the card for wiring, parts and the Actions build. Only the owner tests a board.

## Light checks

- Checker, port tests, `routines.json`
- Rebuild the handheld target. Check the symbol list and both budgets. Run the board port tests if built.
- 1,000 random event orders: no mode without an end, no silenced alarm, at most ten automatic texts a day
- No stored routine can record, answer, share a place or touch money because of someone else
- Two phones that text back never write to each other for ever

## Not today

- 10,000 random orders, speed tuning

## If time runs short, drop in this order

1. The optional board. Keep the Nokia build and budget checks.
2. If over budget, follow T029's cut order. Keep every mode's end time.

## End of the day

Follow "Ending a day" in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
