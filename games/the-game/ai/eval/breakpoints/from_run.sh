#!/usr/bin/env bash
# EVERY GAME A RUN LOST, AS A BREAKPOINT CASE AT ITS BREAKPOINT.
#   ./from_run.sh RUN_NUMBER BUILD
# For a gambit-24 run (its own games and any played again as "Gambit 28, a game for <run>"): each lost game's replay, uploaded beside
# it (replay-N.json.gz, replay-N.env), fetched; a case made of it here (make_case.py --saved, named run<NUMBER>_<game>), its takeover
# a second before the loss. Nothing is played here: the rebuild and the breakpoint are a runner's. Its breakpoint -- the earliest takeover BUILD, the build the
# run played, loses from -- is found on a runner: gambit-breakpoint.yml with `find` and `fixed`. Needs GITHUB_TOKEN with Actions read.
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd)
num=${1:?RUN_NUMBER} build=${2:?BUILD}
: "${GITHUB_TOKEN:?GITHUB_TOKEN: a token that reads the Actions of this repository}"
API=https://api.github.com/repos/briankeegan/GameCreator/actions
H=(-H "Authorization: Bearer $GITHUB_TOKEN" -H "Accept: application/vnd.github+json")
get() { for i in 1 2 3 4; do curl -sSf "${H[@]}" "$1" && return 0; sleep $((i * 5)); done; return 1; }
# (the run and its games played again, paged back up to 60 pages of 100: an older run's games sit on the pages around it)
pages=$(mktemp -d "$here/out/.pages.XXXX"); pid=
for page in $(seq 1 60); do
  get "$API/workflows/gambit-24.yml/runs?per_page=100&page=$page" | python3 -c "import json,sys; print('\n'.join('%d %d %s' % (x['run_number'], x['id'], x['display_title']) for x in json.load(sys.stdin).get('workflow_runs', [])))" > "$pages/$page" || { echo "from_run: the runs did not list" >&2; exit 1; }
  [ -z "$pid" ] && pid=$(awk -v n="$num" '$1 == n && $3 == "Gambit" && $4 == "28" && NF == 4 { print $2; exit }' "$pages/$page")
  last=$(tail -1 "$pages/$page" | awk '{ print $1 + 0 }')
  [ -n "$pid" ] && [ "$last" -lt "$((num - 200))" ] && break
  [ "${last:-0}" = 0 ] && break
done
[ -n "$pid" ] || { rm -rf "$pages"; echo "from_run: no gambit-24 run #$num found" >&2; exit 1; }
ids="$pid $(cat "$pages"/* | awk -v t="Gambit 28, a game for $pid" '{ n = $1; id = $2; $1 = ""; $2 = ""; sub(/^  /, ""); if ($0 == t) print id }')"
rm -rf "$pages"
dl=$here/out/run$num
mkdir -p "$dl"
# (the run's report names its lost games -- losses.txt, "== gambit-<pattern>-<game>..." -- and only theirs are fetched)
arts=$(for id in $ids; do get "$API/runs/$id/artifacts?per_page=100" | python3 -c "
import json,sys
for a in json.load(sys.stdin)['artifacts']: print(a['name'], a['archive_download_url'])"; done)
fetch() { local d=$dl/$1 url; url=$(echo "$arts" | awk -v n="$1" '$1 == n { print $2; exit }'); [ -n "$url" ] || return 1
  [ -f "$d/.got" ] || { mkdir -p "$d" && curl -sSfL "${H[@]}" -o "$d/a.zip" "$url" && (cd "$d" && unzip -oq a.zip && rm a.zip && touch .got); }; }
fetch gambit-report || { echo "from_run: run #$num has no report yet" >&2; exit 1; }
lostGames=$(grep -h '^== gambit-' "$dl/gambit-report/losses.txt" 2>/dev/null | awk '{print $2}')
for g in $lostGames; do fetch "$g" || echo "$g: lost, its artifact not found"; done
made=0
for g in $lostGames; do
  d=$dl/$g
  [ -d "$d" ] || continue
  name=run${num}_$(basename "$d" | sed 's/^gambit-//; s/-/_/g')
  if [ ! -f "$d/replay-1.json.gz" ]; then echo "$name: lost, no replay kept"; continue; fi
  python3 "$here/make_case.py" --saved "$d/replay-1.json.gz" "$name" -60 "$build" > /dev/null || continue
  lost=$(python3 -c "import json,sys; print(json.load(open(sys.argv[1]))['lost'])" "$here/$name.json")
  echo "$name: lost at $lost; taken over from $((lost - 60))"
  made=$((made + 1))
done
echo "run #$num: $made cases made"
