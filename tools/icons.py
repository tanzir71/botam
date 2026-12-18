# SPDX-License-Identifier: Apache-2.0
"""Bake the local Phosphor SVGs; only referenced masks reach the executable."""
from io import BytesIO
from pathlib import Path

import cairosvg
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/deps/icons.h"
SIZES = (12, 14, 16, 20, 22, 24, 30, 34)


def bt_icons():
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with OUT.open("w", encoding="utf-8") as out:
        out.write("/* SPDX-License-Identifier: MIT */\n#pragma once\n#include <stdint.h>\n")
        for path in sorted((ROOT / "design/icons").glob("*.svg")):
            key = "bt_icon_" + path.stem.replace("-", "_")
            for size in SIZES:
                png = cairosvg.svg2png(bytestring=path.read_bytes(), output_width=size,
                                       output_height=size)
                mask = Image.open(BytesIO(png)).convert("RGBA").getchannel("A").tobytes()
                out.write(f"static const uint8_t {key}_{size}[] = {{\n")
                for at in range(0, len(mask), 24):
                    out.write(",".join(map(str, mask[at:at+24])) + ",\n")
                out.write("};\n")


if __name__ == "__main__":
    bt_icons()
