# Money

## What it does

Turns a USSD menu such as `*247#` into a short form: who, how much, check, PIN. It needs no internet and no deal with the provider. Botam never moves money itself. It answers the provider's menu the way a person would.

In a study in Bangalore, none of 20 low-literacy testers finished a banking task with plain USSD text, and all 20 finished with pictures and voice. That is the reason for this feature.

## Recipe

Format: [schema.json](../data/money/schema.json). Example: [bkash.json](../data/money/bd/bkash.json). Behaviour: `UssdRun` in `tools/reference/botam_ref.py`.

| Step | Meaning |
|---|---|
| `when` | Patterns the network text must match for this step |
| `pick` | Answer with the number printed beside this label. **Never store the number**, because operators reorder menus |
| `slot` | Answer with what the person entered |
| `echo` | These values must appear in the network's text before going on |
| `secret` | Ask the person. Only for PINs |
| `optional` | The step may be missing. If the next step also fits, the next step wins |
| `finish` | The end of a good run |

## Rules that protect money

1. **Any surprise stops the run.** The phone shows the network's own words, and the person answers by hand or stops.
2. Before the PIN, the network's text must repeat the number and the amount. If not, stop.
3. A label must match exactly one line. Two matches count as none.
4. Before the PIN is sent, a stop says "Nothing was sent". **After it is sent, never say that.** Say "Check your balance before trying again".
5. Never retry on its own. Never run two sessions at once. An incoming call does not cancel a session.
6. The PIN lives in one buffer, goes out with `BT_USSD_SECRET`, and is overwritten at once. It is never in a log, a crash report, read aloud, a screenshot test or a draft.
7. On the confirm screen the name comes from contacts and the number is always shown in full. A number not in contacts has no name.

## Evidence

Each recipe states what was checked.

| State | What the person sees |
|---|---|
| Steps `unverified` | A note before the first run. Runs need a setting turned on |
| Steps `real_sim`, under 180 days old | No note |
| Older than 180 days | The note returns |

**Today only the code `*247#` is confirmed, from bKash's own page. No step is verified.** The steps in `bkash.json` are a guess at the wording. Codes for Nagad, Rocket, JazzCash, Easypaisa and eSewa are not confirmed, so there are no recipes for them.

To verify one, dial it on your own SIM, write down every screen, send the smallest amount to a number you own, then add the transcript with numbers changed to `tests/fixtures/ussd.json`.

## If a phone cannot answer menus

The board kit documents answering an open session, so this should be rare. It is not tested yet (T043). If `BT_CAP_USSD_MENU` is off, show the form and the confirm screen, then `money.dial_only`, then open the code. The number is shown large on the next screen so the person can copy it. Balance checks that need only one answer still work.

## Ledger

Built from messages by sender and pattern: [bd-bkash.json](../data/ledger/bd-bkash.json). Amounts are whole minor units, so Tk 500.00 is 50000.

- Only official sender names count. The same words from a personal number go to Guard.
- The transaction ID stops double entries.
- Each entry keeps a link to its message. Nothing is guessed: if no pattern fits, there is no entry.
- Totals come from entries on this phone, so the screen never calls them a balance. The last balance a message reported is shown with its date.
- The sample patterns are unverified. Replace them with real, anonymised messages.
