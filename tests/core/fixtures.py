# SPDX-License-Identifier: Apache-2.0
"""Feed the checked-in JSON fixtures to the native C implementation."""
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]


def bt_cases(name):
    path = ROOT / "tests/fixtures" / (name + ".json")
    return json.loads(path.read_text(encoding="utf-8"))["cases"]


def bt_query(*args):
    return subprocess.check_output([sys.argv[1], *map(str, args)], text=True).splitlines()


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


if __name__ == "__main__":
    bt_test()
