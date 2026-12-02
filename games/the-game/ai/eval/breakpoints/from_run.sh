#!/usr/bin/env bash
# EVERY GAME A RUN LOST, AS A BREAKPOINT CASE AT ITS BREAKPOINT.
#   ./from_run.sh RUN_NUMBER BUILD
# For a gambit-24 run (its own games and any played again as "Gambit 28, a game for <run>"): each lost game's replay, uploaded beside
# it (replay-N.json.gz, replay-N.env), fetched; a case made of it here (make_case.py --saved, named run<NUMBER>_<game>); then BUILD --
# the build the run played -- played back from the loss (../../gambit/breakpoint.sh find) and the case's T0 set to the earliest
# takeover it loses every run from. A game it never loses from is left at the loss and said so. Needs GITHUB_TOKEN with Actions read.
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd)
num=${1:?RUN_NUMBER} build=${2:?BUILD}
: "${GITHUB_TOKEN:?GITHUB_TOKEN: a token that reads the Actions of this repository}"
API=https://api.github.com/repos/briankeegan/GameCreator/actions
H=(-H "Authorization: Bearer $GITHUB_TOKEN" -H "Accept: application/vnd.github+json")
get() { for i in 1 2 3 4; do curl -sSf "${H[@]}" "$1" && return 0; sleep $((i * 5)); done; return 1; }
runs=$(get "$API/workflows/gambit-24.yml/runs?per_page=100") || { echo "from_run: the runs did not list" >&2; exit 1; }
pid=$(echo "$runs" | python3 -c "import json,sys; r=[x['id'] for x in json.load(sys.stdin)['workflow_runs'] if x['run_number']==$num]; print(r[0] if r else '')")
[ -n "$pid" ] || { echo "from_run: no gambit-24 run #$num among the last 100" >&2; exit 1; }
ids="$pid $(echo "$runs" | python3 -c "import json,sys; [print(x['id']) for x in json.load(sys.stdin)['workflow_runs'] if x['display_title']=='Gambit 28, a game for $pid']")"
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
  "$here/../../gambit/breakpoint.sh" check "$name" | grep -q matches || { echo "$name: the rebuild does not match its replay"; continue; }
  t0=$("$here/../../gambit/breakpoint.sh" -n 2 find "$name" "$build" | tail -1 | grep -o 'from [0-9]*' | cut -d' ' -f2)
  if [ -n "$t0" ]; then
    python3 "$here/make_case.py" --saved "$d/replay-1.json.gz" "$name" "$t0" "$build" > /dev/null
    echo "$name: lost at $lost; $build loses every run from $t0"
  else
    echo "$name: lost at $lost; $build never lost from a second before it -- left at $((lost - 60))"
  fi
  made=$((made + 1))
done
echo "run #$num: $made cases made"
