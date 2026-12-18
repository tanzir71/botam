# SPDX-License-Identifier: Apache-2.0
"""Feed the checked-in JSON fixtures to the native C implementation."""
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from sounds import bt_map, bt_tokens, bt_encode


def bt_cases(name):
    path = ROOT / "tests/fixtures" / (name + ".json")
    return json.loads(path.read_text(encoding="utf-8"))["cases"]


def bt_query(*args):
    return subprocess.check_output([sys.argv[1], *map(str, args)], encoding="utf8").splitlines()


def bt_test():
    for case in bt_cases("keys"):
        args = [item for event in case["events"] for item in event]
        result = [line.split() for line in bt_query("keys", *args)]
        assert [[int(t), a, k] for t, a, k in result] == case["want"], (case, result)
    for case in bt_cases("layout"):
        values = list(map(int, bt_query("layout", *case["screen"])[0].split()))
        small, body, rows, one, two, w, h, icon, label, count, clock = values
        result = dict(form="small" if small else "main", body=body, list=rows, row_one=one,
                      row_two=two, tile=[w, h], tile_icon=icon, tile_label=bool(label),
                      home_rows=count, home_clock=clock)
        assert result == case["want"], (case, result)
    colors = json.loads((ROOT / "design/tokens.json").read_text(encoding="utf-8"))["color"]
    for case in bt_cases("theme"):
        result = bt_query("theme", case["ink"][1:], case["mark"][1:])
        if "refused" in case:
            reasons = ["", "ink is too light: focus must stand out in sunlight",
                       "ink looks like the red used for alerts and SOS",
                       "mark does not stand out on ink"]
            assert reasons[int(result[0])] == case["refused"]
        else:
            actual = dict(zip(colors, [line.split() for line in result], strict=True))
            assert actual == case["want"], (case, actual)
    for name in ("keys", "layout", "theme"):
        print(f"{name}: {len(bt_cases(name))} cases passed in C")
    cases = json.loads((ROOT / "tests/fixtures/sky.json").read_text(encoding="utf-8"))
    skies = ["night", "dawn", "morning", "day", "dusk"]
    for case in cases["sun"]:
        result = bt_query("sun", case["lat"], case["lon"], *case["date"], case["utc_offset_h"]*60)
        assert list(map(int, result[0].split())) == case["want"], (case, result)
    for case in cases["sky"]:
        result = bt_query("sky", case["minute"], case["rise"], case["set"])
        sky, progress = map(int, result[0].split())
        assert [skies[sky], None if progress == -1 else progress/1000] == case["want"], case
    for case in cases["colours"]:
        s = case["setting"]
        a, b = s if isinstance(s, list) else (case["set"], case["rise"])
        forced = 1 if case["mode"] == "sleep" or s == "night" else 0 if s == "day" else -1
        assert bt_query("colours", case["minute"], a, b, forced) == [case["want"]], case
    for case in cases["tints"]:
        result = bt_query("tints", case["ink"][1:], case["mark"][1:])
        assert dict(zip(skies, result, strict=True)) == case["want"], (case, result)
    print(f"sky: {sum(map(len, cases.values()))} cases passed in C")
    data = json.loads((ROOT / "tests/fixtures/phonetic.json").read_text(encoding="utf8"))
    tokens = bt_tokens(bt_map("bn"))
    pack = b"".join(bt_encode(w, tokens) for w in data["words"]).hex()
    for kind in ("spell", "choices", "one_press"):
        for case in data[kind]:
            result = bt_query(kind, case.get("latin", case.get("digits")), pack)
            want = [case["spell"]] if kind == "spell" else case.get("choices", case.get("words"))
            assert result == want, (kind, case, result)
        print(f"phonetic {kind}: {len(data[kind])} cases passed in C")


if __name__ == "__main__":
    bt_test()
