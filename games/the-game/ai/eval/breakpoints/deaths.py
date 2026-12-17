#!/usr/bin/env python3
# EVERY LIVE DEATH WORKED: GM's losses and unfinished games on Ranmaru since SINCE, each needing a line in deaths.tsv (the time it was
# played, the opponent, the verdict, what was done) -- a verdict is "replays" with the fix's commit, or "no-replay" with the rates the
# losing build lived at. Prints each one without a line, as JSON, and exits 1 while any is left; 0 when every one is worked or the stats
# cannot be read.
#   python3 deaths.py            the unworked deaths
import json, os, sys, urllib.request
SINCE = "2026-12-14T00:00:00Z"
URL = "https://ranmaru-stats-data.pages.dev/data/games.json"
LEDGER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "deaths.tsv")
worked = set()
for line in open(LEDGER) if os.path.exists(LEDGER) else []:
    f = line.rstrip("\n").split("\t")
    if len(f) >= 3 and not line.startswith("#") and f[2].strip(): worked.add((f[0], f[1]))
try:
    games = json.load(urllib.request.urlopen(urllib.request.Request(URL, headers={"User-Agent": "curl/8"}), timeout=30))
except Exception as e:
    print(json.dumps({"error": "stats not read: %s" % e})); sys.exit(0)
left = [g for g in games if g.get("bot") == "GM" and g.get("res") in ("L", "U") and g.get("at", "") >= SINCE and (g["at"], g.get("opp", "")) not in worked]
for g in left: print(json.dumps({"at": g["at"], "opp": g.get("opp"), "res": g["res"], "replay": g.get("replay"), "secs": g.get("secs")}))
sys.exit(1 if left else 0)
