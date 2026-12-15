#!/bin/bash
# EVERY LIVE DEATH WORKED (the owner: I shouldn't have to prompt you to fix deaths): a turn ends only once every GM loss on Ranmaru
# since deaths.py's SINCE has its line in games/the-game/ai/eval/breakpoints/deaths.tsv -- otherwise it is sent back once with the list.
# The stats are read at most every ten minutes.
D="$CLAUDE_PROJECT_DIR/games/the-game/ai/eval/breakpoints/deaths.py"
C="${TMPDIR:-/tmp}/deaths-worked.$(id -u)"
exec python3 -c '
import json, sys, os, subprocess, time
d, cache = sys.argv[1], sys.argv[2]
try: h = json.load(sys.stdin)
except Exception: sys.exit(0)
if h.get("hook_event_name") != "Stop" or h.get("stop_hook_active") or not os.path.exists(d): sys.exit(0)
out = None
try:
    if time.time() - os.path.getmtime(cache) < 600: out = open(cache).read()
except Exception: pass
if out is None:
    r = subprocess.run([sys.executable, "-I", d], capture_output=True, text=True, timeout=60)
    out = r.stdout if r.returncode == 1 else ""
    open(cache, "w").write(out)
left = [json.loads(l) for l in out.splitlines() if l.strip().startswith("{") and "\"at\"" in l]
if left:
    print(json.dumps({"decision": "block", "reason": "LIVE DEATHS NOT WORKED (breakpoints/deaths.tsv has no line for them): " +
        "; ".join("%s vs %s %s (%s)" % (g["replay"], g["opp"], g["res"], g["at"]) for g in left) +
        ". Each: a case (make_case.py), one gambit-breakpoint job (find, and the rates), the mistake its last decisions show fixed; then its verdict line."}))
' "$D" "$C"
