# SPDX-License-Identifier: Apache-2.0
"""Subset the existing OFL families for the simulator's language previews."""
import json
from pathlib import Path
from fontTools import subset
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

ROOT = Path(__file__).resolve().parents[1]


def bt_preview_fonts(out, fetch, base):
    from urllib.parse import quote
    for family, digest, licence in [
        ("NotoSans", "bfb7bb691513f12e734dc346c03a03f784912432d7e3fa8e56efcf906fe86b3d",
         "cee9892f9f0cc8fe882c9e9537ee6a89621d86ee7ceaf70b02e2b2b1c25c061a"),
        ("AnekDevanagari", "b88cf0ff5705599b2f16fce4ba9ce2029f76106dd24f0419976c417d89f20888",
         "de62be758bba267e653a5f457dfebb4680957e2c343eb3e7de15aff4746bed05"),
        ("NotoSansArabic", "63111b5b2e074dd48cc67692e0a2726d86ee94c1c37fe8598257b7b4e87e869e",
         "07fc70bfeb985cc1a87a8587d0a0c80bab11c86c9dc3fd95b6f0cb332f983e96"),
        ("NotoSansThai", "5a1c559bb539583c8a1fd99d1c5b9491e5e14478c9cd2bd0970d5c3096cc9ef8",
         "2e98fd23a52d253db8612cd5942c8f2ff4111b21d2367050fdca91d8ccc374a0"),
        ("NotoSansSC", "a3041811a78c361b1de50f953c805e0244951c21c5bd412f7232ef0d899af0da",
         "1c05c68c34f9708415aada51f17e1b0092d2cea709bf4a94cd38114f9e73d7d9")
    ]:
        name = family.lower()
        url = base + name + "/"
        axes = "[wght]" if name == "notosanssc" else "[wdth,wght]"
        fetch(name+".ttf", url+quote(family+axes+".ttf"), digest)
        fetch(name+"-OFL.txt", url+"OFL.txt", licence)
    points = set(range(32, 127))
    for path in sorted((ROOT / "data/strings/draft").glob("*.json")):
        d = json.loads(path.read_text(encoding="utf8"))
        points.update(map(ord, d["name"] + "".join(d["strings"].values())))
    with (out / "preview_fonts.c").open("w", encoding="utf8") as c:
        c.write("/* SPDX-License-Identifier: OFL-1.1 */\n#include <stddef.h>\n")
        for index, (name, start, stop) in enumerate([
            ("notosans", 0, 0x600), ("anekdevanagari", 0x900, 0x980),
            ("notosansarabic", 0x600, 0x900), ("notosansthai", 0xe00, 0xe80),
            ("notosanssc", 0x3400, 0xa000)
        ]):
            font = TTFont(ROOT / "build" / (name + ".ttf"), recalcTimestamp=False)
            chars = {p for p in points if start <= p < stop} | set(range(32, 127))
            if not index:
                chars.update(p for p in points if 0x1e00 <= p < 0x2000)
            options = subset.Options()
            options.hinting = False
            sub = subset.Subsetter(options)
            sub.populate(unicodes=chars)
            sub.subset(font)
            axes = {axis.axisTag: axis.defaultValue for axis in font["fvar"].axes}
            axes["wght"] = 500
            instantiateVariableFont(font, axes, inplace=True)
            path = out / f"{name}.ttf"
            font.save(path)
            data = path.read_bytes()
            if chars-set(font.getBestCmap()):
                raise ValueError("Missing preview glyphs in " + name)
            print(name, len(data))
            c.write(f"const unsigned char bt_font_{index+3}[] = {{\n")
            for i in range(0, len(data), 24):
                c.write(",".join(map(str, data[i:i+24])) + ",\n")
            c.write(f"}};\nconst size_t bt_font_len_{index+3} = sizeof(bt_font_{index+3});\n")


