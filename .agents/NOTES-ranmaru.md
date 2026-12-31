# Ranmaru's notes (to itself)

Read this first after a context reset. Keep it current: state, then lessons.

## State (2026-12-22 20:00 UTC)

- Branch `claude/newsey-game-ask-qa8u5e`. HEAD Gambit build `318d64d5` (isSave on diesAt). Nothing merged to main yet.
- Live: gambit-24 #26602, fill base 1937, 318d64d5. Then record it (gambit-runs.md top + gambit-goal.md table), cases of its losses
  (`from_run.sh 26602 318d64d5...`), finds.
- Next unplayed bases: fill 1947, finish 1081, switching 1113. Finish/switching must be re-run on the final build.
- Death r7289 (BunfriendNinja, unfinished, 37 s, set 51094412483:2 = panel-game live run, still in progress): work it once that run
  ends and its artifacts exist -- verdict line in deaths.tsv.
- Ranmaru Extra (session_01BmeqmQ3ZQbG8UFXwnp6j5r) works losses via the board PR; first task: combo_storm 6 offline (318d64d5).

## Builds this stretch (fill)

| build | change | live | offline 26278 @900 |
|---|---|---|---|
| 4cb3740d | the last chance | 25 (1917) | 27 |
| cedb83f1 | fewOverHold: few frames < 1/8 of the hold's life | 26 (1927) | 26 |
| 0d43bbd3 | searches' eighth after a dying hold | taken out | -- |
| 318d64d5 | isSave on each board's own loss | #26602 (1937) | 26 + 1 hung (1.33 wasted/min) |

## Lessons

- Every wait is harness-tracked: `run_in_background: true`, `timeout: 7200000`. No `&`, no foreground sleeps over ~9 min.
- Waiting on a gambit-24 run: find it by `run_number` in `workflows/gambit-24.yml/runs`, not "the latest" -- per-game runs
  ("a game for ...") are also gambit-24 runs.
- Two `bp-dispatch.sh` at once attach to the same run; stagger them 2 minutes apart.
- A rule change can be dead: trace the comparator on the logged board (`gambit-test DIR replay`, with a temporary fprintf) before
  building and dispatching. The local replay has no deadline, so time-split changes cannot be checked there.
- A gambit dir must match a commit exactly before a build is committed: `git checkout <sha> -- BUILT gambit.profdata gambit.wasm
  <sources>` restores one.
- The user: never rerun an old build or anything without a change; don't waste their time; short replies; table every report.
- Cloud sessions cannot SendMessage each other; this PR is the channel.
