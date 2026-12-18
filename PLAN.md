# Plan

Button phones only, and open to any maker. The work is cut into **days of 24 hours**. Each day ends with something live that a person can open, hold or call with, pushed to `main`, and safe to leave alone for as long as needed.

**First the website.** Only a phone maker can put Botam in a shop, so the first job is to be seen by makers. [docs/15-road-to-production.md](docs/15-road-to-production.md) says why, and [docs/16-launch.md](docs/16-launch.md) how.

Where we are: [RESUME.md](RESUME.md). What was done: [PROGRESS.md](PROGRESS.md).

| Day | Milestone | Live at the end | Waits for |
|---|---|---|---|
| [1](days/day-01.md) | **W Website** | Four pages on GitHub Pages, public repository, this handover in it | |
| [2](days/day-02.md) | **M0 Walking skeleton** | Home and the menu, drawn by the real core, on an unlinked page | |
| [3](days/day-03.md) | M0 | Try it opens: any size, your colours, calls. **Can be shown to the world** | |
| [4](days/day-04.md) | **M1 Every screen** | Messages, money, Bangla by sound | |
| [5](days/day-05.md) | M1 | Alarms, SOS, quiet modes, routines | |
| [6](days/day-06.md) | M1 | Web screens, 16 languages, the site in Bangla | An hour of the owner's reading |
| [7](days/day-07.md) | **M3 First Nokia build** | Cross-compile Botam for a Nokia 110 4G TA-1543. RAM-only Home, Menu, screen and keys | Owner's exact phone and local maps for physical verification |
| [8](days/day-08.md) | **M2 Smart features** | Storage, smart dial, scam rules, the money engine | |
| [9](days/day-09.md) | M2 | Ledger, alarms that survive, read aloud, SOS | |
| [10](days/day-10.md) | M2 | Routines and full memory table. Optional hobby board after Nokia checks | Owner decision for the board |
| [11](days/day-11.md) | M3 | Eight people, and a film of a real phone | A Nokia and eight people |
| [12](days/day-12.md) | **M4 Calls** | Licence answer, first light on a board | Quectel's answer, a board |
| [13](days/day-13.md) | M4 | The first call, text and USSD menu | The board and a SIM |
| [14](days/day-14.md) | M4 | Alarms from sleep, sound, overnight current | The board, overnight |
| [15](days/day-15.md) | **M5 Lens** | Web server and protocol. Any time after Day 10 | |
| [16](days/day-16.md) | M5 | Reading a real page through your own server | |
| [17](days/day-17.md) | **M6 Open to any maker** | Version 1.0 | Someone outside who ports it |

Days 1 to 9, 15 and 16 need nothing to buy. A day is a planner's judgement of what fits, not a measurement. Each day file says what to drop when it does not fit.

The cards are in [tasks/](tasks). A day file says which cards, in which order, and how much of each.

## Good places to pause

After **Day 3** the project can be tried online. **Day 7** starts the Nokia build.
**Day 10** checks the full feature set against the phone budget. **Day 11** needs an owner-tested device.

## If a maker writes

Their hardware changes the order. Do the port questions first, then whatever their model needs. Write the change here and in `PROGRESS.md`.

## Four tests that can change the plan

1. **T031: does our build draw and read keys on a real Nokia?** If not, reader tests use the board instead.
2. **T043: can the board answer an open USSD menu?** The chip kit documents it, and nobody has tested it for this project. If it fails, Money becomes a form plus a dialled code.
3. **T033: do people understand why the phone went quiet, and can they type by sound?** If not, modes shrink to "Quiet until", and typing gets a second look.
4. **T061: can an outsider port it from the documents alone?** If not, the kit is not open in practice, whatever the licence says.

## Not in this plan

Making or selling our own phone, Android in any form, KaiOS phones, 2G-only phones with 4 MB of RAM, an app store, user accounts, a WhatsApp client, video, a mini-app script engine, and replacing modem firmware.
