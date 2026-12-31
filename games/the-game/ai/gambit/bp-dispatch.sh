#!/bin/bash
# bp-dispatch.sh FIND(true|false) "BUILDS" "RATES" CASE[:T0]...: gambit-breakpoint.yml, one run a case; waits; prints each run's result notices
# (T1=FRAME or T1=+N: the window's end -- +N is N frames past the game's own loss; empty, three seconds past it, two for a find)
W=${GC_WORK:-${TMPDIR:-/tmp}/gambit-work}; mkdir -p "$W"; cd "$W"; : "${GITHUB_TOKEN:?GITHUB_TOKEN in the environment}"
API=https://api.github.com/repos/briankeegan/GameCreator/actions
H=(-H "Authorization: Bearer $GITHUB_TOKEN" -H "Accept: application/vnd.github+json" -H "Content-Type: application/json")
find=$1 builds=$2 rates=$3; shift 3
before=$(curl -s --max-time 120 "${H[@]}" "$API/workflows/gambit-breakpoint.yml/runs?per_page=1" | python3 -c "import json,sys; w=json.load(sys.stdin)['workflow_runs']; print(w[0]['id'] if w else 0)")
for ct in "$@"; do c=${ct%%:*}; t0=; [ "$c" != "$ct" ] && t0=${ct##*:}
  body=$(python3 -c "import json,sys; print(json.dumps({'ref':'claude/newsey-game-ask-qa8u5e','inputs':{'case':sys.argv[1],'builds':sys.argv[2],'fixed':sys.argv[3],'t0':sys.argv[4],'find':sys.argv[5],'t1':sys.argv[6],'ref':'claude/newsey-game-ask-qa8u5e'}}))" "$c" "$builds" "$rates" "$t0" "$find" "${T1:-}")
  curl -s --max-time 120 -o /dev/null -w "%{http_code} $ct\n" -X POST "${H[@]}" "$API/workflows/gambit-breakpoint.yml/dispatches" -d "$body"
done
n=$#; for t in $(seq 1 20); do sleep 20
  ids=$(curl -s --max-time 120 "${H[@]}" "$API/workflows/gambit-breakpoint.yml/runs?per_page=$(( n + 5 ))" | python3 -c "import json,sys; [print(r['id']) for r in json.load(sys.stdin)['workflow_runs'] if r['id'] > $before]")
  [ "$(echo "$ids" | grep -c .)" -ge "$n" ] && break; done
echo "runs: $ids"
for r in $ids; do
  until [ "$(curl -s --max-time 120 "${H[@]}" "$API/runs/$r" | python3 -c "import json,sys; print(json.load(sys.stdin).get('status'))")" = completed ]; do sleep 30; done
  j=$(curl -s --max-time 120 "${H[@]}" "$API/runs/$r/jobs" | python3 -c "import json,sys; j=json.load(sys.stdin)['jobs']; print(([x for x in j if x['name'] == 'play'] or j)[0]['id'])")
  curl -sL --max-time 300 "${H[@]}" "$API/jobs/$j/logs" > bp-$r.log
  echo "== run $r $(grep -m1 '  CASE:' bp-$r.log | awk '{print $NF}')"; grep -E "##\[notice\]" bp-$r.log | sed 's/.*##\[notice\]//' | cut -c1-170
done
