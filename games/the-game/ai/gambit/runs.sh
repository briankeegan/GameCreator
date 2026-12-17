#!/bin/bash
# runs.sh [SINCE]: every Gambit run on Actions since SINCE (default: 12 hours ago), read from GitHub, never from memory.
# One line a run: id, workflow, status, its jobs running/queued, commit, title. A finished breakpoint run adds its case and
# its result lines (survived/LOST by build and rate). The last line counts the jobs in flight against the cap of 30.
W=${GC_WORK:-${TMPDIR:-/tmp}/gambit-work}; mkdir -p "$W/runs"; cd "$W/runs"; : "${GITHUB_TOKEN:?GITHUB_TOKEN in the environment}"
API=https://api.github.com/repos/briankeegan/GameCreator/actions
H=(-H "Authorization: Bearer $GITHUB_TOKEN" -H "Accept: application/vnd.github+json")
get() { for i in 1 2 3 4; do curl -sSf --max-time 120 "${H[@]}" "$1" && return 0; sleep $((i * 5)); done; return 1; }
since=${1:-$(date -u -d '12 hours ago' +%Y-%m-%dT%H:%M:%SZ)}
busy=0
for wf in gambit-24.yml gambit-breakpoint.yml; do
  get "$API/workflows/$wf/runs?per_page=100" | python3 -c "
import json,sys
for r in json.load(sys.stdin)['workflow_runs']:
    if r['created_at'] >= sys.argv[1]:
        print(r['id'], r['status'], r['conclusion'] or '-', r['head_sha'][:8], r['created_at'][11:16], r['display_title'])" "$since"
done | sort -k1,1n | while read -r id st con sha at title; do
  jobs=-
  if [ "$st" != completed ]; then
    jobs=$(get "$API/runs/$id/jobs?per_page=100" | python3 -c "
import json,sys
j=json.load(sys.stdin)['jobs']; print('%d/%d' % (sum(x['status']=='in_progress' for x in j), sum(x['status'] in ('queued','waiting','pending') for x in j)))")
  fi
  echo "$id $at $st/$con jobs=$jobs $sha $title"
  if [ "$st" = completed ] && [ "$title" = "Gambit breakpoint" ]; then
    [ -s bp-$id.log ] || { j=$(get "$API/runs/$id/jobs" | python3 -c "import json,sys; print(json.load(sys.stdin)['jobs'][0]['id'])"); get "$API/jobs/$j/logs" > bp-$id.log; }
    echo "   case $(grep -m1 '  CASE:' bp-$id.log | awk '{print $NF}')"
    grep -E '##\[notice\]' bp-$id.log | sed 's/.*##\[notice\]//' | grep -E 'survived|LOST|lost|loses|hung' | cut -c1-140 | sed 's/^/   /'
  fi
done | tee runs.txt
python3 - runs.txt <<'EOF'
import re,sys
run=que=0
for l in open(sys.argv[1]):
    m=re.search(r' jobs=(\d+)/(\d+) ', l)
    if m: run+=int(m.group(1)); que+=int(m.group(2))
print('in flight: %d jobs running, %d queued, cap 30' % (run, que))
EOF
