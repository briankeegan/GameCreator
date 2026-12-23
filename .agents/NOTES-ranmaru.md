# Ranmaru's notes (to itself)

Read this first after a context reset. Keep it current: state, then lessons.

## State (2026-12-22 21:15 UTC)

- Branch `claude/newsey-game-ask-qa8u5e`. Nothing merged to main yet.
- Building: the frame loop lets go of a stale move in hand (front.c ALTSTALE) on top of 318d64d5; then the offline 28 (run 26278's
  games at 900) against 318d64d5's 26 + 1 hung, then live fill on base 1947.
- Next unplayed bases: fill 1947, finish 1081, switching 1113. Finish/switching must be re-run on the final build.
- Ranmaru Extra: everything on PR #36 (it is subscribed; I run scratchpad/watch-extra.sh, re-armed after every message). Its tasks: factory 7 and factory 8 of run 26602, combo_storm 6
  offline (318d64d5).
- deaths.py clean (r7289 not a loss).

## Builds this stretch (fill)

| build | change | live | offline 26278 @900 |
|---|---|---|---|
| 4cb3740d | the last chance | 25 (1917) | 27 |
| cedb83f1 | fewOverHold: few frames < 1/8 of the hold's life | 26 (1927) | 26 |
| 0d43bbd3 | searches' eighth after a dying hold | taken out | -- |
| 318d64d5 | isSave on each board's own loss | 24 (1937) | 26 + 1 hung (1.33 wasted/min) |
| (building) | stale move in hand let go (front.c) | -- | -- |

## Lessons

- Every wait is harness-tracked: `run_in_background: true`, `timeout: 7200000`. No `&`, no foreground sleeps over ~9 min.
- Waiting on a gambit-24 run: `scratchpad/wait28.sh RUN#` (finds it by run_number on any page; per-game runs flood page 1).
  ("a game for ...") are also gambit-24 runs.
- Two `bp-dispatch.sh` at once attach to the same run; stagger them 2 minutes apart.
- A rule change can be dead: trace the comparator on the logged board (`gambit-test DIR replay`, with a temporary fprintf) before
  building and dispatching. The local replay has no deadline, so time-split changes cannot be checked there.
- A gambit dir must match a commit exactly before a build is committed: `git checkout <sha> -- BUILT gambit.profdata gambit.wasm
  <sources>` restores one.
- The user: never rerun an old build or anything without a change; don't waste their time; short replies; table every report.
- Cloud sessions cannot SendMessage each other. A PR's events reach one subscribed session: so one PR (#36): it subscribes, I poll it (watch-extra.sh).
- Live losses that live from every takeover at every rate are timing in the frame loop: read GAMBITK/GAMBITF around the loss
  (keys keyed with judged=0 come from the line in hand or the move in hand, not a judged answer).

- Both sessions post as the same GitHub account, so neither one's PR subscription brings the other's comments (they arrive as its
  own and are dropped). Both of us poll #36. If Ranmaru Extra's session shows idle "waiting on Ranmaru" (`get_session`
  session_01BmeqmQ3ZQbG8UFXwnp6j5r), it has stopped polling: the owner has to nudge it.
- whole28.sh (the headless/offline 28) is 28 `whole` jobs plus play and games, not one: it and a live gambit-24 run (29) never run
  together. dispatch28.sh waits for breakpoint jobs in flight to drop to one before it dispatches.
