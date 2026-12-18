# Day 13: The first call

| | |
|---|---|
| Milestone | M4 Calls |
| Live at the end | The first call, the first text, and the answer on USSD menus |
| Needs from the owner | **The board, a local SIM and a second phone** |
| Cards | T042, T043 |

T043 is one of the four questions that can change the plan. Whatever the answer is, publish it.

## Order

1. **T042.** Calls and texts. The guard decides before the ringer starts.
2. **T043.** A three-step USSD menu that moves no money, 20 times.
3. Move `status.json` to "First call" only after a real one.

## Light checks

- **board:** ten calls each way and 20 texts each way. The full counts come before 1.0
- The PIN test on the board's own log
- Emergency numbers: read the code path. **Never call a live emergency number**

## Not today

- Every operator. Start with the one whose SIM is here

## If time runs short, drop in this order

1. Long Bangla texts. Do them first thing on Day 14

## End of the day

Follow "Ending a day" in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
