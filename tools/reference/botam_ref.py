# SPDX-License-Identifier: Apache-2.0
"""Executable reference for Botam's smart logic.

The C core must give the same answers for every case in tests/fixtures.
This file is the specification where prose and code disagree. It favours
clarity over speed and uses only the Python standard library.
"""
import json, re, unicodedata
import bn_phonetic
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BN = str.maketrans("০১২৩৪৫৬৭৮৯", "0123456789")


def load(path):
    return json.loads((ROOT / path).read_text(encoding="utf-8"))


def digits(s):
    return re.sub(r"\D", "", s.translate(BN))


def norm_label(s):
    s = unicodedata.normalize("NFC", s.translate(BN)).casefold()
    return re.sub(r"[^\w\u0980-\u09ff]+", " ", s).strip()


# ---- USSD recipes --------------------------------------------------------
MENU = re.compile(r"^\s*([0-9]{1,2}|[*#])\s*[.):\-]?\s*(\S.*)$")


def parse_menu(text):
    """Lines such as '1 Send Money' or '2. Cash Out' become (key, label)."""
    out = []
    for line in text.translate(BN).splitlines():
        m = MENU.match(line)
        if m and not m.group(2)[0].isdigit():
            out.append((m.group(1), m.group(2).strip()))
    return out


class UssdRun:
    """Drives one recipe. feed() returns one of
    ('reply', text) ('secret', name) ('raw', reason) ('done', text)."""

    def __init__(self, recipe, slots):
        self.r, self.slots, self.i, self.raw = recipe, slots, 0, False

    def feed(self, kind, text):
        if kind in ("failed", "timed_out", "aborted"):
            return ("raw", kind)
        if self.raw:
            return ("done", text) if kind == "final" else ("raw", "manual")
        steps = self.r["steps"]
        plain = text.translate(BN)
        fits = lambda step: any(re.search(p, plain, re.I) for p in step["when"])
        while self.i < len(steps):
            s = steps[self.i]
            # A PIN screen often repeats "Reference: Rent". When the step after an
            # optional one also fits, the later step wins, so a note can never be
            # typed into a PIN prompt.
            later = self.i + 1 < len(steps) and fits(steps[self.i + 1])
            if fits(s) and not (s.get("optional") and later):
                break
            if not s.get("optional"):
                return self._stop("unexpected")
            self.i += 1
        if kind == "final":
            ended = self.i >= len(steps) or steps[self.i].get("finish")
            return ("done", text) if ended else self._stop("closed_early")
        if self.i >= len(steps):
            return self._stop("unexpected")
        s = steps[self.i]
        for name in s.get("echo", []):
            if digits(self.slots[name]) not in digits(plain):
                return self._stop("echo_mismatch")
        self.i += 1
        if "pick" in s:
            wanted = {norm_label(x) for x in s["pick"]}
            hits = [k for k, label in parse_menu(text) if norm_label(label) in wanted]
            return ("reply", hits[0]) if len(hits) == 1 else self._stop("menu_changed")
        if "slot" in s:
            value = self.slots.get(s["slot"], "")
            return ("reply", digits(value) if s.get("digits") else value or s.get("empty", "0"))
        if "secret" in s:
            return ("secret", s["secret"])
        return self._stop("unexpected")

    def _stop(self, why):
        self.raw = True
        return ("raw", why)


# ---- smart dial ----------------------------------------------------------
def key_index(*maps):
    idx = {}
    for m in maps:
        for key, chars in load(m)["keys"].items():
            for c in chars:
                if not c.isspace():
                    idx.setdefault(c.casefold(), key)
    return idx


def word_digits(word, idx):
    return [(i, idx[c]) for i, c in enumerate(word.casefold()) if c in idx]


def bangla_span(word, query, bn, latin):
    """How much of a Bangla word the digits cover, by sound. None if they do not."""
    for end in range(1, len(word) + 1):
        if any(bn_phonetic.keys(r, latin).startswith(query) for r in bn_phonetic.romans(word[:end], bn)):
            while end < len(word) and unicodedata.category(word[end])[0] == "M":
                end += 1                              # never stop inside a joined letter
            return end
    return None


def dial_matches(query, contacts, idx):
    """contacts: dicts with name, number, last (bigger is more recent).
    Returns [(contact, (start, end) or None)] best first. Ranks: first word,
    later word, number contains. Inside a rank, most recent first."""
    found = []
    for c in contacts:
        pos, hit = 0, None
        for n, word in enumerate(c["name"].split()):
            start = c["name"].index(word, pos)
            pos = start + len(word)
            if any("\u0980" <= ch <= "\u09ff" for ch in word):
                end = bangla_span(word, query, bn_phonetic.load(), load("data/keymaps/latin.json"))
                if end:
                    hit = (0 if n == 0 else 1, (start, start + end))
                    break
                continue
            d = word_digits(word, idx)
            if "".join(x for _, x in d).startswith(query) and len(d) >= len(query):
                hit = (0 if n == 0 else 1, (start, start + d[len(query) - 1][0] + 1))
                break
        if hit is None and query in digits(c["number"]):
            hit = (2, None)
        if hit:
            found.append((hit[0], -c.get("last", 0), c["name"], c, hit[1]))
    return [(c, span) for _, _, _, c, span in sorted(found, key=lambda t: t[:3])]


# ---- call and SMS guard --------------------------------------------------
def call_decision(settings, caller):
    """Returns 'ring', 'warn' or 'silence'. Emergency call-backs always ring."""
    if caller.get("emergency") or caller.get("after_emergency_call"):
        return "ring"
    if caller.get("blocked"):
        return "silence"
    if caller.get("in_contacts"):
        return "ring"
    if settings.get("contacts_only"):
        return "silence"
    if not caller.get("number"):
        return "silence" if settings.get("block_hidden") else "warn"
    if settings.get("warn_first") and not caller.get("seen_before"):
        return "warn"
    return "ring"


def sms_flag(rules, sender, text):
    """Returns the id of the first rule that matches, or None."""
    t = unicodedata.normalize("NFC", text).casefold()
    personal = any(re.fullmatch(p, sender) for p in rules["personal_number"])
    facts = {
        "from_personal": personal,
        "from_official": sender.casefold() in {s.casefold() for s in rules["official_senders"]},
        "names_brand": any(w.casefold() in t for w in rules["brands"]),
        "asks_secret": any(re.search(p, t) for p in rules["asks_secret"]),
        "has_link": bool(re.search(r"https?://|www\.|\b[a-z0-9-]+\.(?:com|net|xyz|top|info|link|ly)\b", t)),
        "urgent": any(w.casefold() in t for w in rules["urgent"]),
        "says_credit": any(re.search(p, t) for p in rules["says_credit"]),
    }
    for rule in rules["rules"]:
        if all(facts[k] == v for k, v in rule["if"].items()):
            return rule["id"]
    return None


# ---- ledger --------------------------------------------------------------
def ledger_entry(pack, sender, text):
    if sender.casefold() not in {s.casefold() for s in pack["senders"]}:
        return None
    for p in pack["patterns"]:
        m = re.search(p["regex"], text.translate(BN), re.I | re.S)
        if m:
            g = m.groupdict()
            money = lambda v: None if v is None else round(float(v.replace(",", "")) * 100)
            return {"pattern": p["id"], "direction": p["direction"], "amount": money(g.get("amount")),
                    "party": (g.get("party") or "").strip() or None, "fee": money(g.get("fee")),
                    "balance": money(g.get("balance")), "txid": g.get("txid")}
    return None


# ---- keys ----------------------------------------------------------------
def key_actions(events, timing):
    """events: [(ms, 'down'|'up', key)]. Returns [(ms, action, key)].
    press on up before hold_ms; hold once at hold_ms; arrows repeat; 5 gives sos."""
    out, arrows = [], {"up", "down", "left", "right"}
    downs = {}
    for ms, what, key in events:
        if what == "down":
            downs.setdefault(key, ms)
            continue
        start = downs.pop(key, None)
        if start is None:
            continue
        held = ms - start
        if key in arrows:
            out.append((start, "press", key))
            t = start + timing["repeat_first_ms"]
            while t < ms:
                out.append((t, "repeat", key))
                t += timing["repeat_next_ms"]
        elif held < timing["hold_ms"]:
            out.append((ms, "press", key))
        else:
            out.append((start + timing["hold_ms"], "hold", key))
            if key == "5" and held >= timing["sos_hold_ms"]:
                out.append((start + timing["sos_hold_ms"], "sos", key))
    return sorted(out)


# ---- layout for any screen -----------------------------------------------
def fit_row(height, row):
    """Nearest row height, within 3 px, that leaves part of the next row showing."""
    for d in (0, 1, -1, 2, -2, 3, -3):
        cut = (height % (row + d)) / (row + d)
        if 0.30 <= cut <= 0.86:
            return row + d
    return row


def layout(tokens, w, h):
    """Every size Botam needs for a w by h screen. 240x320 and 128x160 give the
    designed screens; other sizes follow the same rules."""
    if not (128 <= w <= 320 and 128 <= h <= 400):
        raise ValueError("screen is outside 128 to 320 by 128 to 400")
    form = "main" if w >= 220 and h >= 220 else "small"
    t = tokens["layout_240x320" if form == "main" else "layout_128x160"]
    body = h - t["status"] - t["softkey"]
    listing = body - t["title"]
    tile = [w // 3, body // 3]
    rows = min(4, (body - t["home_clock_min"]) // t["row_one"])
    return {"form": form, "body": body, "list": listing,
            "row_one": fit_row(listing, t["row_one"]), "row_two": fit_row(listing, t["row_two"]),
            "tile": tile, "tile_icon": t["icon_tile"] if tile[1] >= (74 if form == "main" else 34) else t["icon_tile"] - 6,
            "tile_label": tile[1] >= (58 if form == "main" else 54),
            "home_rows": rows, "home_clock": body - rows * t["row_one"]}


# ---- maker theme ---------------------------------------------------------
def _rgb(h):
    return [int(h[i:i + 2], 16) for i in (1, 3, 5)]


def _hex(v):
    return "#" + "".join(f"{round(c):02X}" for c in v)


def mix(a, b, t):
    """t parts of b into a, 0 to 1, in plain sRGB."""
    return _hex([x + (y - x) * t for x, y in zip(_rgb(a), _rgb(b))])


def luminance(h):
    v = [c / 255 for c in _rgb(h)]
    v = [c / 12.92 if c <= 0.03928 else ((c + 0.055) / 1.055) ** 2.4 for c in v]
    return 0.2126 * v[0] + 0.7152 * v[1] + 0.0722 * v[2]


def contrast(a, b):
    hi, lo = sorted((luminance(a), luminance(b)), reverse=True)
    return (hi + 0.05) / (lo + 0.05)


def _until(a, b, grounds, want):
    """The smallest mix of b into a that reads on every ground."""
    for i in range(0, 101, 2):
        c = mix(a, b, i / 100)
        if all(contrast(c, g) >= want for g in grounds):
            return c
    return b


def theme(ink, mark):
    """A full colour set from a maker's two colours. Raises ValueError with the
    reason when the pair would be hard to read."""
    W, K = "#FFFFFF", "#000000"
    if contrast(ink, W) < 10:
        raise ValueError("ink is too light: focus must stand out in sunlight")
    r, g, b = _rgb(ink)
    if r > 60 and r > 1.6 * max(g, b):
        raise ValueError("ink looks like the red used for alerts and SOS")
    if contrast(mark, ink) < 4.5:
        raise ValueError("mark does not stand out on ink")
    deep, lift = mix(ink, K, 0.45), mix(ink, W, 0.12)
    raised, notice = mix(W, ink, 0.08), mix(W, mark, 0.22)
    soft_day, soft_night = _until(W, ink, [W, raised], 5), _until(ink, W, [deep, ink], 5)
    return {"bg/screen": [W, deep], "bg/raised": [raised, ink], "bg/focus": [ink, W], "bg/stage": [ink, ink],
            "bg/notice": [notice, lift], "bg/danger": ["#B81D24", "#B81D24"], "text/primary": [ink, W],
            "text/secondary": [soft_day, soft_night], "text/on-focus": [W, deep],
            "text/on-focus-soft": [_until(ink, W, [ink], 5), soft_day], "text/on-stage": [W, W],
            "accent/mark": [mark, mark], "accent/on-focus": [mark, ink], "state/in": ["#0A7A3D", _until("#3CC47C", W, [deep, ink], 4.5)],
            "state/out": ["#B81D24", _until("#FF7A78", W, [deep, ink], 4.5)], "line/hair": [mix(W, ink, 0.18), lift]}
