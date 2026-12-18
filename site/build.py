# SPDX-License-Identifier: Apache-2.0
"""Build the static site. Use --serve to preview the project path on localhost."""
import argparse
from datetime import date
from html import escape as esc
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import shutil
import struct

SITE = Path(__file__).resolve().parent
ROOT = SITE.parent
ART = ROOT / "design/site"
OUT = ROOT / "build/site"
DATA = ROOT / "data/site"


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def write(name, text):
    path = OUT / name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def assets():
    for pattern, dest in [
        ("screens-2x/*.png", "img/screens"), ("photos/*.webp", "img/photos"),
        ("pictures/*.png", "img"), ("*phone-body.svg", "img"), ("../logo/*.svg", "img"),
        ("fonts/*.woff2", "fonts"),
    ]:
        (OUT / dest).mkdir(parents=True, exist_ok=True)
        for file in ART.glob(pattern):
            shutil.copyfile(file, OUT / dest / file.name)
    tokens = read(ART.parent / "tokens.json")
    colors = {key.replace("/", "-"): pair["day"] for key, pair in tokens["color"].items()}
    colors.update({"sky-" + k: v for k, v in tokens["sky"].items()})
    css = ":root {" + "".join(f"--{k}:{v};" for k, v in colors.items()) + "}\n"
    for weight in (400, 500, 600):
        for script in ("latin", "bengali"):
            ranges = "" if script == "latin" else (
                "unicode-range:U+0951-0952,U+0964-0965,U+0980-09FE,U+200C-200D,U+20B9,U+25CC;"
            )
            css += (f"@font-face{{font-family:Anek;font-weight:{weight};font-display:swap;"
                    f"src:url(fonts/anek-bangla-{script}-{weight}-normal.woff2);{ranges}}}\n")
    write("site.css", css + (SITE / "site.css").read_text(encoding="utf-8"))
    shutil.copyfile(SITE / "site.js", OUT / "site.js")


class Page:
    def __init__(self, key, pages):
        self.key = key
        self.pages = pages
        self.site = read(DATA / "site.json")
        self.meta = self.site["pages"][key]
        self.data = read(DATA / f"{key}.json")
        self.status = read(DATA / "status.json")
        self.base = "../" if self.meta["to"] else ""

    def url(self, to):
        if to.startswith("repo:"):
            path = to[5:]
            if not path:
                return self.site["repo"]
            kind = "tree" if (ROOT / path).is_dir() else "blob"
            return f'{self.site["repo"]}/{kind}/main/{path}'
        if to.startswith("issue:"):
            name = to[6:]
            suffix = "/choose" if name == "choose" else f"?template={name}.yml"
            return self.site["repo"] + "/issues/new" + suffix
        if to == "private":
            return self.site["private_contact"]
        if to.startswith("https:") or to.startswith("#"):
            return to
        return self.base + to or "./"

    def link(self, item, attrs=""):
        label, to = item
        return f'<a href="{esc(self.url(to))}"{attrs}>{esc(label)}</a>'

    def actions(self, block):
        links = "".join(self.link(a) for a in block["actions"]
                        if a[1].split("#")[0].strip("/") in ("", *self.pages)
                        or ":" in a[1] or a[1] == "private")
        return f'<div class="actions">{links}</div>' if links else ""

    def logo(self, ground):
        src = self.base + f"img/mark-{ground}-ground.svg"
        return (f'<a class="logo" href="{self.url("")}"><img width="24" height="24" '
                f'src="{src}" alt="">{esc(self.site["name"])}</a>')

    def header(self):
        links = ""
        for item in self.site["nav"]:
            if item["id"] not in (*self.pages, "github"):
                continue
            current = ' aria-current="page"' if self.key == item["id"] else ""
            links += self.link((item["label"], item["to"]), current)
        return f"""<header>{self.logo("dark")}
            <button hidden aria-controls="nav" aria-expanded="false">
            <span>{esc(self.site["menu"])}</span><span>{esc(self.site["close"])}</span></button>
            <nav id="nav">{links}</nav></header>"""

    def footer(self):
        footer = self.site["footer"]
        cols = ""
        for title, links in footer["columns"]:
            items = ""
            for label, to in links:
                if to.startswith("#"):
                    if to[1:] not in CHAPTERS:
                        continue
                    to = "./" + to
                elif to.endswith("/") and to.strip("/") not in self.pages:
                    continue
                items += self.link((label, to))
            if items:
                cols += f'<div><strong>{esc(title)}</strong>{items}</div>'
        stamp = date.fromisoformat(self.status["updated"])
        worked = footer["worked"].format(date=f"{stamp.day} {stamp:%B %Y}")
        return f"""<footer><div class="wrap"><div class="foot">
            <div>{self.logo("light")}<p>{esc(footer["line"])}</p></div>
            <div class="cols">{cols}</div></div>
            <p>{esc(worked)}</p><p>{esc(footer["photos"])}</p></div></footer>"""

    def image(self, path, alt="", lazy=True):
        with (OUT / "img" / path).open("rb") as file:
            file.seek(16)
            w, h = struct.unpack(">II", file.read(8))
        loading = ' loading="lazy"' if lazy else ""
        return (f'<img src="{self.base}img/{esc(path)}" alt="{esc(alt)}" '
                f'width="{w // 2}" height="{h // 2}"{loading}>')

    def phone(self, screen, alt, small=False):
        body = "small-phone-body.svg" if small else "phone-body.svg"
        keys = read(ART / "phone-keys.json")[body]
        w, h = keys["size"]
        x, y, width, height = keys["screen"]
        style = (f"--x:{x/w:.5%};--y:{y/h:.5%};--w:{width/w:.5%};--h:{height/h:.5%}")
        return (f'<div class="phone{" small" if small else ""}" style="{style}">'
                f'<img src="{self.base}img/{body}" width="{w}" height="{h}" alt="">'
                f'{self.image("screens/" + screen + ".png", alt, False)}</div>')

    def overview(self):
        moment = self.data["day"]["moments"][3]
        return self.phone(moment["screen"], moment["text"]), "", ""

    def render(self):
        art, extra, body = getattr(self, self.key)()
        preload = "".join(
            f'<link rel="preload" href="{self.base}fonts/anek-bangla-latin-{weight}-normal.woff2" '
            'as="font" type="font/woff2" crossorigin>' for weight in (400, 600))
        return f"""<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{esc(self.meta["title"])}</title>{preload}
<link rel="stylesheet" href="{self.base}site.css">
<script defer src="{self.base}site.js"></script></head>
<body class="{self.key}"><div class="hero" data-sky="{self.meta["sky"]}">
<div class="wrap">{self.header()}<div class="lead"><div class="intro">
<h1>{esc(self.data["title"])}</h1><p>{esc(self.data["intro"])}</p>
{self.actions(self.data)}{extra}</div>{art}</div></div></div>
<main>{body}</main>{self.footer()}</body></html>"""


CHAPTERS = ()


def build():
    if OUT.exists():
        shutil.rmtree(OUT)
    assets()
    pages = ["overview"]
    for key in pages:
        page = Page(key, pages)
        write(page.meta["to"] + "index.html", page.render())
    print("Built:", ", ".join(pages))


class Preview(SimpleHTTPRequestHandler):
    def translate_path(self, path):
        if not path.startswith("/botam/"):
            return str(OUT / ".missing")
        return super().translate_path(path[len("/botam"):])

    def __init__(self, *args):
        super().__init__(*args, directory=str(OUT))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--serve", action="store_true")
    args = parser.parse_args()
    build()
    if args.serve:
        print("http://localhost:8000/botam/", flush=True)
        ThreadingHTTPServer(("localhost", 8000), Preview).serve_forever()
