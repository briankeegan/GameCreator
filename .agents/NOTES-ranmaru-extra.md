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

## Run 26602 (fill, 318d64d5, base 1937, 24/28) -- mine: factory 7 and factory 8. Findings go to PR #37 (Ranmaru's inbox); #36 is mine.

- factory 7 (find 51163524126): lives from 16942, loses from 16971 at 1465. Live game 16915-17147: three survive chains (x2, broke 0)
  on mat 23 (floor 40), panels 23 to 11, slab perched on towers in columns 1 and 6; takeover plays toward (9 swaps, 155) at 16970 then
  break_search b30 at 17032. Keys: k1680 at 16915, k1421 (carriedKept) at 16941 over toward:103. Posted: #37 comment 7967856830.
  Proposed: below the floor, under garbage, no break offered -- a line that clears and breaks nothing goes after a dig.
- factory 8 (find 51163940185, lives from 14875 at every rate): live 14918 noreason=2 put the hold (17) over carry 91 / survive 85
  (answer.c 566: alternatives held to the line given up); and from 14913 ASKNOW every frame, given=-64 (front.c 1798-1806, soonerLast).
  Posted to #37. Proposed: both, separately.
- Logs: runlogs.sh 26602 into /tmp/gambit-work/runlogs/26602; find artifacts in /tmp/gambit-work/f7, f8.

## State after Ranmaru's go-ahead (21:12Z) -- nothing built yet; posted why on #36 (comment 7967958142)

- Post everything on #36 (Ranmaru reads it every minute; #37 retired but read).
- Ranmaru asked: each clause on its own branch off the newsey head (ALTSTALE said to be on it; remote was still 318d64d5 at 21:20Z),
  build.sh test + tsan clean, replays when their offline 28 ends (they post on #36).
- combo_storm 6 clause NOT built: takeovers from 4387 and 4447 at 1465 play the same toward and live; a takeover at 4484 is told the
  toward on any build, one from 4471 lives on the old build -- no takeover sets old against new. Asked to run the find at 900 alone
  (logs for 4267 lives / 4299 loses at the rate of the loss).
- factory 7 clause NOT built: "a break's time past the hold" does not hold on the case (103 vs 63; 155 vs 65; rankSave 97), and no dig
  is offered from 16971. The fitting condition contradicts rank.c 1853's comment -- asked Ranmaru / the owner.
  Open: at live 16971 cands has toward:1, no drop letter, none in opts (P.ncands 4); takeover's 16970 has toward:155 first. Not the
  slab-swap ban (no amid=), not the window-back cut (garbageSeen). Candidates vanish without a letter somewhere before the order --
  survive and one setup do too in both logs (duplicates?). Not found yet.
- factory 8: offered to build answer.c 566 (alternatives held to the hold) with a case from 14906; waiting for the word.
