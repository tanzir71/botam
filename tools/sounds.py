# SPDX-License-Identifier: Apache-2.0
"""Generate spelling and reverse transliteration tables from the same key maps."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def bt_map(name):
    return json.loads((ROOT / f"data/keymaps/{name}.json").read_text(encoding="utf8"))


def bt_tokens(m):
    return sorted([*m["romans"], "্"], key=lambda s: (-len(s), s))


def bt_encode(word, tokens):
    out = bytearray()
    while word:
        for i, token in enumerate(tokens):
            if word.startswith(token):
                out.append(i)
                word = word[len(token):]
                break
        else:
            raise ValueError("Unmapped sound")
    if not 1 <= len(out) <= 24:
        raise ValueError("Bad word length")
    out[-1] |= 128
    return out


def bt_tables(out):
    m = bt_map("bn")
    latin = bt_map("latin")["keys"]
    keys = {c: k for k, chars in latin.items() for c in chars}
    lines = ["/* SPDX-License-Identifier: Apache-2.0 */", "#pragma once"]

    def quoted(s):
        return json.dumps(s, ensure_ascii=False)

    def array(items):
        return "{" + ", ".join(map(quoted, items)) + "}"

    lines.append("static const bt_sound bt_sounds[] = {")
    for s, values in (m["vowels"] | m["consonants"]).items():
        vowel = s in m["vowels"]
        full = [v[0] for v in values] if vowel else values
        signs = [v[1] for v in values] if vowel else [""]
        before = m["n_before"].get(s, "")
        lines.append(f'    {{"{s}", {len(values)}, {int(vowel)}, {array(full)}, '
                     f'{array(signs)}, "{before}"}},')
    lines.append("};")
    joins = set(m["joins"]) | {c+"র" for c in m["takes_ra"]} | {"র"+c for c in m["takes_reph"]}
    lines.append("static const char *const bt_joins[] = " + array(sorted(joins)) + ";")
    for key in ("ng_before_vowel", "o_after_vowel", "no_sign"):
        lines.append(f'#define BT_{key.upper()} {quoted("".join(m[key]))}')
    lines.append("static const bt_token bt_tokens[] = {")
    for token in bt_tokens(m):
        forms = m["romans"].get(token, [""])
        digits = ["".join(keys[c] for c in form) for form in forms]
        kind = 1 if token in m["letters"] else 2 if token in m["signs"] else 0
        lines.append(f'    {{"{token}",{kind},{len(forms)},{array(forms)},{array(digits)}}},')
    lines.append("};")
    (out / "sounds.h").write_text("\n".join(lines)+"\n", encoding="utf8")
