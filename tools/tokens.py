# SPDX-License-Identifier: Apache-2.0
"""Generate C constants from the phone design, including integer luminances."""
import json
import math
from pathlib import Path
from sounds import bt_tables

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/deps"


def bt_symbol(key):
    return "BT_" + key.replace("/", "_").replace("-", "_").replace(".", "_").upper()


def bt_tokens():
    data = json.loads((ROOT / "design/tokens.json").read_text(encoding="utf-8"))
    lines = ["/* SPDX-License-Identifier: Apache-2.0 */", "#pragma once"]

    def define(key, value):
        lines.append(f"#define {bt_symbol(key)} {value}")

    for key, ms in data["timing"].items():
        define(key, ms)
    for key, value in data["mark"].items():
        if isinstance(value, int):
            define("mark_" + key, value)
    for key, value in data["mark"]["under_40_px"].items():
        if isinstance(value, int):
            define("mark_small_" + key, value)
    define("mark_percent", round(100 * data["mark"]["start_width_share"]))
    sine = [round(1000 * math.sin(math.radians(i))) for i in range(360)]
    lines.append("static const short bt_sine[] = {" + ",".join(map(str, sine)) + "};")
    for key, color in data["sky"].items():
        define("sky_" + key, color.replace("#", "0x"))
    for key, colors in data["color"].items():
        for mode, color in colors.items():
            define(mode + "_" + key, color.replace("#", "0x"))
    for form, size in (("main", "240x320"), ("small", "128x160")):
        for key, value in data["layout_" + size].items():
            if isinstance(value, int):
                define(form + "_" + key, value)
        styles = data["type"]["styles"] if form == "main" else data["type_small_128"]
        for key, value in styles.items():
            face = ["Regular", "Medium", "SemiBold"].index(value["weight"])
            define(form + "_type_" + key, f"{{{face}, {value['size']}}}")
    lines.append("enum bt_color {")
    for key in data["color"]:
        lines.append("    " + bt_symbol(key) + ",")
    lines.append("    BT_COLORS\n};")
    lines.append("static const unsigned bt_default[BT_COLORS][2] = {")
    for key in data["color"]:
        lines.append(f"    {{{bt_symbol('day_'+key)}, {bt_symbol('night_'+key)}}},")
    lines.append("};")
    lines.append("static const unsigned bt_linear[256] = {")
    for i in range(256):
        x = i / 255
        y = x / 12.92 if x <= 0.03928 else ((x + 0.055) / 1.055) ** 2.4
        lines.append(f"    {round(y * 10000000)},")
    lines.append("};")
    OUT.mkdir(parents=True, exist_ok=True)
    bt_tables(OUT)
    (OUT / "tokens.h").write_text("\n".join(lines) + "\n", encoding="utf-8")
    source = ROOT / "data/strings/en.json"
    words = json.loads(source.read_text(encoding="utf-8"))["strings"]
    lines = ["/* SPDX-License-Identifier: Apache-2.0 */", "#pragma once"]
    for key, word in words.items():
        if key.startswith(("key.", "home.", "menu.", "demo.", "about.", "call.",
                           "msg.", "hint.", "write.", "money.", "day.", "sos.", "safe.", "look.",
                           "flow.", "quiet.", "modes.", "reply.", "routines.", "next.", "web.")):
            text = word.format(name=words["demo.caller"], n=2, sim=words["demo.carrier"],
                               provider=words["msg.provider"], mode="%s", end="%s", time="4:30", kb=0)
            define("str_" + key, json.dumps(text, ensure_ascii=False))
    latin = json.loads((ROOT / "data/keymaps/latin.json").read_text(encoding="utf-8"))
    lines.append("static const char *const bt_latin[] = {" +
                 ", ".join(json.dumps(latin["keys"][str(i)]) for i in range(10)) + "};")
    bn = json.loads((ROOT / "data/keymaps/bn.json").read_text(encoding="utf8"))
    marks = bn["marks"] + "".join(bn["signs"]) + "়"
    chars = list(dict.fromkeys(marks + "".join(bn["romans"])))
    lines.append("static const char *const bt_alphabet[] = {" +
                 ", ".join(json.dumps(c, ensure_ascii=False) for c in chars) + "};")
    pairs = json.loads((ROOT / "data/themes.json").read_text(encoding="utf8"))["themes"]
    for group, field, symbol in (("modes", "name", "mode_names"),
                                 ("routines", "name", "routine_names"),
                                 ("routines", "say", "sentences")):
        data = json.loads((ROOT / f"data/{group}.json").read_text(encoding="utf8"))[group]
        lines.append("static const char *const bt_" + symbol + "[] = {" +
                     ",".join(json.dumps(r[field]["en"]) for r in data) + "};")
    lines.append("static const unsigned bt_pairs[][2] = {" + ",".join(
        "{0x%s,0x%s}" % (p["ink"][1:], p["mark"][1:]) for p in pairs) + "};")
    lines.append("static const char *const bt_pair_names[] = {" +
                 ",".join(json.dumps(p["name"]["en"]) for p in pairs) + "};")
    (OUT / "words.h").write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    bt_tokens()
