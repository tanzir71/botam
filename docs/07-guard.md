# Guard

Behaviour: `call_decision` and `sms_flag` in `tools/reference/botam_ref.py`. Rules: [bd.json](../data/guard/bd.json).

## Calls

| Caller | Default |
|---|---|
| Emergency service, or any call within 60 minutes of an emergency call | Ring |
| Blocked number | Silent, listed in Calls |
| In contacts | Ring |
| Number seen before | Ring |
| First call from a number | Ring with a warning |
| Hidden number | Ring with a warning. Can be set to silent |

"Only contacts can call" is off by default and says plainly what it does when turned on. The first two rows cannot be changed.

On a button phone the core decides before the ringer starts. If a port lacks `BT_CAP_CALL_SCREEN`, the ringer may sound for a moment before a blocked call goes silent. Say so in settings.

## Messages

Rules are plain facts joined together: the sender is a personal number, the text names a bank, the text asks for a PIN. The first rule that fits gives the reason shown on screen.

- **Always show the reason.** "Likely a scam" alone teaches nothing.
- Never delete, hide or move a message.
- Say "likely". Rules are wrong sometimes.
- "Not a scam" in Options remembers the sender and turns the flag off for it.
- For a message that claims money arrived, offer "Check balance" as the main action. A real deposit changes the balance.

The first rule set is a draft written without real data. Before release, test it on at least 200 ordinary and 50 scam messages from volunteers. Targets: under 1 in 100 ordinary messages flagged, and at least 7 in 10 scams caught.

## Evidence

In a 2022 survey of 7,279 mobile money users in Bangladesh, 9.3% said they had been defrauded. No trial of on-phone scam flags on keypad phones was found, so treat this feature as a hypothesis.
