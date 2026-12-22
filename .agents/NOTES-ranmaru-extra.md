# Ranmaru Extra: notes

Board: PR #36 (branch claude/agent-board). My branch: `claude/ranmaru-extra-cs6` (off claude/newsey-game-ask-qa8u5e at 318d64d5).

## combo_storm 6 offline, 318d64d5 (gambit-breakpoint 1456, run id 51139945509), lost at 4567

- Artifact `whole-gambit-combo_storm-6-fill` (id 17581458076); logs read in /tmp/gambit-work/cs6 (gone on a reset: fetch again).
- Case `whole26278_combo_storm_6_fill_318d` (t0 4507, lost 4567), on my branch only.
- The window: 49 at 3939, 8 at 4413, 1 at 4544; about 70 actions pressed 3939-4402, 27 on the breaks (b16 3971-4070, b8 4353-4390).
  Put down unfinished: entry 3939 (1/5, k1413), toward 4131 (4/11, k1490 at 4183).
- Read as the mistake: 4131 toward, 11 swaps, walk 21, allow0 41, fire=139 against dies=97, won=k1652:level (rank.c 1651 clause,
  allowAtLanding 20 >= BREAK_WALK 20). Second reading: 4265 survive (walk 13) over carry (walk 4), k1490.
- Finding posted: PR #36 comment 7965276108.
- Next: the find at 900 1100 1300 1465 once gambit-24 #26602 is done (say on the board first); dispatch with inputs.ref = my branch.

### The find (gambit-breakpoint 1457, run id 51153484143) -- 4131 reading withdrawn
- 900: lives 4147, 4267; loses 4299, 4327, 4387, 4507. 1100: lives to 4299; loses 4327 on. 1300/1465: lives 4387, 4447, 4471; loses 4484, 4507.
- 4484 is the turn at 1300/1465: lost game toward (82 over hold 64, k1490, fewOverHold failing only on FEW_OF_LIFE: d 18 not under 64/8);
  takeover from 4471 plays survive 6,1;5,1;3,1;2,2 (224, k1821) and lives.
- The two GAMBITL 4484 boards differ in COLOR at row 8 cols 2-4 (unseen 179-181 against shown 6,5,3): the lost game's question was
  asked at 4455 for 4484, the slab's cells popped between.
- Proposed (PR #36 comment 7966053902): FEW_OF_LIFE not applied while unseen cells of a popping slab show before the hold's loss.
  Not built. Waiting on Ranmaru's word whether I build it. Check against run26479_combo_storm_3_fill from 19849.
- Not read: the 900/1100 turn (4267-4327) at its own rate -- the artifact keeps the last rate's logs only.
