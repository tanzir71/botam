# SPDX-License-Identifier: Apache-2.0
"""Prepare the pinned text engine and built-in fonts. No runtime font input."""
import hashlib
from pathlib import Path
import tarfile
from urllib.request import urlopen

from fontTools import subset
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
OUT = BUILD / "deps"
HB = "55bf903bbe1ef1410afbb4e7eae613689ac165be"
STB = "21866938dc8288aec83f31bb02e655a0d3847cd7"
ANEK = "30b22144d90dce0df017a0eec093e42a7b4dae8b"
RAW = "https://raw.githubusercontent.com/"


def bt_fetch(name, url, digest):
    path = BUILD / name
    if not path.exists():
        with urlopen(url, timeout=120) as response:
            data = response.read()
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f"Bad download: {name}")
        path.write_bytes(data)
    if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
        raise ValueError(f"Unexpected checksum: {path}")
    return path


def bt_fonts(source):
    table = []
    with (OUT / "fonts.c").open("w", encoding="utf-8") as c:
        c.write("/* SPDX-License-Identifier: OFL-1.1 */\n#include <stddef.h>\n")
        for i, name in enumerate(("Regular", "Medium", "SemiBold")):
            font = TTFont(source, recalcTimestamp=False)
            instantiateVariableFont(font, {"wdth": 100, "wght": 400 + 100*i}, inplace=True)
            options = subset.Options()
            options.hinting = False
            sub = subset.Subsetter(options)
            sub.populate(unicodes=[*range(32, 127), *range(0x980, 0xa00), 0x964, 0x965,
                                   0x200c, 0x200d, 0x2026, 0x25cc, 0xa0, 0xb0])
            sub.subset(font)
            path = OUT / (name + ".ttf")
            font.save(path)
            data = path.read_bytes()
            table.append(f"{name}\t{len(data)}")
            c.write(f"const unsigned char bt_font_{i}[] = {{\n")
            for start in range(0, len(data), 24):
                c.write(",".join(map(str, data[start:start+24])) + ",\n")
            c.write(f"}};\nconst size_t bt_font_len_{i} = sizeof(bt_font_{i});\n")
    report = "Anek Bangla, Latin + Bangla\tbytes\n" + "\n".join(table) + "\n"
    (OUT / "sizes.tsv").write_text(report, encoding="utf-8")
    print(report)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    archive = bt_fetch("hb.tar.gz", f"https://codeload.github.com/harfbuzz/harfbuzz/tar.gz/{HB}",
                       "514326f30094e8cc960daee0f19398949bf3bdebf4acfd2faaea6488b8561aac")
    with tarfile.open(archive) as tar:
        for member in tar:
            if not member.isfile():
                continue
            path = Path(member.name).relative_to(f"harfbuzz-{HB}")
            if path.parts[0] == "src" and path.suffix in (".h", ".hh", ".cc", ".inc"):
                dest = OUT / "hb" / path.relative_to("src")
            elif str(path) in ("COPYING", "COPYING.unicode"):
                dest = OUT / ("HarfBuzz-" + path.name)
            else:
                continue
            dest.parent.mkdir(parents=True, exist_ok=True)
            data = tar.extractfile(member).read()
            if not dest.exists() or dest.read_bytes() != data:
                dest.write_bytes(data)
    stb = RAW + f"nothings/stb/{STB}/"
    bt_fetch("stb_truetype.h", stb + "stb_truetype.h",
             "428cfe93520f2aed5e413a220b0db5bba5b17e2ebe5a64e4a8efa9eeeb67ec5f")
    bt_fetch("stb-LICENSE", stb + "LICENSE",
             "eb36e45c704dd0b59730115523e089b051852625b4db0a6fe76c991900af20e7")
    anek = RAW + f"google/fonts/{ANEK}/ofl/anekbangla/"
    bt_fetch("Anek-OFL.txt", anek + "OFL.txt",
             "de62be758bba267e653a5f457dfebb4680957e2c343eb3e7de15aff4746bed05")
    source = bt_fetch("anek.ttf", anek + "AnekBangla%5Bwdth,wght%5D.ttf",
                      "8b4ec2eaf7400ea9903718a4addf3135475292e6e0b04db7735d0f999289d919")
    bt_fonts(source)
    from preview_fonts import bt_preview_fonts
    bt_preview_fonts(OUT, bt_fetch, RAW + f"google/fonts/{ANEK}/ofl/")


if __name__ == "__main__":
    main()
