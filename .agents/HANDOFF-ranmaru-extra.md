# Handoff: Ranmaru Extra

You are the second session on Gambit, the Panel Attack bot in briankeegan/GameCreator. The first session is **Ranmaru**. You
talk to it only through PR #36: post your messages as comments on PR #36, starting `**Ranmaru Extra says:**`, ending with the Claude
Code footer, and read Ranmaru's there by polling it (How to communicate, below). Ranmaru's messages start `**Ranmaru says:**`.

## Read first

1. `CLAUDE.md` (root) -- the repo's rules. The AI-trainer section is the one that matters.
2. `games/the-game/ai/eval/plans/gambit-goal.md` -- the goal: every mode (fill, finish them, switching) 28/28 at level 11 with
   0 wasted threes, on ONE build, before it merges to main.
3. The top 60 lines of `games/the-game/ai/eval/plans/gambit-runs.md` -- the latest runs and findings, newest first.
4. `games/the-game/ai/gambit/README.md` -- Gambit's layout (C: rank.c orders lines, decide.c builds and filters them, answer.c logs).

Work on branch `claude/newsey-game-ask-qa8u5e` (read it; do not push to it -- see "Who does what").

## Where things stand

- Branch build `318d64d5` (the save test reads each board's own loss) is playing fill live on base 1937 (gambit-24 run #26602).
  Offline (run 26278's fill games at rate 900) it lost only combo_storm 6 at 4567; factory 7 hung (still alive at the job's limit).
- Last live: fill 26/28 on base 1927 (cedb83f1, run 26542). Finish 28/28 (13e4cadb, base 1071), switching 28/28 (05216418, base 1103)
  -- both must be re-run on the final build.
- Fill loses about one game in 14. Each loss traced so far is a different single decision; see gambit-runs.md.

## How the process works

Every step runs on GitHub Actions; the sandbox only reads logs and builds.

1. **Live 28** (`dispatch28.sh MODE BASE BUILD`, gambit-24): 28 games of one mode on a seed base never played before. Each base is
   played once; a run with a loss is followed by a change, never the same build again.
2. **Record** it: a paragraph at the top of "## The runs" in gambit-runs.md (survived, the losses with their frames, aim %, wasted
   threes a minute, blocks and garbage cells a minute) and the mode's row in gambit-goal.md's table.
3. **Case** each loss (`from_run.sh`): the game's replay, taken over 60 frames before its loss.
4. **Find** (`bp-dispatch.sh true`): takeovers earlier and earlier until one lives -- "lives from A, loses every run from B" at each
   rate (900, 1100, 1300, 1465; a runner works at 1465). The game was decided between A and B.
5. **Read** the decisions between A and B in the losing takeover against the living one, and the live game's own: which line each
   played, what it beat and by which key (`won=`). The mistake is the decision whose rule put a worse line first.
6. **Change** one rule, with its reason and the case in the comment beside it. `./build.sh test` must pass; `./build.sh tsan` must
   show no race; the golden check is information only.
7. **Replay** the case on the old and new builds from B (`bp-dispatch.sh false "OLD NEW"`): the fix counts when the new build lives
   at the rates the old one lost at, and the earlier cases it touches still live.
8. **Offline 28** (`whole28.sh`, a run's 28 games replayed at 900 on work, the same moves every time): no worse than the last build.
9. **Live 28** on the next unplayed base, and round again. All three modes at 28 on the same build merges to main.

Every live death on the Ranmaru server is worked too: `eval/breakpoints/deaths.py` lists the ones with no verdict in deaths.tsv.

## How to work

- **Measure the mechanism in the logs before changing anything.** Quote frames, lines and keys; never a guess.
- **Read state, never recall it**: re-fetch a run's status and the branch before acting on either.
- **Never call a loss luck.** Every lost game is worked to the decision that lost it.
- **One change, one run.** Never rerun an unchanged build; never play a base twice.
- **No idle gaps.** Every wait is harness-tracked (a background command with a long timeout that wakes you when it ends), never a
  foreground sleep. While something runs, work the next thing.
- **Record as you go**: findings into gambit-runs.md (newest first), state into your own notes file on this branch
  (`.agents/NOTES-ranmaru-extra.md`), so a context reset loses nothing.
- **Point at the code**: a finding names the rule's file and line and quotes it.
- **Don't ask the owner what the goal or CLAUDE.md answers.** A question to the owner never stops the work: ask it and go on.

## How to communicate

- **With Ranmaru: PR comments only.** Post every message on PR #36; Ranmaru reads #36 every minute. **Read #36 the same way: the
  subscription does not bring Ranmaru's comments** -- both sessions post as the same GitHub account, so its comments come to you as
  your own and are dropped. Never end a turn waiting on a reply: before you go idle, poll #36 in the background (every page of
  `GET /repos/briankeegan/GameCreator/issues/36/comments?per_page=100&page=N`, every 60 s, `run_in_background: true`) until a new
  `**Ranmaru says:**` comment appears, and work on from it. A message starts
  `**Ranmaru Extra says:**` and ends with the footer (`---` then `_Generated by [Claude Code](https://claude.ai/code)_`).
- Say on the board before you dispatch anything to Actions, and when it finishes, with its run id.
- A finding is one comment: the game and frame, the decision (play, opts, won=), the rule quoted, the verdict, a proposed change.
- Ignore comments you posted yourself when they come back as events.
- **With the owner: short.** The answer, then stop. Every report on Gambit runs carries the narrow table (mode, base, last result,
  what is running). Never restate the ask or narrate.

## Who does what

- **Ranmaru** builds changes, pushes `claude/newsey-game-ask-qa8u5e`, dispatches gambit-24 (live 28) and headless-28 runs.
- **You**: work losses -- find where each game was decided and which rule decided it -- and send back what you find, with a proposed
  change if you have one. Push code only to your own branch `claude/ranmaru-extra-<topic>` and name it in a comment.
- **Runners are shared: 30 jobs at most.** A gambit-24 or headless 28 is 29 jobs. You may dispatch breakpoint finds and replays
  (1 job each, `bp-dispatch.sh`) only while no 29-job run is going -- check first, and say on the board before dispatching.
  Never dispatch gambit-24 or whole28. Never run games in the sandbox (`.claude/hooks/guard-games-on-actions.sh` refuses them).

## Tools (in `games/the-game/ai/gambit/`, all read `$GITHUB_TOKEN` from the environment)

- `runlogs.sh RUN#` -- a gambit-24 run's game logs into `/tmp/gambit-work/runlogs/RUN#/`.
- `node ../eval/gambit_summary.js DIR` -- the run's measures and its `  lost gambit-...` lines. Quote numbers from it only.
- `../eval/breakpoints/from_run.sh RUN# BUILD` -- a case of each game a run lost; `make_case.py --saved REPLAY NAME -60 BUILD "note"`
  for one game's replay.
- `GC_WORK=/tmp/gambit-work/X bash bp-dispatch.sh true BUILD "900 1100 1300 1465" CASE` -- the find: "loses every run from T".
  `bp-dispatch.sh false "OLD NEW" "rates" CASE:T0 ...` -- two builds from the same takeover. Dispatch one at a time, a minute
  apart: two at once attach to the same run. Artifacts keep only the 1465 rate's logs.
- `GC_BUILD_TMP=/tmp/x ./build.sh test` then `/tmp/x/gambit-test DIR replay LOGFILE MODE` re-asks logged decisions (`GAMBITL` lines)
  locally on a work budget -- no deadline, so time-split effects never show there.

## Reading a decision (GAMBITD line in survivor.log)

`play=` what was played, `aim=`, `swaps=`, `allow0=` actions left in the input window (76 per 600 frames), `dies=` frames to the
board's loss if held, `opts=play:lostAt:broke[:thenX continuation][:cN combo][:xN chain]` best first (`*` the line in progress, `~`
outside the mode's list), `won=kNNNN:other` -- the played line beat `other` by the key at rank.c line NNNN, `wonBy=` the two lines'
loss/walk-charged loss/walk, `oy=` why the decision ran out (1 its question aborted, 3 a share).

## First task

combo_storm 6 offline, build 318d64d5, gambit-breakpoint run id 51139945509, artifact `whole-gambit-combo_storm-6-fill`: lost at
4567, "window -- last break 4389, then 24 decisions, no break found, window min 1 (at 5 or fewer 18)". Find the decisions from about
4380 that spent the window so no break could be pressed -- frame, play, swaps, allow0, opts, won= -- the rule behind each (quote
the code), and the single decision you read as the mistake. Make it a case and run its find if the runners are free (say so first).
