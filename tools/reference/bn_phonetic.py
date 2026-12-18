# SPDX-License-Identifier: Apache-2.0
"""Phonetic Bangla on twelve keys, as runnable code. The person thinks in sounds and
uses the Latin letters printed on the keys: a m i gives আমি.

spell()    Latin letters to Bangla by rule. Works for any word, needs no word list.
choices()  What the strip offers for the current word, best first.
one_press() The same from one press per letter, with a word list.
name_digits() The digits that find a Bangla name in smart dial.
The letter rules are in data/keymaps/bn.json."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HASANTA = "\u09cd"


def load(path="data/keymaps/bn.json"):
    return json.loads((ROOT / path).read_text(encoding="utf-8"))


def split(latin, m):
    """Longest sound first: "bondhu" gives b o n dh u."""
    sounds, out, i = {**m["vowels"], **m["consonants"]}, [], 0
    while i < len(latin):
        for n in (3, 2, 1):
            if latin[i:i + n] in sounds and len(latin[i:i + n]) == n:
                out.append(latin[i:i + n]); i += n
                break
        else:
            out.append(latin[i]); i += 1      # digits and signs pass through
    return out


def build(sounds, m, pick=None, loose=()):
    """pick: {position: which letter of that sound}. loose: positions not joined to the
    consonant before them."""
    V, C, joins = m["vowels"], m["consonants"], set(m["joins"])
    pick, out, prev = pick or {}, "", None    # prev: last consonant, if it can still join or take a sign
    for i, s in enumerate(sounds):
        after = sounds[i + 1] if i + 1 < len(sounds) else ""
        if s in V:
            full, sign = V[s][pick.get(i, 0) % len(V[s])]
            if prev:
                out += sign
            elif s == "o" and out and pick.get(i, 0) == 0:
                out += m["o_after_vowel"]
            else:
                out += full
            prev = None
        elif s in C:
            letters = C[s]
            if s == "ng" and after in V and pick.get(i, 0) == 0:
                c = m["ng_before_vowel"]
            elif s == "n" and after in m["n_before"] and pick.get(i, 0) == 0:
                c = m["n_before"][after]
            else:
                c = letters[pick.get(i, 0) % len(letters)]
            if s == "y" and prev and i not in loose and pick.get(i, 0) == 0:
                out += HASANTA + "য"
                prev = "য"
                continue
            if prev and i not in loose and (prev + c in joins or (c == "র" and prev in m["takes_ra"]) or (prev == "র" and c in m["takes_reph"])):
                out += HASANTA
            out += c
            prev = None if c in m["no_sign"] else c[-1]
        else:
            out += s
            prev = None
    return out


def spell(latin, m):
    return build(split(latin.lower(), m), m)


def romans(word, m):
    """Ways people write a Bangla word in Latin letters. At most 24."""
    R, out, i, prev_c = m["romans"], [""], 0, False
    word = word.replace("\u09df", "\u09af\u09bc").replace("\u09dc", "\u09a1\u09bc").replace("\u09dd", "\u09a2\u09bc")
    while i < len(word):
        n = 3 if word[i:i + 3] in R else 2 if word[i:i + 2] in R else 1
        ch, nxt = word[i:i + n], word[i + n:i + n + 1]
        opts = list(R.get(ch, [""]))
        if ch in m["letters"]:
            if nxt == HASANTA:
                i += 0 if word[i + n:i + n + 2] in R else 1      # ya-phala and ba-phala have their own entry
            elif nxt == "" or nxt in m["signs"]:
                opts += [o + "o" for o in opts if nxt == ""]
            else:
                opts = [o + v for o in opts for v in ("o", "", "a")]
        out = [a + b for a in out for b in opts][:400]
        i += n
    seen = sorted(set(out), key=lambda r: (out.index(r)))
    return seen[:24] if len(seen) <= 24 else seen[:400]


def keys(latin, latin_map):
    back = {c: k for k, cs in latin_map["keys"].items() for c in cs}
    return "".join(back.get(c, "") for c in latin)


def choices(latin, m, words=(), limit=6):
    """words: the word list, most used first. Order: words people write this way, then
    the rule, then other letters for the last sound, then the last pair unjoined."""
    latin = latin.lower()
    sounds, out = split(latin, m), []
    for w in words:
        if latin in romans(w, m):
            out.append(w)
    rule = build(sounds, m)
    if rule in out:
        out.remove(rule); out.insert(0, rule)
    else:
        out.append(rule)
    for i in reversed(range(len(sounds))):
        opts = m["vowels"].get(sounds[i]) or m["consonants"].get(sounds[i]) or []
        if len(opts) > 1:
            out += [build(sounds, m, {i: n}) for n in range(1, len(opts))]
            break
    for i in reversed(range(1, len(sounds))):
        if sounds[i] in m["consonants"] and sounds[i - 1] in m["consonants"]:
            out.append(build(sounds, m, loose=(i,)))
            break
    return list(dict.fromkeys(out))[:limit]


def one_press(digits, m, latin_map, words):
    return [w for w in words if digits in {keys(r, latin_map) for r in romans(w, m)}]


def name_digits(name, m, latin_map):
    return sorted({keys(r, latin_map) for r in romans(name, m)})
