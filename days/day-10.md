# Day 10: In the hand

| | |
|---|---|
| Milestone | M3 In the hand |
| Live at the end | A file to flash for a hobby board, and the Nokia port, both marked "not tried" until someone has |
| Needs from the owner | A hobby board or a Nokia from the buying note, if he wants to try them. The code can be written without either |
| Cards | T030, T031, T034 |

People who build hardware are most likely to care about this day, because they can hold the result. Writing it needs no hardware. Saying that it works does.

## Order

1. **T034.** The hobby board, if the owner kept D33. Wiring, parts, one command to flash, built in Actions. Push.
2. **T030.** The buying note for the Nokia.
3. **T031.** The Nokia port, with a test that proves no flash writing code is linked in. Push.
4. If a board or phone is here, the owner runs the steps marked **phone** or **board**, and films them.

## Light checks

- Checker, port tests on both ports
- No `*.bin` in the commit, checked by `tools/check_public.py`
- The symbol list of the Nokia build has no flash writing

## Not today

- A second board, sound, sleep

## If time runs short, drop in this order

1. Storage on the hobby board
2. The Nokia port. Keep the buying note

## End of the day

Follow "Ending a day" in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
