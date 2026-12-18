# Modes, routines and next steps

Three small systems make a button phone feel like it pays attention. Data is in [modes.json](../data/modes.json), [routines.json](../data/routines.json) and [next_steps.json](../data/next_steps.json). The rules are runnable in `tools/reference/routines.py`, with cases in `tests/fixtures/routines.json`.

| | What it is | Example |
|---|---|---|
| **Mode** | How the phone rings and looks for a while. It always knows when it ends | Prayer, until 1:50 |
| **Routine** | One sentence: when this happens, do that | When I stop my alarm, read out the day |
| **Next step** | The phone offers the one thing people usually do next, and never does it by itself | After a call from a new number: "Say the name" |

## Modes

Ring, Prayer, Sleep, Work, On the road, Silent, Outdoor. A maker or a person can change any value and add up to four more.

1. **Every mode has an end.** "I turn it off" is the last choice, not the first. Such a mode shows on Home until it ends.
2. **One mode is on at a time.** If two overlap, the quieter one is on and the other waits underneath. Sleep at 22:30 during prayer starts when prayer ends.
3. **The person wins.** A routine never replaces a mode someone chose by hand, and never makes a quiet phone louder.
4. **Going back to Ring shows who called.** That list is the point of the mode. It does not light up the screen in the middle of Sleep.
5. **These always sound:** alarms, disaster alerts, SOS, and every call for 60 minutes after an emergency call.
6. A second full ring from the same number within five minutes gets through, except in Prayer. A first call under 10 seconds does not count, because it may be a missed-call signal. A person can switch this off.

Holding `#` on Home opens "Quiet until". Holding it again in a quiet mode goes back to Ring.

## Text back to missed calls

Off until the person turns it on. A mode can carry its own text, and the routine "Text back" covers the rest of the day.

| Limit | Value | Why |
|---|---|---|
| Who | Saved contacts. Never a short code | Fraudsters ring once and want a reply |
| How long it rang | 10 seconds or more | A short missed call is a message already |
| How often | One text per person in two hours, ten texts a day in all | Each one costs an SMS |
| What it says | Fixed text. `{end}` becomes the time the mode ends. With no end time, that sentence is left out | The caller knows when to expect a call |
| Never | Answers a text, or rings back by itself | Two phones could reply to each other for ever |

The screen says "One SMS each time" before it is turned on. Every text shows in Messages and in the list when the mode ends. The report suggests a text that gives no reason. The Prayer and Work texts do give one, to saved contacts only, and the person can change them.

## Routines

Eleven ready-made ones, all off at first: quiet for prayer, text back, power cut, good morning, find my phone, sleep, low battery, power is back, radio at a time, reminder in my voice, the day's total.

- **One trigger, one to three actions.** No "and", "or" or "not". Days and hours are filters.
- **Triggers:** a time, sunrise or sunset, prayer, stopping the alarm, a missed call, a text with a chosen word from a chosen person, charging stops, charging starts, battery low, holding a key.
- **Anything that lasts needs an end.** It cannot be saved without one.
- A routine never starts another routine, and runs at most once a minute.
- "What ran today" shows each run and why. "Pause all" stops everything at once.
- After someone does the same thing by hand three times, the phone may ask once: "Repeat this?" Never, Yes, Not now. Never is final.

### What someone else can cause

A caller's number and a text's sender can be faked. So a call or a text can only: ring, send the capped reply, read aloud, or show a reminder.

**It can never** record, open the microphone, answer, send a place, switch on the torch, change a mode or setting, touch money, or delete. `routine_problem` refuses these, and no setting turns that off. Recording always starts with a key press.

"Find my phone" is the one that acts on a text. It needs a favourite and the exact word, and all it does is ring.

### Charging stopped is not a power cut

The phone sees only that 5 volts went away. An unplugged cable looks the same. The screen says "Charging stopped", never "Power cut".

## Apps that hand over

| After | Offered |
|---|---|
| A call from an unsaved number, 20 seconds or more | Say the name, type it, block |
| A missed call | Call, text, remind me later |
| A quiet mode ends | The call list, with who got a text |
| A text with a time in it | "Remind me at 4:30" |
| A text with a phone number, a code or a payment | Call or save, show it large, open the ledger |
| A sum on the calculator | Send that amount, add it to the ledger |
| A voice note | Play it at a time, so a reminder speaks in your own voice |
| Charging stops after dark | Torch |

Never more than three. It goes away by itself after 8 seconds. Nobody who ignores it loses anything.

**A missed call can have a meaning per person**, such as "Father: I have arrived". Screen `missed-call-means`. The phone then shows the meaning instead of "Missed call".

## Colours that follow the day

- **Sky clock.** The band behind the time takes one of five sky colours, worked out from sunrise and sunset for the chosen district. No network is needed. A line shows how far the day has gone. `sun`, `sky` and `sky_colours` in the reference, cases in `sky.json`.
- White on every sky colour reads at 7 to 1 or more, for all six colour pairs in [themes.json](../data/themes.json) and for any pair a maker picks.
- **Night colours** can be off, on from sunset, or between two times. Off is the default: dark text on white read faster in the one study found, and a dark picture does not save power on these screens. The backlight does, so it dims after sunset.
- Colour never carries meaning alone, and text contrast never changes with the hour.

## What is known, and what is a guess

Full report: [research-report-modes.md](research-report-modes.md). Notes: [research-notes/](research-notes/).

| Idea | Evidence |
|---|---|
| Silent with an end time, then back to the earlier sound | Shipped on the Nokia 6310i |
| Help with saving a contact | In a Dhaka trial, 22 of 63 help requests were about this. Ten people, smartphones, 2018 |
| Auto text to callers | Shipped on one Samsung keypad phone. No sign of demand found in South Asia |
| Everything else here | **Not tested with the people it is for.** No study of automatic features on a button phone was found |

So T019 and T033 test it with people before it is called finished. If someone cannot say why the phone went quiet, the feature is wrong, not the person.

## Later, not now

- **Headset plugged in** as a trigger. The port has no event for it. It would be a new value at the end of an enum.
- **No key pressed all day:** text a chosen person. Useful for someone living alone, and easy to get wrong.
- **Modes by place**, from the phone mast. Nokia tried it and called it experimental.
- **Power on and off by schedule.** Platform work, and it needs a warning about aircraft.
