#!/bin/bash
# runlogs.sh RUN_NUMBER: every game's artifact of a gambit-24 run into runlogs/RUN_NUMBER/<game>/
W=${GC_WORK:-${TMPDIR:-/tmp}/gambit-work}; mkdir -p "$W"; cd "$W"; : "${GITHUB_TOKEN:?GITHUB_TOKEN in the environment}"
API=https://api.github.com/repos/briankeegan/GameCreator/actions
H=(-H "Authorization: Bearer $GITHUB_TOKEN" -H "Accept: application/vnd.github+json" -H "Content-Type: application/json")
num=$1
get() { for i in 1 2 3 4; do curl -sSf "${H[@]}" "$1" && return 0; sleep $((i * 5)); done; return 1; }
pid=; all=
for page in $(seq 1 10); do
  p=$(get "$API/workflows/gambit-24.yml/runs?per_page=100&page=$page" | python3 -c "import json,sys; print('\n'.join('%d %d %s' % (x['run_number'], x['id'], x['display_title']) for x in json.load(sys.stdin).get('workflow_runs',[])))")
  all="$all
$p"
  [ -z "$pid" ] && pid=$(echo "$p" | awk -v n="$num" '$1 == n && $3 == "Gambit" && $4 == "28" && NF == 4 { print $2; exit }')
  last=$(echo "$p" | tail -1 | awk '{ print $1 + 0 }')
  [ -n "$pid" ] && [ "${last:-0}" -lt "$((num - 100))" ] && break
done
ids="$pid $(echo "$all" | awk -v t="Gambit 28, a game for $pid" '{ id = $2; $1 = ""; $2 = ""; sub(/^  /, ""); if ($0 == t) print id }')"
dl=runlogs/$num; mkdir -p $dl
for id in $ids; do get "$API/runs/$id/artifacts?per_page=100" | python3 -c "
import json,sys
for a in json.load(sys.stdin)['artifacts']: print(a['name'] + '\t' + a['archive_download_url'])"; done | while IFS=$'\t' read -r name url; do
  case "$name" in gambit-report) continue;; gambit-*) ;; *) continue;; esac
  d=$dl/${name// /_}; [ -f "$d/.got" ] && continue
  mkdir -p "$d" && curl -sSfL "${H[@]}" -o "$d/a.zip" "$url" && (cd "$d" && unzip -oq a.zip survivor.log results.txt "*.txt" 2>/dev/null; rm -f a.zip; touch .got)
done
ls $dl | wc -l
