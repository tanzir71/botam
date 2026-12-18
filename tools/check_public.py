#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Looks for things that must never be in a public repository. Run before every push: python3 tools/check_public.py
With --staged it reads only what git is about to commit."""
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.dont_write_bytecode = True
if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")

SKIP = {".git", "build", "node_modules", "_to_delete", "__pycache__", "third_party"}
NAMES = re.compile(r"(\.(bin|pac|elf|hex|img|pem|p12|pfx|jks|keystore)$)|(^\.env)|(^id_(rsa|ed25519))|pinmap|keymap\.bin", re.I)
TEXT = {
    "private key": re.compile(r"-----BEGIN [A-Z ]*PRIVATE KEY-----"),
    "access token": re.compile(r"\b(gh[pousr]_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{30,}|sk-[A-Za-z0-9_-]{20,}|AKIA[0-9A-Z]{16}|AIza[0-9A-Za-z_-]{30,}|xox[abprs]-[A-Za-z0-9-]{10,}|hf_[A-Za-z0-9]{30,})\b"),
    "email address": re.compile(r"\b[A-Za-z0-9._%+-]+@(?!example\.|users\.noreply\.github\.com)[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}\b"),
    "folder on someone's computer": re.compile(r"([A-Za-z]:\\+Users\\+(?!name\b|you\b)[\w.-]+)|(/(home|Users)/(?!name\b|you\b|runner\b|claude\b)[a-z][\w.-]+/)"),
    "IMEI": re.compile(r"(?<![\d.])\d{15}(?!\d)"),
}
OK_EMAIL = re.compile(r"^(git@github\.com|actions/|.*@v\d)", re.I)
OK_FILES = {"tools/check_public.py"}


def luhn(s):
    """True for a number whose last digit is right, as in every real IMEI."""
    return sum(x if i % 2 == 0 else sum(divmod(x * 2, 10)) for i, x in enumerate(int(c) for c in s)) % 10 == 0


def files():
    if "--staged" in sys.argv:
        out = subprocess.run(["git", "diff", "--cached", "--name-only", "--diff-filter=ACMR", "-z"], cwd=ROOT, capture_output=True, text=True, encoding="utf-8").stdout
        return [ROOT / f for f in out.split("\0") if f]
    if (ROOT / ".git").exists():
        out = subprocess.run(["git", "ls-files", "-co", "--exclude-standard", "-z"], cwd=ROOT, capture_output=True, text=True, encoding="utf-8").stdout
        return [ROOT / f for f in out.split("\0") if f]
    return [p for p in ROOT.rglob("*") if p.is_file()]


bad, seen = [], 0
in_git = (ROOT / ".git").exists()
for p in files():
    rel = p.relative_to(ROOT)
    # A forced git add can put a private dump in an otherwise ignored directory.
    skipped = SKIP.intersection(rel.parts)
    if (in_git or not skipped) and NAMES.search(p.name):
        bad.append(f"{rel}: this kind of file is never published")
    if skipped or not p.is_file():
        continue
    seen += 1
    if p.stat().st_size > 5_000_000:
        bad.append(f"{rel}: {p.stat().st_size // 1_000_000} MB, too big for the repository")
    if rel.as_posix() in OK_FILES:
        continue
    try:
        text = p.read_text(encoding="utf-8")
    except (UnicodeDecodeError, OSError):
        continue
    for what, rx in TEXT.items():
        for m in rx.finditer(text):
            if what == "email address" and OK_EMAIL.search(m.group(0)):
                continue
            if what == "IMEI" and not luhn(m.group(0)):
                continue
            bad.append(f"{rel}:{text.count(chr(10), 0, m.start()) + 1}: {what}")
for b in bad:
    print("STOP", b)
print(f"{seen} files read, {len(bad)} problems")
sys.exit(1 if bad else 0)
