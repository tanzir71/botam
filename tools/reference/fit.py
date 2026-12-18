# SPDX-License-Identifier: Apache-2.0
"""The answer behind "Check yours" on the Hardware page. The page does the same in a few lines of JavaScript."""
import json
from pathlib import Path

DATA = Path(__file__).resolve().parents[2] / "data/site/fit.json"


def load():
    return json.loads(DATA.read_text(encoding="utf-8"))


def verdict(answers, data):
    """The first rule whose every condition matches. The last rule has no conditions, so there is always one."""
    for rule in data["rules"]:
        if all(answers[q] in allowed for q, allowed in rule["when"].items()):
            return rule


if __name__ == "__main__":
    d = load()
    print(verdict({q["id"]: q["start"] for q in d["questions"]}, d)["title"])
