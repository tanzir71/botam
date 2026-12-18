# SPDX-License-Identifier: Apache-2.0
"""Build a versioned maker preview pack. The simulator verifies it before import."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import sys
from xml.etree import ElementTree

import jsonschema

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/reference"))
import botam_ref as ref


def bt_file(folder, name, suffix):
    if not re.fullmatch(r"[\w-]+", name):
        raise ValueError("Expected a local file name")
    path = folder / (name + suffix)
    if not path.is_file() or path.resolve().parent != folder.resolve():
        raise ValueError("Missing local " + suffix + " file")
    return path


def bt_pack(folder):
    raw = (folder / "product.json").read_bytes()
    if len(raw) > 16384:
        raise ValueError("Product exceeds 16 KiB")
    data = json.loads(raw.decode("utf-8"))
    jsonschema.Draft202012Validator(ref.load("products/schema.json")).validate(data)
    if data["id"] != folder.name or not all(data[k].strip() for k in ("maker", "model")):
        raise ValueError("Use the folder id and supply a maker and model")
    device = bt_file(ROOT / "data/devices", data["device"], ".json")
    screen = json.loads(device.read_text(encoding="utf-8"))["screen"]
    if data["default_language"] not in data["languages"]:
        raise ValueError("Default language is missing")
    for lang in data["languages"]:
        bt_file(ROOT / "data/strings", lang, ".json")
    theme = ref.theme(**data["theme"])
    logo = bt_file(folder, data["logo"].removesuffix(".svg"), ".svg").read_bytes()
    if len(logo) > 65536 or b"<!" in logo or b"\0" in logo:
        raise ValueError("Use a plain SVG up to 64 KiB")
    svg = ElementTree.fromstring(logo.decode("utf-8"))
    if svg.tag != "{http://www.w3.org/2000/svg}svg":
        raise ValueError("Expected SVG")
    for element in svg.iter():
        if element.tag.split("}")[-1] not in (
                "svg", "g", "path", "circle", "rect", "ellipse", "polygon", "polyline", "line"):
            raise ValueError("Use only SVG shapes")
        for key, value in element.attrib.items():
            if key.lower().startswith("on") or key.endswith(("href", "style")) or "url" in value.lower():
                raise ValueError("Use a self-contained logo")
    # Little endian: glass, lengths, RGB888 day/night pairs in token order, metadata, SVG.
    colors = b"".join(bytes.fromhex(c[1:]) for k in ref.load("design/tokens.json")["color"]
                      for c in theme[k])
    body = struct.pack("<HHII", screen["width"], screen["height"], len(raw), len(logo))
    body += colors + raw + logo
    return b"BTP\x01" + hashlib.sha256(body).digest() + body


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("product", help="folder id in products/")
    parser.add_argument("-o", type=Path, default=ROOT / "build/system.btp")
    args = parser.parse_args()
    try:
        if not re.fullmatch("[a-z0-9-]+", args.product):
            raise ValueError("Invalid product id")
        result = bt_pack(ROOT / "products" / args.product)
        args.o.parent.mkdir(parents=True, exist_ok=True)
        args.o.write_bytes(result)
        print(f"{args.product}: {len(result)} bytes in {args.o.name}")
    except (ValueError, OSError, ElementTree.ParseError, jsonschema.ValidationError) as error:
        parser.error(str(error))
