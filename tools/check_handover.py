#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Checks the contracts. Run before and after every task: python3 tools/check_handover.py
Needs Python 3.9+. Uses jsonschema and a C compiler when they are installed."""
import json, re, shutil, subprocess, sys, tempfile, random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.dont_write_bytecode = True
sys.path.insert(0, str(ROOT / "tools/reference"))
import botam_ref as ref
import bn_phonetic as bn
import routines as rt
import fit

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")  # Windows consoles

fails, count, skipped = [], 0, []


def check(ok, what):
    global count
    count += 1
    if not ok:
        fails.append(what)


def jload(p):
    return json.loads((ROOT / p).read_text(encoding="utf-8"))


# every JSON file parses
for p in ROOT.rglob("*.json"):
    if not {"node_modules", "build", ".git", "_to_delete"} & set(p.parts):
        try:
            json.loads(p.read_text(encoding="utf-8")); check(True, "")
        except Exception as e:
            check(False, f"{p.relative_to(ROOT)}: {e}")

# schemas
try:
    import jsonschema
    if not hasattr(jsonschema, "Draft202012Validator"):
        raise ImportError("too old")
    for r in [r for p in sorted((ROOT / "data/money").glob("*/*.json")) for r in json.loads(p.read_text(encoding="utf-8"))]:
        e = list(jsonschema.Draft202012Validator(jload("data/money/schema.json")).iter_errors(r))
        check(not e, f"recipe {r['id']}: {[x.message for x in e]}")
    for p in sorted((ROOT / "data/devices").glob("*.json")):
        if p.name != "schema.json":
            e = list(jsonschema.Draft202012Validator(jload("data/devices/schema.json")).iter_errors(jload(p)))
            check(not e, f"device {p.name}: {[x.message for x in e]}")
except ImportError:
    skipped.append("schema checks (pip install -U jsonschema, 4.0 or later)")

# fixtures against the reference
recipes = {r["id"]: r for p in (ROOT / "data/money").glob("*/*.json") for r in json.loads(p.read_text(encoding="utf-8"))}
for c in jload("tests/fixtures/ussd.json")["cases"]:
    run = ref.UssdRun(recipes[c["recipe"]], c["slots"])
    for n, (kind, text, want) in enumerate(c["turns"]):
        got = list(run.feed(kind, text))
        check(got[:len(want)] == want, f"ussd '{c['name']}' turn {n + 1}: want {want}, got {got}")
f = jload("tests/fixtures/dial.json"); idx = ref.key_index(*f["keymaps"])
for c in f["cases"]:
    got = ref.dial_matches(c["query"], f["contacts"], idx)
    check([x["name"] for x, _ in got] == c["names"] and [list(s) if s else None for _, s in got] == c["spans"], f"dial {c['query']}: got {[(x['name'], s) for x, s in got]}")
for c in jload("tests/fixtures/call_guard.json")["cases"]:
    got = ref.call_decision(c["settings"], c["caller"]); check(got == c["want"], f"call guard '{c['name']}': {got}")
f = jload("tests/fixtures/sms_guard.json"); rules = jload(f["rules"])
for c in f["cases"]:
    got = ref.sms_flag(rules, c["from"], c["text"]); check(got == c["want"], f"sms guard '{c['text'][:40]}': {got}")
f = jload("tests/fixtures/ledger.json"); pack = jload(f["pack"])
for c in f["cases"]:
    got = ref.ledger_entry(pack, c["from"], c["text"]); check(got == c["want"], f"ledger '{c['text'][:40]}': {got}")
tokens = jload("design/tokens.json")

# typing by sound
f, m, latin = jload("tests/fixtures/phonetic.json"), bn.load(), jload("data/keymaps/latin.json")
for c in f["spell"]:
    got = bn.spell(c["latin"], m); check(got == c["spell"], f"spell {c['latin']}: {got}")
for c in f["choices"]:
    got = bn.choices(c["latin"], m, f["words"]); check(got == c["choices"], f"choices {c['latin']}: {got}")
for c in f["one_press"]:
    got = bn.one_press(c["digits"], m, latin, f["words"]); check(got == c["words"], f"one press {c['digits']}: {got}")

# modes, routines, next steps
modes, routines = jload("data/modes.json")["modes"], jload("data/routines.json")["routines"]
icons = {p.stem for p in (ROOT / "design/icons").glob("*.svg")}
for x in modes:
    check(x["id"] == "ring" or bool(x.get("ends")), f"mode {x['id']} never ends")
    check(x["icon"] in icons, f"mode {x['id']}: no icon {x['icon']}")
    check(not x.get("reply") or set(x["reply"]) >= {"en", "bn"}, f"mode {x['id']}: reply text is missing a language")
for x in routines:
    why = rt.routine_problem(x)
    check(why in (None, "pick a person first"), f"routine {x['id']}: {why}")
    check(x["on"] is False, f"routine {x['id']} is on before the person chose it")
    check(x["icon"] in icons, f"routine {x['id']}: no icon {x['icon']}")
    for a in x["do"]:
        check(a["type"] != "mode" or a["mode"] in {y["id"] for y in modes}, f"routine {x['id']}: no mode {a.get('mode')}")
for x in jload("data/next_steps.json")["steps"]:
    check(1 <= len(x["offer"]) <= 3, f"next step after {x['after']}: offer one to three")
f = jload("tests/fixtures/routines.json")
fixed = [{**x, **({"reply": x["reply"]["en"]} if "reply" in x else {})} for x in modes]
for c in f["phone"]:
    rs = json.loads(json.dumps(routines).replace("pick_a_person", "01711000245"))
    phone = rt.Phone(fixed, [dict(x, on=x["id"] in c["on"]) for x in rs], c["paused"])
    for n, st in enumerate(c["steps"]):
        got = json.loads(json.dumps(phone.feed(st["at"], st["event"])))
        check(got == st["want"], f"routines '{c['name']}' step {n + 1}: {got}")
for c in f["cannot_save"]:
    got = rt.routine_problem(c["routine"]); check(got == c["why"], f"routine problem: want {c['why']}, got {got}")
for c in f["rings"]:
    got = list(rt.rings({x["id"]: x for x in modes}[c["mode"]], c["caller"], c["now"], c["calls"], c["emergency_at"]))
    check(got == c["want"], f"rings {c['mode']} '{c['name']}': {got}")
for c in f["fill"]:
    check(rt.fill(c["text"], c["end"]) == c["want"], f"fill '{c['text']}'")

# the sun and the sky clock
f, by_id = jload("tests/fixtures/sky.json"), {x["id"]: x for x in modes}
for c in f["sun"]:
    got = list(rt.sun(c["lat"], c["lon"], *c["date"], c["utc_offset_h"])); check(got == c["want"], f"sun {c['place']} {c['date']}: {got}")
for c in f["sky"]:
    got = list(rt.sky(c["minute"], c["rise"], c["set"])); check(got == c["want"], f"sky at {c['minute']}: {got}")
for c in f["colours"]:
    got = rt.colours(c["setting"], c["minute"], c["rise"], c["set"], by_id.get(c["mode"])); check(got == c["want"], f"colours at {c['minute']}: {got}")
for c in f["tints"]:
    check(rt.sky_colours(c["ink"], c["mark"], ref) == c["want"], f"sky colours for {c['ink']}")
check(tokens["sky"] == rt.sky_colours("#07323B", "#FFB000", ref), "design tokens: sky colours differ from the rule")
for c in jload("tests/fixtures/keys.json")["cases"]:
    got = [list(x) for x in ref.key_actions(c["events"], tokens["timing"])]; check(got == c["want"], f"keys '{c['name']}': {got}")

# layout: designed screens come out exactly as designed, others stay usable
for c in jload("tests/fixtures/layout.json")["cases"]:
    got = ref.layout(tokens, *c["screen"]); check(got == c["want"], f"layout {c['screen']}: {got}")
for w in range(128, 321, 8):
    for h in range(128, 401, 8):
        g = ref.layout(tokens, w, h)
        check(g["home_rows"] >= 1 and g["tile"][1] >= 30 and g["list"] // g["row_two"] >= 2, f"layout {w}x{h} is too tight: {g}")


def theme_reads(colors, what):
    for m in (0, 1):
        for fg, bg in READS:
            v = ref.contrast(colors[fg][m], colors[bg][m]); check(v >= 4.5, f"{what} {'day night'.split()[m]} {fg} on {bg}: {v:.2f}")


READS = [("text/primary", "bg/screen"), ("text/primary", "bg/raised"), ("text/primary", "bg/notice"), ("text/secondary", "bg/screen"),
         ("text/secondary", "bg/raised"), ("text/on-focus", "bg/focus"), ("text/on-focus-soft", "bg/focus"), ("accent/on-focus", "bg/focus"),
         ("text/on-stage", "bg/stage"), ("text/on-stage", "bg/danger"), ("state/in", "bg/screen"), ("state/in", "bg/raised"), ("state/out", "bg/screen"), ("state/out", "bg/raised")]
for c in jload("tests/fixtures/theme.json")["cases"]:
    try:
        got = ref.theme(c["ink"], c["mark"]); check(got == c.get("want"), f"theme {c['ink']} {c['mark']}: not the expected colours"); theme_reads(got, c["ink"])
    except ValueError as e:
        check(str(e) == c.get("refused"), f"theme {c['ink']} {c['mark']}: {e}")

# any pair the theme accepts must be readable: 400 pairs, the same ones every run
rnd, worst = random.Random(1), 99.0
for _ in range(400):
    ink, mark = "#%02X%02X%02X" % tuple(rnd.randrange(90) for _ in range(3)), "#%06X" % rnd.randrange(1 << 24)
    try:
        got = ref.theme(ink, mark)
    except ValueError:
        continue
    worst = min([worst] + [ref.contrast(got[f][m], got[b][m]) for f, b in READS for m in (0, 1)])
check(worst >= 4.5, f"theme accepted a pair that reads at only {worst:.2f}")

# colour pairs a person can pick
for x in jload("data/themes.json")["themes"]:
    try:
        theme_reads(ref.theme(x["ink"], x["mark"]), f"colours {x['id']}")
        low = min(ref.contrast("#FFFFFF", c) for c in rt.sky_colours(x["ink"], x["mark"], ref).values())
        check(low >= 7, f"colours {x['id']}: white on the sky clock reads at only {low:.2f}")
    except ValueError as e:
        check(False, f"colours {x['id']}: {e}")

# product files: one per phone a maker ships
for p in sorted((ROOT / "products").glob("*/product.json")):
    d, where = json.loads(p.read_text(encoding="utf-8")), p.parent.name
    if "jsonschema" in sys.modules and hasattr(sys.modules["jsonschema"], "Draft202012Validator"):
        e = list(sys.modules["jsonschema"].Draft202012Validator(jload("products/schema.json")).iter_errors(d))
        check(not e, f"product {where}: {[x.message for x in e]}")
    check(d["id"] == where, f"product {where}: id and folder differ")
    check((ROOT / f"data/devices/{d['device']}.json").exists(), f"product {where}: no device file {d['device']}")
    check((p.parent / d["logo"]).exists(), f"product {where}: logo is missing")
    check(d["default_language"] in d["languages"], f"product {where}: default language is not in languages")
    for l in d["languages"]:
        check((ROOT / f"data/strings/{l}.json").exists(), f"product {where}: no strings for {l}")
    try:
        theme_reads(ref.theme(d["theme"]["ink"], d["theme"]["mark"]), f"product {where}")
    except ValueError as e:
        check(False, f"product {where}: {e}")

# licences: the texts are here and every source file says which one it is under
for f in ("LICENSE", "NOTICE", "LICENSES/Apache-2.0.txt", "LICENSES/CC-BY-4.0.txt", "LICENSES/MIT.txt", "LICENSES/OFL-1.1.txt"):
    check((ROOT / f).exists(), f"missing {f}")
for p in [q for d in ("core", "ports", "tests", "tools", "lens", "web", "spike") for q in (ROOT / d).rglob("*") if q.suffix in {".c", ".h", ".cc", ".py", ".js", ".go"}]:
    if not {"third_party", "node_modules", "build"} & set(p.parts):
        check("SPDX-License-Identifier:" in p.read_text(encoding="utf-8", errors="replace")[:400], f"{p.relative_to(ROOT)} has no SPDX line")

# strings: same keys, same placeholders; every guard reason exists
en, langs = jload("data/strings/en.json")["strings"], sorted((ROOT / "data/strings").glob("*.json"))
for p in langs:
    s = jload(p)["strings"]
    check(set(s) == set(en), f"{p.name}: keys differ {set(s) ^ set(en)}")
    for k in set(s) & set(en):
        check(set(re.findall(r"{\w+}", s[k])) == set(re.findall(r"{\w+}", en[k])), f"{p.name} {k}: placeholders differ")
for p in sorted((ROOT / "data/strings/draft").glob("*.json")):
    d = json.loads(p.read_text(encoding="utf-8")); s = d["strings"]
    check(d["lang"] == p.stem and d["direction"] in ("ltr", "rtl") and "draft" in d["status"], f"draft {p.name}: header")
    check(not (ROOT / f"data/strings/{p.name}").exists(), f"draft {p.name} is also in data/strings/")
    for k, t in s.items():
        base = en.get(k) or en.get(k.removesuffix("_short"))
        check(base is not None, f"draft {p.name}: unknown key {k}")
        if base:
            check(set(re.findall(r"{\w+}", t)) == set(re.findall(r"{\w+}", base)), f"draft {p.name} {k}: placeholders differ")
for r in rules["rules"]:
    check(r["reason"] in en, f"missing string {r['reason']}")

# contrast of the default colours, normal text 4.5 to 1
theme_reads({k: [v["day"], v["night"]] for k, v in tokens["color"].items()}, "default")

# tasks: unique ids, known needs, no circles. Days: every card has one day, and its needs come no later
ID = r"[TW]\d{2,3}"
tasks = {}
for p in sorted((ROOT / "tasks").glob("*.md")):
    for m in re.finditer(rf"^## ({ID}) .*?\n(.*?)(?=^## {ID} |\Z)", p.read_text(encoding="utf-8"), re.M | re.S):
        check(m.group(1) not in tasks, f"duplicate task {m.group(1)}")
        dep = re.search(r"^Needs: (.*)$", m.group(2), re.M); check(bool(dep), f"{m.group(1)} has no Needs line")
        check("Done when" in m.group(2), f"{m.group(1)} has no Done when")
        tasks[m.group(1)] = re.findall(ID, dep.group(1)) if dep else []
day_of = {}
for p in sorted((ROOT / "days").glob("day-*.md")):
    n, t = int(p.stem[4:]), p.read_text(encoding="utf-8")
    row = re.search(r"^\| Cards \| (.*) \|$", t, re.M); check(bool(row), f"{p.name} has no Cards row")
    for part in ("## Order", "## Light checks", "## Not today", "## If time runs short", "## End of the day"):
        check(part in t, f"{p.name} has no '{part}'")
    for c in re.findall(ID, row.group(1)) if row else []:
        check(c in tasks, f"{p.name} names {c}, which has no card"); check(c not in day_of, f"{c} is on two days")
        check(f"**{c}.**" in t, f"{p.name} lists {c} and gives it no step")
        day_of[c] = (n, len(day_of))
for t, ds in tasks.items():
    check(t in day_of, f"{t} is on no day")
    for d in ds:
        check(d in tasks, f"{t} needs {d}, which has no card")
        check(day_of.get(d, (99,)) <= day_of.get(t, (0,)), f"{t} needs {d}, which comes later in the plan")

# website data: every picture, place, form and file it names is here, and it claims one place on the road
site = {p.stem: json.loads(p.read_text(encoding="utf-8")) for p in (ROOT / "data/site").glob("*.json")}
shots, photos = ROOT / "design/site/screens-2x", ROOT / "design/site/photos"


def walk(o, key=""):
    if isinstance(o, dict):
        for k, v in o.items():
            yield from walk(v, k)
    elif isinstance(o, list):
        for v in o:
            yield from walk(v, key)
    elif isinstance(o, str):
        yield key, o


places = {v["to"] for v in site["site"]["pages"].values()}
ids = {c["id"] for c in site["overview"]["chapters"]} | {"check", "chips", "help"}
for name, data in site.items():
    for k, v in walk(data):
        if k in ("screen", "screens", "hero_phones", "picture") and not v.endswith(".png"):
            check((shots / f"{v}.png").exists(), f"data/site/{name}.json: no screen {v}")
        if k in ("photo", "photo_phone"):
            check((photos / v.replace(".jpg", ".webp")).exists(), f"data/site/{name}.json: no photo {v}")
        if v.startswith("repo:") and k not in site["site"]["links"] and v != "repo:PATH":
            path, _, fragment = v[5:].partition("#")
            source = ROOT / path
            check(source.exists(), f"data/site/{name}.json: {v} is not in the repository")
            if fragment and source.is_file():
                headings = re.findall(r"^#+ (.+)$", source.read_text(encoding="utf-8"), re.M)
                anchors = {re.sub(r"[^\w -]", "", h.lower()).replace(" ", "-") for h in headings}
                check(fragment in anchors, f"data/site/{name}.json: no such heading: {v}")
        if v.startswith("issue:") and v not in ("issue:choose", "issue:NAME"):
            check((ROOT / f".github/ISSUE_TEMPLATE/{v[6:]}.yml").exists(), f"data/site/{name}.json: no form {v}")
        if v.startswith("#") and re.fullmatch(r"#[a-z-]+", v):
            check(v[1:] in ids, f"data/site/{name}.json: {v} is no place on a page")
        if k in ("action", "actions", "link", "to") and re.fullmatch(r"[a-z]+/(#[a-z]+)?", v):
            check(v.split("#")[0] in places | {"bn/"}, f"data/site/{name}.json: no page {v}")
for c in site["overview"]["chapters"]:
    check(bool(c["heading"] and c["line"]), f"chapter {c['id']} has no heading or line")
status = site["status"]
stop_ids = [s["id"] for s in status["stops"]]
check(len(stop_ids) == len(set(stop_ids)), "status.json: duplicate stop ID")
check(status.get("here") in stop_ids, "status.json: here must name an existing stop")
check(all(status["labels"].get(k) for k in ("done", "here", "next", "later")),
      "status.json: missing progress label")
check(all(0 <= g["count"] <= g["of"] for g in site["status"]["goals"]), "status.json: a goal is past its end")
for page in ("overview", "hardware", "port", "road", "try"):
    check((ROOT / f"design/site/link-previews/{page}.png").exists(), f"no link preview for {page}")
    for w in ("desktop", "phone"):
        check((ROOT / f"design/site/measure/{page}-{w}.txt").exists(), f"no measurements for {page} {w}")

# "Check yours": every combination, and no rule that can never be reached
f, fit_data, reached = jload("tests/fixtures/fit.json"), fit.load(), set()
for c in f["cases"]:
    got = fit.verdict(dict(zip(f["order"], c)), fit_data)["id"]; reached.add(got); check(got == c[-1], f"fit {c[:-1]}: {got}")
total = 1
for q in fit_data["questions"]:
    total *= len(q["options"]); check(q["start"] in [o[0] for o in q["options"]], f"fit: {q['id']} starts on nothing")
check(len(f["cases"]) == total, "fit.json does not hold every combination")
check(reached == {r["id"] for r in fit_data["rules"]}, "fit: a rule can never be reached")

for p in [*ROOT.glob("*.md"), *(ROOT / "docs").glob("*.md"), *(ROOT / "tasks").glob("*.md"), *(ROOT / "days").glob("*.md"), *(ROOT / "design/site").rglob("*.md")]:
    for link in re.findall(r"\]\((?!https?:|#|mailto:)([^)#]+)", p.read_text(encoding="utf-8")):
        check((p.parent / link).exists(), f"{p.relative_to(ROOT)} links to missing {link}")

# port contract compiles
cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
if cc:
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "t.c"; src.write_text('#include "botam/port.h"\nint main(void){bt_port p={.abi=BT_PORT_ABI};return (int)p.device.caps;}\n')
        r = subprocess.run([cc, "-std=c11", "-Wall", "-Wextra", "-Werror", f"-I{ROOT}/core/include", "-c", str(src), "-o", str(Path(d) / "t.o")], capture_output=True, text=True)
        check(r.returncode == 0, "port.h does not compile:\n" + r.stderr)
    with tempfile.TemporaryDirectory() as d:
        exe = str(Path(d) / "porttest")
        src = [str(x) for x in [*sorted((ROOT / "ports/template").glob("*.c")), *sorted((ROOT / "tests/port").glob("*.c"))]]
        r = subprocess.run([cc, "-std=c11", "-Wall", "-Wextra", "-Werror", f"-I{ROOT}/core/include", *src, "-o", exe], capture_output=True, text=True)
        check(r.returncode == 0, "port template or port tests do not compile:\n" + r.stderr)
        if r.returncode == 0:
            r = subprocess.run([exe], capture_output=True, text=True); check(r.returncode == 0, "port tests failed:\n" + r.stdout)
else:
    skipped.append("port.h, template and port tests (no C compiler on PATH)")

for s in skipped: print("skipped:", s)
for f_ in fails: print("FAIL", f_)
print(f"{count - len(fails)} of {count} checks passed, {len(tasks)} tasks on {len({n for n, _ in day_of.values()})} days")
sys.exit(1 if fails else 0)
