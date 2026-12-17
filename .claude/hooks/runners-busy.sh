#!/bin/bash
# NEVER IDLE (the owner): while the loop is on -- the last ScheduleWakeup in the transcript not a stop -- a turn ends only with a
# Gambit run going on Actions (gambit-24 or gambit-breakpoint, queued or in progress); otherwise it is sent back once to dispatch the
# next change (gambit-goal.md, "Which test answers which question"). Actions is asked at most every five minutes; GITHUB_TOKEN from the
# environment when there is one.
C="${TMPDIR:-/tmp}/runners-busy.$(id -u)"
exec python3 -c '
import json, sys, os, time, urllib.request
cache = sys.argv[1]
try: h = json.load(sys.stdin)
except Exception: sys.exit(0)
if h.get("hook_event_name") != "Stop" or h.get("stop_hook_active"): sys.exit(0)
loop = None
try:
    for line in open(h.get("transcript_path") or ""):
        try: e = json.loads(line)
        except Exception: continue
        if e.get("type") != "assistant": continue
        for c in e.get("message", {}).get("content") or []:
            if isinstance(c, dict) and c.get("type") == "tool_use" and c.get("name") == "ScheduleWakeup":
                loop = not (c.get("input") or {}).get("stop")
except Exception: sys.exit(0)
if not loop: sys.exit(0)
busy = None
try:
    if time.time() - os.path.getmtime(cache) < 300: busy = open(cache).read().strip() == "1"
except Exception: pass
if busy is None:
    api = "https://api.github.com/repos/briankeegan/GameCreator/actions/workflows/%s/runs?status=%s&per_page=5"
    hd = {"Accept": "application/vnd.github+json", "User-Agent": "curl/8"}
    if os.environ.get("GITHUB_TOKEN"): hd["Authorization"] = "Bearer " + os.environ["GITHUB_TOKEN"]
    busy = False
    try:
        for wf in ("gambit-24.yml", "gambit-breakpoint.yml"):
            for st in ("in_progress", "queued"):
                r = json.load(urllib.request.urlopen(urllib.request.Request(api % (wf, st), headers=hd), timeout=20))
                if r.get("total_count", 0) > 0: busy = True
    except Exception: sys.exit(0)
    open(cache, "w").write("1" if busy else "0")
if not busy:
    print(json.dumps({"decision": "block", "reason": "RUNNERS IDLE while the loop is on: nothing of Gambit is running on Actions. Dispatch "
        "the next change now (gambit-goal.md, Which test answers which question) -- a live death unworked first (deaths.py) -- never "
        "the build main has. If no change is ready, build one; the turn ends once a run is going."}))
' "$C"
