#!/bin/bash
# dispatch28.sh MODE SEED SHA: one gambit-24 run of MODE on seed base SEED with SHA's Gambit (fill/finish_them: gambit.json then MODE;
# switching: gambit-switch.json); waits for any gambit-24 run first; then waits for it and prints its summary (waitrun.sh)
cd "$(dirname "$0")"; : "${GITHUB_TOKEN:?GITHUB_TOKEN in the environment}"; GC=$(git rev-parse --show-toplevel)
API=https://api.github.com/repos/briankeegan/GameCreator/actions
H=(-H "Authorization: Bearer $GITHUB_TOKEN" -H "Accept: application/vnd.github+json" -H "Content-Type: application/json")
mode=$1 seed=$2 sha=$3
git -C $GC fetch origin claude/newsey-game-ask-qa8u5e --quiet
[ "$(git -C $GC rev-parse --verify -q "$sha^{commit}")" = "$sha" ] && git -C $GC merge-base --is-ancestor "$sha" origin/claude/newsey-game-ask-qa8u5e || { echo "refused: $sha is no full commit sha on the branch"; exit 1; }
# (the owner: never run main again -- a build whose Gambit is main's is refused; every run carries a change)
git -C $GC fetch origin main --quiet
git -C $GC diff --quiet origin/main "$sha" -- games/the-game/ai/gambit/'*.c' games/the-game/ai/gambit/search games/the-game/ai/gambit/core games/the-game/ai/eval/native games/the-game/ai/eval/survivor-profiles && { echo "refused: ${sha:0:8} plays main's Gambit -- a run carries a change"; exit 1; }
tag=${sha:0:8}${FIXED:+ fixed $FIXED}${PANEL_REF:+ panel ${PANEL_REF:0:8}}
[ -z "$AB_AGAIN" ] && grep -q "started #[0-9]* $mode seed $seed $tag$" ${GC_RUNS_LOG:-/tmp/dispatch28.out} 2>/dev/null && { echo "refused: $mode seed $seed already ran on ${sha:0:8}"; exit 1; }
case "$mode" in switching) prof=survivor-profiles/gambit-switch.json then='[\"\"]';; *) prof=survivor-profiles/gambit.json then="[\\\"$mode\\\"]";; esac
# (one dispatcher at a time on this machine: two waiting on the same run would both see it end and dispatch together -- 58 jobs)
exec 9> "${TMPDIR:-/tmp}/gambit-dispatch28.lock"; flock 9
while [ "$(curl -s --max-time 120 "${H[@]}" "$API/workflows/gambit-24.yml/runs?per_page=100" | python3 -c "import json,sys; print(sum(r['status']!='completed' for r in json.load(sys.stdin)['workflow_runs']))")" != 0 ]; do sleep 20; done
# (and the breakpoint jobs in flight: a run is 29 jobs, 30 at most on the runners at once)
busy() { curl -s --max-time 120 "${H[@]}" "$API/workflows/gambit-breakpoint.yml/runs?per_page=50" | python3 -c "
import json,sys,urllib.request
n=0
for r in json.load(sys.stdin)['workflow_runs']:
    if r['status']=='completed': continue
    q=urllib.request.Request(r['jobs_url']+'?per_page=100', headers={'Authorization':'Bearer '+sys.argv[1],'Accept':'application/vnd.github+json'})
    n+=sum(j['status']!='completed' for j in json.load(urllib.request.urlopen(q))['jobs'])
print(n)" "$GITHUB_TOKEN"; }
while [ "$(busy)" -gt 1 ]; do sleep 30; done
top() { curl -s --max-time 120 "${H[@]}" "$API/workflows/gambit-24.yml/runs?per_page=40" | python3 -c "import json,sys; r=[x for x in json.load(sys.stdin)['workflow_runs'] if x['display_title']=='Gambit 28'][0]; print(r['id'], r['run_number'])"; }
before=$(top | cut -d' ' -f1)
body="{\"ref\":\"main\",\"inputs\":{\"profile\":\"$prof\",\"seed\":\"$seed\",\"rounds\":\"[1]\",\"fight\":\"1\",\"then\":\"$then\",\"gambit_from\":\"$sha\"${FIXED:+,\"fixed\":\"$FIXED\"}${PANEL_REF:+,\"panel_ref\":\"$PANEL_REF\"}}}"
for try in 1 2 3 4; do code=$(curl -s --max-time 120 -o /dev/null -w "%{http_code}" -X POST "${H[@]}" "$API/workflows/gambit-24.yml/dispatches" -d "$body"); [ "$code" = 204 ] && break; sleep $((try * 20)); done; [ "$code" = 204 ] || { echo "dispatch $code"; exit 1; }
for i in $(seq 1 60); do sleep 5; r=$(top); [ "${r% *}" != "$before" ] && break; done
id=${r% *} num=${r#* }
echo "$(TZ=America/New_York date +%H:%M) started #$num $mode seed $seed $tag" | tee -a ${GC_RUNS_LOG:-/tmp/dispatch28.out}
echo "https://github.com/briankeegan/GameCreator/actions/runs/$id"
