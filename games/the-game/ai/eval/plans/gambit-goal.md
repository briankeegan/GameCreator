# Gambit: the goal

**Fill, finish them and switching each survive 28/28 at level 11, with 0 wasted threes, each mode played as it asks.** A mode is done
when it has played 28/28 once, on a seed base it had not played before (the owner). With all three done, the build is merged to
`main`.

The 28 games of a run: 8 combo_storm, 8 factory, 8 large_garbage and 4 endless (no garbage, six minutes; the board must not die of its
own rise). They are the real client's Training mode on the server's engine at level 11, with the game's own think and input budgets.

## Where it stands

| mode | base | last result | going |
| --- | --- | --- | --- |
| finish them | 1001 | f20c97c0 28/28, wasted threes uncounted (no run on the set-up count, front.c threeCells), aim 56% (run 24979) | -- |
| fill | 1757 | 5d1b0e06 (the three rule) 25/27, 99 wasted threes (6 saves, 93 unused), aim 57% (run 25227); main's play 26/28, 269 wasted, 58% (run 25205) | -- |
| switching | 1063 | f20c97c0 28/28, wasted threes uncounted (no run on the set-up count, front.c threeCells), aim 52% and 53% (run 25069) | -- |

Gambit on `main` is f20c97c0's play (sources 7629c5c6: the count of set-up threes added, the decisions the same): 28/28 in every mode, each on a base it had not played (fill 1717, switching 1063, finish them 1001).

## The order of work (the owner)

0. **Offense: each mode's aim share past 60% (the owner), then every mode to 28.** Fill met its aim on 60.5% of its attacks; finish
   them and switching on 73% and 64% of theirs without the chains the garbage makes falling on its own (the owner: 72% is great) --
   57% and about 52% with them, the garbage's chains no line can stop within the rules (the break first; never the board's own chain
   spoiled). Both are reported. Now every mode to 28/28 with 0 wasted threes, saves among them, offense held.
   Before that: **better offense (the owner, after finish them and switching reached 28 and the build was merged).** Survival is held at
   what it is -- a change set back on survival is not kept -- and each change is measured by the offense the runs report: the share
   of each mode's attacks that meet its aim, garbage cells sent a minute, blocks thrown a minute. Baseline (runs 16570 fill, 16526
   switching; fill's share from run 16616): fill 29% of attacks meet its aim (612 of 2086; of the rest, 2x chains 678, 4-combos
   298, chains longer than the room 293 -- 555 of them made by the board alone), finish them 44% (its eights 3%), the opener 44-67%
   (its 8+ chain 0%); 119 and 114 garbage cells a minute, 21 blocks a minute.
   Where it stands (b0739981): fill meets its aim with 75% of its attacks on a calm board and 43% under garbage, where its breaks are
   made: combos of four or more that break (the combo break from 30 panels -- moved to 35 or 40 it costs a game a run), 2x chains a
   three's break makes as the garbage falls, chains begun by a combo. The break search finds a break the list asks (a chain of three
   or more) in 2.9% of decisions under garbage; the planner's lines that meet an entry rarely break. After a switch into fill the same
   breaks make the same extras (37% met in its first 300 frames, a third of its attacks). The lever left: finding chains that break
   resting garbage -- a chain set up so a link of three or more lands beside the slab -- which neither the touch beam nor the planner
   sets out to build. Re-ranking what is found has been tried every way and moves nothing.
1. **The worst mode, each time.** The next change is for the mode with the fewest survived in its latest run. That mode is worked on
   until it is at about 27, then the next worst, until all three are at 27. Then all three go to 28, each change run on all three and
   checked for a mode it set back.
2. **One change, one run.** A change is committed, pushed and played once: the mode's 28 games, one round (`gambit-24.yml`: `fight` 1;
   `profile` gambit.json and `then` the mode, or gambit-switch.json for switching; `seed` the mode's base). A run with a loss is
   followed by a change, never by the same build again on that base.
3. **Every lost game is replayed from just before it died, before the fix and after it** -- on `gambit-breakpoint.yml`, never in the
   sandbox. `eval/breakpoints/from_run.sh RUN BUILD` makes a case of each loss; `find` gives the latest takeover the losing build dies
   from; `builds` plays the losing build against the fix from there, `fixed` a list of rates separated by spaces (1000 1200 1400 1550).
   A fix counts when it survives the rates the losing build died at; only then is it run 28 games.
4. **Seeds.** Each mode plays its own seed bases (PA_SEED = base x 100 + pattern x 10 + game), never another mode's. A 28/28 moves the
   mode on to its next unplayed base (finish them 521, switching 513, fill 487, and so on by 10).
5. **Every run is reported and recorded**: survived per pattern and the frames lost at, wasted threes, divergences, when it began and
   should end in ET on the 24-hour clock -- in the reply with the table above, and in `gambit-runs.md`.
6. **Everything runs on GitHub Actions.** The sandbox edits code and pushes; it plays no game.
7. **A question to the owner never stops the work**: ask it, and go on to the next fix.

## Measured every run (none ships worse than main)

- **Survived**, per pattern, and the frames each loss came at.
- **Wasted threes**: a clear of three that breaks no garbage, is no link of a chain, and sets nothing up (the owner: only a three that
  truly sets something up is no waste; everything else is wasted). A set-up is a three whose own line's payoff -- a break, a chain, a
  combo of four or more, within the count's time (front.c FOLLOW_FOR) -- clears a panel the three dropped (one above its cells when it
  cleared, under no garbage) -- a chain's payoff with the clear that began it. A three followed by another line's payoff, or by one that
  cleared nothing it dropped, is wasted, and so is the board's save. Target 0.
- **The truth held**: every board the frame loop predicts is the one the game makes. A run with any divergence is red.
- **The budgets**: 0 frames over the think budget, 0 keys dropped, 0 late moves.
- **The mode played**: the share of each mode's attacks that meet its aim; target 100%, 0% extra (a chain the garbage makes falling
  on its own, which no swap could stop, noted apart).
- **Never idle**: the share of decisions that hold and of half-seconds with no key pressed; target 5%.
- **No wasted input**: the share of a line's own actions pressed on lines not played out (GAMBITE); target under 10%.
- **Kill fast, and aggressive**: garbage cells sent a minute, the share of the game the enemy is topped out, and from its first
  top-out to its death. Finish them: eights and up a minute, and chains past 2x as few as can be.

## The rules set for it -- none changed without asking (the owner's)

- **Survival first; under garbage, the break first.** The mode's attacks are never switched off while garbage is on the board:
  breaking it first, they go on.
- **No wasted three.** Every swap is tested at the press (front.c wastedSwap); a three that wastes is refused and moved aside to a
  neighbouring pair the guard passes (repairSwap). **A three that saves is let through** (the owner): one the board is lost without and
  outlives with it, at the press (front.c savesBoard) or in the decision (decide.c isSave) -- and counted as a wasted three (the owner: not
  even saves). A mode is not done while its run has one, save or not. A three its own line pays off is let through and the line pressed on to its payoff.
  The decision chooses only lines the frame loop can play: the judge's test, the guard's and the count's are one.
- **The opener raises to 11 rows** (`gambit-rules.json` `raise.to`; the owner: not changed) and never waits: the first swap as soon as
  the game starts. Be ready to break the garbage when it lands.
- **Health is ignored**: every board is planned at `planHealth`. Topped out, there is always some stop.
- **Ready when everything lands**, with a plan of several steps if it takes them.
- **Nothing is assumed about garbage not yet shown, and Gambit sees only what the screen shows** (`gambit/lua/board.lua` `shown`):
  never the colours garbage converts into, never rows not yet dealt, never a pattern's size or rhythm.
- **Danger is the engine's clock**: how soon the rise or the garbage tops the board out, against the time the work in hand needs --
  never a fixed frame count. Every number comes from the engine.
- **Never spoil the board's own chain**: a line is judged on what the board ends up making, the cascade under way included.
- **Fill goes for chains, finish them for combos**, under garbage too. In finish them: survival first, then eights and up, then any
  other combo -- every combo before a three -- and a chain, if any, a 2x.
- **The material floor**: a line that makes the mode's first entry keeps it like any other, a break excepted.
- **Never idle**: if there is time, zip, flatten or set up -- never a sooner loss, never the next break pushed out of reach.
- **Efficiency**: a line begun is pressed to its end unless survival needs another; no set-up that builds nothing or walks far for
  little. Every set-up names what it builds (`aim=`).
- **Several ideas at once**: several chains or combos built at once, each continued on its own, then fired together (`search/ideas.c`).
- **The cursor walks the shortest way, and does things on its way**: the nearer move is the better one; never corner to corner with
  nothing done between.
- **No DAS** (the owner's movement rules, TODO.md M1): no direction is held to auto-repeat -- every walk is tapped a cell at a time
  (`core/nodes.h` NO_DAS).
- **Every answer arrives in time for its move**; a decision may think across frames.
- **Live deaths are read every session**: `https://ranmaru-stats.pages.dev/data/replay_r<N>.json.gz`; a loss's last decision carries
  `dies=1`. A live loss becomes a training pattern (`training-patterns/from_replay.py`).

## The modes (the owner's plan)

A fight opens with the opener (`survivor-profiles/gambit-rules.json` `opener`); after it, the mode is picked from the enemy's board,
read top to bottom (`attack`), its height counting panels and garbage alike. A line begun is carried to its end; the next line is the
new mode's. Training has no enemy, so there each mode is pinned by its profile. A mode plays its first entry, builds toward it otherwise, and takes a fallback
only where the board dies without it. Survival comes first; under garbage, the break comes first.

A chain going is carried on to the mode's target whenever the board survives it, by the closest moves, its next links set up while
the first clear still pops; a chain that has ended counts the size it ended at. The ideal line, always, breaks garbage between the
links it adds -- both at once before either alone. A four that breaks ranks after a three that breaks as much (the owner).

In a fight every decision's mode is the one the enemy's board calls for, debounced (the owner: a board flickering at a line does not
switch the mode back and forth): the enemy topped out calls finish them at once; any other change is played once the facts have called
it for a second (decide.c `MODE_DEBOUNCE`, 60 frames). `gambit_modes.js` re-picks it from each decision's logged `enemy=`, debounced
the same way, and counts the decisions that disagree; a fight with any is red. Past a switch, the line in progress is carried on only
where it meets the new mode's first entry or breaks garbage.

| mode | picked when | for | first | fallbacks, only where it dies without them |
| --- | --- | --- | --- | --- |
| opener | a fight's start, until either board tops out (its top row reached by panels or landed garbage, as the engine has it -- garbage queued or falling does not count) | pressure from the start: big chains only | 8+ chain | chain 6+, 4+ |
| time attack | no enemy | score alone: set up the biggest chain there is | 8+ chain | none: nothing under 8 |
| fill | the enemy's stack under 11 rows, not topped | fill the enemy to the top with chains (the owner: fill goes for chains) | the chain that fills it | none: chains only -- combos are finish them's |
| finish them | the enemy 2 rows from the top or topped out (its tallest column, garbage or panels, as the engine has it) -- whatever its stop time | small pieces it cannot absorb: each landing's shake under the stop it burns | combo 8, 9, 10 (two small pieces each) | combo 5, combo 6, then combo 4 (allowed, the least of them); chains last |
| big chain | the enemy's stack under 5 rows | it has room: one huge block, no combos | 8+ chain | chain 4+, carried on as far as it goes |
| build | the enemy's stack under 9 rows | steady medium attacks, no combos | 5-chain | 3-chain, 4-chain |
| pressure | the enemy's stack 9 rows or more | keep it high with quick 4-chains, no combos | 4-chain | 3-chain |

## Which test answers which question

Pick the test by the question; each answers one kind fast and the others slowly or not at all.

| question | test | how long | decides it |
| --- | --- | --- | --- |
| offense: aim share, cells, blocks, combos | the headless 28 (gambit-breakpoint `whole_run`: fill 19983, switching 20031) of the change against its baseline there | ~25 min | the same 28 games both times: any difference is the change |
| wasted threes, wasted moves | the headless 28, its logs read first (GAMBITW, GAMBITCV, GAMBITE: what ended each line) | ~25 min | it shows the waste ten times as often as live; count by cause before changing anything |
| survival | gambit-24 on a new base, beside the build it replaces on the same base (a paired control) | 15 min a run, 2-4 runs | the headless 28 does not predict it (28/28 there, 26 live); one run is +-2 games |
| a lost game, live or gambit-24 | one gambit-breakpoint job: the case from the game's start and from 25 s before, rates 900 to 1700 | ~15 min | the loss comes back: `find`, then the fix on that case. It does not: recorded and dropped |
| a game still playing past its time | the case alone, `t1` FRAME:SECONDS | ~15 min | it finishes alone: the runner's stall, not Gambit's |
| a mode short of 28 for a merge | new bases, one run each | 15 min a run | four runs two or more short is a survival problem: back to the survival row |

- **Measure before changing.** A change starts from a count in the logs that names the mechanism (b0739981: the threes let through
  on a line judged unpaid a decision later); a guess at a key is the slowest way there (the combo break moved, the window wait capped,
  the extra attack: each a run or three, each taken out).
- **Dispatch on commit.** The local checks (`./build.sh test`, the workers, `tsan`) run beside the run on Actions; a check that fails
  takes the commit out.
- **Runners: the headless 28 (30 jobs) and gambit-24 (29) never together; a gambit-breakpoint job (one) beside either.**

## How -- infra, not patches

- **Next infra: the games as the replays play them.** The games think on the wall clock, the replays on work (breakpoint_tell.py
  GC_GAMBIT_FIXED): of the last six losses, five lived taken over a second before them -- the same fact measured two ways. The plan:
  each decision's work set in units (a rate under every runner model's, so the answer comes early and is pressed on the frame it was
  for), the wall clock only a cap, and the frame loop asking each question on a frame the game's own clock fixes, never on the frame an
  answer happened to arrive -- then a game is the same game on every runner, and every death replays as it happened. The replay's
  build (breakpoint_tell.py) cannot be dropped into the real client: the client runs frames it does not ask the bot on (run 16996:
  2 to 4 bot frames in games of 23893 to 49209), so the game has to be driven frame by frame as lua/breakpoint.lua drives it.
- **Switching: each mode ready for the other.** A switch lands mid-plan: the old mode's set-ups fire under the new one (the 5 s
  after a switch: 15 more 3- to 6-chains per 100 attacks under finish, 12 more combos and 2x under fill) and the new mode starts
  from nothing (its first attack on aim about 2 s later than otherwise). The infra: the spare -- the other mode's attack kept one
  swap away, no line spending it, as the board's own chain is kept; the switch seen coming in a fight -- fill to finish is our own
  garbage landing, known from what is in flight; and the switch bench -- each switch of a run replayed from just before it, two
  builds on the same boards.
- **The 28 played headless, on work** (gambit-breakpoint `whole_run`: a gambit-24 run's number): each of the run's games rebuilt from
  its saved replay, Gambit taking over at frame 2 before any key is pressed and playing to 21600 on work, a job a game, then one report
  (`gambit_summary.js`). The same moves every run on any runner, so two builds play the same 28 games; about 23 minutes. A run saves its
  survived games' replays only with `panel_ref` 0fddef19 (the client keeping the replay at the cap): fill's set is run 19983,
  switching's 20031. The board the game makes is the one predicted in every game (0 divergences), survival and aim run as the live
  run's (fill 19983: 26/28 and 54% against 24/28 and 50%), but a line is put down with its three made two to three times as often, so
  it shows wasted threes ten times as often (26 against 2) -- the same mechanism, more of it. A change's verdict on survival is still the
  live 28.
- **Gambit is its own program, in C**, in `games/the-game/ai/gambit/` (its layout: `gambit/README.md`). One judge (`judge.c`,
  `outcome.c`), one ranking (`rank.c`), one set of rules handed to every search (`rules.c`), one clock (`core/clock.h`).
- **When something fails, find where two things measure the same fact differently, and make them one.**
- **The true test is that things survive**: the 28 games. A test is kept only where it holds something the games cannot.
- Before a commit: `./build.sh test`, `GC_GAMBIT_WORKERS=2 ./build.sh test`, `./build.sh tsan` (0 warnings), `./build.sh`; BUILT,
  gambit.profdata and gambit.wasm go in with the sources.
- **One 28-game run at a time**, read as its games finish; a run made stale by a newer change is cancelled at once.
- **The runners: skip by model, never by vendor.** A slower CPU model searches less in the same time. Each game job reads its model
  (`cpu.txt`); on a model listed in `gambit-24.yml` it dispatches the game again before it starts, until it lands on one that plays.
- **The default bot still survives its 24**: it shares the engine and the searches.
- **Main deploys the bots, and only a build at 28/28 in every mode reaches it (the owner)**: fill, finish them and switching each
  play 28/28 on the same build before it is merged; until then every change stays on the branch. A change that only logs or reports
  waits with them. Bot fights and deploys are the owner's.

## Open questions for the owner

- A material reserve before garbage lands, and how many panels.
- Whether the chain modes build their chains on their own stack only, or may fire the chains garbage colours make without breaking.
