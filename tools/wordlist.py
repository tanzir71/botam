# SPDX-License-Identifier: Apache-2.0
"""Build a separately licensed, frequency-ranked Bangla word pack."""
from collections import Counter
import hashlib
import re
import unicodedata
from urllib.request import urlopen
from sounds import ROOT, bt_encode, bt_map, bt_tokens

REV = "cdd980291e6cd9ab0e5b3b78b0fe1d1f64385c23"
URL = f"https://raw.githubusercontent.com/hermitdave/FrequencyWords/{REV}/content/2018/bn/bn_full.txt"
SHA = "480c727b961d0dcf3ee175279ee2f49f9a4840b37b52a97f0e2667c5970350ab"
OUT = ROOT / "build"

# Initial exclusions for common subtitle names, credits and abuse. Review with
# native readers before distribution on phones. Some names are ordinary words.
EXCLUDE = """
জনি জ্যাক জেমস জনসন মাইক মাইকেল স্যাম পিটার ডেভিড রবার্ট চার্লি অ্যালেক্স
রাহুল রাজু রবি টম মেরি সারা হ্যারি জো জিম বব জর্জ স্মিথ জ্যাকসন মারিয়া
ড্যানি লুসি ব্রুস টনি জুলিয়া হেনরি ওয়াল্টার কেট ক্রিস জেন রন বেন লি
বাংলা‌সাব সাবটাইটেল অনুবাদক সম্পাদনায় সাবটাইটেলটি সাবটাইটেলটির
""".split()
ABUSE = "বালছাল খানকি মাদারচোদ চোদ শুয়োর হারামি হারামজাদ শালা চুদি চুদা মাগী বোকাচোদ".split()


def bt_words(src):
    counts = Counter()
    excluded = {unicodedata.normalize("NFC", w) for w in EXCLUDE}
    for line in src.splitlines():
        word, count = line.split()
        word = unicodedata.normalize("NFC", word)
        if not re.fullmatch("[অ-হ][ঁ-ৎ]*", word) or word.endswith("্") or "অা" in word:
            continue
        if word in excluded or any(x in word for x in ABUSE):
            continue
        counts[word] += int(count)
    return [word for word, _ in counts.most_common(20000)]


def bt_wordlist():
    OUT.mkdir(exist_ok=True)
    cache = OUT / "bn_full.txt"
    if cache.exists():
        raw = cache.read_bytes()
    else:
        with urlopen(URL, timeout=45) as src:
            raw = src.read(3000000)
    if hashlib.sha256(raw).hexdigest() != SHA:
        raise ValueError("Unexpected subtitle list checksum")
    if not cache.exists():
        cache.write_bytes(raw)
    words = bt_words(raw.decode("utf8"))
    tokens = bt_tokens(bt_map("bn"))
    pack = b"".join(bt_encode(w, tokens) for w in words)
    if len(words) != 20000 or len(pack) > 120000:
        raise ValueError("Unexpected word count or pack size")
    (OUT / "bn.words").write_bytes(pack)
    credit = f"""Bangla word pack (bn.words)
FrequencyWords by Hermit Dave, Bengali 2018, based on OpenSubtitles.
Source: {URL}
Botam contributors normalized the text, merged spellings, filtered entries,
ranked 20,000 words by count and encoded them with tools/wordlist.py.
Original list and adapted data: Creative Commons Attribution-ShareAlike 4.0
https://creativecommons.org/licenses/by-sa/4.0/
"""
    (OUT / "bn-credit.txt").write_text(credit, encoding="utf8")
    print(f"Bangla: {len(words)} words, {len(pack)} bytes, {hashlib.sha256(pack).hexdigest()}")


if __name__ == "__main__":
    bt_wordlist()
