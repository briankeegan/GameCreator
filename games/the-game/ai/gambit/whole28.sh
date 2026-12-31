#!/bin/bash
# whole28.sh BUILD RATE OUTDIR: the headless 28 of a gambit-24 run (WHOLE_RUN, default 19983: fill; 20031: switching) for BUILD at RATE; waits, fetches into OUTDIR, prints the result lines
W=${GC_WORK:-${TMPDIR:-/tmp}/gambit-work}; mkdir -p "$W"; cd "$W"; : "${GITHUB_TOKEN:?GITHUB_TOKEN in the environment}"
API=https://api.github.com/repos/briankeegan/GameCreator/actions
H=(-H "Authorization: Bearer $GITHUB_TOKEN" -H "Accept: application/vnd.github+json" -H "Content-Type: application/json")
b=$1 rate=$2 out=$3
before=$(curl -s "${H[@]}" "$API/workflows/gambit-breakpoint.yml/runs?per_page=1" | python3 -c "import json,sys; print(json.load(sys.stdin)['workflow_runs'][0]['id'])")
body=$(python3 -c "import json,sys; print(json.dumps({'ref':'claude/newsey-game-ask-qa8u5e','inputs':{'case':'-','builds':sys.argv[1],'fixed':sys.argv[2],'whole_run':sys.argv[3],'panel_ref':'0fddef19830902a8eaaca9d8f654932758a3f303','ref':'claude/newsey-game-ask-qa8u5e'}}))" "$b" "$rate" "${WHOLE_RUN:-19983}")
curl -s -o /dev/null -w "dispatch %{http_code}\n" -X POST "${H[@]}" "$API/workflows/gambit-breakpoint.yml/dispatches" -d "$body"
r=; for t in $(seq 1 20); do sleep 15; r=$(curl -s "${H[@]}" "$API/workflows/gambit-breakpoint.yml/runs?per_page=3" | python3 -c "
import json,sys
for x in json.load(sys.stdin)['workflow_runs']:
  if x['id']>$before: print(x['id']); break"); [ -n "$r" ] && break; done
echo "run $r $(date +%H:%M)"
until [ "$(curl -s "${H[@]}" "$API/runs/$r" | python3 -c "import json,sys; print(json.load(sys.stdin)['status'])")" = completed ]; do sleep 30; done
rm -rf $out && mkdir $out && curl -s "${H[@]}" "$API/runs/$r/artifacts?per_page=100" | python3 -c "
import json,sys
for a in json.load(sys.stdin)['artifacts']:
  if a['name'].startswith('whole-'): print(str(a['id']) + '\t' + a['name'].replace(' ', '_'))" | while IFS=$'\t' read -r id name; do (cd $out && curl -sSfL "${H[@]}" -o "$name.zip" "$API/artifacts/$id/zip" && unzip -oq "$name.zip" -d "$name" && rm "$name.zip"); done
grep -h "^SURVIVED\|the measure, fill\|the measure, finish\|the measure, waste\|the measure, input spent\|put down with nothing new\|^aggression\|^truth\|garbage sent, fill" $out/whole-report*/summary.txt | cut -c1-260
