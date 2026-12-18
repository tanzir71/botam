# SPDX-License-Identifier: Apache-2.0
"""Keep labels identifiable even when two English strings spell the same word."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "data/strings"


def bt_read(path):
    return json.loads(path.read_text(encoding="utf8"))


def bt_strings(out, lines, words):
    for path in (ROOT / "core/src/apps").glob("*.c"):
        for line in path.read_text(encoding="utf8").splitlines():
            literals = re.findall(r'"([^"]*)"', line)
            if not line.startswith("#") and any(
                re.search(r"[^\W\d_]", re.sub(r"%[0-9]*[dsuc]", "", s)) for s in literals
            ):
                raise ValueError(f"Move UI text in {path.name} to data/strings")
    bn = bt_read(SOURCE / "bn.json")["strings"]
    if set(words) != set(bn):
        raise ValueError("Bangla and English keys differ")
    drafts = [bt_read(p) for p in sorted((SOURCE / "draft").glob("*.json"))]
    en = dict(words)
    for group, field, name in (("modes", "name", "mode_names"),
                               ("routines", "name", "routine_names"),
                               ("routines", "say", "sentences"),
                               ("themes", "name", "pair_names")):
        records = bt_read(ROOT / f"data/{group}.json")[group]
        for i, item in enumerate(records):
            key = f"{name}_{i}"
            en[key], bn[key] = item[field]["en"], item[field]["bn"]
    license_line = "/* SPDX-License-Identifier: Apache-2.0 */"
    source = [license_line, '#include "words.h"']
    preview = [license_line, "#pragma once"]

    def quoted(value):
        return json.dumps(value, ensure_ascii=False)

    def render(s, lang):
        return s.format(name=lang["demo.caller"], n=2, sim=lang["demo.carrier"],
                        provider=lang["msg.provider"], brand=lang["msg.provider"],
                        mode="%s", end="%s", time="4:30", kb=0)

    symbols = []
    translations = []
    for key, value in en.items():
        symbol = "BT_STR_" + key.replace(".", "_").upper()
        english, bangla = render(value, en), render(bn[key], bn)
        if re.findall(r"%[a-z]", english) != re.findall(r"%[a-z]", bangla):
            raise ValueError(key)
        lines.append(f"extern const char {symbol}[{len(english.encode())+1}];")
        source.append(f"const char {symbol}[] = {quoted(english)};")
        symbols.append(symbol)
        translations.append(quoted(bangla))
    for name, prefix in (("mode_names", "mode_names"), ("routine_names", "routine_names"),
                         ("sentences", "sentences"), ("pair_names", "pair_names")):
        ids = [s for s in symbols if s.startswith("BT_STR_" + prefix.upper() + "_")]
        lines.append(f"static const char *const bt_{name}[] = {{" + ",".join(ids) + "};")
    lines.append(f"#define BT_WORD_COUNT {len(symbols)}")
    for lang, values in (("english", symbols), ("bangla", translations)):
        declaration = f"const char *const bt_{lang}[BT_WORD_COUNT]"
        lines.append("extern " + declaration + ";")
        source.append(declaration + " = {\n" + ",\n".join(values) + "\n};")
    # Simulator only. No preview table is referenced by the core or maker packer.
    preview.append("static const char *const bt_preview[][BT_WORD_COUNT] = {")
    for d in drafts:
        strings = d["strings"]
        row = []
        for i, key in enumerate(en):
            alias = {"home.called": "home.missed_short", "key.names": "key.contacts",
                     "flow.home": "flow.short", "key.more": "key.options"}.get(key, key)
            value = strings.get(key, strings.get(alias))
            if key == "home.called" and not value:
                value = strings["home.missed"]
            if value:
                row.append(f"[{i}]=" + quoted(render(value, {**en, **strings})))
        preview.append("{" + ",".join(row) + "},")
    preview.append("};")
    names = [quoted(d["name"]) for d in drafts]
    preview.append("static const char *const bt_languages[] = {BT_STR_SAFE_ENGLISH,"
                   "BT_STR_WRITE_LANGUAGE," + ",".join(names) + "};")
    (out / "strings.c").write_text("\n".join(source)+"\n", encoding="utf8")
    (out / "preview.h").write_text("\n".join(preview)+"\n", encoding="utf8")
