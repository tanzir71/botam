# SPDX-License-Identifier: Apache-2.0
"""Build the static site. Use --serve to preview the project path on localhost."""
import argparse
import hashlib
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
    for lang, face in [("hi", "devanagari"), ("ur", "arabic"), ("ar", "arabic"),
                       ("vi", "vietnamese"), ("ru", "cyrillic"), ("th", "thai"),
                       ("zh-Hans", "chinese")]:
        css += (f"@font-face{{font-family:{face};font-display:swap;"
                f"src:url(fonts/words-{face}.woff2)}}\n"
                f".words [lang={lang}]{{font-family:{face},Anek,sans-serif}}\n")
    write("site.css", css + (SITE / "site.css").read_text(encoding="utf-8"))
    shutil.copyfile(SITE / "site.js", OUT / "site.js")


def bt_stops(status):
    """Resolve the ordered milestones from one verified stop."""
    stops = status["stops"]
    current = [s["id"] for s in stops].index(status["here"])
    resolved = []
    for index, stop in enumerate(stops):
        if index < current:
            state = "done"
        elif index == current:
            state = "here"
        elif index == current + 1:
            state = "next"
        else:
            state = "later"
        today = status["labels"][state]
        if state == "later":
            today = stop.get("later", today)
        if state in ("here", "done"):
            today = stop.get("build_status", today)
        resolved.append(dict(stop, state=state, today=today))
    return resolved, current


def bt_localize(value, strings):
    if isinstance(value, dict):
        return {k: v if k in ("id", "word", "to", "scenario", "when", "lang", "type")
                else bt_localize(v, strings) for k, v in value.items()}
    if isinstance(value, list):
        return [bt_localize(v, strings) for v in value]
    return strings.get(value, value)


def bt_bangla_open():
    data = read(DATA / "bn.json")
    return data["reviewed"] is True or data.get("publish") is True


class Page:
    def __init__(self, key, pages, status, bn=None):
        self.key = key
        self.pages = pages
        self.bn = bn
        self.lang = "bn" if bn else "en"
        self.prefix = "bn/" if bn else ""
        self.strings = bn["strings"] if bn else {}
        self.site = bt_localize(read(DATA / "site.json"), self.strings)
        self.meta = self.site["pages"][key]
        self.data = bt_localize(read(DATA / f"{key}.json"), self.strings)
        self.status = bt_localize(status, self.strings)
        self.stops, self.current = bt_stops(self.status)
        self.relative = "../" if self.meta["to"] else ""
        self.base = self.relative + ("../" if bn else "")

    def url(self, to):
        if to.startswith("repo:"):
            path = to[5:]
            if not path:
                return self.site["repo"]
            kind = "tree" if (ROOT / path.split("#")[0]).is_dir() else "blob"
            return f'{self.site["repo"]}/{kind}/main/{path}'
        if to.startswith("issue:"):
            name = to[6:]
            suffix = "/choose" if name == "choose" else f"?template={name}.yml"
            return self.site["repo"] + "/issues/new" + suffix
        if to == "private":
            return self.site["private_contact"]
        if to.startswith("https:") or to.startswith("#"):
            return to
        return self.relative + to or "./"

    def link(self, item, attrs=""):
        label, to = item
        return f'<a href="{esc(self.url(to))}"{attrs}>{esc(label)}</a>'

    def actions(self, block):
        links = self.link(block["download"]) if "download" in block else ""
        links += "".join(self.link(a) for a in block["actions"])
        return f'<div class="actions">{links}</div>' if links else ""

    def logo(self, ground):
        src = self.base + f"img/mark-{ground}-ground.svg"
        return (f'<a class="logo" href="{self.url("")}"><img width="24" height="24" '
                f'src="{src}" alt="">{esc(self.site["name"])}</a>')

    def header(self):
        links = ""
        for item in self.site["nav"]:
            if item["id"] == "bn":
                if self.bn:
                    links += (f'<a lang="en" hreflang="en" href="{self.base}{self.meta["to"]}">'
                              f'{esc(self.bn["return"])}</a>')
                elif bt_bangla_open():
                    links += self.link((item["label"], "bn/" + self.meta["to"]),
                                       ' lang="bn" hreflang="bn"')
                continue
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
                    if to[1:] not in {chapter["id"] for chapter in CHAPTERS}:
                        continue
                    to = "./" + to
                elif to.endswith("/") and to.strip("/") not in self.pages:
                    continue
                items += self.link((label, to))
            if items:
                cols += f'<div><strong>{esc(title)}</strong>{items}</div>'
        stamp = date.fromisoformat(self.status["updated"])
        month = self.bn["months"][stamp.month-1] if self.bn else stamp.strftime("%B")
        worked = footer["worked"].format(date=f"{stamp.day} {month} {stamp.year}")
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
        day = self.data["day"]
        moments = day["moments"]
        moment = moments[3]
        art = self.phone(moment["screen"], moment["text"])
        times = ""
        for i, m in enumerate(moments):
            minute = 60 * m["at"][0] + m["at"][1]
            times += (f'<button disabled data-minute="{minute}" data-sky-name="{m["sky"]}" '
                      f'data-screen="{self.base}img/screens/{m["screen"]}.png" data-text="{esc(m["text"])}" '
                      f'aria-pressed="{str(i == 3).lower()}">{esc(m["time"])}</button>')
        extra = (f'<div class="day" role="group" aria-label="{esc(day["label"])}">'
                 f'<div>{times}</div><p aria-live="polite">{esc(moment["text"])}</p></div>')
        body = ""
        for i, chapter in enumerate(self.data["chapters"]):
            if chapter["type"] == "screens":
                content = self.screens(chapter)
                if "night" in chapter:
                    night = chapter["night"]
                    alt = night["name"] + ". " + night["text"]
                    images = "".join(self.image(f"screens/{s}.png", alt) for s in night["screens"])
                    content += (f'<div class="night">{self.row(images, night["name"])}'
                                f'<h3>{esc(night["name"])}</h3><p>{esc(night["text"])}</p></div>')
            elif chapter["type"] == "languages":
                words = ""
                for word in chapter["words"]:
                    lang = word["lang"]
                    rtl = ' dir="rtl"' if lang in ("ur", "ar") else ""
                    words += (f'<div><span lang="{lang}"{rtl}>{esc(word["word"])}</span>'
                              f'<p>{esc(word["name"])}</p></div>')
                content = f'<div class="words">{words}</div>' + self.screens(chapter)
            elif chapter["type"] == "river":
                content = self.river(chapter)
            else:
                content = self.photos(chapter)
            body += self.section(chapter["id"], content, i % 2 == 0, chapter)
        maker = self.data["for_makers"]
        pic = self.image(maker["picture"], maker["heading"] + ". " + maker["line"])
        facts = self.details(maker["facts"])
        link = self.actions({"actions": [maker["action"]]})
        body += self.section("for_makers", f"<div>{facts}{link}</div>{pic}", True)
        body += self.section("promises", self.lines(self.data["promises"]["items"]))
        return art, extra, body + self.overview_status()

    def overview_status(self):
        block = self.data["status"].copy()
        block["line"] = block["line"].format(stage=self.stops[self.current]["name"])
        # Keep the current milestone in view, including at either end of the road.
        start = max(0, min(self.current - 1, len(self.stops) - 4))
        facts = ""
        for stop in self.stops[start:start + 4]:
            demo = ""
            if stop["id"] == "browser" and "try" in self.pages:
                demo = self.link(block["browser"])
            elif stop["id"] == "hand" and stop["state"] in ("here", "done"):
                demo = self.link(self.data["download"])
            facts += (f'<div><h3>{esc(stop["name"])}</h3><p>{esc(stop["today"])}</p>'
                      f'{demo}</div>')
        links = self.link(block["link"]) + " · " + self.link(block["builds"])
        return self.section("status", f'<div>{facts}</div>' + links, True, block)

    def river(self, block):
        desktop = Path(block["photo"]).stem
        phone = Path(block["photo_phone"]).stem
        scene = (f'<picture><source media="(max-width:719px)" srcset="{self.base}img/photos/{phone}.webp">'
                 f'<img loading="lazy" src="{self.base}img/photos/{desktop}.webp" alt=""></picture>')
        pics = "".join(self.image(f"screens/{s}.png", i["name"] + ". " + i["text"])
                       for s, i in zip(block["screens"], block["items"]))
        labels = "".join(f'<div><h3>{esc(i["name"])}</h3><p>{esc(i["text"])}</p></div>'
                         for i in block["items"])
        return (f'<div class="river">{scene}<div>{pics}</div></div>'
                f'<div class="three">{labels}</div>')

    def heading(self, block):
        line = esc(block.get("line", ""))
        if "line_phone" in block:
            line = (f'<span class="desktop">{line}</span>'
                    f'<span class="mobile">{esc(block["line_phone"])}</span>')
        return f'<h2>{esc(block["heading"])}</h2>' + (f"<p>{line}</p>" if line else "")

    def section(self, key, content="", raised=False, block=None, hidden=False):
        block = block or self.data[key]
        body = f'<div class="content">{content}</div>' if content else ""
        if "actions" in block:
            body += self.actions(block)
        return (f'<section id="{key}" class="{"raised" if raised else ""}"{" hidden" if hidden else ""}>'
                f'<div class="wrap">{self.heading(block)}{body}</div></section>')

    def table(self, key, rows=None):
        block = self.data[key]
        head = ""
        if "columns" in block:
            names = "".join(f'<th scope="col">{esc(c)}</th>' for c in block["columns"])
            head = f"<thead><tr>{names}</tr></thead>"
        body = ""
        for row in rows or block["rows"]:
            cells = f'<th scope="row">{esc(row[0])}</th>'
            for i, value in enumerate(row[1:], 1):
                if isinstance(value, list):
                    text = f'<span class="mobile">{esc(self.site["source"])}: </span>'
                    text += self.link(value)
                elif i == 2 and "join" in block:
                    joined = block["join"] + " " + value[0].lower() + value[1:]
                    text = (f'<span class="mobile">{esc(joined)}</span>'
                            f'<span class="desktop">{esc(value)}</span>')
                else:
                    text = esc(value)
                cells += f"<td>{text}</td>"
            body += f"<tr>{cells}</tr>"
        result = f"<table>{head}<tbody>{body}</tbody></table>"
        if "source" in block:
            result += self.link((self.site["source"], "repo:" + block["source"]))
        return result

    def row(self, content, label):
        return f'<div class="row" tabindex="0" aria-label="{esc(label)}">{content}</div>'

    def screens(self, block):
        items = ""
        for item in block["items"]:
            name, text = item["name"], item["text"]
            pic = self.image("screens/" + item["screen"] + ".png", name + ". " + text)
            items += f'<figure>{pic}<h3>{esc(name)}</h3><p>{esc(text)}</p></figure>'
        return self.row(items, block["heading"])

    def photo(self, item, alt):
        photo = Path(item["photo"]).stem
        screen = self.image("screens/" + item["screen"] + ".png", alt)
        src = f"{self.base}img/photos/{photo}.webp"
        return (f'<div class="photo"><img class="scene" hidden data-src="{src}" alt="">'
                f'<noscript><img class="scene" loading="lazy" src="{src}" alt=""></noscript>'
                f'{screen}</div>')

    def photos(self, chapter):
        items = ""
        for item in chapter["items"]:
            if "rows" in item:
                sentence = ". ".join(value for _, value in item["rows"])
                caption = self.details(item["rows"])
            else:
                sentence = item["text"]
                caption = f'<p>{esc(sentence)}</p>'
            pic = self.photo(item, item["name"] + ". " + sentence)
            items += f'<figure>{pic}<h3>{esc(item["name"])}</h3>{caption}</figure>'
        return self.row(items, chapter["heading"])

    def details(self, rows):
        return "".join(f'<p><strong>{esc(k)}</strong>{esc(v)}</p>' for k, v in rows)

    def checker(self):
        fit = bt_localize(read(DATA / "fit.json"), self.strings)
        groups = ""
        for q in fit["questions"]:
            choices = ""
            for value, label in q["options"]:
                checked = " checked" if value == q["start"] else ""
                choices += (f'<label><input type="radio" name="{q["id"]}" value="{value}"'
                            f'{checked}><span>{esc(label)}</span></label>')
            groups += f'<fieldset><legend>{esc(q["label"])}</legend>{choices}</fieldset>'
        for rule in fit["rules"]:
            label, to = rule["action"]
            rule["action"] = [label, self.url(to)]
        pictures = "".join(self.image("screens/" + name + ".png", size)
                           for size, name in fit["picture"].items())
        config = esc(json.dumps(fit, ensure_ascii=False))
        body = (f'<form data-fit="{config}">{groups}</form>'
                f'<div class="answer" aria-live="polite"><div><h2></h2><p></p>'
                f'<div class="actions"><a></a></div></div><div>{pictures}</div>'
                f'<p>{esc(fit["footnote"])}</p></div>')
        form = self.section("questions", body, block=self.data["check"], hidden=True)
        return f'<div id="check">{form}</div>'

    def hardware(self):
        big, small = self.data["hero_phones"]
        art = self.phone(big, self.data["title"]) + self.phone(small, self.data["title"], True)
        ways = self.data["ways"]
        items = ""
        for item in ways["items"]:
            photo = self.photo(item, item["name"] + ". " + item["works"])
            lines = self.details((label, item[key]) for key, label in ways["labels"].items())
            link = self.link(item["link"]) if "link" in item else ""
            items += f'<figure>{photo}<h3>{esc(item["name"])}</h3>{lines}{link}</figure>'
        return art, "", "".join([
            self.checker(),
            self.section("needs", self.table("needs"), True),
            self.section("chips", self.table("chips")),
            self.section("sizes", self.screens(self.data["sizes"]), True),
            self.section("ways", self.row(items, ways["heading"])),
            self.section("tell", raised=True),
        ])

    def code(self, block, key):
        return (f'<pre tabindex="0"><code class="desktop">{esc(block[key])}</code>'
                f'<code class="mobile">{esc(block[key + "_phone"])}</code></pre>')

    def lines(self, items):
        return "<ul>" + "".join(f"<li>{esc(x)}</li>" for x in items) + "</ul>"

    def port(self):
        terminal = self.data["terminal"]
        output = "".join(
            f'<code class="{size}">{esc(terminal["command" + suffix])}'
            f'<span>{esc(terminal["middle" + suffix])}</span>{esc(terminal["end"])}</code>'
            for size, suffix in (("desktop", ""), ("mobile", "_phone")))
        art = f'<pre tabindex="0">{output}</pre>'
        loop = self.data["loop"]
        lists = "".join(f'<div><h3>{esc(group["name"])}</h3>{self.lines(group["items"])}</div>'
                        for group in self.data["owns"]["lists"])
        yours = self.data["yours"]
        pic = self.image(yours["picture"], yours["heading"] + ". " + yours["line"])
        return art, "", "".join([
            self.section("steps", self.table("steps")),
            self.section("loop", self.code(loop, "code"), True),
            self.section("owns", lists),
            self.section("yours", self.code(yours, "file") + self.row(pic, yours["heading"]), True),
            self.section("fixed", self.lines(self.data["fixed"]["items"])),
            self.section("stuck", raised=True),
        ])

    def road(self):
        track = ""
        rows = []
        for stop in self.stops:
            active = ' aria-current="step"' if stop["state"] == "here" else ""
            track += f'<div class="{stop["state"]}"{active}>{esc(stop["short"])}</div>'
            rows.append([stop[k] for k in ("name", "proves", "who", "today")])
        art = f'<div class="track">{track}</div>'
        help_block = self.data["help"]
        pictures = ""
        for name, alt in zip(help_block["pictures"], help_block["downloads"]):
            path = f"{self.base}share/{name}.png"
            pictures += (f'<a download href="{path}"><img width="1200" height="1200" '
                         f'loading="lazy" alt="{esc(alt)}" src="{path}"></a>')
        help_html = self.row(pictures, help_block["heading"])
        tips = ""
        for item in help_block["items"]:
            label, to = item["link"]
            if to.startswith("copy:"):
                attrs = (f' data-copied="{esc(help_block["copied"])}"'
                         f' data-manual="{esc(help_block["copy_manual"])}"')
                link = self.link((label, to[5:]), attrs)
            else:
                link = self.link(item["link"])
            tips += f'<div><h3>{esc(item["name"])}</h3><p>{esc(item["text"])}</p>{link}</div>'
        goals = self.data["goals"]
        items = ""
        for goal in self.status["goals"]:
            count = goals["count"].format(**goal)
            items += (f'<li><span>{esc(count)}</span><h3>{esc(goal["name"])}</h3>'
                      f'<p>{esc(goal["why"])}</p></li>')
        photo = Path(goals["photo"]).stem
        pic = f'<img src="{self.base}img/photos/{photo}.webp" loading="lazy" alt="">'
        duties = [[r["where"], r["asked"], r["source"]] for r in self.data["duties"]["rows"]]
        follow = self.data["follow"]
        if self.status["paused"]:
            follow["line"] = self.status["paused_line"]
        return art, "", "".join([
            self.section("stops", self.table("stops", rows)),
            self.section("help", help_html + f'<div class="three">{tips}</div>', True),
            self.section("goals", pic + f"<ul>{items}</ul>"),
            self.section("questions", self.table("questions"), True),
            self.section("duties", self.table("duties", duties)),
            self.section("follow", raised=True),
        ])

    def metadata(self):
        url = self.site["url"] + self.prefix + self.meta["to"]
        image = self.site["url"] + "img/previews/" + self.meta["image"]
        properties = {
            "title": self.meta["title"], "description": self.meta["description"],
            "url": url, "image": image, "image:alt": self.meta["alt"], "type": "website",
        }
        tags = [f'<meta property="og:{k}" content="{esc(v)}">' for k, v in properties.items()]
        tags.extend([
            f'<meta name="description" content="{esc(self.meta["description"])}">',
            '<meta name="twitter:card" content="summary_large_image">',
            f'<link rel="canonical" href="{esc(url)}">',
            f'<link rel="icon" href="{self.base}img/app-icon.svg" type="image/svg+xml">',
        ])
        return "\n".join(tags)

    def render(self):
        art, extra, body = getattr(self, self.key)()
        preload = "".join(
            f'<link rel="preload" href="{self.base}fonts/anek-bangla-latin-{weight}-normal.woff2" '
            'as="font" type="font/woff2" crossorigin>' for weight in (400, 600))
        return f"""<!doctype html>
<html lang="{self.lang}"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{esc(self.meta["title"])}</title>{self.metadata()}{preload}
<link rel="stylesheet" href="{self.base}site.css">
<script defer src="{self.base}site.js"></script></head>
<body class="{self.key}"><div class="hero" data-sky="{self.meta["sky"]}">
<div class="wrap">{self.header()}<div class="lead"><div class="intro">
<h1>{esc(self.data["title"])}</h1><p>{esc(self.data["intro"])}</p>
{self.actions(self.data)}{extra}</div>{art}</div></div></div>
<main>{body}</main>{self.footer()}</body></html>"""


CHAPTERS = read(DATA / "overview.json")["chapters"]


def index_site(site, pages):
    url = site["url"]
    prefixes = ("", "bn/") if bt_bangla_open() else ("",)
    entries = "".join(f'<url><loc>{esc(url + prefix + site["pages"][k]["to"])}</loc></url>\n'
                      for prefix in prefixes for k in pages)
    write("sitemap.xml", '<?xml version="1.0" encoding="utf-8"?>\n'
          '<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">\n'
          + entries + "</urlset>\n")
    write("robots.txt", f"User-agent: *\nAllow: /\nSitemap: {url}sitemap.xml\n")
    missing = site["missing"]
    write("404.html", f"""<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{esc(missing["title"])} · {esc(site["name"])}</title>
<link rel="stylesheet" href="{url}site.css"><link rel="icon" href="{url}img/app-icon.svg">
</head><body><main class="hero" data-sky="night"><section class="wrap">
<h1>{esc(missing["title"])}</h1><p>{esc(missing["text"])}</p>
<div class="actions"><a href="{url}">{esc(missing["home"])}</a></div>
</section></main></body></html>""")


def bt_preview(site, pages, status, required, bn=None):
    folder = ROOT / "build/wasm"
    # A fresh clone can refresh copy and styling using the published simulator.
    cached = not required and not (folder / "phone.wasm").is_file()
    if cached:
        folder = ROOT / "docs/try"
    page = Page("try", pages, status, bn)
    data = page.data
    dev = data["development"]
    if not data["open"] and not dev["ready"]:
        return
    if not (folder / "phone.wasm").is_file() and not (required or data["open"]):
        print("Development page omitted: build the WebAssembly target first")
        return
    out = OUT / page.prefix / "try"
    out.mkdir(parents=True)
    for suffix in ("js", "wasm"):
        shutil.copyfile(folder / f"phone.{suffix}", out / f"phone.{suffix}")
    for suffix in ("js", "css"):
        shutil.copyfile(SITE / "try" / f"keys.{suffix}", out / f"keys.{suffix}")
    shutil.copyfile(SITE / "try/maker.js", out / "maker.js")
    for name in ("bn.words", "bn-credit.txt"):
        shutil.copyfile((folder if cached else ROOT / "build") / name, out / name)
    shutil.copyfile(ART / "link-previews/try.png", OUT / "img/previews/try.png")
    notices = [ROOT / "NOTICE", ROOT / "LICENSE", ROOT / "build/deps/HarfBuzz-COPYING",
               ROOT / "build/deps/HarfBuzz-COPYING.unicode", ROOT / "build/stb-LICENSE",
               ROOT / "build/Anek-OFL.txt", ROOT / "design/icons/LICENSE", out / "bn-credit.txt"]
    notices.extend(sorted((ROOT / "build").glob("notosans*-OFL.txt")))
    if cached:
        shutil.copyfile(folder / "licences.txt", out / "licences.txt")
    else:
        write(page.prefix+"try/licences.txt",
              "\n\n".join(p.read_text(encoding="utf-8") for p in notices))
    bodies = read(ART / "phone-keys.json")
    phones = {}
    buttons = ""
    for w, h in data["sizes"]["items"]:
        size = f"{w}x{h}"
        name = data["sizes"]["body"].get(size, data["sizes"]["body"]["240x320"])
        svg = (ART / name).read_text(encoding="utf-8")
        write(page.prefix+"try/" + name, svg.replace('fill="#07323B"', 'fill="none"', 1))
        phones[size] = dict(bodies[name], image=name)
        buttons += f'<button data-size="{esc(size)}">{esc(size.replace("x", " × "))}</button>'
    maker = data["maker"]
    # Same order as the language picker generated by tools/strings.py.
    drafts = sorted((ROOT / "data/strings/draft").glob("*.json"))
    # Keep cached browser controls, loader and WebAssembly on the same revision.
    revision = hashlib.sha256()
    for asset in ("keys.js", "keys.css", "maker.js", "phone.js", "phone.wasm"):
        revision.update((out / asset).read_bytes())
    version = revision.hexdigest()[:12]
    config = dict(phones=phones, names=dev["key_names"], error=dev["error"],
                  reader=data["reader"], units=data["units"], version=version,
                  languages=["en", "bn"] + [read(p)["lang"] for p in drafts],
                  missingWords=dev["missing_words"],
                  wordHash=hashlib.sha256((out / "bn.words").read_bytes()).hexdigest(),
                  maker=maker if maker["ready"] else None,
                  logo=(ROOT / "design/logo/mark-one-colour.svg").read_text(encoding="utf-8"))
    panel = ""
    if maker["ready"]:
        inputs = ""
        for i, field in enumerate(["ink", "mark", "name"]):
            color = f'<i data-swatch="{field}"></i>' if i < 2 else ""
            inputs += (f'<div><label for="{field}">{esc(maker["labels"][i])}</label>{color}'
                       f'<input id="{field}" maxlength="{7 if i < 2 else 14}" '
                       f'value="{esc(maker["start"][i])}" autocomplete="off" spellcheck="false"></div>')
        panel = f"""<h3>{esc(maker["heading"])}</h3>
        <div class="fields">{inputs}</div>
        <label for="logo">{esc(maker["logo"])}</label>
        <input type="file" id="logo" accept=".svg,.btp">
        <p id="feedback" aria-live="polite"></p>
        <div><button id="replay">{esc(maker["replay"])}</button>
        <button id="reset">{esc(maker["reset"])}</button></div>
        <p>{esc(maker["hint"])}</p>
        <div class="actions"><button id="save">{esc(maker["button"])}</button>
        <button id="download">{esc(maker["download"])}</button></div>
        <p>{esc(maker["after"])}</p>"""
    events = "".join(f'<button data-event="{esc(e["scenario"])}">{esc(e["text"])}</button>'
                     for e in data["events"]["items"] if e["ready"])
    if events:
        config.update(busy=data["events"]["busy"], blocked=data["events"]["blocked"])
        events = (f'<h3>{esc(data["events"]["heading"])}</h3>{events}'
                  '<p id="event-note" aria-live="polite"></p>')
    rows = [[item[k] for k in ("press", "happens", "why")]
            for item in data["things"]["items"] if item["ready"]]
    more = page.section("things", page.table("things", rows), True) if rows else ""
    facts = "".join(f"<div><h3>{esc(k)}</h3><p>{esc(v)}</p></div>"
                    for k, v in data["real"]["items"])
    more += page.section("real", f'<div class="three">{facts}</div>')
    more += page.section("report", raised=True)
    robots = "" if data["open"] else '<meta name="robots" content="noindex">'
    steps = "".join(f"<p>{esc(step)}</p>" for step in dev["steps"])
    keyboard = "".join(f'<dt>{esc(k)}</dt><dd>{esc(v)}</dd>' for k, v in data["keyboard"]["rows"])
    write(page.prefix+"try/index.html", f"""<!doctype html>
<html lang="{page.lang}"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
{robots}
<title>{esc(page.meta["title"])}</title>{page.metadata()}
<link rel="stylesheet" href="{page.base}site.css"><link rel="stylesheet" href="keys.css?v={version}">
<script defer src="{page.base}site.js"></script><script defer src="phone.js?v={version}"></script>
<script defer src="maker.js?v={version}"></script><script defer src="keys.js?v={version}"></script></head>
<body class="try"><div class="hero" data-sky="{esc(page.meta["sky"])}">
<div class="wrap">{page.header()}<div class="intro">
<h1>{esc(data["title"])}</h1><p>{esc(data["intro"])}</p></div></div></div>
<main><div class="wrap" data-config="{esc(json.dumps(config))}">
<div class="tips">{events}<h3>{esc(dev["heading"])}</h3>{steps}
<h3>{esc(data["keyboard"]["heading"])}</h3><dl>{keyboard}</dl></div>
<div class="handset">
<div class="device"><img alt=""><canvas role="img" aria-label="{esc(dev["screen_label"])}"></canvas>
<div id="keys"></div></div>
<button id="read" disabled>{esc(data["reader"]["read"])}</button>
<p id="voice-note" aria-live="polite">{esc(data["reader"]["hint"])}</p></div>
<div class="settings"><h3>{esc(data["sizes"]["heading"])}</h3><div>{buttons}</div>
<p role="status">{esc(dev["loading"])}</p>{panel}
<a href="licences.txt">{esc(dev["licences"])}</a></div>
</div>{more}</main>{page.footer()}</body></html>""")


def bt_pages():
    pages = ["overview", "hardware", "port", "road"]
    if read(DATA / "try.json")["open"]:
        pages.insert(3, "try")
    return pages


def build(require_try=False, preview_bn=False):
    if OUT.exists():
        shutil.rmtree(OUT)
    assets()
    shutil.copytree(ART / "share", OUT / "share")
    pages = bt_pages()
    site = read(DATA / "site.json")
    status = read(DATA / "status.json")
    (OUT / "img/previews").mkdir()
    for key in pages:
        if key == "try":
            continue
        shutil.copy(ART / "link-previews" / site["pages"][key]["image"], OUT / "img/previews")
        page = Page(key, pages, status)
        write(page.meta["to"] + "index.html", page.render())
    index_site(site, pages)
    bt_preview(site, pages, status, require_try)
    bn = read(DATA / "bn.json")
    if preview_bn or bt_bangla_open():
        for key in pages:
            if key != "try":
                page = Page(key, pages, status, bn)
                write(page.prefix + page.meta["to"] + "index.html", page.render())
        bt_preview(site, pages, status, require_try, bn)
        print("Bangla:", ", ".join(pages))
    print("Built:", ", ".join(pages))


def bt_publish_pages():
    """Copy only generated site paths. Keep the project documentation in place."""
    docs = ROOT / "docs"
    for name in ("bn", "fonts", "hardware", "img", "port", "road", "share", "try"):
        target = docs / name
        if target.exists():
            shutil.rmtree(target)
        if (OUT / name).is_dir():
            shutil.copytree(OUT / name, target)
    for name in ("index.html", "404.html", "site.css", "site.js", "sitemap.xml", "robots.txt"):
        shutil.copyfile(OUT / name, docs / name)
    (docs / ".nojekyll").touch()
    print("Pages: main /docs")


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
    parser.add_argument("--require-try", action="store_true")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--preview-bn", action="store_true", help="Local Bangla review build")
    mode.add_argument("--pages", action="store_true", help="Refresh GitHub Pages in docs/")
    args = parser.parse_args()
    if args.preview_bn:
        OUT = ROOT / "build/review"
    build(args.require_try, args.preview_bn)
    if args.pages:
        bt_publish_pages()
    if args.serve:
        print("http://localhost:8000/botam/" + ("bn/" if args.preview_bn else ""), flush=True)
        ThreadingHTTPServer(("localhost", 8000), Preview).serve_forever()
