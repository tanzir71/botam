# SPDX-License-Identifier: Apache-2.0
"""Check a milestone change in memory without changing the published stop."""
import json
from pathlib import Path
import runpy
from xml.etree import ElementTree

ROOT = Path(__file__).resolve().parents[2]


def bt_test_status():
    page = runpy.run_path(str(ROOT / "site/build.py"))["Page"]
    status = json.loads((ROOT / "data/site/status.json").read_text(encoding="utf-8"))
    pages = ["overview", "road"]
    for here, title, following in [
        ("website", "Website", "In your browser"),
        ("browser", "In your browser", "In your hand"),
        ("hand", "In your hand", "First call"),
        ("sale", "On sale", None),
    ]:
        status["here"] = here
        track, _, body = page("road", pages, status).road()
        sun = ElementTree.fromstring(track).findall('./div[@aria-current="step"]')
        assert len(sun) == 1 and sun[0].text == title and sun[0].get("class") == "here"
        table = ElementTree.fromstring(body.partition("</section>")[0] + "</section>")
        today = {row[0].text: row[-1].text for row in table.findall(".//tbody/tr")}
        overview = ElementTree.fromstring(page("overview", pages, status).overview_status())
        assert title in overview.findtext("./div/p")
        facts = {el[0].text: el[1].text for el in overview.findall(".//div[h3]")}
        assert len(facts) == 4
        for display in (today, facts):
            if here == "hand":
                assert display[title] == "Done · Untested on hardware"
                assert display["In your browser"] == "Done"
            else:
                assert [k for k, v in display.items() if v == "You are here"] == [title]
            expected = [following] if following else []
            assert [k for k, v in display.items() if v == "Next"] == expected
            if here == "browser":
                assert display["Website"] == "Done"
        print(f"here={here}: sun, Today and Overview agree on {title}; next={following}")


def bt_test_menu():
    build = runpy.run_path(str(ROOT / "site/build.py"))
    status = build["read"](ROOT / "data/site/status.json")
    public = build["read"](ROOT / "data/site/try.json")["open"]
    pages = build["bt_pages"]()
    bn = build["read"](ROOT / "data/site/bn.json")
    assert ("try" in pages) == public
    for key in pages:
        page = build["Page"](key, pages, status)
        target = page.meta["to"]
        assert (f'href="{page.relative}bn/{target}"' in page.header()) == build["bt_bangla_open"]()
        translated = build["Page"](key, pages, status, bn)
        assert f'href="{translated.base}{target}"' in translated.header()
        link = f'href="{page.url("try/")}"'
        for html in (page.header(), page.footer()):
            assert (link in html) == public, key
    print(f"Try it in header and footer: {public} on {len(pages)} pages")


if __name__ == "__main__":
    bt_test_status()
    bt_test_menu()
