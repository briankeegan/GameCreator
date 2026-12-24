#!/usr/bin/env bash
# A LIVE DEATH'S WINDOW, PLAYED HERE: the game rebuilt from its replay up to the case's t0 (eval/breakpoints/, lua/breakpoint.lua), then
# each build's Gambit plays the stack to the case's t1 at the game's pace -- about fifteen seconds a run. A build is
# a commit (built once into eval/breakpoints/out/builds/) or `here`, this checkout as it stands (rebuilt when a source is newer than
# its library).
#   ./breakpoint.sh [-n RUNS] [-t T0] [-f RATE] CASE BUILD...   each build plays the window RUNS times: how many it survived,
#                                                      every thread's clock the work it did, RATE units a millisecond (default a
#                                                      runner's, 1465) -- the same moves every run on any machine, so one run
#                                                      (breakpoint_tell.py); -f 0: the clock, four runs, this machine's rate printed; and
#                                                      the frame of each loss
#   ./breakpoint.sh [-n RUNS] all BUILD                every case: exits 1 unless BUILD survives every run of every one
#   ./breakpoint.sh check CASE                         the rebuild alone, to the loss: matches the replay frame for frame (or differs first at the case's rebuildsTo), or where not
#   ./breakpoint.sh [-n RUNS] find CASE BUILD          the breakpoint: the takeover bisected back from the loss, a second at a time,
#                                                      BUILD (the one that lost it) playing each RUNS times, then over the game's
#                                                      decision frames in the second it lived from, to the earliest from which it loses
#                                                      every run -- the case's T0 (make_case.py)
# A new case: eval/breakpoints/make_case.py (a live game's replay page, or a gambit-24 game's saved replay). Needs a panel-game checkout (PANEL_GAME, default beside this repo), luajit with luasocket,
# luafilesystem and lua-utf8, clang and node.
set -uo pipefail
GAMBIT=$(cd "$(dirname "$0")" && pwd)
GC=$(cd "$GAMBIT/../../../.." && pwd)
CASES=$GC/games/the-game/ai/eval/breakpoints
OUT=$CASES/out
PANEL=${PANEL_GAME:-$GC/../panel-game}
# (one game at a time, Gambit's four workers, as gambit-24 plays them. On the clock, a death that waits on the time a decision had comes
# back only on a machine like the one it was lost on; on work (-f), the same on every machine: gambit-breakpoint.yml plays a case on a
# runner at a runner's rate)
JOBS=${BP_JOBS:-1} FJOBS=${BP_FIND_JOBS:-1}
# (on work at a runner's rate unless told otherwise: gambit-breakpoint.yml on the clock measured a runner's Gambit thread at 1465 units a
# ms, run 46935682827; a replay there, at 1465 here, and the game lose alike -- run9017_factory_8 at 16887 here, 16882 in the game)
N= T0= FIXED=${BP_FIXED-1465}
while getopts n:t:f: o; do case $o in n) N=$OPTARG ;; t) T0=$OPTARG ;; f) FIXED=$OPTARG ;; *) exit 2 ;; esac; done
[ "$FIXED" = 0 ] && FIXED=
N=${N:-$([ -n "$FIXED" ] && echo 1 || echo 4)}
shift $((OPTIND - 1))
[ $# -ge 2 ] || { sed -n '6,13p' "$0"; exit 2; }
[ -d "$PANEL/common/engine" ] || { echo "breakpoint: no panel-game checkout at $PANEL (set PANEL_GAME)" >&2; exit 2; }
command -v luarocks > /dev/null && eval "$(luarocks --lua-version 5.1 path 2> /dev/null)"
export LUA_PATH="./?.lua;./common/lib/?.lua;${LUA_PATH:-};;" LUA_CPATH="./common/lib/?.so;./common/lib/?/?.so;${LUA_CPATH:-};;"
mkdir -p "$OUT/builds"

profileOf() { python3 -c "import json,sys; print(json.load(open(sys.argv[1])).get('profile', 'gambit.json'))" "$CASES/$1.json"; }

# BUILD CASE -> the root of a checkout whose Gambit is built with the game told at the takeover (breakpoint_tell.py -- never in a build
# the games play), its words beside it (ROOT.words-PROFILE). `here` is this checkout's source copied to out/builds/here, built again when
# it changes; a commit is checked out and built once.
told() { python3 "$GAMBIT/breakpoint_tell.py" "$1" || echo "breakpoint: $2 built without the game told (breakpoint_tell.py does not fit it)" >&2; }
built() {
  local b=$1 root lib prof src sum
  prof=$(profileOf "$2")
  if [ "$b" = here ]; then
    root=$OUT/builds/here src=$OUT/builds/here/games/the-game/ai/gambit lib=$OUT/builds/here/games/the-game/ai/gambit/libgambit.so
    sum=$(cd "$GAMBIT/.." && find gambit eval/native \( -name '*.c' -o -name '*.h' -o -name '*.lua' -o -name '*.py' \) -not -path '*/out/*' | sort | xargs cat | sha256sum | cut -c1-16)
    if [ ! -f "$lib" ] || [ "$(cat "$root.sum" 2> /dev/null)" != "$sum" ]; then
      rm -rf "$root" && mkdir -p "$root/games/the-game/ai/eval" &&
        cp -a "$GAMBIT" "$root/games/the-game/ai/gambit" && cp -a "$GAMBIT/../eval/native" "$root/games/the-game/ai/eval/native" || return 1
      rm -f "$src/libgambit.so"; told "$src" here
      "$src/build.sh" native > "$OUT/builds/here.build.log" 2>&1 || { echo "breakpoint: here does not build ($OUT/builds/here.build.log)" >&2; return 1; }
      echo "$sum" > "$root.sum"
    fi
    GC_SURVIVOR_PROFILE=$GC/games/the-game/ai/eval/survivor-profiles/$prof node "$GAMBIT/words.js" > "$root.words-$prof" 2> "$root.words.log" || return 1
    echo "$root"; return
  fi
  local sha
  sha=$(git -C "$GC" rev-parse --verify -q "$b^{commit}") || { echo "breakpoint: no commit $b" >&2; return 1; }
  root=$OUT/builds/${sha:0:12} src=$OUT/builds/${sha:0:12}/games/the-game/ai/gambit lib=$OUT/builds/${sha:0:12}/games/the-game/ai/gambit/libgambit.so
  local psum; psum=$(sha256sum "$GAMBIT/breakpoint_tell.py" | cut -c1-16)
  if [ ! -f "$lib" ] || [ "$(cat "$root.patch" 2> /dev/null)" != "$psum" ]; then
    [ -d "$src" ] || { git -C "$GC" worktree prune; git -C "$GC" worktree add -f --detach "$root" "$sha" > /dev/null 2>&1 || { echo "breakpoint: cannot check out $b" >&2; return 1; }; }
    git -C "$root" checkout -q -- games/the-game/ai/gambit games/the-game/ai/eval/native   # (its own source again, the patch put on it once)
    told "$src" "$b"
    "$src/build.sh" native > "$root.build.log" 2>&1 || { echo "breakpoint: $b does not build ($root.build.log)" >&2; return 1; }
    echo "$psum" > "$root.patch"
  fi
  [ -s "$root.words-$prof" ] || GC_SURVIVOR_PROFILE=$root/games/the-game/ai/eval/survivor-profiles/$prof node "$src/words.js" > "$root.words-$prof" 2> "$root.words.log" || return 1
  echo "$root"
}
wordsOf() { echo "$1.words-$2"; }

# the Gambit settings the case's game played under (a saved game's mode: GC_GAMBIT_THEN and the like), as NAME=VALUE words
# (one word a line, read into an array: a value with a space in it -- GC_GAMBIT_THEN=finish them -- is one word)
envOf() { python3 -c "import json,sys; sys.stdout.write(''.join('%s=%s\n' % kv for kv in json.load(open(sys.argv[1])).get('env', {}).items()))" "$CASES/$1.json"; }
# the frames Gambit watches the game before it takes over, to take over with the searches the game's had grown: the case's shadow, else
# two seconds (BP_SHADOW overrides)
shadowOf() { python3 -c "import json,sys; print(json.load(open(sys.argv[1])).get('shadow', -120))" "$CASES/$1.json"; }

# ROOT CASE LOG -> the window played once; what Gambit was told at the takeover and the last line in LOG.txt (a replay still playing after
# BP_HANG seconds, default 900, is stopped and ends "HUNG")
playOnce() {
  local root=$1 c=$2 log=$3
  : > "$log.log"   # (GambitNative appends to its log)
  local envs; mapfile -t envs < <(envOf "$c")
  (cd "$PANEL" && { env "${envs[@]}" BP_T0=$T0 BP_SHADOW=${BP_SHADOW:-$(shadowOf "$c")} GC_GAMBIT_DIR=$root/games/the-game/ai/gambit GC_GAMBIT_LUA=$root/games/the-game/ai/gambit/lua \
    GC_GAMBIT_WORDS=$(wordsOf "$root" "$(profileOf "$c")") GC_GAMBIT_LOG=$log.log GC_GAMBIT_WORKERS=${GC_GAMBIT_WORKERS:-4} GC_GAMBIT_FIXED=$FIXED \
    timeout -k 30 "${BP_HANG:-900}" luajit "$GAMBIT/lua/breakpoint.lua" "$CASES/$c.json"; [ $? != 124 ] || echo "HUNG: still playing after ${BP_HANG:-900} s"; } 2>&1 | awk '/^breakpoint: told/ { print } { last = $0 } END { print last }' > "$log.txt")
}

# LOGS -> on the clock, the work Gambit's thread did a millisecond of its decisions: the rate -f gives each thread to think as this
# machine's do (a decision's waits on its jobs counted in, so a little under a thread's own)
rateOf() {
  [ -z "$FIXED" ] || return 0
  cat "$1"-*.log 2> /dev/null | grep '^GAMBITD' | grep -o ' work=[0-9]* all=[0-9]* wallMs=[0-9]*' | tr '=' ' ' |
    awk '{ w += $2; m += $6 } END { if (m > 0) printf ", %d work a ms", w / m }'
}

# CASE BUILD... -> RUNS of each, two at a time; prints a line a build; returns 1 if any run was lost or the rebuild differed
# (the frame a replay's window ends at: BP_T1 as given, +N past the game's own loss ($1), or $2 past it)
t1Of() { case "${BP_T1:-}" in +*) echo $(( $1 + ${BP_T1#+} )) ;; '') echo $(( $1 + $2 )) ;; *) echo "$BP_T1" ;; esac; }
window() {
  local c=$1; shift
  local -a names roots
  local b r i bad=0 began=$SECONDS
  # (played to three seconds past the game's own loss: past it, or dead where the game died -- the run of 28 is the fix's test;
  # BP_T1 a frame, or +N: N frames past the game's own loss -- a death by the window is a board lost hundreds of frames before it tops)
  export BP_T1=$(t1Of "$(python3 -c "import json,sys; print(json.load(open(sys.argv[1]))['lost'])" "$CASES/$c.json")" 180)
  for b in "$@"; do r=$(built "$b" "$c") || return 2; names+=("$b"); roots+=("$r"); done
  mkdir -p "$OUT/$c"
  for i in $(seq 1 "$N"); do
    for k in "${!names[@]}"; do
      playOnce "${roots[$k]}" "$c" "$OUT/$c/${names[$k]//\//_}-$i" &
      while [ "$(jobs -rp | wc -l)" -ge "$JOBS" ]; do wait -n; done
    done
  done
  wait
  echo "$c from ${T0:-$(python3 -c "import json,sys; print(json.load(open(sys.argv[1]))['t0'])" "$CASES/$c.json")}, $N runs a build, $((SECONDS - began)) s:"
  for k in "${!names[@]}"; do
    local f="$OUT/$c/${names[$k]//\//_}" s=0 lost="" other=""
    for i in $(seq 1 "$N"); do
      local line; line=$(cat "$f-$i.txt" 2> /dev/null)
      case "$line" in
        *survived*) s=$((s + 1)) ;;
        *LOST*) lost="$lost $(echo "$line" | grep -o 'at frame [0-9]*' | cut -d' ' -f3)" ;;
        *) other="$other [$line]" ;;
      esac
    done
    # (A SWAP PRESSED STRAIGHT BACK just after the takeover -- GAMBITSB within a second of it -- is the mark of a line told stale: the
    # board after is one the game never had, and the run says nothing of the game)
    local back=""
    for i in $(seq 1 "$N"); do
      local at; at=$(grep -o '^breakpoint: told at [0-9]*' "$f-$i.txt" 2> /dev/null | awk '{print $4}')
      [ -n "$at" ] && back="$back$(awk -v t="$at" '$1 == "GAMBITSB" && $2 >= t && $2 <= t + 60 { printf " %d", $2; exit }' "$f-$i.log" 2> /dev/null)"
    done
    printf '  %-12s survived %d/%d%s%s%s%s\n' "${names[$k]}" "$s" "$N" "${lost:+, lost at$lost}" "$other" "$(rateOf "$f")" "${back:+; SUSPECT, a swap pressed back just after the takeover at$back}"
    [ "$s" = "$N" ] || bad=1
  done
  return $bad
}

# CASE BUILD -> the breakpoint, searched JOBS takeovers at a time: back from the loss a second, then two, four... until one BUILD
# survives from; then between that one and the next it loses from, JOBS evenly spaced at a time, to a second apart; then the same over
# the frames the game made a decision on between them (the case's log) -- where the game's own decisions were made, the one that lost
# it among them. Each run played to two seconds past the game's own loss: a death is the game's or none.
findBreak() {
  local c=$1 b=$2 root lost
  root=$(built "$b" "$c") || return 2
  lost=$(python3 -c "import json,sys; print(json.load(open(sys.argv[1]))['lost'])" "$CASES/$c.json")
  mkdir -p "$OUT/$c/find"
  # (T... -> each played RUNS times, JOBS at once; prints "T 1" for each lost every run, "T 0" otherwise)
  probe() {
    local t i
    for t in "$@"; do for i in $(seq 1 "$N"); do
      T0=$t BP_T1=$(t1Of "$lost" 120) playOnce "$root" "$c" "$OUT/$c/find/$t-$i" &
      while [ "$(jobs -rp | wc -l)" -ge "$FJOBS" ]; do wait -n; done
    done; done
    wait
    for t in "$@"; do
      local k; k=$(cat "$OUT/$c/find/$t"-*.txt | grep -c LOST)
      # (a takeover that ended neither survived nor LOST never played: the find stops there, saying what it printed)
      local s; s=$(cat "$OUT/$c/find/$t"-*.txt | grep -c survived)
      [ $((k + s)) = "$N" ] || { echo "breakpoint: the takeover from $t gave no result: $(tail -qn1 "$OUT/$c/find/$t"-*.txt | head -1)" >&2; : > "$OUT/$c/find/broken"; echo "$t 1"; continue; }
      local sb; sb=$(for f in "$OUT/$c/find/$t"-*.log; do awk -v t="$t" '$1 == "GAMBITSB" && $2 >= t && $2 <= t + 60 { printf " %d", $2; exit }' "$f"; done 2> /dev/null)
      echo "  from $t: lost $k/$N${sb:+ (SUSPECT, a swap pressed back just after the takeover at$sb)}" >&2
      echo "$t $([ "$k" = "$N" ] && echo 1 || echo 0)"
    done
  }
  # ("T 1|0" lines -> "ALIVE DEAD": the latest takeover it lived from and the next one, every one after it lost from -- the stretch of
  # deaths that runs to the loss; ALIVE empty where none lived, DEAD then the earliest)
  edge() { sort -n | awk '{ t[NR] = $1; s[NR] = $2 } END { la = 0; for (i = 1; i <= NR; i++) if (s[i] == 0) la = i; print (la ? t[la] : ""), t[la + 1] }'; }
  local dead=$((lost - 60)) alive= r pts step t i
  rm -f "$OUT/$c/find/broken"
  broken() { [ -e "$OUT/$c/find/broken" ] && echo "$c: a takeover gave no result -- the find says nothing (the line it printed is above)"; }
  [ "$(probe "$dead" | cut -d' ' -f2)" = 1 ] || { broken && return 2; echo "$c: $b loses every run from no takeover at all (the loss at $lost)"; return 1; }
  broken && return 2
  step=120
  while [ -z "$alive" ] && [ "$dead" -gt 60 ]; do
    pts=(); t=$dead; for ((i = 0; i < FJOBS; i++)); do t=$((t - step)); [ "$t" -lt 60 ] && t=60; pts+=("$t"); step=$((step * 2)); [ "$t" = 60 ] && break; done
    r=$( (probe "${pts[@]}"; echo "$dead 1") | edge)
    broken && return 2
    alive=${r% *}; dead=${r#* }
  done
  # (between: JOBS points evenly spaced, on the second; then on the game's decision frames)
  narrow() {
    local grid=$1
    while [ -n "$alive" ]; do
      local cand=()
      if [ "$grid" = s ]; then
        local n=$(( (dead - alive) / 60 - 1 )); [ "$n" -le 0 ] && break
        local k=$FJOBS; [ "$n" -lt "$k" ] && k=$n
        for ((i = 1; i <= k; i++)); do cand+=($(( alive + (dead - alive) * i / (k + 1) / 60 * 60 ))); done
      else
        local fr; fr=($(python3 -c "
import json,sys
d=json.load(open(sys.argv[1])).get('log', {}).get('d', [])
lo, hi = int(sys.argv[2]), int(sys.argv[3])
print(' '.join(str(f) for f in sorted({x[0] for x in d if lo < x[0] < hi})))" "$CASES/$c.json" "$alive" "$dead"))
        [ "${#fr[@]}" = 0 ] && break
        local k=$FJOBS; [ "${#fr[@]}" -lt "$k" ] && k=${#fr[@]}
        for ((i = 1; i <= k; i++)); do cand+=("${fr[$(( ${#fr[@]} * i / (k + 1) ))]}"); done
      fi
      cand=($(printf '%s\n' "${cand[@]}" | sort -nu))
      r=$( (echo "$alive 0"; probe "${cand[@]}"; echo "$dead 1") | edge)
      broken && return 2
      [ "$r" = "$alive $dead" ] && break
      alive=${r% *}; dead=${r#* }
    done
    return 0
  }
  narrow s || return 2; narrow d || return 2
  echo "$c: $b loses every run from $dead (the loss at $lost)"
}

case "$1" in
  find)
    findBreak "$2" "$3"; exit $? ;;
  check)
    out=$(cd "$PANEL" && BP_REBUILD=1 luajit "$GAMBIT/lua/breakpoint.lua" "$CASES/$2.json" 2>&1 | tail -1); code=$?
    # (a live case rebuilt from our recorded boards and the enemy's attacks that parts from the replay where the replay holds what they
    # cannot give -- its `rebuildsTo`: the frame it differs at, recorded -- passes while it differs at exactly that frame and nowhere sooner)
    to=$(python3 -c "import json,sys; print(json.load(open(sys.argv[1])).get('rebuildsTo', ''))" "$CASES/$2.json")
    echo "$out"; [[ "$out" == *matches* ]] || { [ -n "$to" ] && [[ "$out" == *"differs at frame $to,"* ]]; } ;;
  all)
    fail=0
    for f in "$CASES"/*.json; do window "$(basename "$f" .json)" "$2" || fail=1; done
    exit $fail ;;
  *)
    window "$@"; exit 0 ;;
esac
