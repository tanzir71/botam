# SPDX-License-Identifier: Apache-2.0
"""Modes, routines, sky colours and next steps, as runnable code.

A mode changes how the phone rings and looks, and always knows when it ends.
A routine is one sentence: when this happens, do that. One trigger, up to three
actions. A routine never starts another routine.
Data: data/modes.json, data/routines.json, data/next_steps.json."""
import math
import re

TRIGGERS = ("time", "sun", "prayer", "alarm_stopped", "missed_call", "sms_from", "charger_off", "battery_below", "charger_on",
            "key_held")
ACTIONS = ("mode", "text", "torch", "read_aloud", "remind", "radio", "sound", "ring_loud", "save_battery", "colours")
REMOTE = {"missed_call", "sms_from"}                  # someone else can cause these
REMOTE_MAY = {"text", "ring_loud", "read_aloud", "remind"}
LASTING = {"mode", "torch", "radio", "colours", "save_battery"}   # these need an end
LOUDNESS = {"nobody": 0, "favourites": 1, "contacts": 2, "everyone": 3}
NO_ALARM_S = 8 * 3600        # "until my alarm" with no alarm set
REPEAT_S = 5 * 60            # same person twice in this time rings through, if the first was a full ring
SHORT_RING_S = 10            # a shorter missed call is a signal, not a question
REPLY_GAP_S = 2 * 3600       # one automatic text to one person in this time
REPLY_DAY = 10               # automatic texts in one day
EMERGENCY_S = 3600           # after an emergency call everything rings


def routine_problem(r):
    """Why a routine cannot be saved, or None."""
    if not 1 <= len(r["do"]) <= 3:
        return "one to three actions"
    if r["when"]["type"] not in TRIGGERS:
        return "unknown trigger"
    if r["when"]["type"] == "sms_from" and (r["when"].get("from") in (None, "anyone") or not r["when"].get("word")):
        return "say who and which word"
    for a in r["do"]:
        if r["when"]["type"] in REMOTE and a["type"] not in REMOTE_MAY:
            return "a call or text from someone else cannot do that"
        if a["type"] in LASTING and not a.get("until"):
            return "say when it stops"
        if a["type"] == "text" and not a.get("to"):
            return "say who gets the text"
        if a["type"] == "text" and a["to"] == "pick_a_person":
            return "pick a person first"
        if a["type"] == "record":
            return "recording only starts by hand"
        if a["type"] not in ACTIONS:
            return "unknown action"
    return None


def fill(text, clock_end):
    """{end} becomes the time the mode ends, so the caller knows when to expect a call."""
    return text.replace("{end}", clock_end) if clock_end else re.sub(r"[^.।!?]*\{end\}[^.।!?]*[.।!?]?\s*", "", text).strip()


def rings(mode, caller, now, calls=(), emergency_at=None):
    """Does an incoming call make a sound? Alarms, alerts and SOS never ask.
    calls: earlier calls as (number, when, seconds it rang)."""
    if emergency_at is not None and now - emergency_at < EMERGENCY_S:
        return True, "after an emergency call"
    who = mode.get("who", "everyone")
    if mode.get("sound") in ("ring", "loud") and who == "everyone":
        return True, "mode"
    if caller.get("number") and any(n == caller["number"] and 0 <= now - t <= REPEAT_S and rang >= SHORT_RING_S for n, t, rang in calls) and mode.get("repeat", True):
        return True, "called twice"
    if who == "favourites" and caller.get("favourite") or who == "contacts" and caller.get("in_contacts"):
        return True, who
    return False, "quiet"


class Phone:
    """Feed events in time order. Returns what the phone does, in words a test can read."""

    def __init__(self, modes, routines, paused=False):
        self.modes = {m["id"]: m for m in modes}
        self.routines = routines
        self.paused = paused
        self.mode, self.ends, self.by = "ring", None, None
        self.under = None                             # the mode to go back to, if it still has time left
        self.alarm = None                             # when the next alarm rings
        self.replies, self.missed, self.log, self.done, self.low = [], [], [], set(), set()

    def start(self, mode, now, ends=None, by=None):
        self.mode, self.ends, self.by = mode, ends, by
        self.missed = []
        return [("mode", mode, ends)]

    def stop(self, now):
        """Back to the mode underneath, or to ringing. Only ringing shows who called: that list is the point of the mode."""
        seen, under = self.missed, self.under
        self.under = None
        if under and under[1] > now:
            out = self.start(under[0], now, under[1], under[2])
            self.missed = seen
            return out
        self.mode, self.ends, self.by, self.missed = "ring", None, None, []
        return [("mode", "ring", None)] + ([("show", "while_quiet", len(seen))] if seen else [])

    def until(self, u, now):
        """When something stops, in seconds. A clock time is the next one."""
        if "after_s" in u:
            return now + u["after_s"]
        if u["at"] == "next_alarm":
            return self.alarm if self.alarm and self.alarm > now else now + NO_ALARM_S
        h, m = map(int, u["at"].split(":")); t = now - now % 86400 + h * 3600 + m * 60
        return t if t > now else t + 86400

    def routine_mode(self, a, now, by):
        """A routine may make the phone quieter than it is, never louder, and never undoes a person's choice.
        Two modes at once: the quieter one is on, the other waits underneath while it still has time left."""
        loud = lambda m: LOUDNESS[self.modes[m].get("who", "everyone")]
        ends = self.until(a["until"], now)
        if self.mode != "ring" and (self.by == "person" or loud(a["mode"]) > loud(self.mode)):
            if self.ends is None or ends <= self.ends:
                return [("left_alone", self.mode)]
            self.under = (a["mode"], ends, by)
            return [("later", a["mode"], self.ends)]
        if self.mode not in ("ring", a["mode"]) and self.ends and self.ends > ends:
            self.under = (self.mode, self.ends, self.by)
        seen = self.missed
        out = self.start(a["mode"], now, ends, by)
        self.missed = seen                            # the list of callers carries over
        return out

    def may_text(self, ev, now):
        """One text per person per two hours, saved people only, never to a short code."""
        n = ev.get("from", "")
        if not ev.get("in_contacts") or len(re.sub(r"\D", "", n)) < 8:
            return False
        day = [t for _, t in self.replies if now - t < 86400]
        return len(day) < REPLY_DAY and not any(x == n and now - t < REPLY_GAP_S for x, t in self.replies)

    def tick(self, now):
        return self.stop(now) if self.ends is not None and now >= self.ends else []

    def feed(self, now, ev, clock=lambda t: f"{t // 3600 % 24}:{t // 60 % 60:02d}"):
        out = self.tick(now)
        if ev["type"] == "alarm_set":
            self.alarm = ev["at"]
            return out
        if ev["type"] == "person_sets_mode":          # the person always wins
            self.under = None
            return out + (self.stop(now) if ev["mode"] == "ring" else self.start(ev["mode"], now, ev.get("ends"), "person"))
        if ev["type"] == "missed_call" and self.mode != "ring":
            self.missed.append(ev.get("from"))
        mode_reply = self.modes.get(self.mode, {}).get("reply")
        replied = False
        if ev["type"] == "missed_call" and ev.get("rang_s", 99) >= SHORT_RING_S and mode_reply and not self.paused and self.may_text(ev, now):
            self.replies.append((ev["from"], now)); replied = True
            out.append(("text", ev["from"], fill(mode_reply, clock(self.ends) if self.ends else "")))
        if ev["type"] == "charger_on":
            self.low = set()
        if self.paused:
            return out
        for r in self.routines:
            if not r.get("on") or routine_problem(r) or not self.matches(r["when"], ev, now):
                continue
            if (r["id"], now // 60) in self.done:     # never twice in one minute
                continue
            if ev["type"] == "battery_below":
                if r["id"] in self.low:               # once between two charges
                    continue
                self.low.add(r["id"])
            self.done.add((r["id"], now // 60)); self.log.append((now, r["id"]))
            for a in r["do"]:
                if a["type"] == "mode":
                    out += self.routine_mode(a, now, r["id"])
                elif a["type"] == "text":
                    if a["to"] == "caller":
                        if replied or not self.may_text(ev, now):
                            continue
                    elif sum(now - t < 86400 for _, t in self.replies) >= REPLY_DAY:
                        continue
                    self.replies.append((ev["from"] if a["to"] == "caller" else a["to"], now))
                    out.append(("text", ev["from"] if a["to"] == "caller" else a["to"], a["text"]))
                else:
                    out.append((a["type"],) + tuple(v for k, v in sorted(a.items()) if k not in ("type", "until"))
                               + ((("until", a["until"]["at"] if a["until"].get("at") == "charger" else self.until(a["until"], now)),) if "until" in a else ()))
        return out

    @staticmethod
    def matches(when, ev, now):
        if when["type"] != ev["type"]:
            return False
        if when["type"] == "missed_call" and ev.get("rang_s", 99) < when.get("min_ring_s", SHORT_RING_S):
            return False
        if when["type"] == "battery_below":
            return ev["percent"] < when["percent"] <= ev["was"]      # once, on the way down
        if when["type"] == "charger_off" and when.get("hours"):
            h, (a, b) = now // 3600 % 24, when["hours"]
            if not (a <= h < b if a < b else h >= a or h < b):
                return False
        if when["type"] == "sms_from" and when.get("word"):
            if when["word"].casefold() not in ev.get("text", "").casefold().split():
                return False
        for k in ("from", "at", "name"):
            if k in when and when[k] not in ("anyone", "contacts", "favourites") and when[k] != ev.get(k):
                return False
        if when.get("from") == "contacts" and not ev.get("in_contacts"):
            return False
        if when.get("from") == "favourites" and not ev.get("favourite"):
            return False
        return not when.get("days") or ev.get("day") in when["days"]


# ---- the sun, without a network ------------------------------------------
def sun(lat, lon, year, month, day, utc_offset_h):
    """Sunrise and sunset in minutes after local midnight. NOAA's short equations."""
    n = (275 * month // 9) - ((month + 9) // 12) * (1 + (year - 4 * (year // 4) + 2) // 3) + day - 30
    g = 2 * math.pi / 365 * (n - 1 + 0.5)
    eq = 229.18 * (0.000075 + 0.001868 * math.cos(g) - 0.032077 * math.sin(g) - 0.014615 * math.cos(2 * g) - 0.040849 * math.sin(2 * g))
    dec = (0.006918 - 0.399912 * math.cos(g) + 0.070257 * math.sin(g) - 0.006758 * math.cos(2 * g) + 0.000907 * math.sin(2 * g)
           - 0.002697 * math.cos(3 * g) + 0.00148 * math.sin(3 * g))
    la = math.radians(lat)
    ha = math.degrees(math.acos(math.cos(math.radians(90.833)) / (math.cos(la) * math.cos(dec)) - math.tan(la) * math.tan(dec)))
    noon = 720 - 4 * lon - eq + utc_offset_h * 60
    return round(noon - 4 * ha), round(noon + 4 * ha)


def sky(minute, rise, sets):
    """Which of five skies the clock shows, and how far the day has gone, 0 to 1."""
    if minute < rise - 40 or minute >= sets + 40:
        return "night", None
    if minute < rise + 30:
        return "dawn", max(0.0, round((minute - rise) / (sets - rise), 3))
    if minute >= sets - 40:
        return "dusk", min(1.0, round((minute - rise) / (sets - rise), 3))
    return ("morning" if minute < (rise + sets) // 2 - 60 else "day"), round((minute - rise) / (sets - rise), 3)


def colours(setting, minute, rise, sets, mode=None):
    """day or night colours for the whole screen."""
    if mode and mode.get("colours") in ("day", "night"):
        return mode["colours"]
    if setting == "sun":
        return "day" if rise <= minute < sets else "night"
    if isinstance(setting, (list, tuple)):            # night from, night to
        a, b = setting
        return "night" if (a <= minute < b if a < b else minute >= a or minute < b) else "day"
    return setting


SKY = {"night": ("#000000", 0.45), "dawn": ("#A04A6E", 0.48), "morning": ("#12899B", 0.50), "day": ("#0E6F9E", 0.45), "dusk": ("#6F5F9C", 0.54)}


def sky_colours(ink, mark, ref):
    """Five clock colours from a maker's dark colour. White text stays at 7 to 1 or more,
    the bright colour at 3 to 1 or more. ref is botam_ref, for its colour maths."""
    out = {}
    for name, (tint, t) in SKY.items():
        while t > 0 and (ref.contrast("#FFFFFF", ref.mix(ink, tint, t)) < 7 or ref.contrast(mark, ref.mix(ink, tint, t)) < 3):
            t = round(t - 0.02, 2)
        out[name] = ref.mix(ink, tint, max(t, 0))
    return out
