#!/bin/bash
# THE GOAL BEFORE A QUESTION (the owner: when you ask me a question, first check the goal): a turn that ends on a question to the owner,
# a turn that ends waiting for a go-ahead, or a call to AskUserQuestion, is sent back once with the goal file to read -- where the goal or CLAUDE.md already answers it, the answer
# is acted on instead of asked; a question it does not answer is asked, and the work goes on meanwhile.
#   Stop: the last reply holds a question, anywhere in it -> block once (stop_hook_active lets the second stop through).
#   PreToolUse AskUserQuestion: refused, every time (the owner: never stop for a question) -- a question the goal does not answer is
#   written in the reply, and the work goes on.
GOAL="games/the-game/ai/eval/plans/gambit-goal.md"
STATE="${TMPDIR:-/tmp}/goal-before-asking.$(id -u)"
exec python3 -c '
import json, sys, hashlib, os
goal, state = sys.argv[1], sys.argv[2]
try: h = json.load(sys.stdin)
except Exception: sys.exit(0)
why = ("Before asking the owner, read " + goal + " (and CLAUDE.md). If they answer the question -- what to run next, whether to keep "
       "a change, what follows a loss (a change, one run per change, worst mode first), whether to go on (a question never stops the "
       "work) -- act on that answer now instead of asking. Ask only what the goal cannot answer, and keep working while it is open.")
ev = h.get("hook_event_name", "")
if ev == "PreToolUse":
    print(json.dumps({"hookSpecificOutput": {"hookEventName": "PreToolUse", "permissionDecision": "deny",
                      "permissionDecisionReason": "The owner: never stop for a question. " + why +
                      " A question the goal does not answer goes in the reply as text; never this tool, which stops the work."}}))
    sys.exit(0)
if ev != "Stop" or h.get("stop_hook_active"): sys.exit(0)
text = h.get("last_assistant_message") or ""
if not text:
    p = h.get("transcript_path")
    try:
        for line in open(p):
            try: e = json.loads(line)
            except Exception: continue
            if e.get("type") != "assistant": continue
            parts = [c.get("text", "") for c in (e.get("message", {}).get("content") or []) if isinstance(c, dict) and c.get("type") == "text"]
            if any(parts): text = "\n".join(parts)
    except Exception: sys.exit(0)
# (the whole reply, its tables and its version line aside: a question above the run table is a question all the same)
lines = [l.strip() for l in text.strip().splitlines() if l.strip() and not l.strip().startswith("[v0.") and not l.strip().startswith("|")]
tail = " ".join(lines)
# (and a turn that ends waiting for a go-ahead without a question mark -- "say go", "holding", "waiting for your", "let me know":
# the owner: when you stop to ask, a hook stops you and says read the goal)
import re
waits = re.search(r"\b(say go|say the word|give (me )?the go|go-ahead|go ahead and i|waiting (for|on) (you|your|the owner)|holding|on hold|"
                  r"let me know|if you want|want me to|shall i|should i|awaiting|until you say|once you (say|confirm)|your call)\b", tail, re.I)
if "?" in tail or waits:
    print(json.dumps({"decision": "block", "reason": "READ THE GOAL: " + goal + ". " + why + " Stopping to wait for a go-ahead is a question too."}))
' "$GOAL" "$STATE"
