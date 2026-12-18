# Product

## Who it is for

First, an older or rural person in Bangladesh, India or Pakistan whose only phone has keys and cost about Tk 2,000. Second, someone who wants a small second phone. Text may be hard to read, data is often off, and the phone may be shared at home.

The people who put it on a phone are makers, design houses and tinkerers. They are served by [12-maker-guide.md](12-maker-guide.md), and their needs never outrank the person holding the phone.

## What it must do, in order

| Rank | Feature | Standard it must meet |
|---|---|---|
| 1 | Calls | Dial, answer and hang up on any screen. A key press shows within 100 ms |
| 2 | Alarms | Ring 100 times out of 100, from sleep, with memory full |
| 3 | **Money** | Saved people and amounts. One check before sending. The PIN is never kept. A changed menu stops the run |
| 4 | SMS | Large text, one message at a time, read aloud |
| 5 | Torch, radio, music | Torch with one held key from Home |
| 6 | **Guard** | Warns on a first call from a stranger and on likely scam texts, with the reason |
| 7 | **Smart dial** | Type digits to find a name in Latin or Bangla letters, or a number |
| 8 | SOS and alerts | Hold 5 for three seconds. Disaster alerts fill the screen and stay until read |
| 9 | **Ledger** | Built from payment messages on the phone. Each entry opens its source message |
| 10 | Web | Pinned pages and typed addresses, drawn by a server. Shows the data used |
| 11 | **Modes, routines, next steps** | Quiet with an end time, text back to missed calls, apps that hand over. Off until chosen, except "Quiet until" |
| 12 | Clock and tools | Reminders, timer, prayer times, calculator, voice notes, hotspot, copy contacts |

Ranks 3, 6, 7, 9 and 11 are what makes Botam different. The order is a judgement based mainly on one Indian survey from April 2024.

## How each part behaves

**Start.** The mark for about one second: the ring draws itself and the sun moves to the real hour. Then Home. It never makes starting slower.

**Home.** Shows the time on a sky that follows the sun, and up to four things that need attention: the mode that is on, missed calls, new messages, a warning, the next alarm. Digits start smart dial. Centre opens the menu.

**Menu.** Nine tiles match keys 1 to 9. Focus starts on 5, Money, because key 5 has the raised dot.

**Smart dial.** Each typed digit narrows the list. First words rank above later words, then number matches. Recent contacts come first inside a rank. The matched letters are marked. Digits never pick a row here, because they are being typed.

**Incoming call.** A contact shows name and photo. A first call from a stranger shows the Guard warning above the number. Silence stops the ringer and leaves the call ringing.

**Guard.** Never deletes anything and never blocks an emergency number. After an emergency call, every incoming call rings for 60 minutes. See [07-guard.md](07-guard.md).

**Messages.** The list shows sender and first line. The reader shows one message in large type. Likely scams carry a shield and a reason.

**Writing.** One press for each sound, in every language. The strip shows the best words, and left and right choose. `#` changes language. "Spell it" is for names and new words: right changes the last sound. Right softkey deletes one letter, and holding it clears the line. See [09-languages.md](09-languages.md).

**Modes, routines and next steps.** See [13-modes-and-routines.md](13-modes-and-routines.md).

**Key hints.** Wherever left, right or a held key does something useful, a line above the softkeys says so in words, such as "Right key: next message". After three visits it shrinks to the two names: Amma on the left, bKash on the right. At the last message, pressing right says "This is the last message".

**Money.** See [06-money.md](06-money.md). Left and right change the provider. If a recipe is not checked on a real SIM, the screen says so before the first run.

**Web.** See [08-web-and-lens.md](08-web-and-lens.md). Opens as text when the signal is weak. Arrows move between links. Numbers do nothing on a page unless the page asks for them.

**Alarm.** Centre stops it. Any other key snoozes for 10 minutes, so a sleepy press cannot cancel it.

**SOS.** Holding 5 shows "Keep holding for SOS" after one second. At three seconds a three second countdown starts, then it texts everyone on the list and calls them in turn. Cancel works until the first text goes. If the list is empty, it opens the list and offers the local emergency number.

**Disaster alert.** Plays a siren at full volume even on silent, fills the screen, and stays in Messages for at least 24 hours.

**Read aloud.** Hold `*` on any screen. It reads the title, the focused row and its position. In a message it reads the whole text. It never reads a PIN field.

**First run.** Language first, with every name in its own script, then text size, then date if the network has not set it. Nothing else.

**About this phone.** Last in Settings. Shows the maker's model, the Botam version, the licences and where the source code is, and the maker's help address. This screen is required.

## Shared phones

A lock on Money and Messages, separate from the phone lock. No previews on Home when that lock is on. Deleting a message also deletes its ledger entry if the person agrees.

## Empty and failed states

Say what happened, then the next step. "No calls yet. Type a number to start." Show data used when a page fails.
