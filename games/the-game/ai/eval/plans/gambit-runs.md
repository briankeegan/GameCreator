# Gambit: the runs

Every run and replay of Gambit, as recorded. The goal and how to work toward it: `gambit-goal.md`. A new run is added at the top of "The runs".

## The runs

   e344df47 (2ee44b2b's build): fill 26 on base 2027 (run 27463, panel_ref 0fddef19; 0 divergences; as judged 1 swap late in 1 game,
   3 frames) -- factory 2 at 1098 (board: last break 970, then 21 decisions with no break found, topped in 48 of its last 50), factory
   7 at 5072 (board: last break 4601, the window at 0 to 3 from 4637 to 4777 after a clear chaining 2 put over the hold at 4637, lost
   later 243 against 171). 56% met its aim (965 of 1720); 23.0 blocks and 133 garbage cells a minute; 192 wasted threes (1.23 a
   minute), 4 of them the board's save. The run's checks job red on three live cases not rebuilt under panel_ref 0fddef19 (r5207,
   r5484, r5541), no game. Cases run27463_factory_2_fill and run27463_factory_7_fill; their finds next.
   Factory 7 (gambit-breakpoint 51365473705, 51409459227, 51410581577): e344df47 survives from 5013, 4800 and 4623 at 900, 1100,
   1300 and 1465 -- no replay. Factory 2 (51365469546): loses from 989 at 900 and 1300, from 1039 at 1465, survives from 979 at all
   three. Live, from 989 to 1066, the break search carried on 60 lines (br=0/t1/r60) and found no break in 21 decisions; from the
   takeover at 979, 10 carried, the wider beam found a break of four swaps from the board's own first swaps at 1011 (br=1/4/r10/w1/
   fresh: 5,1 5,2 4,3 4,4), pressed and survived. Carried lines take up to half the beam. b4653862's headless 28 (51366086592): 27/28
   (factory 4 at 9388), 56% met its aim (1011 of 1801), combos of four 182 to 241: taken out. Next, d05c0a55 (build eaa7d1e9): the wider
   beam's job searches from the board's own first swaps alone. Its replay of factory 2 (51411640463, 51413356659): from 989 e344df47
   lost at 900 and 1300 and eaa7d1e9 survived both; at 1465 both survived from 989 and both lost from 1039 -- that takeover's first
   decision had 8 ms (br=0/t1/cut, 2 deep) and cut the line it carried from its watcher, one the live game never began (code 26,
   amid the garbage). Its headless 28 (run 26278's fill games at 900, gambit-breakpoint 51413517370): 28/28; 57% met its aim (1049 of
   1840); 220 wasted threes (1.32 a minute), 12 of them the board's save; 23.2 blocks and 134 garbage cells a minute; 0 divergences --
   e344df47's numbers. Fill on 2037: 26 (run 27528, panel_ref 0fddef19; 0 divergences; none keyed late) -- combo_storm 6 at 10806
   (board: last break 10544, then 18 decisions with no break found, panels 19 to 11, ready at the landing), large_garbage 6 at 12713
   (board: last break 12350, then 48 decisions with no break found, lines 23 deep, panels 15 to 18, topped in all 89 of its last 1200
   frames). 54% met its aim (986 of 1819); 23.1 blocks and 133 garbage cells a minute; 181 wasted threes (1.12 a minute), 2 of them
   the board's save. Cases run27528_combo_storm_6_fill and run27528_large_garbage_6_fill; their finds next.
   Both losses, one key: below the material floor the attack first (k1440) puts the line in progress, a break, down for a chain of
   three breaking the same garbage, and the chain spends the next break's panels. combo_storm 6 at 10544: survive x3 breaking 4 (lost
   257) over the carry x2 breaking 4 (212), mat 18 -- panels 19 to 6 by 10725, no break after. large_garbage 6 (Ranmaru Extra):
   extend x3 over the carry at 11899 (24 panels) and 11984, each breaking the same row of six -- 9 panels by 12095, two rows of
   panels under every slab after; at the end the converted row's saving colour is unseen until the pop's last frames. The break that
   pays (1463) comes after the attack first, and its noTime lets the dearer go first wherever the cheaper is lost within two breaks'
   time -- every decision of that game. Next: Ranmaru Extra's key before the attack first -- below the floor, under garbage, of two
   breaks breaking as much, the one leaving more material first where the other is lost less than a break's time later.
   Finds (51419967983, 51419972726): large_garbage 6 loses from 11800 at 900 and 1300, 11814 at 1100 and 1465; combo_storm 6 from
   10512 at 900, 10387 at 1100, 10265 at 1300, 10480 at 1465. Ranmaru Extra's fix, 33b3b214 (the attack first never over the break
   that pays, P -- decide.c playOf's move to the front asks attackFirst alone): combo_storm 6 from 10520 (51425865716) lost at every
   rate on both builds (eaa7d1e9 10803-10811, 33b3b214 10818-10842) -- 10544 keeps the carry, then at 10568 fill's extension of its
   falling chain (fillExtends, exempt from the floor) spends the panels as before. From 10458 at 1465 the board lives: at 10544 a
   break of four by a combo of five, its next moves lost at 512 and a break in reach at the landing (`:n:then512`), put first by the
   break that pays, and at 10566 a break of 32. From 10520 the same line is seventh, its readiness never asked: the decision had 149 ms
   (`given=149`, readiness cut on 11 of 13 lines) against 766 there.
   33b3b214 on large_garbage 6 from 11880 (51427760346, 51427457484): eaa7d1e9 lost at 900 (12513), 1100 (12729) and 1300 (12722),
   33b3b214 survived all three; at 1465 both survived. From 11855 the new build plays the break of three panels beside the extension
   of three, begins no chain below the floor to 12120, and holds 3 to 6 panels more for 900 frames (Ranmaru Extra). Taken as
   large_garbage 6's fix: d7ea7c7a, its headless 28 next.
   d7ea7c7a's headless 28 (build b2b628a9, gambit-breakpoint 51430774343): 26/28 -- combo_storm 2 lost at 20481, combo_storm 4
   stopped still playing at 18581 (the job's 2700 s); 55% met its aim (1010 of 1836); 226 wasted threes (1.37 a minute); 23.0 blocks
   and 133 garbage cells a minute. eaa7d1e9 lived all 28 of these games; combo_storm 2 parts from it at 15248 (the first swap
   different) and is lost 5000 frames on: at 20187-20227 the line in progress breaking 4 kept over a survive line breaking 12 and lost
   50 frames later (carriedKept, k1465 -- a bigger break puts it down only with the window holding two breaks' walks, 28 there), then
   panels 20 to 14 and no break. Case off26278_combo_storm_2_b2b: b2b628a9 loses from 20227 at 900, 1100, 1300 and 1465 and lives
   from every takeover before it (51440327050; from 20150, 51443395557) -- from 20227 the decision's swap is already down, and from
   any earlier takeover the build chooses otherwise at 20227: no clean replay. Ranmaru Extra's 89bfc9db (THE THREE OWED not carried
   over a break of a row more, lost no sooner, below the floor) loses from 20227 at the same frames and never fires there
   (51447584926): dropped. The log's vs= (a9fc6da3): the key the first line goes before each other option by.
   Readiness's ask order (Ranmaru Extra; the harness on 826 GAMBITQ boards of 51430774343, 3785 asks under garbage): found by the
   shape math's readyNear 1-2 69%, 3-5 56%, 6-20 19%, 21+ 5%; readyNear unset (-1) and the line itself breaking, 857 asks, 4% --
   asked in pass 0 (`readyNear < NEAR_MISS`), best-ranked first: 45% of pass 0's asks. A line breaking 12 or more found a break ready
   on its landed board 0 of 611 times. combo_storm 6 at 10544 in the game: 528 ms, readiness cut on 9 of 12, the five first-ranked
   asked (each `then` its own loss), the saving break seventh. Next: pass 0 without the breaks of unset nearness.
   That change (Ranmaru Extra's cbe2268b, pass 0 without breaks of unset nearness: pass 0 found 65% of its asks against 37%) does not
   reach 10544: the saving line is itself such a break; from 10512 at 900 both builds lose (51454118984). Left on its branch.
   Run 27618 (finish them on 1091, b2b628a9): no game played -- dispatched as `finish`, which names no rule, so every game stopped at
   GambitNative.lua's GC_GAMBIT_THEN assert at the start (love idle an hour, no Gambit thread). Dispatched again as finish_them.
   b2b628a9: finish them 27 on base 1091 (run 27667, panel_ref 0fddef19; 0 divergences; as judged 4 swaps late in 3 games, at most
   2 frames) -- combo_storm 7 at 20249 (reach: last break 19973, then 18 decisions with no break found, the search cut by the clock on
   11, lines 12 deep, panels 44 to 35). 54% met its aim (1513 of 2816), its eights 4%; 21.6 blocks and 108 garbage cells a minute;
   261 wasted threes (1.57 a minute), 3 of them the board's save. Case run27667_combo_storm_7_finish_them; its find next.
   Its find (51459306160): b2b628a9 loses from 20137 at 900 and 1465, lives from every takeover at 1100 and 1300. In the game at
   20155 the break search found a break of twelve swaps (br=1/12/cut), lost at 411 against the line played's 88 and the hold's 61,
   and the swap-back cut took it out (cut= break_search:411:w29: its first swap traded back the pair the last decision swapped); the
   net does not cover that cut, and the line in progress kept it from firing. No break after; lost at 20249. Next, 7b4c61f5: the
   swap-back cut leaves a line that breaks garbage and stands a break's time past the hold. Its replay from 20137 at 900 and 1465
   (51461908045): both builds lost at the same frames (20252, 20253) -- from the takeover the search finds no break at 20155
   (br=0/t1/cut), so the cut never meets one: the game's decision is not reached. Ranmaru Extra's count, w29 cuts of breaks: finish
   #27667 370 in 29508 decisions, 60 or more lost 40+ frames later than the line played; fill's headless 51430774343 374, 45 or more.
   The fix is carried on that count, not on this death. 42f40458 (Ranmaru Extra's readiness memo) from 20137: lost too (51461290675).
   b2b628a9: fill 27 on base 2047 (run 27722, panel_ref 0fddef19; 0 divergences; as judged 1 swap late, 10 frames) -- combo_storm 7
   at 3092 (board: last break 2529, then 41 decisions with no break found, the search cut by the clock on 11, lines 14 deep, panels
   28 to 17). 53% met its aim (940 of 1781); 22.7 blocks and 131 garbage cells a minute; 240 wasted threes (1.49 a minute), 8 of them
   the board's save. Case run27722_combo_storm_7_fill: b2b628a9 loses from 2797 at 900, 2816 at 1100, 2753 at 1300, 2856 at 1465
   (51461991858). In the game (Ranmaru Extra): 2740 a survive x3 breaking nothing over the hold; at 2753 and 2775 breaks lost at 466
   and 454 cut as wasted threes (w1) beside the line in progress lost at 220 and 198, `owed=2`; no break offered after, panels 23 to
   17. isSave refuses such a break where its three cuts the board's own chain short or makes the rise's three out of danger, whatever
   it outlives by -- in the sampled boards 11 of 268 refused that way though they outlived the kept line by the margin. Next (Ranmaru
   Extra): under garbage a breaking line that outlives every kept line by the save's margin is not refused for either; its replay at
   1300 from 2753, the one losing takeover ahead of 2775. Its replay (51468736103): both builds lost at 3124, the logs alike -- the
   takeover's first played decision (2775) had 149 ms and found no break, where the game's found two; the w1 cut never comes up, and
   the harness on the logged boards offers no break either. Untested on this death; left on its branch (2e92c885).
   70543a46 (b2b628a9 with the swap-back cut leaving a lasting break, 7b4c61f5; Ranmaru Extra's readiness memo, 42f40458; the flip-back
   check fitted to it): fill 23 on base 2057 (run 27789, panel_ref 0fddef19; 0 divergences; as judged 7 swaps late in 1 game, at most
   7 frames) -- combo_storm 4 at 3888 (board), combo_storm 7 at 5321 (window: at 5 or fewer through all 36 decisions after its last
   break; small breaks of four cells in 4-5 swaps took the window 17 to 0), combo_storm 8 at 13470 (window), factory 4 at 8277
   (reach: the search cut by the clock on 18), factory 7 at 10507 (window). 53% met its aim (888 of 1662); 22.8 blocks and 131
   garbage cells a minute; 227 wasted threes (1.53 a minute). Two changes in one build: each loss replayed from 600 frames before on
   b2b628a9 and 70543a46 at 1100 and 1465 to tell which. From 600 frames before (51473041806-51473055218) both builds lived in four
   of five, and both lost combo_storm 4 at 1465 at 3965: no difference between them. In the logs (Ranmaru Extra) the swap-back
   breaks are not in the deaths (1 in the five games' last 1200 frames, 0.20 a game against 0.85 in the 23 that lived), and the
   breaks begun under a small window are alike in size and walk on both builds. Still one change a run: 7b4c61f5 taken out (42fbdea4),
   the memo alone (build 8bd29584) on fill 2067: **fill 28/28 on base 2067** (run 27838, panel_ref 0fddef19; 0 divergences; none
   keyed late). 55% met its aim (1036 of 1886); 23.1 blocks and 133 garbage cells a minute; 245 wasted threes (1.47 a minute), 10
   of them the board's save. Finish them on 1101 next, then switching on 1143, on the same build.
   8bd29584: finish them 22 on base 1101 (run 27893, panel_ref 0fddef19; 0 divergences; as judged 1 swap late, 12 frames) --
   combo_storm 1 at 856 (board: no break in the game), combo_storm 2 at 797 (window: the opener's lines breaking nothing took it 55 to
   31, a break of 8 in 12 swaps to 4 by 673), combo_storm 4 at 12336 (board), combo_storm 6 at 19798 (board), factory 3 at 5395
   (reach), factory 4 at 3775 (reach: the search cut by the clock on 16). 56% met its aim (1335 of 2366), its eights 4%; 20.8 blocks
   and 103 garbage cells a minute; 248 wasted threes (1.74 a minute). b2b628a9 lost one on 1091. The memo the one change: each loss
   replayed on b2b628a9 and 8bd29584 from 600 frames before (the two early ones from 200) at 1100 and 1465
   (51480556153-51480569291): both builds lived all six at both rates. No replay; the memo not implicated (Ranmaru Extra: in the six
   games' last 1200 frames it skipped 0.70 searches a decision against 3.30 in the 22 that lived; a clock-cut none is never stored).
   9d9dba3b on fill's combo_storm 7 of 27789 from 4962 at 1100 (51480119877): 70543a46, 8bd29584 and 9d9dba3b all lost at 5316, the
   5020 decision not reached. Carried on the logged board's evidence (the 36-cell break played): bd07d427, finish them on 1111 next.
   c47ff93a (bd07d427's build: 8bd29584 with 9d9dba3b): **finish them 28/28 on base 1111** (run 27937, panel_ref 0fddef19; 0
   divergences; as judged 4 swaps late in 1 game, at most 7 frames). 54% met its aim (1557 of 2858), its eights 5%; 21.7 blocks and
   108 garbage cells a minute; 245 wasted threes (1.47 a minute), 7 of them the board's save. Switching on 1143 next, then fill on
   2077, on the same build.
   c47ff93a: switching 27 on base 1143 (run 28002, panel_ref 0fddef19; 0 divergences; as judged 4 swaps late in 1 game, at most 4
   frames) -- factory 8 at 14716 (board: last break 14595, then 15 decisions with no break found, panels 24 to 27). Fill 46% met its
   aim (438 of 950), finish them 54% (771 of 1423); 22.5 blocks and 121 garbage cells a minute; 256 wasted threes (1.56 a minute).
   Case run28002_factory_8; its find next. In the game: the window 48 at 14283; a survive line walking 25 for nothing (to 43); at
   14407, the window 28, a break of one row (6 cells) in 13 swaps walking 31 (break_search~:310) over survive~:178 and the hold,
   carried to 14595 (k1465), the window 28 to 3; no break after, lost at 14716. The fourth window death of one shape (fill's
   combo_storm 7 and 8 of 27789, finish's combo_storm 2 of 27893): a break of one row walked 28-57 actions with the window under
   half, carried to the window's end. boards_diff.py (Ranmaru Extra, aa37fc1f): a lost game's own recorded boards on two builds,
   decision by decision -- on 27789's combo_storm 7, 9d9dba3b changes the one decision the log named (5020) and no other of 128; on
   27893's six finish deaths, none of 606. Next: the count of breaks begun with the window under half, cells per action, the four
   deaths' ends against the rest; the rule it gives, tested with boards_diff on all four. The count (Ranmaru Extra, 27789, 27893,
   27937, 27838): a line of 20 actions or more for 8 cells or fewer with the window under half, about 3 every 1200 frames in the
   games that lived and in the lost ends alike -- no rule. Factory 8's find (51487572607): c47ff93a lives from 14657 at 900-1465, the
   window 3-8 there: a way out the live game's cut searches did not find. Next: its boards from 14261 at more work, each break and
   its walk. Ranmaru Extra at 20,000,000 on its boards: breaks offered on three in its last 1140 frames (13870: 6 cells walking 23,
   cut w1 at 63 frames past the hold, under the save's margin; 14317: 6 walking 43; 14351: 6 walking 36), none anywhere else.
   c47ff93a: fill 26 on base 2077 (run 28062, panel_ref 0fddef19; 0 divergences) -- factory 3 at 15838 (window: at 5 or fewer
   through 22 of its last 24 decisions), factory 4 at 11847 (window: 21 of 25). 53% met its aim (970 of 1825); 22.9 blocks and 132
   garbage cells a minute; 230 wasted threes (1.42 a minute), 16 of them the board's save. c47ff93a: fill 26, finish them 28,
   switching 27. The window is the leading death: of the last 14 losses, 8 with the window at 5 or fewer through most of the end.
   The replays' horizon (Ranmaru Extra, factory 8's find log): breakpoint.sh played every replay to the game's loss and 180 frames,
   every find's probe to it and 120, whatever the case's t1 -- "lives from a takeover" meant alive three seconds past the old loss.
   Factory 8's takeover from 14657 "survived" at 14837 with the window at 0 and its board lost about 220 frames later. Every no-replay
   verdict on a death by the window since is unproven. 91864997: BP_T1 a frame or +N past the game's own loss, bp-dispatch's T1
   passed to the workflow's t1. Finds again at T1=+600 for 28062's two and 28002's factory 8.
   Factory 8 at T1=+600 (51489927903): c47ff93a lives from 14657 at 900-1465, to 15317 -- the window 0 at 14821-14853, then a
   survive line (lost at 246) at 14866 and a break of 30 at 14908, the window 32 by 15319. Where the takeover parts from the game:
   at 14684 it plays a level of 2 swaps (42 over the hold's 33); the game, at 14678, held (hold 39, level 42 walking 8, toward 40;
   won by k2021, the walk charged) -- walkTurns gave the order to the walk's charge through fewOverHold (3 frames under 39/8). After
   the hold the survive line was dead at 14692; after the level the takeover's was lost at 212. Next (Ranmaru Extra): boards_diff of
   FEW_OF_LIFE 16 (factory 8's d=3 at 39 over 39/16; run 20679's d=5 at 87 still under 87/16) on its recorded boards and survivors.
   Fill's two at T1=+600 (51489921578, 51489924608) replay: factory 3 lives from 15659 and loses from 15671 at 900-1465; factory 4
   loses from 11675 (11668 at 900). Factory 3's mistake, 15702 to 15706: the break begun at 15623 (2,3;3,2;4,1) carried with one swap
   left, 4,1 -- a combo of 3 breaking 30, lost at 374, its walk begun at once and the swap pressed at 15720 (the window 3, the walk
   spaced). Four frames later, two of the walk's actions pressed and the window 6, the carry judged its rest with the walk begun no
   sooner than its begin (15702): the swap pressed at once, breaking nothing (carryNone 38, carryDrop 5), lost at 39; the hold (82)
   played, the board lost at 15838. 5df7b721: the carry keeps each swap's judged press frame; a break in progress whose rest breaks
   nothing is judged again with its next swap's walk begun no sooner than that frame less the actions its walk has left (cpress=1).
   c47ff93a against 5df7b721 at T1=+600, 900-1465 (51496772892, 51496776440): factory 3 from 15671 lost at 15788-15795 by both,
   factory 4 from 11675 lost at 11845-11850 by both. The replay never reaches the live game's 15706: its line in progress is gone by
   15705 with no carry asked (no cpress anywhere in either log), and the harness's putdown takes the swap as already pressed (ended 18)
   on 15702's own board. Not a fix by its case; reverted.
   The replay's own loss from 15671 is the takeover's (Ranmaru Extra, 51496772892): its first decision (15684) had no carry candidate,
   the frame loop cleared the told line for the hold's keys at 15679, the 30-cell break lost there. told= (cbcee792, breakpoint_tell.py)
   names why: 6 at 15684 -- the told line judged not there as a new line (the window cuts it) and not told as a break, breakpoint.lua
   reading a break off the play's name and the game's play a carry of a break_line. A carried line is now told as a break by the play
   it was begun as (breakpoint.lua begunAs). Every replay told a carry of a break before this lost its line at the takeover.
   The told line, three more faults (b84e0112, 56d0551a71, 730074d8): judged as a fresh carry it read settled and waited for
   the board; a survive or lineup breaking garbage was told as no break (the case logs now carry each decision's broke=, and a told line
   breaking any is a break begun); and judged afresh at the takeover, its next swap came due before the game's own walk-begin frame, its
   pair still held, and the held-wait made it a carry_wait judged dead -- the game's 15684 waited to 15693 and pressed it at once (csoon)
   for the 30. The told carry now keeps the game's walk-begin frames. Factory 4 on b84e0112 (51505664999): lives from 11631 at 1465,
   loses from 11668 (900, 1465) and 11675 (1100, 1300) -- its 11668 takeover drops the carry at 11675 as the live game did
   (cwait=1 carryNone=19:c: the rest judged whole waiting for the board, then cut by judgeCand). 5df7b721 from 11668 (51508093700):
   as c47ff93a at every rate (lost at 900 and 1465, lived at 1100 and 1300).
   Live r7652 (Tai, main 095f1a77, finish them, lost at 7909): carries of one-row breaks from 7359 to 7694, the material under the
   garbage 34 to 10, then holds with no break found from 7712 to the loss; the window 12-16 throughout. Its first find (51507077282:
   lives from 7549, loses from 7609 at 900-1465) had both takeovers drop the told survive breaking 6 (told=6); again on the broke
   records.
   Its verdict on the broke records (51508532683): main lives from 7489 (its own survive lives at 7518, a break of 23 at 7614), loses from
   7549 (900, 1100, 1465) and 7609 (1300); c47ff93a lives from 7549 at all four rates to +600 (51510567456) -- deaths.tsv, as r7668.
   FEW_OF_LIFE 16 at live work (Ranmaru Extra, boards_diff at 20,000): 2 of 1,478 recorded decisions move -- factory 8's 14678 (hold to
   the level) and 28062's factory 2 at 19314 (hold to a line); none at 200,000 or 2,000,000. f5dac4b4 (c47ff93a with FEW_OF_LIFE 16):
   switching 26 on base 1153 (run 28115, panel_ref 0fddef19; 0 divergences, none keyed late) -- combo_storm 5 at 3641 (board: no
   break found in its last 23 decisions, the window never under 29) and factory 6 at 9690 (board). Fill 50% met its aim (440 of 888),
   finish them 52% (685 of 1316); 22.2 blocks and 119 garbage cells a minute; 242 wasted threes (1.53 a minute). Cases run28115_*.
   The carry handed on without its wait (Ranmaru Extra, cpre= b51942ca): factory 4's 11675 logs cpre=1/2/w0 -- carriedCand kept the
   lineup's rest 5,5;5,4 whole by letting the board settle before 5,4, whose pair the first swap's clear holds (cwait=1), and handed on
   a plain carry; judgeCand judged it without the wait and cut 5,4 (carryNone=19:c). 1f2eb65b: judgeCand judges the carry with the wait
   carriedCand kept it by (carryWaitAt); test/held.txt, factory 4's own 11675 board, fails without it. From 11668 (51512109224): c47ff93a
   lost at 900 and 1465, 1f2eb65b at 900 only (both lived at 1100 and 1300). 82fe7ae0 is f5dac4b4 with it.
   28115's finds at +600: factory 6 lives from 9631 at 900-1465 (51514401533: no replay). Combo_storm 5 loses from 3522 (1100, 1465)
   and 3552 (1300), lives at 900 (51514398607). At 1465 the takeovers from 3515 and 3522 are told the same level and part on two frames:
   the one deciding at 3550 plays a toward of 13 swaps lost at 260 (b16 found at 3624, alive); the game and the one deciding at 3552
   play a survive of 3 lost at 196 on its next moves (walk 11) -- the block lands by 3578 (panels 24 to 40) and every line there is
   lost inside 64. FEW_OF_LIFE decides none of them (3515 level by k1710, 3552 survive by k2021). 82fe7ae0 on fill 2087 next.
   82fe7ae0 (f5dac4b4 with the carry judged with its wait): fill 25 on base 2087 (run 28170, panel_ref 0fddef19; 0 divergences; as
   judged 7 swaps late in 1 game, at most 7 frames) -- three window deaths: combo_storm 1 at 4299 (at 5 or fewer 20 decisions),
   combo_storm 6 at 19374 (39), factory 3 at 18342 (11). 55% met its aim (948 of 1714); 22.5 blocks and 130 garbage cells a minute;
   236 wasted threes (1.47 a minute). Combo_storm 1, 4092 and 4114: with the board's own 4x falling (hold:176:0:x4), a nearest and a
   break_line lost 17 frames after the hold cut as wasted threes (w1: under the save's margin, they cut the chain short); held, a toward
   of 7 at 4187, the window 16 to 0 by 4294 on panels 14-18, lost at 4299. Cases run28170_*; finds at +600 next.
   Factory 4's lineup on the repaired harness (Ranmaru Extra, 6625b1c5 -- gb_replay_hand hands on the game's line whole): on 11675's
   own board 5,5;5,4 breaks nothing on every build, the base included -- the carry's broke=6 there was what it was begun as making; its
   swaps were keyed 17, 5 and 12 frames sooner than the judging pressed them (pt 11649/11667/11689 against 11632/11662/11676), the window
   9 to 4. The count of that (#28062 and #28170, 56 fill games, 6,857 lines begun under garbage breaking, two swaps or more): pressed on
   time 5,155, dropped 2.5%; 3-8 frames early 198, 4.0%; 9 or more early 1,504, 4.1% -- a quarter of lines keyed early, 96% of them not
   dropped, the excess about half a drop a game and mostly in games that lived. Not the lever. The press-frame port (5df7b721 on
   784dd1b5, claude/ranmaru-extra-pressat) changes neither pair; not run.
   Combo_storm 1 walked back (Ranmaru Extra): no break on its boards from 4092 to the loss (the break search, no allowance, work x40);
   at 3933 the decision played a break of 24 (lost 364) and the keys pressed the line of 3907 -- a survive breaking 4, its three owed --
   the frame loop committed to it (GAMBITCP 3928 at=3933 cv=0 made=0): the answer voided nothing, the board's save needing 364 >= 335 +
   rankSave and the break first a line in progress breaking none. Its 4 broke; nothing after it did. On #28062 and #28170 the
   commitment passed over 766 answers that played a new break, 247 followed by a decision breaking fewer; a row more than the line in
   progress, lost no sooner, with no three of it made yet: 35 in 56 games (31 in games that lived, cs1's 3933 among the 4 lost).
   746c1408 (82fe7ae0 with the break first over a line in progress breaking a row less, commitVoid 1: ended unless a three is made):
   fill on 2097 next. 28170's finds: combo_storm 6 lives from 19315 (no replay); factory 3 loses from 18116-18196; combo_storm 1 from
   4000-4152 (the takeover is not told the commitment, so no replay reaches 3933).
   746c1408: fill 26 on base 2097 (run 28234, panel_ref 0fddef19; 0 divergences; as judged 7 swaps late in 2 games, at most 6 frames)
   -- factory 7 at 11102 (board: no break found in its last 62 decisions, panels 13-17, the search cut by the clock on 20) and
   large_garbage 1 at 7130 (board: 19 decisions, panels 20-23). 55% met its aim (979 of 1786); 23.1 blocks and 133 garbage cells a
   minute; 213 wasted threes (1.33 a minute; 236 on 82fe7ae0). Its test (Ranmaru Extra, c7d59327, test/void.txt): two recorded pairs
   -- combo_storm 8 19518 and factory 5 21469 of #28062 -- the commitment ended (commitVoid 0 to 1) with the clause, not without; 3933
   itself does not answer in the harness as the game did. Cases run28234_*; finds at +600.
   28234's finds: both replay. Factory 7 lives from 10683, loses from 10696 at 900-1465 (51526750448): the 10683 takeover's 10696
   plays break_search:194:6 over survive 220 and carry 240 (k2381), breaks 6 again and again and lives; the game (and the 10696
   takeover) carries the 10678 survive (no break) with break_search:277 cut w1 (59 frames past the carry, the board's x2 falling) and
   finds no break after 10718. Large_garbage 1 loses from 6711 (900, 1100), 6897 (1465), 6975 (1300) (51526753189).
   Large_garbage 1 at 1465: lives from 6891, loses from 6897, both told the break_search of 6861 -- 10 swaps walking 29 for 6 cells,
   the same pair swapped back and forth (4,4;4,5;4,4;4,5), the window 27 to 6 by 7009 as the game carried it. The 6891 takeover drops
   it at 6897 (its rest breaks nothing, carryNone 38) and finds a break of 8 swaps at 6921, then a survive breaking 6 that lives. A
   break of one row walking 29 -- the shape the counts did not separate from games that lived.
   Factory 7 read on 242c908f (Ranmaru Extra, the log's first swap, swaps and broke in opts= and cut=, the waste cut's test): the
   cut that mattered live is 10696's, a break_search of 6 cells lost at 277 taken out as a wasted three (test 1, its three not paid)
   beside the carry lost at 218 breaking none, 59 frames under the save's margin. b8d4de85 (242c908f with isSave keeping under garbage
   the board's only break -- no kept line breaks any -- where it is lost no sooner than the latest kept line): factory 7 from 10696,
   10692 and 10688 at 900-1465, and large_garbage 1 from 6897, end as on 242c908f (51554384653, 51556970413, 51556966418,
   51554387802). No takeover plays 10696 as the game did: from 10696 it is watched (told at 10706; the watched 10710 does play the
   break, 287:6), from 10692 its question is asked at the takeover and offers no break, and the harness's 10696 holds at 65 without
   the line in hand. Fill on 2107 next (run 28288).
   b8d4de85: fill 26 on base 2107 (run 28288, panel_ref 0fddef19; 0 divergences; as judged 3 swaps late in 2 games, at most 2 frames)
   -- combo_storm 1 at 10957 (board: last break 10789, then 13 decisions with no break, panels 37 to 42; at 10814 the hold, lost at
   101, kept over a survive lost at 206 by the allowance's reserve, k2386, the two lost alike, the window 14) and combo_storm 6 at 9576
   (board: last break 9286, 25 decisions with no break, panels 23 to 15; from 9392 to 9475 the hold waits on the board's own x2, every
   clear cut for cutting it short). 54% met its aim (974 of 1792); 22.7 blocks and 131 garbage cells a minute; 227 wasted threes
   (1.42 a minute), 10 of them the board's save. The hold over a line lost a break's time later by k2386 is 1 to 6 decisions in 20 of
   the 24 garbage games, those that lived among them (combo_storm 7 4195: 101 over 334). Cases run28288_*; finds at +600.
   28288's finds: both replay. Combo_storm 1 loses from 10838 at 1100 and 1465, lives from 10814 (51562823021); from 10760 at 900,
   10718 at 1300. The 10814 takeover plays the survive lost at 206 (the line in hand, k1470) and at 10848 a break of 20 cells, 13
   swaps, and lives; live the hold had it by the reserve key, the two alike through boughtWithPanels (37 panels under fill's floor of
   40, the survive's x2 breaking nothing) though their own boards are lost 105 frames apart, the board topped. Combo_storm 6 loses
   from 9370 at 900-1465, lives from 9344 (51562826671). Switching on b8d4de85 meanwhile (run 28386, base 1163).
   b8d4de85: switching 26 on base 1163 (run 28386, panel_ref 0fddef19; 0 divergences; as judged 13 swaps late in 1 game, at most 13
   frames) -- combo_storm 7 at 765 (window: from 392 to 500 four breaks of 28, 28, 16 and 28 cells walked the window 35 to 8; every line
   cut for spending it from 530) and factory 8 at 7644 (board: last break 7374, then 23 decisions, panels 59 to 41). Fill 46% met its
   aim (407 of 883), finish them 54% (732 of 1365); 21.8 blocks and 117 garbage cells a minute; 240 wasted threes (1.53 a minute).
   Finds (51569924064, 51569926969): combo_storm 7 loses from 627 at 900-1465, lives from 614 (its 620 plays a survive of one swap at
   2,2, lost at 142, that the game's 627 did not offer); factory 8 loses from 7580, lives from 7552 (its 7580 plays a survive of 4 swaps
   from 1,3 lost at 229 and a break of 18 at 7612; the game's 7580 judged the 5-swap survive from 1,3 dead).
   Combo_storm 1 read (Ranmaru Extra): the 10814 answer was never taken -- the frame loop's commitment pressed the last swap 7,5 of the
   break begun at 10718, judged at 10814 to break 0 (GAMBITCP 10805 at=10814 cv=1 made=1), walking six moves to 10835; the allowance 14
   to 7 by 10848 and the survive of 206 cut at 87. ff42d969 (b8d4de85 with boughtWithPanels not alike near the loss where the boards
   are a break's time apart, reverted): no case changed, combo_storm 1 from 10778 lost at 1465 where b8d4de85 lives (51575214340).
   4732e54d (Ranmaru Extra: under garbage a line in hand begun for a break whose rest breaks none ends the commitment, test/dead.txt):
   combo_storm 1 from 10778 and 10718 at 900-1465 as b8d4de85 (no takeover carries the game's commitment). Combo_storm 6 (Ranmaru
   Extra): from 9392 a break on every board at 18-24 actions, the hand 9; 4 cells for 68 actions in its last two windows, as poor as 3
   of 771 windows in games that lived. Fill on 2117 next (bf9e9b5f, run 28484).
   bf9e9b5f: fill 26 on base 2117 (run 28484, panel_ref 0fddef19; 0 divergences; as judged 1 swap late in 1 game, 1 frame) --
   combo_storm 4 at 2273 (window: from 1854 a survive of 9 swaps breaking 4, walk 53, carried to 2094 beside breaks of 32; the window
   28 to 0 by 2206, panels 19 to 20) and combo_storm 7 at 18197 (window: 17809 a convert of 8 swaps breaking 4, walk 30; 18009 a break
   of 4 in 4 swaps, walk 11; 18103 a toward of 6 swaps at 4; the window 38 to 2). 55% met its aim (986 of 1786); 23.0 blocks and 132
   garbage cells a minute; 227 wasted threes (1.42 a minute), 12 of them the board's save. Cases run28484_*; finds at +600.
   Factory 8 of 28386 read (Ranmaru Extra): the game's 7580 and the 7552 takeover's are one board; the survive of 4 swaps from 1,3,
   lost at 229, is proposed on both and cut live by the landing's spend test (37) against the hold as keeper, the hold's own board lost
   at 55 -- the landing -- and kept on its played guess of 173. 28 such cuts in 56 games (#28288, #28386), f8 the only one near a loss.
   28484's finds: combo_storm 4 loses from 2094 at 900-1465, lives from 2060 (51580256439); combo_storm 7 from 17991 at 1100 and
   1465, 17898 at 900, 18103 at 1300 (51580258805). Combo_storm 4: the 2060 takeover plays the break of 32 (2 swaps, lost at 410) and
   lives; live the frame loop's commitment to the survive of 1854 (breaking 4, lost at 196, its three made) passed over the 2060
   answer and those to 2134 (GAMBITCP at=2060 cv=0 made=1) -- a block in the air (under=0), so the break-first clause never read it.
   ccce7279 (Ranmaru Extra: in the landing's spend test a hold keeper lost by the landing on its own board is compared on that board,
   not its played guess; test/land.txt): factory 8 of 28386 from 7575 and 7578 as bf9e9b5f (51580844839, 51582788260; no takeover
   plays the game's 7580 with its line in hand).
   2fa32361 (ccce7279 on this branch): switching **28** on base 1173 (run 28591, panel_ref 0fddef19; 0 divergences; as judged 3 swaps
   late in 3 games, at most 12 frames). Fill 47% met its aim (474 of 1004), finish them 53% (729 of 1370); 22.3 blocks and 120
   garbage cells a minute; 264 wasted threes (1.59 a minute), 10 of them the board's save. Fill on 2127 next (run 28644).
   2fa32361: fill 27 on base 2127 (run 28644, panel_ref 0fddef19; 0 divergences; no swap keyed late) -- combo_storm 8 at 4368
   (window: from 3817 to 4175 the window 36 to 2 on fill's chains of 3 and 5 and breaks of 4 -- 3873 a break of 4 in 7 swaps walking
   22, 3937 a survive of 5 walking 21, 4011 an extend to a 5-chain; 32 decisions with no break, panels 29 to 23). 54% met its aim
   (966 of 1804); 22.8 blocks and 131 garbage cells a minute; 237 wasted threes (1.47 a minute), 12 of them the board's save. Case
   run28644_combo_storm_8_fill; find at +600. b0160dce read garbage on the board only: the 2060 block of 28484's combo_storm 4 was
   queued, not dropped (Ranmaru Extra), so the clause reads garbage on its way too (61e871b8).
   dc8d0315 (2fa32361 with the commitment ended, with garbage on the board or on its way, by a break a row more lost a break's time
   later, the line in progress's three made or not; test/row.txt, Ranmaru Extra, combo_storm 1 of 28484 20306 to 20324): fill **28**
   on base 2137 (run 28707, panel_ref 0fddef19; 0 divergences; as judged 1 swap late in 1 game, 6 frames). 53% met its aim (1001 of
   1891); 23.1 blocks and 132 garbage cells a minute; 261 wasted threes (1.57 a minute), 13 of them the board's save. Finish them on
   1121 next (run 28792), then switching.
   Combo_storm 8 of 28644 read (Ranmaru Extra): 4069 and 4123 played an extend and a lineup breaking 4, lost on the hold's own frame,
   over the hold by fillChainOverPlain (rank.c 1579): reserveKeptOver compares the line's shortfall against a break's need (2 breaks'
   walks) and the hold's against a line's (3), so a line walking the window to 8 and 2 at the landing reads less short than the hold.
   Its find (51588435210): 2fa32361 loses from 4069 at 1465 (lives from 4047), from 3977 at 1300, 4286 at 1100, 4188 at 900.
   dc8d0315: finish them 27 on base 1121 (run 28792, panel_ref 0fddef19; 0 divergences; no swap keyed late) -- factory 5 at 12118
   (window: 11504 a survive of 9 swaps breaking 6, walk 41, from a window of 49, carried to 11704; 11722 a break of 6 in 6 swaps, walk
   23, from 25; the window 4 by 11853; 40 decisions with no break, topped in all 87 of its last 1200 frames). 55% met its aim (1558
   of 2856); 21.7 blocks and 108 garbage cells a minute; 240 wasted threes (1.46 a minute). Case run28792_factory_5_finish_them; find
   at +600. 609fbb9b (Ranmaru Extra: fillChainOverPlain keeps the hold under garbage over a line lost no later that leaves the window
   under a break's walk at the landing; test/chain.txt): its replay of combo_storm 8 from 4047 playing (51593188477).
   That replay: dc8d0315 and 609fbb9b both live from 4047 at 900-1465, decision for decision (the takeover's 4069 offers an extend
   lost at 307, 30 after the hold, and plays it; the game's 4069 ranked it below the 277 by fillNoComboOver, 1582). Factory 5's find
   (51593467846): dc8d0315 loses from 11722 at 900-1300; at 1465 from 11948, lives from 11940. The game's 11948 played a survive of 3
   swaps, 3,3;3,2;3,3, walking 6 of a window of 7, beside the hold lost at 90 -- the same line taken out by the landing's spend test
   (37) as it was offered within the list and kept as offered outside it (c3 x2); the window 1 from 11990. The 11940 takeover held,
   played a clear of one swap at 11981 (window 7 to 4) and lived. Switching on 1183 on dc8d0315 next (run 28835).
   Factory 5 read (Ranmaru Extra): the 11948 survive is one line, cut by the landing's test and put back by the net (back=survive:171:
   90:w37) -- in danger, the only line outliving the hold; 11722 the same (w2). Net put-backs of the floor, window and landing cuts that
   leave the window under 5 are ~18 a game (median gain over the hold ~200), and do not separate: after one that breaks nothing, games
   that lived find a break within 200 frames 71% of the time in finish (#28792), 85-87% in fill (#28707, #28644); f5 and combo_storm 8
   of 28644 found none. boards_diff c47ff93a against dc8d0315 on f5's 128 recorded boards: the same choice on every board from 10980 to
   the loss -- nothing merged since turned it.
   dc8d0315: switching 25 on base 1183 (run 28835, panel_ref 0fddef19; 0 divergences; as judged 1 swap late in 1 game, 1 frame) --
   combo_storm 5 at 761 (board: no break all game, 35 decisions), combo_storm 7 at 21432 (window) and factory 7 at 10895 (window: 10441
   an extend to a 6-chain walking 17 from a window of 3, 10621 a break of 18 in 11 swaps walking 28 from 4). Fill 46% met its aim (417
   of 906), finish them 51% (693 of 1350); 22.1 blocks and 120 garbage cells a minute; 211 wasted threes (1.34 a minute). Commitments
   voided: 270 (303 on 2fa32361's 28591). Cases run28835_*; finds at +600. Finish them is offered breaks at a low window as often as
   fill (break search found on 47% against 46% of decisions under garbage at a window of 9 or less), but makes twice the put-backs that
   empty the window and break nothing (127 against 63-74).
   28835's finds (51598345798, 51598349324, 51598352916): all replay. Combo_storm 5 loses from 462-587 (no break offered all game);
   combo_storm 7 from 21244 at 900, 21321 at 1100 and 1300, 21339 at 1465 -- at 21244 the carry breaking 8 with one swap left kept by
   the three owed (rank.c 1654) over a survive breaking 20 lost 89 later, under rankSave; factory 7 from 10621 at 900, 10639 at
   1100-1465 -- the break of 18 in 11 swaps begun at 10621 from a window of 4, the board moved before its last swap. Ranmaru Extra's
   counts: breaks begun with a walk three times the window are 100-190 a run in games that lived and keep their promise 65-79% of the
   time; the row clause is near none of the three (outright voids 251 against 2fa32361's 269).
   609fbb9b's boards_diff on #28644 (6 games of 28): one turn outside combo_storm 8 -- combo_storm 2 19286, a break of 8 in 3 swaps lost
   on the hold's frame, held (the game lived either way). The clause narrowed to spare a break of a row or more.
   b65c4249 (Ranmaru Extra: 609fbb9b sparing a line that breaks a row or more; test/chainrow.txt, combo_storm 2 19286 of #28644):
   switching on 1193 next (f0c0111d, run 28911), then fill.
   f0c0111d: switching 27 on base 1193 (run 28911, panel_ref 0fddef19; 0 divergences; as judged 1 swap late in 1 game, 1 frame) --
   factory 6 at 7818 (board: last break 6989, then 48 decisions with no break, the search cut by the clock on 23, panels 54 to 18; at
   6926, under garbage, no break found and no wait, a survive lost at 315 taken out by the overspend cut (31) beside the hold lost at
   156, the hold played). Fill 49% met its aim (457 of 942), finish them 53% (726 of 1367); 22.3 blocks and 119 garbage cells a
   minute; 240 wasted threes (1.48 a minute), 12 of them the board's save. Case run28911_factory_6; find at +600.
   Factory 6 read (Ranmaru Extra): 6926-6971 is the overspend cut's own wait (a slab popping, waitOf 135-90), followed by a break 93-95%
   of the time across four runs; the clock's 23 cuts in its last 48 decisions are ordinary (8 lived games a run have 20 or more), and
   the harness given all the time finds no break on any board from 7132 to the loss. The last break offered, 7076, was a break of a row
   lost 130 sooner than a survive breaking nothing played over it by the board's own loss (1548) -- 13-29 a run, a break following 90-100%.
   f0c0111d: fill 27 on base 2147 (run 28975, panel_ref 0fddef19; 0 divergences; no swap keyed late) -- factory 8 at 7262 (board:
   last break 6102, then 73 decisions with no break; fill's chains after it -- 6122 a lineup to 5, 6163 to 6, 6215 an extend to 8 --
   panels 56 to 35 by 6480 and 10 at the loss, the window 18 to 2). 53% met its aim (963 of 1816); 22.8 blocks and 131 garbage cells
   a minute; 215 wasted threes (1.32 a minute), 10 of them the board's save. Case run28975_factory_8_fill; find at +600.
   Factory 8 read (Ranmaru Extra): with garbage told and none on the board (under=0, 6193-6551), five short lines in 400 frames, each
   lost later than the hold by less than a break's time, took the window 18 to 4; the block landed at 6602 on 29 panels and a window of
   9, and no break came. Landings with few panels and a short window are 23 of 1,798 over six runs, 21 of them broke. One such line is
   ~40 a fill run, a break following at the next landing every time but f8's. The sum: a landing reached after two or more such lines
   with the window under a break's walk is 35 of 1,798; 33 broke; the two that did not are f8 (6602) and combo_storm 7 of #28835
   (21270, lost 21432). Candidate (Ranmaru Extra, to build): with garbage told and none on the board, a line that does not outlive the
   hold by a break's time and leaves the window under a break's walk at the landing does not go over the hold where such a line has
   been played since the last landing.
   Counted per decision the sum does not hold (Ranmaru Extra): factory 8's three lines were two, 6409 and 6412 one line decided twice,
   and combo_storm 7 of #28835 is not reached; the rule would hold 1-5 decisions a run with a block queued, nine in ten ending in a
   break. Factory 8 recorded as one game. Factory 6 of #28911's find: f0c0111d loses from 7437 at 900-1300, from 7577 at 1465; the
   7554 takeover's 7577 finds a break of 6 in 17 swaps (walk 43, lost 405) and lives, where the game's 7577 and the harness on that one
   board find none -- the search state carried between the takeover's decisions.
   Aim misses read (Ranmaru Extra, #28792, #28975, #28911): finish them misses 45-46%, every one a chain; 42% (548) were lines begun
   forecasting an aimed combo and no chain -- front.c drops a pending combo when a second link follows (cc >= 2), so the combo is never
   counted; whether it was made is not logged. Fill misses 47-50%, three quarters begun under garbage by breaking lines (the break's
   cells falling into a link, or the break a combo); the clear-board share is 22%, its largest cells ~20 each. gambit_summary.js's
   "made by alone" reads GAMBITM in file order, not frame order (784 of finish's 1,298 reported alone; 100 sorted by frame).
   Next build: the dropped combo on the chain's line and the window spent since the last break at each landing (log), the summary's
   order fixed (measure), and fill's clear-board clause (play: no garbage told, a line forecast a combo or a chain of 2 not played
   over the hold or a chain-building line).
   Not built: on those boards the hold does not live (the rise; 162 of 194 the line played lives beside a lost hold) -- a survival
   change. The aim build carries the log and measure fields only. Factory 8 of #28975's find: f0c0111d loses from 7000 at 1100-1465,
   7013 at 900, lives from 6972; the 6972 takeover's 7000 plays a break of 6 in 11 swaps from 4,2 (walk 25, lost 539) and lives, the
   game's 7000 listing the same line judged dead (break_search:d:w2:s4.2/11:b6) beside its carry 4,2;1,3.
   Aim met by game type (Ranmaru Extra): endless 60-69% and large_garbage 51-62% in both modes; combo_storm 45-48% and factory
   48-49%, with 62% of the attacks -- the share is lost under garbage in the two storm types.
   Fill's chains passed over (chainBy=, answer.c THE CHAIN PASSED OVER): under garbage a line chaining 3 or more, breaking no less
   and lost no sooner, is put below ~420 times a fill run, half by rank.c 1494 (below the floor, of two breaks converting the same rows
   the one spending more panels first only where lost a break's time later per three more spent): 208 in #28975, 253 in #28707; 70%
   of the lines played over them are breaks in progress. All 208 turned would put fill's aim near 59-60%. Narrow form to count: fresh
   against fresh only, where the board keeps the floor's panels after the chain.
   Counted (Ranmaru Extra): key 1494 fires only below the floor (shortOfPanels), so no case keeps the floor's panels; fresh against
   fresh is 57 / 62 / 34 a run (#28975 / #28707 / #28911), all in games that lived but one -- at most ~3 points of fill's aim. Not built.
   Factory 8 of #28975 at 7000 (Ranmaru Extra): the break of 6 in 11 swaps is alive on the game's board (the engine: lost at 530,
   against the carry's 193) and judged dead in both logs; the takeover's second net put it back (back=break_search:539:240:w3002), the
   game's did not -- a line in progress on the list stops the net (decide.c THE BAR IS THE BEST LINE LEFT, FOR A BREAK), here a carry
   breaking nothing. Under garbage, nothing living, the line in progress breaking nothing and a cut break the bar would pass: 5-10 a run
   with the loss logged, up to ~55 more judged dead; a break followed within 400 frames in every one but f8's two. netcarry (to build):
   only a line in progress that breaks garbage stops the net.
   a7bcc2c3 (Ranmaru Extra, netcarry: in the second net a line in progress stops it only where it breaks garbage; one that breaks
   none sets a bar a save's time above its own loss -- test/paid.txt's 23640 line, 116 later, stays carried; with gambit_summary.js
   reading the swap before an attack by frame, and spent= and the dropped combo (GAMBITA x N c M) logged): factory 8 of #28975 from
   6992, the carry in hand at 7000, f0c0111d against a7bcc2c3 (51617604929) -- f0c0111d lost at 7342, 7382, 7388, 7392 at 900-1465,
   a7bcc2c3 lost at 7342 and 7382 at 900 and 1100 and **survived at 1300 and 1465**. Fill on 2157 next (67b85e7b, run 29042), then
   switching and finish on the same build.
   67b85e7b: fill 25 on base 2157 (run 29042, panel_ref 0fddef19; 0 divergences; no swap keyed late) -- combo_storm 4 at 8443
   (window: last break 8249, the window at 1), large_garbage 3 at 9031 (board: 63 decisions with no break, topped in 89 of 90) and
   large_garbage 6 at 12212 (board: topped in 62 of 63). 54% met its aim (962 of 1776); 23.0 blocks and 132 garbage cells a minute;
   249 wasted threes (1.59 a minute). The second net's put-backs 60 (45 on #28975); none within 5,000 frames of a loss. Cases
   run29042_*; finds at +600.
   29042's finds (51622380160, 51622383769, 51622388051), the same at 900-1465: combo_storm 4 loses from 8144, large_garbage 3 from
   8648 (lives from 8630), large_garbage 6 from 12031 (lives from 12027). Large_garbage 3 (Ranmaru Extra): at 8630 and 8648 the break
   of 6 offered (lost 257, 243) passed over for the line in progress breaking nothing (lost 222, 204) by the three owed (rank.c 1663):
   the break-first exception holds but for the judge's own death (o.j.dead). owedbreak (to build): the exception reads the break's
   loss only, no sooner than the line in progress's.
   a2edd023 (owedbreak, built so): large_garbage 3 of #29042 from 8640 and 8644 (51629387438, 51629405395) -- the same on both builds
   at every rate (from 8640 alive at 900-1300, lost 8870 at 1465; from 8644 lost at all four). The takeover's 8648 puts the break
   first head to head (2017) and carriedKept (rank.c THE LINE IN PROGRESS KEPT OVER THE TOP) keeps the carry: under two breaks' walks
   the break's loss is read walk-charged (172 against 85). Fill on 2167 on 4f27b83f (67b85e7b with a2edd023) next (run 29121).
   Large_garbage 6 of #29042 (Ranmaru Extra): the break of 5 swaps begun 11960 dropped whole at 12027 (carryDrop=2, a swap not there:
   a clear below moved the panel it walked along), nothing offered but the hold, no break to 12212; the harness reproduces the drop.
   carryDrop=2 on a break under garbage is 34-42 a run, followed by a break 108 times in 110 -- the board, no clause.
   4f27b83f: fill **28** on base 2167 (run 29121, panel_ref 0fddef19; 0 divergences; as judged 1 swap late in 1 game, 10 frames).
   53% met its aim (997 of 1894); 22.8 blocks and 131 garbage cells a minute; 252 wasted threes (1.51 a minute), 7 of them the board's
   save. Switching on 1203 next (run 29209), then finish them.
   4f27b83f: switching 24 on base 1203 (run 29209, panel_ref 0fddef19; 0 divergences; as judged 5 swaps late in 2 games, at most 4
   frames) -- factory 1 at 10404 (board, topped in all of its last 62 decisions), factory 2 at 11741 (board), factory 5 at 21066 (reach:
   last break 20894, the window at 29 or more), large_garbage 7 at 12733 (board, topped in all of its last 71). Fill 49% met its aim
   (444 of 899), finish them 54% (733 of 1362); 22.6 blocks and 122 garbage cells a minute; 247 wasted threes (1.56 a minute). The
   second net's put-backs 48 (41 on #28911), none within 5,000 frames of a loss. Cases run29209_*; finds at +600.
   29209's finds: factory 1 loses from 10240 (lives from 10226) at 900-1465; factory 2, factory 5 and large_garbage 7 live from 60
   frames before their losses at every rate -- no replay. Factory 5 (Ranmaru Extra): the board's loss read at 21067 by every line from
   20667, the break of 12 pressed, nothing in reach after it. Factory 2: at 11718 the line in progress pressed now, lost at 393, cut as a
   waste (w1.1), its wait variant lost at 24 kept; that variant breaks garbage, so the second net stopped; the hold played, lost 11741.
   0ad06b39 (netstand: a breaking line in progress stops the second net only where its own board stands a save's time) from 11710
   (51654673987): both builds live at 900-1300 and lose at 11742 at 1465 -- no turn.
   The takeover's 11718 at 1465 is another list (Ranmaru Extra): the cut carry judged dead, no line in progress left, the fresh convert
   of 11711 lost at 328 judged at 24 seven frames on -- a judge question, the reproducible thread. The game's 11718 (the line pressed now
   lost at 393 cut as a waste beside its wait form lost at 24) is not reached by a takeover. Switching on 1213 on 05cf319d (4f27b83f with
   0ad06b39, on its live mechanism and count) next (run 29279).
   Factory 1 of #29209 (lives from 10226, loses from 10240): at 10277 a reveal dropped the line (REVEALCLEAR, GAMBITDROP why=reveal,
   SWAPCUT by=drop) with three swaps keyed and unpressed, from two answers in flight -- 6,2 of 10288's and 6,3 of 10310's. front.c's
   drop clears every key from now on but rebuilds the line in hand from the latest answer only (moveOffBy reads lineOfId + 1), so from
   10303 the line in hand was told as 6,3;6,4 -- 6,2 counted made though never pressed -- and judged on the real board to break 0 (cut,
   hold); 6,2;6,3;6,4 was the break of 18 judged at 10288. Drops with two or more answers' swaps unpressed: 30-50 a run. dropline (to
   build): a drop that clears another line's unpressed swap forgets the line in hand; SWAPLOST logged.
   05cf319d: switching **28** on base 1213 (run 29279, panel_ref 0fddef19; 0 divergences; as judged 0 swaps late). Fill 46% met its
   aim (445 of 969), finish them 53% (744 of 1409); 22.0 blocks and 118 garbage cells a minute; 283 wasted threes (1.70 a minute), 11
   of them the board's save. Fill on 2177 on 05cf319d next (run 29376), then finish them on 1131.
   05cf319d: fill 27 on base 2177 (run 29376, panel_ref 0fddef19; 0 divergences; as judged 3 swaps late in 2 games, at most 2
   frames) -- combo_storm 8 at 7546 (board: last break 7393, then 26 decisions with no break, every line's loss the hold's from
   7413). 54% met its aim (964 of 1798); 22.6 blocks and 130 garbage cells a minute; 221 wasted threes (1.36 a minute), 11 of them
   the board's save. Case run29376_combo_storm_8_fill; find at +600.
   ed6e83fa (dropline: a drop that clears another line's unpressed swap forgets the line in hand; SWAPLOST) on factory 1 of #29209
   from 10240 (51659036067): both builds lose at 10406-10408 at every rate, the same decisions, no SWAPLOST -- the takeover has one
   answer in flight at the 10277 drop and tells the line whole, still b0 at 10303. Factory 1 (Ranmaru Extra, boards decoded): the
   break of 18 planned at 10198 (the only living line) walks a 3 into a cell held by a panel whose colour was not shown; that panel
   was a 3, and the three matched by itself at 10277, a row under the slab (still at r9) -- no break, nothing left to break after.
   The judge reads a hidden colour as matching nothing (front.c 229). REVEALCLEAR 52-68 a run, deaths within 200 frames of one: 1 of
   248. Board; dropline has no death to its name.
   Combo_storm 8 of #29376 (find 51659956796): 05cf319d lives from 7198 (900, 1100), 7273 (1300), 7096 (1465); loses from 7226,
   7226, 7300, 7127. A squeeze from ~4000: the latest death on any list stays 200-600 frames out for 3,500 frames while b16, b20 and
   four b28s are broken; no line between 6943 and 7300 outlives 7547. The living takeovers part from live at 7226 (Ranmaru Extra):
   with no line in hand the takeover plays a five-swap b0 living 127 where live carries a nine-swap b0 living 173, and lands on a
   board with a b28 in three swaps that live's never offers. Lines cut by undoesLast (w29) outliving the line played: 382-465 a run,
   deaths within 600 frames 3. Board/timing, no rule. 05cf319d with dropline (ed6e83fa) next, fill on 2187.
   21fa2c71 (05cf319d with dropline: ed6e83fa, its note trimmed): fill 26 on base 2187 (run 29450, panel_ref 0fddef19; 0
   divergences; as judged 6 swaps late in 2 games, at most 5 frames) -- factory 5 at 6617 (reach: last break 5683, then 55 decisions,
   the search cut by the clock 40, lines 13 deep), large_garbage 2 at 18932 (board: topped in all of its last 79). 55% met its aim (990
   of 1815); 22.9 blocks and 132 garbage cells a minute; 226 wasted threes (1.40 a minute), 17 of them the board's save. SWAPLOST 52.
   Cases run29450_*; finds at +600.
   SWAPLOST in #29450 (Ranmaru Extra): 13 acted (by=drop, each the line in hand's own idx 1), 40 by=answer logged; another line's
   swap cleared 0 times; neither loss has one. Factory 5 at 6497: the ten-swap b6 is cut dead by the floor (w2), the second net puts
   it back on its lostAt (NET_DEADOK, 470 over the bar 218, first in the order), and the reach step (decide.c 2969-2973, reach=1)
   replaces it with the carry losing 121 -- its guard reads `!P.line->o.dead && outlives(...)`, so a dead line the net returned for
   its life is never read by that life. Net-returned dead lines then replaced by the reach step: 19 / 10 / 10 a run (#29450, #29376,
   #29209), deaths within 600 frames 1 (f5). reachdead (to build): the guard reads such a line as the net does (NET_DEADOK, NET_LOST).
   Finds on 21fa2c71: factory 5 lives from 6479 and loses from 6497 at 900 and 1100 (1300: 6498/6511; 1465: 6511/6523); large_garbage
   2 lives from 18760 and loses from 18788 at every rate (18760: the carry x6 walking 11 at allow 11, lost 173, kept by the owed three
   (k1664) over entry/nearest b6 walking 6, lost 222; 18788 the same by carriedKept, k1479). e97471ed (reachdead) against 21fa2c71:
   factory 5 from 6497 (51670661204) the same at every rate (lost 6623, 6749; lived at 1300 and 1465) -- the takeover arrives with no
   line in hand and never meets the live 6497 decision; large_garbage 2 from 18788 (51670546845) both lost at 18933 at every rate.
   e97471ed (21fa2c71 with reachdead) run on its live mechanism and count: fill 26 on base 2197 (run 29526, panel_ref 0fddef19; 0
   divergences; as judged 1 swap late in 1 game, 2 frames) -- factory 1 at 6203 (window: last break 5998, then 19 decisions, window
   min 2), factory 6 at 2982 (board: last break 2496, then 36 decisions, the search cut by the clock 11). 51% met its aim (892 of
   1764); 22.6 blocks and 130 garbage cells a minute; 243 wasted threes (1.55 a minute), 15 of them the board's save. Cases
   run29526_*; finds at +600.
   #29526's reads (Ranmaru Extra): reachdead acted -- net-returned dead lines replaced by the reach step 19 (#29450) to 6, neither
   loss near one. Factory 1: at 5902 the only living line, a b18 of eight swaps walking 19 at allow 11, pressed to 5998; allow 2-5 from
   6012, every decision br=0 -- window, nothing passed over. Factory 6: at 2496 a b18 living 472 is cut by undoesLast (w29, it starts
   at the swap pressed at 2483) and a b12 living 327 played; then 430 frames with allow 4 to 40 and no break found (br=0, 12 deep,
   clock-cut). The order's undoesLast cut has no life check (the reach step's has); lines cut w29 living rankSave longer and breaking
   more under garbage: 15-30 a run over five runs, deaths within 600 frames 1 (f6). undonet (to build): w29 among the cuts the second
   net may return.
   Finds on e97471ed: factory 1 lives from 6032 and loses from 6045 at every rate (6045: the first net returns a floor-cut level~
   breaking nothing, 115 against the hold's 93, walking 5 at allow 5; the takeover from 6032 holds there, finds survive 363 at 6063
   and a b4 at 6077, and lives); factory 6 lives from 2901 (1100-1465; 2840 at 900) and loses from 2921 -- the living takeover asks
   at 2915 and finds a three-swap toward living 115 that live, asking at 2901 and 2921 on changed boards, never met. Holds re-asked
   on an unchanged board: ~30% of hold questions in the kept windows, living games as many as the losses -- no candidate. Outside
   lines breaking nothing, not in progress, walks >= allow - 1 at allow <= 8, under rankSave over the hold: 11-21 a run over six runs,
   1 death (f1); the first net's share of them 0-2 a run. netwindow (to build, on undonet): the first net does not return such a line.
   4446d270 (undonet) against e97471ed on factory 6 from 2490 (51677443397): both live at every rate -- the takeover is told 2496's
   line and never meets the decision. 4446d270 run on its live mechanism and count: fill on 2207 (run 29588).
   4446d270: fill **28** on base 2207 (run 29588, panel_ref 0fddef19; 0 divergences; as judged 2 swaps late in 1 game, at most 12
   frames). 54% met its aim (996 of 1860); 23.0 blocks and 132 garbage cells a minute; 238 wasted threes (1.43 a minute), 15 of them
   the board's save. Switching on 1223 next (run 29678), then finish them on 1131.
   68be0acd (netwindow, on 4446d270) against e97471ed on factory 1 of #29526: from 6038 e97471ed lost (6204-6206) at every rate and
   68be0acd lived at every rate; from 6042 both lost, 68be0acd 30-36 frames later (6236-6244). The fix turns the death.
   undonet in #29588 (Ranmaru Extra): back= w4029/w5029 on 17 decisions in 14 games, the returned line played on 16, a median ~140
   frames over the best line left.
   4446d270: switching 26 on base 1223 (run 29678, panel_ref 0fddef19; 0 divergences; as judged 0 late) -- combo_storm 3 at 1039
   (board: no break all game, panels 30 to 13), combo_storm 6 at 14200 (board: last break 14046, then 17 decisions). Fill 47% met
   its aim (424 of 895), finish them 53% (690 of 1299); 21.9 blocks and 117 garbage cells a minute; 271 wasted threes (1.71 a
   minute). Cases run29678_*; finds on 4446d270 at +600. be292020 (4446d270 with netwindow 68be0acd): fill on 2217 (run 29732).
   be292020: fill 24 on base 2217 (run 29732, panel_ref 0fddef19; 0 divergences; as judged 2 swaps late in 2 games, at most 7
   frames) -- combo_storm 4 at 7759 (board), combo_storm 5 at 11053 (window: min 1, 29 decisions at 5 or fewer), factory 3 at
   10485 (window), factory 4 at 21419 (board: lines 12 deep, clock-cut 7). 51% met its aim (888 of 1731); 22.3 blocks and 128
   garbage cells a minute; 239 wasted threes (1.53 a minute). Cases run29732_*; finds on be292020 at +600, then 4446d270 against
   be292020 from each turn.
   netwindow in #29732 (Ranmaru Extra): the first net declined a line 13-96 past a hold in danger 32 times in 17 games (0 on
   4446d270) -- not 0-2: lineWalk >= allow - 1 also catches long toward/survive lines at allow 15-23. None within 600 frames of a
   loss (nearest cs5's, 1,096). netwindow8 (to build): the same with pressAllowance <= 8.
   Switching finds on 4446d270: combo_storm 3 loses from 574 (1465), lives from 560 and 661 -- not monotone; the living takeovers
   make live's holds and find a ten-swap b36 at 841-863 on a board one row lower under the pile, where live's boards 633-1008 have
   none at any work. An edge, no rule. Combo_storm 6 loses from 13862 (1465), lives from 13848.
   Fill finds on be292020: factory 4 loses from 21346, lives from 21312 (every rate); factory 3 loses from 10401 (900-1300) and
   10199 (1465), lives from 10186. Replays 4446d270 against be292020 from those.
   Replays 4446d270 against be292020: factory 4 from 21346 the same (lost 21411-21413 both); factory 3 from 10401 the same (lost
   10486 both); factory 3 from 10199 -- 4446d270 lives at 1100, 1300, 1465 (lost 10505 at 900), be292020 lives at 900 and 1100 and
   loses at 1300 and 1465 (10482). Netwindow as built is in factory 3's loss at the runner's rate; out. 4e0fac13 (netwindow8)
   against e97471ed on factory 1 from 6038: e97471ed lost at every rate, 4e0fac13 lived at every rate. a7bda982 (4446d270 with
   netwindow8; netwindow reverted): fill on 2227 (run 29798); 4e0fac13 on factory 3 from 10199 alongside.
   f3's replay (Ranmaru Extra): the builds part at 10359 (allow 8, hold 93) -- 4446d270 plays a setup of two swaps lost 159, 66
   frames past the hold, walking 8 (then a clear at 10417 and a b24 at 10495, lives); netwindow declines it and plays a toward lost
   122, holds at allow 4, lost 10482. Netwindow8 declines it too (allow 8). What parts f1 (22 frames over the hold) from f3 (66) is
   the gain: netwindow3 (to build) adds a gain under rankSave/3 to netwindow8 -- 1 of #29732's 32 declines.
   a7bda982: fill 27 on base 2227 (run 29798, panel_ref 0fddef19; 0 divergences; as judged 16 swaps late in 2 games, at most 12
   frames) -- large_garbage 5 at 19235 (board: last break 18877, then 30 decisions, window min 34, lines 13 deep, clock-cut 6). 52%
   met its aim (986 of 1882); 22.8 blocks and 131 garbage cells a minute; 229 wasted threes (1.38 a minute), 19 of them the board's
   save. Case run29798_large_garbage_5_fill; find at +600.
   4e0fac13 (netwindow8) against 4446d270 on factory 3 from 10199: 4e0fac13 loses at 1300 and 1465 (10482) where 4446d270 lives --
   out. bffd3178 (netwindow3) against 4446d270: factory 1 from 6038 lost at every rate on 4446d270, lived at every rate on bffd3178;
   factory 3 from 10199 the same on both (lost 10505 at 900, lived at 1100-1465). Large_garbage 5's find on a7bda982: lives from
   18720 (1465), loses from 18756 (18793 / 18737 / 18456 at 900 / 1100 / 1300). Large_garbage 5 (Ranmaru Extra): a full-width pile
   nineteen rows deep on two rows of panels (8 at 18521-18775); no break exists on the 38 boards 18895-19235 at any work. Lost from
   30 panels at 17800 to 8 at 18521 in two clears-without-a-break stretches -- board. 232ce571 (4446d270 with netwindow3; netwindow8
   reverted): fill on 2237 (run 29886).
   232ce571: fill 25 on base 2237 (run 29886, panel_ref 0fddef19; 0 divergences; as judged 8 swaps late in 3 games, at most 6
   frames) -- combo_storm 7 at 14293 (board), factory 1 at 15973 (reach: last break 15289, clock-cut 25, panels 46 to 19), factory 8
   at 8242 (window: min 2, 21 decisions at 5 or fewer). 51% met its aim (926 of 1812); 22.9 blocks and 131 garbage cells a minute;
   266 wasted threes (1.67 a minute). Cases run29886_*; finds at +600.
   #29886's finds on 232ce571 (1465): factory 1 lives from 15801, loses from 15822; combo_storm 7 lives from 14174, loses from 14175;
   factory 8 lives from 8003, loses from 8018 (before 8040's b18). #29732's combo_storm 4 lives from 7670, loses from 7684. Factory
   1 (Ranmaru Extra): breaks exist on 16 of its last 47 boards with no allowance, each 9-16 swaps, beyond the window -- reach.
   Factory 8: a b18's last swap (7,2 beside the cursor) dropped at 8146 by cutWhy 3 with two actions left; lastswap (b933c9be) waits
   for it. The suite (gambit-goal.md rule 3): every held loss from the frame it dies from and the frame it lives from, at 1465.
   4446d270 against 232ce571 (netwindow3) on 18 points: factory 1 #29526 from 6038 turned (lost 6205 -> lived), the other 17 the
   same on both builds, no living point lost. 232ce571 against b933c9be (lastswap) on 27 points next.
   232ce571 against b933c9be (lastswap), 27 points at 1465: the same on every one. Its wait never fired: factory 8 from 8063 drops
   the b18's last swap (carryDrop=2 c0w) with clast=0 -- the condition missed the decision it was built for. Not run.
   Factory 8 (Ranmaru Extra): the walk to 7,2 refused for 15 frames at 8146 because a panel shown after 8120 came up a 6 and made a
   three in column 3 by itself -- the b18 planned across a hidden panel, board. b1c8555e (carrywindow: the line in progress not kept,
   in the plan-kept clause, carriedKept and owedCarried, over a line breaking as much and lost no sooner where the carry is
   window-dead and the other is not or walks less) against 232ce571, 28 points at 1465: the same on every one. Not run. The headless
   28 of #29886's games on 232ce571 next, the baseline for candidates acting earlier than the suite's takeovers.
   Headless 28 of #29886's games on 232ce571 at 1465 (51733582211): 27 -- factory 3 at 1560; 54% met its aim (975 of 1810); 23.0
   blocks and 132 garbage cells a minute. The games the live run lost (cs7, f1, f8) live here: a build's verdict is its headless 28
   against this one, on the same games.
   Out-of-reach breaks (Ranmaru Extra, harness with the window's ages rebuilt from acts=): on f1 #29886's boards the search finds no
   break with the window on however long its frontier is carried; with the window and the walk charge lifted, breaks on 3 of 5 by
   the 1st, 2nd and 10th ask. Handed to the decision as the frontier's first line, two are chosen over the hold (lost 399 vs 193, 533
   vs 206). threadreach (to build): the window tests and the walk charge lifted in the between-decisions thread's search only.
   e1455038 (threadreach) against 232ce571, the suite's 28 points at 1465: three deaths turned -- combo_storm 3 #29678 from 574
   (lost 969 -> lived), combo_storm 8 #29376 from 7127 (lost 7330 -> lived), factory 6 #29526 from 2921 (lost 2982 -> lived) -- and
   one living point lost, factory 1 #29886 from 15801 (lived -> lost 15977); the other 24 the same. Fails the rule on the living
   point. The thread's search (Ranmaru Extra, harness at frame-sized slices): each slice a fresh breakMoves, its 60 kept lines
   replayed from the root before any level grows, the board's first swaps re-added, carried lines held to half the beam, the
   level's first 60 children handed on -- depth 2-3 however many slices. threadreach2 (to build, on e1455038): the slices of one
   decision one unbroken search, a cut level's own sorted lines kept, no first swaps re-added and no carried cap on the same board,
   a level's children handed on parent by parent; harness: depth 23 against 3, f1's breaks by the fifth decision of a hold.
   6f527144 (threadreach2: e1455038, the thread keeping its own frontier and handing the decision only a break it found, the
   carried lines grown alone and uncapped on the same board, a cut level keeping its own lines, a completed level spread through its
   parents) against 232ce571, the suite's 28 points at 1465: combo_storm 8 #29376 from 7127 turned (lost 7330 -> lived), no living
   point lost (factory 1 #29886 from 15801 lives on both), the other 26 the same. Passes; headless 28 on #29886's games next.
   Headless 28 of #29886's games on 6f527144: **28** (232ce571: 27, factory 3 at 1560); 52% met its aim (997 of 1903); 23.5 blocks
   and 135 garbage cells a minute. 5fd392ab (232ce571 with threadreach2): fill on 2247 (run 29947).
   5fd392ab: fill **28** on base 2247 (run 29947, panel_ref 0fddef19; 0 divergences; as judged 39 swaps late in 3 games, at most
   17 frames). 52% met its aim (976 of 1893); 22.9 blocks and 131 garbage cells a minute; 268 wasted threes (1.61 a minute), 16 of
   them the board's save. Switching on 1233 next (run 30023), then finish them on 1131.
   5fd392ab: switching **28** on base 1233 (run 30023, panel_ref 0fddef19; 0 divergences; as judged 16 swaps late in 3 games, at
   most 9 frames). Fill 49% met its aim (469 of 960), finish them 50% (691 of 1391); 22.3 blocks and 120 garbage cells a minute; 246
   wasted threes (1.48 a minute), 5 of them the board's save. Finish them on 1131 next (run 30101).
   5fd392ab: finish them 25 on base 1131 (run 30101, panel_ref 0fddef19; 0 divergences; as judged 0 late) -- combo_storm 8 at 17544
   (window: min 0), factory 7 at 16359 (board: last break 15276, panels 45 to 19, clock-cut 23), large_garbage 4 at 7070 (board; a
   break lost no sooner passed over once, by the hold). 53% met its aim (1443 of 2712); 21.2 blocks and 106 garbage cells a minute;
   254 wasted threes (1.59 a minute). Cases run30101_*; finds at +600.
   Finds on 5fd392ab (1465): large_garbage 4 lives from 6788, loses from 6816; factory 7 lives from 15991, loses from 16000;
   combo_storm 8 lives from 17422, loses from 17425. Large_garbage 4 at 6788: a b6 of 12 swaps walking 31 at allow 17 (br=1/12, the
   thread having found one: on=17/1), lost 285 against the hold's 184, carried; the game lost at 7071, the judged 7073. Replays
   232ce571 against 5fd392ab from the three turns next.
   232ce571 against 5fd392ab from the finish turns (1465): large_garbage 4 from 6816 and factory 7 from 16000 lost alike on both
   (7073, 16300), and lived alike from 6788 and 15991; combo_storm 8 from 17425 lost on both, from 17422 232ce571 lost (17477) and
   5fd392ab lived. threadreach2 is in none of the three losses: they are the older build's too.
   Factory 7 at 15991: the hold (lost 117) played over a survive lost 222 by the reserve key (rank.c THE ALLOWANCE'S RESERVE),
   alike only by the walk charged on the survive (126). 748c5daa (5fd392ab with the hold's reserve: a line whose own board is lost
   half a break's time or more after the hold's goes first): the suite's 34 points the same on both builds; boards_diff on factory
   7's 128 boards 0 decisions differ (the harness has no window). Finish them on 1141 (run 30160); Ranmaru Extra checks 15991 with
   the window's ages.
   748c5daa: finish them **28** on base 1141 (run 30160, panel_ref 0fddef19; 0 divergences; as judged 0 late). 56% met its aim
   (1591 of 2864); 21.7 blocks and 107 garbage cells a minute; 272 wasted threes (1.63 a minute), 8 of them the board's save. Fill on
   2257 next (run 30254), then switching on 1243.
   748c5daa: fill 25 on base 2257 (run 30254, panel_ref 0fddef19; 0 divergences; as judged 1 swap late) -- combo_storm 5 at 3845
   (board), factory 1 at 4665 (reach: last break 3536, clock-cut 36), large_garbage 7 at 13176 (board: window min 31). 51% met its aim
   (895 of 1748); 22.4 blocks and 128 garbage cells a minute; 219 wasted threes (1.42 a minute). Cases run30254_*; 5fd392ab against
   748c5daa from 300 and 600-1200 frames before each loss.
   5fd392ab against 748c5daa (1465): the same at every point -- large_garbage 7 lives from 12577, lost 13112 from 12877; factory 1
   lives from 3466, lost 4683 from 4366; combo_storm 5 lives from 3246 and 3546, both builds. The hold's reserve is in none of the
   three: 5fd392ab loses them as 748c5daa does. Combo_storm 5 buried from ~2600 (no line lives past ~3900 from 3250); large_garbage 7
   starved (12-21 panels for 900 frames); factory 1 reach (last break 3536, the window 6-9, clock-cut 36).
   Finds on 748c5daa (1465): combo_storm 5 lives from 3714, loses from 3726; factory 1 lives from 4271, loses from 4306; large_garbage
   7 lives from 12681, loses from 12697. Each turn is timing (the takeovers play their own lines); what the three share is the hold
   played decision after decision beside lines cut by the floor, the window or the landing that outlive it by 50-90 frames (large
   garbage 7, 12785-12821: the hold 193/178/157 beside cut lines lost 245-267). c3e6dfb1 (748c5daa with the first net's margin half
   a break's time out of danger): the suite's 40 points the same on both builds. Fill on 2267 (run 30326).
   c3e6dfb1: fill **28** on base 2267 (run 30326, panel_ref 0fddef19; 0 divergences; as judged 7 swaps late in 3 games, at most 14
   frames). 53% met its aim (975 of 1855); 22.5 blocks and 129 garbage cells a minute; 270 wasted threes (1.62 a minute), 16 of them
   the board's save. Switching on 1243 next (run 30379), then finish them on 1151.
   c3e6dfb1: switching 25 on base 1243 (run 30379, panel_ref 0fddef19; 0 divergences) -- factory 2 at 7162 (window: a b6 carried
   6857-6999 with the window 12 to 3, then holds at 2-5), large_garbage 2 at 19028 (window), large_garbage 3 at 14648 (board: 11-16
   panels). Fill 47%, finish them 52%; 21.9 blocks a minute. 5fd392ab, 748c5daa and c3e6dfb1 replayed from 300 and 600 frames before
   each loss play alike at every point (factory 2 and large_garbage 2 live from both on all three; large_garbage 3 lives from 14049,
   lost 14647 from 14349 on all three): neither the hold's reserve nor the half-break net is in them, on the base 5fd392ab played 28
   on. Finds on c3e6dfb1 next.
   Finds on c3e6dfb1 (1465): factory 2 lives from 6985, loses from 6999 (the b6's last swap; the takeovers play alike until a swap
   lands 14 frames apart); large_garbage 2 lives from 18826, loses from 18849; large_garbage 3 lives from 14236, loses from 14266.
   c3e6dfb1: finish them 26 of 27 on base 1151 (run 30427; combo_storm 4 sent to another runner, run 30435, not counted) --
   factory 6 at 16533 (board: last break 16494, window min 18). 56% met its aim (1481 of 2642); 21.1 blocks a minute.
   Large_garbage 2 #30379 at 18826: the hold (lost 154) over a lineup lost 260 by the perch floor (rank.c THE PERCH FLOOR), the
   lineup's loss read with its walk charged (88). 829abf39 (c3e6dfb1 with the perch floor never putting the hold over a line whose
   own board is lost half a break's time or more later): the suite's 46 points the same on both builds. Switching on 1253 (run
   30497).
   829abf39: switching 27 on base 1253 (run 30497, panel_ref 0fddef19; 0 divergences; as judged 0 late) -- combo_storm 5 at 14072
   (window: a b12 of 11 swaps from 13633, the only line living past the hold's 26, walked the window 19 to 0; lives from 13912 and
   loses from 13934 -- the takeover asks at 13924 and plays another survive; 13948 the hold put over the survive in progress, its
   next moves lost 167 against 99, by THE HOLD COLLECTS THE MOVES). Fill 46%, finish them 53%; 22.1 blocks a minute. e4c2ce4f
   (829abf39 with the hold not collecting the moves over a line in progress whose next moves outlive it by half a break's time):
   the suite's 48 points the same. Switching on 1263 (run 30570).
   e4c2ce4f: switching 27 on base 1263 (run 30570, panel_ref 0fddef19; 0 divergences; as judged 4 swaps late in 2 games, at most 3
   frames) -- large_garbage 5 at 19972 (board: last break 19661, window min 3). Fill 45%, finish them 53%; 21.9 blocks a minute; 271
   wasted threes. Find (1465): lives from 19719, loses from 19733. Every line's own reading had the board lost by 19950 from 19677 on:
   a survive of six swaps breaking nothing walked the window 9 to 3 and nothing broke after; the takeover from 19719 lives as the same
   line's last two swaps land later, its hold then lost at 163 and a break of 6 found at 19795. No decision of the losing path ranks a
   line its own board keeps longer. On the suite, e4c2ce4f's fix acts at combo_storm 5 #30497's 13948 and the flatness floor
   (k1714) then puts the same hold over the same line (its next moves 167 against the hold's 99): both builds lost at 14070.
   a9614d3b (e4c2ce4f with the floors keeping a line in progress beside the hold whose next moves outlive it by half a break's time,
   keptOverFloor): replays of combo_storm 5 #30497 and large_garbage 5 #30570 against e4c2ce4f next.
   keptOverFloor): the suite's 50 points the same on both builds, every loss on the same frame -- a change that turns nothing, not
   run 28 games. Combo_storm 5 replayed from 13940 and 13944 (inside the live line 6,2;6,3) on 829abf39, e4c2ce4f and a9614d3b: all lose
   (14083, 14070). The takeover's own decisions before it differ from the game's (at 13938 the line 4,2, every proposed line unjudged
   by the clock), so no replay reaches the game's 13948 decision. Large_garbage 5's two takeovers differ by the window: the losing one
   presses the survive line's last two swaps (3,3;3,4) by 19760, the window 3 from 19776 and no break found at 19789-19817 (br=0); the
   living one has them unpressed at 19760, the window 5, and at 19795 finds a break of 6 in 4 swaps that begins with them. Four of the
   last nine losses end with the window at 0-3. The reserve (break_reserve, 20 actions) on the suite at 26 (b8245648) and 32 (214e136c).
   At 1465 on the suite, 26 turns 3 and loses 2, 32 turns 4 and loses 2; from 13772 (combo_storm 5 #30497) 32 lives at 5 rates of 5,
   e4c2ce4f and 26 at 3; combo_storm 6 #29678 from 13848, e4c2ce4f lives at 2 rates of 5 and 32 at none; and at 32 the test of the break
   begun kept fails (a break walking 17 that leaves 21 is read as leaving no break's walk) -- the reserve stays 20. From 13772 the two
   builds part at 13917: e4c2ce4f's order puts the hold, lost at 82, first through a level over a toward lost at 130 that beats the hold
   alone. 6d4616d8 (outlivingFirst also moves up a line beating a hold lost within a break's time by NEAR_GAIN frames): the suite's 50
   points the same, combo_storm 5 from 13772 alike (lives at 900, 1300, 1550). Switching on 1263 again (the owner: a mode may keep its
   base), 89dab39e.
   b54f718b (89dab39e's build): switching **28** on base 1263 (run 30646, panel_ref 0fddef19; 0 divergences; as judged 32 swaps late in
   3 games, at most 19 frames). Fill 45%, finish them 52%; 22.0 blocks and 118 garbage cells a minute; 272 wasted threes (1.63 a
   minute). Every mode 28/28: merged to main.
   The window deaths: combo_storm 8 (13470) -- at 12887, with the block in the air (under=0), a survive line of 11 swaps walking 57
   for 4 cells played over the hold by k1431 on its next moves' promise (then733); the window 28 to 10 by 13085, 0 by 13278. The
   window and spend rules read decF.under and are silent while a block is in the air. combo_storm 7 (5321, Ranmaru Extra): at 5020
   a break of 36 lost at 601 cut as a wasted three (cutsShort: the line in progress's own three) beside the carry breaking 4 lost at
   211; the window then 18 to 0 on two breaks of 4. On the logged boards in the harness the cut reproduces, and isSave without the
   chain's clause plays the 36. Next (Ranmaru Extra): isSave lets a lasting break through where it breaks a row more than any kept
   line.
   Chains that break resting garbage (Ranmaru Extra, the harness on e344df47's headless 28's GAMBITL boards -- each game's last 128
   decisions, no run): of 1108 fill boards under garbage with a break the aim, a line of up to 3 swaps breaking garbage by a link of
   a chain of three or more exists on 195 (17.6%; combo_storm 39%, large_garbage 14%, factory 3%), within 4 about 21%; the decision's
   own options already held a break ending in three or more on 121 of them -- one nothing proposed on 74 (6.7%). No proposer built.
   Main against the branch on fill (Ranmaru Extra, run 25125 on f20c97c0 against 26602, 26660, 26728, 26971, 27021, 27360, 27463):
   chains of three or more 57.7% of main's attacks, 56.2% the branch's mean with a spread of 1.0 (one run's standard error 1.2) -- not
   a difference these runs show. Under garbage the share drifts, 52.1% on main, about 50 on 26602-26728, 48-49 since: lineup lines
   begun that break and chain three, 13.8 per 10 minutes on main, 9.0-10.9 on every branch run from 26602 (318d64d5); survive's chains
   of three that break nothing, 8.8 on main, 14-17 since 26728 (40fe493c). Calm level. The order and the promises kept are alike. Next:
   the two builds on the same recorded boards in the harness, fill's words at a runner's work, and f20c97c0..318d64d5 bisected there.
   The same 3578 boards (every GAMBITQ board of 25125, 27021, 27360, 27463) on f20c97c0 and on eb13dc81, fill's words, work 250000:
   the line put first the same kind on 3486; chains of three or more 66.2% of the attacks begun on main, 65.5% on the head; main x3+
   where the head is not 18, the head where main is not 22. Main begins no attack the head does not. Untested there: the line in
   progress (carriedKept, the guard, the net). From the logs (25125, 27021, 27360, 27463): fresh breaks under garbage promising three
   or more, 1662-1994 begun; x3+ sent before the next line begun 30.1-30.7% on all four; another line begun within 60 frames 35-38%;
   the line in progress put down 29-33%, the attack first deciding 12.3% on main and 6.8-9.0% on the branch. Fill plays as main does.

   2ee44b2b (under garbage, a fresh line that breaks no more and walks more than the line in progress has left must beat it by a
   break's time; the log's dear=; build e344df47): headless 28 (run 26278's fill games at 900, gambit-breakpoint 51358492895) 28/28;
   57% met its aim (1026 of 1802; 60ce8e49 58%, 1016 of 1756); 218 wasted threes (1.31 a minute; 60ce8e49 1.28), 15 of them the
   board's save; 23.1 blocks and 134 garbage cells a minute; 0 divergences; dear= on 1668 decisions; w3x= on 2782. Fill on 2027 next
   (run 27463).
   Its wrong attacks in fill, 776: chain 2 x444 (387 of them under garbage, the decision's aim a break), combos of four or more x332.
   Of the 2x, the extension had kept a line taking the cascade to three or more on 1273 decisions where the cascade alone chains two;
   it was offered on every one (as extend, or lineup while a slab pops). Of the 26864 fill decisions, 1411 played a line chaining under
   three beside one chaining three or more: that line lost a break's time sooner or more on 400, sooner by less on 620, no sooner on
   391 -- keys 1448 (the line in progress, 67), 1435 (the hold collecting the moves, 42), 1463 (the break that pays, 38 later and 7 the
   same, the chain within the list on all), 2389 (27). Next (b4653862): 1463 not over fill's own chain lost no sooner (fillOver).
   Fill's share in switching, 27414 against 27195, read again (Ranmaru Extra): the use test cut no more survive lines (485 decisions
   against 502) and passed as many with a three (177 against 181); of the chains of three lost from survive lines, 20 of 33 (29 of 61
   before) began with no three. 446 of 901 against 499 of 928, on different bases, is 4.3 points with about 2.3 of spread: not
   established. Looked at again if the next switching run on this play is under 50%.

   4a5faa15 (60ce8e49's play with the logs w3j=, netNo=, walks= and acts=): switching 27 on base 1133 (run 27414, panel_ref 0fddef19;
   0 divergences; as judged 5 swaps late in 3 games, at most 9 frames) -- factory 8 at 11685 (reach). Fill 48% met its aim (441 of
   926), finish them 52% (740 of 1412); 22.4 blocks and 120 garbage cells a minute; 231 wasted threes (1.41 a minute, against 2.25 on
   2746db90's 1123), 3 of them the board's save. Its find next.
   Its walks (Ranmaru Extra, 13579 decisions under garbage with the window under two breaks' walks that played a line): a line lost no
   sooner, breaking no less and walking less was offered on 906 (6.7%), 2% of the actions -- the order does not choose dear lines. A
   fresh line played over the line in progress offered beside it: 2313 decisions, 83 a game; under garbage 1758, of them 447 breaking
   no more, walking more than the carry had left and lost under 100 frames later or sooner -- about 8000 actions over the run, a game's
   window about 2700. Decided by no single key. Next: a guard keeping such a line in progress (the mode's attack exempt). Fill's share
   in switching 53% to 48% against 27195: the chains of three from survive lines 61 to 33, their three on the way refused by the use
   test where a break does not pay it; fill alone 56 to 55.
   Its factory 8 (gambit-breakpoint 51345865075): loses from 11579 at 1100 and 11601 at 1300, from no takeover at 900 or 1465 -- a
   board on an edge.

   df2a00e1 (the three's own panels): headless 28 (gambit-breakpoint 51339127796) 26/28 -- factory 5 at 18703, factory 8 at 17184; 54%
   met its aim (994 of 1839); 217 wasted threes (1.32 a minute), 10 of them the board's save; 23.7 blocks and 136 garbage cells a
   minute; w3x= cut 5641 lines (60ce8e49 4618). Worse than 60ce8e49 on survival, threes and aim: taken out (d29d7f36 reverted), the
   logs kept (w3j=, netNo=, and each option's walk, walks= and acts=). Switching on 1133 next with 60ce8e49's play and the logs.
   Why aim fell on it (Ranmaru Extra, every attack joined to its line): on aim 1016 to 994, off it 740 to 845 -- combos of four 174 to
   258, chains of 2 414 to 446, of 3 503 to 468, of 4 284 to 251. A chain walked into place lines up a three on its way; the three's
   own panels fail the use test on more of them, and a four is what stands beside them. The wasted threes left are pressed on lines in
   progress and as saves, where the use test is not asked: the step-grain gap closed. Switching run 27414 (4a5faa15).

   Next (f623aa70 and its build): 60ce8e49 with the three's own panels in the judge's follow-through (Ranmaru Extra's d29d7f36 -- on
   26811 factory 2's replay, gambit-breakpoint 51334410127, the judge's three was six cells, two clears' panels, on 21 of 72 stepped
   lines, 18 of them called used: the three's cells are those the step's end holds matched in a clear of three, its dropped panels
   read where they matched), with the logs w3j= and netNo=. Its headless 28; the bar wasted threes under 1.28 a minute.

   60ce8e49: fill 26 on base 2017 (run 27360, panel_ref 0fddef19; 0 divergences; as judged 8 swaps late in 5 games, at most 19
   frames) -- factory 3 at 6980 (reach), factory 7 at 7380 (window: at 5 actions or fewer on 19 decisions). 55% met its aim (963 of
   1759); 23.2 blocks and 133 garbage cells a minute; 192 wasted threes (1.21 a minute), 5 of them the board's save. Its finds next.
   Its factory 7 (live log): from 7288 the window at 1 or 2 and the hold played; at 7350 a toward of eight lost at 217 played over the
   hold lost at 31; at 7355 the floor cuts it in progress (`carry:212:w2`) beside the hold lost at 26 and the net does not put it back
   -- again at 7359 and 7366-7369; lost at 7380. Which of the net's exclusions held it out is being read.
   None (Ranmaru Extra): played on, the carry's board is lost at 26 as the hold's (pl=2/0/0/0/26/26), the window at 1 or 2 -- the 212 is
   the line alone. The loss is the window spent before 7350. Finds (gambit-breakpoint 51334853602, 51335332315): factory 7 loses
   from 7185 at 900 and 7199 at 1100, none at 1300 or 1465; factory 3 from no takeover 60 frames before, made again from 6531
   (run27360_factory_3_fill_e). Three window losses now (26971 and 27110 combo_storm 4, 27360 factory 7): the window's spending read
   next.
   Factory 3 from 6531 (gambit-breakpoint 51337491745): no takeover loses at any rate -- no replay.
   The three window losses (Ranmaru Extra): the window under 10 for good 123 to 261 frames before each loss, half spent already 600
   frames out (28 to 36 of 76), the hold lost within 60 to 210 frames all the way down -- boards kept a row at a time. In factory 7
   of 27360, eight lines begun in 500 frames, 50 swaps, each a break of one row, six of them taken over before their last swap; in
   combo_storm 4 of 27110 six in 230 frames, each over by the next. Whether a line that walked less was offered the logs cannot say:
   next, each option's walk logged.

   60ce8e49 (2746db90's play with the two logs and the three used -- Ranmaru Extra's 8ced8631: a three is followed through by a
   payoff in time that clears a panel it dropped, for the lines not in progress; run 27021's wasted threes): headless 28 (run 26278's
   fill games at 900, gambit-breakpoint 51322691180) 27/28 and factory 7 stopped still playing -- none lost; 58% met its aim (1016 of
   1756); 208 wasted threes (1.28 a minute, against 2746db90's 1.49 on the same games), 11 of them the board's save; 23.2 blocks and
   135 garbage cells a minute; 0 divergences; w3x= on 2758 decisions (the line played one 374, the waste cut took 4618 such lines, the
   net put 155 back). Fill on 2017 next (run 27360), then finish them and switching on the same build.

   3c18aa78 (2746db90 with the frame loop's drop log, fill's chain over the line in progress in the break that pays alone, Ranmaru
   Extra's a0d7c171, and the break search's kind logged, brX=): headless 28 (gambit-breakpoint 51301308727) 24/28 -- combo_storm 3 at
   7465, combo_storm 6 at 18080, combo_storm 7 at 7337, factory 4 at 11626 (the last three on 3fa573e4's frames); 58% met its aim (949
   of 1623); 249 wasted threes (1.61 a minute); 23.1 blocks and 134 garbage cells a minute; fo= on 261 decisions. Combo_storm 6 first
   parts from 2746db90 at a 1453 decision (2720). No aim gained: both forms taken out (the head 2746db90's play and the two logs); its
   live fill on 2017 (run 27316) cancelled. The break search on it (brX=, 7302 searches that found a break): the first break the list's
   kind 1359; a list break on its level passed 0; one found deeper 404; none within three levels 1844; none, the search ended before
   three levels past 3695.
   Of those 3685 searches ended early (Ranmaru Extra): the break job's clock at 74% or more of its budget 2242 (61%), at the depth 62,
   neither 1361 (no lines left or the search's own stop -- told apart by brX's e<n> from d37840c0). Of the 404 list breaks found deeper,
   the line played already chained three or more on 276; the rest no single key. Next: the search beside the decisions carrying on
   past a first break the clock ended, for the list's break, handed to the next decision.
   That change (Ranmaru Extra, 7beb20f0: the search beside the decisions carries on within the list after its break off it, and its
   list break is the next decision's first line): on 26811 factory 2 from 4022 at 1465 (gambit-breakpoint 51312183352) it searched
   within the list on 72 decisions and found the list's break on 64, in 1 to 6 slices, where the decision's own second pass found none
   -- but handed it to the next decision once, offered 0. The hand-over is being found (log only, 4a676742).
   Reworked (3627af8f: the thread goes on for a break of the list's own kind, breakCat 2, the pass the clock ends): on the same replay
   it searched on after 41 decisions, about 0.3 s each, and found a list break on 3, handed 1, offered 0. Past a first break of
   another kind the list's break is mostly not within the beam's reach: time is not the lever. Closed without a 28. The frame loop's
   drops on 3c18aa78's 28: a line in hand dropped 55 times (reveal 29, wasteGuard 25, wasteDefer 1), none in a lost game's last 600
   frames -- closed too.
   Fill's attacks on 27021 by the play of our last swap within 120 frames (on aim / extra): none 417/193 (68%), carry 297/296,
   survive 80/93, extend 71/44, break_search 53/53, entry 33/24, lineup 30/18, clear 13/29, break_line 22/19, nearest 4/19,
   carry_wait 0/16. The extras: chain 2 x421 (192 with no swap of ours), combo 4 x250, combo 6 x98, combo 5 x37; the lines in progress
   make 213 of the combos. A break sending a combo of 4 or more was played on 2920 decisions; on 195 a break of no less with no such
   combo, lost no sooner, was offered (kept under the line in progress on 80, k1438). The combos are mostly the board's only breaks.
   Wasted threes on 27021 (Ranmaru Extra, 229 GAMBITW): the line that made the three -- break_search 140, survive 30, extend 17, lineup
   16, entry 15; pressed as a set-up the decision said paid (guard=2) 201. After: the same line went on and its own break did not use
   the three 108; the line no longer played when the payoff came 114; no payoff 7; 85 dropped no panel. The judge counts a three
   followed through where a later step of the same line breaks or chains in time (judge.c threesThrough); the count, where the payoff
   clears a panel the three dropped (front.c usedBy). Next: the judge's follow-through by use.

   3fa573e4 (2746db90 with the frame loop's drop log, Ranmaru Extra's d6fa3308, and fill's chain over the line in progress in the
   keys that keep it, Ranmaru Extra's a05553b7 -- on 27021, 291 of the 395 decisions where a chain of three or more was passed over
   were keys 1453, 1622 and 1438 keeping the line in progress; this change lets fillOver decide in 1438 and 1453 where the window
   leaves the chain line a break, the log's fo=): its headless 28, then fill on 2017.
   On 27021 (Ranmaru Extra, the logs): key 1622's 77 decisions -- a chain of 3+ made within 300 frames on 40 of them anyway, 45 at a
   window of 8 or under -- left as it is. Fill's wrong attacks with no swap of ours just before them: the last line within 300 frames
   on all 302, judged to end in a chain of 2 on 141; a chain of 3+ offered and passed over on 9. The order had none to choose: a break
   whose falling garbage chains to three has to come from the break search, which scores nearness and walk only. Next, log only: per
   break search, the best chain among the lines found breaking as much as the one offered (brX=).
   3fa573e4's headless 28 (run 26278's fill games at 900): 23/28 -- combo_storm 3 at 7465, combo_storm 6 at 18080, combo_storm 7 at
   7337, factory 2 at 18861, factory 4 at 11626; 59% met its aim (951 of 1616); 242 wasted threes (1.57 a minute), 21 of them the
   board's save; 23.1 blocks and 133 garbage cells a minute. fo= on 1607 decisions: 1438 gave way on all of them, 1453 on 264 -- the
   line in progress put down for a chain line 1607 times. Its live fill on 2017 (run 27247) cancelled. Next: 1453's part alone, with
   the brX= log.

   2746db90: switching 27 on base 1123 (run 27195, panel_ref 0fddef19; 0 divergences; as judged 22 swaps late in 2 games, at most
   19 frames) -- factory 1 at 12991 (order: a break lost no sooner passed over for the hold three times). Fill 53% met its aim (495 of
   936), finish them 53% (715 of 1340); 22.2 blocks and 120 garbage cells a minute; 369 wasted threes (2.25 a minute), 10 of them the
   board's save. Its find next; the offense change (fill's chain over the line in progress in keys 1453 and 1438) built by Ranmaru
   Extra on 2746db90 with the frame loop's drop log (d6fa3308).
   Its find (gambit-breakpoint 51290701082): factory 1 loses from 12794 at 900 and 1100, 12915 at 1300, 12840 at 1465 -- at 1465 the
   takeovers alternate (12816 lives, 12840 loses, 12885 lives). 12816 against 12840: at 12885 the living one plays a toward of eight
   swaps lost at 133, then a survive lost at 300; the losing one plays a level lost at 107 over that toward by the garbage let down
   (k1895, the walk charged inside a break's time), and is lost at 12993. A board on an edge; no change made of it.

   2746db90 (eadc42f7 with the net's bar the best line left for a cut line breaking garbage -- Ranmaru Extra's 8668028e, run 26811
   factory 1 -- and the net's margin in danger a reaction's time, as the save test's -- run 27110 switching factory 2): replays of
   26811 factory 1 from 12251, large_garbage 2 from 14797 and factory 2 from 4022, then its headless 28.
   Replays (gambit-breakpoint 51281181705, 51281590637, 51282054013): factory 1 from 12251 survives at 1100, 1300 and 1465 (eadc42f7
   lost at 1100 and 1465, 12804 and 12787); large_garbage 2 and factory 2 survive on both. Headless 28 (run 26278's fill games at
   900): 26/28 -- combo_storm 3 at 7465, combo_storm 7 at 11145; 58% met its aim (1000 of 1713); 238 wasted threes (1.49 a minute), 20
   of them the board's save; 23.3 blocks and 134 garbage cells a minute; 0 divergences. Switching on 1123 next (run 27195).
   26971 combo_storm 4 with the frame loop's drops logged (Ranmaru Extra, d6fa3308 log only, gambit-breakpoint 51288765258, from
   11363 at 1465): the answers were not passed over -- the plan was dropped whole under them. At 11364, a frame into the takeover, a
   `board` drop takes the line keyed at 11358 (its first swap planned for 11371) and aborts the question that carried it; at 11398 a
   `reveal` drop (front.c REVEALCLEAR, a colour shown coming to a clear) takes the break of 24 in progress, three swaps left, the window
   at 2 to 4, and aborts its question -- the next answer finds the window too short for its rest and plays a survive breaking 4. The
   first may be the takeover's own; the second is the bot's.

   eadc42f7: switching 25 on base 1113 (run 27110, panel_ref 0fddef19; 0 divergences; as judged 4 swaps late in 2 games, at most 3
   frames) -- combo_storm 1 at 20550 (board), combo_storm 4 at 15819 (window: at 5 actions or fewer on 15 decisions), factory 2 at 2630
   (reach). Fill 52% met its aim (480 of 929), finish them 52% (668 of 1285); 22.3 blocks and 120 garbage cells a minute; 340 wasted
   threes (2.13 a minute), 7 of them the board's save. Its finds next.
   Its factory 2 (live log): from 2458 the hold is played to the loss, a cut line outliving it by about 70 frames each time (2500
   `clear:202:w2` beside the hold at 131; 2541 `toward:161:w37` beside 90; 2579 `setup:119:w37` beside 52); the net asks a break's
   time (rankSave) where the save test asks a reaction's time in danger (isSave). Next with the net's bar: the margin in danger a
   reaction's time.
   27110's finds (gambit-breakpoint 51273570539, 51274000599, 51274431112): combo_storm 4 loses from 15716 at every rate (lost at
   15820); combo_storm 1 and factory 2 lose from no takeover 60 frames before their losses, made again from 19951 and 2181
   (run27110_combo_storm_1_e, run27110_factory_2_e). Combo_storm 4 at 1465 (15709 lives, 15716 loses): the allowance 2 to 9 from
   15710, every decision a hold while the board settles; the living takeover's toward at 15777 begins a step nearer the cursor (14 keys
   against 18) and at 15796 finds a two-swap break of 28 with the window at 4; the losing one's toward leaves the window at 2 and finds
   none. The window was spent before 15700.
   The earlier cases (gambit-breakpoint 51276640174, 51277069015): no takeover loses -- factory 2's at 2571, in finish as the live game,
   breaks at 2603 and lives; neither replays.

   eadc42f7: finish them 28 on base 1081 (run 27060, panel_ref 0fddef19; 0 divergences; as judged 1 swap late, 3 frames). 55% met
   its aim (1536 of 2813), its first ({"combo":"==8"}) 5%; 21.5 blocks and 107 garbage cells a minute; 295 wasted threes (1.77 a
   minute), 6 of them the board's save. Switching on 1113 next, the same build.

   eadc42f7: fill 28 on base 2007 (run 27021, panel_ref 0fddef19; 0 divergences; as judged 8 swaps late in 4 games, at most 7
   frames). 56% met its aim (1022 of 1828); 23.3 blocks and 134 garbage cells a minute; 307 wasted threes (1.84 a minute), 7 of them
   the board's save. Finish them on 1081 next, the same build.

   eadc42f7 (eb507f68 with the hold's aim only at work -- Ranmaru Extra's 8e918e9c; runs 26863 and 26914 combo_storm 8): its replay of
   26863 combo_storm 8 from 15834 survives at 1465 where 981fa980 lost at 16062 (gambit-breakpoint 51260939990); headless 28 (run
   26278's fill games at 900, gambit-breakpoint 51264325233) 26/28 -- combo_storm 6 lives for the first time; large_garbage 2 at 8351,
   large_garbage 8 at 16091; 58% met its aim (1016 of 1765); 270 wasted threes (1.67 a minute), 27 of them the board's save; 23.6
   blocks and 136 garbage cells a minute; 0 divergences. Fill on 2007 next (run 27021).

   eb507f68: fill 26 on base 1997 (run 26971, panel_ref 0fddef19; 0 divergences; 0 swaps late) -- combo_storm 4 at 11617
   (window: at 5 actions or fewer on 10 decisions), large_garbage 4 at 8997 (board). 56% met its aim (982 of 1742); 22.9 blocks and
   132 garbage cells a minute; 295 wasted threes (1.84 a minute), 10 of them the board's save. Its finds next. 26914's finds
   (gambit-breakpoint 51257813930, 51258190508): combo_storm 8 loses from 606 at every rate (lost at 699); large_garbage 7 from 9895
   at 1100 and 1300, 9967 at 1465, 9949 at 900.
   26914 combo_storm 8 (from 99, at 1465): 586 lives, 606 loses. The living takeover's ask at 606 has the cursor at 4,4 (allow 41) and
   plays an 11-swap break of 36 beginning 4,4 (lost 468); the live game's has it at 2,1 (allow 36), finds no break (brMs 283 of 365)
   and plays a set-up -- its hold at 586 walked the cursor five actions to a level lost at 78 beside the hold's 71. The mechanism of
   26863 combo_storm 8, which the hold's aim (8e918e9c) is for.
   26811 factory 1 found again on eb507f68's sources (Ranmaru Extra, gambit-breakpoint 51262326744, at 1465): lives from 12229, loses
   from 12251. At 12267 the dead break of six is cut by the floor beside a survive lost at 242 that breaks nothing -- the net does not
   fire, the survive outliving the hold; at 12333 the floor cuts a break of six lost at 302 and a clear lost at 176 is played (hold 49).
   Next after the aim: the net's bar the best line left -- a cut line breaking garbage put back where it is lost a break's time after
   every line left.
   26971's finds (gambit-breakpoint 51262904432, 51263334155): combo_storm 4 loses from 11363 at every rate (lost at 11618) -- a
   window game, the allowance 2 to 8 from 11358; the losing takeover begins a break of 20 at 11371 where the living one begins one of
   16 at 11363, and at 11424 puts a break of 24 in progress (3 swaps left, lost at 261) down for a survive breaking 4, the window at 0
   by 11472. Large_garbage 4 loses from 8868 at 900, 8906 at 1100, 8919 at 1300, 8930 at 1465.
   Combo_storm 4 read again (Ranmaru Extra and Ranmaru): no key put the 11371 line down. It answers a question posted at 11345; the
   next question was posted at 11369, before it was keyed, and that answer -- judging the line dead -- was keyed at 11376, while a
   later decision that carried the line (11384, `from=11371`) was never keyed. At 11424 the answer to the 11398 question drops the
   24-break in progress (window: `carryDrop=2:...:c0w`) where the 11422 decision offered it at 261. The frame loop keys the answer to an
   older question over a newer one that had the line in hand -- next: the log of each answer taken and not keyed, and why.
   Fill's aim on 26971 (the summary's wrong attacks): 760 of 1742 extra -- chain 2 x393, combo 4 x244, combo 6+ x90, combo 5 x33;
   by the play of the last swap: carry x264, none within 120 frames x189 (168 of them garbage falling on its own), survive x87,
   break_search x67, extend x48, clear x28, entry x20, lineup x20. The lines in progress and the breaks make most of them.

   eb507f68 (3f26cd8a with the net admitting a dead line that broke garbage, read by its own lost frame -- Ranmaru Extra's 981fa980;
   run 26811 large_garbage 2): its replay of 26811 large_garbage 2 from 14797 (gambit-breakpoint 51256030068) survives at 1100, 1300
   and 1465, where 3f26cd8a lost at 15234, 15170 and 15169 -- at 14809 the nine-swap break of six, dead at 235, put back and played
   (`back=break_search:235:57:w1002`). Fill on 1997 next.

   3f26cd8a: fill 26 on base 1987 (run 26914, panel_ref 0fddef19; 0 divergences; as judged 3 swaps late in 2 games, at most 10
   frames) -- combo_storm 8 at 698 (board, in the opener), large_garbage 7 at 10074 (board). 57% met its aim (982 of 1731); 23.3
   blocks and 134 garbage cells a minute; 302 wasted threes (1.92 a minute), 16 of them the board's save. Finds next (combo_storm 8
   from 99: run26914_combo_storm_8_fill_e).

   3f26cd8a (37c0cdef with the safety net after every cut, Ranmaru Extra's -- run 26863 factory 5, 26811 factory 1): headless 28
   (run 26278's fill games at 900) 26/28 -- combo_storm 6 at 4567, factory 8 at 13225; 59% met its aim (1005 of 1701); 231 wasted
   threes (1.45 a minute), 14 of them the board's save; 23.5 blocks and 136 garbage cells a minute; 0 divergences. 26811 factory 1
   from 12433 still lost (12697, 12855, 12856 at 1100, 1300, 1465). Fill on 1987 next (run 26914).
   Its factory 1 at 1465 (gambit-breakpoint 51252550584): the net puts a line back at 12453, 12487, 12620, 12638 and 12666 (`back=`),
   each a carry or survive the floor took out, its life falling by the frames gone (312, 278, 244, 210); at 12581 the floor takes the
   carry lost at 184 beside the hold lost at 122 -- less than a break's time apart, no net -- and at 12600 the overspend cut (w31, never
   put back) a toward lost at 266 beside the hold lost at 103, the hold played. Lost at 12856.
   26863 combo_storm 8 traced (Ranmaru Extra, gambit-breakpoint 51254415693): the two asks are on the same board a frame apart; the
   living one's cursor is at 4,1, the losing one's at 5,5 -- walked five actions during a hold under garbage -- and from 5,5 the break's
   first swap (2,1, of a 12-swap break of 28) is never a first swap of the search, which ends on its own at 156 of 466 ms finding none.
   The dead-line net (981fa980, on 3f26cd8a) is on 26811 large_garbage 2 from 14797 (gambit-breakpoint 51256030068).

   37c0cdef (e550d593, a line whose swaps touch the whole bottom row carried, the line in progress paid late not counted among
   the lines the waste cut keeps, and in danger a line leaving the rise a three a save -- run 26811 factory 2): fill 26 on base 1977
   (run 26863, panel_ref 0fddef19; 0 divergences; as judged 40 swaps late in 3 games, at most 31 frames) -- combo_storm 8 at 16058
   (board), factory 5 at 2991 (board). 58% met its aim (981 of 1698); 23.1 blocks and 134 garbage cells a minute; 279 wasted threes
   (1.75 a minute), 8 of them the board's save. Its finds next.
   Its headless 28 (run 26278's fill games at 900, gambit-breakpoint 1x): 23/28 -- combo_storm 6 at 4567, factory 1 at 14898,
   factory 6 at 15424, factory 7 at 19556, factory 8 at 16722; 60% met its aim (1007 of 1691); 223 wasted threes (1.43 a minute), 14
   of them the board's save; 23.7 blocks and 137 garbage cells a minute; 0 divergences. Factory 5 of 26863, 2883-2966: lines
   outliving the hold by 100-350 frames cut by the floor (w2), the window and landing reserves (w36, w37) and as waste (w1), the hold
   played each time down to the loss -- 2966, a break lost at 374 cut by the floor beside the hold lost at 26. Next: 66b8e27f, the
   safety net after every cut (decide.c DYING IS NOT AN OPTION, AFTER EVERY CUT; the log's back=). Replays of 26811 factory 1 from
   12433 and 26863 factory 5, and its headless 28.
   26863's finds (gambit-breakpoint 51246776341, 51247155444): combo_storm 8 loses from 15850 at 900, 15696 at 1100, 15674 at 1300,
   15834 at 1465; factory 5 from 2932 lives at every rate (its window ends at 3112), so its case is made again from 2692
   (run26863_factory_5_fill_e).
   66b8e27f's replays: 26811 factory 1 from 12433 lost later (12839, 12839, 12842 against 12785, 12671, 12778 at 1100, 1300, 1465),
   still lost; 26863 factory 5 from 2932 lived on both. Its check "the line in progress paid before its loss, kept" fails on another
   machine's timing: the line put back sorted over a line in progress the cuts left. Taken out; in its place Ranmaru Extra's net
   (b546a70f, built 3f26cd8a): it never fires beside a line in progress the cuts left, never puts back a line that walks the wait's
   window out for no break (rank.c waitSpent), and puts back only what the waste cut, the floor, the window kept and the landing's
   reserve took out (1, 2, 36, 37). Factory 5 from 2692 lives at every rate too (gambit-breakpoint 51250320379): no replay. Next:
   3f26cd8a's replay of 26811 factory 1 and its headless 28.
   26811 large_garbage 2 traced (Ranmaru Extra, gambit-breakpoint 51250641412, at 1465): not search reach -- the break search's beam,
   frontier and ranks are the same in both takeovers to the last level, and both find the break. The losing takeover's judge calls the
   line dead (`cut=break_search:d:w2`): judged pressed through (settled 0) it breaks 6; judged waiting for the board to settle
   (settled 1) it presses three swaps and dies at 105. Which judging a break line gets, and what flips it between two takeovers of one
   board, is being read (judge.c / rank.c JudgeOpts.settled).
   Corrected (gambit-breakpoint 51252635622, the `bsj=` log): every break line is judged pressed straight through. The two takeovers'
   searches returned different lines (brMs 149 of 299 against 74 of 149). The losing one's best, nine swaps, breaks six and its board
   is lost at 235 while the judge still follows it (`o.dead`); the floor's save test and the net skip a dead line, so a survive lost at
   113 is played. Next (Ranmaru Extra, on 3f26cd8a): the net admits a dead line that broke garbage, read by its own lost frame --
   if the front carries a line so marked.
   26863 combo_storm 8 (find 51246776341, at 1465): 15819 lives, 15834 loses -- the living ask finds a break of 28 (brMs 299 of 400);
   the losing one's search ends on its own at 156 of 466 with nothing found. Traced: gambit-breakpoint 51254415693.

   e550d593: fill 25 on base 1967 (run 26811, panel_ref 0fddef19; 0 divergences; as judged 15 swaps late in 1 game, at most 15
   frames) -- factory 1 at 12753 (reach), factory 2 at 4138 (reach), large_garbage 2 at 15156 (board). 57% met its aim (977 of 1709);
   23.4 blocks and 135 garbage cells a minute; 249 wasted threes (1.58 a minute). LINESOONER once in the 28.
   Its finds (gambit-breakpoint 51225577449, 51225982060, 51226193512): factory 1 loses from 12433 at 1465 (12351 at 1100, 12094 at
   900 and 1300); factory 2 from 4022 at 1465 (4079 at 1100 and 1300; nothing lost at 900); large_garbage 2 from 14797 at 1100-1465
   (14786 at 900). Factory 2 from 4022 at 1465: at 4084 a toward of 10 swaps outliving the hold (212 against 42) had swaps in every
   column of the bottom row, so no panel anchored it (`cof=5`); never carried, it ended at 4093 after one swap (`GAMBITE 4093 16 1/10`).
   The next decision's towards were all dead, and it held to the loss at 4126. The live factory 1 played one so at 12689. 25 of the
   28's ~17,800 decisions are `cof=5`. Next: ae9b9131, such a line anchored to its first bottom-row panel and found in every column (a
   swap moves a bottom-row panel along its row only). Replays of factory 2 from 4022 and factory 1 from 12433 at 1100/1300/1465.
   Factory 1 from 12433 at 1465 (12412 lives): at 12476 the waste cut took out a survive lost at 140, nothing left but a hold lost
   at 33 (`cut=survive:140:w1`) -- the case the safety net (a line any cut took out, outliving the hold, put back) is for.
   Large_garbage 2 from 14797 at 1465 (14786 lives): at 14809 the living takeover's break search finds a 9-swap break of 6 and lives;
   the losing one's, and the live game's with more time (brMs 267), find none -- the same board under another search history.
   ae9b9131's replays (gambit-breakpoint 51232640991, 51233024885): the same as e550d593 at 1100, 1300 and 1465 on both cases, on
   the same frames. Factory 2's toward is carried now (4084 `cof=0`), and at 4100 the waste cut takes it out as a line in progress
   paid too late (`carry:196:w1`, the hold lost at 26): the save the cut lets through is measured against the latest loss of the
   lines it keeps, and the line in progress paid too late was counted one of them -- 196 against itself. Next: 0cf8f87e, that line
   not counted among the kept. Replays of both cases.
   0cf8f87e: its replays the same as e550d593 at every rate (gambit-breakpoint 51236594973, 51236991712); its headless 28 (run
   26278's fill games at 900, gambit-breakpoint 51237497878) 26/28 -- combo_storm 6 at 4567 as before, factory 2 at 14031; 59% met
   its aim (1029 of 1752); 237 wasted threes (1.48 a minute), 20 of them the board's save; 23.6 blocks and 136 garbage cells a minute;
   0 divergences. The save test read at 4100 (b1e608ba, its `csv=` log): the latest kept line lost at 36, the carry at 196 -- but a
   swap of it leaves a three the rise makes (`riseMade`), and such a line was never a save. Next: 37c0cdef, such a line a save where
   the latest kept line is lost within DANGER_BREAKS breaks' time. Replays of both cases.
   37c0cdef's replays (gambit-breakpoint 51241752849, 51242127265): factory 2 from 4022 survives at 1100, 1300 and 1465 (e550d593
   lost at 1100 and 1465); factory 1 from 12433 lost at every rate as before (12785, 12671, 12778) -- its turn is the waste cut's
   survive at 12476, not a line in progress. Fill on 1977 next (run 26863), with its headless 28 beside it.

   0e432c00 (40fe493c, under garbage a line breaking a row more than the line in progress ending the frame loop's commitment to it --
   run 26660 combo_storm 5): run 26278's fill games headless at 900 (gambit-breakpoint 1481), 23/28 with factory 7 hung -- combo_storm
   1 at 14701 and factory 4 at 7173 new beside combo_storm 6 and factory 2; 60% met its aim; 209 wasted threes (1.36 a minute). The
   voids barely moved (703 against 40fe493c's 693), but both new losses begin at one the rule added (combo_storm 1 at 4703, an entry
   over line 206; factory 4 at 4418). Taken out (7b9873df: 40fe493c's sources and build). Next: e550d593, the committed line keyed from
   the newest judge's frames where it presses a swap sooner (front.c LINESOONER; run 26728 combo_storm 8): headless 28 (1488) 25/28
   with large_garbage 3 hung -- combo_storm 6 and factory 2 as on 40fe493c; 59% met its aim; 225 wasted threes (1.45 a minute); 23.8
   blocks and 137 garbage cells a minute; LINESOONER 7 times. Fill on 1967 next (run 26811).

   The break search's beam (Ranmaru Extra, run26660_large_garbage_3_fill, traced on the runner): at 3468 the wide beam (100) cuts the
   eight-swap break's six-swap prefix at level 7 ranked 144th of 1375 -- its score equal to the hundredth's (-23697), six off the
   level's best: the score is flat but for the walk's charge (a third of a thousand an action) and a line one swap from breaking six
   scores as any six-swap line does; the cut falls among ties by the sort's order. Keeping ties at the cut to half the beam again
   (2aa3f9de, shelved): at 1465 the break found 50 frames sooner and lived, at 1300 lost where 0e432c00 lived; ties are the level --
   brTie on 92 decisions, ~100 lines kept past the width, the bound biting on 4-6 levels -- a wider beam paid in depth. Open: a beam
   score that tells lines apart (what each line's board is a swap from).
   The waste cut's reference (Ranmaru Extra, run26728_large_garbage_3_fill): at 19445 the toward lost at 244 cut as a wasted three
   against keptLost 589 -- a line the floor then calls dead, its played-on loss counted; 2d594cda (a line cut as waste goes back where
   nothing left outlives the hold by a break's time) lives from 19203 at 1465 where 0e432c00 loses at 19468, alike at 900-1300.

   40fe493c: fill 24 on base 1957 (run 26728, panel_ref 0fddef19; 0 divergences; as judged 32 swaps late in 2 games, at most 19
   frames) -- combo_storm 3 at 2243 (window), combo_storm 8 at 14486 (its last frames ASKNOW, a board predicted lost asked a frame
   ahead each frame), factory 6 at 10664 (reach), large_garbage 3 at 19463 (reach). 58% met its aim (961 of 1670); 23.3 blocks and
   135 garbage cells a minute; 218 wasted threes (1.40 a minute). Neither noreason=4 nor ALTSTALE came in the 28: 22b8b546's and
   40fe493c's changes have not yet met a board live. Fill live on this branch's last ten: 28, 25, 24, 27, 26, 24, 25, 26, 24, 25, 24.
   Finds (gambit-breakpoint 1473-1477): combo_storm 8 lives from its first takeover (14427) at every rate; large_garbage 3 lives
   from 19173, loses from 19203 at 1465 only; factory 6 and combo_storm 3 to come. Combo_storm 8 live, an as-judged loss: from 14390
   the extend in progress (line 695, its three made, the frame loop committed) had 4,3, 4,2, 5,1 to press; the frame loop keys each
   from the frame the judge of q=14350 pressed it from and paces the walk to the input window (allow 9) -- 4,2 keyed at 14469 with 14
   keys, pressed 14482; 5,1 keyed at 14483, pressed 14486 -- while the decision of 14461 judged the same carry pressed at 14461 and
   14475 (ats 0/14), lost at 254, and kept it over an entry breaking the same 20 lost at 468 (rank.c 1445, the break that pays: the
   carry spends fewer panels). The board was lost at 14486. The run's as-judged count, 32 swaps in 2 games, at most 19 frames.
   Combo_storm 3 loses from 1604 at 1465 (1700 at 1100 and 1300, 1831 at 900), lives from 1586: from 1604 the takeover plays at
   1618 a survive of 2 swaps breaking nothing, lost at 129, over an extend breaking 4 (c6, x4) lost at 219 -- rank.c 2338, the later
   loss with the walk charged (71 against 43: the extend walks 22 actions); the two 90 frames apart, short of a break's time, so the
   walk is not kept from turning the order. Factory 6 loses from 10267 at 1465 (10289 at 1100, 9671 at 1300, 10417 at 900); large
   garbage 3 (Ranmaru Extra): at 19441 the toward in progress lost at 243 cut as a wasted three (decide.c 1459) against set-ups lost at
   103 that the floor's and the landing's cuts then took out -- the hold lost at 23 left and played.



   40fe493c (22b8b546, where the hold is lost inside a break's time a line put down for no reason giving way to the best that
   outlives the hold -- answer.c noreason=4, run 26602 factory 8 at 14918 -- and the order's cuts named in the log, cut=): run 26278's
   fill games headless at 900 (gambit-breakpoint 1470), 26/28 -- combo_storm 6 at 4567 as on 318d64d5 and 22b8b546, factory 2 at
   13684 (reach); 59% met its aim; 219 wasted threes (1.37 a minute); 23.5 blocks and 136 garbage cells a minute. noreason=4 never
   came headless. Fill on 1957 next (run 26728).

   Ranmaru Extra's reads (agent board PR #36): combo_storm 6 offline (318d64d5) -- at 1300 and 1465 decided at 4484 (a toward lost 18
   frames past the hold, the question asked at 4455 with three cells of a popping slab unseen), but takeovers that play the same
   toward live; at 900 the turn is 4299 (lives from 4267, loses from 4299), and from 4285 both 22b8b546 and a rank.c carriedKept
   clause (under garbage, the line in progress that breaks nothing not kept over a break that outlives the hold) lose at 900 and
   live at 1100-1465, alike: at 900 the break search finds no break in 74 ms (1000 boards, br=0) where a break of 6 is three swaps
   away -- a search budget, not a rule. Clause withdrawn. Factory 7 of 26602 -- 16915-16997 survival chains that broke nothing
   kept over a toward below the floor (rank.c 1421, 1680); the toward at 16971 cut by the window's reserve (decide.c drainsWin, no
   exception for a dig with no break offered); no takeover sets old against new. Factory 8 of 26602 -- a timing loss: 14918 put a
   set-up for no reason down for the hold lost at 17 over a carry at 91 (answer.c, now noreason=4 in 40fe493c), and from 14913 every
   frame an ASKNOW on a negative budget (front.c, not yet changed); the takeover never meets either. The log now names each order
   cut's lines (cut=, e23f7e53).

   22b8b546: fill 25 on base 1947 (run 26660, panel_ref 0fddef19; 0 divergences; as judged 18 swaps late in 2 games, at most 17
   frames) -- combo_storm 5 at 14430 (board, a break lost no sooner passed over), factory 1 at 17318 (reach), large_garbage 3 at 4111
   (reach). 57% met its aim (997 of 1747); 23.5 blocks and 135 garbage cells a minute; 284 wasted threes (1.79 a minute). No ALTSTALE
   line: the move in hand was never let go in the 28.
   Finds (gambit-breakpoint 1464-1466): combo_storm 5 lives from 14139, loses from 14157 at 1465 (14121 at 1100, 14028 at 900);
   factory 1 lives from 17252, loses from 17259 at 1465 only; large_garbage 3 loses from 3361 at 1465 (3325 at 900 and 1100, 3600
   at 1300). Combo_storm 5 live: at 14139 a survive breaking 24 (lost at 386) chosen over the extend in progress breaking 4 (251),
   whose three was made; the answer left the frame loop's commitment standing (answer.c: the break-first void asks a line in progress
   that breaks nothing; the danger void a carry lost within DANGER_BREAKS breaks), so the frame loop pressed the extend's next swap,
   3,3, on the survive's board (GAMBITCP, GAMBITM 14144) and the break of 24 came to 4 at 14157; the takeover from 14139 starts with
   no commitment and presses the survive's 3,4. Factory 1 (Ranmaru Extra): at 17252 the hold and the toward in progress both lost at
   65, the toward charged its walk to 0 (rank.c 1977) -- held; the takeover that lives keeps the toward and breaks 24 (510).


   22b8b546 (318d64d5 and the frame loop letting go of the move in hand once a swap is pressed from the frame it was judged for --
   front.c ALTSTALE; run 26602 combo_storm 1 at 7000 pressed a move in hand made on 6986's board, its first swap the break's own first,
   taken back): run 26278's fill games headless at 900 (gambit-breakpoint 1462), 26/28 with factory 5 hung (alive at 2700 s) --
   combo_storm 6 lost at 4567 as on 318d64d5; 58% met its aim; 218 wasted threes (1.36 a minute); 23.5 blocks and 136 garbage cells
   a minute. No ALTSTALE line headless: a replay on work starves no decision. Fill on 1947 next (run 26660).

   318d64d5 (the board's save read on each board's own loss, no walk charged): fill 24 on base 1937 (run 26602, panel_ref 0fddef19;
   0 divergences; as judged 0) -- combo_storm 1 at 7018, factory 7 at 17481, factory 8 at 14934 (reach), large_garbage 1 at 3910, each
   no break found. 56% met its aim (974 of 1742); 23.4 blocks and 134 garbage cells a minute; 236 wasted threes (1.53 a minute).
   Headless first, run 26278's fill games at 900 (gambit-breakpoint 1456): 26/28 with factory 7 hung (alive at 2700 s) -- only
   combo_storm 6 lost (4567, window); factory 6 kept; 59% met its aim; 211 wasted threes (1.33 a minute) against cedb83f1's 1.65.
   Finds (gambit-breakpoint 1457-1460): factory 7 loses from 16971 at 1465 and 900 (16997 at 1300, 17002 at 1100); combo_storm 1
   lives from its first takeover, 6959, at all four rates, as factory 8 does from 14875; large_garbage 1 lives from 3851 at 1300 and
   1465, loses from 3828 and 3850 at 900 and 1100. Combo_storm 1 live: a break of 16 (break_search, 5 swaps, lost at 347) from 6936,
   carried to 7003 (2 swaps left, 8,2 then 2,2, lost at 281) with the board on its stop (dies=1 from 7001); the answer to the question
   of 7000 (judged 7006) reads the carry lost at 3 and levels (13), its swap due at 7018; meanwhile the line in hand keys 8,2, 8,3 and
   8,2 on 7009-7011, one key each; lost at 7018.

   whole26278_factory_6_fill_cedb's turn at 10349: the toward of 7 played at 10329 (lost at 185) and handed on was dropped as waste --
   its three paid after its board is lost (carryUnpaid, decide.c 1456), kept only as the board's save (isSave: lostOf, the walk charged,
   a reaction past the latest kept line's with the board in danger); the fresh toward was cut (a swap not there to press), and a ready
   of one swap (97, then 126) was played; the takeover from 10349 walks toward (165) and breaks 24 at 10448.

   0d43bbd3 (after a hold on a board lost inside a break's time, nothing judged outliving it, the next decision's searches keep an
   eighth for judging): plays every case as cedb83f1 does -- run26542_factory_6_fill from 7473 lost at 7558 at 1300 and 1465 (lives at
   900 and 1100 on both), run26542_combo_storm_3_fill from 9408 lost at 9725-9756, whole26278_factory_6_fill_cedb from 10383 at
   10462-10464, run26479_combo_storm_3_fill from 19849 lives at all four (gambit-breakpoint 1452-1455). Factory 6's hold at 7512 was
   beaten by a carry lost one frame later, so the share came in only from 7531 (lost at 27). Taken out. A toward lost no sooner than a
   hold lost inside a break's time put before it (rank.c) failed the answers test (2 questions playing a line lost a break's time sooner
   than one offered) and at 7473 the dig waits (digWaits) held anyway; not run.

   cedb83f1: fill 26 on base 1927 (run 26542, panel_ref 0fddef19; 0 divergences; as judged 2 swaps late in 1 game, at most 2 frames)
   -- combo_storm 3 at 9749, factory 6 at 7557, each board (no break found). 59% met its aim (985 of 1673); 23.0 blocks and 133
   garbage cells a minute; 248 wasted threes (1.56 a minute), 661 threes that broke garbage. Finds (gambit-breakpoint 1450-1451):
   combo_storm 3 lives from 9390 and loses from 9408 at 1465 (9312 at 900 and 1300) -- from 9390 the takeover carries a break of 12 at
   9438, from 9408 it plays an 8-chain fill line breaking 4 at 9444, lost 300 frames later; factory 6 lives from 7455 and loses from
   7473 at 1465 (7378-7395 at 1100 and 1300) -- live, every decision 7455-7552 held, every line it judged lost with the hold (103, 85,
   67, 48, 30), 15 of its last searches cut by the clock; 7491 asked again with twice the work finds a toward living to 119 (185 at four
   times), and the takeover from 7455 walks toward at 7473 and finds a survival line of 348 at 7493.

   cedb83f1 (fewOverHold's few frames also under an eighth of the hold's own life, FEW_OF_LIFE 8; f7a73d72's clause taken out):
   run26479_combo_storm_3_fill from 19849 survives at 900, 1100, 1300 and 1465, where 4cb3740d loses at all four (19997-20001);
   run25610_combo_storm_1_switch from 5470 plays the same game as 4cb3740d (lost at 6009-6052); run20679_combo_storm_2_fill from 12891
   survives at 900 on both and is lost by both at 1100-1465 (13093/13093, 13061/13083, 13060/13067) -- gambit-breakpoint 1444-1446.
   Run 26278's fill games headless at 900 (gambit-breakpoint 1447): 26/28 against 4cb3740d's 27 -- factory 7 kept (4cb3740d's one
   loss), factory 3 lost at 14796 and factory 6 at 10464, each board (no break found); 60% met its aim (1041 of 1745) against 59%;
   266 wasted threes (1.65 a minute) against 1.58; 23.6 blocks and 137 garbage cells a minute against 23.8 and 137. Cases
   whole26278_factory_3_fill_cedb and whole26278_factory_6_fill_cedb: factory 3 loses from 14365 at 900 and 14650 at 1100, and lives
   from 14736 at 1300 and 1465; factory 6 lives from 10349 and loses from 10383 at all four rates -- at 10349 the game put down its
   toward of 7 (lost at 185, from 10329) for a ready of one swap (97, then 126), the toward no longer among the lines judged; the
   takeover from 10349 walks toward again (165) and breaks 24 at 10448. Neither turns on fewOverHold. Fill on 1927 next (run 26542).

   Run 26479's fill losses, finds at 900-1465: combo_storm 3 loses from 19849 at all four rates (19827 lives: it levels at 19849
   and 19864, the survival line lives at 19882); factory 1 from 1804 (a 4-swap extend at 1772 with the window at 4); factory 4 from
   11072 (a 12-swap toward). Combo_storm 3 live held at 19875 (lost at 80) and 19890 (65) over levels of 8 lost at 91 and 86 -- each by
   fewOverHold (rank.c): a few frames are anything under a third of a break's time (97) for any walk of 4 or more. f7a73d72 (the
   window's reserve not kept beside a hold lost inside a break's time) never reached its clause there: from 19849, 1804 and 11072 it
   loses where 4cb3740d does, the same frames at every rate (gambit-breakpoint 1441-1443). Taken out with the next change: fewOverHold's
   few frames also under an eighth of the hold's own life.

   4cb3740d: fill 25 on base 1917 (run 26479, panel_ref 0fddef19; 0 divergences; as judged 0) -- combo_storm 3 at 20000, factory 1 at
   1928, factory 4 at 11253, every one board (no break found). 56% met its aim (970 of 1718); 23.4 blocks and 135 garbage cells a minute;
   270 wasted threes (1.71 a minute). Fill live since 541ddc71's 28 on 1857: 25, 24, 27, 26, 24, 25 -- the runs' measures (held
   unjudged 79-127, lines judged late 997-1167, never idle 33.5-34.8%, input for nothing 9.1-11.5%, a break's actions 8.0-8.6, the next
   break held in factory 76-81%) no different from 25811's (95, 1167, 33.5%, 11.5%, 8.4, 79%).

   4cb3740d (22f3c008 and the last chance taking a line ready for the next block below the floor): run 26278's fill games headless at
   900, 27/28 (factory 7 at 5424, as 22f3c008) against 22f3c008's 26 -- large_garbage 1 kept; 59% met its aim (1048 of 1763); 256
   wasted threes (1.58 a minute); 23.8 blocks and 137 garbage cells a minute. Factory 7's case (900b) loses from 5209: from 5191 the
   takeover extended to a 4-chain in 2 swaps at 5209, the losing one to a 3-chain in 3 with the window at 12. Fill on 1917 next (run 26479).

   Run 26278's fill games headless at 900 on 22f3c008: 26/28 (factory 7 at 5424, large_garbage 1 at 7253), as 359c28fb's 26 (1 hung)
   -- 59% met its aim (1031 of 1736); 250 wasted threes (1.58 a minute); 24.0 blocks and 139 garbage cells a minute. Cases
   whole26278_*_fill_900b.

   22f3c008: fill 24 on base 1907 (run 26442, panel_ref 0fddef19; 0 divergences; as judged 0) -- combo_storm 2 at 15787, combo_storm 8
   at 13183, factory 3 at 6853, large_garbage 1 at 6372, every one board (no break found, panels 14-47). 57% met its aim (974 of
   1708); 23.3 blocks and 134 garbage cells a minute; 271 wasted threes (1.76 a minute). Fill since 541ddc71's 28 on 1857: 25, 24, 27,
   26, 24 on five builds and bases.

   22f3c008 (630a9e2c and the flatness floor's no sooner read on each board's own loss) against run 26395's cases: as 630a9e2c at
   every rate -- factory 1 from 10353 lost at 1100 only, large_garbage 4 from 7200 lived at 900 only; the flatness floor's decision at
   7041 is before either takeover. Fill on 1907 next (run 26442).

   630a9e2c: fill 26 on base 1897 (run 26395, panel_ref 0fddef19; 0 divergences; as judged 0) -- factory 1 at 10593 (reach: no break
   found in 32 decisions after 10146, panels 36 to 21), large_garbage 4 at 7284 (board: a break lost no sooner passed over for the
   hold); cases run26395_*. 57% met its aim (996 of 1750); 23.4 blocks and 135 garbage cells a minute; 273 wasted threes (1.71 a minute).
   Found: factory 1 loses every run from 10521 (10353 at 1100; lives from 10534 at 1465); large_garbage 4 from 7200 at 1300 and 1465
   (lives from 7225 at 900 and 1100). Large_garbage 4 live, 7041: the hold lost at 123 put over a lineup of a 5-chain lost at 256 (then
   290, 4 blocks) by the flatness floor on the walk-charged loss (k1641) -- `22f3c008` reads no sooner on each board's own loss.

   9c6e9257 (359c28fb and, under garbage with the window short, a break walking more than a break's walk a row held to the reserve):
   fill 27 on base 1887 (run 26357, panel_ref 0fddef19; 0 divergences; as judged 5 swaps up to 5 frames late in one game) -- factory 4
   at 784 (window: the opener's chain of 10 swaps, then from 552 a break of 6 put down for 18, 18 for 24, the window 48 to 9 with none
   pressed out; lives from 725 at every rate, a live-timing loss). 60% met its aim (1025 of 1715); 23.5 blocks and 136 garbage cells a
   minute; 255 wasted threes (1.59 a minute). Fill on 1897 next (630a9e2c: with the window short, a bigger break puts the line in
   progress down only where its walk leaves the next break its walk; run 26395).

   359c28fb: fill 24 on base 1877 (run 26309, panel_ref 0fddef19; 0 divergences; as judged 1 swap up to 9 frames late in one game) --
   factory 1 at 13021 (board), factory 7 at 15022 (window: a break of 6 in 13 swaps begun at 14460 with 31 actions, the window at 5
   or fewer through its last 19 decisions), factory 8 at 20817 (window), large_garbage 5 at 16193 (board); the survival line judged
   first in 48-71 decisions of each loss's last 1200 frames and played in 0-3. 56% met its aim (976 of 1744); 23.3 blocks and 135
   garbage cells a minute; 260 wasted threes (1.62 a minute). Fill on 1887 next (9c6e9257, run 26357).

   359c28fb (13e4cadb and, on a dying board, the survival line judged before the lines proposed): run 26278's fill games headless at
   900, 26/28 (1 hung; large_garbage 8 at 8525) against 13e4cadb's 23 -- combo_storm 3, combo_storm 7 and large_garbage 1 kept; 59% met
   its aim (1011 of 1713); 270 wasted threes (1.70 a minute); 23.7 blocks and 137 garbage cells a minute; the line judged first in
   22307 decisions (svFirst=). Fill on 1877 next (run 26309).

   Run 26278's fill games headless at 900: 13e4cadb 23/28 (2 hung), acfa8524 23/28 (1 hung) -- combo_storm 3 at 3335, combo_storm 7
   at 2054 and large_garbage 1 at 9865 lost alike on both (board: no break found, the search cut by the clock; acfa8524 large_garbage
   3 at 18908 besides); 59% met its aim on both; 1.74 and 1.67 wasted threes a minute; 135 garbage cells a minute on both. The
   overspend's pass is no part of these: the base is hard for the branch either way. Cases whole26278_*_fill_900.

   13e4cadb: fill 25 on base 1867 (run 26278, panel_ref 0fddef19; 0 divergences; as judged 22 swaps up to 22 frames late in one game)
   -- combo_storm 8 at 3094 (window: at 5 or fewer through its last 33 decisions), factory 1 at 7490 (board, window min 2), factory 4
   at 19570 (order: a break lost no sooner passed over for the hold); the overspend's new pass taken in none of their last 700 frames
   (187 decisions in the run). 56% met its aim (944 of 1672); 22.7 blocks and 131 garbage cells a minute; 272 wasted threes (1.73 a
   minute). Cases run26278_*; the run's games headless on 13e4cadb and acfa8524 next. Found: factory 1 and factory 4 live from 60
   frames before their losses at every rate (live-timing); combo_storm 8 loses every run from 2909 (2837 at 900), lives from 2891 --
   a survival line of 9 swaps breaking 8 begun at 2733 with the window at 19 took it to 5 or 6 through 2909; from 2891 the takeover
   pressed a break of 16 in 3 swaps at 2905 and lived; from 2909 it pressed no key, every line's walk past what the window held.

   13e4cadb (acfa8524 and, with no break offered under garbage, the overspend keeping no reserve from a line that buys a break's time):
   finish them 28 on base 1071 (run 26229, panel_ref 0fddef19; 0 divergences; as judged 5 swaps up to 5 frames late in one game) --
   the pass taken in 705 decisions (overBought=). 54% met its aims (1538 of 2824); 21.4 blocks and 107 garbage cells a minute; 328
   wasted threes (1.97 a minute). Fill on 1867 next (run 26278), then switching on 1113, the same build.

   13e4cadb against factory 4 (26097) from 5043 and factory 5 (26043) from 17675 and 17649: as their losing builds at every rate; the
   overspend's new pass never fired there (overBought 0: the hold lost within a break's time, the reserve not asked). The finish them
   factory boards slide for 600 frames and more before the loss; finish them on 1071 next (run 26229). Factory 8 (26165): from 10073
   both builds lived at 900 and lost at the rest; from 10002 acfa8524 lived at 900, 1100 and 1465, 13e4cadb at 1100 and 1465.

   acfa8524: finish them 27 on base 1061 (run 26165, panel_ref 0fddef19; 0 divergences; as judged 23 swaps up to 38 frames late in
   one game) -- factory 8 at 10181 (reach: no break found in 44 decisions after 9488, the search cut by the clock in 30, panels 53 to
   34, drops played 0; the next block's reserve (overspends) took out 11 to 25 lines a decision, the hold all that was left; case
   run26165_factory_8_finish). 56% met its aims (1555 of 2773); 21.3 blocks and 106 garbage cells a minute; 342 wasted threes (2.09 a
   minute). The third finish them loss of this kind in a row (26043 factory 5, 26097 factory 4). `13e4cadb`: with no break offered
   under garbage, a line buying a break's time past the hold passes the overspend.

   acfa8524 (4db58e04 and a perched block let down read as a dig for the break) against the U cases, as their losing builds at every
   rate: factory 4 (26097) from 5043 lost at 900/1100/1465, lived at 1300; factory 5 (26043) from 17675 lost at every rate, from 17649
   lost at 900 and lived at the rest. Finish them on 1061 next (run 26165).

   MAIN AND THE BRANCH ON THE SAME GAMES (run 25811's fill games, headless at 900): main's 095f1a77 25/28 (factory 3 at 19715 and
   factory 6 at 14820 by reach, the search cut by the clock; large_garbage 7 at 11948), 59% met its aim (1037 of 1758), 285 wasted threes
   (1.77 a minute), 23.8 blocks and 138 garbage cells a minute; 4db58e04 28/28, 59% (1067 of 1812), 261 wasted threes (1.57 a minute),
   23.6 blocks and 137 garbage cells a minute. 0 divergences in each.

   4db58e04: finish them 27 on base 1051 (run 26097, panel_ref 0fddef19; 0 divergences; as judged 5 swaps up to 5 frames late in one
   game) -- factory 4 at 5128 (reach: no break found in 43 decisions after 4528, the search cut by the clock in 29, panels 55 to 37;
   case run26097_factory_4_finish). 55% met its aims (1513 of 2746); 21.5 blocks and 108 garbage cells a minute; 307 wasted threes
   (1.90 a minute). The case: 4db58e04 loses every run from 5043 (5062 at 1300), lives from 5029 -- from 5029 the takeover held, then
   played survival lines at 5063 (judged 164 to the hold's 66), 5099 and 5117 (a break of 18); live pressed a toward at 5029 (1,5;1,4;1,5)
   that walked the cursor to row 1, and from then the survival line offered was past the reach (reach=1) and the level lines that
   would walk the cursor toward it were cut by the floor: held to the loss, no key pressed after 5057. The board from 4817 a U: the
   edge columns to row 11, the middle hollow from row 5, the slab perched on them; the let-down lines offered (level) cut by the
   floor and overspends where the window was under 25.

   4db58e04 against the three finish them cases, from the takeovers their losing builds die from: factory 4 lost from 12738 and 12687
   at every rate, as 541ddc71 (12899); factory 5 lost from 17675 at every rate, as 772879fb; combo_storm 3 from 4429 lost at every rate,
   from 4185 lived at 1100 and 1465 and lost at 1300 (c22f1a47 lost at 1300 and 1465). It fixes none of them; it goes on as the clock's
   judge read the same as the three rules before it. Finish them on 1051 next (run 26097).

   THE FINISH THEM CASES NEVER PLAYED: a case's settings went to `env` split on spaces, so `GC_GAMBIT_THEN=finish them` became two
   words, env refused `them`, and no takeover of a finish them case played -- the find, counting LOST lines only, read each as survived,
   and the builds runs printed it as an unreadable line. Every finish them verdict from a replay is void: run25553 combo_storm 3,
   run25686 factory 2, run25871 factory 4 and run26043 factory 5 were called live-timing losses on it. `breakpoint.sh` now passes each
   setting as one word and stops a find whose takeover gives no result; the four found again, at 900/1100/1300/1465: run25553
   combo_storm 3 (c22f1a47) loses every run from 4185/4429/4429/4185; run25871 factory 4 (541ddc71) from 12738/12738/12687/12687;
   run26043 factory 5 (772879fb) from 17649/17675/-/17675 (1300 lives from 17679); run25686 factory 2 (ba4496f9) lives from 13664 at
   all four -- the one live-timing loss of the four. Factory 4 live: at 12715 the break of 6 in progress (2 of 7 swaps pressed,
   judged lost at 159) put down for a new break of 6 lost at 155 by the walk's charge (k1953), and that one at 12738 for another: the
   break in progress not put down for a sooner loss passed the pair over where either line read dead. `4db58e04` reads the judge's
   own death there.

   772879fb (05216418 and the attack first never puts down the line in progress owing its three): finish them 27 on base 1041 (run
   26043, panel_ref 0fddef19; 0 divergences; as judged 1 swap 1 frame late in one game) -- factory 5 at 17738 (reach: no break found in
   66 decisions after 16552, the search cut by the clock in 51, panels 44 to 23; case run26043_factory_5_finish). 55% met its aims (1567
   of 2836); 21.5 blocks and 107 garbage cells a minute; 330 wasted threes (1.99 a minute). Lines owing a three ended before their
   payoff: by the attack first 13 (16 in 25871), by the board's own loss 38 (30) -- the waste moved, not cut.

   05216418: switching 28 on base 1103 (run 25976, panel_ref 0fddef19; 0 divergences; as judged 1 swap 1 frame late in one game; the
   checks' old cases r5207, r5484, r5541 not rebuilt, as in 25911) -- fill 51%, finish them 53% met their aims; 330 wasted threes (1.98
   a minute); 22.4 blocks and 121 garbage cells a minute. Finish them on 1041 next (772879fb, run 26043).

   05216418 (the ahead cut keeps the opener's line in progress): run 25911's switching games headless at 900, 28/28 -- fill 53%,
   finish them 52% met their aims; 287 wasted threes (1.72 a minute); 23.3 blocks and 126 garbage cells a minute; 0 divergences.
   Switching on 1103 next (run 25976).

   541ddc71: switching 26 on base 1093 (run 25911, panel_ref 0fddef19; 0 divergences; as judged 1 swap 1 frame late in one game) --
   combo_storm 5 at 775: the opener spent the window, 74 actions from 192 to 578 breaking 16-20 cells each time (allow 37, 30, 25, 20,
   16, 14, 9, 2 by 578, 0 by 770), the presses aging out only from 792; large_garbage 7 at 14790 (16 panels, topped in its last 82
   decisions, no break found). Fill 54%, finish them 53% met their aims; 324 wasted threes (2.04 a minute).
   Combo_storm 5 as a case (`run25911_combo_storm_5_switch`): 541ddc71 survives from 150 and 225 at 900-1465 and loses every run
   from 476 (survives from 450): the live 450 put the break in progress (8,1, b8, walk 6) down for a 6-swap extend of it (b16, walk 23
   of the 25 left: carriedKept let it go as the bigger break, k1471 put it first, judged lost 324 against 173) and the window ran 20, 16, 14, 9, 2 to the loss; the takeover from 450
   pressed the 8,1 and lived with 7 actions at 671. Upstream, at 232 the ahead cut (39) took out the opener's own 5-chain in progress
   (fires at 602, its board lost at 656 alone; the level played, 388) -- `05216418` keeps it (carried at 232, 250, 268 from 225).
   Large_garbage 7 as a case (`run25911_large_garbage_7_switch`): 541ddc71 loses every run from 14314, survives from 14311 at all four
   rates. From 14311 the takeover played a cut at 14383 over the hold by 1 frame (213 against 212), a set-up at 14409 and a break of 6 at
   14435 judged to 374; live held from 14314 to 14467 on 20-29 panels under 9 slabs of 12 on their way, then broke 6 at 14489 with 14.

   541ddc71: finish them 27 on base 1031 (run 25871, panel_ref 0fddef19; 0 divergences; as judged 2 swaps 2 frames late in one game) --
   factory 4 at 12912: lives from 12853 at 900 on work (a live-timing loss); live, the window ran 14, 8, 6, 3 actions from 12738 as a
   break of 6 was pressed out, then 1 from 12814 to the loss, every line cut by it (the one of the last ten live losses so ended:
   allow 3 or under on 43 of its last 52 decisions, 0 in the others'). 56% met its aims (1578 of 2802); 21.5 blocks a minute; 317
   wasted threes (1.93 a minute). Switching on 1093 next (run 25911).

   541ddc71 (ba4496f9, the line in progress paid too late kept where it is the board's save, and a break the clock stopped the judge on
   taking the horizon's credit from a line that breaks nothing): fill 28 on base 1857 (run 25811, panel_ref 0fddef19; 0 divergences;
   as judged 0) -- 57% met its aim (1018 of 1787); 22.9 blocks and 132 garbage cells a minute; 310 wasted threes (1.86 a minute).
   Finish them on 1031 next (run 25871).

   Switching (run 25632's games) headless at 900 on 87b8ff1b: 25/28 -- factory 1 at 1434, large_garbage 5 at 6884, large_garbage 6 at
   17601; fill 55%, finish them 54% of attacks met their aims; 285 wasted threes (1.83 a minute). Factory 1: from 1018 to 1300 eight
   breaks and carries spent the window; a block telegraphed at 1313 landed on the board at 1431 with 4 actions left (allow=4 from 1313),
   every line cut by the window, the hold alone offered for 90 frames. Fill on 1857 next (541ddc71, run 25811).

   The headless 28 at 900 on 87b8ff1b: fill (run 25751's games) 24/28 -- factory 1 at 20114, factory 5 at 18330, factory 6 at 20619,
   large_garbage 5 at 6733 (ba4496f9 26/28 on the same games); 59% met its aim; 228 wasted threes (1.42 a minute). Finish them (run
   25686's games) 28/28 (its logs lost to the space in "finish them": gambit-breakpoint's case id, fixed). Factory 1's breakpoint
   (19931/19934): at 20016 a level lost at 97 put over a toward lost at 145 -- the level's board standing exactly a break's time, the
   walk's charge decides (walkTurns); the takeover that lived played the toward at 20021 beside a level at 93, then a break of 30.
   541ddc71: a break the clock stopped the judge on takes the horizon's credit from a line that breaks nothing (creditPair).

   Run 25751's games headless at 900 on ba4496f9: 26/28 -- factory 6 at 20619 (lives from 20444, loses from 20457: the decision after a
   rescued one found no line in progress, c16, and held; the lineup's last swap of a break of 24 was never pressed), large_garbage 5
   at 6619 (lives from 6499, loses from 6502: at 6566 a toward lost at 164 was taken out as the line in progress paid too late --
   every other line lost at 53, forgone=carry:164:53). 87b8ff1b: the line in progress paid too late kept where it is the board's save
   (the save test every other line gets): large_garbage 5 from 6502 lost at 6730 (6619); factory 6 as before. The headless 28 of run
   25751 on 87b8ff1b next.

   Fill's factory 8 of run 25751 lives from 8032 at 900 on work: a live-timing loss, as every loss of ba4496f9's three runs is (finish
   factory 2, switching factory 3, and finish combo_storm 3 of c22f1a47). Here the replay's decision at 8030 found a survival line lost
   at 306 (its searches 287 ms and 183 ms); the live one at 8020 found a level lost at 47 (270 ms in all), and from 8034 the board was
   lost within a break's time and the searches found nothing in their reach (8034, 8045: 49 and 13 ms). The headless 28 of run 25751 at
   900 on ba4496f9 next.

   ba4496f9: fill 27 on base 1847 (run 25751, panel_ref 0fddef19; 0 divergences; as judged 1 swap a frame late) -- factory 8 at 8091
   (case run25751_factory_8_fill); 57% met its aim (997 of 1734); 23.2 blocks and 134 garbage cells a minute; 285 wasted threes (1.75
   a minute). ba4496f9 in every mode: 27 of 28 (fill 1847, finish them 1021, switching 1083).

   ba4496f9: finish them 27 on base 1021 (run 25686, panel_ref 0fddef19; 0 divergences; as judged 1 swap a frame late) -- factory 2 at
   13723: lives from 13664 at 900 on work; live, the line in progress kept at 13647 (lost at 77 beside a set-up at 113, k1401 under a
   break's time) was pressed out to 13695 with no question between -- its second swap a walk of 6 actions -- and the question for 13695,
   given 767 ms, found every line lost at 29. 56% met its aims (1580 of 2807; main's 56%); 21.4 blocks a minute; 305 wasted threes (1.86
   a minute). Switching's factory 3 of run 25632 lives from 1863 at 600, 750, 900, 1100 and 1300: a live-timing loss. Fill on 1847 next
   (run 25751).

   ba4496f9 (c22f1a47, the walk's charge never below now, and half a decision's time kept for judging after one that judged nothing):
   switching 27 on base 1083 (run 25632, panel_ref 0fddef19; 0 divergences; as judged 0) -- factory 3 at 1922 (case
   run25632_factory_3_switch); fill 51%, finish them 54% of attacks met their aims; 22.5 blocks a minute; 309 wasted threes (1.92 a
   minute). Tried and taken out (3ed58f9e): the hold not put down for a few frames only where its board stands a break's time --
   combo_storm 1 of 25610 lost sooner from 5470 (6035). Finish them on 1021 next (run 25686).

   Run 25610's switching losses, each with a breakpoint at 900 on work: combo_storm 1 (survives from 5461, loses from 5470), factory 3
   (11043/11067), factory 5 (5920/5924), large_garbage 3 (13436/13441), large_garbage 8 (16128/16142). Two families: decisions the clock
   starved (rescued, every line unjudged) where the hold -- judged by no one, read lost now -- went before a line in progress the walk's
   charge read below now (large_garbage 8 16151: a break of 6 lost at 30, charged 15 actions to -90; combo_storm 1 5489; factory 5
   5951-5959, the searches' 212 ms of 377 spent); and the search's reach at a frame (factory 3: an extend found asked at 11067, not at
   11072; large_garbage 3: a break of 10 swaps found at 13555, none at 13551). e13cc8dd: the walk's charge never below now; ba4496f9:
   after a decision that judged nothing in time, the next keeps half its time for judging. From the breakpoints, ba4496f9 against
   c22f1a47: factory 5 and large_garbage 8 survive; combo_storm 1 lost at 6060 (5979); factory 3 and large_garbage 3 as before.
   The headless 28 of run 25610 at 900: main 25/28 and 2 stopped still playing, c22f1a47 25/27 and 1 stopped. Switching on 1083 next
   (ba4496f9, run 25632).

   c22f1a47: switching 23 on base 1073 (run 25610, panel_ref 0fddef19; 0 divergences; as judged 0) -- combo_storm 1 at 6000, factory 5
   at 6163, factory 3 at 11207, large_garbage 3 at 13915, large_garbage 8 at 16349; four turned on the line in progress kept over an
   entry lost no sooner or under a break's time later (k1396 twice, k1580 twice). Fill 53%, finish them 55% of attacks met their aims;
   315 wasted threes (2.08 a minute). Its games headless at 900: main's build (095f1a77) lost 1 of 26 read (large_garbage 8 at 9701);
   c22f1a47 next. Finish them's combo_storm 3 (run 25553) lives from 4609 at 600, 750, 900, 1100 and 1300: a live-timing loss.

   c22f1a47 (8cabf348's play, lines judged late counted): finish them 27 on base 1011 (run 25553, panel_ref 0fddef19; 0 divergences;
   as judged 0) -- combo_storm 3 at 4668: an 8-swap break of 4 cells carried from 4432, then from 4550 the hold put over lines lost
   15-27 frames later by the walk's charge (k1947, the window at 9-14 actions: walkTurns leaves the charge to decide where the later
   line spends the reserve), no break after; case run25553_combo_storm_3_finish. 57% met its aims (1555 of 2744; main's 56%); 21.1
   blocks a minute; 325 wasted threes (2.01 a minute). Switching on 1073 next (run 25610).

   8cabf348 (7e56a012 and a break the clock stopped the judge on goes before the three owed): fill 28 on base 1837 (run 25512,
   panel_ref 0fddef19; 0 divergences) -- 58% met its aim (1044 of 1802); 22.9 blocks and 132 garbage cells a minute; 317 wasted threes
   (1.90 a minute; main's f20c97c0 play 1.70 on 1747, run 25205). large_garbage 8 of 8. The report's as judged: 4 swaps keyed up to 4
   frames late in one game -- the frame loop's commitment waiting for its pair (GAMBITCP). Finish them on 1011 next (c22f1a47: the
   same play, lines judged late counted).

   7e56a012 (70456308 and a hold no swap of the pair swapped last): fill 26 on base 1827 (run 25442, panel_ref 0fddef19; 0
   divergences) -- large_garbage 6 at 9006 (8754: the line in progress owing its three, breaking nothing, lost at 192, kept over a
   break of 6 judged alive to 199 -- the clock had stopped its judge, and a line so judged is ranked dead: the break first skipped it;
   8cabf348), large_garbage 8 at 14383 (600 frames with no break in reach after a break of 6); 56% met its aim (1007 of 1791); 23.2
   blocks and 134 garbage cells a minute; 265 wasted threes (1.65 a minute). combo_storm, factory and endless 20 of 20 in this run and
   25384; large_garbage 12 of 16. Not merged: under 28.

   70456308 (c5baf1e8 and the line the frame loop presses on for its three found again by the next decision): fill 26 on base 1817
   (run 25384, panel_ref 0fddef19; 0 divergences) -- large_garbage 3 at 6211 (a 7-swap break of one row, then no break), large_garbage 1
   at 16088 (a line in progress breaking nothing kept over a break of 6 lost 25 frames later, k1575 THE THREE OWED); 57% met its aim
   (999 of 1761); 23.6 blocks and 136 garbage cells a minute; 296 wasted threes (1.84 a minute). Not merged: under 28. The report's
   as judged: 2 swaps keyed a frame late (runs 25368, 25275, 25227 failed it too: 4, 8 and 1 swaps).

   Run 25351's games headless on work at 900 (the live pace), losses each worked off its own game's log:
   cae65806 (a break in progress whose rest breaks nothing in the frames it was judged in, judged again pressed as soon as it can be):
   23/28 and factory 3 stopped still playing; 59% met its aim (949 of 1600), 237 wasted threes, 23.2 blocks a minute. It fired once in
   these games (combo_storm 4, 921) -- factory 7's line was let go for the clock, not its frames.
   c5baf1e8 (and a pair swapped twice running never taken as made; the break that pays keeps panels only where the cheaper break's
   board stands two breaks' time; the line in progress judged whatever the clock says once its judging stops short): factory 7,
   combo_storm 3, combo_storm 4 and large_garbage 3 now survive; lost combo_storm 1 at 14559, combo_storm 2 at 1532, factory 3 at
   14312, large_garbage 2 at 16910 (27 of 28 read; factory 8 still playing). dbcaafb0 on the same games: 24/28.
   The losses: factory 7 -- the 18-cell break's last swap judged with none pressed after the searches took the decision's time;
   combo_storm 3 -- 4,1;5,1;5,1, the second 5,1 taken as made; combo_storm 2 -- four holds judged on a board without the lineup the
   frame loop pressed on for its three (70456308: the next decision finds it again); combo_storm 1 -- 42 extend lines a decision
   refused as swaps back for 250 frames: every hold counted as another swap of the pair swapped last (5a1a4f71).

   Run 25368's games played headless on work at 1465 (the same 28 every time): dbcaafb0 27/28 (factory 6 at 2960), 59% met its aim,
   251 wasted threes, 23.8 blocks a minute; 2ba548b6 26/28 and one stopped still playing (factory 8 at 11381), 59%, 258 wasted. None
   of the live run's four losses happens on work with either build. With run 25351's games: dbcaafb0 55 of 56, 2ba548b6 53 of 56.

   dbcaafb0 (2ba548b6 and a line in progress put down for a line whose next moves stand a break's time later -- carriedKept weighs
   extCounts): headless 28 of run 25351 on work at 1465, 28/28 (2ba548b6 27/28: large_garbage 5 at 20463, its breakpoint 19825..19857);
   57% met its aim (1023 of 1784; 2ba548b6 58%, 1033 of 1771); 259 wasted threes (2ba548b6 251). Live, fill 24 on base 1807 (run
   25368, panel_ref 0fddef19; 0 divergences) -- combo_storm 4 at 13890, factory 2 at 20982, factory 7 at 18670, large_garbage 2 at
   6043; 57% met its aim (983 of 1716); 22.7 blocks and 131 garbage cells a minute; 330 wasted threes. Not merged.

   2ba548b6 (main's play; THE LAST CHANCE never for a clear that breaks nothing below the floor; a line in progress that spends the
   reserve not kept beside a line that keeps it): fill 27 on base 1797 (run 25351, panel_ref 0fddef19: every game's replay saved;
   0 divergences) -- large_garbage 5 at 8929. 58% met its aim (1020 of 1750); 23.3 blocks and 135 garbage cells a minute; 314 wasted
   threes (1.93 a minute). Not merged: under 28.

   b543b43b: fill 24 of 26 on base 1777 (run 25275; 0 divergences; combo_storm 1 and 6 never played, the runner's fetch timed out)
   -- factory 8 at 13348, large_garbage 7 at 1597. 59% met its aim (910 of 1550); 255 wasted threes. Not merged.

   271f6ea5 (main's play; the waiting-time step past a spent deadline and through waits, idle_after_think and idle_in_waits on):
   fill 27 on base 1767 (run 25252; 0 divergences) -- factory 7 at 6078. 57% met its aim (1003 of 1749); 23.3 blocks and 135
   garbage cells a minute; 303 wasted threes (1.87 a minute): 8 saves. Not merged: under 28, aim under 60%.

   5d1b0e06 (a three is a set-up only where its own line's payoff uses what it dropped -- pa.c wakeOf, judge.c payUsesOf, front.c
   planFollows; the survival search on the old test, judge.c threesFollowed): fill 25 of 27 on base 1757 (run 25227; 0 divergences;
   one game not reported) -- combo_storm 1 at 13854, factory 6 at 14265. 57% met its aim (1003 of 1749); 23.6 blocks and 137 garbage
   cells a minute; 99 wasted threes (0.63 a minute, main's play 1.70): 6 saves, 93 unused. Not merged: survival under main's.

   684216e5 (main's play, the set-up count: each unused three logged, front.c threeThrough): fill 26 on base 1747 (run 25205;
   0 divergences) -- factory 3 at 2301, factory 7 at 9671. 58% met its aim (970 of 1666); 23.1 blocks and 134 garbage cells a minute;
   269 wasted threes (1.70 a minute): 5 saves, 264 a payoff of their own line came after that cleared no panel they dropped, 0 followed
   by nothing; 93 set-ups. Of the 94 unused logged in the 13 games whose logs came back: 90 before a break, 4 before a chain; 40
   dropped no panel at all. The waste is the dig lines' threes: a break pays them by the old count and uses nothing they dropped.

   1480ffc9 (2c04e313's three rule; the survival search returning a line whose threes its own payoff follows, judge.c
   threesFollowed; THE SWAP ADDED, decide.c; svcut= logged): fill 19 of 27 on base 1737 (run 25168; 0 divergences; one game not
   reported) -- combo_storm 1 and 5, factory 1, 3, 5, 7 and 8, large_garbage 3 (board and reach); the search cut by the clock in up to
   30 decisions before each loss against 0 to 5 in run 25145: THE SWAP ADDED's judgings, on the frame's own deadline, starve the
   searches. 52% met its aim (786 of 1505); 99 wasted threes (0.74 a minute): 10 saves, 89 a payoff came after that did not use.
   Factory 1's replay: the survival line reaches the decision (svw=1:3:2) and is cut by drainsWin (svcut=36), judged breaking nothing
   where main judged 30. Not merged.

   2c04e313 (a three is a set-up only where its own line's payoff clears a panel it dropped -- pa.c wakeOf, judge.c payUsesOf, front.c
   planFollows and threeCells): fill 25 on base 1727 (run 25145; 0 divergences, 1 swap keyed a frame late) -- combo_storm 1 at 6791
   (board), combo_storm 2 at 18779 (order: a break lost no sooner passed over 3 times, held), factory 1 at 20710 (board); 52% met its
   aim (969 of 1856); input spent for nothing 11.5%; 109 wasted threes (0.68 a minute): 8 saves, 100 followed by a payoff that cleared
   nothing they dropped, 1 by nothing; 92 set-ups; 452 let through at the press as paid by their line. Not merged: survival and aim both
   under f20c97c0's. Next: the three losses replayed on 2c04e313 and main.

   f20c97c0: fill 28 on base 1717 (run 25125; 0 divergences) -- 58% met its aim (1038 of 1800); 3 wasted threes by the old count, all
   saves. f20c97c0 is 28/28 in every mode, each on a base it had not played: fill 1717 (58%), finish them 1001 (56%), switching 1063
   (52%, 53%). Merged to main with 7629c5c6 (the count of set-up threes: the decisions the same, the golden unchanged), so the runs from
   here count every three that sets nothing up as wasted.

   f20c97c0: fill 26 on base 1707 (run 25099; 0 divergences, 0 keyed late) -- factory 2 at 20030, large_garbage 1 at 10005 (reach, both:
   no break, the search cut by the clock); 58% met its aim (1025 of 1782); input spent for nothing 11.4%; 10 wasted threes, all saves;
   374 more threes counted followed through. f20c97c0: fill 27, 26, 26; finish them 28; switching 28. Next: fill 1717 on f20c97c0.

   f20c97c0: switching 28 on base 1063 (run 25069; 0 divergences, 14 swaps keyed late in 4 games) -- fill 52% (464 of 888), finish them
   53% (761 of 1443), 52.7% of all its attacks; 5 wasted threes, all saves. f20c97c0: finish them 28 (1001), switching 28 (1063); fill
   27, 26. Next: fill 1707 on f20c97c0.

   f20c97c0: fill 26 on base 1697 (run 25036; 0 divergences, 22 swaps keyed late in 1 game) -- combo_storm 1 at 6881, factory 2 at 19397
   (board, both); 59% met its aim (1009 of 1715); input spent for nothing 12.1%; 2 wasted threes, both saves. f20c97c0: fill 27, 26;
   finish them 28; switching 27. Next: switching 1063 on f20c97c0.

   f20c97c0: switching 27 on base 1053 (run 25008; 0 divergences, 0 keyed late) -- factory 2 at 814 (window, the first minute); fill
   53% (452 of 858), finish them 53% (714 of 1354), 53.0% of all its attacks; 2 wasted threes, both saves. f20c97c0: fill 27, finish
   them 28, switching 27. Next: fill 1697 on f20c97c0.

   f20c97c0: finish them 28 on base 1001 (run 24979; 0 divergences, 0 keyed late) -- 56% met its aim (1622 of 2880); input spent for
   nothing 12.3%; 5 wasted threes, all saves. f20c97c0: fill 27 (1687), finish them 28 (1001). Next: switching 1053, then fill 1697.

   f20c97c0: fill 27 on base 1687 (run 24954; 0 divergences, 0 keyed late) -- large_garbage 8 at 16187 (board); 57% met its aim (1016 of
   1775); input spent for nothing 12.0%; 7 wasted threes, all saves (no plain wasted three). Next: finish them 1001 on f20c97c0.

   f20c97c0 (main's dd40185e and a line in progress whose own payoff comes before its board is lost counted paid -- rank.c paysInTime:
   it called any line whose board was lost while it was played out unpaid, so the no-wasted-three filter took out the line in progress
   with no save exemption; paysLate, for the same swaps offered fresh, already excluded only payoffs at or after the loss). Over 10 runs
   650 lines in progress were taken out so, 211 left the hold, 186 of those holds lost a break's time sooner; 3 of 19 losses ended on it
   (24492 large_garbage 3, 23640 large_garbage 8, 24849 factory 7). test paid holds the 23640 pair. Fill 1687 on it.

   dd40185e: switching 28 on base 1043 (run 24913; 0 divergences, 0 keyed late) -- fill 50% (473 of 955), finish them 53% (735 of 1384),
   51.6% of all its attacks (main's a1f2c138 on 943: 50.8%); 7 wasted threes, all saves. dd40185e is 28/28 in every mode, each on a base
   it had not played: fill 1677 (58%), finish them 991 (56%), switching 1043 (50%, 53%). Merged to main.

   dd40185e: switching 27 on base 1033 (run 24881; 0 divergences, 2 swaps keyed late) -- combo_storm 2 at 2008 (board); fill 50% (438
   of 872), finish them 52% (709 of 1363); 7 wasted threes, all saves. dd40185e's switching: 27, 26, 27, 26, 22, 27. Next: switching
   1043 on dd40185e.

   dd40185e: switching 22 on base 1023 (run 24849; 0 divergences, 16 swaps keyed late in 2 games) -- combo_storm 1 at 12189, 3 at 11199,
   6 at 12502, 7 at 9809, factory 7 at 5389, large_garbage 5 at 10664 (board, all); fill 52% (421 of 811), finish them 54% (656 of
   1226); 3 wasted threes, all saves; runners as every run. dd40185e's switching: 27, 26, 27, 26, 22 (the builds before it: 28, 27, 28).
   Next: switching 1033 on dd40185e.

   dd40185e: switching 26 on base 1013 (run 24826; 0 divergences, 17 swaps keyed late in 2 games) -- combo_storm 1 at 13376, 7 at 13364
   (board, both); fill 54% (447 of 833), finish them 52% (717 of 1381); 5 wasted threes, all saves. dd40185e: fill 28, finish them 28;
   switching 27, 26, 27, 26. Next: switching 1023 on dd40185e.

   dd40185e: finish them 28 on base 991 (run 24800; 0 divergences, 0 keyed late) -- 56% met its aim (1579 of 2827); input spent for
   nothing 12.3%; 3 wasted threes, all saves. dd40185e: fill 28 (1677), finish them 28 (991); switching 27, 26, 27. Next: switching
   1013 on dd40185e.

   dd40185e: switching 27 on base 1003 (run 24771; 0 divergences, 3 swaps keyed late) -- large_garbage 5 at 5124 (board); fill 53% (484
   of 907), finish them 52% (717 of 1384); 4 wasted threes, all saves. dd40185e: fill 27, 27, 28; finish them 27, 27, 27; switching 27,
   26, 27. Next: finish them 991 on dd40185e.

   dd40185e: finish them 27 on base 981 (run 24743; 0 divergences, 2 swaps keyed late) -- combo_storm 1 at 792 (window, the first
   minute); 57% met its aim (1550 of 2738); input spent for nothing 11.7%; 8 wasted threes, all saves. dd40185e: fill 27, 27, 28;
   finish them 27, 27, 27; switching 27, 26. Next: switching 1003 on dd40185e.

   dd40185e: fill 28 on base 1677 (run 24717; 0 divergences, 0 keyed late) -- 58% met its aim (1040 of 1808); input spent for nothing
   11.1%; 10 wasted threes, all saves. dd40185e: fill 27, 27, 28; finish them 27, 27; switching 27, 26. Next: finish them 981, then
   switching 1003, on dd40185e.

   Read, not changed: the four "reach" losses (24633, 24492 fill factory 6; 24598 switching factory 3; 24028 finish them factory 6) are
   board losses -- of 138 boards after their last break, a break search of up to 512x a decision's work finds a break on 4, none
   pressable before the loss (8-17 swaps, 50-125 frames left); the live break search has the decision's whole search share on a worker.
   Each is a topped board on stop time: full-width garbage rows at the top, edge columns standing under them, a pit in the middle, 5-23
   more blocks on their way. The summary's "reach" says only that the clock cut the search.

   dd40185e: switching 26 on base 993 (run 24674; 0 divergences, 1 swap keyed late) -- factory 1 at 784, 7 at 20228 (window, both);
   fill 51% (467 of 915), finish them 52% (694 of 1329); 7 wasted threes, all saves. dd40185e: fill 27, 27; finish them 27, 27;
   switching 27, 26. Next: fill 1677 on dd40185e.

   dd40185e: finish them 27 on base 971 (run 24657; 0 divergences, 0 keyed late) -- large_garbage 5 at 21539 (board), 61 frames before
   the end; 57% met its aim (1629 of 2853); input spent for nothing 12.3%; 2 wasted threes, both saves. dd40185e: 27 in all five runs.
   Next: switching 993 on dd40185e.

   dd40185e: fill 27 on base 1667 (run 24633; 0 divergences, 15 swaps keyed late in 3 games) -- factory 6 at 17460 (reach: the search
   cut by the clock in 22 of its last 25 decisions); 58% met its aim (1013 of 1758); input spent for nothing 11.1%; 9 wasted threes, all
   saves. dd40185e: fill 27, 27; finish them 27; switching 27 -- one game lost in each. Next: finish them 971 on dd40185e.

   dd40185e: switching 27 on base 983 (run 24598; 0 divergences, 12 swaps keyed late in 1 game) -- factory 3 at 17965 (reach); fill 49%
   (451 of 926), finish them 53% (724 of 1371), 51.2% of all its attacks; 6 wasted threes, all saves. dd40185e: fill 27, finish them 27,
   switching 27. Next: fill 1667 on dd40185e.

   dd40185e: finish them 27 on base 961 (run 24565; 0 divergences, 0 keyed late) -- combo_storm 1 at 21386 (window), 38 frames before
   the end; 57% met its aim (1657 of 2902); input spent for nothing 12.0%; 4 wasted threes, all saves. dd40185e: fill 27, finish them 27.
   Next: switching 983 on dd40185e.

   dd40185e: fill 27 on base 1657 (run 24547; 0 divergences, 1 swap keyed 1 frame late) -- combo_storm 1 at 20634 (board); 58% met its
   aim (1045 of 1809); input spent for nothing 11.9%; 8 wasted threes, all saves. The case run24492_factory_1_fill from 2550 does not
   tell df4fa15a and dd40185e apart: both survive at every rate, 900 to 1700. Next: finish them 961 on dd40185e.

   df4fa15a: fill 27 on base 1647 (run 24536; 0 divergences, 12 swaps keyed late in 1 game) -- factory 3 at 14894 (window); 59% met its
   aim (1030 of 1758); input spent for nothing 12.0%; 2 wasted threes, both saves. df4fa15a's fill: 26, 27, 26, 27, 27, 23, 26, 27.
   Next: fill 1657 on dd40185e.

   dd40185e (df4fa15a and the line in progress pressed straight through handed on from its own frames -- decide.c ranked: the copy of
   carry_wait's candidate kept the wait's swap frames, so a straight-through line judged lost late was keyed from the wait's +14, after
   the settle the wait died in): 24492 factory 1 (2620: judged lost at 357, handed on at +14, lost at 2638) and 23640 factory 4 (12132,
   427, lost at 12151) are this; 2 of 18 losses read. Replayed on their boards, keyed from the judge's frames the swap goes down at +17
   and +18 and the boards stand to +356 and +426. The case run24492_factory_1_fill from 2550, df4fa15a against dd40185e, is playing.

   df4fa15a: fill 26 on base 1637 (run 24519; 0 divergences, 0 keyed late) -- combo_storm 5 at 8057, factory 6 at 1295 (window, both);
   57% met its aim (965 of 1705); input spent for nothing 10.9%; 5 wasted threes, all saves. df4fa15a's fill: 26, 27, 26, 27, 27, 23,
   26. Next: fill 1647.

   df4fa15a: fill 23 on base 1627 (run 24492; 0 divergences, 6 swaps keyed late) -- combo_storm 2 at 13652 (window), factory 1 at 2638,
   6 at 11087 (reach), large_garbage 1 at 6480, 3 at 12995; 56% met its aim (925 of 1642); input spent for nothing 10.8%; 7 wasted
   threes, all saves. Factory 1: the line carried at 2620 (4 swaps left, logged done=0) judged lost 357 frames on; at 2630 every line
   dead within 9, held to the loss -- the same shape as finish them's factory 4 of run 23640 (12132 lost=427, 12149 all dead). Being read.
   df4fa15a's fill: 26, 27, 26, 27, 27, 23. Next: fill 1637.

   df4fa15a: fill 27 on base 1617 (run 24468; 0 divergences, 20 swaps keyed late in 3 games) -- factory 1 at 5176 (board); 57% met its
   aim (989 of 1736); input spent for nothing 10.7%; 4 wasted threes, all saves. df4fa15a's fill: 26, 27, 26, 27, 27. Next: fill 1627.

   df4fa15a: fill 27 on base 1607 (run 24438; 0 divergences, 3 swaps keyed late) -- large_garbage 3 at 11872 (board); 57% met its aim
   (1032 of 1814); input spent for nothing 11.6%; 8 wasted threes, all saves. df4fa15a's fill: 26, 27, 26, 27. Next: fill 1617.

   df4fa15a: fill 26 on base 1597 (run 24406; 0 divergences) -- large_garbage lost at 12705; combo_storm 8, handed to its own run
   (24416), played 44 minutes with no end and was cancelled: counted not survived; 56% met its aim (940 of 1683); input spent for
   nothing 11.1%; 10 wasted threes, all saves. Next: fill 1607 on df4fa15a.

   df4fa15a: switching 28 on base 973 (run 24370; 0 divergences, 1 swap keyed 1 frame late) -- fill 53% (489 of 917), finish them 53%
   (763 of 1430), 53.3% of all its attacks; 7 wasted threes, all saves. df4fa15a: finish them 28 (951), switching 28 (973), fill 26, 27.
   Next: fill 1597 on df4fa15a.

   df4fa15a: finish them 28 on base 951 (run 24342; 0 divergences, 0 keyed late) -- 58% met its aim (1702 of 2928); input spent for
   nothing 11.7%; 3 wasted threes, all saves. df4fa15a: finish them 24, 28; fill 26, 27; switching 27. Next: switching 973, then fill
   1597, on df4fa15a.

   df4fa15a: fill 27 on base 1587 (run 24311; 0 divergences, 5 swaps keyed late) -- combo_storm 5 at 5165 (window); 58% met its aim
   (1009 of 1749); input spent for nothing 11.0%; 5 wasted threes, all saves. df4fa15a: fill 26, 27; finish them 24; switching 27.
   Next: finish them 951 on df4fa15a.

   df4fa15a: switching 27 on base 963 (run 24275; 0 divergences, 4 swaps keyed late) -- large_garbage 2 at 6361 (reach); fill 53% (451
   of 851), finish them 53% (753 of 1420), 53.0% of all its attacks; 6 wasted threes, all saves. Next: fill 1587 on df4fa15a.

   df4fa15a: finish them 24 on base 941 (run 24245; 0 divergences, 5 swaps keyed late) -- combo_storm 2 at 3853, large_garbage 3 at
   17079, 8 at 6226 (board), factory 4 at 4244 (window); 56% met its aim (1465 of 2610); input spent for nothing 11.9%; 3 wasted threes,
   all saves. The same fill and finish them code has played 24 to 28 a run: main's a1f2c138 fill 28, finish them 27, 27, 27, 28;
   b267fd2a (the same code there) fill 27, 24, finish them 26. Next: switching 963 on df4fa15a.

   27c34bb4 (build df4fa15a): fill 26 on base 1577 (run 24215; 0 divergences, 25 swaps keyed late in 2 games) -- factory 2 at 6051
   (window), large_garbage 1 at 3713 (board); 57% met its aim (1001 of 1744); input spent for nothing 11.9%; 9 wasted threes, all saves
   (main's code on 1547, 1557, 1567: 13, 9, 5). Next: finish them 941 on df4fa15a.

   27c34bb4 (b267fd2a and a four or more before the board's save -- rank.c fourOverSave): fill 1577 on it.

   b267fd2a: fill 24 on base 1567 (run 24197; 0 divergences, 0 keyed late) -- combo_storm 1 at 3654 (board), 5 at 2946 (window),
   factory 8 at 17827, large_garbage 6 at 9754 (board); 57% met its aim (913 of 1602); input spent for nothing 11.4%; 5 wasted threes,
   all saves. b267fd2a's fill and finish them are main's code: fill 27, 24, finish them 26.

   b267fd2a: finish them 26 on base 931 (run 24175; 0 divergences, 2 swaps keyed late) -- combo_storm 3 at 17364, large_garbage 2 at
   20558 (board, both); 57% met its aim (1615 of 2836); input spent for nothing 13.0%; 4 wasted threes, all saves. b267fd2a: switching
   28 (953), fill 27 (1557), finish them 26 (931). Next: fill 1567 on b267fd2a.

   b267fd2a: fill 27 on base 1557 (run 24147; 0 divergences, 3 swaps keyed late in 2 games) -- factory 7 at 19300 (window); 58% met its
   aim (1041 of 1793); input spent for nothing 11.1%; 9 wasted threes, all saves. Next: finish them 931 on b267fd2a.

   Read: the board's saves of seven runs (37: fill 18, finish them 9, switching 10; combo_storm 19, factory 11, large_garbage 5,
   endless 2). 11 were pressed as saves (no line living without the three); 26 were threes a line set up and owed, let through as paid
   by their own line, then counted when that line was put down 3-73 frames later -- for a line lost a break's time later, or under
   garbage the break first. In 34 of 37 another line's swap broke garbage within 360 frames of the three. Held for the next build:
   b551ae93 (a four or more goes before a three that pays nothing, where it lives as long -- rank.c fourOverSave; 5 of 7145 replayed
   boards move from a wasted three to a four).

   ea3bac4e (main's a1f2c138 without the switch-ahead judging; build b267fd2a): switching 28 on base 953 (run 24125; 0 divergences, 0
   keyed late) -- fill 53% (508 of 954), finish them 53% (712 of 1333), 53.3% of all its attacks (with the switch-ahead judging 50.8-52.6%
   over five runs); after a switch into fill 44% and later 57%, into finish them 46% and later 57%. 1 wasted three, a save. Next: fill
   1557 on b267fd2a.

   a1f2c138: finish them 28 on base 921 (run 24098; 0 divergences, 28 swaps keyed late in 4 games, at most 39 frames) -- 56% met its aim
   (1599 of 2836); input spent for nothing 11.5%; 4 wasted threes, all saves. a1f2c138 is 28/28 in every mode, each on a base it had
   not played: fill 1547 (58%), switching 943 (47%, 53%), finish them 921 (56%); input spent for nothing 11.5-12.7% (main's 09c4e294
   12.6-12.8%). Merged to main.

   a1f2c138: finish them 27 on base 911 (run 24062; 0 divergences, 2 swaps keyed late) -- combo_storm 4 at 9921 (board); 55% met its
   aim (1535 of 2772); input spent for nothing 11.9%; 4 wasted threes, all saves. a1f2c138's finish them: 27, 27, 27; its input spent
   for nothing 11.6-12.7% (main's 09c4e294 12.6-12.8%). Next: finish them 921 on a1f2c138.

   a1f2c138: finish them 27 on base 901 (run 24028; 0 divergences, 0 keyed late) -- factory 6 at 17120 (reach, the search cut by the
   clock in 21 of its last 31 decisions); 56% met its aim (1571 of 2797); input spent for nothing 12.7%; 1 wasted three, a save.
   a1f2c138's finish them: 27, 27. Next: finish them 911 on a1f2c138.

   a1f2c138: switching 28 on base 943 (run 23995; 0 divergences, 1 swap keyed 1 frame late) -- fill 47% (436 of 925), finish them 53%
   (763 of 1435), 50.8% of all its attacks (09c4e294's switching 52.0-52.6%); 8 wasted threes, all saves. a1f2c138: fill 28 (1547),
   switching 28 (943), finish them 27 (891). Next: finish them 901 on a1f2c138.

   Read, not changed (six runs, 144 garbage games, 22 lost): the board losses are boards with no break from any cell -- of the 22 losses'
   last reveals 19 have no line outliving the hold by 100 frames from any of 60 cursor cells, at four times the work too; a cursor too far
   for the reveal's break is as common in survived games as in lost (13.2% of 921 reveals, 15.5% of 129). The loss follows the panels
   under the lowest garbage (gambit_summary.js "the panels under the garbage, and the loss"); a topped board takes no raise.

   a1f2c138: fill 28 on base 1547 (run 23978; 0 divergences, 0 keyed late) -- 58% met its aim (1029 of 1764); input spent for nothing
   11.8%; 13 wasted threes, all saves. a1f2c138: fill 28 (1547), finish them 27 (891). Next: switching 943 on a1f2c138.

   a1f2c138: finish them 27 on base 891 (run 23949; 0 divergences, 5 swaps keyed late in 1 game) -- factory 6 at 12455 (reach); 57% met
   its aim (1595 of 2814); input spent for nothing 11.6% of actions (09c4e294 on 871: 12.8%; 2a198171 on 881: 12.6%); 9 wasted threes,
   all saves. Next: fill 1547 on a1f2c138.

   a1f2c138 (main's 09c4e294 and a combo in progress not put down for another combo of the list -- rank.c attackBegun; test combo):
   finish them 891 on it.

   2a198171: finish them 24 on base 881 (run 23921; 0 divergences, 0 keyed late) -- factory 2 at 4835, 3 at 17672, 4 at 771, 8 at 6786,
   every one the window; 57% met its aim (1466 of 2588); 5 wasted threes, all saves. 2a198171 (fill 24, finish them 24 against main's 28
   and 28) is taken out (47d8272d).

   2a198171 (main's 09c4e294 and the opener's survive line not pressed a break's walk ahead of the landing beside a hold ready for the
   block -- decide.c breaksAheadDear): fill 24 on base 1537 (run 23892; 0 divergences, 0 keyed late) -- factory 7 at 8150 (window), 8
   at 4216, large_garbage 6 at 9379, 7 at 3569 (board); one in the first minute; 58% met its aim (972 of 1671); 5 wasted threes, all
   saves. Next: finish them 881 on 2a198171.

   09c4e294: switching 28 on base 933 (run 23856; 0 divergences, 0 keyed late) -- fill 47% (461 of 974), finish them 55% (786 of 1424),
   52% of all its attacks (main's 258f0c48 on 823: 51.5%); 2 wasted threes, both saves. 09c4e294 is 28/28 in every mode, each on a base
   it had not played: fill 1527 (58%), finish them 871 (57%), switching 933 (47%, 55%). Merged to main.

   09c4e294: switching 26 on base 923 (run 23828; 0 divergences, 1 swap keyed 1 frame late) -- factory 1 at 3635 (order), large_garbage 2
   at 2976 (board), both in the first minute; fill 49% (454 of 928), finish them 55% (708 of 1294); 6 wasted threes, all saves.
   09c4e294's switching: 27, 26, 26. Next: switching 933 on 09c4e294.

   09c4e294: switching 26 on base 913 (run 23789; 0 divergences, 0 keyed late) -- large_garbage 5 at 4481, 7 at 9366 (board); fill 52%
   (464 of 887), finish them 55% (737 of 1350); 4 wasted threes, all saves. 09c4e294's switching: 27, 26. Held for the next build:
   87ad9ee3 (the opener's survive line not pressed a break's walk ahead of the landing beside a hold ready for the block -- decide.c
   breaksAheadDear; 3 of the 11 fill games with one lost in the first minute, 0 of 28 without). Next: switching 923 on 09c4e294.

   09c4e294: switching 27 on base 903 (run 23768; 0 divergences, 0 keyed late) -- factory 3 at 9251 (window); fill 47% (451 of 955),
   finish them 56% (761 of 1355), 52.5% of all its attacks (main's 258f0c48 on 823: 51.5%); without the garbage's own chains 54% and 73%.
   6 wasted threes, all saves. Next: switching 913 on 09c4e294.

   09c4e294: finish them 28 on base 871 (run 23749; 0 divergences, 1 swap keyed 4 frames late) -- 57% met its aim (1628 of 2839), 76%
   without the garbage's own chains; 4 wasted threes, all saves. 09c4e294: fill 28 (1527), finish them 28 (871). Next: switching 903.

   09c4e294: fill 28 on base 1527 (run 23723; 0 divergences, 0 keyed late) -- 58% met its aim (1049 of 1812); 5 wasted threes, all
   saves; the next break held at 80% of combo_storm's landings, 80% of factory's, 83% of large_garbage's. The case
   run23581_large_garbage_6_fill from 19350 does not tell bd369c65 and a7ae0e07 apart: both survive at every rate, 900 to 1700.
   Next: finish them 871, then switching 903, on 09c4e294.

   09c4e294 (a7ae0e07 and, after the opener with no garbage on the board, a line passing the window's reserve as a break only where it
   breaks a row a break's walk -- decide.c ranked, BREAKS): fill 1527 on it. In 12 fill runs 10 of 24 combo_storm losses had one such
   line, 34-60 actions breaking 4 or 8 cells, 396-605 frames before the loss (by chance about 2).

   a7ae0e07: fill 23 on base 1517 (run 23697; 0 divergences, 9 swaps keyed late in 3 games) -- combo_storm 7 at 9927, factory 1 at 13263,
   5 at 796, large_garbage 1 at 16177, 3 at 12423; 59% met its aim (943 of 1586); 11 wasted threes, all saves. The case
   run23581_combo_storm_5_fill from 2700 does not tell the builds apart: bd369c65 and a7ae0e07 both survive at 900, 1100 and 1700 and both
   lose at 2950 at 1300 and 1465.

   a7ae0e07 (97fb60c7 and a break begun kept over a fresh line whose walk leaves the window no break before its own loss -- rank.c
   carriedKept): it changes the deciding decision of 2 of the 9 window losses of runs 23415-23581 (23581 combo_storm 5 at 2797, large_garbage
   6 at 19419: the fresh line chosen was lost on the frame it was judged lost at); test begun holds both boards. Fill 1517 on it; the case
   run23581_combo_storm_5_fill from 2700, bd369c65 against a7ae0e07.

   97fb60c7: fill 26 on base 1507 (run 23667; 0 divergences, 16 swaps keyed late in 1 game) -- combo_storm 3 at 20056, factory 5 at 16325;
   58% met its aim (1033 of 1790); 10 wasted threes, all saves. bd369c65's fill code: 26, 27, 26, 24, 25, 24, 26, 21, 26.

   97fb60c7: finish them 25 on base 861 (run 23640; 0 divergences, 0 keyed late) -- factory 1 at 13790 (window), 4 at 12151, large_garbage
   8 at 17311; 56% met its aim (1546 of 2738), 75% without the garbage's own chains; 4 wasted threes, all saves. Factory 4: the line
   carried at 12132 was judged to live to 427 frames on; a block told before 12149 left every line dead within 3 frames, 50 panels on
   the board. Next: fill 1507 on 97fb60c7.

   97fb60c7 (bd369c65 and the switch-ahead aim): switching 28 on base 893 (run 23604; 0 divergences, 0 keyed late) -- fill 50% (450 of
   893), finish them 56% (792 of 1422); without the garbage's own chains fill 56%, finish them 75% (820e30fa on 883: 60%, 73%). After a
   switch into finish them its aim is met by 53% of the attacks in the first 300 frames (820e30fa 44%); into fill 41% (40%), fill's later
   attacks 55% (61%). 13 wasted threes, all saves. Next: finish them 861 on 97fb60c7.

   bd369c65: fill 21 on base 1497 (run 23581; 0 divergences, 1 swap keyed late) -- combo_storm 2 at 6060, 5 at 3177, factory 1 at 4935,
   3 at 10854, 5 at 20913, large_garbage 6 at 19842, 8 at 21519; 59% met its aim (921 of 1558); 12 wasted threes, all saves. Over every
   saved report the loss rate a game is 7.5-8.8% on each common runner CPU: fill loses ~9% of its games on every build, so a 28 is a
   ~7% draw. bd369c65's fill: 26, 27, 26, 24, 25, 24, 26, 21. Next: switching 893 on 97fb60c7 (the switch-ahead aim).

   bd369c65: fill 26 on base 1487 (run 23549; 0 divergences, 0 keyed late) -- combo_storm 6 at 20374, large_garbage 5 at 12839; 59%
   met its aim (1045 of 1779); 16 wasted threes, all saves. bd369c65's fill: 26, 27, 26, 24, 25, 24, 26. Next: fill 1497 on bd369c65.

   bd369c65: fill 24 on base 1477 (run 23527; 0 divergences) -- combo_storm 1 at 14161, 5 at 10194, 6 at 4723, large_garbage 5 at 18586;
   59% met its aim (953 of 1617); 10 wasted threes, all saves. bd369c65's fill: 26, 27, 26, 24, 25, 24. Next: fill 1487 on bd369c65.

   bd369c65: fill 25 on base 1467 (run 23502; 0 divergences) -- combo_storm 1 at 1717, factory 6 at 1791, large_garbage 6 at 1158, all in
   the first minute; 58% met its aim (945 of 1626); 11 wasted threes, all saves. bd369c65's fill: 26, 27, 26, 24, 25. Next: fill 1477.

   bd369c65: fill 24 on base 1457 (run 23468; 0 divergences) -- combo_storm 1 at 16672, 6 at 21154, factory 3 at 1971, 8 at 19181; 58% met
   its aim (978 of 1689); 16 wasted threes, all saves. bd369c65's fill: 26, 27, 26, 24. Next: fill 1467 on bd369c65.

   bd369c65: fill 26 on base 1447 (run 23434; 0 divergences) -- combo_storm 5 at 11761, factory 8 at 13743; 58% met its aim (995 of 1721);
   5 wasted threes, all saves. bd369c65's fill: 26, 27, 26. Next: fill 1457 on bd369c65.

   bd369c65: fill 27 on base 1437 (run 23415; 0 divergences) -- large_garbage 7 at 3390; 57% met its aim (990 of 1750); 9 wasted threes,
   all saves. bd369c65's fill: 26, 27. Next: fill 1447 on bd369c65.

   bd369c65: fill 26 on base 1427 (run 23389; 0 divergences) -- factory 4 at 7584, large_garbage 3 at 7130, none in the first minute; 58%
   met its aim (981 of 1699); 9 wasted threes, all saves. From 280 of run 23218's combo_storm 4 a3b8e215 and bd369c65 both live at
   900-1700 (run 50162209875): the takeover does not tell them apart. Next: fill 1437 on bd369c65.

   a3b8e215: fill 25 on base 1417 (run 23351; 0 divergences) -- factory 2 at 10622, large_garbage 2 at 5665, 3 at 9378; 58% met its aim
   (1010 of 1728); 5 wasted threes, all saves.
   The opener's window in combo_storm (runs 23218, 23250): every game's first press is at 201-205, so nothing comes back to the window
   before ~800; all sixteen combo_storm games are told 13 blocks at 224-248 with 65-71 actions left; the survivors reach 600 with 16-42,
   the three lost with 11-15. In 13 of 16 the opener's entry is cut the decision the storm is told, 7-10 actions pressed for nothing.
   combo_storm 4 (lost 738) turned at 306: fill's chain over plain (k1449) put a chain breaking 4, lost at 286, walk 20, over the break of
   20 in progress, lost at 321, walk 14. bd369c65: with garbage on the board or on its way, fill's chain that does not live goes before
   no line that breaks more and is lost no sooner (k1449 decided that way 31 of 377 times in the two runs).
   Next: fill 1427 on bd369c65; a3b8e215 against bd369c65 from 280 of run 23218's combo_storm 4.

   a3b8e215: fill 27 on base 1407 (run 23323; 0 divergences) -- factory 8 at 16195; 58% met its aim (1013 of 1733); 8 wasted threes, all
   saves. a3b8e215's fill: 26, 26, 25, 24, 26, 26, 27, 27, 23, 25, 26, 27. Next: fill 1417 on a3b8e215.

   a3b8e215: fill 26 on base 1397 (run 23287; 0 divergences) -- combo_storm 8 at 3458, large_garbage 5 at 11468; 57% met its aim (983 of
   1723); 5 wasted threes, all saves. a3b8e215's fill: 26, 26, 25, 24, 26, 26, 27, 27, 23, 25, 26. Next: fill 1407 on a3b8e215.

   a3b8e215: fill 25 on base 1387 (run 23250; 0 divergences) -- combo_storm 3 at 778, 5 at 2983, factory 3 at 11984; 57% met its aim (905
   of 1586); 7 wasted threes, all saves. Three combo_storm games in two runs lost in the opener's wake (738, 778, 814), the window spent by
   its long lines as the first garbage came. Next: fill 1397 on a3b8e215.

   a3b8e215: fill 23 on base 1377 (run 23218; 0 divergences) -- combo_storm 4 at 738, 6 at 814, 8 at 16055, large_garbage 5 at 7515, 6
   at 8331; 59% met its aim (925 of 1563); 4 wasted threes, all saves. combo_storm 4, lost at 738: the opener's x4 of 8 swaps (192) and a
   break line of 9 (403) took the window 76 to 4 by 695; garbage told from 244, every line lost from then, the window at 2 when it landed.
   Next: fill 1387 on a3b8e215.

   a3b8e215: fill 27 on base 1367 (run 23197; 0 divergences) -- combo_storm 4 at 15282; 57% met its aim (1005 of 1751); 9 wasted threes,
   all saves. a3b8e215's fill: 26, 26, 25, 24, 26, 26, 27, 27 -- three losses in its first minute in eight runs (large_garbage 8 at 3379 and
   3542, factory 7 at 2287), against eleven in the fifteen fill runs before it. Next: fill 1377 on a3b8e215.

   a3b8e215: fill 27 on base 1357 (run 23166; 0 divergences) -- large_garbage 7 at 13468; 57% met its aim (1021 of 1788); 6 wasted threes,
   all saves. a3b8e215's fill: 26, 26, 25, 24, 26, 26, 27. Next: fill 1367 on a3b8e215.

   a3b8e215: fill 26 on base 1347 (run 23135; 0 divergences) -- factory 1 at 20051, factory 8 at 14956; 58% met its aim (1008 of 1749);
   8 wasted threes, all saves. a3b8e215's fill: 26, 26, 25, 24, 26, 26. Next: fill 1357 on a3b8e215.

   a3b8e215: fill 26 on base 1337 (run 23107; 0 divergences) -- combo_storm 8 at 14159, factory 6 at 11404; 60% met its aim (1020 of
   1702); 13 wasted threes, all saves. a3b8e215's fill: 26, 26, 25, 24, 26. Next: fill 1347 on a3b8e215.

   a3b8e215: fill 24 on base 1327 (run 23085; 0 divergences) -- combo_storm 2 at 12115, factory 7 at 9057, large_garbage 5 at 18532, 8 at
   3542; 60% met its aim (984 of 1643); 2 wasted threes, both saves. a3b8e215's fill: 26, 26, 25, 24. Next: fill 1337 on a3b8e215.

   a3b8e215: fill 25 on base 1317 (run 23052; 0 divergences) -- combo_storm 3 at 21546, 5 at 18230, large_garbage 8 at 3379; 59% met its
   aim (1025 of 1747); 9 wasted threes, all saves. a3b8e215's fill: 26, 26, 25. Next: fill 1327 on a3b8e215.

   a3b8e215: fill 26 on base 1307 (run 23019; 0 divergences) -- factory 2 at 18557, factory 7 at 2287; 59% met its aim (988 of 1686); 6
   wasted threes, all saves. From 3450 of run 22636's factory 8 ece6ca1a and a3b8e215 play alike (run 50124427942): both live at 900-1300
   and are lost at 3594 at 1465 and 1700. Next: fill 1317 on a3b8e215.

   a3b8e215: fill 26 on base 1297 (run 22992; 0 divergences) -- combo_storm 5 at 8464, large_garbage 2 at 17563, none in the first minute;
   60% met its aim (1022 of 1713); 10 wasted threes, all saves. From 290 of run 22491's combo_storm 3 both 820e30fa and a3b8e215 live at
   900-1700 (run 50120859156): a takeover there does not tell them apart. Next: fill 1307 on a3b8e215; ece6ca1a against a3b8e215 from
   3450 of run 22636's factory 8.

   820e30fa: fill 24 on base 1287 (run 22951; 0 divergences) -- combo_storm 3 at 8915, 4 at 16271, factory 3 at 17503, 5 at 14398; 58%
   met its aim (948 of 1645); 1 wasted three, a save.
   The questions short of the garbage told: the frame loop looks two reactions past the frame it asks for (front.c afterFrame), and that
   look left the arrivals handed over with the question as of the frame it looked to -- every block landing inside the look dropped from
   the question. In the day's fill logs about 4,100 of 8,800 decisions with a landing 2-24 frames on were asked without it; 97 of 192
   games had such a decision just before their first landing, and 71 raised a row in it. Run 22491's combo_storm 3, lost at 412: the
   questions for 332 and 350 came with none of the 13 blocks due at 351, raised the stack 36 to 42 and judged a line living. a3b8e215:
   the board asked on predicted again after the look, so the question carries every block due after its frame (test/asked.txt).
   Next: fill 1297 on a3b8e215, and 820e30fa against a3b8e215 from 290 of run 22491's combo_storm 3 at 900-1700.

   820e30fa: fill 21 on base 1277 (run 22924; 0 divergences) -- combo_storm 2 at 5105, 3 at 19590, 6 at 1333, factory 4 at 15878, 6 at
   7555, large_garbage 1 at 6649, 4 at 18526; 58% met its aim (897 of 1541); 4 wasted threes, all saves. Fill's code is main's on every
   build since 258f0c48: its morning runs (bases 1067-1107) 25, 27, 27, 26, 28, the afternoon's (1127-1277) 26, 27, 26, 25, 26, 26, 25,
   24, 26, 23, 24, 25, 24, 25, 21. The clock cut 44-48% of decisions in every one of those runs, the slowest frame 4-8 ms, no late move:
   the runners did not slow. Next: fill 1287 on 820e30fa.

   820e30fa: fill 25 on base 1267 (run 22892; 0 divergences) -- factory 2 at 6019, large_garbage 1 at 3116, 2 at 6870; 58% met its aim
   (967 of 1659); 4 wasted threes, all saves. Next: fill 1277 on 820e30fa.

   820e30fa: fill 24 on base 1257 (run 22870; 0 divergences) -- factory 2 at 2058, 6 at 13711, 7 at 10436, large_garbage 7 at 3814; 60%
   met its aim (969 of 1625); 5 wasted threes, all saves. A third of the day's fill losses come in the first minute (412 to 3853).
   Next: fill 1267 on 820e30fa.

   820e30fa: fill 25 on base 1247 (run 22851; 0 divergences) -- combo_storm 2 at 14400, 8 at 3853, factory 3 at 11096; 62% met its aim
   (983 of 1593); 11 wasted threes, all saves. Next: fill 1257 on 820e30fa.

   820e30fa: finish them 28 on base 851 (run 22823; 0 divergences) -- 58% met its aim (1658 of 2854); 4 wasted threes, all saves.
   820e30fa: switching 28 (883), finish them 28 (851). Next: fill 1247 on 820e30fa.

   820e30fa: finish them 26 on base 841 (run 22787; 0 divergences) -- factory 3 at 2366, factory 4 at 14248; 57% met its aim (1555 of
   2717); the endless games' combos 70% (358 of 508); 1 wasted three, a save. Next: finish them 851 on 820e30fa.

   820e30fa: switching 28 on base 883 (run 22753; 0 divergences) -- fill 54% (482 of 888), finish them 54% (756 of 1399), against main's
   52% and 51%; 7 wasted threes, all saves. Next: finish them 841 on 820e30fa.

   ece6ca1a: switching 24 on base 873 (run 22727; 0 divergences) -- factory 4 at 12562, 7 at 19613, large_garbage 1 at 6975, 7 at 11487
   (fill x1, finish them x3); fill 54% (449 of 838), finish them 52% (688 of 1329); 1 wasted three, a save. ece6ca1a's switching: 27, 23,
   26, 24 against main's 28 -- calmCombo acts in every calm moment, the lulls of the garbage games' finish them phases among them.
   820e30fa (ece6ca1a's calmCombo only in a game no garbage has reached, and the frame loop reading the switching schedule from the
   opener's end): switching 883.

   ece6ca1a: switching 26 on base 863 (run 22694; 0 divergences) -- factory 2 at 9809, large_garbage 4 at 3705 (fill x1, finish them x1);
   fill 52% (430 of 828), finish them 52% (719 of 1396); 6 wasted threes, all saves. Next: switching 873 on ece6ca1a.

   ece6ca1a: switching 23 on base 853 (run 22656; 0 divergences) -- combo_storm 3 at 1896, factory 3 at 6028, 6 at 17475, large_garbage 2
   at 14649, 3 at 12355 (fill x2, finish them x3); fill 52% (440 of 845), finish them 55% (693 of 1260); 7 wasted threes, all saves. The
   runners' processors and panel-game (5c6c323) are the morning's. Next: switching 863 on ece6ca1a.

   ece6ca1a: fill 24 on base 1237 (run 22636; 0 divergences) -- combo_storm 6 at 15778, factory 8 at 3578, large_garbage 5 at 3738, 7 at
   21420; 59% met its aim (960 of 1630); 11 wasted threes, all saves. No late move in any of these runs. Next: switching 853 on ece6ca1a.

   ece6ca1a: fill 23 on base 1227 (run 22620; 0 divergences) -- combo_storm 7 at 3526, 8 at 6599, factory 4 at 21141, 5 at 9263,
   large_garbage 3 at 16189; 60% met its aim (944 of 1584); 4 wasted threes, all saves. ece6ca1a's fill over ten runs: 26, 27, 26, 25,
   26, 26, 25, 24, 26, 23. Run 22491's combo_storm 3, lost at 412: the opener raised the stack 30 to 42 panels (332, opgrew raise) with
   every line already judged lost (from 223), judged a line living at 350, and an attack told after it landed on ten rows at 367.
   Next: fill 1237 on ece6ca1a.

   ece6ca1a: fill 26 on base 1217 (run 22596; 0 divergences) -- combo_storm 1 at 6676, combo_storm 2 at 7731; 58% met its aim (959 of
   1652); 14 wasted threes, all saves. ece6ca1a's fill: 26, 27, 26, 25, 26, 26, 25, 24, 26. Next: fill 1227 on ece6ca1a.

   ece6ca1a: fill 24 on base 1207 (run 22566; 0 divergences) -- factory 3 at 8084, factory 4 at 8355, factory 5 at 11173, large_garbage 5
   at 4996; 58% met its aim (953 of 1642); 4 wasted threes, all saves. Next: fill 1217 on ece6ca1a.

   ece6ca1a: fill 25 on base 1197 (run 22549; 0 divergences) -- combo_storm 7 at 3087, factory 3 at 8084, large_garbage 1 at 13335; 60%
   met its aim (960 of 1603); 11 wasted threes, all saves. ece6ca1a's fill: 26, 27, 26, 25, 26, 26, 25 -- its fill is 258f0c48's (calmCombo
   acts in finish them only): one 28 in twelve fill runs of the two. Next: fill 1207 on ece6ca1a.

   0380413d: fill 26 on base 1187 (run 22532; 0 divergences) -- combo_storm 4 at 20425, factory 4 at 13008; 59% met its aim (1021 of
   1744); 1 wasted three, a save. From 10751 of run 22429's combo_storm 6 (run 50062035568), ece6ca1a lives at 1100, 1300 and 1465 and
   is lost at 900 and 1700; 0380413d lives at 900 and 1100 and is lost at 1300 and 1465 (at 10840) and 1700 -- no fix. The hold over a
   few frames at k1887 taken out. Next: fill 1197 on ece6ca1a.

   ece6ca1a: fill 26 on base 1167 (run 22458) -- combo_storm 6 at 11466, factory 7 at 7819; 59%; 12 wasted threes, all saves. Fill 26 on
   base 1177 (run 22491) -- combo_storm 3 at 412, large_garbage 2 at 18050; 59%; 9 wasted threes, all saves. ece6ca1a's fill: 26, 27, 26,
   25, 26, 26. Run 22429's combo_storm 6 found (run 50056086138): ece6ca1a lives from 10751 and dies from 10765. At 10751, the hold lost
   at 89 and the window at 35, a toward of five swaps (10 actions, breaking nothing) lost at 93 went first by the board's own loss
   (k1887) -- under a break's time no two losses are alike, so 4 frames decided it.
   0380413d (ece6ca1a, the frame loop reading the switching schedule from the opener's end, and the hold not put down for a few frames
   where neither board stands a break's time -- fewOverHold at k1887): fill 1187, and ece6ca1a against it from 10751 at 900-1700.

   ece6ca1a: fill 25 on base 1157 (run 22429; 0 divergences) -- combo_storm 3 at 15401, 4 at 12870, 6 at 10886; 59% met its aim (995 of
   1677); 2 wasted threes, both saves. ece6ca1a's fill: 26, 27, 26, 25. Next: fill 1167 on ece6ca1a; the three combo_storm losses made
   cases.

   ece6ca1a: fill 26 on base 1147 (run 22405; 0 divergences) -- combo_storm 6 at 16448, combo_storm 8 at 21059; 60% met its aim (1043
   of 1738); 9 wasted threes, all saves; 23.2 blocks thrown a minute. ece6ca1a's fill: 26, 27, 26, each 60%. Next: fill 1157 on ece6ca1a.

   ece6ca1a: fill 27 on base 1137 (run 22364; 0 divergences) -- factory 8 lost at 2957; 60% met its aim (1029 of 1717); 5 wasted threes,
   all saves; 23.4 blocks thrown a minute. Next: fill 1147 on ece6ca1a.

   ece6ca1a: finish them 28 on base 831 (run 22339; 0 divergences) -- 56% met its aim (1586 of 2825); 6 wasted threes, all saves; 21.6
   blocks thrown a minute. ece6ca1a: finish them 28 (831), fill 26 (1127), switching 27 (843). Next: fill 1137 on ece6ca1a.

   ece6ca1a: switching 27 on base 843 (run 22292; 0 divergences) -- large_garbage 8 lost at 6936, in finish them; fill 53% (481 of 905),
   finish them 54% (732 of 1358), against 52% and 51% on main; 9 wasted threes, all saves. ece6ca1a: finish them 27 (57%), fill 26
   (60%), switching 27 (53%, 54%). Next: finish them 831 on ece6ca1a.

   ece6ca1a: fill 26 on base 1127 (run 22271; 0 divergences) -- large_garbage 4 at 3820, large_garbage 7 at 16480; 60% met its aim
   (1054 of 1749); 5 wasted threes, all saves; 23.9 blocks thrown a minute. Next: switching 843 on ece6ca1a.

   ece6ca1a (main's 258f0c48 and calmCombo): finish them 27 on base 821 (run 22241; 0 divergences) -- factory 6 lost at 20654; 57% met
   its aim (1617 of 2856); the endless games' combos 74% of their attacks (382 of 517), against 65-67% on 258f0c48; 1 wasted three, a
   save. Next: fill 1127 on ece6ca1a.

   258f0c48: finish them 28 on base 811 (run 22215; 0 divergences) -- 56% met its aim (1582 of 2827); 1 wasted three, a save; 21.1
   blocks thrown a minute. 258f0c48 is 28/28 in every mode, each on a base it had not played: fill 1107 (58%), switching 823 (fill 52%,
   finish them 51%), finish them 811 (56%). Merged to main.

   a0624338 (e57160b0 and the frame loop reading the switching schedule from the opener's end): switching 24 on base 833 (run 22179;
   0 divergences) -- factory 2, 3, 5 and large_garbage 4, three of them in finish them; fill 54% (466 of 866), finish them 52% (679 of
   1297); 7 wasted threes, all saves. The e57160b0 line: finish 27, fill 26, switching 24 -- no better than 258f0c48's survival.
   258f0c48's finish them factory 2 (run 22146) found: it lives from 9475 and dies from 9489 (run 50028830728). At 9489, the window at 9,
   the flatness floor (k1549) put an extend lost at 183 (a three breaking 6, a 2x after it) over one lost at 204 (a combo of 5 breaking
   6, the mode's own); the board lost at 9672. Next: finish them 811 on 258f0c48.

   258f0c48: finish them 27 on base 801 (run 22146; 0 divergences) -- factory 2 lost at 9671; 56% met its aim (1547 of 2761); 0 wasted
   threes; 21.2 blocks thrown a minute. 258f0c48's finish them: 27, 26, 27, every loss a factory game. Next: switching 833 on a0624338
   (e57160b0 and the frame loop reading the switching schedule from the opener's end).

   e57160b0: fill 26 on base 1117 (run 22127; 0 divergences) -- factory 1 at 5947, large_garbage 4 at 8340; 58% met its aim (996 of
   1706); 8 wasted threes, all saves; 23.5 blocks thrown a minute. Next: finish them 801 on 258f0c48, the one mode it lacks at 28.

   e57160b0 (calmCombo: finish them throws a combo on a calm board before a line living by a chain; comesDown: a level that lowers the
   perch passes the window's floors): finish them 27 on base 791 (run 22092; 0 divergences) -- large_garbage 5 lost at 7436; 57% met its
   aim (1570 of 2740); the endless games' combos 72% of their attacks (367 of 513) against 65-67% on 258f0c48 and aa7f7fc8, 4 of 4
   survived; 6 wasted threes, all saves. Next: fill 1117 on e57160b0.

   258f0c48: finish them 26 on base 781 (run 22061; 0 divergences) -- factory 3 at 2416, factory 8 at 8705; 57% met its aim (1521 of
   2680); 2 wasted threes, 1 of them a save; 21.1 blocks thrown a minute. 258f0c48: fill 28, switching 28, finish them 27, 26. Next:
   e57160b0 (calmCombo and comesDown) on finish them 791.

   258f0c48: finish them 27 on base 771 (run 22048; 0 divergences) -- factory 2 lost at 8856; 54% met its aim (1465 of 2727); 5 wasted
   threes, all saves; 21.4 blocks thrown a minute. Next: finish them 781 on 258f0c48; then the stack of ece6ca1a (calmCombo) and the
   level past the window's floors (comesDown).

   258f0c48: fill 28 on base 1107 (run 21992; 0 divergences) -- 58% met its aim (1046 of 1797); 6 wasted threes, all saves; 23.4 blocks
   thrown a minute. 258f0c48: fill 28 (1107), switching 28 (823). Finish them 761 on ece6ca1a (calmCombo) was started and cancelled
   for finish them 771 on 258f0c48, the last mode 258f0c48 needs at 28.

   258f0c48: fill 26 on base 1097 (run 21965; 0 divergences) -- factory 5 at 4960, large_garbage 8 at 17810; 58% met its aim (991 of
   1718); 8 wasted threes, all saves; 23.2 blocks thrown a minute. 258f0c48's fill: 25, 27, 27, 26. Next: fill 1107 on 258f0c48.

   258f0c48: fill 27 on base 1087 (run 21925; 0 divergences) -- large_garbage 3 lost at 6895; 59% met its aim (1037 of 1749); 6 wasted
   threes, all saves; 23.5 blocks thrown a minute. Next: fill 1097 on 258f0c48.

   258f0c48: fill 27 on base 1077 (run 21903; 0 divergences) -- combo_storm 8 lost at 3499; 59% met its aim (1004 of 1699); 9 wasted
   threes, 8 of them saves; 23.3 blocks thrown a minute. 258f0c48 so far: switching 28, fill 25, 27. Next: fill 1087 on 258f0c48.

   258f0c48: switching 28 on base 823 (run 21867; 0 divergences) -- fill 52% (476 of 916), finish them 51% (721 of 1406); 10 wasted
   threes, 9 of them saves; 22.3 blocks thrown a minute. The report's "as judged" check red (1 swap keyed 1 frame late), as it has been
   in most runs on every build since run 21413. Next: fill 1077 on 258f0c48.

   258f0c48 (the 2x going taken to three past the floor only on a board of 25 panels or more): fill 25 on base 1067 (run 21835;
   0 divergences) -- combo_storm 7 at 20457, large_garbage 1 at 6841, large_garbage 7 at 9575; 58% met its aim (1004 of 1741);
   6 wasted threes, all saves; 23.7 blocks thrown a minute. Next: switching 823 on 258f0c48.

   aa7f7fc8: switching 28 on base 813 (run 21780; 0 divergences) -- fill 55% (489 of 883), finish them 52% (718 of 1383); 6 wasted threes,
   all saves. Fill 23 on base 1057 (run 21779: combo_storm 9975, factory 2445, large_garbage 16022, 18484, 19241), 60% met its aim
   (983 of 1640). The two were dispatched together by two dispatchers waiting on one run (58 jobs; dispatch28.sh now holds a lock).
   aa7f7fc8: finish them 28, switching 28, fill 27, 27, 23. Next: 258f0c48 (the 2x going taken to three past the floor only on a
   board of 25 panels or more) on fill 1067.

   aa7f7fc8: fill 27 on base 1047 (run 21764: combo_storm 8835; 0 divergences), 58% met its aim (998 of 1721), 132 cells and 22.8 blocks
   a minute, 11 wasted threes, all saves. Next: switching 813, fill 1057.

   aa7f7fc8: finish them 28 on base 751 (run 21745; 0 divergences) -- 56% met its aim (1591 of 2847); 106 cells and 21.4 blocks a minute;
   3 wasted threes, all saves. Next: fill 1047 (run 21764), switching 813.

   aa7f7fc8: switching 27 on base 803 (run 21709: factory 11670; 0 divergences), fill 56% (496 of 886; 07aa1e14 50%), finish them 53%
   (719 of 1356), 7 wasted threes, all saves. Next: finish them 751 (run 21745), fill 1047.

   aa7f7fc8 (a 2x the mode does not ask, going on its own, taken to three whatever floor its board keeps; on 40c538d4): fill 27 on base
   1037 (run 21674: combo_storm 17758; 0 divergences) -- 60% met its aim (1063 of 1764; 07aa1e14 57%): 3x 515 (455), 2x 341 (421);
   136 cells and 23.5 blocks a minute; 15 wasted threes, all saves. Next: switching 803 on aa7f7fc8.

   40c538d4 (a game no garbage has reached keeps no input-window reserve after the opener): finish them 28 on base 741 (run 21640;
   0 divergences) -- 56% met its aim (1573 of 2819; 07aa1e14 54% on 731); endless combos 4x127, 6x127, 8x43 and 2x chains 137;
   106 cells and 21.3 blocks a minute; 6 wasted threes, all saves. Kept. Fill's 421 2x chains (run 21489) by origin: judged a 2x and
   played 236, judged 3x+ and delivered 2x 101, broken garbage falling 82, other 2; of the 2x going with a third link reachable, the
   link to three dropped by the material floor 149, offered and not played 121, played and missed 107. Next: aa7f7fc8 (a 2x the mode
   does not ask, going on its own, taken to three whatever floor its board keeps) on fill 1037.

   054c99a6 (the touch beam keeps a board once across its levels, and ranks a board with no break to walk to by how short of one it is):
   fill 25 on base 1027 (run 21608: combo_storm 8473, large_garbage 3389, 18802; 0 divergences), 58% met its aim (987 of 1712), 7
   wasted threes, all saves -- taken out. Finish them in endless sends a 2x where the only line offered lowers the stack with one: the
   combos the list asks are offered and dropped by the material floor (cands=entry:10-f10).

   f4346dad (a line whose broken garbage falls into a chain the mode does not ask is an extra attack): fill 26 on base 1017 (run 21583:
   large_garbage 6836, 14363; 0 divergences), 56% met its aim (982 of 1744; 2x 421, 24%), 136 cells and 23.6 blocks a minute, 9 wasted
   threes, all saves -- taken out.

   07aa1e14: finish them 28 on base 731 (run 21562; 0 divergences) -- 54% met its aim (1529 of 2809); 108 cells and 21.4 blocks a minute;
   7 wasted threes, all saves. 07aa1e14 is 28/28 in every mode, each on a base it had not played: fill 1007 (57%), switching 793 (fill
   50%, finish them 52%), finish them 731 (54%). Merged to main.

   07aa1e14: switching 28 on base 793 (run 21535; 0 divergences) -- fill 50% (474 of 953), finish them 52% (725 of 1385); 3 wasted
   threes, all saves. 07aa1e14 has fill 28 (1007) and switching 28 (793). Next: finish them 731.

   07aa1e14: finish them 25 on base 721 (run 21515: combo_storm 20112, factory 7914, 17910; 0 divergences), 56% met its aim (1537 of
   2767), 104 cells and 21.1 blocks a minute, 5 wasted threes, all saves. Finish them on the same play (a0cec4bc, 92a5a3bf, 07aa1e14):
   28, 28, 28, 25. Next: switching 793 on 07aa1e14 (run 21535).

   07aa1e14: fill 28 on base 1007 (run 21489; 0 divergences) -- 57% met its aim (1005 of 1760); 13 wasted threes, all saves. Next:
   finish them 721 (run 21515).

   Switching's eleven losses on 92a5a3bf and 07aa1e14, found at 1465: four live at their takeover a second before the loss
   (21384 factory 3, 21432 factory 1, 21467 combo_storm 2, factory 1); the rest lost from 60-320 frames before (21384 combo_storm 5
   from 9154, 21413 factory 3 19261, large_garbage 2 18416, large_garbage 7 3215, 21432 combo_storm 6 1594, factory 3 16128, 21467
   factory 6 17095). Large_garbage 7: holding under garbage with no break found from 3072; at 3215 the game pressed a line toward a
   break judged no better than the hold (79), and the survival line found later on the held board (lost at 224, then a 13-swap break)
   was gone.

   07aa1e14 (the line in progress kept by its board played on in fill only): switching 25 on base 783 (run 21467: combo_storm 5926,
   factory 16187, 17257 -- two in finish them, one in fill; 0 divergences), fill 48% (426 of 890), finish them 49% (637 of 1301),
   8 wasted threes, all saves. Finds dispatched for switching's eleven losses on 92a5a3bf and 07aa1e14. Next: 07aa1e14 on fill 1007
   and finish them 721.

   92a5a3bf: switching 25 on base 773 (run 21432: combo_storm 1824, factory 4451, 16358; 0 divergences), fill 52% (431 of 825), finish
   them 51% (664 of 1294), 4 wasted threes, all saves -- all eight of switching's losses on 92a5a3bf in finish them. Next: 07aa1e14
   (the line in progress kept by its board played on in fill only) on switching 783.

   92a5a3bf: switching 25 on base 763 (run 21413: factory 19560, large_garbage 3293, 18621; 0 divergences), fill 50% (452 of 900),
   finish them 51% (673 of 1322), 5 wasted threes, all saves. Switching's five losses on 92a5a3bf (753, 763) all in finish them, four
   of them 62-531 frames after the switch into it; large_garbage 7 (3293) holding with no break found from 3072, before the switch.
   Next: switching 773 on 92a5a3bf (run 21437).

   92a5a3bf: switching 26 on base 753 (run 21384: combo_storm 9473, factory 11046; 0 divergences), fill 49% (460 of 936), finish them 52%
   (676 of 1293), 6 wasted threes, all saves. Next: switching 763 on 92a5a3bf.

   92a5a3bf: finish them 28 on base 711 (run 21349; 0 divergences) -- 56% met its aim (1597 of 2860); 107 cells and 21.5 blocks a minute;
   9 wasted threes, all saves. Next: switching 753 (run 21384).

   92a5a3bf (a0cec4bc, the noRaise= log, the line in progress kept by its board played on): fill 28 on base 997 (run 21323; 0
   divergences) -- 58% met its aim (1047 of 1809); 3 wasted threes, all saves. Next: finish them 711 (run 21349), switching 753.

   e9661174 (42310a25 and the line in progress kept by its board played on): fill 24 on base 987 (run 21302: factory 7890, 11465, 11604,
   19401; 0 divergences), 56% met its aim (929 of 1658), 10 wasted threes, all saves. Next: 92a5a3bf on fill 997 (run 21323).

   42310a25: switching 25 on base 743 (run 21272: combo_storm 2666, large_garbage 4100, 5877; 0 divergences), fill 53% (459 of 874),
   finish them 51% (643 of 1264), 3 wasted threes, all saves. 42310a25 taken out (92a5a3bf: a0cec4bc, the noRaise= log and e9661174,
   the line in progress kept by its board played on). Next: e9661174 on fill 987 (run 21302), then 92a5a3bf on fill 997, finish them
   711 and switching 753.

   42310a25: finish them 26 on base 701 (run 21246: factory 18592, large_garbage 16956; 0 divergences), 54% met its aim (1497 of 2769),
   109 cells and 21.7 blocks a minute, 8 wasted threes, all saves. Next: switching 743 on 42310a25 (run 21272).

   2807fe48: fill 25 on base 977 (run 21198: large_garbage 4155, 6762, 16137; factory 8 of 8; 0 divergences), 50% met its aim (951 of
   1896), 1 wasted three, a save. The topped-out combo break taken out (fill's aim 50% with it, 56% without). Next: 42310a25 on finish
   them 701.

   e9bd4376: switching 27 on base 733 (run 21162: factory 7900; 0 divergences), fill 44% (432 of 986), finish them 51% (694 of 1369),
   3 wasted threes, all saves. Next: 2807fe48 (fill's combo that breaks in its list only with its stop under a break's time) on fill
   977 (run 21198).

   e9bd4376 (fill topped out with its stop under two breaks' time has a combo that breaks in its list, on 42310a25): fill 26 on base 967
   (run 21143: large_garbage 6787, 12979; factory 8 of 8; 0 divergences), 50% met its aim (960 of 1938), 4 wasted threes, all saves.
   Next: switching 733 on e9bd4376 (run 21162).

   42310a25 (a resumed break search has half its share, the board's own first swaps the rest where it finds none): fill 25 on base 957
   (run 21101: factory 1335, 16584, large_garbage 15945; 0 divergences), 56% met its aim (962 of 1730), 7 wasted threes, all saves.
   Next: e9bd4376 (fill topped out with its stop under two breaks' time has a combo that breaks in its list) on fill 967.

   6a48f3b1: switching 26 on base 723 (run 21077: combo_storm 19595, large_garbage 6460; 0 divergences), fill 49% (444 of 904), finish
   them 52% (710 of 1364), 12 wasted threes, all saves.

   6a48f3b1 (a0cec4bc and the raise's noRaise= log; fill plays as 23f1c248): fill 22 on base 947 (run 21048: combo_storm 5212, 7824,
   factory 805, 2788, 6103, 16522; 0 divergences), 58% met its aim (844 of 1444), 1 wasted three, a save. Fill's survival on 23f1c248's
   play: 26, 22. Every loss a case (run21048_*). Next: switching 723 (run 21077) on 6a48f3b1; 42310a25 (a resumed break search has
   half its share, the board's own first swaps the rest where it finds none) on fill 957.

   a0cec4bc (finish them's combo before a line that sets off a chain, on 98a64696): finish them 28 on base 691 (run 20956; 0
   divergences), 55% met its aim (1562 of 2850), 104 cells and 21.0 blocks a minute, 7 wasted threes, all saves; switching 27 on base
   713 (run 21021: factory 4599), fill 48% (432 of 893), finish them 50% (683 of 1357), 4 wasted, all saves. 1bfd7339 (a resumed
   break search that found nothing searches fresh next): fill 24 on base 937 (run 20982: combo_storm 2137, 13098, large_garbage 11562,
   20390), 54% (920 of 1706), 7 wasted, all saves -- taken out (199c6f79). Every loss of the four runs (20826, 20867, 20895, 20982):
   the last 1,500 frames under 40 panels on nearly every decision, most in stop time; a raise asked on 0-41 of them, never taken.

   98a64696 (finish them's break the kind its list asks with more than 10 actions left): finish them 28 on base 681 (run 20922; 0
   divergences) -- 54% met its aim (1522 of 2816); 107 cells and 21.4 blocks a minute; 3 wasted threes, all saves. Next: a0cec4bc
   (finish them's combo before a line that sets off a chain) on 691 (run 20956); 1bfd7339 (a resumed break search that found nothing
   searches fresh next) on fill 937.

   23f1c248 live: fill 26 on base 927 (run 20826: factory 15473, large_garbage 8814), 56% met its aim (992 of 1783), 8 wasted threes,
   all saves; finish them 26 on base 671 (run 20867: factory 2015, large_garbage 14149), 52% (1391 of 2667), 5 wasted, all saves;
   switching 25 on base 703 (run 20895: factory 17825, 21439, large_garbage 7388), fill 51% (466 of 915), finish them 52% (691 of
   1335), 6 wasted, all saves. 0 divergences in each. Every loss a case (run20826_*, run20867_*, run20895_*). The runs' checks job
   (old cases r5207, r5484, r5541 rebuild otherwise) and the report's "line pressed as judged" step were red before these runs too.
   Next: 98a64696 (finish them's break the kind its list asks with more than 10 actions left) on finish them 681 (run 20922).

   23f1c248 (fill's break under garbage a chain of its list or a three, never a combo the list counts): headless 28 of fill (run
   49875798551) 27 of 28 (large_garbage 7 at 4994; cb4cd8dd 24); 58% met its aim (1017 of 1749; cb4cd8dd 54%, 965 of 1777); 139 cells
   and 24.1 blocks a minute; 23 wasted threes, all saves (10); 0 divergences. c7a02d19 (an answer playing another line voids a
   commitment no three of which is made, on 23f1c248): headless 26 of 28 (large_garbage 4994, 10695), 57% (985 of 1734), 9 wasted,
   all saves -- taken out (41f8cea9). Next: 23f1c248 live, fill 927 (run 20826), then finish them 671 and switching 703.

   cb4cd8dd's headless 28 of fill again, every game's replay now kept (run 49870667762): survived 24 of 28 -- the same four lost at the
   same frames as the run before (combo_storm 5 at 21207, factory 8 at 4688, large_garbage 1 at 12366 and 6 at 15663), large_garbage 2
   played whole: the headless 28 is the same game every time. Its four losses are cases (hl_cb4cd8dd_*). 54% met its aim (965 of 1777);
   137 cells and 24.0 blocks a minute; 10 wasted threes, all saves; 0 divergences. Fill 907's losses (run 20775, 11063f53): factory 3
   lost from 18821, lives from 18813 (the line of 18799's second swap pressed at once, during the board's 5x; waited, a survival line
   was found); factory 6 lives from 8775 at 1465. Run 20762 factory 3 from 19491 on the takeover that tells a queued swap as made:
   ae341c57 lives at 1465, lost at 900 and 1700.

   Every death worked so far, on the current head (cb4cd8dd) beside the build that lost it, from the takeover the losing build first
   dies from, rates 900-1700 (gambit-breakpoint, 18:0x): saved at every rate -- none. Better: switching factory 6 (41fb53a3 lives at
   1100, 1300; cb4cd8dd at 1100, 1300, 1700), fill 887 combo_storm 2 (1300; 1100, 1300, 1465), r5607 (900, 1700; 900, 1300, 1700). The
   same: switching combo_storm 3 (1300, 1700), fill 877 combo_storm 8 (900, 1100). Lost at every rate on both: fill 877 combo_storm 3
   and factory 3, fill 887 factory 8, large_garbage 4 and 5, fill 867 large_garbage 8, r5753, r5850. Fill 897's finds (ae341c57):
   combo_storm 2 lives from 15430, lost from 15448; factory 3 from 19484 / 19491; large_garbage 7 from 8553 / 8575.
   cb4cd8dd (fill: no combo over a combo inside as long a chain): headless 28 of fill (run 49843592802, large_garbage 2 still playing
   at 1.5 hours, cancelled; the other 27 summed) against 37419d03 on the same 27: survived 23 (27); 54.3% met its aim (944 of 1740;
   53.5%, 977 of 1825); a combo that set off a chain 242 (257); 138 cells a minute (140). The hung game replayed alone on both builds.

   b898a4b7 (11063f53, the frame loop's stale swap back guard on the question's frame): fill 26 on base 917 (run 20797; 0 divergences:
   large_garbage 2 -- 6352, 15309); 51% met its aim (960 of 1877); 133 cells and 23.4 blocks a minute; 9 wasted threes, all saves;
   input spent on lines not played out 11.5%. Fill's wrong attacks (run 20775): chain 2 392, combo 4 316, combo 6+ 125, combo 5 30 of
   1842 -- 239 a combo that set off a chain; lines judged a chain of three or more go on to send one 82% of the time (the next chain
   after the frame the line fires). Next: cb4cd8dd's headless 28 (fill: no combo over a combo inside as long a chain).

   11063f53: fill 26 on base 907 (run 20775; 0 divergences: factory 2 -- 8834, 18992); 53% met its aim (979 of 1842); 131 cells and
   23.0 blocks a minute; 7 wasted threes, all saves; input spent on lines not played out 11.3% (5970 of 52651 actions; ae341c57 on
   897 and the runs before it, 21-24%). Next: b898a4b7 (the frame loop's stale swap back guard on the question's frame) on fill 917.

   11063f53 (37419d03, the line in progress's next swap taken as made where it is the pair swapped last): headless 28 of fill (run
   49748953298; large_garbage 7 still playing at 40 minutes, the other 27 summed) against 37419d03 on the same 27: survived 24 (27 --
   lost combo_storm 1 at 11329, factory 8 at 4688, large_garbage 1 at 10118); 52% met its aim (897 of 1717) against 53% (968 of
   1815); actions on lines not played out 17.5% (21.2%); 10 wasted threes, all saves (17); 138 cells and 24.2 blocks a minute (140,
   24.4). Lines in progress dropped as swaps back, an endless game: 1 to 5 (32 to 42). Live next: fill on base 907.

   37419d03 (ae341c57, the log saying why a line in progress was dropped as a swap back): headless 28 of fill (run 49745197287) --
   the same 28 games as ae341c57's, move for move (28/28, 53%). Of its 972 lines in progress dropped as swaps back, 946 for the pair
   swapped last (17 a pair blocked, 9 the press guard's refusal), none with a swap of the line counted pressed: the line's next swap
   pressed by the frame loop after the question was posted (front.c staleBack). 11063f53 takes such a swap as made (carriedCand).

   ae341c57: fill 25 on base 897 (run 20762; 0 divergences: combo_storm 1 -- 16139 --, factory 1 -- 19910 --, large_garbage 1 --
   8972); 52% met its aim (974 of 1890); 133 cells and 23.4 blocks a minute; 12 wasted threes, all saves. Of ae341c57's headless lines
   judged a chain of three or more where they began, 1184 of 3384 sent one; of those that did not, the line in progress dropped by
   its judging as a swap back (carryNone 19:b) is the commonest end -- 972 in the 28 games; 37419d03 logs which swap-back test.

   ae341c57 (41fb53a3; fill's chain in progress held to half a break's walk by the next block's reserve, decide.c overspends): headless
   28 of fill (run 49739516477): survived 28 (148de6e4 27); 53% met its aim (992 of 1858; 984 of 1845); 3x 443, 4x 261, 2x 419,
   combos of four 261; 4005 rows (3862), 139 cells and 24.1 blocks a minute (135, 23.6); 17 wasted threes, all saves (16). Live next:
   fill on base 897.

   ea5b7051 (41fb53a3; the floors' lost-no-sooner on the line's own board, floorNoSooner; fill's chain over a plain line on own boards):
   headless 28 of fill (run 49734768244): survived 27; 52% met its aim (963 of 1863); 3x 439, 2x 426, combos of four 294; 136 cells
   and 23.9 blocks a minute; 21 wasted threes, all saves (148de6e4: 16). No aim gained; taken out. Of 148de6e4's lines in progress the
   next block's reserve cut (overspends, carryNone 31), 239 of 314 were judged a chain of three or four.

   run20744's losses, finds on 41fb53a3 (fixed 1465): combo_storm 3 lives from 20465, lost from 20474; factory 6 from 4219 / 4236.
   In both the living and the losing takeovers make the same decisions (holds, at 13 and 26 panels, the window at 3 to 9): the
   outcome turns on frame timing, not on a decision.
   ea5b7051's case, run 19983 combo_storm 2 headless, 21233 (fill, no garbage, 49 panels): the extend in progress (3,3 pressed, 8,4
   left, a chain of four as the engine sends it -- test chaintrace: x4 at +165) cut as overspending the next block's reserve
   (carryNone 31), and a three lost at 139 on its board, credited 337 for its next moves, put over the fresh extends lost at 221 by the
   flatness floor (k1529); the chain was sent as a two at 21273.

   904655cb (41fb53a3, the attack first's S guard only where the attack's board is lost within NEAR_LOSS breaks' time): headless 28
   of fill (run 19983's games, fixed 1465, run 49729431419): survived 25 (148de6e4 27); 53% met its aim (944 of 1773); 3x 421, 2x
   401, combos of four 271; 139 cells and 24.3 blocks a minute. Taken out. Of 148de6e4's 424 chains of two, 152 came after a line
   judged a chain of three or more: 91 of those lines were never put down, 145 were followed by no chain of three, and in 115 the two
   fired before the frame the line's chain was judged to fire -- the line's chain as judged is not the chain the game sends.

   41fb53a3 (d3669f04 and the G guard): switching 26 on base 693 (run 20744; 0 divergences: combo_storm 1 -- 20806 --, factory 1 --
   4458); fill 47% met its aim, finish them 49%; 120 cells and 22.2 blocks a minute; 6 wasted threes, all saves.

   148de6e4 (the list's break searched 5 levels past one it does not ask, LIST_PAST 3 to 5): headless 28 of fill (run 19983's games,
   fixed 1465, run 49723895825): survived 27; 53% met its aim (984 of 1845) against 301e60e3's 53% (969 of 1818); 3x 475 (457), 2x
   421 (406), combos of four 267 (275); 135 cells and 23.6 blocks a minute (137, 23.8); 16 wasted threes, all saves (14). No gain:
   taken out, with 301e60e3's three offered beside a combo (41fb53a3: d3669f04 and the G guard).

   b26b6699 (d3669f04, 301e60e3, and attackFirst's G guard on a tie): fill 24 on base 887 (run 20724; 0 divergences: combo_storm 1 --
   18623 --, factory 1 -- 921 --, large_garbage 2 -- 7533, 20949); 50% met its aim (915 of 1837); 133 cells and 23.4 blocks a minute;
   7 wasted threes, all saves. Finds (fixed 1465): combo_storm 2 lives from 18553, lost from 18564; factory 8 from 834 / 854 (a slab
   popping 200 frames at 18 panels); large_garbage 4 from 7252 / 7270; large_garbage 5 from 20530 / 20558 (the game's own line, six
   swaps for a break of six cells pressed over 140 frames, kept over a survive line of three for the same 6 cells, k1316).
   d3669f04's fill 877 losses, finds: combo_storm 8 lives from 4697, lost from 4711 (a survive line of four chosen at 4711 or 4713 --
   1,1 or 2,4 first, both lost at 230 -- the second voided after its first swap, cvoid); factory 3 from 18665 / 18683 (9-swap breaks
   of 6 cells from 18383, the window 29 to 3); combo_storm 3 from 21130 / 21158 (no break found for 220 frames, panels 26 to 17).
   b26b6699 from 4580 on combo_storm 8: lives at all six rates, as d3669f04 does (49719679464) -- the G guard's 4600 is not where it
   is decided.

   301e60e3 (a three's break a few swaps on, offered beside a combo's): headless 28 of fill (run 19983's games, fixed 1465, run
   49704739540): survived 27 (b0739981 26); 53% met its aim (969 of 1818) against 55%; combos of four 275 against 258, of six 108
   against 103; 137 cells and 23.8 blocks a minute (135, 23.5); 14 wasted threes, all saves (19). No fewer combos sent: the three
   is rarely there to offer.

   d3669f04: fill 25 on base 877 (run 20707; 0 divergences: combo_storm 2 -- 4782, 21217 --, factory 1 -- 18811); 50% met its aim
   (938 of 1858); 132 cells and 23.2 blocks a minute; 3 wasted threes, all saves.

   d3669f04 (the hold not put down for a few frames, rank.c fewOverHold): run20679_combo_storm_2_fill from 12891 (gambit-breakpoint
   49700752322) -- survives at 900, 1100, 1300, 1465, 1550 and 1700; e1116bbf loses at 1465, 1550 and 1700 (13067-13068). The find
   had it decided at 12891-12872: from 12891 e1116bbf levels at 12931 (17 actions, lost at 92 over the hold at 87) and never breaks.
   run20679_large_garbage_8_fill: decided at 9263-9277 (lives from 9263, lost from 9277: the game's survive line of 9277, a 3x, then
   the window at 1 to 5 and no break for 120 frames); from 9277 e1116bbf and d3669f04 both lose at all six rates, 9580-9587
   (49702855850).

   e1116bbf: fill 26 on base 867 (run 20679; 0 divergences: combo_storm 1 -- 13072, large_garbage 1 -- 9582); 53% met its aim; 132
   cells and 23.3 blocks a minute; 8 wasted threes, all saves. e1116bbf on fill: 25, 25, 26, 26.

   e1116bbf: switching 26 on base 683 (run 20656; 0 divergences: large_garbage 2 -- 7360, 18614); fill 46% met its aim, finish them
   50%; 122 cells and 22.7 blocks a minute; 2 wasted threes, both saves. e1116bbf on switching: 27, 26.

   e1116bbf: fill 26 on base 857 (run 20640; 0 divergences: combo_storm 1 -- 9137, the window at 1 --, large_garbage 1 -- 5946); 51%
   met its aim; 135 cells and 23.8 blocks a minute; 5 wasted threes, all saves. e1116bbf on fill: 25, 25, 26.

   e1116bbf: finish them 28 on base 671 (run 20605; 0 divergences) -- a base it had not played; 53% met its aim (1485 of 2826); 108
   cells and 21.4 blocks a minute; 8 wasted threes, all saves. Finish them is done on e1116bbf; fill (25, 25) and switching (27) to 28.

   e1116bbf: switching 27 on base 673 (run 20581; 0 divergences: large_garbage 1 -- 9597); fill 44% met its aim, finish them 49%; 121
   cells and 22.4 blocks a minute; 2 wasted threes, both saves.

   e1116bbf: fill 25 on base 847 (run 20561; 0 divergences: combo_storm 2 -- 2531, 18375, both on the window --, factory 1 -- 19633);
   53% met its aim; 132 cells and 23.2 blocks a minute; 6 wasted threes, all saves. e1116bbf on fill: 25, 25. r5607 from 1977: b0739981
   and e1116bbf both lost at 1100, 1300, 1465 (49680416291); the live swaps show the line of 1951 pressed whole (1,5 1956; its three at
   1970; breaks 1988, 2002, 2016) and the finish entry of 1969 never pressed -- the frame loop's commitment to the line whose three was
   made, the two judged lost 36 frames apart. Next: near its loss the commitment gives way to any line lost later (4ff0e136).

   e1116bbf: fill 25 on base 837 (run 20546; 0 divergences: combo_storm 2 -- 1151, 14597 --, large_garbage 1 -- 17752); 51% met its
   aim; 131 cells and 23.1 blocks a minute; 7 wasted threes, all saves. Under garbage the board played on puts no line before one
   breaking a row more whose own board is lost later (r5753: at 5949 a break of one cell over breaks of six; the takeover at 5963 broke
   six and lived). 3fd7bbd1 before it (the floor kept by the line): fill 26, 25 -- taken out.

   3fd7bbd1: fill 26 on base 817 (run 20504; 0 divergences: combo_storm 1 -- 1382 --, large_garbage 1 -- 16829); 50% met its aim;
   131 cells and 23.1 blocks a minute; 7 wasted threes, all saves. In fill the material floor kept by the line (the goal's rule): a
   clear that breaks nothing and leaves the board under it spends. Again on base 827.

   18a426da: fill 22 on base 807 (run 20493; 0 divergences: combo_storm 5 -- 10837, 15201, 17036, 18051, 20607 (three on the window)
   --, factory 1 -- 8063); 52% met its aim; 130 cells and 23.0 blocks a minute; 7 wasted threes, all saves; the runners as every run
   before it. 18a426da on fill: 27, 22; cad3ff17 27, 26; c02ff856 26 -- none above fill's 25-26. All three taken out (b0739981's
   decisions, main's). Fill's aim by build since ef272222's 60.5% (base 537): affd0724 60%, e75ac54c 57% (the line in progress the one
   pressed), c27bc7ce 56% (under garbage the attack first never before a line breaking more and lost later), 53-56% on, f5ff9157 48%
   (fill's combo that breaks in its list), 06ee5ace 50% (from 30 panels), 50-53% since -- each a survival rule of the ones that brought
   fill to 28.

   18a426da: fill 27 on base 797 (run 20477; 0 divergences: combo_storm 1 -- 13812); 53% met its aim; 133 cells and 23.4 blocks a
   minute; 7 wasted threes, all saves. The attack first puts down no line in progress for a line lost sooner with the board inside two
   breaks' time, garbage on the board or not (r5766's last three seconds). cad3ff17 before it: fill 27 (777) and 26 (787, run 20463).

   cad3ff17: fill 27 on base 777 (run 20441; 0 divergences: large_garbage 1 -- 16971); 51% met its aim; 131 cells and 23.0 blocks a
   minute; 3 wasted threes, all saves. On a fill board under 24 panels a break is ranked by the panels it leaves first.

   run19983_combo_storm_7 (the game 1293fbc1's headless 28 was still playing at 45 minutes), replayed alone on 1293fbc1 to 21600 at
   1465 (gambit-breakpoint run 49599623215, t1 21600:2100): survived, 635 s. The same moves played in a third of the time: the stall
   was the runner's, not Gambit's. gambit-breakpoint's t1 now takes FRAME:SECONDS, a replay still playing after SECONDS stopped as
   HUNG with its log kept.
   Live since b0739981 reached main (Ranmaru, GM): 11 games, 10 won, 1 lost -- r5766, which does not come back on work at any rate.

   1293fbc1: headless 28 of fill (run 49592079681, cancelled at 45 minutes: combo_storm 7 still playing, the other 27 done in about 20
   -- the same game played whole on b0739981 and c02ff856): the attack first put down no line in progress still as good with nothing
   new told. The 27: survived 27; 54% met its aim; 137 cells and 23.8 blocks a minute; 18 wasted threes, all saves; actions on lines not
   played out 20.4% (10851 of 53125), as c02ff856's; put down with nothing new told 776 of 2456 (the attack first 168, from 249). Taken
   out (c02ff856's decisions again). The actions spent on lines not played out, by what ended them: the later loss (THE BOARD PLAYED
   ON) 2235, a step no longer legal on the board (GAMBITE 5) 1967, the waste cut 1005, the attack first 794, held 780, dropped by the
   judging 638 -- survival's own switches and plans the board changes under.
   r5766 (Ranmaru, GM vs Bowser, lost at 5036 in fill; case committed): b0739981 lives from every takeover (find: from 4976), and from
   4436 b0739981 and 1293fbc1 both live at 900, 1100, 1300, 1465 and 1700 -- the death does not come back on work. Its decisions were
   given time to the end but the last 19 (5017-5035, the board lost); resident memory 6.6-7.0 GB the whole game.

   c02ff856: fill 26 on base 767 (run 20417, panel_ref 0fddef19; 0 divergences: factory 1 -- 2162 --, large_garbage 1 -- 8777); 53%
   met its aim (933 of 1762); 132 cells and 23.1 blocks a minute; 12 wasted threes, all saves -- fill's level live, the headless 28
   not carried over. Its headless 28's moves wasted (the owner: too many wasted moves): 20.4% of actions (11147 of 54691) on lines
   not played out; 888 of 2688 lines in progress put down with nothing new told, by the later loss (k1365) 433 and the attack first
   (k1296) 249. Next: 1293fbc1, the attack first putting down no line in progress still as good with nothing new told -- the
   Ranmaru game r5766 (GM vs Bowser, lost at 5036 in fill) put three lines down by it in its last three seconds, two after one swap
   of three, and died with 4 actions in the window.

   c02ff856: headless 28 of fill (run 49583659469): fill under garbage, its board not lost within PLAN_URGENT, plans with 65% of the
   time left where it was half. Survived 28 (b0739981 26 there); 55% met its aim (1027 of 1857); 1857 attacks against 1743; 139 cells
   and 24.2 blocks a minute (135 and 23.5); 16 wasted threes, all saves (19). Under garbage the planner had found a line meeting fill's
   first entry in 5% of decisions (1070 of 20979, run 20188), on a median 91 ms. Live next: fill on base 767.

   a4217cf0: headless 28 of fill (run 49576125651): under garbage the planner kept, for each entry, a line that breaks garbage before
   one that breaks none. Survived 26; 55% met its aim (968 of 1764); combos of four 262; 135 cells and 23.6 blocks a minute; 20 wasted
   threes, all saves -- b0739981's own numbers there (26, 55%, 258, 135, 19). Taken out (b0739981's decisions again). Switching's
   headless baseline, the switch: fill meets its aim with 37% of the 278 attacks in the 300 frames after a switch into it and 51% of
   the 635 after, its first on aim 319 frames in; finish them 45% of 339 and 51% of 874. 512 switches in 28 games: a third of fill's
   attacks in switching are in the switch's first 300 frames.

   b0739981: headless 28 of switching (run 20031's games, fixed 1465, run 49568575188) -- the switching set's baseline: survived 25;
   fill 47% met its aim, finish them 50%; 124 cells and 22.9 blocks a minute; 14 wasted threes, all saves; 0 divergences.

   Fill's aim, where it is lost (b0739981, run 20188's 28): on a calm board 75% of its attacks meet its aim (388 of 514); under
   garbage 43% (544 of 1277). Under garbage the attacks off its aim come from its breaks: combos of four or more by a line played as a
   break (about 190 -- the combo that breaks, which survival leans on: moved off 30 panels it costs a game a run), 2x chains a three's
   break makes as the garbage falls (about 90), chains begun by a combo (44). The break search takes the shallowest level that breaks,
   and searches LIST_PAST (3) levels past it for a break the list asks -- a chain of three or more: of 21003 decisions under garbage it
   found one in 602 (2.9%), played 121. Fill's aim under garbage waits on finding chain breaks, which the touch beam does not set up:
   the chain planner's (search/plan.c, the lineup break) to find.

   90a18a14: fill 22 on base 757 (run 20403, panel_ref 0fddef19; 0 divergences: combo_storm 3 -- 2811, 3304, 5360 --, factory 2 --
   3312, 13885 --, large_garbage 1 -- 15594); 53% met its aim (852 of 1615); 130 cells and 22.8 blocks a minute; 5 wasted threes, all
   saves. Fill's combo that breaks from 35 panels. The combo break moved off 30 -- 40: 24, 27, 25, 24, 35: 22 -- buys about 3 points of
   fill's aim for a game a run. Taken out, both (b0739981's decisions again): survival holds first.

   f77961de: fill 24 on base 747 (run 20383, panel_ref 0fddef19; 0 divergences: factory 3 -- 3881, 15499, 19535 --, large_garbage 1
   -- 14841); 53% met its aim (945 of 1784); 133 cells and 23.2 blocks a minute; 5 wasted threes, all saves. f77961de on fill: 24, 27,
   25, 24, factory losing 3, 0, 2, 3 (8 in four runs; b0739981's factory 8 in nine): factory's boards hold 35-36 panels, and the combo
   that breaks is its way out. Next: the combo break from 35 panels (90a18a14).

   f77961de: switching 27 on base 683 (run 20364, panel_ref 0fddef19; 0 divergences: large_garbage 1 -- 16004, the window at 2); fill
   46% met its aim, finish them 48%; 120 cells and 22.1 blocks a minute; 7 wasted threes, all saves.

   f77961de: fill 25 on base 737 (run 20345, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 20867 --, factory 2 -- 19592,
   20016, all past 19500); 54% met its aim (985 of 1818); 130 cells and 22.7 blocks a minute; 11 wasted threes, all saves. f77961de on
   fill: 24, 27, 25; aim 56%, 53%, 54%.

   f77961de: switching 26 on base 673 (run 20319, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 21060 --, factory 1 --
   14861); fill 47% met its aim (b0739981's switching: 44-47%), finish them 49%; 121 cells and 22.3 blocks a minute; 1 wasted three, a
   save.

   f77961de: fill 27 on base 727 (run 20298, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 4746, the window at 2); 53% met its
   aim (941 of 1769); 130 cells and 22.6 blocks a minute; 9 wasted threes, all saves; factory 8/8. f77961de on fill: 24 and 27, aim 56%
   and 53% against b0739981's 50-52% -- kept; switching on it next.

   f77961de: fill 24 on base 717 (run 20286, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 3291 --, factory 3 -- 5787, 7546,
   14961); 56% met its aim (919 of 1647) against b0739981's 50-52% live; combos of four 223 (14%); 132 cells and 23.0 blocks a minute;
   7 wasted threes, all saves. Factory, whose boards hold 35 to 36 panels under garbage, lost three: again on base 727.

   f77961de: headless 28 of fill (run 19983's games, fixed 1465, run 49543616593): fill breaks garbage with a combo of four or more on
   40 panels or more, its floor, where it was 30. Survived 25 (b0739981 26 there); 57% met its aim (941 of 1662) against 55%; combos
   of four 221 against 258, of six 84 against 103; 135 cells and 23.4 blocks a minute (135 and 23.5); 16 wasted threes, all saves (19).
   Live next: fill on base 717.

   b0739981: fill 28 on base 707 (run 20270, panel_ref 0fddef19; 0 divergences) -- a base it had not played; 52% met its aim (970 of
   1879); 132 cells and 23.2 blocks a minute; 7 wasted threes, all saves. b0739981 is 28/28 in every mode, each on a base it had not
   played: fill 707 (run 20270), switching 663 (20143), finish them 661 (20046). Merged to main. What it carries over 299e3876: a fresh
   line whose own payoff comes on or after the frame its board is lost wastes its threes, as the line in progress already did (rank.c
   paysLate) -- on fill's base 657 it wasted 3 threes where 299e3876 wasted 17, both 25/28.

   f6b5a1df: fill 25 on base 697 (run 20250, panel_ref 0fddef19; 0 divergences: combo_storm 2 -- 16680, 19432 --, factory 1 --
   1338); 52% met its aim (924 of 1766); 131 cells and 22.9 blocks a minute; 5 wasted threes, all saves. A swap's walk waited at most
   60 frames for the window, a line paced further cut there: fill's level, a window loss still among its three. Taken out
   (b0739981's decisions again). Combo_storm 5, 16680: at 16194, the hold lost at 126 when the block landed, the only line living past
   it a break search of 16 swaps breaking 24 (lost at 494) -- 20 others judged breaking nothing; carried, it was 448, 280, 232, 221,
   193, 165, its break 24 then 8, the window 36 to 2. Lines played under garbage whose loss fell more than a break's time by the next
   decision (runs 20188, 20250), by their swaps: 1-2 1.0% of 3589, 3-5 3.7% of 3754, 6-8 7.1% of 1651, 9-11 4.4% of 747, 12 and
   more 9.6% of 374 -- a long line is judged on the garbage already sent, and more is sent while it is pressed.

   b0739981: fill 24 on base 687 (run 20229, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 9738 --, factory 2 -- 943, 10452
   --, large_garbage 1 -- 15098); 52% met its aim (895 of 1737); 132 cells and 23.1 blocks a minute; 8 wasted threes, all saves. Three
   of the four lost with the window at 0 to 2. Fill on b0739981: 26, 26, 26, 25, 25, 26, 27, 24.

   b0739981: fill 27 on base 677 (run 20208, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 8640, the window at 0); 50% met its
   aim (928 of 1861); 131 cells and 23.1 blocks a minute; 6 wasted threes, 5 of them saves. Fill on b0739981: 26, 26, 26, 25, 25, 26,
   27.

   b0739981: fill 26 on base 667 (run 20188, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 5655 --, large_garbage 1 -- 6843),
   both lost on the window; 52% met its aim (927 of 1779); 132 cells and 23.1 blocks a minute; 8 wasted threes, all saves. Fill's window
   losses on b0739981 and main (six): the window falls from 25-38 actions to 2-15 in the last 600 frames, spent on lines in progress.
   Combo_storm 7: at 5344, allowance 10, an entry of nine swaps breaking 32 judged lost at 813 -- pressed on the window coming back as
   its oldest presses leave it; at 5373, one swap pressed, its next step no longer legal on the board (GAMBITE why 5), and at 5378 its
   rest could be pressed six swaps of eight (carryDrop 2): put down for a break lost at 280, then 228, 207, 181 -- each plan worth less,
   the window spent on each. A line paced on the window's return is a plan the board changes under.

   299e3876 (main), the control: fill 25 on base 657 (run 20176, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 14413 --,
   large_garbage 2 -- 11085, 17588); 50% met its aim (942 of 1875); 132 cells and 23.2 blocks a minute; 17 wasted threes, all saves --
   against b0739981's 3 on the same base and the same 25. b0739981 costs fill nothing and wastes fewer threes. Large_garbage's two were
   lost on 5 to 17 panels: the floor's raise was asked in 3183 decisions and the engine took no raise within 120 frames in 3173 (the
   rise locked 970 frames, panels moving 754, topped 505, the shake 172).

   b0739981: fill 25 on base 657 (run 20166, panel_ref 0fddef19; 0 divergences: factory 2 -- 3337, 16601 --, large_garbage 1 --
   21557); 50% met its aim (922 of 1843); 133 cells and 23.4 blocks a minute; 3 wasted threes, all saves. Fill on b0739981: 26, 26,
   26, 25, 25. Seven of its twelve losses had 8 to 22 panels at the end, under a floor of 40. Next: 299e3876 on the same base, the
   control.

   b0739981: switching 28 on base 663 (run 20143, panel_ref 0fddef19; 0 divergences) -- a base it had not played; fill 44% met its
   aim, finish them 52%; 121 cells and 22.5 blocks a minute; 4 wasted threes, all saves. Switching is done on b0739981 (25, 26, 27,
   28); finish them is (661); fill is the one left.

   b0739981: fill 25 on base 647 (run 20125, panel_ref 0fddef19; 0 divergences: factory 2 -- 1441, 21031 --, large_garbage 1 --
   15325); 51% met its aim (962 of 1873); 133 cells and 23.4 blocks a minute; 7 wasted threes, 6 of them saves. Fill on b0739981: 26,
   26, 26, 25 (on 299e3876: 27, 27, 28, 26, 25, 28, 24).

   b0739981: switching 27 on base 653 (run 20108, panel_ref 0fddef19; 0 divergences: factory 1 -- 11489); fill 44% met its aim,
   finish them 47%; 119 cells and 21.9 blocks a minute; 8 wasted threes, all saves. Switching on b0739981: 25, 26, 27.

   b0739981: fill 26 on base 637 (run 20089, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 3980 --, factory 1 -- 4596); 50% met
   its aim (890 of 1791); 131 cells and 23.1 blocks a minute; 9 wasted threes, all saves. Fill on b0739981: 26, 26, 26.

   234ef977: headless 28 of fill (run 19983's games, fixed 1465): survived 25; 54% met its aim (973 of 1789); combos of four 269 against
   b0739981's 258; 137 cells and 23.8 blocks a minute; 11 wasted threes. In fill a combo of four or more starting the line's chain
   counted an extra attack in the attack-first order: no fewer combos sent, no aim gained. Taken out (b0739981's decisions again).
   Before it, 31f35f7f (the same preference as a key among lines that live): its 28 played move for move as b0739981's -- lines that
   live are not where fill's combos are chosen. Taken out.

   b0739981: switching 26 on base 643 (run 20068, panel_ref 0fddef19; 0 divergences: combo_storm 1 -- 20057 --, factory 1 -- 8229);
   fill 46% met its aim, finish them 49%; 122 cells and 22.5 blocks a minute; 5 wasted threes, all saves.

   b0739981: fill 26 on base 627 (run 20056, panel_ref 0fddef19; 0 divergences: combo_storm 2 -- 988, 12787); 51% met its aim (920 of
   1789); 131 cells and 22.9 blocks a minute; 3 wasted threes, all saves. Both losses played the hold over a break lost no sooner
   (combo_storm 5 three times from 799, combo_storm 8 once), as did switching 633's two and the headless factory 4: at 799 the hold,
   lost at 190, over an extend lost at 221 that needed 12 actions with 6 left in the window -- charged its walk, lost at 125. The
   window was spent: 12% of every action goes on lines put down before they are played out.

   b0739981: finish them 28 on base 661 (run 20046, panel_ref 0fddef19; 0 divergences) -- a base it had not played; 53% met its aim
   (1467 of 2777); 107 cells and 21.2 blocks a minute; 8 wasted threes, all let through on their line's word. Finish them is done on
   b0739981.

   b0739981: switching 25 on base 633 (run 20031, panel_ref 0fddef19: every game's replay kept, the switching headless set; 0
   divergences: combo_storm 1 -- 1770 --, factory 1 -- 19317 --, large_garbage 1 -- 3643); fill 47% met its aim, finish them 49%; 122
   cells and 22.5 blocks a minute; 3 wasted threes, all saves. Factory 5's loss: the line played at 19292 judged its board lost at 503
   frames, on a question asked at 19254; at 19297 the board was lost.

   b0739981: fill 26 on base 617 (run 20008: combo_storm 1 -- 12107 --, factory 1 -- 2773; 0 divergences); 52% met its aim (952 of
   1818); 133 cells and 23.2 blocks a minute; 1 wasted three, a save. A fresh line whose own payoff comes on or after the frame its
   board is lost wastes its threes, as the line in progress already did. Its headless 28 (run 49488535924, fixed 1465): survived 26
   (combo_storm 13029, factory 9690); 55% met its aim (962 of 1743); 135 cells and 23.5 blocks a minute; 19 wasted threes (17 let
   through on their line's word, 2 saves) against 299e3876's 26 there. The rest are lines whose loss collapses between two decisions:
   combo_storm 3's line of 7885, lost at 274 when played and at 81 re-judged at 7916 with its three made.

   The headless 28 at half the workers' rate (fixed 1465:0.5, build 299e3876, run 49485486438): survived 25 (combo_storm 16194,
   19533, factory 7776); 50% met its aim (968 of 1918); 136 cells and 24.0 blocks a minute; 19 wasted threes, all saves; 0
   divergences. Lines voided with their three made stay 2 to 3 times the live run's (combo_storm 3: 28 against 6; factory 2: 38
   against 6) and the opener is the live one's in 11 of 16 games: less search does not bring the headless games to the live run's
   voids. What the headless 28 is for: the same 28 games every run, and the wasted-three mechanism seen ten times as often.

   The headless 28 (gambit-breakpoint whole_run 19983, build 299e3876, fixed 1465, run 49480977603): run 19983's 28 games rebuilt
   from their saved replays, Gambit taking over at frame 2 -- before any key is pressed -- and playing each to 21600 on work. 0 boards
   predicted otherwise than the game made them, in 0 of 28 games. Survived 26 (factory lost at 14565 and 16924); 54% met its aim (972
   of 1806); 137 cells and 23.8 blocks a minute; 26 wasted threes (23 let through on their line's word, 3 saves) against the live
   run's 2. The headless games void a line whose three is made 2.5 times as often as the live ones (need=2 made=1: combo_storm 1, 23
   against 10; combo_storm 7, 29 against 7): from the first decision on (frame 192, the same board) the headless search finds the
   longer opener (combo_storm 1: chain 6 against 4) -- every thread at the full rate is more search than a runner's workers get beside
   the game. Of the wasted threes whose voiding decision is logged, 8 of 13 were lines judged unpaid there (cvoid=1): their payoff
   came on or after the frame their board was lost, a test the line in progress gets and a fresh line did not (b0739981).

   299e3876: fill 24 on base 607 (run 19983, panel_ref 0fddef19 -- the client keeping a survived game's replay; 0 divergences:
   combo_storm 2 -- 15377, 18754 --, factory 1 -- 20545 --, large_garbage 1 -- 3850); 50% met its aim; 134 cells and 23.5 blocks a
   minute; 2 wasted threes. Every loss before the cap the client's change acts at. Fill on 299e3876's decisions: 27, 27, 28, 26, 25,
   28, 24. Every game kept its replay: the headless 28 of this run next.

   A whole game headless on work (gambit-breakpoint, t1 21600, fixed 1465): run19647_large_garbage_8 rebuilt to frame 200 and played
   by 299e3876 to 21600 -- survived, 702 s on one runner with the build (run 49472349812). The game the client played from the same
   start was lost at 6377: from its first decision on, a different game.

   80a1c855: fill 26 on base 597 (run 19955: combo_storm 1 -- 1029 --, factory 1 -- 11880; 0 divergences); 52% met its aim; 132 cells
   and 23.3 blocks a minute; 9 wasted threes -- 7 saves, 2 let through on their line's word. The threes the guard held back on a board
   in danger went through as saves, and saves are wasted threes: none fewer. Taken out (299e3876's decisions again). A save is the
   board needing a three to live: fewer of them is the board kept further from that, not the guard.

   299e3876: fill 28 on base 587 (run 19951; 0 divergences) -- a base it had not played; 54% met its aim (1010 of 1858); 134 cells and
   23.4 blocks a minute; 5 wasted threes. 299e3876 is 28/28 in every mode, each on a base it had not played: fill 587 (run 19951),
   switching 623 (19823), finish them 651 (19851). Merged to main. What it carries over main's 9c090a4f-era decisions: fill breaks
   under garbage with a combo of four or more on 30 panels or more (06ee5ace); finish them's combo gives way to the window's reserve
   beside a break as big (cfa4e95d); its eight never goes first under garbage over a line that breaks more (ad5ff9ed); with the
   window at 40 or less finish them's breaks are ranked by the actions they cost (299e3876).

   04b6ac5c: fill 22 on base 577 (run 19923: combo_storm 2 -- 3844, 21509 --, factory 2 -- 3713, 12722 --, large_garbage 2 -- 17097,
   19822; 0 divergences); 50% met its aim; 131 cells and 23.0 blocks a minute; 2 wasted threes. Taken out (299e3876's decisions again):
   fill's breaks ranked by the actions they cost lose games at 20 as at 40 (a16dfd84, switching 23) -- the kind fill's list asks first
   keeps its boards; finish them's at 40 is kept.

   299e3876: fill 26 on base 567 (run 19876: combo_storm 1 -- 19779 --, large_garbage 1 -- 6933; 0 divergences); 51% met its aim (982
   of 1907); 133 cells and 23.5 blocks a minute; 5 wasted threes. Fill plays on it as on 06ee5ace: 27 (537), 27 (547), 28 (557), 26
   (567). Next: fill on 577.

   299e3876: finish them 28 on base 651 (run 19851; 0 divergences) -- a base it had not played; 52% met its aim (1425 of 2765); 105
   cells and 20.8 blocks a minute; 2 wasted threes. 299e3876: switching 28 (623), finish them 28 (651). Next: fill on it (567).

   299e3876: switching 28 on base 623 (run 19823; 0 divergences) -- a base it had not played; fill 46%, finish them 50% met their aims;
   122 cells and 22.6 blocks a minute; 1 wasted three. Next: finish them (651) and fill (567) on it.

   299e3876: switching 26 on base 613 (run 19803: combo_storm 1 -- 18927 --, factory 1 -- 15781; 0 divergences) -- a16dfd84's 23 there;
   fill 45%, finish them 51% met their aims; 121 cells and 22.4 blocks a minute; 4 wasted threes; large_garbage 8/8. Both lost in fill,
   517 and 1083 frames after the switch into it. Fill in switching, the last ten runs: about 13 lost in some 770 minutes of fill, against
   about 0.004 a minute for fill alone on the same decisions -- four times; its boards read alike, and the losses are not near the switch.

   a16dfd84: switching 23 on base 613 (run 19790: large_garbage 3 -- 12600, 13537, 15943 --, combo_storm 1 -- 18456 --, factory 1 --
   13580; 0 divergences); fill 43%, finish them 51% met their aims; 122 cells and 22.9 blocks a minute; 8 wasted threes. All five lost
   in fill, buried -- no break found in 62 to 100 of each game's last 97 to 125 decisions. The window's cheapest break is held to the
   list that asks no chain (finish them's): fill's breaks ranked as before.

   a16dfd84: finish them 28 on base 641 (run 19774; 0 divergences) -- cfa4e95d's 27 there; 52% met its aim (1440 of 2779); 107 cells
   and 21.0 blocks a minute; 2 wasted threes. Its break search is every mode's: switching (613), fill (567) and finish them (651) on
   bases they have not played.

   cfa4e95d: finish them 27 on base 641 (run 19740: factory 1 -- 10536; 0 divergences); 55% met its aim (1528 of 2784); 107 cells and
   21.3 blocks a minute; 4 wasted threes. The loss: fours carried to break (cb 4/0/6) walked the window from 20 to 14, 5 and 0, the board
   lost on 29 panels. The break search ranks the kind the list asks (finish them's combo) before the actions a break costs. Next: with
   the window short (40 actions or fewer), every break is the kind the list asks -- the fewest actions decide.

   cfa4e95d: finish them on base 631 (run 19724, cancelled): 26 of the 27 games that ended (large_garbage 4 lost at 14941); 53% met
   its aim (1454 of 2724); 110 cells and 21.8 blocks a minute; 8 wasted threes. large_garbage 2 was still playing after 51 minutes
   (a game ends at 21600 frames, about 6): the run was cancelled with the loss already in it. A game that does not end is a hang to
   find. cfa4e95d's finish them: 27 (601), 26 (611), 26 of 27 (631).

   ad5ff9ed: switching 26 on base 603 (run 19700: combo_storm 1 -- 8450 --, factory 1 -- 8826; 0 divergences); fill 44%, finish them
   51% met their aims; 119 cells and 22.1 blocks a minute; 3 wasted threes. Switching on ad5ff9ed: 26, 26, 26 (6 lost of 84); on
   cfa4e95d 26, 28 and on 06ee5ace 26, 28 (2 of 56 each). cfa4e95d has fill 28 (557) and switching 28 (573): finish them on it next,
   on a base it has not played (631).

   75165812: finish them 26 on base 621 (run 19679: combo_storm 1 -- 9380 --, factory 1 -- 9490; 0 divergences); 54% met its aim; 105
   cells and 21.0 blocks a minute; 8 wasted threes. large_garbage 8/8, a game fewer survived: taken out (ad5ff9ed's decisions again).
   ad5ff9ed is played on bases not yet played until each mode has its 28 on it: fill's decisions are cfa4e95d's (28 on 557).

   Run 19647's two losses replayed from 25 s before them on ad5ff9ed (gambit-breakpoint, fixed 1465, 2930, 5860): run19647_large_garbage_8
   from 4877 and run19647_large_garbage_7 from 18998 survived at every rate, the runner's own among them -- taken over, the board the
   game died from 25 s on is one the build lives from. The search's time is not what lost them.

   ad5ff9ed: switching 26 on base 593 (run 19647: large_garbage 2 -- 6376, 20497; 0 divergences); fill 47%, finish them 51% met their
   aims; 121 cells and 22.6 blocks a minute; 1 wasted three. Both in finish them, buried: in their last 25 s the break search found
   none in 109 of 141 and 74 of 112 decisions, cut by the clock in 27 and 34; the panels 19 to 6 and 32 to 26. Switching on the builds
   since 06ee5ace: 26, 28, 26, 28, 26, 26, 26.

   b094e02f: switching 26 on base 583 (run 19619: factory 2 -- 11611, 21011; 0 divergences); fill 47%, finish them 53% met their aims;
   122 cells and 22.5 blocks a minute; 3 wasted threes. Taken out (ad5ff9ed's decisions again): no game more. Factory 2 in fill: an
   extension that broke garbage with the board 5 frames from lost, the window to 0. Factory 7 in finish them: an eight lost at 292
   played over the hold lost at 157, the only two lines, no break found -- the window from 8 to 1 and the board lost on 55 panels.

   ad5ff9ed: finish them 28 on base 611 (run 19587; 0 divergences) -- the base cfa4e95d and fc42178d lost two on; 55% met its aim
   (1535 of 2796); 107 cells and 21.3 blocks a minute; 8 wasted threes. Its change is finish them's alone: fill plays as on cfa4e95d.
   Next: switching on it (583), then finish them on a base it has not played (621).

   fc42178d: finish them 26 on base 611 (run 19564: combo_storm 1 -- 6354 --, factory 1 -- 16921; 0 divergences); 53% met its aim
   (1427 of 2687); 105 cells and 21.0 blocks a minute; 2 wasted threes. Taken out (47291e98): no game more. Factory 3 at 16526: an
   eight that broke nothing went first under garbage by the eight's key (rank.c finishEightBy), the window from 14 to 5, the board
   lost on 56 panels with the window at 3. Next: under garbage the eight never goes first over a line that breaks more.

   cfa4e95d: switching 28 on base 573 (run 19539; 0 divergences) -- a base it had not played; fill 46%, finish them 52% met their
   aims; 120 cells and 22.4 blocks a minute; 5 wasted threes. cfa4e95d: fill 28 (557), switching 28 (573), finish them 27 (601). Next:
   finish them on it (611).

   cfa4e95d: fill 28 on base 557 (run 19509; 0 divergences) -- a base it had not played; 50% met its aim (989 of 1975); 135 cells
   and 23.7 blocks a minute; 7 wasted threes. cfa4e95d: fill 28 (557), finish them 27 (601), switching 26 (563). Next: switching on
   it (573).

   cfa4e95d: switching 26 on base 563 (run 19499: factory 2 -- 1261, 11089 --; 0 divergences); fill 46%, finish them 50% met their
   aims; 121 cells and 22.5 blocks a minute; 3 wasted threes. Factory 4 in fill: a lineup of three that broke nothing, carried, walked
   the window from 24 to 7, and the board died at 1261 on 44 panels with the window at 1 to 3. Factory 7 in finish them: the break
   search found none from 10460 on, the panels 46 to 25. Next: fill on it (557).

   cfa4e95d: finish them 27 on base 601 (run 19475: large_garbage 1 -- 20700 --; 0 divergences); 55% met its aim (1549 of 2811); 106
   cells and 21.1 blocks a minute; 1 wasted three (06ee5ace on the same base: 24, 5 wasted). The loss: a large_garbage board of 13 to 28
   panels in the game's last 15 s, the break search finding none -- as fill's on base 547. Next: switching on it (563).

   06ee5ace: finish them 24 on base 601 (run 19450: factory 2 -- 13367, 19025 --, large_garbage 1 -- 13824 --, combo_storm 1 -- 596;
   0 divergences); 55% met its aim (1451 of 2629); 107 cells and 21.4 blocks a minute; 5 wasted threes. 06ee5ace leaves finish them as
   it was: base 591's four 28s were its seeds. large_garbage 5 and factory 1 lost the window: combos of four to six that broke the slab
   pressed it from 12 to 4 and from 13 to 1, where a three broke as much -- the reserve's key gives way to a combo finish them asks
   (rank.c finishAsks). Factory 2: the break search found none for 600 frames. combo_storm 7: lost at 596, the opener ended at 424.
   Next: under garbage the combo gives way to the reserve beside a line that breaks as much.

   06ee5ace: switching 28 on base 553 (run 19421; 0 divergences) -- a base it had not played; fill 47%, finish them 51% met their
   aims; 120 cells and 22.3 blocks a minute; 1 wasted three. 06ee5ace: fill 27 and 27 (bases 537, 547), switching 26 and 28 (543, 553).
   Next: finish them on it, on its next base (601).

   06ee5ace again, on fill's next base: fill 27 on base 547 (run 19400: large_garbage 1 -- 6886 --, combo_storm 8/8, factory 8/8; 0
   divergences); 53% met its aim (985 of 1866); 133 cells and 23.3 blocks a minute; 9 wasted threes. 06ee5ace's fill: 54 of 56 on
   two bases, factory 16 of 16 (main's decisions on base 537: 27, 26, 24, 27, 25). The loss: a large_garbage board 6 to 15 panels for
   the last 700 frames, the break search finding none.

   c4b0f7fe: fill 25 on base 537 (run 19376: combo_storm 2 -- 11451, 15135 --, factory 1 -- 16450 --, large_garbage 8/8; 0
   divergences); 51% met its aim (937 of 1841); 131 cells and 23.0 blocks a minute; 5 wasted threes. Taken out (06ee5ace's decisions
   again): the floor's 40 held before every landing spends the chains fill is for and keeps no more boards.

   99e3d79c: fill 24 on base 537 (run 19365: factory 2 -- 12552, 12965 --, combo_storm 1 -- 12176 --, large_garbage 1 -- 11780; 0
   divergences); 51% met its aim (930 of 1836); 131 cells and 23.1 blocks a minute; 12 wasted threes. Taken out (06ee5ace's decisions
   again): the attack gives way to a line breaking more garbage only where the attack is lost sooner.

   06ee5ace: switching 26 on base 543 (run 19347: factory 1 -- 6531 --, combo_storm 1 -- 18738 --, large_garbage 8/8; 0 divergences);
   fill 43%, finish them 51% met their aims; 120 cells and 22.4 blocks a minute; 9 wasted threes. Both lost in fill, 9 s after the
   switch into it. Factory 7, from 6038: the break search found none on board after board -- the panels 29 to 47, the window 22 to
   42 -- each landing the board's end; at 6084, with a break of five swaps found, a lineup that breaks nothing went first by the attack
   first (rank.c attackFirst): both lost at the landing, and its guard for the line that breaks more asked the attack be lost sooner.
   Next: under garbage, the attack never goes before a line that breaks more of it.

   06ee5ace: fill 27 on base 537 (run 19327: combo_storm 1 -- 21099 --, factory 8/8, large_garbage 8/8; 0 divergences); 50% met its
   aim (983 of 1971); 132 cells and 23.2 blocks a minute (be7b245d: 129, 22.2); 9 wasted threes. The loss in combo_storm's last 25 s:
   blocks landing one on another, the panels from 21 to 52 and back to 20 as each converted and was broken. Next: switching on it --
   its losses were fill's (06ee5ace on base 543).

   f5ff9157: fill 25 on base 537 (run 19313: large_garbage 3 -- 3322, 3819, 21386 --, combo_storm 8/8, factory 8/8; 0 divergences);
   48% met its aim (944 of 1958); 135 cells and 24.0 blocks a minute (be7b245d: 129, 22.2); 8 wasted threes. Factory and combo_storm,
   where fill's losses were, lost none. In large_garbage fill's combos of four or more went from 1.0-1.2 to 2.6 a minute and its panels
   under garbage from 24.0-26.7 to 22.9; the losses died on 11 to 19 panels -- a slab breaks whole to any clear touching it, a three
   for the fewest. Next: the combo that breaks only on a board of 30 panels or more.

   416343ff, a diagnostic (fill plays as finish them while garbage is on the board): fill 27 on base 537 (run 19290: combo_storm 1 --
   10887 --, factory 8/8, large_garbage 8/8; 0 divergences); fill 62% met its aim (299 of 483, all made with no garbage on the board),
   finish them 54%; 114 cells and 21.6 blocks a minute; 3 wasted threes. Factory, where fill's losses are, lost none. The one loss: an
   extension and a 4-chain played in the 3 s before a block landed took the panels from 49 to 37 and the window from 36 to 25; the
   block landed with the window at 7. Under garbage fill's list asks its chains that break, then the three: a combo that breaks is
   outside it -- not searched for, ranked outside the list -- where finish them breaks with it; fill found a break on 53% of its
   decisions under garbage, finish them on 59% (runs 19132, 19247, 19281). Taken out (9c99f0b8). Next: the combo that breaks in
   fill's list under garbage, after its own chains (f5ff9157).

   e6d869cc: switching 26 on base 543 (run 19281: combo_storm 1 -- 14818 --, factory 1 -- 1765 --, large_garbage 8/8; 0
   divergences); 49% met its aim (1076 of 2207: fill 47%, finish them 50%); 119 cells and 22.0 blocks a minute; 8 wasted threes. The
   other mode's lines were offered in 116 decisions, all in endless -- the only games with no garbage on the board -- and played in
   none. In the 300 frames after a switch fill 32%, finish them 38%: the planner never ran in the games those attacks came from, so the
   window's share moves by 5 points or more from run to run. Both taken out (4acd69d2, 6ecc6f6e: main's decisions again). Under
   garbage -- 81% to 99% of decisions in the garbage games -- the break comes first, and a set-up for the mode to come has no place.

   94ed9c76: switching 25 on base 543 (run 19247: combo_storm 3 -- 417, 6661, 14862 --, factory 8/8, large_garbage 8/8; 0 divergences);
   52% met its aim (1124 of 2181: fill 49%, finish them 53%); 117 cells and 21.8 blocks a minute; 2 wasted threes, saves. In the 300
   frames after a switch into it fill met its aim 41%, finish them 45% (2c471963, run 19132: 40%, 42%), its first attack on aim 304
   and 271 frames after the switch (333, 265). The ideas counted for both modes were asked of 424 lines played in 27215 decisions --
   too few to move the play. The loss at 417 is the opener's game: its decisions part from 2c471963's at 210, before the opener
   ended at 366 and the spare was on. Next: the planner looks for the other mode's attacks (e6d869cc).

   15d9183a: fill 23 on base 537 (run 19233: combo_storm 2 -- 5443, 9447 --, factory 1 -- 11312 --, large_garbage 2 -- 9343, 20221;
   0 divergences); 54% met its aim (893 of 1665); 129 cells and 22.2 blocks a minute; 7 wasted threes, all saves. Taken out (main's
   decisions again). Of the rules around the window -- fill's extension near the loss (66ccf490), the line in progress over the reserve
   (3b99d72f), the hold collecting the moves (cb756d3d), fill's extension at the landing (15d9183a) -- each moved one way lost games
   another: main's balance of them stands.

   Fill's factory losses on main's decisions (runs 18962 to 19117), the swaps of their last 900 frames under garbage: carry 50%, break
   search 15%, survive 13%, toward 12% -- in the factory games survived 46%, 30%, 6%, 1%. The finish's combo is held to the window at
   the next landing (decide.c spendsLanding: a break's walk left, or a break's time outliving the hold); fill's extension was let past
   every window floor. 15d9183a: fill's extension held to it as the finish's combo is.

   cb756d3d: fill 25 on base 537 (run 19211: factory 3 -- 7123, 10719, 20694; combo_storm 8/8, large_garbage 8/8; 0 divergences); 56%
   met its aim (943 of 1696); 131 cells and 22.7 blocks a minute; 9 wasted threes, all saves. In the three factory losses the window
   at 6 actions or fewer 62% of the last 600 frames, against 30% on main's decisions: the hold left the window to the lines with no
   break in reach, and the window was empty when one came. Taken out (main's decisions again): the hold collects the moves whatever
   the readiness says.

   cb756d3d: finish them 28 on base 591 (run 19198; 0 divergences); 54% met its aim (1497 of 2791), 72% without the 700 chains the
   garbage made falling on its own; 106 cells and 21.2 blocks a minute; 5 wasted threes, all saves.

   Fill's factory 4 of run 19117 (main's decisions): from 19606 the break search found none, the clock cutting it each time, and the
   report's search again with 3000 ms found none on 27 boards from 20174 -- buried. Between, at 19644 and 19665 the hold (lost at 197,
   176) went before an extension (a 4-chain and a 7, lost at 270, 249) by THE HOLD COLLECTS THE MOVES, the window short of a break's
   walk at the landing -- with no break in reach to collect them for. In factory's losses the window is at 6 actions or fewer 30% of
   the last 600 frames, 12% in the games survived. cb756d3d: the hold collects the moves only where its board is not known to have no
   break in reach at the next landing.

   3b99d72f again: finish them 26 on base 591 (run 19178: factory 1 -- 5280 --, large_garbage 1 -- 13496; 0 divergences); 54% met its
   aim (1461 of 2697); 107 cells and 21.4 blocks a minute; 2 wasted threes, saves. Finish them on 3b99d72f: 4 lost of 56, against 0 of
   84 on main's decisions, its wasted threes 1 and 2 against 4 to 8: taken out (ea4a9e09, 2c471963's decisions, main's).

   3b99d72f: finish them 26 on base 591 (run 19170: combo_storm 1 -- 1236 --, factory 1 -- 11149; 0 divergences); 55% met its aim (1477
   of 2697), 71% without the garbage's own chains; 105 cells and 21.2 blocks a minute; 1 wasted three, a save. Main's decisions made 28
   three runs running: finish them on 3b99d72f again, to tell the spread from a setback.

   3b99d72f: switching 27 on base 543 (run 19154: combo_storm 1 -- 6837; factory 8/8, large_garbage 8/8; 0 divergences); its fill met
   its aim on 49% (448 of 907), its finish them 52% (690 of 1329) -- 71% without the garbage's own chains; 120 cells and 22.2 blocks a
   minute; 6 wasted threes, all saves. The reserve took out the line in progress 163 times in fill's run 19142, none of them a line
   outliving the hold by 50 frames or more (53 on main's decisions).

   3b99d72f: fill 26 on base 537 (run 19142: factory 1 -- 2045 --, large_garbage 1 -- 18343; combo_storm 8/8; 0 divergences); 55% met
   its aim (958 of 1742); 130 cells and 22.5 blocks a minute; 12 wasted threes, all saves.

   2c471963 (main's decisions, the reserve's cuts of the line in progress logged): switching 26 on base 543 (run 19132: combo_storm 1 --
   7469 --, large_garbage 1 -- 14776; 0 divergences); its fill and its finish them each met their aim on 50% (454 of 901, 664 of 1326);
   119 cells and 21.9 blocks a minute; 11 wasted threes, all saves. The reserve (decide.c overspends) took out the line in progress 207
   times: 111 of them lost no later than the hold at the landing, 96 lived longer -- 53 by 50 to 99 frames, under the break's time a
   line begun is kept for (fill 27 of run 19117, factory 4: at 19981 the line in progress, lost at 208, so taken out for the hold lost
   at 114). 3b99d72f: the line in progress outliving the hold by half a break's time is finished whatever the reserve.

   be7b245d (main's decisions): fill 27 on base 537 (run 19117: factory 1 -- 20453, on an 8370C; 0 divergences); 54% met its aim (1018
   of 1879), 61% without the garbage's own chains; 133 cells and 23.0 blocks a minute; 5 wasted threes, all saves. Fill on main's
   decisions: 27, 26, 24, 27 -- 26 a run, a loss every 11 games; switching 27, 27; finish them 28, 28, 28.

   Live, since Dec 12 (ranmaru-stats): Gambit 153 won, 3 lost, 1 unfinished against people, every one on main's 9c090a4f. The three
   losses made cases: r5472 (Dyalon, lost at 7670), r5484 (Dyalon, 25995), r5541 (Yyza, 3115). r5484 and r5541 survive from a second
   out at 1000 to 1550 -- the live clock's deaths. r5472 lost from 7550 at 1000 and from 7610 at 1200, lived at 1465 and 1550; main's
   be7b245d plays it the same as 9c090a4f at every rate from both takeovers. From 7550 at 1465 the mode turned finish them at 7560 and
   that decision (116 ms) cut the board's own 2-chain (cut 1,5, lost at 153 to the hold's 94), then lived on a survival line and a
   break of 8; at 1000 it was still fill at 7560, where no cut is offered (fill's list asks the chain), and held to the loss.

   66ccf490 again: switching 26 on base 543 (run 19102: combo_storm 2 -- 9914, 17739; 0 divergences); its fill met its aim on 44% (400
   of 914), its finish them 51% (702 of 1376); 117 cells and 21.6 blocks a minute; 4 wasted threes, all saves. Switching on 66ccf490
   25 and 26 with its fill at 47% and 44%, against 27 and 27 at 52% and 49% on c21b9756's decisions: taken out (be7b245d, 0dece926's
   decisions, main's). Switching's nine losses of the last five runs: six in fill, three in finish them, of as many decisions each.

   66ccf490: switching 25 on base 543 (run 19075: combo_storm 1 -- 4934 --, factory 1 -- 18262 --, large_garbage 1 -- 16765; 0
   divergences; all three on 6975P-C); its fill met its aim on 47% (431 of 908), its finish them 50% (641 of 1291) -- 67% without the
   garbage's own chains; 117 cells and 21.5 blocks a minute; 6 wasted threes, all saves. All three buried slowly, each lost on its
   line's count. Run again on the same build to tell the spread from a setback.

   66ccf490 (fill's extension keeps no exemption under garbage within two breaks' time of the hold's loss): fill 27 on base 537 (run
   19056: combo_storm 1 -- 4864; factory 8/8, large_garbage 8/8; 0 divergences); 53% met its aim (934 of 1767), 61% without the
   garbage's own chains; 128 cells and 22.1 blocks a minute; 4 wasted threes, all saves. Combo_storm 4 buried slowly, lost on its line's
   count from 4392 on.

   0dece926: switching 27 on base 543 (run 19036: factory 1 -- 18092; 0 divergences); its fill met its aim on 49% (457 of 933), its
   finish them 51% (712 of 1391) -- 68% without the garbage's own chains; 120 cells and 22.2 blocks a minute; 12 wasted threes, all
   saves. Merged to main (92a3a377): against main's 9c090a4f (finish them 28, 47%; switching 27, fill 40% and finish them 44%; fill 25,
   48%) every mode's aim is up 6 to 10 points -- finish them 28 three runs running at 55-56%, switching 27 twice at 49-52% and 51-52%,
   fill 24 to 27 at 55-57% -- and survival held.

   0dece926: fill 24 on base 537 (run 19018: combo_storm 1 -- 5747 --, factory 3 -- 2441, 8258, 11616; large_garbage 8/8; 0
   divergences; all four on 6975P-C); 56% met its aim (890 of 1602); 131 cells and 22.6 blocks a minute; 6 wasted threes, all saves.
   Commitments voided 311 (333 on 607b31cc), none near three of the losses: fill on c21b9756's decisions has made 27, 26 and 24 -- three
   games apart, the spread of the same build. Combo_storm 2 at 5197: an extension (lost at 255) over the line in progress lost at 470
   alone and 254 played on, by THE ATTACK FIRST on the played-on loss.

   607b31cc (c21b9756's decisions, the answers passed over for a commitment logged): fill 26 on base 537 (run 19003: factory 1 -- 4610 --,
   large_garbage 1 -- 21305; combo_storm 8/8; 0 divergences); 56% met its aim (991 of 1771); 132 cells and 22.8 blocks a minute; 5
   wasted threes, all saves. 3369 answers passed over for the line committed to: 2128 the line itself carried on, the rest another
   line -- 1457 said nothing of the commitment and its three was not yet made. The commitment is voided (answer.c THE BOARD'S SAVE OVER
   THE COMMITMENT) only for a top line not dead -- and a line the clock stopped the judge on is ranked dead, alive to the frame it was
   judged to -- of the rules, the one left that passes over combo_storm 7 of run 18962 at 2555 (a break lost at 457 over the line in
   progress lost at 174 breaking none, under garbage). 0dece926: such a top line voids on the frame it was judged alive to.

   c21b9756: finish them 28 on base 591 (run 18979; 0 divergences); 55% met its aim (1546 of 2815), 72% without the 669 chains the
   garbage made falling on its own; 107 cells and 21.3 blocks a minute; 4 wasted threes, all saves.

   c21b9756: fill 27 on base 537 (run 18962: combo_storm 1 -- 2849; factory 8/8, large_garbage 8/8; 0 divergences); 55% met its aim
   (949 of 1737), 61% without the garbage's own chains; 130 cells and 22.6 blocks a minute; 10 wasted threes, 9 of them saves. Combo_storm
   7: the decision of 2555 answered a break (breaks 6, lost at 457) over the line in progress (breaks none, lost at 174); the frame loop
   pressed the line in progress on (2,4 at 2560, 2,3 at 2574, the line of question 2497, its three made at 2542) and the board was lost
   on its count -- the answer neither late, unasked nor refused, and no commitment voided: passed over for the commitment, which the
   rules for its save (answer.c) say should have been voided. 607b31cc logs each answer passed over so (GAMBITCP).

   c21b9756 (under garbage, the attack first lost sooner only where its board stands two breaks' time): switching 27 on base 543 (run
   18944: factory 1 -- 796; combo_storm 8/8, large_garbage 8/8; 0 divergences); its fill met its aim on 52% (457 of 872), its finish
   them 51% (678 of 1339) -- 70% without the garbage's own chains; 121 cells and 22.3 blocks a minute; 6 wasted threes, all saves.
   Factory 7 under garbage from 356, every line lost from 395 on; the same game lived on c27bc7ce (run 18923), the two parting at their
   first decisions (214 and 218).

   48dd586e (c27bc7ce's decisions): finish them 28 on base 591 (run 18933; 0 divergences); 56% met its aim (1598 of 2871), 73% without
   the 670 chains the garbage made falling on its own; 106 cells and 21.4 blocks a minute; 8 wasted threes, all saves.

   c27bc7ce: switching 26 on base 543 (run 18923: combo_storm 1 -- 2927 --, large_garbage 1 -- 14257; 0 divergences); its fill met its
   aim on 52% (463 of 895), its finish them 52% (712 of 1362) -- 69% without the garbage's own chains; 119 cells and 21.9 blocks a
   minute; 5 wasted threes, all saves (9 on 2fbdf162). Combo_storm 3: at 2670, in fill, an extension (a 3-chain, lost at 229) went
   before the line in progress (a 2-chain, as much garbage, lost at 296) by THE ATTACK FIRST; the board was lost on its count. Under
   garbage 45% of the attack first's trades are made by a line lost within 300 frames. c21b9756: under garbage, the attack first lost
   sooner only where its own board stands two breaks' time.

   c27bc7ce (under garbage the attack first never before a line that breaks more and is lost later): fill 25 on base 537 (run 18910:
   factory 1 -- 14177 --, large_garbage 2 -- 14500, 16882; combo_storm 8/8; 0 divergences); 56% met its aim (981 of 1756); 132 cells
   and 22.8 blocks a minute; 13 wasted threes, all saves. Large_garbage 3: at 13864 a break of 18 swaps (breaks 6, lost at 594) begun;
   at 13891, two swaps pressed and a block landing, its rest judged whole made none of its entry and no longer broke (carryDrop=5),
   and it was not among the lines offered; the hold, lost at 365, held on over the survival search's line, lost as soon, to the end.

   e75ac54c (3e083ca3's swap back, and the line in progress the frame loop's): fill 25 on base 537 (run 18892: combo_storm 1 -- 8212 --,
   factory 1 -- 15448 --, large_garbage 1 -- 15948; 0 divergences); 57% met its aim (979 of 1713); 133 cells and 23.0 blocks a minute; 6
   wasted threes, all saves (12 on affd0724). Lines in progress cut at their first swap with no swap there 13 (115 on affd0724); the
   line found again among the last answers' 2589 times; no swap refused as keyed blind. All three losses buried slowly, each lost on
   its line's own count. Combo_storm 8: at 7882 the line in progress (breaks 7, lost at 368) put down for an extension (a 3-chain and a
   4, breaks none, lost at 251) by THE ATTACK FIRST, which goes up to a break's time sooner for an entry of the list -- under garbage 127
   to 171 decisions a run it goes before a line that breaks more. c27bc7ce: under garbage the attack first never goes before a line that
   breaks more of it and is lost later (the owner's first rule: under garbage, the break first).

   Fill's losses of run 18871 found (affd0724, 1000 to 1550): large_garbage 6 lost from 19771, lived from 19749; factory 7 lost from 4761
   (4624 at 1200), lived from 4756; combo_storm 4 lost from 5783 at 1000, 5819 at 1465 and 1550, from no takeover at 1200. Large_garbage
   6 and factory 7: every line lost from the turn on, each lost on the frame its line was judged lost at (19771 + 278, 4761 + 295); from
   4756 the replay's decisions found an 8-swap break (4811) the game's never did. Combo_storm 4 at 5783 and fill's saves: the line in
   progress offered at 5783 was 4,3;5,5 with 4,3 pressed at 5770 -- cut at its first swap, no swap there (carryDrop=2 c0n), and the
   hold the only line left; 115 lines in progress dropped so in run 18871. The answers of 5751 and 5763 were not taken (their swaps
   already keyed as the line in hand's): the frame loop was still on the line of 5657 and said that line's swaps pressed, while the
   decision's line in progress was the last answer's -- its own pressed swaps never skipped. e75ac54c: the last eight answers' lines in
   progress are kept, and the one the frame loop names is carried on (with 3e083ca3's swap back). From 5783 affd0724 and e75ac54c play
   the same game at every rate (lost at 1000, 1465 and 1550, lived at 1200): the takeover tells the line the game was pressing, so the
   answers' lines in progress are never asked for; from 5768 affd0724 lives. The 28 games are its test.

   affd0724 (e4426134 and each save logged): fill 24 on base 537 (run 18871: combo_storm 2 -- 389, 5887 --, factory 1 -- 5055 --,
   large_garbage 1 -- 20048; 0 divergences; all four on 6975P-C); 60% met its aim (930 of 1562); 131 cells and 22.7 blocks a minute; 12
   wasted threes, all saves. Combo_storm 2 at 389, as finish's combo_storm 7 of run 18831: the line of 364 (break_search, breaks 16,
   lost at 348), asked at 340 once the line before was keyed to press 3,4 at 363, swaps 3,4 back to break -- the judge lets a swap back
   that breaks garbage (rules.c swapBack) -- and the frame loop refused it as keyed blind (GAMBITSX: asked before the swap went down),
   so the line went on without it and the board was lost at 389. 3e083ca3: refused as keyed blind only for a question posted before the
   swap was keyed (from 330, affd0724 and 3e083ca3 both live at 1000 to 1550: the replay's timing never crosses the two lines so, and
   the 28 games are its test). The saves, logged: 10 of 12 a three of a break line (b6 to b24, 1 to 3 threes before its break) let through as the
   board's save (guard 2) and put down before the break it was pressed for.

   e4426134 (the line in progress is never a flip and back): finish them 28 on base 591 (run 18860; 0 divergences); 56% met its aim (1610
   of 2871), 73% without the 652 chains the garbage made falling on its own; 106 cells and 21.3 blocks a minute; 5 wasted threes, 4 of
   them saves and 1 still waiting for its line at the end. Runners: 6975P-C 24 games, EPYC 4, none lost. Combo_storm 2 of run 18831
   found on 2fbdf162: lost from 15990 at 1000 to 1550, lived from 15978; e4426134 from 15990 lost on the same frames -- at 15990 the game
   already pressed the level the cut decision answered (taken at 15982), so the takeover carries it, and from 15978 both live: the cut
   falls between two takeovers, and the 28 games are its test.

   Finish them's losses of run 18831 found (2fbdf162, at 1000 to 1550): all three survived from 60 frames before the loss at every rate --
   the deaths are the live frame loop's, a decision asked while the line before it is still being keyed. Combo_storm 2 (16063): the line
   in progress 5,5;6,5;5,5 (breaks 20, lost at 235) with 6,5 keyed and not yet pressed, the next decision (15990) took it out as a flip
   and back -- its last swap trades back the pair its first pressed (carryNone=29) -- and every line left was lost within 17 frames.
   Large_garbage 2 (8626): the line in progress of 8594 (ready, lives) taken out the same way at 8598, with 11 others (undo=12); played,
   a level lost at 29. Combo_storm 7 (18087): the decision of 18061, asked at 18033 before the line pressing 5,2 at 18059 was keyed,
   planned 5,2 again; the frame loop refused it as a swap straight back (GAMBITSX) and the line went on on its judged frames, lost at
   18087; the replay's decision, asked on the board with 5,2 made, began at 6,2 and lived. e4426134: the line in progress is never a flip
   and back (decide.c undoesLast) -- a swap of its own that trades back a pair it swapped was judged with the swaps between.

   2fbdf162: finish them 25 on base 591 (run 18831: combo_storm 2 -- 16063, 18086 --, large_garbage 1 -- 8625; 0 divergences); 56%
   met its aim (1597 of 2827), 643 of the rest the garbage's own chains; 107 cells and 21.6 blocks a minute; 10 wasted threes, all
   saves. Its runners: 6975P-C 16 games, 3 lost; EPYC 8, none lost; 8370C 3, none lost. The three made cases (run18831_*).
   Lost games replayed whole from 400 on work: switching's three of run 18783 at 1465 and two of them at 1000, fill's two of run 18801
   at 1465 -- all seven lived past the frame the game died at. A whole replay parts from the game at its first decision (fill combo_storm
   3: 410, the game's entry against the replay's nearest), so it is another game on the same attacks, not the game again: at the
   kinds' loss rate (the last nine runs: large_garbage 7 of 56, combo_storm 5 of 56, factory 3 of 56, endless 0 of 28; by runner, 6975P-C
   36 of 416, EPYC 12 of 147 -- the slower runner no likelier to lose) seven of seven is what a build that lost them plays, and a whole
   replay separates no two builds. The breakpoint -- the latest takeover the losing build dies from at every rate -- does.

   2fbdf162: fill 26 on base 537 (run 18801: combo_storm 1 -- 21297 --, large_garbage 1 -- 20534; 0 divergences); 59.4% met fill's aim
   (1050 of 1767), 135 cells and 23.1 blocks a minute; 14 wasted threes, all saves. Switching's losses of run 18783 found: combo_storm 4
   from 14135-14228 (every line offered lost within 86-90 frames at 14200 -- the board buried), combo_storm 7 from 14871-14890 (the live
   decision judged 8 of its lines, the replay 9: the ninth, a line toward a break, lived), large_garbage 5 from 8967-9225 (12 panels
   under a slab, no break for 110 frames). Every lost game is now replayed whole -- from frame 400, on work at a runner's rate (1465):
   the same moves on any machine every run, so a death the replay keeps is the death to fix, and one it does not is the clock's.

   2fbdf162 (0e3ad894's sources: a let-down is no set-up over the hold while a block on the board is still coming down): switching 25 on
   base 543 (run 18783: combo_storm 2 -- 14322, 14991 --, large_garbage 1 -- 9884; 0 divergences); its fill met its aim on 54% (478 of
   889), its finish them 54% (727 of 1345) -- 70% and 71% without the garbage's own chains; 124 cells and 22.8 blocks a minute; 9 wasted
   threes, all saves. The three made cases (run18783_*), their breakpoints found next.

   b3bf9ff9 (under garbage, the survival search's line judged first) on switching's cases against c987884c, at 1000 to 1550: factory 8
   from 16230 lost by both at every rate; from 16159 lost at 1000 where c987884c lived; large_garbage 6 from 1177 lived at every rate
   (0e3ad894's); large_garbage 5 from 19298 and factory 1 from 16476 as before. Taken out (2fbdf162, 0e3ad894's sources). Switching on
   2fbdf162 next.

   Switching's losses of run 18658 (c987884c), found on gambit-breakpoint.yml at 1000 to 1550: large_garbage 6 lost at 1573, from 1177
   to 1199 -- a second let-down (a level, 2,5) pressed while the first block was still coming down (land=53), ranked over the hold by
   the set-up before the hold (the owner's: hold is dumb), the hold lost 1 frame sooner; held, a break showed at 1219 and the game lived.
   0e3ad894: a let-down is no set-up over the hold while a block on the board is still coming down (with 460e73dd: none let down then)
   -- from 1177 it lives at 1000, 1200, 1465 and 1550; c987884c lost at 1465 and 1550. Factory 8 lost at 16410, from 16159-16230: the
   decision at 16234 ran out of judging time, the survival line among 16 taken out unjudged (j), and a break of 6 played lost at 176
   where the survival line is lost at 226. b3bf9ff9: under garbage the survival search's line is judged before the lines proposed.
   Large_garbage 5 lost at 19418, from 19298: 8 panels under a slab, a coin flip between two ready swaps 130 frames before the end.
   Factory 1 lost at 16536 only from 16476 at 1000.

   37c26c5c (the attack first never puts down a line in progress that meets the list too): finish them 27 on base 591 (run 18725:
   factory 1 -- 9295; 0 divergences); 56% met its aim (1578 of 2807), input spent for nothing 14.2% (15.6%); 105 cells and 21.4 blocks a
   minute; 3 wasted threes, all saves. Fill 26 on base 537 (run 18757: factory 1 -- 15072 --, large_garbage 1 -- 6678); 59.0% met fill's
   aim (1016 of 1722), the mode passed over 513 times (280); 134 cells and 23.2 blocks a minute; 14 wasted threes, all saves. No gain:
   taken out (ef272222's sources again).

   b25cb0da (ef272222's sources): finish them 27 of 27 on base 591 (run 18704: one factory game left no result; 0 divergences); 57% met
   its aim (1568 of 2759) -- 73% without the 617 chains the garbage made falling on its own; 106 cells and 21.4 blocks a minute; 6
   wasted threes, all saves. Input spent on lines not played out 15.6%: the attack first (rank.c, its key) put down 1,559 lines in
   progress, survival's lost-later key 1,743. Next: the attack first never puts down a line in progress that meets the list too
   (37c26c5c).

   9c069760 (the attack first where both lines live, the window's reserve kept): finish them 26 on base 581 (run 18684: factory 1 --
   18797 --, large_garbage 1 -- 20311; 0 divergences); 56% met its aim (1583 of 2837), 107 cells and 21.4 blocks a minute; 7 wasted
   threes, all saves. Lines left on the table 509 decisions (761); no gain: taken out (b25cb0da, ef272222's sources). Finish them's runs
   with the list's break: 57, 57, 58, 57, 56, 56, 56 -- about 57%. Its three-breaks while a slab pops are survival's: 361 of 375 beside a
   hold lost sooner. Next: finish them on base 591, the best build's level on a fresh base.

   c987884c (ef272222's sources): switching 24 on base 543 (run 18658: factory 2 -- 16409, 16535 --, large_garbage 2 -- 1572, 19417;
   0 divergences); its fill met its aim on 50% (453 of 900), its finish them 54% (715 of 1330) -- about 52%; 123 cells and 22.7 blocks a
   minute; 6 wasted threes, all saves. Switching's parts are small (900 and 1,330 attacks): a few points between runs. In finish them's
   1df46e3d run, 761 decisions played a line over one that lives and throws more -- a level or the hold over a combo, both living, among
   them: the attack first stood aside wherever a line lived. Next: the attack first where both live (9c069760).

   bd509ef2 (a combo aim met by the combo with a 2x at most): finish them 26 on base 581 (run 18636: factory 1 -- 12394 --,
   large_garbage 1 -- 15011; 0 divergences); 51% met its aim (1413 of 2783) -- 2x chains 1026 (834 on 1df46e3d): the searches took the
   combo that sets off a 2x for the list's own. Taken out (ef272222's sources again). Next: switching on them.

   2a6d6dd4 (where the list asks a combo, the touch beam's dive toward the nearest four that breaks too): finish them 25 on base 581 (run
   18607: factory 1 -- 1463 --, large_garbage 2 -- 9688, 14795; 0 divergences); 56% met its aim (1516 of 2695), 109 cells and 22.0
   blocks a minute; 5 wasted threes, all saves. No gain on 1df46e3d's 58%: taken out (c6581fef, ef272222's sources). Finish them's share
   by pattern in run 18397: combo_storm 48.7%, factory 57.7%, endless 64.9%, large_garbage 67.4% -- combo_storm's chains 431 of 439 with
   garbage popping. Next: a combo aim met by the combo with a 2x at most, again (bd509ef2) -- a combo a chain's link sends is the list's.

   6f528bde: switching 26 on base 543 (run 18587: combo_storm 2 -- 3987, 20898; 0 divergences); its fill met its aim on 56% (492 of
   885), its finish them 54% (727 of 1343) -- about 55% of its attacks (52% on 44c06d25); 121 cells and 22.2 blocks a minute; 11 wasted
   threes, all saves. Next: where the list asks a combo, the touch beam's dive toward the nearest four that breaks too (2a6d6dd4).

   6f528bde (in the order, fill's chain no combo begins first and finish them's combo that sets off no chain first, of two meeting the
   list alike): finish them 26 on base 581 (run 18544: factory 2 -- 6353, 13519; 0 divergences); 56% met its aim (1549 of 2752), 108
   cells and 21.6 blocks a minute; 1 wasted three, a save. Fill 28 on base 537 (run 18573: 0 divergences); 55.7% met fill's aim (1005
   of 1804) -- against ef272222's 60.5% on the same base -- a combo that set off a chain 209 (149); 132 cells and 22.8 blocks a minute;
   18 wasted threes, 17 of them saves. Both set offense back: taken out, the sources ef272222's again.

   ef272222 (in fill, of the extensions that meet an aim alike, the one sending no combo the list does not ask first -- search/extend.c):
   fill 27 on base 537 (run 18518: large_garbage 1 -- 21123; 0 divergences); 60.5% met fill's aim (1047 of 1730) -- fill past 60%; 134
   cells and 23.1 blocks a minute; 11 wasted threes, all saves. A combo that set off a chain 149 (167 before). Next: the same in the
   order (fill's chain no combo begins first, 45fb24fc) and finish them's combo that sets off no chain first (6f528bde).

   44c06d25 (the list's break three swaps past, again): switching 26 on base 543 (run 18491: factory 1 -- 11034 --, large_garbage 1 --
   4835; 0 divergences); its fill met its aim on 52% (436 of 846; 44% on 3724d692), its finish them 52% (715 of 1378); 122 cells and 22.6
   blocks a minute; 4 wasted threes, all saves. 82 of its attacks were set up by a swap made in the other mode: the rest are each mode's
   own -- finish them's part sends more chains than finish them alone (18% 3x and up), fill's more combos (24%).

   aa0b88a6 (the list's break searched up to four swaps past): finish them 25 on base 581 (run 18453: combo_storm 1 -- 6851 --,
   factory 1 -- 9587 --, large_garbage 1 -- 6683; 0 divergences); 57% met its aim (1532 of 2666), 106 cells and 21.5 blocks a minute;
   12 wasted threes, all saves. Fill 26 on base 537 (run 18477: combo_storm 1 -- 9286 --, large_garbage 1 -- 12050); 58.7% met fill's
   aim (1001 of 1706), 133 cells and 23.0 blocks a minute; 13 wasted threes, all saves. No gain on three swaps past: back to three
   (44c06d25). Next: switching on 44c06d25 (run 18491); in fill, of the extensions that meet an aim alike, the one sending no combo the
   list does not ask first -- the extension kept the one sending the most cells, a combo's among them (ef272222).

   b3a5c3ba (a link on fill's chain falling keeps no landing's reserve either; the log's xd names the order's filters): fill 28 on base
   527 (run 18424: 0 divergences); 59.6% met fill's aim (1049 of 1761), 134 cells and 23.1 blocks a minute; 16 wasted threes, all
   saves. 2x chains 391, 4x chains 305 (229-248 before); the extension played on 1,602 decisions. Fill moves to base 537. Where the hold
   was still played over a kept extension: a wasted three (cut 1) 143, the tower and the perch (33, 34) 156, the reach 23 -- the
   owner's rules, each.

   1df46e3d (the list's break searched up to three swaps past): finish them 27 on base 581 (run 18397: large_garbage 1 -- 15012; 0
   divergences); 58% met its aim (1658 of 2867), 106 cells and 21.6 blocks a minute; 4 wasted threes, all saves. The list's break
   offered on 1,351 decisions, played on 319; where it was not, a line in progress was carried on most. Its three-breaks left: 372, the
   most of them made while a slab pops. Next: up to four swaps past (aa0b88a6).

   af0720c5 (a link on fill's chain falling keeps no next block's reserve): fill 26 on base 527 (run 18380: factory 1 -- 13627 --,
   large_garbage 1 -- 12897; 0 divergences); 57% met fill's aim (1007 of 1756), 133 cells and 23.1 blocks a minute -- fill's most;
   13 wasted threes, all saves. 2x chains 384 (414 before); the extension played on 1,463 decisions. Where the hold was still played
   over a kept extension: the landing's reserve (decide.c spendsLanding, 37) took it out 207 times, and filters the log did not name
   527. Next: the landing's reserve too, and the log names the order's filters (b3a5c3ba).

   23c89727 (the list's break searched a swap or two past): finish them 27 on base 581 (run 18337: factory 1 -- 20350; 0 divergences);
   57% met its aim (1636 of 2888), 109 cells and 21.9 blocks a minute; 10 wasted threes, all saves. The list's break offered on 1,116
   decisions, played on 280. A three that breaks is no attack: each one made a combo is one more the mode asks. Next: up to three swaps
   past (1df46e3d).

   cf85a79f (the list's break one swap past, in fill too; the log's xd): fill 21 on base 527 (run 18315: combo_storm 3 -- 5011, 15918,
   20504 --, factory 2 -- 4360, 20024 --, large_garbage 2 -- 16376, 19382; 0 divergences); 56% met fill's aim (926 of 1650), 130 cells
   and 22.5 blocks a minute; 9 wasted threes, all saves; 2x chains 414. Where the hold was played over a kept extension, the next
   block's reserve (decide.c overspends, the cut numbered 31) took the extension out 531 times in 398 decisions. Next: a link on fill's chain
   falling keeps no next block's reserve (af0720c5).

   3c5c1921 (the break the mode's list asks, a swap past one it does not, offered beside it -- search/break.c, the touch beam): finish
   them 26 on base 581 (run 18297: combo_storm 1 -- 11876 --, factory 1 -- 1452; 0 divergences); 57% met its aim (1550 of 2721), 106
   cells and 21.4 blocks a minute; 8 wasted threes, 7 of them saves; threes that broke garbage 355 (383 before). The list's break
   offered on 825 decisions, played on 168. Next: searched a swap or two past (23c89727).

   3a048a44 (fill's extension never a stall; 85ee0308's survival change): fill 24 on base 527 (run 18283: factory 3 -- 5689, 6785,
   14320 --, large_garbage 1 -- 11767; 0 divergences); 55% met fill's aim (936 of 1696), 130 cells and 22.5 blocks a minute; 10 wasted
   threes, all saves. Extensions played 1,127 times, 2x chains 435 (452-494 before); the hold still played over a kept extension on
   448 decisions, the extension gone from the order on most. Next: the log's xd, what became of each (cf85a79f).

   85ee0308 (the survival line sending an attack the mode does not ask gives way to the survival search's next that sends none and
   lives as long): finish them 26 on base 581 (run 18270: factory 2 -- 773, 16398; 0 divergences); 55% met its aim (1501 of 2732), 106
   cells and 21.2 blocks a minute; 4 wasted threes, all saves. The next swapped in on 1,170 decisions; no gain. Where finish them broke
   garbage by a three or a chain, a combo that breaks was offered on 286 of about 1,900 decisions: the break search ends on the first
   level that breaks. Next: the break the list asks, a swap past one it does not, offered beside it (3c5c1921).

   91b07847 (fill's chain falling, extended into its list, keeps no window reserve): fill 25 on base 527 (run 18258: combo_storm 1 --
   17976 --, large_garbage 2 -- 6750, 9211; 0 divergences); 55% met fill's aim (959 of 1747), 131 cells and 22.6 blocks a minute; 18
   wasted threes, all saves. The reserve no longer took the extension out, and the hold was still played over it on 254 decisions: the
   stall cut (no stalling under garbage) took it out on 129, the reach on 66. Next: fill's extension is never a stall (3a048a44, with
   85ee0308's survival change).

   ac2916d5 (3724d692's moves, the log's xtra): fill 25 on base 527 (run 18248: factory 3 -- 6627, 8744, 18026; 0 divergences); 55% met
   fill's aim (951 of 1734) -- 54% on the same moves in run 18046: a point between runs. 129 cells and 22.3 blocks a minute; 9 wasted
   threes, all saves. An attack fill does not ask, played over a line alike by the list sending none (1614 lines begun): none offered
   527, the clean line dead in its own play 518, within a break's time 240, one living 192, lost a break's time sooner 95 -- survival's,
   each. But with the board's own chain standing at 2, the extension search found and kept a third link on 1,900 decisions, and the
   order played the hold or the line in progress over it on most: the window's reserve took the extension out (fill's chains with the
   window short, decide.c CHAIN_SHORT, on 89% of decisions) about 430 times. Next: the extension of the chain falling into fill's list
   keeps no reserve (91b07847).

   211cda6b (finish them's four that breaks offered whatever moves on the board): finish them 25 on base 581 (run 18196: combo_storm 2
   -- 15874, 19995 --, factory 1 -- 16365; 0 divergences); 56% met its aim (1567 of 2774), 107 cells and 21.5 blocks a minute; 6 wasted
   threes, all saves. Offered as a combo that breaks 837 times, played twice: 95% of those decisions were already playing a combo. The
   threes and chains that break come on boards with no clean four. The four that breaks taken out (c2d8012c). Next: fill on ac2916d5,
   the log's xtra -- an attack the mode does not ask played over a line sending none, and the attack first's reason (run 18248).

   b90d398f (fill offered the nearest three that breaks, at rest -- search/break.c breakNearLine): fill 23 on base 527 (run 18169:
   combo_storm 2 -- 18534, 19717 --, factory 3 -- 1053, 4918, 11723; 0 divergences); 53% met fill's aim, 128 cells and 22.3 blocks a
   minute; 13 wasted threes, all saves. Offered 780 times, played 3: where it was offered a three that breaks was already being played.
   Taken out (15be9b43).

   f9174fef (finish them offered the nearest four that breaks, at rest -- search/break.c breakFourLine): finish them 27 on base 581 (run
   18144: factory 1 -- 19098; 0 divergences); 56% met its aim (1571 of 2819), 108 cells and 21.6 blocks a minute; 8 wasted threes, 7 of
   them saves. Offered 602 times, played once: where it was offered a combo was already being played. Its
   three-breaks (404) and chains came while the board moved, where it was not offered. Next: offered whatever moves on the board
   (211cda6b).

   f86842d0 (3724d692's Gambit, saves counted as wasted threes): switching 28 on base 533 (run 18120: 0 divergences); 27 wasted
   threes, 26 of them the board's save. Its fill met its aim on 44% (415 of 934), its finish them 52% (725 of 1397); 119 cells and 22.1
   blocks a minute. Switching moves to base 543.

   Wasted threes now count the board's saves (the owner: not even saves) -- gambit_summary.js adds them to the count. Counted so, the
   recent runs' wasted threes: 18081 21, 18046 20, 18025 9, 17998 27 (fill's 28/28 on 517), 17958 18, 17916 11; switching's 28/28
   (17639) 13. No mode is done while its run has one.

   dbf5a57f (fill's falling chains extended as wide and deep as the opener's, 80 and 8): fill 25 on base 527 (run 18081: combo_storm 1
   -- 6788 --, factory 2 -- 5781, 12743; 0 divergences); 53% met fill's aim (907 of 1706), 129 cells and 22.3 blocks a minute -- no
   gain on 3724d692's 54%: taken out. Its 2x extras 488, 217 of them the garbage falling on its own.

   3724d692 (the attack first played: the line ahead by the list moved to the front once the order is made, where the attack first
   puts it there): fill 24 on base 527 (run 18046, to 01:40: combo_storm 2 -- 2472, 8072 --, factory 2 -- 9478, 19447; 0 wasted, 0
   divergences); 54% met fill's aim (892 of 1652), 126 cells and 21.9 blocks a minute; the mode passed over 207 times (the first entry,
   all carried). Kept toward 60%. Next: fill's falling chains extended as wide and deep as the opener's (dbf5a57f, run 18081).

   f6f9419f: finish them 27 on base 581 (run 18025, to 01:05: large_garbage 8 -- 17161); 54% met its aim (52%), combo 8 5%, 106 cells and
   21.1 blocks a minute. Its extras' chains: 2x 885 (438 by the garbage falling on its own), 3x 263 (155), 4x 84 (50) -- with every chain
   of its own lines gone it would stand near 69%. Its outKey passes are lines going for an earlier entry later in the line.
   The attack first within half a break's time fails the check of the answers (one lost a break's time sooner than one offered): a board
   within a break's time is survival's. Next, on fill's new base 527: the attack first's line moved to the front once the order is made
   (2a990f49's, again on f6f9419f -- fill's af- passes 131 in run 17958).

   f6f9419f (of two alike by the list, the line sending nothing the mode does not ask first, on the attack first's terms): fill 28 on base
   517 (run 17998, 00:41 to 00:52: 0 wasted, 0 divergences); 52% met fill's aim, 125 cells and 21.7 blocks a minute. Fill done on 517.
   Its 4-combos and up made by a line: 359, of which 320 by decisions that offered no break without a combo -- the search finds none, the
   order does not pass one over. Finish them on 581 next, where the extras are chains.

   e237b434 (the attack first with the reserve key's exceptions): fill 24 on base 517 (run 17958, to 00:30); 51% met fill's aim, 128
   cells and 22.3 blocks a minute -- no gain on 7c660484's 53%: taken out. Fill's extras there: 4-combos 235 and 6-combos 98, 19% of its
   attacks -- without them its 909 asked would be 63%. Next: of two alike by the list, the line that sends nothing the mode does not ask
   first, on the attack first's terms.

   7c660484 (fill's chain over the allowance's reserve, as finish them's combo -- rank.c fillAsks): fill 24 on base 517 (run 17916, to
   00:10: combo_storm 1 -- 3899 --, combo_storm 2, factory 3, large_garbage 7); 53% met fill's aim (51%), 127 cells and 22.1 blocks a
   minute; 3x 29% the most sent, 2x 27%. Kept. Its passes: af- 81, N 41, S 37, I 31, R 24, L 11 (108). Next: the attack first holds a
   line to the reserve with the reserve key's own exceptions (e237b434).

   1d6c819c (the attack first two breaks' time sooner): fill 23 on base 517 (run 17890, to 23:48); 51% met fill's aim, 127 cells and 22.1
   blocks a minute -- no attack gained: taken out. Its passes: L 108 (one of the two lives -- the window's reserve key decides there, and
   finish them's combo goes over the reserve where fill's chain did not), af- 87, N 55, I 40, R 26. Next: fill's chain over the reserve
   as finish them's combo (rank.c fillAsks).

   (the owner: every mode's aim to 60% before every mode to 28.) 1d6c819c: the attack first takes the mode's entry lost up to two
   breaks' time sooner (one before).
   2a990f49 (the attack first's winner moved to the front once the order is made): fill 22 on base 517 (run 17855, to 23:27: combo_storm
   1, 2, 3, factory 3 -- 1403 --, factory 6, large_garbage 5); 52% met fill's aim, 127 cells and 22.0 blocks a minute. A point of attack
   for four games: taken out. The attack first's reasons there: L 82, N 46, I 38, S 23, R 17.

   a9bcacc5 (the attack first a break's time out): fill 26 on base 517 (run 17828, to 22:57: factory 8 -- 13341 --, large_garbage 4 --
   3629); 51% met fill's aim (48%), 127 cells and 22.2 blocks a minute; 3x 29% the most sent, 2x 28% (32%); the mode passed over 382
   times (522). Of those, about 100 where the attack first put the entry first (af-) and the sort played another: the order is no total
   one. Next: that line moved to the front once the order is made.

   0d8abdb9 (the attack first, logged): finish them 25 on base 581 (run 17795, to 22:36: factory 7 -- 1546 --, large_garbage 3 -- 18531
   --, large_garbage 7 -- 13910); 52% met its aim (46-47% before), 109 cells and 21.5 blocks a minute (106-108, 20.5-21.1) -- combo 6 478
   (367), combo 5 166 (103), combo 8 4%, 2x 886 (1056), threes that broke garbage 366 (486). The mode passed over 53 times; the attack
   first let them go mostly within two breaks' time (N) or beside a line that lives (L). Next: within a break's time only.

   0344e92e (the attack first): fill 25 on base 517 (run 17760, to 22:13: combo_storm 5 -- 15263 --, combo_storm 6 -- 19291 --, factory 4
   -- 12871); 48% met fill's aim, 128 cells and 22.2 blocks a minute -- the most yet (afb1d7ca 44%, 124, 21.7); the mode passed over 522
   times (718). Of those, 125 by the panels' key and 54 by the line in progress's with the entry lost no sooner and neither board near:
   the next build logs why the attack first let each go (goalMiss ...:afWHY), its play the same.

   (the owner: attack first, then every mode to 28) -- the next change for attack: THE ATTACK FIRST, rank.c, before the line in progress's
   key: of two whose boards do not live, neither within two breaks' time, the line meeting the mode's earlier entry goes first where its
   board is lost no more than a break's time sooner, its walk charged (lostOf), the window's reserve kept and its window not dead.
   108bda54 (afb1d7ca less b6d4a672): finish them 25 on base 581 (run 17737, to 21:35: combo_storm 7298 and 17274, large_garbage 3026);
   47% met its aim. The control there is 28: the setback is afb1d7ca's fill walk check, which finish them reads in its grown threes.

   9c090a4f on finish them 581, the base's control: 28 (run 17707, to 21:14: 0 wasted, 0 divergences); 47% met its aim, 108 cells and 21.1
   blocks a minute. afb1d7ca's 26 there is a setback for finish them (its two losses each survive taken over a second out). b6d4a672, the
   one change of it finish them reads alone, raised no offense: taken out -- 108bda54, afb1d7ca's fill walk and reach kept, on 581 next.

   afb1d7ca: finish them 26 on base 581 (run 17676, to 21:02: 0 wasted, 0 divergences; combo_storm 2 -- 7000 --, combo_storm 6 --
   2548); 46% met its aim, 106 cells and 20.5 blocks a minute. 9c090a4f, main's, on 581 next: the base's control.

   afb1d7ca: switching 28 on base 523 (run 17639, to 20:49: 0 wasted, 0 divergences); fill's aim 36%, finish them's 46%, 113 cells and
   21.0 blocks a minute (9c090a4f 27 there, 40%, 44%, 118, 21.7). Switching done on 523; finish them on 581 next, then the merge.
   Fill's 17607 loss at 1465: factory 8 loses from 16097, lives from 16080.

   afb1d7ca: fill 27 on base 517 (run 17607, to 20:37: 0 wasted, 0 divergences; factory 8 -- 16197); 44% met fill's aim, 124 cells and
   21.7 blocks a minute (9c090a4f 25 there, 48%, 123, 21.4; the control 23). Kept; switching on 523 next.

   afb1d7ca (a fill walk -- a converted row's link, a three grown to four -- is no walk where the panel it brings lines up three on its
   way, on the cells of the board played from: factory 2 of run 17489 at 20817, the convert line 6,3 6,4 made a plain three at 34 frames
   with panels standing there, its slab still popping above; and a line remade from a short chain held to the reach, which the test's
   answers found one past once the candidates changed).

   Fill's convert lines (propose.c convertLines: a panel waiting beside where a break's converted row lands, a link of the garbage's own
   chain) in run 17489: offered in 3523 of 28148 decisions, played 38 times; dropped mostly as wasting a three (1535) or below the floor
   (962). Replayed on the logged boards of three games, the dropped ones are plain threes (whole chain 0): the walked panel matches the
   panels standing there before the converted row lands -- the proposer's land and the judge's play disagree on when.

   The run's summary reads finish them's list as the decision does (decide.c read: in a list asking combos and no chain, an exact 8 asks 8
   or more and an exact 4 four or more): a 7 or an 11 met the bot's list and the summary called it extra. Finish them re-read: 47% in run
   17192 (8e8c5659), 46% in run 17578 (b6d4a672). A measure, not a gain. Of the eights offered and not played in 17578, 1345 of about 1960
   were lines whose own board was lost, sooner by a second or more.

   b6d4a672: finish them 28 on base 571 (run 17578, 14:59 to 15:09: 0 wasted, 0 divergences); 44% met its aim (combo 8 3%), 108 cells and
   21.0 blocks a minute -- as before (45%, 108, 21.0). Finish them done on 571; kept on the branch, offense flat. Its extras: 2x 1056 (758
   made by the garbage falling on its own), 3x 286, 4x 105.

   b6d4a672 (finish them's rule in the one test: a combo aim is met by the combo with a 2x at most -- rank.c finishCombo said so, but
   rules.c meets, which the break search's breakCat, the plan and extend searches and the entry a line meets read, refused any chain: a
   combo break that set off a 2x ranked below a plain three in the search). Finish them on 571 next.
   Fill's 17489 losses at 1465: factory 7 loses from 7619.

   9c090a4f: switching 27 on base 523 (run 17543, to 14:37: 0 wasted, 0 divergences; large_garbage 1 -- 18330); fill's aim 40%, finish
   them's 44%, 118 cells and 21.7 blocks a minute (114 and 21.0 on 956a1eca). With fill's 25 over its control's 23 on 517 and its offense
   up on every measure, 9c090a4f is merged. Fill's 17489 losses at 1465: combo_storm 7 loses from 8554.

   6c9e3721 on fill 517, the base's control: 23 (run 17520, to 14:24: combo_storm 3 -- 5060 --, 4 -- 13371 --, 6 -- 712 --, factory 3
   -- 20724 --, factory 7 -- 9096); 43% met fill's aim, 115 cells and 20.3 blocks a minute. 517 is a hard base: 9c090a4f's 25 there is
   survival held, and its offense is up on every measure. Switching on 523 next, then the merge.
   Fill's losses of run 17489 on 9c090a4f at 1465: combo_storm 3 loses from 17078, lives from 17060.

   9c090a4f: fill 25 on base 517 (run 17489, to 14:12: 0 wasted, 0 divergences; combo_storm 3 -- 17291 --, combo_storm 7 -- 8731 --,
   factory 7 -- 7888); 48% met fill's aim (41 and 44% before), 123 cells and 21.4 blocks a minute -- 2x 560 (31%), 4-combos 230 (13%),
   4x 204, 5x 104: fewer and bigger attacks, 1.84 rows each (1.62). Offense up; survival 25 as 87992b13 on this base -- 6c9e3721 run on
   517 next, the base's own control.

   9c090a4f (fill's entry, the room taking three at most, is any chain of three or more in the list itself -- the break search's breakCat
   read it as an exact 3x, the rank (fillChain) and the summary as three or more: one list for all three).

   87992b13 (fill: a break making a 2x outside the list ranked with the combo breaks): fill 25 on base 517 (run 17456, to 13:49: 0
   wasted, 0 divergences; combo_storm 1 -- 6961 --, 2 -- 11718 --, 3 -- 19681); 41% met fill's aim, 2x still 35%, 115 cells and 20.3
   blocks a minute. Taken out. The goal keys order lines only where survival is alike; under garbage the survival keys decide almost
   every choice, so a goal key moves little.

   The run's summary now counts fill's aim as the decision does: where the room takes three at most, any chain of three or more meets
   it (rank.c fillChain -- the owner: the enemy full, fill extends its chains); it counted an exact 3x only. Fill's share re-read:
   44% in run 17336 (a9f582cd) and in run 17421 (6c9e3721), where the summary said 30% and 29%. A measure, not a gain.

   6c9e3721: fill 28 on base 507 (run 17421, 13:15 to 13:25: 0 wasted, 0 divergences); 29% (44% re-read) met fill's aim, 4-combos 294
   of 2079, 121 cells and 21.3 blocks a minute -- the 4-combos did not move. Fill done on 507; kept on the branch, offense flat.

   6c9e3721 (fill: of breaks with no chain that survive alike, one whose clear is a combo the list does not ask after one that is none --
   fill's 4-combos were 15% of its attacks, 214 of 313 by its own carried lines; a break pressed as a three sends nothing the mode does
   not ask).

   b64b8fd0: fill 25 on base 507 (run 17390, to 13:03: 0 wasted, 0 divergences; combo_storm 1 -- 18789 --, combo_storm 3 -- 12110 --,
   large_garbage 4 -- 10660); 29% met fill's aim, 121 cells and 21.3 blocks a minute; the window on lines not played out 28.5% (29.9%
   before), the key's own 3388 actions (4753). Offense flat, survival down: taken out.

   b64b8fd0 (offense through the window: a line in progress NEAR_LOSS breaks' time from lost put down for a fresh line, no hold, only
   where that one's board is lost two breaks' time later -- rank.c THE BOARD'S OWN LOSS ended lines costing 4753 actions of 53181 in run
   17336, 9% of the window; the reports read the window as what takes the break and what passes the mode's attack over).

   e63b7d23 (the break that pays never puts down the mode's earlier entry for panels where it is lost no sooner): fill 27 on base 507
   (run 17351: combo_storm 6 -- 13408), 1 wasted three; 30% met fill's aim, 117 cells a minute -- no offense moved. Taken out.
   Offense read on 17336 and 17192: fill's wrong attacks are 2x (712, 346 made by the garbage falling alone), 4-combos (313, 214 by its
   carried lines), 4x (195); finish them's 2x (1015, 516 the garbage's own); of fill's decisions with the board making a 2x alone, 362
   offered a line making it 3x -- every one on a board judged dying, the 3x lost sooner; holds were 32% of decisions, kept over set-ups by
   the window's reserve (k1924), the board played on (k1383) and the line in progress (k1637).

   a9f582cd: fill 28 on base 497 (run 17336, 23:44 to 23:54: 0 wasted, 0 divergences); 30% of attacks met fill's aim, 120 cells and
   21.1 blocks a minute. Fill done on 497. With finish them (561, 8e8c5659) and switching (513, 956a1eca) done, a9f582cd is merged.

   a9f582cd (bd97a6a1's fill chains held to the reserve under garbage with the window under two breaks' walks, again on 956a1eca -- the
   best fill on 497, 27, was on it, and every report since reads the window as what took the break: 45 of 87 boards near 17315's losses
   had one under a full window; and a swap let through as the board's save counts its own line's open threes saves).

   956a1eca: fill 25 on base 497 (run 17315, to 23:33: 0 divergences; combo_storm 3 -- 17311 --, combo_storm 8 -- 15305 --, factory 4
   -- 10065; each turn a carried break, then none, the window at 2 to 18), 1 wasted three; 30% met fill's aim, 119 cells a minute; 58
   swaps straight back not pressed (staleBack), each logged one 13 frames after the swap it would undo. The wasted three (factory 2,
   three at 13532 by 5,2 of the survive line 5,1;5,2;4,1): let through for its payoff (guard=2); the payoff 4,1 then pressed at 13539 as
   the board's save (guard=4) and the chain never came.

   956a1eca: switching 28 on base 513 (run 17299, to 23:17: 0 wasted, 0 divergences); fill's aim 28%, finish them's 43%, 114 cells a
   minute; the input spent for nothing 12%. Switching done on 513; fill next on this build.

   0143ea01's wasted three (switching endless 4, three at 4632 by 4,2 at 4626): judged to make the board's own 2-chain a 3 (own=2/3); run
   on from 4603, the board alone makes its 2-chain at 4685, and with 4,2 at 4745 -- later, and no 3. Between the three's pop and that
   chain the board reads at rest for 3 frames (4687 to 4689: a panel LANDING, which the engine does not count active).

   956a1eca (a35b071c taken out; 0143ea01's save-spoiled three kept; a swap straight back keyed by another answer whose question was
   posted before the swap it undoes is not pressed -- fill factory 1 of run 17263, 7,3 pressed at 398 by one line and again at 408 by the
   next, the board lost at 419. Of that run's 49 swaps straight back, 11 were keyed so, 28 by answers asked after the swap, 10 unknown).

   0143ea01 (a35b071c and a save that spoils a chain our three began counting that three a save): switching 23 on base 513 (run 17273,
   to 22:55: 0 divergences; factory 4/8 -- 1824, 6113, 10533, 16193 --, large_garbage 2890), 1 wasted three. The two runs since a35b071c
   lost 7 factory games, the two before it 1: a35b071c's longer-followed swaps feed the rise's own panels (movedByUs) and the line owing
   a three, not the count alone. Taken out.

   Switching's losses of run 17235 on 8e8c5659 at 1465: combo_storm 2 loses from 5355, lives from 5344; factory 5 lives taken over a
   second out; large_garbage 6 loses from 7162, lives from 7156.

   a35b071c (a swap matched followed on to MOVE_FALL, a clear with several swaps' panels the latest's): fill 25 on base 497 (run 17263, to
   22:31: 0 divergences; factory 1 -- 419, the carried line's loss judged 416 at 389 and 15 at 405 --, factory 4 -- 14464 --, factory 8
   -- 4057, both with the window at 2 to 10), 2 wasted threes; 30% met fill's aim, 119 cells a minute. Its report: of 69 boards near the
   losses searched again, none had a break the live search missed; 26 had one under a full window. The two threes: combo_storm 7, three
   2s at 4404 beginning a 2-chain the break_search 3,2 of 4454 spoiled, let through as the board's save (guard=4) -- now that three
   counts a save, as one whose line the board's save puts down (0143ea01); endless 1, three at 14031 let through (guard=2) for a payoff
   whose line an answer had ended at 14015 (END_HELD), then the next answer taken over it -- not yet fixed.

   Fill's losses of run 17203 on 8e8c5659 at 1465: combo_storm 1 loses from 18464, lives from 18451; large_garbage 8 loses from 5220,
   lives from 5189 -- the takeover from 5189 pressed nearly the same break and came to the same 7-panel board by 5281: the turn is later.

   8e8c5659: switching 25 on base 513 (run 17235, to 22:20: 0 wasted, 0 divergences; combo_storm 2 -- 5534 --, factory 5 -- 1940 --,
   large_garbage 6 -- 7395); 005f9ec2 had 26 on it. Fill's aim 28%, finish them's 43%, 114 cells a minute.

   8e8c5659: fill 26 on base 497 (run 17203, to 22:08: 0 divergences; combo_storm 18595, large_garbage 5773), 1 wasted three; 31% of
   attacks met fill's aim, 120 cells a minute. The wasted three (factory 8, three 2s at 1182): the survive line of 1163 pressed 5,4 at
   1172, a 1 into column 5 (three 1s) and the 2 above it falling into column 4 (three 2s, 7 frames later) -- two threes, as its judging
   said (w3=2). At 1182 the board's save voided the line's commitment (GAMBITCV need=2 made=1), which counts its threes saves; but the
   count had dropped the 1172 swap at its first three and credited the second to the 1056 swap whose panel was also in it. Fix: a swap
   matched is still followed to MOVE_FALL frames after it, a clear with several swaps' panels the latest's.

   Fill's three losses of run 17159 replayed on 005f9ec2 at 1465: large_garbage 6 survives taken over a second out; combo_storm 1 loses
   from 15229 and lives from 15210; factory 5 loses from 11267 and lives from 11248 -- the takeover levelled 5,1 at 11377 and found a
   6-swap survive line at 11427 with the window at 20, where the game levelled 4,1 and found none.

   8e8c5659 (a three of ours open read on the board the decision is judged on -- finish them combo_storm 2 of run 17167): finish them 28
   on base 561 (run 17192, to 21:53: 0 wasted, 0 divergences); 45% of attacks met its aim, combo 8 3%, 108 cells a minute; the input
   spent for nothing 12%. Finish them done on 561; fill and switching next on this build.

   Finish them's wasted three of run 17167 (combo_storm 2, the three of 2s at 15609): the survive line of 15576 (2,1 a four of 3s, then
   1,2 a three of 2s) set up a 2-chain due at 15664 -- the board of 15621 run on alone makes it. The decision of 15621, asked at 15595,
   pressed break_line's 6,1 at 15642, and that swap ends the chain (run on from 15621 with it: no chain). Its log says own=2/2 ownKept=0:
   keepsChain was 0, but cutsShort counts a cut only where the mode asks a chain (finish them asks none) or a three of ours began it
   (chainOurs), and chainOurs was read when the question was posted -- 15595, before the three was made at 15609. The guard then let
   the swap through as the board's save (guard=4, every line judged dying). Fix: the three open is read on the board the decision is
   judged on -- front.c predict plays the count's own rule over the predicted frames.

   005f9ec2: fill 25 on base 497 (run 17159, to 21:02: 0 wasted, 0 divergences; combo_storm 1 -- 15298, the board --, factory 5 --
   11487 --, large_garbage 6 -- 14899, the board); 30% of attacks met fill's aim, 120 cells a minute. Finish them 28 on base 561 (run
   17167, to 21:14), 1 wasted three (above), so not done; 46% met its aim, combo 8 3%, 108 cells a minute.

   005f9ec2 (the line in progress that lives not put down by THE MODE BEFORE THE GUESS for a mode's line that lives -- the owner,
   efficiency: a line begun is pressed to its end unless survival needs another; under garbage a line breaking more aside -- r5207 3766,
   a lineup put down after one swap by rank.c 1312, both alive): switching 26 on base 513 (run 17131, 20:39 to 20:51: 0 wasted, 0
   divergences; factory 7/8 -- 15633 --, large_garbage 7/8 -- 7452); 43a66956 had 25 on it, 249d5c18 23. Fill's aim 27%, finish them's
   44%, 115 cells a minute; the input spent for nothing 14.9%. Kept; fill and finish them next.

   Switching combo_storm 6 of run 17051 on 43a66956, from 17314 (lives) and 17317 (lost at 17455): from 17317, a survive line of 14
   swaps (lost at 512, breaking 32) taken at 17324 with the window at 2, its walks waiting on it; the decisions of 17330 and 17338 cut
   by their question's abort at 16 ms (oy=1, of 99 and 250 given), every candidate unjudged, the line in progress judged to no swap
   (carryDrop=2, n0: not cut, not dead) and put down -- holds and towards after, the window at 0 to 2. One divergence after the
   takeover. In run 17083's games the same drop (carryDrop=2, no cut, n0) came 57 times, every one a hold, most on boards already lost.

   0185f21c (a calm board's question asked up to four reactions ahead, never past half the frames until its stop ends or the next block
   lands -- fill combo_storm 1 of run 17083 from 6951: the hold at 0.5 to 2 times a decision's work, a swap at 4 times; every board of its
   last 400 frames searched again had no break to find): fill 24 on base 497 (run 17115, 19:58 to 20:10: 0 wasted, 0 divergences, 1
   late move, 8 answers the allowance refused; combo_storm 6/8 -- 796, 11655 --, factory 6/8 -- 4927, 11175; three of four with the window
   at 0 to 1); 30% of attacks met fill's aim, 117 cells a minute. Taken out.

   bd97a6a1 (put to the owner, an experiment: under garbage with the window under two breaks' walks, fill's chain lines that break
   nothing and are not the line in progress spend as any line keeping no reserve): fill 27 on base 497 (run 17083, 19:33 to 19:45: 0
   wasted, 0 divergences; combo_storm 7/8 -- 7549, a board loss with the window at 19 or more; factory 8/8); 585 of 1992 attacks met
   fill's aim (29%), 117 cells and 20.5 blocks a minute; the input spent for nothing 13.7%. Taken out: alike.

   gambit.profdata regenerated (49 source commits since a23dd0cb's) and timed against the one kept, the same build at -O3 -march=native,
   on 200 boards of run 17026's games (800 decisions replayed at fixed work): 8.1 and 8.7 s against 8.5 and 8.6 s, the same answers. Kept as
   it was.

   A line digging for a break let through the window's reserve only where it leaves half a break's walk at the next landing, against
   43a66956 at 1000 to 1550: r4819, r5092, r5053, fill factory 1 of run 16648 from 7071 and switching combo_storm 6 of run 17051 from
   17314 alike; r4629 from 4131 lost sooner at every rate (4230 against 4294). Taken out.

   r5207 (live, won, d743633c), the owner's review of 3784: a lineup whose first swap (1,1) clears three 5s in column 1, the page
   calling it a three for nothing. Read off the replay and the judge on the board of 3787 (the decision's own, 43a66956's judge): the
   slab above rests on column 1 (5, 5, 3) and column 6 (8, 1, 5); the three takes column 1's prop away, 3,5 and 2,5 take column 6's (the
   page's "came to nothing"), 2,4 stacks 1, 1 in column 4. The slab done converting at 3911, its bottom row's 1 lands on them at 3920 and
   the three of 1s breaks the rest, a link. Judged without the 1,1 swap: column 1 holds the slab a row too high, nothing broken (made
   chain 2, broke 0; with it chain 3, broke 6; the rest of the line pressed 13 frames later judges the same). A dig, not a waste. The
   churn before it stands: 3748's entry and 3766's lineup each put down after one swap.

   The losses of runs 17026, 17051, 17065 and 17073 made cases (from_run.sh). 43a66956 from four seconds before each loss at 1000 to
   1550: switching factory 8 (8332), factory 6 (20269), combo_storm 6 (17249 to 17328) and combo_storm 2 (8767) lost at every rate;
   the fill and finish them losses and switching factory 7 lived. Breakpoints (find, 1465): combo_storm 2 from 8656 (lives from 8642),
   combo_storm 6 from 17317 (lives from 17314), factories 6 and 8 from no takeover at all. Combo_storm 2 from 8642: a walk toward work at
   8695, a break of 32 found at 8708 (lost at 400), lived. From 8656 the cursor at 2,2: the walk and the break dropped as swaps straight
   back (b1, b2: their first swap the pair 249d5c18 swapped within 60 frames before the takeover -- front.c SWAP_BACK, the owner's no
   flip and back), the hold played, lost at 8742. A takeover from another build's game leaves 43a66956 that build's last swap.

   353d9636 (fill's chain going, its board outliving its end and lost no sooner than two breaks' time, not put down by THE BOARD'S OWN
   LOSS for a line lost later -- 249d5c18's cut lines were lost 100 to 550 frames sooner than the line put over them, a break's time or
   more, so its carve-out never held): fill 27 on base 497 (run 17073, 17:37 to 17:49: 0 wasted, 0 divergences; combo_storm 7/8 --
   5450); 597 of 2019 attacks met fill's aim (30%, against 29% on 249d5c18 and 43a66956), 119 cells and 21.0 blocks a minute. 249d5c18
   on finish them: 26 on base 561 (run 17065, 17:25 to 17:37: 0 wasted; factory 7/8 -- 20489 --, large_garbage 7/8 -- 15009; 46% of
   its attacks met its aims, eights 4%). Both taken out: the offense alike, switching set back (23). Of fill's wrong attacks 447 to 475
   a run are the garbage's own chains falling (no swap's), 204 to 220 a combo that set off a chain after it.

   249d5c18 on switching: 23 on base 513 (run 17051, 17:13 to 17:25: 1 wasted three, 0 divergences; combo_storm 6/8 -- 8989, 17463 --,
   factory 5/8 -- 8331, 13281, 20380); 43a66956 had 25 on it, 38bd97a3 27.

   249d5c18 (fill's line in progress making its chain, the board moving of its own, put down within a break's time only for a line
   lost a break's time later -- rank.c THE BOARD'S OWN LOSS; of run 16648's 70 2x chains an entry line made, 68 came from entries not
   pressed to their last swap): fill 27 on base 497 (run 17026, 16:58 to 17:10: 0 wasted, 0 divergences; factory 7/8 -- 10115, the
   window at 1 to 2 from 25 in the run-up, carries 12). Offense alike: 577 of 2008 attacks met fill's aim (29%), 2x 672 (33%), 119 cells
   and 21.0 blocks a minute; the input spent for nothing 14.4%.

   df1ee1fa (a line whose swap before is keyed waits NOKEY_TRIES for its next pair, as a line owing its three does) against 43a66956
   at 1000 to 1550 on fill factory 1 of run 16648 from 7071 and 7262, switching factory 2 of run 16685 and the live losses: alike in
   every case, at the same frames. Taken out. Fill factory 1, the one loss of runs 16648 and 16685 every rate replays (from 7262; from
   7071 lost at 1200, 1400, 1550): at 7155 an entry breaking 18 in 4 swaps is taken with the window at 5, its first swap keyed to press
   at 7170, its second found no keys at 7171 (the first's pair still swapping); at 7156 a colour shown out of the broken slab comes to a
   clear the plan was made without (revealCleared) and everything planned is dropped -- no swap of the entry pressed, no break found by
   the decisions after (hold lost at 76, then towards and holds with the window at 2 to 5), lost at 7258 to 7323. The replays' log of
   DIVERGED lines is spent (40) in the frames watched before the takeover, so a drop after it is read off the match's counters.

   The live losses taken over ten seconds before them (r4819 6003, r4629 3531, r5092 18688, r4634 1513, r5053 2835) at 900 to 1600:
   c4559764 survived 39 of 40, 43a66956 36 of 40 (r5092 lost at 900, 1200, 1400; r4634 at 900). With the workers' jobs at a quarter of
   the rate (fixed RATE:0.25, the job share breakpoint_tell.py already takes) at 1000 to 1550: both 20 of 20. Run 16648's and 16685's
   losses from a second before at RATE:0.25: fill factory 1 lost at every rate (7323), switching factory 2 at 1000 and 1550 (17466), the
   other four lived. The replays' workers at full rate are not why the deaths live in them: a Gambit taking over ten seconds out lives
   through what the games and the live fights died of.

   1507a41e (the floor's raise refused for its rest only where the board left unraised stands longer) against 43a66956 on the live
   losses at 1000 to 1550: every case alike, at the same frames -- never in play there. Taken out, no run of 28. The live losses' takeovers
   come after the window is spent (r4629 at 4, r4819 at 7, both at 1 within 60 frames): a change to how the window or the material is
   kept cannot show on them.

   7a444a19 (with garbage on the board or on its way, the window's reserve a break's walk, half after the opener before) against
   43a66956 on the live losses at 1000, 1200, 1400 and 1550: r4629 from 4131, r4634 from 1813, r4819 and r5092 alike (lost at the same
   rates and frames); r5053 lost at 1000 and 1400 (3466) where 43a66956 lives at every rate. Taken out, no run of 28. r4634 from 1813:
   c4559764 lives (1000, 1400, 1550) by raising at 2034, its five-row block still queued behind its level lines until 2041; 43a66956's
   board settles, the block drops at 1936 with ten panels under it and the stack's top at 11, and no raise is to be had after.

   The live losses on c4559764 replayed again, the enemy read as the live client reads it (GambitNative opponentOf: the fourth-tallest
   column, and our garbage on its way to it). Breakpoints (find, 1465): r4629 4131, the rest as before. Main (43a66956) at 1000, 1200,
   1400 and 1550: r5053 survived 4/4 (c4559764 0/4); r4819 survived 1000 and 1200 (c4559764 0/4); r5092 survived 1000 and 1400
   (c4559764 1000); r4629 lost 4/4 (4294, 4295; c4559764 survived 1000); r4634 lost 1000 to 1400 at 2112, c4559764 the same, and at
   1550 one replay was still playing 110 minutes on (breakpoint.sh now stops a replay at 900 s and reports it HUNG). r4629 at 4131: the
   window at 4, at 1 from 4216 to the loss, spent from 3728 to 4066 on chains of 2 to 5 (7 to 10 swaps a line); ten rows on their way
   to columns 1 and 6 at eight high, columns 2 to 5 at two to five.

   The live losses on c4559764, told the game's own mode and line at the takeover (breakpoint.lua reads the replay's decisions; before,
   a live case took over told nothing and played a fresh game's opener -- the replays above are void). Breakpoints (find, 1465): r4629
   4071, r4634 1873, r4819 6603, r5053 3435, r5092 19108. Main (43a66956) at 1000/1200/1400/1550: r5092 survived 4/4 (c4559764 1/4),
   r5053 survived 4/4 (c4559764 0/4) -- fixed; r4819 lost 4/4 (6660-6663), r4634 lost 4/4 (2112), r4629 lost 4/4 (4292-4299).

   43a66956 switching on base 523, the games thinking on work (gambit-24 `fixed` 1465, breakpoint_tell.py's build in the real client):
   run 16996, 11:19 to 12:01, cancelled -- not a measure. The client ran frames it never asked Gambit on: large_garbage games ended at
   frames 23893 to 49209 with 2 to 4 bot frames, combo_storm 1 at 847; the garbage games took 13 to 38 minutes. The input is taken out.

   The live losses on c4559764 replayed (breakpoint.lua: a live case presses the raises its game pressed, its garbage turns into the
   colours the replay shows, a swap is read by the way the swapping cell came): r4629 rebuilds to its takeover and c4559764 dies there
   on 4251, the live frame. From the breakpoint find gives (rate 1465): r4629 from 4191, r4634 from 1813, r4819 from 6543, r5053 from
   3435. Main's Gambit (43a66956) from the case takeovers at 1000, 1200, 1400 and 1550: r4629 lost every rate (4251), r4634 lost every
   rate (2112), r4819 lost every rate (6661-6663), r5053 lost three of four (survived 1400) -- none fixed. r4779 (from 1266) and r5154
   (from 1196) both builds survive: those deaths are not there 60 frames before. r4629's turn, 4130: the window at 5, a break lost at
   178 played over a survive line lost at 312 that chains 4 (rank.c 1845, the break first: the two within a break's time).
   Fill's aim share read again (gambit_summary.js: fill=0 aims a three-chain, as decide.c fillList does): 29% (16616), 31% (16773),
   31% (16944), 31% (16884), 30% (16570); 119-121 garbage cells and 21 blocks a minute on every build since 6cdf5c21.

   38bd97a3 (a break waits for the block on its way where it then breaks a row more, landw=): switching 27 on base 513 (run 16923, 10:36 to 10:48: 0 wasted, 7 saves; factory 7/8 -- 8140), fill 23 on base 497 (run 16944, 10:48 to 11:00: 0 wasted, 9 saves; combo_storm 5/8 -- 4654, 10322, 19881 --, factory 7/8 -- 9343 --, large_garbage 7/8 -- 10390), finish them 26 on base 561 (run 16973, 11:00 to 11:12: 0 wasted, 10 saves; combo_storm 7/8 -- 4346 --, factory 7/8 -- 7328); 0 divergences; total 76. The wait judged in 0 to 3 decisions of 270 to 1030 in the combo_storm losses, 17 of 507 in large_garbage 1. Taken out. Tight (the window at 40 or under) already holds every walk of two cells or more.
   9383eacf (of two breaks with the window short, the cheaper by the cell first): switching 25 on base 513 (run 16858, 09:46 to 09:58: 0 wasted, 15 saves; factory 7/8 -- 4312 --, large_garbage 6/8 -- 16638, 19522), fill 27 on base 497 (run 16884, 09:59 to 10:11: 0 wasted, 15 saves; combo_storm 7/8 -- 1582), finish them 25 on base 561 (run 16904, 10:11 to 10:23: 0 wasted, 11 saves; factory 5/8 -- 1433, 10313, 17462); 0 divergences; 115, 119, 109 cells a minute. Taken out. The three modes' totals on one build: 8cb83bca 83 (28 fill, 27 switching, 28 finish), bbce63d5 81, eb4846a3 80, 9383eacf 77.
   bbce63d5 taken out: its offense nothing (121 cells and 21.3 blocks a minute against 119 and 20.9), and fill's two losses on it large_garbage on boards short of panels -- large_garbage 4 of run 16773 at 12 panels (9 matchable) from 9415 with the window at 22 to 54, no raise to be had (the stop after each slab, refill -1/s52), towards to the end. The recent losses split: factory's (12 of 14) with the window at 10 or under in their last three seconds; large_garbage's with the window at 17 to 54 and the board short of panels (10 to 31).
   bbce63d5 (fill's chain break before the break that pays, lost no sooner): fill 26 on base 497 (run 16773, 08:47 to 08:59: 0 wasted, 17 saves; large_garbage 6/8 -- 9772, 9881; 8 of 1998 attacks met fill's aim, 121 cells and 21.3 blocks a minute, against 119 and 20.9 on 43a66956), switching 27 on base 513 (run 16804, 08:59 to 09:11: 0 wasted, 10 saves; factory 7/8 -- 827, the opening; 119 cells a minute), finish them 28 on base 551 (run 16830, 09:11 to 09:23: 0 wasted, 6 saves; 45% of its attacks met its aims, eights 3%; 110 cells a minute); 0 divergences. Finish them moves on to base 561.
   eb4846a3 (a line in progress whose first swap's walk cannot begin within a reaction while the board moves waits for the board, judge.c cut 3, as a pair not there does): fill 27 on base 497 (run 16700, 08:01 to 08:13; factory 7/8 -- 18019), switching 26 on base 513 (run 16717, 08:13 to 08:26; factory 7/8 -- 20570 --, large_garbage 7/8 -- 19250), finish them 27 on base 551 (run 16750, 08:26 to 08:38; large_garbage 7/8 -- 12761); 0 divergences. Gated against 43a66956 from fill factory 1's takeovers: alike, the replay never reaching the entry the live game dropped. The goal answers the two questions put: fill's chain breaks go before the break that pays where they are lost no sooner (fill goes for chains under garbage too, the material floor excepts a break); the games keep the game's own think budget (the wall clock).
   Run 16648's and 16685's losses found on 43a66956: five of six from no takeover at all (taken over a second before the loss, the game lives -- fill factory 8 of run 16648 from 737 to 917, lost live at 797 holding the same line; the games think on the wall clock, the replays on work, on Xeon 6975P-C and EPYC 9V45 alike); fill factory 1 of run 16648 from 7071 to 7125. 8cb83bca against 43a66956 on four takeovers: lived alike. The window as the judge reads it and as the frame loop spends it agree (1 of 5056 lines reached as judged found it short). Fill factory 1 read live: at 7157 an entry breaking 18 in 3 swaps (lost at 341), its first swap 7,4 keyed at 7157 to press at 7170; the decision taken at 7180 carried it cut at its first swap, not there (carryDrop 2, c0, n0), and it was dropped with none of its swaps pressed (GAMBITE 7185, 0 of 3) -- the break never made, the window at 2 to 5 after, the board lost at 7322.
   43a66956 (8cb83bca with the log's chainBy=): fill 25 on base 497 (run 16648, 06:38 to 06:50: 0 wasted, 17 saves, 0 divergences; factory 5/8 -- 796, 7321, 10570 --; 12 of 1917 attacks met fill's aim, 119 cells a minute); switching 25 on base 513 (run 16685, 06:49 to 07:01: 0 wasted, 9 saves; factory 7/8 -- 17464 --, large_garbage 6/8 -- 17467, 20200 --; 116 cells a minute). Cases made. Offense, fill run 16648: of 27742 decisions, 472 played a line chaining under three over a chain line of three or more lost no sooner and breaking no less (chainBy=): rank.c:1243 256 (THE BREAK THAT PAYS -- the owner's material rule: under garbage below the floor, the break spending more panels goes first only a break's time later for each three more), k0 48 (the order placed it below though the two compare the other way), rank.c:1391 32, carriedKept 29, rank.c:1274 28; the chain lines extend 234, lineup 117, survive 41, entry 29.
   8cb83bca (merged to main, ed815836; Pages 5887 deployed) on the other modes: finish them 28 on base 541 (run 16631, 06:13 to 06:25: 0 wasted threes, 10 saves, 0 divergences; 1264 of 2755 attacks met its aims, 46%, its eights 3%; 109 garbage cells a minute); switching 27 on base 513 (run 16626, 06:01 to 06:13: 0 wasted, 9 saves, 0 divergences; factory 7/8 -- 15883 --; fill 0% of its attacks met, finish them 42%; 114 cells a minute). Offense, fill (run 16616): of 2585 lines begun that meet its list, 1499 its first entry, yet 7 of 2086 attacks met it -- 28.8% of the window spent on lines not played out, the most put down by rank.c:1292 (THE BOARD'S OWN LOSS, survival first: 1909 lines, 3981 actions), then held over it (1685), a step not there (965), overspends (924).
   Fill 28 on base 487 (8cb83bca; run 16616, 05:47 to 05:59: 0 wasted threes, 12 saves, 0 divergences; combo_storm 8/8, endless 4/4, factory 8/8, large_garbage 8/8; 7 of 2086 attacks met fill's aim, 118 garbage cells a minute): fill done. Every mode has played 28/28 once: finish them (30f0dc0a, run 16371), switching (13b61a26, run 16526), fill (8cb83bca, run 16616). Merged to main.
   The seven live losses on c4559764 found: none replays -- the rebuild differs from the live game at its first garbage (r4629: frame 614, row 0 col 1, replay 6 ours 4d), on gambit-24's panel-game and on bramp/multi-player alike, so every takeover "survives" a game that never was. Read from the live replays' own decisions (dec, the GAMBITD lines): r4629, r4779, r4819, r5053 and r5154 end with the window at 0 to 4 (the lines before them towards, survives, levels and carries breaking nothing); r4634 (14 panels, window 27) and r5092 (23 panels) on a board too short to break, nothing found. Next: under garbage the line in progress is held to the window's reserve too (decide.c SPENDS) -- the goal: never the next break pushed out of reach.
   Fill factory 5 of run 16601 (lost at 13734) read live: at 13621 a survive line of 15 swaps breaking 12 (a chain of 3) begun with the window at 10, its walks waiting on the window, judged lost at 491; at 13685 the same line, the window at 3, judged lost at 434; at 13704, the window at 1, judged again lost at 32 (two swaps pressed, the board dead in the second) and put down (GAMBITE 13707, END_STEP, 0 of 9 pressed) -- no divergence, the judge's own reading of one line 19 frames apart. Fill factory 3 (15478): levels and their carries from 15354 with the hold lost at 40, nothing breaking.
   Fill 26 on base 487 (d743633c; run 16601, 05:17 to 05:29: 0 wasted threes, 15 saves, 0 divergences; combo_storm 8/8, endless 4/4, factory 6/8 -- 13733, 15477 --, large_garbage 8/8; 7 of 2016 attacks met fill's aim, 121 garbage cells a minute). d743633c: under garbage the break first over a line in progress that breaks none (the goal's first rule), in the rank and at the commitment; the window's waits no longer capped at a fixed frame count (the goal: never a fixed frame count). Merged to main at 5370d348 (6cdf5c21's Gambit). The seven live losses on main's c4559764 (ranmaru-stats 12630bd7: 607 won, 7 lost, 5 unfinished) made cases: r4629, r4634, r4779, r4819, r5053, r5092, r5154.
   Fill 27 on base 487 (6cdf5c21; run 16570, 00:02 to 00:14: 0 wasted threes, 17 saves, 0 divergences; combo_storm 8/8, endless 4/4, factory 7/8 -- 18476 --, large_garbage 8/8). 6cdf5c21 (a line in progress waits for the board where its own swap's clear holds its next pair): live fill combo_storm 4 of run 16551 at 2156 dropped its break of 28 (5,2;6,2;4,2) as its second swap was not there to press, its first swap's clear holding it (carryDrop 2, cut at 1), for a line breaking 8; from 2148 the game lives, from 2156 the takeover tells that decision's line. Gated against 1f4ebcab on 12 takeovers: 37 to 37, alike.
   1f4ebcab against 13b61a26 on 16 takeovers: 34 to 34, alike in every replay. Fill 27 on base 487 (1f4ebcab; run 16551, 22:53 to 23:05: 2 wasted threes, 17 saves, 0 divergences; combo_storm 7/8 -- 2469 --, endless 4/4, factory 8/8, large_garbage 8/8).
   Run 16498's losses found on 13b61a26: combo_storm 5 from 1038 to 1158, factory 6 from 19566 to 19709, large_garbage 4 from 18747 to 18914, large_garbage 8 from 17518, combo_storm 4 from 12664 at 1200 only. 0d9bc7bd against 13b61a26 from those takeovers: 6 to 6, alike in every replay. Combo_storm 5 (lost at 1338) and large_garbage 8 (17704) read live: a break of 4 in 9 swaps carried from 929 to 1197 (kept over a break of 12 by carriedKept, over a survive line lost 71 frames later by the three owed), and a break of 12 in 10 swaps carried from 17322 to 17544 (its break shrinking to 6) -- each pressed as the window let it, its walks waiting on it (judge.c THE BREAK THE WINDOW PAYS FOR LATER), the window from 28 to 4 or 5 when it ended, nothing breaking after it, the board lost; fill factory 4 of run 16481 and switching factory 2 of run 16402 the same. Next: a line's walks wait for the window two seconds at most in all (judge.c WIN_WAIT_MAX).
   Switching 28 on base 503 (13b61a26; run 16526, 21:31 to 21:43: 0 wasted threes, 16 saves, 0 divergences; combo_storm 8/8, endless 4/4, factory 8/8, large_garbage 8/8): switching done. Fill 23 on base 487 (13b61a26; run 16498, 21:19 to 21:31: 0 wasted threes, 6 saves, 0 divergences; combo_storm 6/8 -- 1337, 13083 --, endless 4/4, factory 7/8 -- 19805 --, large_garbage 6/8 -- 17703, 19406): set back from 26. 13b61a26 (a break in progress not put down for a line breaking no more whose board is lost sooner): live fill factory 4 of run 16481 at 2452 put its break in progress (lost at 171) down for a 4-swap break lost at 157 by the walk's charge (k1747), the new line dropped at its first step unpressed (GAMBITE 2464, END_STEP), nothing broken again, lost at 2569. The replay could not play it: the line told at the takeover, its first swap keyed by the frame loop, is not there when the next decision carries it (carryDrop 2, n0) -- 13c59922 carries a told break the window cuts, it does not mend that.
   Run 16481's and 16452's losses found on 0d9bc7bd (watching 600 frames): fill factory 4 from 2438 at every rate, from 2410 it lives; fill combo_storm 5 from no takeover; switching combo_storm 6 from 19716 at every rate. Fill factory 4: live at 2392 a break of 6 in 9 swaps (2,5;2,4;2,3;2,4;2,5;3,1;3,2;3,3;3,4 -- a panel walked along row 2 and back, 132 frames) begun with the window at 23, carried at 2410 and 2438 (found again by the break search from its carried frontier), its walks waiting on the window (13 to 20), the board lost at 2569 before it was done. Taken over at 2410 the break search finds a break of the same 6 in 5 swaps at 2433 (2,5 first; br 1/5/r60/fresh) and the game lives; taken over at 2438 the told line is cut by the window to its first swap, breaks nothing, and nothing is found until an 11-swap break at 2515.
   Fill 26 on base 487 (0d9bc7bd; run 16481, 20:09 to 20:21: 0 wasted threes, 20 saves, 0 divergences; combo_storm 7/8 -- 3309 --, endless 4/4, factory 7/8 -- 2568 --, large_garbage 8/8). Switching 27 on base 503 (0d9bc7bd; run 16452, 19:57 to 20:09: 1 wasted three, 6 saves, 0 divergences; combo_storm 7/8 -- 19800 --, endless 4/4, factory 8/8, large_garbage 8/8). Cases made. The replays' watch made the case's 600 frames (b948622f): switching 16402's factory 2 from 418 and 500, combo_storm 1 from 11400 and factory 1 from 2950 lived on 30f0dc0a at 1465 all the same -- watching, each question has a few ms and the searches grown are not the game's; the gambit-24 games think on the wall clock, the replays on work, so no replay is the game's own decisions.
   The owner: each mode is done at 28/28 once; with all three done, merged to main. Finish them is done (30f0dc0a, run 16371 on base 531); its run on base 541 (run 16434, 19:52) cancelled. 5ab48671 (the last swap of a carried break waiting for the block on its way) against 30f0dc0a on 14 takeovers: 41 to 41 -- the wait never judged (it read the swap's settled frame, not its press: 0d9bc7bd).
   Fill large_garbage 5 of run 16234 from 18322, lived at 1000 and 1200 and lost at 1465 and 1550 by every build: the losing replays are the takeover's. At 1550 the first answer after the takeover (18330) carries the game's line (3,4, nine swaps, breaking 6) as a hold handed its first swap at 18334; the next answer, to the question posted at 18322 and taken at 18332, offers no line in progress (cands break_search:1-w1, survive:1) and its survive line (lost at 247, breaking nothing) replaces the carried one before its first swap (GAMBITE 18332, dropped, 0 of 9 pressed). The board breaks nothing again and is lost at 18654. At 1200 the decision at 18334 carries the game's line (from=18276:break_line) and the game lives. Factory 1 from 2866 (switching, run 16402) is the same kind: the replay drops the line the game was pressing.
   Factory 1 of run 16402, its boards at 3041, 3084 and 3119 answered in the sandbox (workers 0 to 2): the break that lives (5,4 or 7,5, lost at 407) is found at four times a decision's work only -- not by a touch beam twice as wide, a line pool four times the size, or readiness asks given four times their share at one decision's work. The live decisions there: readiness asks cut by their share (rcut 5 of 6, 3 of 6), the break job ended at 45 to 89 ms of 224 to 287, the board full (no raise to be had). The search's reach on a buried, short board is the lever, not the order or the reserve.
   a231f994 (a bigger break lost no sooner never put behind for the window: carriedKept, the cheaper break) against 30f0dc0a on 15 takeovers at 1000 to 1550: 47 to 47, alike in every replay -- no fix. f8df87ae (under garbage with no break offered, a line digging for one passes the window's reserve) against 30f0dc0a on 13: 29 to 29 -- switching factory 1 from 3020 lived at 1550 where 30f0dc0a lost (still lost at 1200 and 1465), fill combo_storm 5 from 12296 lost at 1200 where 30f0dc0a lived -- no fix. Factory 2 from 600 is lost for any line: its boards at 596 and 646 answered in the sandbox at half to four times a decision's work live on none (the best lost at 837 and 937, the hold at 803). Factory 1 from 3020: the replays that live play a toward at 3123 and the break it leaves (5,4) at 3140; the board at 3119 answered in the sandbox finds that break (lost at 407) only at four times the work, towards lost at 113 to 120 below that -- the break search's reach, not the order.
   Switching's losses of run 16402, 90bd9cb3 against 30f0dc0a at 1000 and 1465: alike in every replay, 6 to 6 -- combo_storm 1 lived by both from 11400 and lost from 11545 (11621/11619); factory 1 lived from 2700, lost from 2866 (2886); factory 2 lived from 418, lost from 632 (803). Factory 2 from 632: the window at 5, every line cut by it from 646 (allow 0 to 793), the board lost at 803; live at 418 a break of 6 in 14 swaps spent 34 of 36 actions, where the replay from 418 waited and broke the same 6 in 5 swaps at 509. Live at 348 and 400 the line in progress (breaks 12) was kept over an entry breaking 18 and lost 67 frames later (k1387, the three owed). Combo_storm 1: live at 11376 and 11393 the line in progress breaking 16 kept over lines breaking 20 lost 38 to 53 frames later (k1763 the cheaper break, k1230 carriedKept's window short); its last swap pressed at 11419 broke 16, the replay's at 11429 broke 20, and the replay lived. Factory 1 from 2866 is the takeover's: the replay drops the break the game was pressing (live at 2868, carry 4,4) and dies in 20 frames, where the game lived to 3165; live from 3063 a board of 28 panels under a slab, nothing breaking, lost at 3165.
   Switching 25 on base 503 (30f0dc0a; run 16402, 17:26 to 17:37: 0 wasted threes, 2 saves, 0 divergences; combo_storm 7/8 -- 11614 --, endless 4/4, factory 6/8 -- 802, 3165 --, large_garbage 8/8), against 27 on 90bd9cb3: set back. Cases made; replayed 90bd9cb3 against 30f0dc0a.
   Finish them 28 on base 531 (30f0dc0a; run 16371, 17:13 to 17:25: 0 wasted threes, 9 threes made as the board's save, 0 divergences; combo_storm 8/8, endless 4/4, factory 8/8, large_garbage 8/8). Finish them moves on to base 541. The owner: a three made as the board's save is a wasted three -- reported beside the wasted count from now on (fill 16346: 18; switching 16331: 10; finish 16264: 10).
   Finish factory 6 of run 16264 found again (6d45be5b, the takeover after a swap under way): from 15985 (1000), 16072 (1200), 16050 (1465, 1550); from 15911 every line lost on the frame the board was, 16212. 30f0dc0a against 6d45be5b from 15985, 16050 and 16072 at 1000 to 1550: 30f0dc0a lived from 16072 at 1465 and 1550 and from 16050 at 1550 (the find's takeover at 1550), where 6d45be5b lost; the rest alike. Finish them on base 531 and switching on base 503, run on 30f0dc0a.
   Fill combo_storm 5 of run 16346 found on 30f0dc0a: from 12296 at every rate. From 12024 to 12270 a line breaking 4 carried over lines lost 42 to 120 frames later (162 played on), kept by k1230 (carriedKept, half a break's time), k1722 (the break first) and k1763 (the cheaper break); the board lost on the frame it was judged lost at. 283e35a5 (in danger, a reaction's more puts the line in progress down, read played on) against 30f0dc0a from 12024 to 12296: 15 of 20 each, alike -- taken out (fd2d9590). The board at 12310 answered in the sandbox at up to four times a decision's work: nothing lives, the best lost at 97 to 101. Switching large_garbage 7 of run 16331: the replay from 2539 lived carrying the break begun at 2522 (lost at 584, 350 to 380 played on); live at 2548 put it down for an extend lost at 646 played on -- the switch the judging asked for. Each loss since 6d45be5b is lost for any line from the takeover its build dies from.
   30f0dc0a (every break passes the reserve) gated against 6d45be5b on fill's 28 replays: 20 to 18 -- factory 3 from 13440 (the find's takeover at 1550) and from 13560 at 1550 lived where 6d45be5b lost, the rest alike. Fill 27 on base 487 (30f0dc0a; run 16346, 16:19 to 16:30: 0 wasted threes, 0 divergences; combo_storm 7/8 -- 12406 --, endless 4/4, factory 8/8, large_garbage 8/8). Every mode at 27: each change now runs on all three.
   Factory 3 of run 16234 from 13440 at 1550 on 9fed11d2: a break found every decision from 13681 to 13829 and cut each time by the window's reserve (break_search:1-f1), the board topped and lost at 13845. 6fe4c156 (a break on a board in danger passes the reserve) gated against 6d45be5b on fill's 28 replays: 20 to 18 -- factory 3 from 13440 and from 13560 at 1550 lived where 6d45be5b lost, the rest alike. The owner: the reserve is kept to break with -- a break is pressed when it is there, or once everything has landed, never held back for the window. Every break now passes the reserve, fill's chain that breaks included.
   The let-down is offered after every other line is judged, behind `!clockOut()`: on factory 3's logged boards (13376 to 13658) answered in the sandbox at a decision's own work it was never judged -- only at twice that and more, lost at 119 (hold 92), 128 (128), 93 (65). 9fed11d2 offers it whatever the share. Gated against 6d45be5b on fill's 28 replays: 18 each, every case alike.
   Run 16310's 28 games: 328 lines in progress dropped at a step, 203 of them cut at their next swap as not there to press (carryDrop=2 c0n), nearly every one on a board still moving (casc=1, nothing owed) -- a fall or a clear holding the pair past the press's wait. 1065c53a: such a line waits for the board as a settled line does, offered as carry_wait (cwait=1). Gated against 6d45be5b on fill's losses from seven takeovers at four rates: 18 of 28 each, every case alike; the wait fired once in the 28 (the replays run 33 to 62 decisions). From 13679 the level lines are still cut by the window's reserve (level:8-f7 at 13700, the hold lost at 40). Every change since 6d45be5b plays these 28 replays as it does.
   The let-down put back without 1d186f7a (6b26bb12), gated against 6d45be5b on fill's losses from seven takeovers at 1000 to 1550: 18 of 28 survived by each, every case alike -- factory 3 from 13320, 13440 and 13560 lived at three rates of four, from 13679 at 1200 only; large_garbage 5 from 18202 and 18322 lived at every rate, from 18382 at none. The surviving factory 3 replay from 13440 (1465) walked column 1, the slab's support, down with set-ups at 6,1 and 7,1 and a level at 9,1, keeping 38 panels; live cleared on columns 2-5, 44 panels to 35, and never touched it. Each loss comes back only from a takeover every build dies from; from a little earlier the losing build lives.
   d1f42869 (the break waited for before whichever swap is locked) against 6d45be5b on fill's losses: factory 3 from 13440 lived by both at 1000 to 1465, lost by both at 1550; from 13679 alike; large_garbage 5 from 18382 lost by both at every rate -- no wait fired (cutAdj never /w). The board at 18443 answered again in the sandbox: its two lines cut as a swap not there to press, a toward and a level, stay cut on the board let settle -- the engine refuses those swaps (canSwap) at rest; not a clear holding them. Live at 18400 the break the search found was taken out as a three wasted (break_search:1-w1), the hold lost at 181. Not a fix: no run.
   Fill's losses against 6d45be5b, each change on its own: d3bc965a (the let-down judged to the hard stop and through the reserve) played as 55992827 -- taken out. 08422c43 (under garbage, a break whose first swap's pair a clear holds judged again with the board let settle before it, held and handed on): large_garbage 5 from 18382 lost by both at every rate, factory 3 from 13679 alike, from 13440 lost at 1000 where 6d45be5b lived. Factory 3 from 13440 at 1000 on each build since 6d45be5b: a23dd0cb, c18238a6, 4e1e204b and 90bd9cb3 lived, 1d186f7a (the break search of a doomed decision's own thread) lost at 13675 -- taken out. No fill fix yet: no fill run.
   Fill large_garbage 5 of run 16234 at 1000 on 6d45be5b: taken over at 18366 (after the swap under way) it lived, from 18382 it lost at 18635. Both pressed the line of 18334 (6,5 then 4,4, a chain of two breaking nothing) -- live at 18365 and 18387, the replay four frames later. Live at 18400 the break search found a break (br=1/5), and ten lines -- every breaking one, the survival search's among them -- were cut by the judge as a swap not there to press (cutWhy 2) while the chain's clear was on the board: only the hold left, lost at 181. The replay at 18404 cut one, played the survival search's 8,4;5,5;4,5 (breaking 6, lost at 228) and lived.
   Fill, the worst mode, again. Run 16234's losses found on 6d45be5b with the takeover after a swap under way: large_garbage 5 from 18382 at every rate; factory 3 from 13679 (1000, 1465), 13440 (1550), from no takeover at 1200. Large_garbage 5: from 18268 nothing breaks -- survive, ready and toward lines clear panels and break nothing, 25 panels to 12. Factory 3: the slab on one column (row 11) over a well, columns 2-6 at rows 5 to 9, for 450 frames, the board topped and living on the stop its clears buy; the let-down (propose.c letDownCand) cut by the window's reserve (DROP_FLOOR) each time. 55992827 let a let-down through the reserve with no break offered: against 6d45be5b, large_garbage 5 from 18382 lost by both at every rate, factory 3 from 13679 alike, from 13440 lost at 1000 where 6d45be5b lived -- reverted (6ac5184d). Switching large_garbage 7 of run 16331 (90bd9cb3) from 2539 lived, from 2548 lost at 3238, at 1000.
   Switching 27 on base 503 (90bd9cb3; run 16331, 12:18 to 12:30: 0 wasted threes, 0 divergences; combo_storm 8/8, endless 4/4, factory 8/8, large_garbage 7/8 -- 3198). Factory 2 of run 16310 found on 4e1e204b: from 15853 at 1200 to 1550, from no takeover at 1000. From 15760 to its loss at 15919 nothing but the hold was offered; the break search asked again on its last six boards finds a break on 3 in 250 ms, 5 in 500, all 6 in 1000 -- live, its job on a worker at the idle class found none. On a board nothing lived on, the decision's own thread now gives a quarter of the searches' time to a break search of its own before its survival search, played where the worker's found none (the log's brm=). Replayed against 4e1e204b (1200 to 1550): from 15760 and 15807 lived by both, from 15853 lost by both at 15920 -- the own search found a break at 15894 (brm=1, the worker's a break of 13 swaps), neither offered: lost before it is pressed out, the hold lost at 26. Not a fix: no run.
   Switching 27 on base 503 (4e1e204b; run 16310, 11:50 to 12:02: 1 wasted three, 0 divergences; combo_storm 8/8, endless 4/4, factory 7/8 -- 15919 --, large_garbage 8/8). Swaps straight back: 1 to 4 in 18 of 28 games, every one a new line's first swap 26 to 57 frames after the swap before -- the ones the judge lets through where its line clears or breaks (rules.c swapBack). The wasted three, factory 4 at 10306: the hold lost at 52, a one-swap clear lost at 198, judged the first link of a chain of two done at 135, past the landing at 52; the chain never came. Its waste test passed the three as a link, so the line, the best that wastes nothing, was never asked whether it saves (decide.c isSave weighs a line against that best). A line that clears, the hold lost within DANGER_BREAKS breaks' time and the line a reaction later or alive, is now handed on as the board's save (answer.c): its three, unpaid, is counted a save. The takeover lets the game's own keys press a swap under way and takes over after it (f6a18961): combo_storm 2 of run 16285 from 18922 now lived by a23dd0cb and 4e1e204b alike at 1000 and 1465 (both lost before, two frames late); switching factory 5 of run 16222 from 6298 lost by both at 1000 (6333), lived by both at 1465.
   Combo_storm 2 of run 16285: an 11-swap break breaking 32, carried from 18894 (lost at 463 to 381), at 18986 judged lost at 19 with the walk to its next swap under way (keys planned to press at 18989), and put down as the board's save (commitVoid 2) for a hold lost on the same frame -- its planned press cut, the board lost at 19033. 4e1e204b: a line in progress lost before it is pressed out is put down as the save only for a line that outlives it. Large_garbage 3 of run 16285: from 3533 no line but the hold, a well in columns 2-5 under 11 rows of garbage held up by the edge towers; the break search, asked again for 1000 ms, finds none from 3714. Replays (0.35): a23dd0cb against 4e1e204b -- combo_storm 2 from 18922 lost by both at every rate, from 18950 lived by both at 1000 and lost by both at the rest; large_garbage 3 from 3431 lost by both at 1000, lived by both at the rest; switching factory 5 of run 16222, 6d45be5b against 75ac73fb, from 6094 lived and from 6214 lost by both, from 6274 lost by both at 1465 and 1550 (6333), from 6294 lived by both -- every replay played alike by the two builds. The takeover reproduces neither end: it tells the line in hand, but drops the frame loop's keys at the takeover and keys the told swap from the next true board, two frames after the game pressed it (18925 and 18951 against 18923 and 18949), and the replay's board differs by 18936 (the hold lost at 20 against 68). Run on switching all the same: the two fixes are read from the games' own frames, and no replay plays them otherwise.
   The replay's takeover with a line in hand asked every few frames, judged nothing and dropped the line (live at 18364 the game carried its line and judged 20): the takeover now asks first for the game's next decision's frame (8a3761b5). Run 16234's and 16264's losses, found again with it on 6d45be5b (0.35): finish factory 6 from 15985 (1000), fill large_garbage 5 from 18364 (1000), fill factory 3 from 13560 (1000) and from no takeover (1200), switching factory 5 from 6214 (1465) and from no takeover (1000, 1200) -- every loss comes again. Switching factory 5: from 5695 no line lives (each lost when the next block lands), a 7-row slab converting at 5767 over 13 panels; breaks of 6 bought 200 to 400 frames each; at 6197 and 6218 the break search, 260 ms and cut, found nothing living, at 6234 a break of 10 lost at 249; from 6298 a break of 9, its second swap keyed at 6316 to press at 6329, keyed again at 6327 to 6333, and the board lost at 6334. The wasted three of switching large_garbage 8 (run 16222): the decision at 18960 cut line 848 to its first swap, its rest wasting the three, and the frame loop's commitment to 848, begun with the answer at 18893, passed that answer over and pressed the three at 18975. a23dd0cb: a line in progress cut short or taken out for a three it would waste voids the commitment where that three is not yet made, as one paid after its board is lost does (the log's cwaste=1). Switching 26 on base 503 (a23dd0cb; run 16285, 11:05 to 11:16: 0 wasted threes, 0 divergences; combo_storm 7/8 -- 19032 --, endless 4/4, factory 8/8, large_garbage 7/8 -- 3850). Switching factory 5 of run 16222, the end: the frame loop pressed the line's 4,1 at 6317, its walk's waits planned on to 6329; the question for 6327 counted that swap unpressed (a key of it still planned at 6327, front.c linePressedBy), the line was carried on from 4,1, and 4,1 was pressed again at 6327 -- a swap straight back -- and the board lost at 6334. A swap whose press is planned before the question's frame is now counted pressed, whatever waits trail it.
   Run 16177's losses found on 8dada96d: factory 3 from 12373 at every rate, the others from no takeover. Factory 3 at 12373: the survival search alone on the logged board finds 8,5;3,4, lost at 281 against the hold's 58, in 270k units of work; the game's own survival job, at the idle class on a runner, offered a line lost no later than the level played. 5f5a9c8b (on a board nothing lived on, half the searches' time to a survival search of the decision's own thread, twice the width) against 8dada96d with the replay's workers at full rate: 13 of 20 alike -- taken out. The replay given RATE:SHARE (the workers' jobs at SHARE of the rate, as the idle class gets them): at 0.35, 7 of 24 to 9 (finish factory 8 of run 16097 and factory 1 of run 16122 live at 1000; switching factory 3 and combo_storm 8 alike) -- put back (f0b6b6db). Switching run 16200 on f0b6b6db: 9 games of 28 played (8 lived, large_garbage 8 lost at 16067), the rest lost in the opener with no result -- the survival search's beam was static, one for the process, and the decision's own ran beside the worker's: no run. af29d61a (the worker's not queued on a doomed question): at 0.35, 7 of 24 to 3 against 8dada96d. 6d45be5b (the beam each thread's own, both searching; a check asks every fourth replayed question doomed, ThreadSanitizer finding the race with the old beam): 7 of 24 to 9. Switching 27 on base 503 (6d45be5b; run 16222, 09:54 to 10:06: 1 wasted three, 0 divergences; combo_storm 8/8, endless 4/4, factory 7/8 -- 6333 --, large_garbage 8/8). Every mode at 27: fill run on 6d45be5b, base 487, then finish them.
   Fill 26 on base 487 (6d45be5b; run 16234, 10:06 to 10:18: 0 wasted threes, 0 divergences; combo_storm 8/8, endless 4/4, factory 7/8 -- 13739 --, large_garbage 7/8 -- 18621). Switching factory 5 of run 16222 lost from no takeover (1000 to 1550 at 0.35). The wasted three of switching large_garbage 8: line 848, a break of 6 in 11 swaps, made it at 18975 with its sixth swap (let through as its line's to follow); at 19016 the decision found its payoff after the board's loss (cvoid=1), its last swap refused 20 frames as a three, pressed at 19070 as the save -- a clear, no break. Finish them 27 on base 531 (6d45be5b; run 16264, 10:18 to 10:30: 0 wasted threes, 0 divergences; combo_storm 8/8, endless 4/4, factory 7/8 -- 16215 --, large_garbage 8/8). 6d45be5b over the three: 80 of 84, 1 wasted three. Fill's losses found (0.35): large_garbage 5 from 18322 (1000), 18119 (1200), 18364 (1465, 1550); factory 3 from 13560 at 1000 only.
   Run 16149's losses found on 6a1de10d: factory 4 from 2143 at every rate, combo_storm 8 from 8450 (8504 at 1200), combo_storm 6 from 9221 (1000, 1550), combo_storm 1 from no takeover. Factory 4, combo_storm 6 and 8: a breaking line of 8 to 12 swaps carried 150 to 200 frames took the window from about 20 to 3 to 6, its board lost all the same, then holds to the loss -- every takeover found already drained. 8dada96d: a line that breaks garbage and is lost all the same keeps the reserve as any line (kept where it is lost a break's time later than every line that keeps it). Against 6a1de10d, 1000 to 1550: combo_storm 8 from 8450 lives at every rate (6a1de10d at 1200 only), factory 4 from 2143 at 1200, 1465, 1550 (6a1de10d at none), combo_storm 6 lost alike; finish factory 6 of run 16097 lost alike, finish factory 1 of run 16122 lived alike -- 5 of 20 to 11. Switching 24 on base 503 (8dada96d; run 16177, 08:06 to 08:18: 0 wasted threes, 0 divergences; combo_storm 6/8 -- 1331, 18228 --, endless 4/4, factory 6/8 -- 12436, 14646 --, large_garbage 8/8). Run 16149's losses did not come again; none of these four drained the window (19 to 40 at the loss): each holds a board that dies, nothing living found. Cases made, finds on 8dada96d.
   The doubled lead, replayed against 420b2e57 on five cases at 1000 to 1550: a5ac13c1 asked so only with no break found and no key planned, and a doomed board's hold has both -- 283 ms given nearly every decision, 8 of 20 survived to 9. 6a1de10d asks so wherever the last answer left no line in hand, its hold dies and no line lives: 8 of 20 to 12 -- factory 8 of run 16097 from 13659 lives at 1000 and 1200, factory 1 of run 16122 from 17084 at 1000, 1465 and 1550 (lost at 1200), from 16936 at 1000; factory 4 of run 16064 from 21038 lost at 1550, where 420b2e57 lived; factory 2 of run 16108 alike. Finish them 27 on base 531 (6a1de10d; run 16135: 1 wasted three, 0 divergences; combo_storm 8/8, endless 4/4, factory 8/8, large_garbage 7/8 -- 10349). The wasted three, endless 2: at 14126 a clear of one swap, 1,1, played over a hold lost at 290 -- no danger -- its swap leaving a three the rise made at 14227; the waste filter kept it (cands=clear:1, nothing taken out) though the log's test, after, calls it wasted (w3=0/w), and the guard let it through as its line's to follow (guard=2), a line of one swap that follows nothing. Switching 24 on base 503 (6a1de10d; run 16149, 07:21 to 07:32: 0 wasted threes, 0 divergences; combo_storm 5/8 -- 8689, 9427, 14483 --, endless 4/4, factory 7/8 -- 2409 --, large_garbage 8/8). Cases made; finds on 6a1de10d.
   Run 16122's losses found on 420b2e57: factory 1 from 17084 (1000), 17108 (1200), 17052 (1465), 16936 (1550); factory 6 from 14957 at 1200 only; combo_storm 5 from no takeover. The survival search alone on seven doomed boards (every line lost with the hold, nothing broken): at width 60, 200 ms, one lives; at 400 ms three (factory 2 of run 16108 at 20711 and of run 16097 at 21164 among them, both held to their loss in the game); at width 240, 1600 ms, five. a5ac13c1: where the last answer held a board that dies, found no break and judged no line living, the next question is asked two reactions ahead, not one -- the survival search given twice the time; replayed against 420b2e57 on five cases lost at every rate.
   Finish them 25 on base 531 (420b2e57; run 16122: 0 wasted threes, 0 divergences; combo_storm 7/8 -- 5868 --, endless 4/4, factory 6/8 -- 15256, 17227 --, large_garbage 8/8). Run 16108's factory 2 lost on 96f7b525 from 20553 (1000), 20712 (1200), 20696 (1465, 1550); factory 4 from 6184 (1000) and 6170 (1200) only. Factory 2 from 20696: every line lost with the hold, nothing broken, the window at 38 -- the survival search finds nothing in a decision's time (h9: at 20752 a living line of 10 swaps found at width 480 in 3.2M units of work, some 2.2 s at a runner's rate); the replay from 20680 found a survive line at 20769 (lost later than the hold), then breaks of 6 and 18, and lived. A quota a first swap or a parent in the survival beam finds nothing more on seven such boards.
   96f7b525 against 72205127, 1000 to 1550: factory 3 of run 16097 from 3022 survived at every rate (72205127 lost at 3231 at every rate); factory 6 from 5461 and factory 8 from 13659 played alike. Finish them 26 on base 531 (96f7b525; run 16108: 1 wasted three, 3 saves, 0 divergences; combo_storm 8/8, endless 4/4, factory 6/8 -- 6303, 20841 --, large_garbage 8/8).
   The wasted three, large_garbage 3 at 20311: the entry line decided at 20293 (2,3;1,2;1,1;1,1;2,1;2,1) was judged lost on its way, so handed on with no frames (ats=-) -- the judge had pressed its swaps from 207 frames on, the board settled (pt=207/225/239/252/266) -- and the frame loop pressed them at once, 2,3 at 20293 and 1,2 at 20311 on a board still popping: a three the judge never saw (w3=0), its line put down by the next answer. Of 20358 lines played in the run, 335 went out with no frames though the judge pressed them, 174 of them judged 30 frames or more later than they were pressed. 420b2e57: such a line is handed on with the frames the judge pressed its swaps from. Finish them run on 420b2e57: going; run 16108's two losses made cases.
   Run 16097's losses replayed, 1000 to 1550: factory 3 lost from 3022 at every rate, factory 6 from 5461, factory 8 from 13659 (1000, 1200) and 13765 (1465, 1550), factory 2 from 21248 at 1000 only, combo_storm 5 from no takeover. 0adc95b5 against 72205127 from those takeovers: every case played alike -- the losses are not the change's. Two kinds: the window spent by a breaking line carried 200 frames (factory 3 from 23 to 1 at 3104, factory 6 to 1 at 5474: a break is let past the reserve), then 150 frames at allow=1; and holds with the window there, nothing found (factory 2, 8, combo_storm 5). Factory 3 from 3022: at 3139 and 3152 the hold, lost at 92 and 79, put over a survive line lost at 179 and 166 by NOTHING AMID THE GARBAGE (rank.c, k1557: 87 frames is under a break's time) -- NO HOLDING INTO A LOSS, the key for it, comes after. 96f7b525: that key yields where the other is lost within a break's time and this one NEAR_GAIN frames later or more; replayed against 72205127 on factory 3, 6 and 8.
   Finish them 23 on base 531 (72205127 -- NEVER IDLE never plays a line whose second swap swaps its first straight back; run 16097: 0 wasted threes, 9 saves, 0 divergences; combo_storm 7/8 -- 10881 --, endless 4/4, factory 4/8 -- 3251, 5612, 13838, 21340 --, large_garbage 8/8). Factory 4 and 5, run 16064's losses, survived. Each loss is a long stretch where every line dies (v=dies 300 frames before it). Cases made; finds on 72205127, then 0adc95b5 against it from the takeovers found.
   Finish factory 4 of run 16064, why it was lost: at 21024 the decision was the hold and NEVER IDLE (decide.c DOES_OK, the log's noIdle=1) played in its place a toward line marked to wait, 1,5;1,5;2,5;3,5 -- its second swap the first's flip back (judge.c noops=2). Its first swap was pressed at 21025 and the line never carried (cof=2: a waiting line is not), so the board kept half a flip: row 1 41 where it had 14. On that board no survival line is found (h9, the survival search alone on the logged board: 4x the time, 4x the width, nothing; width 480 and 15x the time finds one); on the board with 14 -- the replay from 21024, which held -- the survival search finds 2,3;2,2;3,1;1,3;5,1;2,1 (live+266) in 200 ms. The replays cannot test the fix: from 21038 the flip is already pressed, from 21024 the losing build already holds.
   The survival beam on a board in stop time: every child holds to the frame the stop ends, so the beam's order falls to garbage, panels and the fewest actions, and a line whose clears come three or four swaps in is cut (the living 1,5;2,3;2,2;3,1;1,3;5,1;2,1 on the 21074 board: rank 200 of 888 at depth 3, 120 kept).
   The replays' first frames, why: at t0 the takeover's tell (breakpoint_tell.py gn_tell) drops whatever the frame loop had planned or asked -- the shadow's question pending on the board as it stands with it (GAMBITF 21038 drops 5, the question for 21046 asked at 21027 aborted) -- and the question asked afresh is answered some 20 frames on (21058, 283 ms of work): every replay holds blind its first 20 frames, where the game had a decision in flight. Next: the tell keeps the question pending at t0 and drops only the shadow's keys.
   The replays' limit: in the shadow (BP_SHADOW, lua/breakpoint.lua watch) Gambit is asked every frame, each question aborting the one before (tjudge's fifth field 1, every candidate unjudged), and after the takeover the frame loop aborts its questions 8 to 20 frames more (finish factory 4 of run 16064 from 21024 and 21038: 21023 to 21046) -- the decision the game made in the frames after t0 is not made in a replay, so a find's boundary is where those aborted frames fall on a deciding moment. Run 16064's factory 4: from 21024 a survive line at 21095 (lost at 312), from 21038 a 13-swap break at 21074, lost at 21141.
   Switching 23 on base 503 (8843b7c5 -- survival first in danger: a line in progress lost within two breaks' time put down for a fresh line lost a break's time later; run 16079: 0 wasted threes, 11 saves, 0 divergences; combo_storm 8/8, factory 3 -- 2766, 7898, 10821, 12493, 13093 --, large_garbage 8/8, endless 4/4), against 26 on 0adc95b5. Four of the five lost to the reach (the search cut by the clock through 30 to 57 decisions with no break): lines in progress put down under factory's garbage. Taken out; Gambit is 0adc95b5's, with the ck= log (4d248c7b).
   4d248c7b (the log's ck=: the key that plays the line in progress over a fresh line lost a break's time later), switching combo_storm 5 from 596, 600 and 602 at 1000 and 1465: lost at 731 to 735, the decision at 604 not made in the replay (holds at 598 and 612, aborted unjudged) -- no ck= caught.
   82a25ce2 (in danger the window's reserve keeps any line lost later than the kept one) against 0adc95b5, 1000 to 1550: every case played alike; taken out. Switching combo_storm 5 in the game (run 16043): at 604 the line in progress, a 1-swap remainder lost at 124, played over a survive line lost at 267 (no rank key logged: the line in progress on top); the window at 12 to 8, the board lost at 734. The takeover from 590 aborted its decision at 598 unjudged (the shadow), so its find boundary is the replay's, not the game's.
   Breakpoints of runs 16043 and 16064 (0adc95b5) at 1000 to 1550: switching combo_storm 5 lost from 530 (1000), 614 (1200), 590 (1465, 1550) -- from 590 the window at 8 at 628, the reserve on, every line but the hold taken out (entry, survive, level; the hold lost at 126, in danger, a line kept only half a break's time later), the hold played to the loss; from 572 a survive line played at 606 with the window at 12 (lost at 267). Finish factory 4 lost from 21038 (21054 at 1550); finish factory 5 and switching factory 3 survived from 60 frames before.
   Finish 26 on base 531 (0adc95b5, run 16064: 0 wasted threes, 5 saves, 0 divergences; combo_storm 8/8, factory 6 -- 10162, 21140 --, large_garbage 8/8, endless 4/4). Swaps refused at the press 33. Both lost to the board. 0adc95b5 (ebfa7ac3's play) on all three: fill 27, switching 26, finish 26 -- 0 wasted threes in each, 31 saves in all. ebfa7ac3's play over seven runs: 28, 27, 27, 27, 27, 26, 26.
   Switching 26 on base 503 (0adc95b5, run 16043: 0 wasted threes, 13 saves, 0 divergences; combo_storm 7 -- 733 --, factory 7 -- 9941 --, large_garbage 8/8, endless 4/4), against 27 on ebfa7ac3 (0adc95b5 plays as ebfa7ac3 does: only the count changed). Swaps refused at the press 43. Combo_storm 5 lost in the opener to the board at 733; factory 3 to the window.
   Fill 27 on base 487 (0adc95b5 -- a three pressed before the board's save ends its line's commitment counted a save when matched; run 16029: 0 wasted threes, 13 saves, 0 divergences; combo_storm 8/8, factory 7 -- 11363 --, large_garbage 8/8, endless 4/4), against 27 and 3 wasted on ebfa7ac3. Swaps refused at the press 55. Factory 2 lost to the window.
   Run 15905's three wasted threes (fill combo_storm 1 at 17220, factory 1 at 8731, large_garbage 1 at 19721): each let through for its own line's payoff (guard 2), the commitment to that line ended for the board's save 3 to 9 frames later (GAMBITCV need=2 made=1) -- before the three's clear was matched and its count opened, so the save it was ended for was never marked on it.
   Run 16011's reach losses replayed at 1465, 3000 and 6000: factory 2 from 15792 lost by 3f7eed3e at all three (at 15852 -- not the search's speed: its own break floor), survived by ebfa7ac3 at all three; from 15400 and factory 3 from 5100 and 5289 survived by both. No loss of ebfa7ac3's comes back in a replay from before its deciding frame.
   Switching 25 on base 503 (3f7eed3e, run 16011: 2 wasted threes, 7 saves, 0 divergences; combo_storm 8/8, factory 5 -- 3795, 5348, 15851 --, large_garbage 8/8, endless 4/4), against 27 on ebfa7ac3. Swaps refused at the press 39. 3f7eed3e on all three: finish 27, fill 26, switching 25 -- 78, against 81 on ebfa7ac3; the breaks the floor holds back are factory's. Taken out; Gambit is ebfa7ac3's.
   Fill 26 on base 487 (3f7eed3e, run 15981: 0 wasted threes, 8 saves, 0 divergences; combo_storm 8/8, factory 6 -- 9304, 18841 --, large_garbage 8/8, endless 4/4), against 27 on ebfa7ac3. Swaps refused at the press 73. Both lost to the board, the window at 24 and 41 or more.
   Finish 27 on base 531 (3f7eed3e -- after the opener a break never takes the window under half a break's walk either; run 15955: 2 wasted threes, 2 saves, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 7 -- 13008 --, endless 4/4), against 27 (9 threes) on ebfa7ac3 and 23 on 27cc5b29. Swaps refused at the press 28. Large_garbage 5 lost to the board, the window at 20 or more, the search cut by the clock in 17 of the last 39 decisions.
   Finish 23 on base 531 (27cc5b29, run 15932: 3 wasted threes, 6 saves, 0 divergences; combo_storm 8/8, factory 4 -- 1602, 4938, 16699, 21011 --, large_garbage 7 -- 16055 --, endless 4/4), against 27 on ebfa7ac3. Swaps refused at the press 18. Four of the five lost to the window. The settle wait in front of a carried line's swap is the margin its judging keeps; without it long lines carried on drain the window. Taken out; Gambit is ebfa7ac3's.
   27cc5b29 (a line in progress judged again waits no settle in front of a swap whose judged frame is still to come) against ebfa7ac3, 1000 to 1550: every case played alike, run 15918's factory 1 from 21515 lost at 21566 and 21575 by both, from 21480 survived by both -- the takeover is not told the game's judged frames for the line it carries, so the path the fix changes is not reached in a replay. Played on finish's 531 on the log's arithmetic of both collapses.
   The collapse of a carried line (finish combo_storm 1, run 15848, 10835 to 10851; finish factory 1, run 15918, 21494 to 21531): the line in progress, judged again with the board still moving, is given a settle wait (judge.c waitTo, the reaction's cooldown) in front of a swap whose judged frame (notBefore) already counts the settle -- the notBefore wait then skipped, the walk begun some 13 frames late; the save swap pressed on the hold's own loss frame (10870; 21558 against 21557), every line lost alike, the hold played and the line ended (GAMBITE 10847, 21525).
   c43e109a (the board's own loss orders two lines only where the sooner is lost within three breaks' time) against ebfa7ac3, 1000 to 1550: every case played alike -- run 15918's factory 1 survived from 21440 by both, lost from 21515 at the same frames (21566, 21575); switching factory 6 from 9200, fill factory 3 at 1000 lost alike; the rest survived by both. Taken out; Gambit is ebfa7ac3's. Of the losses on ebfa7ac3 since run 15848, none is lost in a replay from before its deciding frame: each replay from there survives on ebfa7ac3 itself.
   Run 15918's losses replayed on 96af4c61 and ebfa7ac3, 1000 to 1550: factory 5 lost from 14987 by both (the window at 4), survived from 14700 by both; factory 1 from 21515 lost at 1000, 1465 and 1550 by both. Factory 1 in the game: at 21468 a 13-swap break of 4 cells, lost at 809, put before a break of 30 lost at 606 by the later own loss; at 21531 every line lost at 33 or sooner -- as finish combo_storm 1 at 10835 (882, then 19). Past three breaks' time on both, the later own loss is a guess (lostAlike).
   Finish 26 on base 531 (96af4c61, run 15918: 1 wasted three, 11 saves, 0 divergences; combo_storm 8/8, factory 6 -- 15046, 21574 --, large_garbage 8/8, endless 4/4), against 27 on ebfa7ac3. Swaps refused at the press 32. Factory 5 lost to the window, factory 1 to the board. Taken out again; Gambit is ebfa7ac3's.
   96af4c61 put back (d64908b0, the same sources): two live losses on ebfa7ac3 put the line in progress down for a fresh one, both lost past three breaks' time -- finish combo_storm 1 at 10835 (a 12-swap entry lost at 711 for a 15-swap one at 882, every line lost at 19 sixteen frames later) and switching factory 6 at 9068 and 9160 (409 for 605, 276 for 227 played on 176) -- neither loss comes back in a replay, and 96af4c61 played every replayed case as ebfa7ac3 does. Finish plays it on 531.
   Breakpoints of runs 15905 (fill) and 15848 (finish), ebfa7ac3, at 1000 to 1550: neither loss comes back -- fill combo_storm 3 survived from 11400, 11600 and 11933; finish combo_storm 1 from 10250 and 10810 (from 10500 lost 4 frames after the takeover, at every rate). Finish combo_storm 1 in the game: at 10835 a 15-swap entry judged lost at 882 (the block landing in 35 frames, the window at 18), at 10851 every line, the hold and that entry carried, lost at 19; the decisions between cut by the clock, lost at 10869.
   Fill 27 on base 487 (ebfa7ac3, run 15905: 3 wasted threes, 12 saves, 0 divergences; combo_storm 7 -- 11992 --, factory 8/8, large_garbage 8/8, endless 4/4). Swaps refused at the press 80. Combo_storm 3 lost to the board: last break 11965, then 13 decisions, no break found, the window at 24 or more. ebfa7ac3 so far: fill 28 (477) and 27 (487), finish 27 (531), switching 27 (503).
   96af4c61 (the line in progress not put down for a later loss past three breaks' time on both) against ebfa7ac3, 1000 to 1550: every case played alike (run 15887's factory 6 from 9026 survived by both, from 9200 lost at 9423 to 9425 by both; finish factory 2, switching combo_storm 4, fill factory 3, combo_storm 8 and factory 4 as before); taken out. Gambit is ebfa7ac3's; fill plays it on its fresh base 487.
   Breakpoints of runs 15887 (switching) and 15848 (finish), ebfa7ac3, at 1000 to 1550: switching factory 6 lost from 9200 at every rate, survived from 9178 -- both takeovers hold with the window at 4 for over 100 frames after a 6-cell break; from 9178 the break came at 9293 and the hold outlasted the window's return, from 9200 at 9229 and the board was lost at 9387 first. The window went 20 to 4 on 7-swap breaks from 9026. Finish combo_storm 1 survived from 60 frames before its loss.
   Switching 27 on base 503 (ebfa7ac3, run 15887: 1 wasted three, 3 saves, 0 divergences; combo_storm 8/8, factory 7 -- 9386 --, large_garbage 8/8, endless 4/4). Swaps refused at the press 47. Factory 6 lost to the window, at 5 or fewer through the last 21 decisions. ebfa7ac3 on all three: fill 28 (477), finish 27 (531), switching 27 (503) -- 82.
   Fill 28 on base 477 (ebfa7ac3, run 15865: 1 wasted three, 11 saves, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 8/8, endless 4/4), against 27 on 2eadf940. Swaps refused at the press 62. Fill moves on to base 487.
   Finish 27 on base 531 (ebfa7ac3, run 15848: 1 wasted three, 8 saves, 0 divergences; combo_storm 7 -- 10869 --, factory 8/8, large_garbage 8/8, endless 4/4), against 26 on 2eadf940. Swaps refused at the press 32. Combo_storm 1 lost to the order: a break lost no sooner passed over for the hold, last break 10835. All three at 27: fill and switching on 2eadf940, finish on ebfa7ac3 -- ebfa7ac3 played on fill and switching next.
   ebfa7ac3 (after the opener a line that breaks nothing never takes the window under half a break's walk) against 2eadf940, 1000 to 1550: finish factory 2 (run 15815) from 7630 survived at all four rates (2eadf940 lost at 7849 and 7842 at 1000 and 1465), switching combo_storm 4 (run 15799) from 20200 at all four (2eadf940 lost at 20426 at 1465); run 15731's factory 3 from 5629 lost at 1000 by both, survived at the rest; run 15731's factory 4, 15645's combo_storm 8 and factory 4, 15666's factory 2 from 5400 survived by both.
   Breakpoints of runs 15815 (finish, 2eadf940) and 15799 (switching) at 1000 to 1550: finish factory 2 lost from 7704 (1000, 1200), 7630 (1465), 7672 (1550), survived from 7625 -- the game's 6-swap level at 7626 (breaks nothing, the window at 10, the reserve on under 10 only) carried by the takeover from 7630 to 7658, the window to 2 to 5; from 7625 a survive line found at 7645 (lost at 264) and played. Finish large_garbage 5 survived from 60 frames before its loss. Switching combo_storm 4 lost from 20185 to 20213, survived from 20153 to 20185.
   Finish 26 on base 531 (2eadf940, run 15815: 1 wasted three, 3 saves, 0 divergences; combo_storm 8/8, factory 7 -- 7852 --, large_garbage 7 -- 11916 --, endless 4/4). Swaps refused at the press 20. Factory 2 lost to the window (at 5 or fewer through 20 of the last 28 decisions), large_garbage 5 to the board. 2eadf940 on all three: fill 27, switching 27, finish 26 on its fresh base.
   Switching 27 on base 503 (2eadf940, run 15799: 4 wasted threes, 5 saves, 0 divergences; combo_storm 7 -- 20392 --, factory 8/8, large_garbage 8/8, endless 4/4), as on c786c7bf. Swaps refused at the press 49. Combo_storm 4 lost to the board, as on c786c7bf (12868): last break 20122, then 24 decisions, the search cut by the clock in 5.
   Fill 27 on base 477 (2eadf940, run 15772: 4 wasted threes, 21 saves, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 7 -- 9805 --, endless 4/4), against 26 on ba3f6dd4 and c786c7bf. Swaps refused at the press 53. Large_garbage 6 lost to the board: last break 9573, then 20 decisions, the window at 32 or more. All three at 27 or more: fill 27 (2eadf940), switching 27 and finish 28 on 521 (c786c7bf) -- each change now played on all three.
   2eadf940 (the window's reserve never on a board lost within a break's time) against ba3f6dd4, 1000 to 1550: run 15731's factory 3 from 5629 survived at 1200, 1465 and 1550 (ba3f6dd4 at 1200), lost at 5924 at 1000 by both; run 15756's combo_storm 2 from 1538 lost at 1000, 1200 and 1465 (ba3f6dd4 at 1000 and 1465), factory 4 from 2425 lost at 2579 by both; run 15731's factory 4, 15645's combo_storm 8 and factory 4 survived by both.
   1688e90c (the allowance's reserve yields to a line lost half a break's time later where neither keeps a break's walk) against ba3f6dd4, 1000 to 1550: every case played alike; 1688e90c and 24bfa0a4 taken out. Run 15756's factory 4 from 2425: the takeover's first decisions (2432, 2433, 2445) aborted before anything was judged (the shadow's known garbage stale), then at 2459 the window at 5 and the reserve took the survive line out with the hold lost at 42 -- the replay's own path, not the game's; from 2397 the survive line was played at 2427 with the window at 10.
   24bfa0a4 (a break that empties the window goes first only over a line lost less than half a break's time later) against ba3f6dd4 from the takeovers each loses from, 1000 to 1550: every case played alike (run 15756's factory 4 lost at 2579, combo_storm 2 at 1770 and 1772 at 1000 and 1465; run 15731's factory 3 at 5779 and 5924; run 15731's factory 4, 15645's combo_storm 8 and factory 4 survived by both). Factory 4's break at 2425 is put before the survive line by the allowance's reserve among lines lost alike (rank.c THE ALLOWANCE'S RESERVE: 145 and 226 alike, the carried line's two breaks' time; a line that breaks nothing needs three breaks' walk, a break two), not by rule 2.
   Breakpoints of run 15756 (fill, ba3f6dd4) at 1000 to 1550: factory 4 lost from 2425 at every rate, survived from 2397 -- at 2425 a break lost at 145 (the window 10 to 1) put before a survive line lost at 226 (rank.c 2, the break first unless the other is lost a break's time later); from 2397 the survive line was played, the window came back, a 12-swap break at 2590. Combo_storm 2 lost from 1538 (1465), 1478 (1200), 1654 (1000, 1550): from 1529 a 3-swap survive line found at 1654 (lost at 208), from 1538 a 1-swap clear (lost at 110) -- the search's find.
   Fill 26 on base 477 (ba3f6dd4, run 15756: 1 wasted three, 7 saves, 0 divergences; combo_storm 7 -- 1768 --, factory 7 -- 2572 --, large_garbage 8/8, endless 4/4), against 26 on c786c7bf. Swaps refused at the press 59. Both lost to the window, early: combo_storm 2 -- the opener and fill's first lines took the window from 76 at 192 to 4 at 754 (entries of 6 to 8 swaps, breaks of 5), 2 to 4 from 1570 to the loss under 18 to 23 panels; factory 4 at 2572 (2913 on c786c7bf), the window at 1.
   ba3f6dd4 (the window's reserve keeps a line half a break's time on where the kept one is in danger) against c786c7bf, 1000 to 1550: run 15731's factory 4 from 2734 survived at all four rates (c786c7bf lost at 2915 at each); factory 3 from 5629 survived at 1200, lost at 5924 at 1000 and at 5779 at 1465 and 1550 as c786c7bf; run 15645's combo_storm 8 from 15616 and factory 4 from 3624 survived by both.
   Run 15731's factory 3 in the game itself: at 5629 and 5644 the window at 7 and 9, under half a break's walk, the reserve took the survive line out (cands survive:1-f1), the hold left (lost at 150, 135); the takeover from 5602 judged it at 5645 with the window at 12 (lost at 226 against the hold's 81) and played it. The reserve kept a line only a break's time past the latest kept one.
   Finish 28 on base 521 (c786c7bf, run 15743: 2 wasted threes, 7 saves, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 8/8, endless 4/4). Swaps refused at the press 33. Finish them moves on to base 531. c786c7bf on all three: finish 28, switching 27, fill 26 -- 81.
   27e02852 (the window's floor at a break's walk, not half) against c786c7bf from the takeovers each loses from, 1000 to 1550: every case played as c786c7bf plays it, the same loss frames (run 15731's factory 4 at 2915 and factory 3 at 5779 to 5850; run 15645's combo_storm 8 and factory 4 survived by both) -- the floor decided nothing there; taken out again. Run 15731's factory 4 in the game itself: the 7-swap break line from 2688 carried, the window 22 to 5, no other break found until 2768 (cands break_search:1); the takeover from 2710 found a 4-swap one at 2739.
   Breakpoints of run 15731 (fill, c786c7bf) at 1000 to 1550: factory 3 lost from 5629 at every rate, survived from 5602 -- at 5644 the clock ended the decision with the survive line unjudged (25 candidates unjudged, the hold alone offered), from 5602 it was judged at 5645 (lost at 226) and played; factory 4 lost from 2734 at every rate, survived from 2710 -- from 2710 the takeover broke with 4 swaps at 2739 and kept 6 actions, enough for an 18-cell break at 2891; from 2734 the game's 7-swap break was carried on to 3 actions and held to the loss. Before it the game put down a 10-swap break line at 2408 and a 12-swap one at 2584, two swaps into each.
   Fill 26 on base 477 (c786c7bf, run 15731: 0 wasted threes, 8 saves, 0 divergences; combo_storm 8/8, factory 6 -- 2913, 5841 --, large_garbage 8/8, endless 4/4), against 27 on b96db968. Swaps refused at the press 69. Both losses with the window at 5 or fewer through 11 and 13 decisions: factory 4 lost at 2913 to the window, factory 3 at 5841 to the board.
   Switching 27 on base 503 (c786c7bf -- the board's save ends the commitment to a line whose three is made; run 15713: 2 wasted threes, 10 saves, 0 divergences; combo_storm 7 -- 12868 --, factory 8/8, large_garbage 8/8, endless 4/4), against 23 and 2 wasted on 5fdb94fa. Swaps refused at the press 56. Combo_storm 4 lost to the board: last break 12685, then 24 decisions, no break found, the window at 6 or more.
   c786c7bf (the board's save ends the commitment to a line whose three is made: the line in progress, or the hold, lost within two breaks' time and the answer's line a break's time later) against 5fdb94fa from 60 frames before each loss, 1000 to 1550: run 15696's combo_storm 8, factory 1, 5 and 6 and run 15666's factory 2, 3 and 5 survived by both -- the takeover begins with no commitment, so the lock that lost them does not come back; large_garbage 5 lost by both at 17240.
   Switching 23 on base 503 (5fdb94fa -- after the opener, the window's reserve only under half a break's walk; run 15696: 2 wasted threes, 0 divergences; combo_storm 7 -- 2422 --, factory 5 -- 5512, 8632, 19091 --, large_garbage 7 -- 17239 --, endless 4/4). Swaps refused at the press 37. No three refused or save forgone in the last 900 frames of any loss. Over runs 15645, 15666 and 15696, seven of the fourteen losses had answers passed over for a line committed to its made three (front.c COMMIT_FOR): combo_storm 8 here, line 121 committed at 2328, the answers at 2341 to 2420 (the hold dying in 26 frames at 2397, the answer's line judged lost at 435) passed over, lost at 2422; factory 1 (line 446, 8489 to 8616), factory 5 (line 1022, 18995 to 19078); run 15666 factory 2, 3 and 5; run 15645 factory 3.
   5fdb94fa (after the opener, the window's reserve only where the allowance is under half a break's walk) at 1000 to 1550: survives run 15645's combo_storm 8 from 15616 and factory 4 from 3624 at all four rates (6d39fb65 factory 4 at three); run 15666's five factory losses survived from 600 frames before by 735658b4, 6d39fb65 and 5fdb94fa alike.
   Switching 23 on base 503 (6d39fb65 -- the window keeps a break's walk all game, for lines that break nothing; run 15666: 1 wasted three, 0 divergences; combo_storm 8/8, factory 3 -- 6014, 6561, 9691, 15925, 17159 --, large_garbage 8/8, endless 4/4). Swaps refused at the press 54. The reserve took lines out in two of every three factory decisions (DROP_FLOOR in 234 of factory 2's 307, the hold played in 97 of them), the window at 13 to 22: factory 2 held from 5608 to 5639 on a stack at the top, every line but the hold taken out.
   Breakpoints of run 15645 (735658b4) at 1000 to 1550: combo_storm 7 lost from 2127 at every rate, survived from 2093; combo_storm 8 from 15616; factory 4 from 3624; factory 3 survives from 60 frames before its loss. 6d39fb65 (the window keeps a break's walk all game, for lines that break nothing) survives combo_storm 8 from 15616 at all four rates, factory 4 from 3624 at 1000, 1200 and 1550 (lost at 4083 at 1465); combo_storm 7 from 2127 lost on both (6d39fb65 at 2349), from 1239 survived on both.
   Switching 24 on base 503 (735658b4 -- the guard presses the decision's save; run 15645: 1 wasted three, 0 divergences; combo_storm 6 -- 2490, 15682 --, factory 6 -- 3924, 6853 --, large_garbage 8/8, endless 4/4). Swaps refused at the press 37. Combo_storm 7 and 8 lost to the window (allowance 0 to 5 through the last 21 and 3 decisions); factory 3 and 4 to the board. Breakpoints of run 15623 (7467fef9): 735658b4 survives combo_storm 2 at 1200, 1465 and 1550; factory 2 lost on both.
   Switching 26 on base 503 (7467fef9 -- a line in progress, and the window's floor, give way to half a break's time; run 15623: 0 wasted threes, 0 saves, 0 divergences; combo_storm 7 -- 15076 --, factory 7 -- 10403 --, large_garbage 8/8, endless 4/4). Swaps refused at the press 93. Breakpoints of run 15614 (f84dbb38): factory 2 lost from 18402 at every rate -- at 18388 the window's floor kept the hold (lost at 183) over an entry lost at 267, at 18402 the line in progress (191) over that entry (253); combo_storm 1 lost from 16082 (1000, 1465, 1550) and 16114 (1200). 7467fef9 survives combo_storm 1 from 16082 at all four rates; factory 2 from 18402 lost on both.
   Switching 26 on base 503 (f84dbb38 -- the opener keeps a break's walk in the window, for lines that break nothing; a three the board is lost without in 120 frames its save; run 15614: 0 wasted threes, 2 saves, 0 divergences; combo_storm 7 -- 16364 --, factory 7 -- 18592 --, large_garbage 8/8, endless 4/4). Swaps refused at the press 70. Before it: 407dfde6 (the window kept all game, breaks too) switching 17, factory 1/8 (run 15591); b96db968 (the 120-frame save) fill 27 (run 15527, 0 wasted, 2 saves), switching 25 (run 15544), finish 27 on 521 (run 15569, 0 wasted, 2 saves); 2b8b8219 (danger saves, commitment let go) switching 25 with 3 wasted (run 15466), fill 27 (run 15509); 4327c4d4 fill 26, switching 24, finish 25 on 521 (runs 15409, 15435, 15452).
   90687f7d (no line kept as the board's save whose three spoils its chain) on all three: fill 25 on 477 (run 15343: combo_storm 7 -- 7483 --, factory 6 -- 2752, 19601 --, large_garbage 8/8, endless 4/4; 0 wasted, 1 save; refused 103, 65 spoiling), switching 26 on 503 (run 15366: combo_storm 8/8, factory 8/8, large_garbage 6 -- 13427, 20040 --, endless 4/4; 1 wasted), finish 24 on 521 (run 15396: combo_storm 7 -- 9329 --, factory 6 -- 13343, 18823 --, large_garbage 7 -- 4143 --, endless 4/4; 0 wasted) -- 75, one wasted three, 0 divergences; against 71 and 0 on 96c2187a, 78 and 4 on 0bc25809. Fill's refusals for spoiling the chain unchanged (65).
   96c2187a (the guard's look back to the line's next swap; a three the board needs its save) on all three: finish 26 on base 521 (run 15274: combo_storm 7 -- 6985 --, factory 8/8, large_garbage 7 -- 13477 --, endless 4/4; 1 save), fill 20 on 477 (run 15284: combo_storm 3 -- 764, 7644, 8651, 11970, 20683 --, factory 5 -- 3424, 17300, 19415 --, large_garbage 8/8, endless 4/4; swaps refused at the press 100, 66 spoiling the board's own chain), switching 25 on 503 (run 15315: combo_storm 6 -- 4904, 14288 --, factory 7 -- 9010 --, large_garbage 8/8, endless 4/4; 1 save) -- 71, 0 wasted threes in any, 0 divergences; against 78 and 4 wasted on 0bc25809. Fill's refusals for spoiling the board's chain 19 on e7889eca, 57 and 66 since a line whose three pays nothing is kept as the board's save: such a line whose three cuts the chain short is kept, and the guard refuses its three.
   0bc25809's wasted threes, finish combo_storm 4's at 6654 and switching endless 2's at 5959: each let through at the press on its line's swaps two and more on (planFollows, the whole look), the line put down before they came -- finish's a premise swap of line 349, ended at 6647, paid on the chain line 351 was to make 173 frames on, line 351 put down at 6779. With a three the board needs let through as its save, the guard's look goes back to the line's next swap.
   Breakpoints of run 15241 (fill, 0bc25809) at 1000 to 1550: every loss reproduces -- factory 7 from 12366, factory 6 from 21359 to 21407, factory 3 from 8379 to 8496, combo_storm 6 from 12860, combo_storm 5 from 5464 to 5556. Factory 7: from 12343 the takeover carried the line in progress (3,1 at 12366) and its break search found a break at 12439; the game put that line down at 12366 for a level judged 124 frames to the carry's 65, and no break was found again. Combo_storm 6: from 12838 a survive line breaking one block found at 12862; from 12860 none found, the board held to its loss.
   Switching 27 on base 503 (0bc25809, run 15254: 1 wasted three, 2 saves, 0 divergences; combo_storm 7 -- 10662 --, factory 8/8, large_garbage 8/8, endless 4/4). Swaps refused at the press 53.
   Fill 23 on base 477 (0bc25809, run 15241: 2 wasted threes, 1 save, 0 divergences; combo_storm 6 -- 5735, 12979 --, factory 5 -- 8558, 12486, 21526 --, large_garbage 8/8, endless 4/4). Swaps refused at the press 93.
   Finish 28 on base 511 (0bc25809, run 15223 -- a three the board needs not to die let through, counted a save: 1 wasted three, 1 save, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 8/8, endless 4/4), against 21 on 92614939 and 25 on e7889eca. Swaps refused at the press 35. 0bc25809 on all three: finish 28, fill 23, switching 27 -- 78; four wasted threes, four saves.
   Fill 25 on base 477 (ca3a9990 -- a three of a line judged late with no frames handed on is not paid, on e7889eca's Gambit, run 15199: 1 wasted three, 0 divergences; combo_storm 7 -- 13085 --, factory 7 -- 20521 --, large_garbage 7 -- 421 --, endless 4/4), against 28 and 4 wasted on e7889eca. Swaps refused at the press 49. The wasted three factory 3's at 1949: a break search line's second swap, let through on its later swaps (planFollows), the line put down.
   Finish 21 on base 511 (92614939 -- 5898fa78's Gambit, run 15177: 1 wasted three, 0 divergences; combo_storm 6 -- 17134, 18482 --, factory 4 -- 766, 5623, 6332, 17727 --, large_garbage 7 -- 7775 --, endless 4/4), against 25 on e7889eca. Swaps refused at the press 22. 5898fa78 on all three: fill 23, switching 26, finish 21 -- 70, against 78 on e7889eca (four wasted threes there). Taken out; Gambit is e7889eca's again.
   Switching 26 on base 503 (92614939 -- 5898fa78's Gambit, run 15148: 0 wasted threes, 0 divergences; combo_storm 7 -- 7501 --, factory 7 -- 6940 --, large_garbage 8/8, endless 4/4), against 25 on e7889eca. Swaps refused at the press 32.
   Fill 25 on base 477 (90272669, run 15134 -- the commitment ends where the line played outlives the line in progress: 5 wasted threes, 0 divergences; combo_storm 6 -- 1071, 11521 --, factory 8/8, large_garbage 7 -- 6112 --, endless 4/4), against 23 and 0 wasted on 5898fa78. Swaps refused at the press 57. A commitment let go with its three made leaves the three unpaid -- taken out again.
   Breakpoints of run 15110 (fill, 5898fa78) at 1000 to 1550: factory 5 lost from 9224 at every rate, survived from 9215 -- at 9224 a toward line of five swaps played over the hold for a board lost one frame later (68 against 67); from 9215 the takeover played a level and its break search found a break at 9250. Combo_storm 5 from 20811 (1000) to 21181 (1465, 1550), the board on 14 panels. Combo_storm 4, factory 3 and factory 7 survive from 60 frames before their loss. Combo_storm 4 live: line 823's three made, every answer from 15006 on finding it paid too late (cvoid) with a break that lived to 400 frames and more -- each passed over for the commitment, line 823 pressed on to the loss at 15062. Factory 3 live: a toward line's three, the board's save, refused at 9262 (no payoff), lost at 9272; the takeover found a break at 9243.
   Fill 23 on base 477 (5898fa78, run 15110 -- a line the clock stopped the judge on pressed on the judge's frames, the guard's whole look back: 0 wasted threes, 0 divergences; combo_storm 6 -- 15062, 21350 --, factory 5 -- 9272, 9334, 13043 --, large_garbage 8/8, endless 4/4), against 28 and 4 wasted on e7889eca. Swaps refused at the press 56.
   Fill 23 on base 477 (b401d61d, run 15096 -- the guard plays the line past its next swap only for a three the board needs: 0 wasted threes, 0 divergences; combo_storm 6 -- 10162, 21009 --, factory 6 -- 2575, 5096 --, large_garbage 7 -- 6964 --, endless 4/4), against 28 and 4 wasted on e7889eca. Swaps refused at the press 70 against 51. Taken out again. Run 15083's combo_storm 8 line 572: judged with the clock stopped (late), its swaps begun at 90, 223, 258 and 276 frames on, the search's word giving no frames -- handed to the frame loop with none, each swap pressed as soon as it could be (10430, 10452, 10478, 10531), the chain it was judged for never made. Breakpoints of run 15053 (finish, e7889eca) at 1000 to 1550: factory 2 lost from 11860 at every rate, survived from 11842 -- the swap at 11847 pressed two frames earlier than the takeover pressed it; large_garbage 5 from 10125 (1000) to 10597 (1465, 1550), the board on 9 to 19 panels under garbage popping for 350 frames; factory 6 survives from 60 frames before.
   Fill 28 on base 477 (e7889eca, run 15083: 4 wasted threes, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 8/8, endless 4/4), against 26 and 0 wasted on 079a05da. Swaps refused at the press 51. Three of the wasted threes combo_storm 8's (10436, 10458, 10484): line 572, an extend whose judging found no break, chain or four, its threes at 10430 and 10478 let through on its later swaps (planFollows, save 0) -- the line's last two swaps the same pair, the chain they were played for never made.
   Finish 25 on base 511 (e7889eca, run 15053: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 6 -- 4516, 11980 --, large_garbage 7 -- 11006 --, endless 4/4), against 25 and 1 wasted on 079a05da. Swaps refused at the press 22. Breakpoints of run 15027 (switching, e7889eca) at 1000 to 1550: combo_storm 7 lost from 15780 at every rate, survived from 15754 -- from 15754 the break search found a break by 15795 (nearest, two blocks), from 15780 none; factory 1 from 8475 (1000, 1200) and 8488 (1465, 1550) -- the window's allowance at 3 from 8363 to the loss, 73 actions spent from 7971 on breaks and an entry line, none coming back before 8571; factory 3 survives from 60 frames before.
   Switching 25 on base 503 (e7889eca, run 15027 -- the guard keys every swap of the line due within its look: 0 wasted threes, 0 divergences; combo_storm 7 -- 15843 --, factory 6 -- 5178, 8584 --, large_garbage 8/8, endless 4/4), against 25 and 1 wasted on e6384485. Swaps refused at the press 38 against 51.
   Breakpoints of run 15009 (switching, e6384485) at 1000, 1200, 1465 and 1550: factory 7 lost from 9169 at every rate, survived from 9152; combo_storm 1 from 13843 (1465, 1550) and 13859 (1000), survived from 13809; large_garbage 8 survives from 60 frames before its loss. Factory 7 at 9204: the break line's first swap, its three the board's save (without it lost at 9228, with it at 9276), refused at the press -- the guard played the line one swap past the plan's keys and its break came two swaps on. e7889eca (every swap of the line due within LINE_LOOK keyed) survives factory 7 from 9169 at all four rates; combo_storm 1 from 13843 as e6384485 does.
   Switching 17 on base 503 (8ee89763, run 15015 -- no three of a line found paid too late let through: 0 wasted threes, 0 divergences; combo_storm 4 -- 749, 4985, 7376, 20685 --, factory 4 -- 2397, 5470, 7233, 19142 --, large_garbage 5 -- 7515, 15533, 17271 --, endless 4/4), against 25 on e6384485. Swaps refused at the press 72 against 51. A swap planned before the answer that ends its line is the premise that answer was judged on: refused, the answer's line is judged on a board that never was. Taken out again.
   Switching 25 on base 503 (e6384485, run 15009 -- a swap cutting another line's chain never let through: 1 wasted three, 0 divergences; combo_storm 7 -- 13978 --, factory 7 -- 9228 --, large_garbage 7 -- 13374 --, endless 4/4), against 25 on 079a05da. Swaps refused at the press 51. The wasted three factory 3's at 6610: the answer taken at 6604 found line 336 paid too late (cvoid) and put it down for line 340, a break that pays nothing by chain or four; line 336's next swap, its keys planned at 6587, was pressed at 6604 and let through on line 340's payoff to come (planFollows), which never came.
   Switching 25 on base 503 (079a05da, run 14982: 1 wasted three, 0 divergences; combo_storm 6 -- 11439, 18109 --, factory 7 -- 19437 --, large_garbage 8/8, endless 4/4), against 24 on 4c033a2f. Swaps refused at the press 49. 079a05da on all three: finish 25, fill 26, switching 25 -- 76, against 71 on 87e5ffe2 and 73 on 32289ad6; two wasted threes. Switching's, factory 4's at 426: line 10's swap at 420 began its chain; the answer after it (line 11) cut that chain short at 438 and the guard let it through as a swap its own line pays (a04cf442) -- the three was line 10's, which no break of line 11 pays.
   Fill 26 on base 477 (079a05da, run 14965: 0 wasted threes, 0 divergences; combo_storm 7 -- 20937 --, factory 7 -- 6647 --, large_garbage 8/8, endless 4/4), against 25 on 87e5ffe2. Swaps refused at the press 70.
   Finish 25 on base 511 (079a05da, run 14948 -- the hold collects the moves only for a window short of a break's walk: 1 wasted three, 0 divergences; combo_storm 6 -- 3807, 6191 --, factory 7 -- 3320 --, large_garbage 8/8, endless 4/4), against 22 on 4c033a2f. Swaps refused at the press 29. The wasted three combo_storm 8's at 15543: a survive line's first three let through at 15531 for the chain its last swap makes; that swap refused at 15563 as a three of its own (why 3, save 2) -- on the board its question was asked on the guard passes it (offline, wastedSwap 0): colours shown since changed what it makes.
   Finish 22 on base 511 (4c033a2f, run 14929: 0 wasted threes, 0 divergences; combo_storm 5 -- 7845, 8008, 11453 --, factory 5 -- 3467, 4667, 8126 --, large_garbage 8/8, endless 4/4), against 24 on 87e5ffe2. Swaps refused at the press 18. The hold collects the moves decided 31 to 51 of each finish factory loss's decisions -- a line short of three breaks' walks at the next need is most lines under garbage; narrowed to a line leaving less than one break's walk.
   Switching 24 on base 503 (4c033a2f, run 14909 -- the hold collects the moves: 0 wasted threes, 0 divergences; combo_storm 5 -- 771, 1284, 7203 --, factory 7 -- 5515 --, large_garbage 8/8, endless 4/4), against 22 on 87e5ffe2. Swaps refused at the press 38. Combo_storm 3 and 7, lost at 771 and 1284: the window's allowance spent to 8 and 7 by the opener's and the first breaks' lines, then every line cut for its walk while the board went down.
   Fill factory 6 (run 14802, af6c8651), lost at 2092: the line in progress that broke nothing (broke=0, lost at 222 beside the hold's 157) carried at 1868-1900 on the board played on (rank.c 'the board played on', 403 against 157), the window's allowance taken from 5 to 2; held from 1914, every line cut for its walk (judge.c cutWhy 1) with the allowance at 2 for over 100 frames, the board from 104 frames from its loss to 2.
   Breakpoints of runs 14871 (switching) and 14891 (finish), 87e5ffe2, at 1000, 1465 and 1550: lost at 1000 only -- switching combo_storm 3 from 10366, factory 4 from 9917; finish combo_storm 4 from 20330, combo_storm 8 from 7912, large_garbage 2 from 11422 -- switching factory 6 from 17691 (1000) and 17764 (1465); the other four survive from 60 frames before their loss at every rate. Switching factory 1 at 11909, replayed with 100 times the work: no break -- three rows of garbage converting, the colours under them not shown, the next block landing on them. The live runners (Xeon 6975P-C, 4 threads): gambit's thread 60% busy, each of the four workers about 25%, 36% of the machine idle.
   Finish 24 on base 511 (87e5ffe2, run 14891: 0 wasted threes, 0 divergences; combo_storm 5 -- 2238, 8113, 20487 --, factory 8/8, large_garbage 7 -- 11481 --, endless 4/4), against 26 on c53f97c4. 87e5ffe2 on all three: finish 24, fill 25, switching 22 -- 71, no wasted three in any; 32289ad6's 73.
   Switching 22 on base 503 (87e5ffe2, run 14871: 0 wasted threes, 0 divergences; combo_storm 6 -- 10559, 11210 --, factory 4 -- 10104, 12157, 13167, 17852 --, large_garbage 8/8, endless 4/4), against 22 on af6c8651. Swaps refused at the press 53. Switching's factory over its last eight runs: 5, 6, 6, 5, 5, 4, 6, 4 of 8. Its four factory losses here: at most one switch of the mode in their last 900 frames, 22 to 56 panels; factory 1 held 250 frames under garbage with the break search finding nothing it kept (br=0/t1/cut), the board going from 185 frames from its loss to 26.
   Fill 25 on base 477 (87e5ffe2, run 14857 -- a line's swap keyed a few frames behind its judged frame waits for its pair; the commitment whose three is made held again: 0 wasted threes, 0 divergences; combo_storm 7 -- 6157 --, factory 7 -- 14689 --, large_garbage 7 -- 12690 --, endless 4/4), against 25 and 15 wasted on 1b83adeb. Swaps refused at the press 73.
   Fill 25 on base 477 (1b83adeb, run 14830 -- a commitment found void let go, its three made or not: 15 wasted threes, 0 divergences; combo_storm 7 -- 16026 --, factory 6 -- 3347, 7212 --, large_garbage 8/8, endless 4/4), against 22 and 2 wasted on 2806848e. Letting the commitment go where its three was made leaves those threes unpaid fifteen times in 28 games -- taken out again.
   Fill 22 on base 477 (2806848e, run 14815 -- every carried line paid too late taken out where it makes a three: 2 wasted threes, 0 divergences; combo_storm 6 -- 15650, 16609 --, factory 6 -- 16093, 17427 --, large_garbage 6 -- 3531, 12134 --, endless 4/4), against 21 on af6c8651. Swaps refused at the press 52. Both wasted threes combo_storm 4's (6764, 6790): line 364's, let through on its plan (planFollows) and committed to; its next swap keyed from 6798, a frame after the judged 6797 (the swap before's keys ran to 6797), was keyed with no wait for its pair, found no keys every frame to 6812 and the line was put down as no keys press it (END_NOKEYS), its threes unpaid.
   Breakpoints of run 14802 (fill, af6c8651) at 1465: combo_storm 6 lost from 18348, survived from 18330; factory 2 from 17450; the other five survive from 60 frames before their loss. Combo_storm 6: the decision at 18330 held, the line in progress found paid too late (cvoid); its three made, the commitment passed that answer over and the line's next swap was pressed at 18339 -- held there instead, the board lives. 2806848e plays run 14785's large_garbage 7 (from 7157) and factory 6 (from 6349) as af6c8651 does at 1000, 1465 and 1550.
   Fill 21 on base 477 (af6c8651, run 14802: 0 wasted threes, 0 divergences; combo_storm 5 -- 4860, 9815, 18647 --, factory 5 -- 2092, 11175, 17569 --, large_garbage 7 -- 18001 --, endless 4/4), against 27 on a04cf442. Swaps refused at the press 69.
   Breakpoints of run 14785 (switching, af6c8651) at 1000, 1465 and 1550: large_garbage 7 lost from 7157 at every rate, survived from 7139; factory 6 from 6349-6416; combo_storm 2 from 6038 (1000), combo_storm 3 from 10884 (1550). Large_garbage 7 at 7167: the line in progress pressed straight through (the carried line's own 'thru' judging, carried but not carriedJ), found paid too late (cvoid) with a three of its own, kept past the filter that takes such a carry out -- the guard refused its first swap at 7168 and the board was lost.
   Switching 22 on base 503 (af6c8651, run 14785 -- a three paid by the line it is the premise of commits to that line: 0 wasted threes, 0 divergences; combo_storm 6 -- 6145, 10957 --, factory 6 -- 6551, 15458 --, large_garbage 6 -- 7216, 15502 --, endless 4/4), against 22 on c53f97c4. Swaps refused at the press 47. Switching over its last seven builds: 23, 25, 23, 23, 24, 22, 22.
   Switching 22 on base 503 (c53f97c4, run 14757: 0 wasted threes, 0 divergences; combo_storm 6 -- 678, 18803 --, factory 4 -- 5859, 6875, 9930, 21450 --, large_garbage 8/8, endless 4/4), against 24 on b07d7839. Swaps refused at the press 47. Switching's factory over its last six runs: 5, 6, 6, 5, 5, 4 of 8. Combo_storm 2 at 672: a swap of line 22, ended at 659 by the answer whose board it is the premise of, refused at the press on c53f97c4's own-keys test, the answer's line dropped with it, the board lost at 678.
   Breakpoints of run 14739 (finish, c53f97c4) at 1000, 1465 and 1550: factory 7 lost from 13118 at 1465; factory 8 survives from 60 frames before its loss.
   Finish 26 on base 511 (c53f97c4, run 14739 -- a three paid at the press only by its own line's keys: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 6 -- 13233, 13723 --, large_garbage 8/8, endless 4/4), against 21 on 5fba8545 and 26 on 32289ad6. Swaps refused at the press 19.
   Switching 24 on base 503 (b07d7839, run 14725 -- a refused swap moved aside only to a pair that does some good: 1 wasted three, 0 divergences; combo_storm 8/8, factory 5 -- 4594, 5564, 16095 --, large_garbage 7 -- 13736 --, endless 4/4), against 23 on 5fba8545. Swaps refused at the press 52. The wasted three combo_storm 4's at 9541: a swap of line 513 pressed at 9535 from keys planned before an answer ended that line at 9529, let through on the plan's keys after it (planFollows, save 0) -- the next answer's line's keys, which a later answer put down before they paid.
   Breakpoints of run 14702 (finish, 5fba8545) at 1465: combo_storm 1 lost from 10323, factory 2 from 7228, factory 6 from 7342, factory 8 from 3023; 32289ad6, b6e78335, 5ed267c2 and a04cf442 lose all four from there as 5fba8545 does -- finish's 21 is no setback the builds since 32289ad6 made on these boards.
   Finish 21 on base 511 (5fba8545, run 14702: 0 wasted threes, 0 divergences; combo_storm 7 -- 10451 --, factory 4 -- 2879, 3236, 7419, 7474 --, large_garbage 6 -- 15746, 19509 --, endless 4/4), against 26 on 32289ad6 -- finish's first run on the builds since (b6e78335, 5ed267c2, a04cf442, 5fba8545). Swaps refused at the press 26.
   Breakpoints of run 14671 (switching, a04cf442) at 1000, 1465 and 1550: factory 1 lost from 9193 at every rate, survived from 9179; combo_storm 1 lost from 18316 (1465) and 18308 (1550); the other three survive from 60 frames before their loss. Factory 1: at 9180 the line in progress's last swap refused at the press (its own three, nothing after it) and a pair beside it pressed in its place (repairSwap) that gained no frame, broke nothing and made no chain in its look -- held there instead, the board stands 180 frames from its loss at 9193 against 162, and lives.
   Switching 23 on base 503 (5fba8545, run 14679 -- the rise's three our swaps set up broken up: 0 wasted threes, 0 divergences; combo_storm 7 -- 6716 --, factory 5 -- 5698, 10165, 17796 --, large_garbage 7 -- 17676 --, endless 4/4), against 23 on a04cf442. Swaps refused at the press 55. The three factory losses held under garbage with 10 to 26 panels and no break in reach; combo_storm 7 and large_garbage 1 each had a swap refused at the press in their last 200 frames. Run 14671's combo_storm 3: the line in progress's swap keyed at 21388 held by the guard as a three for 6 frames, pressed at 21394, the board lost that frame.
   Switching 23 on base 503 (a04cf442, run 14671: 0 wasted threes, 0 divergences; combo_storm 6 -- 18487, 21394 --, factory 6 -- 9402, 12374 --, large_garbage 7 -- 10930 --, endless 4/4), against 25 on b6e78335. Swaps refused at the press 45. a04cf442 on two modes: fill 27, switching 23.
   Fill 27 on base 477 (a04cf442, run 14656 -- a cut chain's three paid by its line at the press; an unpaid carry with threes taken out: 1 wasted three, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 7 -- 855 --, endless 4/4), against 23 on 5ed267c2 and 24 on 32289ad6. Swaps refused at the press 74 (29 spoiling the board's own chain). The wasted three endless 2's at 4045: the rising row completing a three down column 2 under panels a swap at 3815 moved (230 frames before, within the count's MOVE_FOR), the board held from 3977 on -- the judge counts only the threes a line's own swaps make.
   Breakpoints of run 14646, 5ed267c2 against a04cf442 (a cut chain's three paid by its line at the press; an unpaid carry with threes taken out) at 1000, 1465 and 1550: combo_storm 1 fill from 2164 lost at every rate by both (the refusal at 2154 is before the takeover, and from 2153 neither plays that line); combo_storm 5 fill from 11214 lost by both at 1465 only.
   Fill 23 on base 477 (5ed267c2, run 14646 -- b6e78335 and a line in progress paid too late kept past the wasted-three filter no more: 1 wasted three, 0 divergences; combo_storm 5 -- 2283, 11393, 20276 --, factory 6 -- 14309, 16623 --, large_garbage 8/8, endless 4/4), against 24 on 32289ad6. Swaps refused at the press 87. The wasted three factory 3's at 5738: the guard let a line's three through at 5732 on its plan's keys (planFollows, save 0), the decision at 5745 found the line's payoff not before its loss (cvoid), and the line, its three made, was pressed on to no payoff. Breakpoints at 1000, 1465 and 1550: combo_storm 1 lost from 2164 (survived from 2153) and combo_storm 5 from 11214 (survived from 11154); the other three survive from 60 frames before their loss. Combo_storm 1: the last swap of a line breaking 24 cells refused at 2154 for cutting short the chain its own earlier three began (spoil=1, save=2), where the judge and the count call that three paid by the break. Combo_storm 8: the line in progress paid too late (cvoid) with every three of its own judged followed through -- never taken out by the filter -- its three refused at 20266, the board lost at 20276.
   Switching 25 on base 503 (b6e78335, run 14633 -- a line in progress kept over one lost later only where its board outlives its own end by a reaction: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 6 -- 8348, 11271 --, large_garbage 7 -- 5007 --, endless 4/4), against 23 on 32289ad6. Swaps refused at the press 53 (86 on 32289ad6). Of 32289ad6's five switching losses, three came after the guard refused a swap of the line in progress that the decision had found paid too late (cvoid=1) and kept for the break it ends in (combo_storm 6 at 6611, factory 3 at 17534, factory 7 at 3312): the answer tells the guard such a line is unpaid, the guard refuses the three of its own it makes, and the refusal drops the line with the board near its loss.
   Breakpoints of runs 14561 (fill) and 14605 (switching), 32289ad6, at 1000, 1200, 1465 and 1550: switching's five losses survive at all four rates from 60 frames before each loss (the latest takeover find tries); of fill's four only factory 4 is lost (from 6248 and 6368 at 1465, survived from 6008). Fill factory 4's decisions with every candidate unjudged (6189, 6191, 6209) were questions the frame loop had aborted (the judging found clockAborted set), their holds never played; the losing branch's own decisions from 6215 judged normally, found no break and held with the window at 5-7. Switching combo_storm 6, 6588-6608: with the board 46 frames from its loss, the line in progress (a set-up, done at 59, its board lost at 64) kept over one lost at 100, then over ones 10 and 6 frames later (carriedKept, the board's own loss); its swap at 6607 found a three where the judge saw none, held 4 frames, refused at 6611, and the refusal dropped the break line answered that frame (pressed at 6633, lost at 6634); the line asked again pressed at 6644.
   Switching 23 on base 503 (32289ad6, run 14605: 0 wasted threes, 0 divergences; combo_storm 7 -- 6633 --, factory 5 -- 3340, 15688, 17551 --, large_garbage 7 -- 11698 --, endless 4/4), against 26 on fcee8789 and 3703ad7f. 32289ad6 on all three: finish 26, fill 24, switching 23 -- 73, against 74 on each of the two before.
   Finish 26 on base 511 (32289ad6, run 14579: 0 wasted threes, 0 divergences; combo_storm 7 -- 20537 --, factory 8/8, large_garbage 7 -- 21255 --, endless 4/4), against 24 on fcee8789.
   Fill 24 on base 477 (32289ad6, run 14561 -- a three's line has 300 frames to pay it: 0 wasted threes, 0 divergences; combo_storm 6 -- 9854, 19924 --, factory 6 -- 6427, 16732 --, large_garbage 8/8, endless 4/4), against 24 and 1 wasted on fcee8789. Fill's forgone saves on fcee8789 (run 14534), 786 in 28 games, by why their three wastes: combos outside the mode that break nothing 130 (kept, not taken out), lineups whose chain pays at 243-244 frames 82, break lines, entries and nearest lines whose three nothing of theirs pays 159, a three set up for the rise 39.
   Switching 26 on base 503 (fcee8789, run 14551: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 6 -- 3236, 14781 --, large_garbage 8/8, endless 4/4), against 26 on 3703ad7f.
   Fill 24 on base 477 (fcee8789, run 14534: 1 wasted three, 0 divergences; combo_storm 5 -- 10696, 12143, 13795 --, factory 7 -- 8511 --, large_garbage 8/8, endless 4/4), against 26 on 3703ad7f. fcee8789 on all three: finish 24, fill 24, switching 26 -- 74, as 3703ad7f's 22, 26, 26.
   Finish 24 on base 511 (fcee8789, run 14521: 0 wasted threes, 0 divergences; combo_storm 7 -- 1871 --, factory 5 -- 9200, 13218, 13858 --, large_garbage 8/8, endless 4/4), against 22 on 3703ad7f.
   Breakpoints of run 14493 (finish, 3703ad7f) at 1465: factory 8 lost from 2722, combo_storm 6 from 2652, combo_storm 1 from 10032; combo_storm 1 from 10032 at 10040 forgoes a break line living to 235 for a hold lost at 108 -- wasteWhy 5, no three of its own: a swap of it sets up a three the rise makes. 9fafd176 (lines ended short judged in 16 ms) and fcee8789 (a break line's swaps left out or moved aside on the frame's own deadline) play every case of runs 14311, 14389, 14482 and 14493 as 3703ad7f does at 1000-1550.
   Switching 26 on base 503 (3703ad7f, run 14509: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 7 -- 6707 --, large_garbage 7 -- 7642 --, endless 4/4), against 24 on ab4df0a5. 3703ad7f on all three: fill 26, finish 22, switching 26, no wasted three in any.
   Finish 22 on base 511 (3703ad7f, run 14493: 0 wasted threes, 0 divergences; combo_storm 6 -- 2826, 10168 --, factory 4 -- 2932, 11377, 12355, 18483 --, large_garbage 8/8, endless 4/4), against 24 on ab4df0a5. Swaps refused at the press 50, 13 spoiling the board's own chain.
   Fill 26 on base 477 (3703ad7f, run 14482 -- a new line's set-up three paid within THREE_FOLLOW of the root: 0 wasted threes, 0 divergences; combo_storm 7 -- 15029 --, factory 7 -- 3884 --, large_garbage 8/8, endless 4/4), against 23 on 7f0a7d8e and ab4df0a5. Swaps refused at the press 96, 57 spoiling the board's own chain.
   Breakpoints of run 14311 (finish, 2647ea04's losses), 7f0a7d8e against 3703ad7f (a new line's set-up three paid within THREE_FOLLOW of the root) at 1000, 1200, 1400, 1550: factory 6 from 13500 -- 7f0a7d8e lost at 1000 and 1400, 3703ad7f survives all four (at 13596 the break that pays its three at 199 is played, where 7f0a7d8e held, lost at 73); combo_storm 3 from 600 survived by both; factory 8 from 9500 lost by both at 9536.
   Fill 23 on base 477 (7f0a7d8e, run 14446 -- a break line that wastes a three after its break judged again ended short: 0 wasted threes, 0 divergences; combo_storm 5 -- 3653, 6835, 12748 --, factory 8/8, large_garbage 6 -- 1416, 18864 --, endless 4/4), against 23 on ab4df0a5. Factory 6 played on a rerun of its job: its first runner had no Ubuntu package sources and installed nothing.
   Breakpoints of runs 14365 (fill) and 14389 (finish), ab4df0a5 at 1465: five of the nine losses not lost from any takeover (endless 1, fill factory 2 and 6, large_garbage 2, finish factory 8); combo_storm 3 fill lost from 7972, combo_storm 6 fill from 14286 (its last takeover), finish factory 2 from 12002, factory 3 from 20768. Factory 3 from 20768: at 20951 the break search's line (9 swaps, 30 cells broken, lost at 504) was taken out as a wasted three -- its last two swaps, after its break at 104, make a three at 136 that nothing pays -- and the board held, lost at 63; ended after its break the line wastes none and lives to 441. 7f0a7d8e (a break line judged again ended short) survives it at 1000, 1200, 1400 and 1550, where ab4df0a5 loses at all four; combo_storm 3 fill and finish factory 2 play the same on both.
   Switching 24 on base 503 (ab4df0a5, run 14421: 0 wasted threes, 0 divergences; combo_storm 7 -- 11988 --, factory 6 -- 8538, 19194 --, large_garbage 7 -- 9912 --, endless 4/4), against 24 and 1 wasted on 3eb4d3e1. ab4df0a5 on all three: fill 23, finish 24, switching 24, no wasted three in any.
   Finish 24 on base 511 (ab4df0a5, run 14389: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 5 -- 12206, 17838, 20995 --, large_garbage 8/8, endless 3 -- 15062 --), against 22 on 2647ea04. Swaps refused at the press 39, 9 spoiling the board's own chain.
   Fill 23 on base 477 (ab4df0a5, run 14365 -- the guard taking the answer's word again; a stalled committed line waited for only where keys press it in time; a line owing a three pressed on through unforeseen garbage: 0 wasted threes, 0 divergences; combo_storm 6 -- 8270, 14345 --, factory 6 -- 18167, 19494 --, large_garbage 7 -- 10239 --, endless 4/4), against 20 on 2647ea04. Swaps refused at the press 77, 46 of them spoiling the board's own chain. No loss before frame 8000.
   Fill 20 on base 477 (2647ea04, run 14338: 0 wasted threes, 0 divergences; combo_storm 4 -- 6645, 10422, 14794, 14918 --, factory 6 -- 6597, 14375 --, large_garbage 6 -- 3605, 6415 --, endless 4/4), against 22 on e6c71d5e and 23 on 3eb4d3e1. Swaps refused at the press, not spoiling the board's own chain: finish 26 (3eb4d3e1), 43 (85b190f6), 66 (2647ea04); fill 41, 76 (e6c71d5e), 73 -- the guard setting the answer's word aside where colours were shown refuses far more and keeps no more boards alive. Taken out.
   Finish 22 on base 511 (2647ea04, run 14311 -- the answer's word set aside only for colours shown beside the swap: 0 wasted threes, 0 divergences; combo_storm 6 -- 765, 16842 --, factory 5 -- 7432, 9687, 13687 --, large_garbage 7 -- 7400 --, endless 4/4), against 23 on 85b190f6.
   Fill 22 on base 477 (e6c71d5e, run 14285 -- a line owing a three it made pressed on through unforeseen garbage: 1 wasted three, 0 divergences; combo_storm 5 -- 390, 2195, 8760 --, factory 7 -- 8605 --, large_garbage 6 -- 9272, 13338 --, endless 4/4), against 23 on 3eb4d3e1. The guard on this build set the answer's word aside for any colour shown since its question: finish combo_storm 7 (run 14261) refused at 372 a save its line needed, the colour shown a new row risen at the bottom, and was lost at 395 -- on 3eb4d3e1 the same game, the same path to 371, let it through and lived the match out. Narrowed in 2647ea04 to colours shown within a three's reach of the swap, panels out of garbage whole at the question counted. The wasted three combo_storm 5's at 13989, counted to a swap 538 frames before it (after=12).
   Finish 23 on base 511 (85b190f6, run 14261 -- a set-up three passed on the answer's word only on the board it judged; a stalled committed line waited for only where keys press it in time: 0 wasted threes, 0 divergences; combo_storm 4 -- 395, 723, 8079, 15665 --, factory 7 -- 9030 --, large_garbage 8/8, endless 4/4), against 22 and 2 wasted on 3eb4d3e1. Switching's wasted three on 3eb4d3e1 (combo_storm 8, 6968): line 389's three let through and committed, then garbage the plan did not know of cleared the line's last swap (SWAPCUT by=from) and the commitment with it.
   Switching 24 on base 503 (3eb4d3e1, run 14253: 1 wasted three, 0 divergences; combo_storm 7 -- 15900 --, factory 6 -- 3105, 15410 --, large_garbage 7 -- 19067 --, endless 4/4), against 23 on e3565dc5. 3eb4d3e1 on all three: fill 23, finish 22, switching 24.
   Finish 22 on base 511 (3eb4d3e1, run 14231: 2 wasted threes, 0 divergences; combo_storm 5 -- 2103, 3345, 21182 --, factory 5 -- 2615, 4388, 17160 --, large_garbage 8/8, endless 4/4), against 21 on 96c68eb4 and 23 on e3565dc5. Three of its six losses before frame 3500. Both wasted threes combo_storm 2's, at 551 and 565: line 17 of decision 526 let through at the press on its answer's word (save 2) after the colours of rows 6-8, garbage when its question was asked at 506, were shown; the guard's own test (planFollows) says it does not follow through, and the three at 565 locks the line's next pair (8,3) until the board's loss at 679 -- the line stalled, the answers let through, the threes unpaid.
   Fill 23 on base 477 (3eb4d3e1, run 14213 -- a committed line whose next swap has no keys lets the answers through: 0 wasted threes, 0 divergences; combo_storm 6 -- 13324, 14185 --, factory 5 -- 6677, 9821, 11741 --, large_garbage 8/8, endless 4/4), against 20 on 96c68eb4. The case, fill combo_storm 1 (run 14081), line 870 of decision 16270: the colours under the garbage it broke were not shown when it was judged; shown, its fourth swap (4,2) made a three of 3s down column 3, locking the fifth's pair (4,3) past PRESS_WAIT, and the commitment the guard made at that swap passed over every answer for 48 frames while the frame loop waited on the pair -- 209 frames of commitment still left when the line was dropped. The keys themselves agree with the judge on the board it was judged on (keyed on each judged frame, and a frame late too).
   Fill 20 on base 477 (96c68eb4, run 14198: 0 wasted threes, 0 divergences; combo_storm 4 -- 661, 1374, 5961, 7141 --, factory 4 -- 3043, 13706, 15999, 16316 --, large_garbage 8/8, endless 4/4), against 26 on aa3d9f72: the reserve between blocks starves the opener before the first block (661, 1374) -- reverted; Gambit is 6edce404's sources again.
   Finish 21 on base 511 (96c68eb4, run 14179 -- the next block's reserve kept between blocks too, aa3d9f72 out: 0 wasted threes, 0 divergences; combo_storm 7 -- 12018 --, factory 5 -- 2747, 6817, 11701 --, large_garbage 5 -- 4618, 14120, 18287 --, endless 4/4), against 19 on aa3d9f72 and 23 on e3565dc5. Actions 45720 (49312 on e3565dc5).
   Finish 19 on base 511 (aa3d9f72, run 14169: 0 wasted threes, 0 divergences; combo_storm 4 -- 4832, 7823, 14089, 20517 --, factory 4 -- 4930, 7695, 8780, 11324 --, large_garbage 7 -- 7241 --, endless 4/4), against 23 on e3565dc5: a line begun finished on its last few actions spends the window the next break needs (fill's endless loss the same) -- reverted.
   Fill 26 on base 477 (aa3d9f72, run 14147 -- a line begun with little left to walk finished: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 8/8, large_garbage 7 -- 3705 --, endless 3 -- 6444 --), against 22 on 41446cbd. The lines put down as overspending 774 actions (1231-1716 before). The endless loss: the window at 5 to 22 from 5714 on, spent on chains (x2, x3, x4) under a stack 200-300 frames from its top, empty when the rise needed clears.
   Fill 22 on base 477 (41446cbd, run 14128 -- e3565dc5 without its own-payoff rule: 1 wasted three, 0 divergences; combo_storm 7 -- 9768 --, factory 5 -- 11870, 18038, 18735 --, large_garbage 6 -- 9365, 12454 --, endless 4/4), against 23 on e3565dc5: the rule costs no survival, and is kept.
   Finish 23 on base 511 (e3565dc5, run 14111: 0 wasted threes, 0 divergences; combo_storm 7 -- 6596 --, factory 5 -- 6438, 16396, 19060 --, large_garbage 7 -- 10876 --, endless 4/4), against 27 on bf1d3ec1. e3565dc5 on all three: 23, 23, 23; bf1d3ec1: 27, 27, 22. Each mode's runs on these builds: fill 19-27, finish 23-27, switching 21-27, about 24-25 on average -- one run of 28 games swings 3 or more either way.
   Fill 23 on base 477 (e3565dc5, run 14081: 1 wasted three, 0 divergences; combo_storm 6 -- 6726, 16386 --, factory 6 -- 10753, 16977 --, large_garbage 7 -- 18805 --, endless 4/4), against 27 on bf1d3ec1. Swaps refused at the press 99 (88 on bf1d3ec1). The wasted three large_garbage 3's at 6255: a three the panels of a slab its line broke at 6244-6253 made falling, counted to the swap at 6208 (after=2), which the guard's first look never sees.
   Switching 23 on base 503 (e3565dc5, run 14048 -- a carried line's owed three paid only by its own payoff: 0 wasted threes, 0 divergences; combo_storm 5 -- 6081, 12594, 14426 --, factory 6 -- 4984, 13055 --, large_garbage 8/8, endless 4/4), against 27 and 1 wasted three on f9ce5c08.
   Switching 27 on base 503 (f9ce5c08, run 14035 -- a voided commitment's threes no longer told paid: 1 wasted three, 0 divergences; combo_storm 7 -- 13763 --, factory 8/8, large_garbage 8/8, endless 4/4), against 21 on b16c678e. The wasted three combo_storm 6's at 14646: the line in progress its judge counted unpaid (w3=1) told paid by the answer on the combo of four it ends in, the board's own.
   Switching 21 on base 503 (b16c678e, run 14014 -- a line in progress found unpaid never told to the guard as paid: 1 wasted three, 0 divergences; combo_storm 4 -- 15896, 15991, 18112, 18310 --, factory 5 -- 2119, 2138, 8018 --, large_garbage 8/8, endless 4/4), against 22 on bf1d3ec1. Switching over these builds: 21 (dfefc3b6), 26 (27adffb1), 22 (bf1d3ec1), 21 (b16c678e) -- before them 22 to 26; 485 switches in the 28 games. The wasted three endless 2's again, at 12304: an extend line's three owed to its chain, its second swap (3,4) never pressed -- the next decision carried the line on from its third (seq 3,3;2,5) and found no chain left.
   Switching 22 on base 503 (bf1d3ec1, run 13998: 1 wasted three, 0 divergences; combo_storm 3 -- 2037, 6053, 7846, 10965, 17924 --, factory 7 -- 6192 --, large_garbage 8/8, endless 4/4), against 26 on 27adffb1. The wasted three endless 2's at 15235: the line in progress carried with its next swap at 15212 while the same decision found its payoff not before its loss (cvoid) -- the answer marked it paid on the chain it ends in, the board's own, and the guard pressed the three.
   Finish 27 on base 511 (bf1d3ec1, run 13981: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 7 -- 9145 --, large_garbage 8/8, endless 4/4), against 24 on d6827e9d.
   Fill 27 on base 477 (bf1d3ec1, run 13965 -- a line owing its three stays in progress while its rest pays it: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 7 -- 16022 --, large_garbage 8/8, endless 4/4), against 24 and 4 wasted threes on 6c9135cf.
   Fill 24 on base 477 (6c9135cf, run 13939 -- the line in progress put down only for a third of a break's time: 4 wasted threes, 0 divergences; combo_storm 6 -- 3432, 19194 --, factory 6 -- 1075, 11845 --, large_garbage 8/8, endless 4/4), against 21 on d6827e9d. The window on lines not played out 26.6%, the board's own loss still the most (3707). The four wasted threes all combo_storm 5's, 5924-6024: a nine-swap survival line owing them to its chain, put down after its sixth swap as a line begun for a break that breaks no more (carryNone 38).
   Fill 21 on base 477 (d6827e9d, run 13924 -- the livelock and the clear's keying since dfefc3b6: 0 wasted threes, 0 divergences; combo_storm 7 -- 4193 --, factory 2 -- 4016, 4139, 7838, 8022, 8346, 16018 --, large_garbage 8/8, endless 4/4), against 26 on dfefc3b6. No loss keyed late (behind 0, clearWaits 0); each topped under garbage with no break in reach. Fill's factory over its last five runs on these builds: 4, 7, 6, 8, 2 of 8.
   Finish 24 on base 511 (d6827e9d, run 13896 -- a line waiting for its own three's clear keyed as the judge presses it: 0 wasted threes, 0 divergences; combo_storm 5 -- 801, 14674, 19254 --, factory 7 -- 12175 --, large_garbage 8/8, endless 4/4), against 25 and 4 wasted threes on 27adffb1. The losses under garbage with no break in reach: the break search 7 to 12 swaps deep, 180 ms a decision, nothing found (factory 6, 11916-12043); before them survival lines of 7 to 9 swaps took the window and the panels (combo_storm 4: 51 of the first 76 actions, panels 31 to 16; combo_storm 1: the window 36 to 5).
   Finish 25 on base 511 (27adffb1, run 13875: 4 wasted threes, 0 divergences; combo_storm 7 -- 2875 --, factory 7 -- 14877 --, large_garbage 7 -- 7697 --, endless 4/4), against 26 on 4ed726c4. Three of the wasted threes are factory 8's, 2435-2503: a break line's threes owed to its seventh swap, a swap into the third three's own clear; judged pressed from 2510, keyed only once the clear was done (LINE behind 23 frames, CLEAR_WAIT) and pressed at 2550 on panels fallen since, breaking nothing. The fourth, combo_storm 7 at 2226: a survival line's three the press guard did not see (guard=0).
   Switching 26 on base 503 (27adffb1, run 13858 -- a line's next swap pulls the question in only when it can be answered: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 6 -- 7889, 17373 --, large_garbage 8/8, endless 4/4), against 21 on dfefc3b6.
   Switching 21 on base 503 (dfefc3b6, run 13828 -- the build fill played 26 on: 0 wasted threes, 0 divergences; combo_storm 6 -- 4939, 15049 --, factory 5 -- 8950, 10021, 20802 --, large_garbage 6 -- 7173, 7486 --, endless 4/4), against 26 on 75b474e6. Each loss replayed from ten seconds before it on both builds (run13828_* cases): both survived all seven at rates 1000 and 1465, so none is a regression; three (factory 2, factory 8, combo_storm 5) survive even from a second before, the live game's clock their cause. Factory 2's: a line waiting 25 frames for its swap's panels to finish a clear, asked about every frame three frames ahead, every decision cut before it began (given=-4, rescued) -- 27adffb1 pulls the question in to the swap only when it can be answered.
   Fill 26 on base 477 (dfefc3b6, run 13813 -- the line in progress not put down for less than the walk to the other: 0 wasted threes, 0 divergences; combo_storm 6 -- 6641, 7361 --, factory 8/8, large_garbage 8/8, endless 4/4), against 24 on cca684cd.
   Fill 24 on base 477 (cca684cd, run 13785 -- a survival line prices the panels it keeps, a panel worth the frames the rise takes to bring one back: 0 wasted threes, 0 divergences; combo_storm 7 -- 1239 --, factory 6 -- 8801, 9268 --, large_garbage 7 -- 3972 --, endless 4/4), against 23 on 8b70eab9. The window's waste: 25.0% of actions on lines not played out, the most (3650) on lines put down by the board's own loss within a break's time for a few frames.
   Fill 23 on base 477 (8b70eab9, run 13760 -- a swap that brings the break nearer counts only with the window to press it: 0 wasted threes, 0 divergences; combo_storm 5 -- 2239, 4527, 10966 --, factory 7 -- 17743 --, large_garbage 7 -- 15461 --, endless 4/4), against 19 on aa661630. Each loss topped under garbage with no break found for hundreds of frames, the panels spent on survival and level lines (combo_storm 2: 44 to 14, factory 1: 41 to 9) until no break was left to make.
   Fill 19 on base 477 (aa661630, run 13741 -- 4ed726c4's opener over at our top-out, and no key the window refuses: 0 wasted threes, 0 divergences; combo_storm 4 -- 714, 3154, 7271, 20950 --, factory 4 -- 818, 3436, 8580, 14668 --, large_garbage 7 -- 9678 --, endless 4/4), against 25 on fafb541b. Six of the nine died with the window spent (5 actions or fewer left): combo_storm 6 drained it from 26 to 2 on lines that only brought the break nearer, then could not press the break it had.
   Finish 26 on base 511 (4ed726c4, run 13715 -- the opener over once our board tops out: 0 wasted threes, 1 divergence; combo_storm 8/8, factory 6 -- 4847, 10569 --, large_garbage 8/8, endless 4/4), against 23 on fafb541b. The divergence: endless 4 at 8130, a swap the game refused for the input window -- a swap held for its garbage to rest was pressed again outside the plan the window was checked on (aa661630 counts it, and never presses a key the window refuses).
   Finish 24 on base 511 (0cfe003b, run 13702: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 5 -- 1195, 2721, 8884 --, large_garbage 7 -- 18871 --, endless 4/4), against 23 on fafb541b: factory 1, 4 and 5 lost on both at nearly the same frames; factory 1 on 0cfe003b leaves 7183b970's game at frame 308 (a level where 7183b970 held), every game after that its own. In finish's factory games the opener takes up again for hundreds of frames once the board stands (its chains short of the eight), factory 8 of run 13684: 32 decisions in it from 349 to 940, 22 of them holds.
   Finish 23 on base 511 (fafb541b, run 13684: 1 wasted three, 0 divergences; combo_storm 7 -- 817 --, factory 4 -- 1235, 2681, 8677, 17825 --, large_garbage 8/8, endless 4/4), against 26 on 7183b970: finish the worst on the build that would ship.
   Fill 25 on base 477 (fafb541b, run 13671 -- the board's own loss ahead of the mode, the floors and the board played on, for two lines that do not live and spend alike: 0 wasted threes, 0 divergences; combo_storm 6 -- 3668, 19681 --, factory 7 -- 18380 --, large_garbage 8/8, endless 4/4), against 23 on 0cfe003b. Run 13657's combo_storm 2 at 3390: a hold lost at 99 put before a survive lost at 117 by a key before the board's own loss.
   Fill 23 on base 477 (0cfe003b, run 13657 -- 75b474e6 with aa37bf10's survival reserve taken out: 0 wasted threes, 0 divergences; combo_storm 5 -- 4052, 9775, 13930 --, factory 6 -- 4787, 11067 --, large_garbage 8/8, endless 4/4), against 21 on 75b474e6.
   Fill 21 on base 477 (75b474e6, run 13622: 0 wasted threes, 0 divergences; combo_storm 6 -- 3001, 18152 --, factory 4 -- 5631, 12913, 19344, 20812 --, large_garbage 7 -- 7745 --, endless 4/4), against 25 on 7183b970 (factory 8). Its losses topped under garbage, a break found in 5-27 of their last 58-74 decisions with 10-63 panels; factory 5 held through the board's own 3x chain with the garbage perched on a two-wide tower, every other line left unjudged. Next: 0cfe003b, aa37bf10's survival reserve taken out again (its switching run lost factory 4 of 8).
   Switching 26 on base 503 (75b474e6, run 13588 -- two boards lost a break's time apart are never alike, the walk charged or not: the later own loss first, lostAlike, finishAlike, the mode's goals key and the test of the answers reading it alike: 0 wasted threes, 0 divergences; combo_storm 7 -- 12525 --, factory 7 -- 4929 --, large_garbage 8/8, endless 4/4), against 24 on aa37bf10 and on 7183b970. Run 13567's factory 8 at 12052: the hold, lost at 121, put before a survive lost at 255 by the mode's goals key, the two alike on the walk charged.
   Switching 24 on base 503 (aa37bf10, run 13567 -- e876de9d with the survival line keeping the window's reserve unless only a spender lives: 0 wasted threes, 0 divergences; combo_storm 8/8, factory 4 -- 8977, 11999, 12681, 16039 --, large_garbage 8/8, endless 4/4). Each factory loss under garbage, topped most of its last 30 s, a break found in 1-16 of its last 50-73 decisions with 17-48 panels. From the breakpoints at 1465, 3000, 6000 and 12000 work a ms, e876de9d lives large_garbage 4 at 1465 and 6000 and loses it at 3000 and 12000: more thinking is no fix.
   Switching 23 on base 503 (e876de9d, run 13543 -- within a break's time of the end, the board's own loss decides: 0 wasted threes, 0 divergences; combo_storm 7 -- 18352 --, factory 6 -- 8687, 9924 --, large_garbage 6 -- 6448, 12080 --, endless 4/4), against 24 on 7183b970. Kept: it survives run 13063's two reproducing losses at every rate.
   Within a break's time of the end, the board's own loss decides (bb18c53c, then e876de9d with lines lost in their own swaps read too): in run 13063's large_garbage 7 the losing replays held over level lines lost later (46 over 58, 31 over 32, 4 over 8), the walk's charge deciding (rank.c, the walk-charged order). From the breakpoints, bb18c53c played as 7183b970; e876de9d survived large_garbage 7 from 14178 and factory 8 from 19194 at every rate 1000-1550, where 7183b970 lost 4 and 2 of 4.
   Switching 22 on base 503 (cf5ac4e2, run 13526 -- 7183b970 with garbage on its way and none on the board, the line ready once it lands before the mode's lines: 0 wasted threes, 0 divergences; combo_storm 3 -- 4020, 7805, 8674, 10366, 18035 --, factory 7 -- 2509 --, large_garbage 8/8, endless 4/4), against 24 on 7183b970 (combo_storm 7, factory 6, large_garbage 7): reverted. Run 13063's four switching losses walked back on 7183b970 (find, 1000-1550): large_garbage 7 lost from 14178 at 1000, factory 8 from 19194 at 1200; combo_storm 8 and factory 1 live from a second before at every rate.
   BACK TO 7183B970'S SOURCES: main's sources with the three removal played finish 13, 17 and 15 on base 511 (runs 13423, 13466, 13490; f24742ef and a8410856 replayed case for case as the build before them); the branch builds before them 22-27 (7183b970: finish 26, switching 24, fill 25, runs 13039, 13063, 13084). Finish at 26 there, switching -- 24 -- is the worst. F24742ef (in finish them an eight goes first only with the window's reserve kept) on run 13490's seven reproducing losses: case for case as 19ffd395.
   A8410856 (a line the judge cannot play out adjusted, not dropped) on run 13490's 13 losses from three seconds before, 1000-1550: case for case as 19ffd395 -- 7 lost at every rate on both (combo_storm 2, 5, 8, factory 1, 5, large_garbage 2; combo_storm 4 at three) -- reverted, not run. Combo_storm 2 (lost at 706): the input window 76 at 192, 17 by 540 with every line cut for walking over it, an eight played at 627 walking it to 3, nothing pressable when the stop ran out at 701.
   Finish 15 on base 511 (19ffd395, run 13490 -- the guard lets a paid three's last swap through: 0 wasted threes, 199 followed through, 0 divergences; combo_storm 2 -- 706, 1015, 3917, 5984, 10543, 12893 --, factory 3 -- 6909, 8344, 12280, 12485, 13503 --, large_garbage 6 -- 6218, 8556 --, endless 4/4). From the refusals of run 13466's factory 7 and 8, 19ffd395 survives at 1000-1550 where ef326868 lost at every rate. Combo_storm's losses end with the lines the judge could not play out cut (DROP_CUT) and nothing living left.
   1ccd7633 (one payoff window, 360 frames, for the judge, the survival search, the guard and the count) on run 13466's 11 losses from three seconds before: survived none of ef326868's 5 deaths and lost factory 8 at every rate and factory 3 at 1200 -- reverted, not run. In run 13466's factory 5, 6, 7 and 8 the guard refused swaps in the last seconds of the game (factory 8 at 4109, 4130, 4151, 4169): one-swap lines the judge counted as paying their three by their own fall (w3=1p1), refused by the guard because no swap of the line was left to press, repaired to a neighbouring pair and chosen again.
   A68de081 (the survival beam 16 deep, 60 wide, widened while no line lives) on run 13466's 11 losses from three seconds before, 1000-1550: ef326868 lost 5 of the 44 (factory 4 at every rate, factory 6 at 1200), a68de081 10 (factory 4 and factory 8 at every rate, factory 3 at 1200) -- it survived 1 of the loser's 5 and lost 6 the loser lived: reverted, not run. Most of run 13466's losses do not reproduce from three seconds before at any rate.
   Finish 17 on base 511 (ef326868, run 13466 -- the survival search never answers with a three its line does not pay off: 5 wasted threes, 198 followed through, 0 divergences; combo_storm 6 -- 2510, 12504 --, factory 0 -- 1401, 4175, 4244, 4566, 4988, 7284, 14832, 16036 --, large_garbage 7 -- 14571 --, endless 4/4). Factory's losses each end on decisions whose lines the clock stopped the judge on before it judged them (DROP_UNJUDGED), the hold left, with 26-60 panels.
   Run 13423's 15 losses walked back (find, 1000-1550): 8 live taken over a second before at every rate on 9f4e608d itself (combo_storm 1, 2, 3, 5, factory 1, 3, large_garbage 6, 8 -- decided by timing, not reproduced); 7 reproduce, from factory 2 543, factory 4 1026, factory 5 4623, factory 7 11102, factory 8 2914, large_garbage 2 18662, large_garbage 4 8486 -- each with the survival line cut as wasting a three. From there ef326868 (the survival search pays its threes) survives 11 of the 21 rates 9f4e608d lost: factory 2, factory 4 and large_garbage 2 at every rate, factory 5 at 1550; factory 7, factory 8 and large_garbage 4 lost as before, factory 5 lost at 1200 where 9f4e608d lived.
   Finish 13 on base 511 (9f4e608d, run 13423 -- main's sources with the three removal, a three its own line pays off no waste in the judge, the guard and the count: 3 wasted threes, 203 followed through, 0 divergences; combo_storm 4 -- 8197, 9488, 15313, 20945 --, factory 1 -- 1202, 1205, 3077, 3967, 4822, 11256, 17974 --, large_garbage 4 -- 8585, 12439, 15065, 18905 --, endless 4/4). Combo_storm's losses each with 38-46 panels and the lines that clear cut as wasting a three. Run 13402's five losses replayed on 9f4e608d at 1000, 1200, 1400 and 1550: 0 of 20, as b6899d0a.
6. **Fill, finish them and switching 28/28 at level 11, twice in a row** -- the 24 garbage games and the 4 endless; switching (5-30 s,
   every direction) with the switches happening. These are the modes measured (the owner: everything is fill now); build, big chain
   and pressure are not run.
   **The runs and the seeds (the owner):** a run is the 28 games, one round (`rounds` [1]) -- never two rounds in one run. A build is run
   a second time in a row only after it played 28/28; a run with a loss is followed by a change, never by the same build again. Each mode is
   played on seeds of its own, never another mode's -- gambit-24.yml `seed` (PA_SEED = base*100 + pattern*10 + game), finish them base
   141, switching 143, fill 147. A mode's runs replay its own seeds, so builds are compared on the same games; a mode is done only once
   it has also played 28/28 on seed bases it has never played -- a fix that holds only on the seeds it was made on is no fix (the
   owner: it has to work on new seeds, and in bad runs).
   **New seeds, once each (the owner: fix, then move to the next seed -- no more twice in a row, once is enough):** each mode plays a
   seed base it has never played (finish them 201, switching 203, fill 207, then the next unplayed base of its own); a loss there is
   followed by a change and that base again -- never the same build twice (the owner: never rerun on the same build); one 28/28 on it
   moves the mode on to its next unplayed base. Finish them 28/28 on base 201 (4eb2dc7e, run 5552); fill 28/28 on base 207 (4eb2dc7e, run 5573); switching 28/28 on base 203 (47bedc3a, run 5671 -- one frame over the think budget, 13.6 ms, a board load of 24 rows preempted five times); switching 28/28 on base 213 (93091e33, run 5801 -- one frame over the think budget, 8.7 ms); fill 28/28 on base 217 (93091e33, run 5819); finish 28/28 on base 211 (9031bec1, run 5834). Finish 28/28 on base 221 (3c36619c, run 5851); fill 28/28 on base 227 (3c36619c, run 5870); switching 28/28 on base 223 (b2626639, run 5942). Fill 28/28 on base 237 (be95dec2, run 6200); switching 28/28 on base 233 (78929521, run 6313); finish 28/28 on base 231 (56732d4e, run 6456). Finish 28/28 on base 241 (2e9a0b53, run 6468); fill 28/28 on base 247 (2e9a0b53, run 6481); switching 28/28 on base 243 (2e9a0b53, run 6501). Fill 28/28 on base 257 (efc79592, run 6541); fill 28/28 on base 267 (fd189920, run 6629); finish 28/28 on base 251 (b07f0dde, run 6665); switching 28/28 on base 253 (90cd179a, run 6686). Fill 28/28 on base 277 (90cd179a, run 6702). Switching 28/28 on base 263 (5e41d969, run 6772). Fill 28/28 on base 287 (a8de57fe, run 6855). Switching 28/28 on base 273 (a8de57fe, run 6887). Fill 28/28 on base 297 (e795565e, run 6910). Fill 28/28 on base 307 (1a3f1044, run 6965). Fill 28/28 on base 317 (65718902, run 7095). Finish 28/28 on base 261 (154101b0, run 7115). Fill 28/28 on base 327 (154101b0, run 7153). Finish 28/28 on base 271 (86a9ba29, run 7238). Switching 28/28 on base 283 (5d2c595e, run 7255; main's 154101b0 27 there). Finish 28/28 on base 281 (5d2c595e, run 7305). Pattern live_r3359 8/8 (5d2c595e, run 7298). Switching 28/28 on base 293 (d3285b45, run 7370). Switching 28/28 on base 303 (715eabcf, run 7443). Finish 28/28 on base 291 (0cbb99e1, run 7481). Finish 28/28 on base 301 (c0cce375, run 7498: eights 128 against 62-73). Fill 28/28 on base 337 (1f23ba88, run 7513: 4x and longer 290 against 231). Switching 28/28 on base 313 (2b65cf81, run 7556). Fill 28/28 on base 347 (e59e42a3, run 7642). Switching 28/28 on base 323 (e59e42a3, run 7658). Fill 28/28 on base 357 (dcd65c8f, run 7697). Finish 28/28 on base 311 (dcd65c8f, run 7759: eights 159, 8+ 1.08 a minute). Switching 28/28 on base 333 (227555ed, run 7889). Finish 28/28 on base 321 (227555ed, run 7906). Switching 28/28 on base 343 (debad599, run 7966). Finish 28/28 on base 331 (da318820, run 7977). Fill 28/28 on base 367 (d796c5a1, run 8028). Switching 28/28 on base 353 (b52a40c2, run 8070). Fill 28/28 on base 377 (b52a40c2, run 8086). Switching 28/28 on base 363 (b52a40c2, run 8131). Switching 28/28 on base 373 (b52a40c2, run 8216). Finish 28/28 on base 341 (8ffccece, run 8239). Finish 28/28 on base 351 (8ffccece, run 8294). Switching 28/28 on base 383 (454ec9c8, run 8322). Finish 28/28 on base 361 (8ffccece, run 8345). Finish 28/28 on base 371 (8ffccece, run 8405). Fill 28/28 on base 387 (b5b2b6da, run 8504). Switching 28/28 on base 393 (47051be9, run 8586). Finish 28/28 on base 381 (d9e29933, run 8664). Switching 28/28 on base 403 (d9e29933, run 8702). Fill 28/28 on base 397 (8e471552, run 8805 -- its report wrote up the 13 games played in the run; the 15 played again as runs of their own were summarized from their artifacts with gambit_summary.js). Finish 28/28 on base 391 (8e471552, run 8830 -- its report wrote up 15 games; all 28 summarized from their artifacts). Switching 28/28 on base 413 (6442aaed, run 8905). Finish 28/28 on base 401 (6442aaed, run 8988). Finish 28/28 on base 411 (6442aaed, run 9045). Finish 28/28 on base 421 (6442aaed, run 9084). Finish 28/28 on base 431 (6442aaed, run 9114). Finish 28/28 on base 441 (bc898273, run 9193; 6442aaed lost three factory games there, run 9128). Fill 28/28 on base 407 (bc898273, run 9167 -- 27 in its report, the 28th played again after its runner's install failed, summarized from its artifact; 6442aaed lost combo_storm 3 there, run 8956). Finish 28/28 on base 451 (2082d727, run 9231: 77 wasted threes, 0.46 a minute, against 122 on 441). Fill 28/28 on base 417 (4c024c70, run 9265: 115 wasted threes, 0.69 a minute, against 145 on 407). Switching 28/28 on base 423 (bc898273, run 9143; 6442aaed lost two there, run 9017). Switching 28/28 on base 433 (bc898273, run 9215). Switching 28/28 on base 443 (80c3c98c, run 9309: 102 wasted threes, 0.61 a minute, against 145 on 423).
   Finish 28/28 on base 461 (f06017a5, run 9336: 38 wasted threes, 0.23 a minute, against 122 on 441; 319ab45a lost three there, run 9283 -- cases run9283_*).
   Switching 28/28 on base 453 (b29862a1, run 9400: 55 wasted threes, 0.33 a minute, against 102 on 443).
   Switching 26 on base 463 (b29862a1, run 9414: large_garbage 7 lost at 3724, case run9414_large_garbage_7, lost from 3624 -- the panels' cut took out a line lost at 190 on the strength of a break the reach then took out, and the hold left was lost at 80; factory 5 lost at 18441, case run9414_factory_5, not lost from a takeover a second before; 60 wasted threes).
   Switching 28/28 on base 463 (98c07c97, run 9438: 70 wasted threes, 0.42 a minute).
   Finish 27 on base 471 (98c07c97, run 9463: combo_storm 6 lived; large_garbage 6 lost at 10837, case run9463_large_garbage_6_finish_them, lost from 10660 and 10740 -- a break in progress kept, lost at 250 alone and at 83 played on, over a line lost at 366 and 447 played on, the window then empty; 25 wasted threes). Switching 28/28 on base 473 (98c07c97, run 9487: 83 wasted threes, 0.50 a minute) -- switching clean twice in a row on 98c07c97.
   Fill 28/28 on base 427 (98c07c97, run 9495: 125 wasted threes, 0.75 a minute, against 147 there on 44c55957).
   Finish 26 on base 471 (212f5c50, run 9513: large_garbage 6 lived; combo_storm 6 lost at 721, case run9513_combo_storm_6_finish_them, lost from 318 -- the opener's planned 4 fired at 326 over a break of 8 cells living longer played on, 382 against 350; factory 5 lost at 3424, case run9513_factory_5_finish_them, not lost from a takeover a second before; 29 wasted threes).
   Finish 26 on base 471 (79c89733, run 9526: combo_storm 6 lost at 722 -- played whole from frame 30 at three rates it lives 2 of 3 on 79c89733 and on 98c07c97 alike; large_garbage 1 lost at 20473, not lost from a takeover a second before; 30 wasted threes). Main's b52a40c2 on the same base: 27 (run 9542: factory lost at 13573; 174 wasted threes, 1.06 a minute; the mode passed over in 65 decisions, against 147-179 on the branch).
   Fill 27 on base 437 (975a4e38, run 9563: large_garbage lost at 11676; 101 wasted threes, 0.62 a minute, against 125 on 427). The mode passed over: 145-151 a finish run already on 6442aaed and bc898273, before the wasted-three work, 65 on main's b52a40c2 -- the keys that pass it over are the plan kept, the panels kept for the next break and the flatness floors.
   Finish 22 on base 512 (59f6c81f, run 11124 -- DIAGNOSTIC, reverted: the branch with no wasted-three filter and no press guard: 14 wasted threes; combo_storm 5, factory 6, large_garbage 7, endless 4 -- the survival the branch lost against main is not the three's filter or guard).
   Finish 27 on base 512 (main's c4559764, run 11109: 161 wasted threes; combo_storm 8, factory 7, large_garbage 8, endless 4 -- main's 28 on 511 was no chance: the branch is about six games behind it).
   Finish 23 on base 511 (ea95f198, run 12176 -- 68d453d6's survival search without the judge's test at acceptance: 0 wasted threes; combo_storm 6, factory 5, large_garbage 8, endless 4). The three cases at 900-1550: 18 of 24.
   Finish 22 on base 511 (e85b213a, run 12155 -- the survival search with no three filter, the decision's judge alone: 0 wasted threes; combo_storm 5, factory 7, large_garbage 6, endless 4). On run 12142's factory 3 from 14241, run 11985's combo_storm 2 from 20581 and run 12142's factory 4 at 900-1550 it survived 20 of 24 against 68d453d6's 17; the 28 games say otherwise.
   Finish 26 on base 511 (68d453d6, run 12142 -- the survival search's save pass only where the list took something out: 0 wasted threes; combo_storm 8, factory 6 -- 3 lost at 14314, 4 at 18751 --, large_garbage 8, endless 4). Run 11985's combo_storm 2 from 20581 on a runner: eb724b1f lost at every rate to 1300, 68d453d6 survives every rate 900-1550.
   Finish 27 on base 511 (5bc81d42, run 12207 -- a swap the guard refuses moved aside to a neighbouring pair that wastes no three and breaks garbage, chains longer or lives longer, front.c repairSwap; the decision's wasted line moved aside the same way: 1 wasted three -- factory 5 at 10656, let through for the plan's next swap and dropped by a reveal before it; combo_storm 7 -- 2 lost at 8669, nothing living from 8302 --, factory 8, large_garbage 8, endless 4). The 38 cases at 1000-1550: 84 of 152, case for case as 68d453d6.
   Finish 22 on base 511 (8213ac2b, run 12220 -- 5bc81d42 with the colours shown by a guard's let-through counted as known to the plan, front.c unseenOf: 0 wasted threes, 0 divergences; combo_storm 5 -- 1 at 3256, 5 at 17763, 6 at 17439, each with the window at 1-9 actions in its last seconds, spent on breaks under the storm --, factory 6 -- 1 at 21031, 3 at 16872, 29-38 actions in hand --, large_garbage 7 -- 2 at 21026 --, endless 4).
   Finish 24 on base 511 (31da9166, run 12246 -- the guard plays the line in progress's swaps still to key, as follow keys them, before it refuses a three the line pays off later, front.c planFollows: 0 wasted threes, 0 divergences, 35 refused, 16 of them spoiling a chain; combo_storm 5 -- 1 at 13262, 2 at 1774, 6 at 8317, each no break found after its last --, factory 7 -- 5 at 7637, the break search cut by the clock 32 of 33 --, large_garbage 8, endless 4). Run 12220's combo_storm 5 from 17600: 8213ac2b and 31da9166 each survive 1200-1550, lose at 1000.
   Finish 23 on base 511 (57e6e656, run 12256 -- every refused swap moved aside to a neighbouring pair the guard passes, not lost sooner, leaving no garbage whole the board alone breaks: 34 of 40 refusals moved aside, 0 wasted threes, 0 divergences; combo_storm 6 -- 1 at 17979, 8 at 9414 --, factory 6 -- 3 at 11779, 5 at 14734 --, large_garbage 7 -- 7 at 4339 --, endless 4; no refusal in any lost game's last 600 frames, each lost with no break found for 12-40 decisions).
   Finish 23 on base 511 (cfbf0c7a, run 12280 -- under garbage, of two lines lost, the flatter goes first only where it is lost no sooner, rank.c the two well rules: 1 wasted three -- combo_storm 1 at 1892, let through by the guard on the line's swaps four on, the line dropped at 1927 judged lost at 59 for a survive lost at 242 --, 0 divergences; combo_storm 7 -- 4 at 1742 --, factory 5 -- 2 at 10651, 5 at 17713, 8 at 3283 --, large_garbage 7 -- 7 at 6210 --, endless 4). Run 12256's losses taken over a second before at 700-1550: factory 5 and combo_storm 8 survive at every rate, large_garbage 7 and factory 3 at none, combo_storm 1 at 700 only; factory 5's own game began a lineup lost at 262 over a survive lost at 335 on a window of 2 (rank.c 1428).
   Finish 25 on base 511 (c577233d, run 12299 -- the guard plays the line's next swap past the keys planned, one and no further: 0 wasted threes, 0 divergences; combo_storm 7 -- 4 at 5560 --, factory 6 -- 1 at 6593, 5 at 14624 --, large_garbage 8, endless 4).
   Fill 25 on base 477 (c577233d, run 12305: 1 wasted three, 0 divergences; combo_storm 7 -- lost at 2212 --, factory 8, large_garbage 6 -- 1451, 7568 --, endless 4).
   Switching 25 of 27 on base 503 (c577233d, run 12327: 1 wasted three, 0 divergences; combo_storm 7 -- lost at 6260 --, factory 8, large_garbage 6 of 7 -- 9901 --, endless 4).
   Run 12299's combo_storm 4: line 286, a break of 7 swaps two in, put down at 5552 by an answer asked at 5528 whose board held 286's third swap (3,2 at 5554) pressed; the guard refused 3,2 -- its three paid by 286's swaps put down -- and the plan the answer stood on went with it; lost at 5560. The judge never charged the answer's line with that three: made before its first swap.
   Finish 27 on base 511 (c8812819, run 12343 -- a panel shown coming to a clear no longer drops a line committed to the three it has made: 0 wasted threes, 0 divergences; combo_storm 8, factory 7 -- 3 at 20967, a break lost no sooner passed over for the hold --, large_garbage 8, endless 4).
   Fill 22 on base 477 (c8812819, run 12357: 0 wasted threes, 0 divergences; combo_storm 6 -- 5968, 6427 --, factory 6 -- 9323, 18996 --, large_garbage 6 -- 18452, 20449 --, endless 4).
   Switching 23 on base 503 (c8812819, run 12382: 2 wasted threes, 0 divergences; combo_storm 5 -- 2553, 16778, 18335 --, factory 7 -- 11278 --, large_garbage 7 -- 13628 --, endless 4).
   Switching 4 on base 503 (9d10f602, run 12399 -- a three passed only on a payoff the guard saw, the plan's keys and the line's next swap, the judge's word for a payoff further on not taken: 0 wasted threes, 249 refused, 46 threes paid by their lines against 259; every combo_storm, factory and large_garbage game lost, 884-20152). The set-up three a line pays off swaps later is what the breaks are made of: reverted.
   Switching 13 on base 503 (65e86db5, run 12414 -- the judge's word passing a three only where its line has 3 swaps or fewer left: 0 wasted threes, 179 refused, 122 threes paid by their lines; combo_storm 1, factory 1, large_garbage 7, endless 4). Long set-up lines are the breaks too: reverted. The guard taking the judge's word for any line: 22-27 a run, 0-2 wasted.
   Switching 23, fill 22, finish 25 on bases 503, 477, 511 (7834ea2e, runs 12427, 12446, 12478 -- a committed line let go where the decision finds a step of it gone: 2, 2 and 1 wasted threes, 0 divergences). The three is lost either way and more of them were: reverted.
   The refusals at the press of runs 12427-12478 (191 logged): 43 a later swap of a line the judge saw pay its three, refused as no line going on -- 12 of them the line in progress itself with swaps still to key: an answer that holds and hands its line on (carry_wait) had no line record, so the guard found no line going on and the link to the line it carried on was lost.
   Finish 27, switching 22, fill 21 on bases 511, 503, 477 (d4f03e2d, runs 12496, 12514, 12543 -- a line handed on by a hold its own record: 0 wasted threes in each, 0 divergences; 37, 60 and 84 refused at the press).
   Finish 24, switching 25, fill 24 on bases 511, 503, 477 (786ce4bc, runs 12561, 12581, 12592 -- a chain pays a three only past the one the board makes on its own from the swap that made it, the guard's test: 0 wasted threes in each, 0 divergences; 29, 59 and 94 refused at the press). Run 12543's factory 2 from 10395 (10 s before its loss) survives on d4f03e2d at 1465, 3000 and 6000.
   Finish 24, switching 22, fill 24 on bases 511, 503, 477 (accb4d69, runs 12609, 12624, 12636 -- the line in progress put down for one lost later by half its own life where that is under a break's time, rank.c carriedKept: 0 wasted threes in each, 0 divergences; 43, 58 and 88 refused).
   Finish 22, switching 22, fill 22 on bases 511, 503, 477 (c93ee394, runs 12660, 12670, 12697 -- under garbage, two boards played on less than a break's time apart read with each line's walk charged eight frames an action past two breaks' walks of window, rank.c windowCharge: 0, 0 and 1 wasted threes, 0 divergences; the decisions made with 0-5 actions left 9%, 8%, 8%, as before -- reverted).
   Finish 23, switching 22, fill 25 on bases 511, 503, 477 (75fd63d7, runs 12717, 12744, 12762 -- on 786ce4bc's order, the board played on deciding only past a third of a break's time, the floors after it deciding closer: 0 wasted threes, 0 divergences).
   Switching 24, finish 24, fill 25 on bases 503, 511, 477 (16f7fb5c, runs 12799, 12841, 12869 -- under garbage a level line lost no sooner than the hold on its own board that leaves the garbage resting lower is no idle line, rank.c shapeBetter: 0 wasted threes, 0 divergences; combo_storm 8, 7, 8, factory 6, 5, 5; the hollow under the garbage 10 cells as before, level lines 2% of decisions as before).
   Finish 24, switching 24, fill 25 on bases 511, 503, 477 (44f4b055, runs 12887, 12912, 12932 -- the tower, perch, edge and hollow floors before the board played on: 1, 3 and 0 wasted threes, 0 divergences; factory 6, 7, 7, combo_storm 8, 5, 7; two of switching's three a survive line's threes let through on its break and put down by a floor before the three owed was asked, factory 7, 12037-12076).
   Switching 24, finish 23, fill 25 on bases 503, 511, 477 (d85cfbc3, runs 12960, 12984, 13019 -- the three owed asked before the floors: 0, 0 and 3 wasted threes, 0 divergences; fill's three a break line's first threes let through on its 24 cells, dropped after its fourth swap, combo_storm 1, 14053-14111 -- the floors put back after the board played on, 44f4b055 and d85cfbc3 reverted).
   Finish 26, switching 24, fill 25 on bases 511, 503, 477 (7183b970, runs 13039, 13063, 13084 -- on 16f7fb5c's order, where nothing lives the policy's own move before the hold unless the hold's board played on is lost a third of a break's time later, rank.c policyMove: 0, 1 and 0 wasted threes, 0 divergences; factory 8, 6, 8, combo_storm 6, 7, 6; the key decided 15 of switching's 25637 decisions; switching's three held by the guard 16 frames beside landing garbage and pressed once it saw none, combo_storm 3, 20094-20110).
   Switching 25, finish 24, fill 20 on bases 503, 511, 477 (19244943, runs 13132, 13167, 13195 -- a dry spell's question asked up to 45 frames ahead: 1, 0 and 2 wasted threes, 0 divergences; never asked so -- the hold's answer leaves its keys' frame ahead, and the lead was read only past it: the search's share on holds under garbage with no break found 194 ms median, as before).
   Fill 24, switching 24, finish 24 on bases 477, 503, 511 (7de0a3c9, runs 13234, 13265, 13295 -- the dry spell's lead taken whatever frame the hold's keys end on: the search's share on holds under garbage with no break found 378-446 ms median, against 194; 1, 0 and 0 wasted threes, 0 divergences, 1 frame over the think budget; breaks the live search missed 3, 1, 0 -- more search time is not what the losses lack. Fill's three: an 11-swap break's second swap let through, its third keyed three frames on while the second still swapped, no keys, the three not yet matched so not owed, the line dropped -- combo_storm 7, 890-893).
   Fill 23 on base 477 (9a992ea7, run 13315 -- a three the guard let through owed from its press, its next swap's panels still swapping waited for: 0 wasted threes, 0 divergences).
   Fill 24 on base 477 (09c42c1f, run 13340 -- garbage on its way and none on the board, the line ready once it lands before the mode's lines: 0 wasted threes, 0 divergences).
   THE BRANCH'S ORDER PUT BACK TO MAIN'S (the owner: the ask was the threes, not more rules): every build from 786ce4bc to 09c42c1f played 66-75 of 84, inside one run's swing, on rules added to the order; and the branch was already about six games behind main before them (run 11124 against 11109). From here Gambit is main's (c4559764) with the three taken out only: the press guard tests every swap and lets no three through as a save, a refused swap is moved aside to a neighbouring pair the guard passes (front.c repairSwap), and the order cuts every line that wastes a three -- no save, none on the opener's or the carried line, none on the way to a lone break (decide.c) -- so the decision chooses only lines the guard lets through.
   Finish 1 on base 511 (01375e00, run 13365 -- main's order with the guard on every swap, no save, every line making a three cut: combo_storm 0, endless 0, factory 0, large_garbage 1; 2 wasted threes, 154 refused). Main's order lives on its saves: its judge counts every three that breaks nothing as wasted, the ones its own line's break or chain pays included, and with none let through the stack is never cleared -- endless lost 4 of 4 to its own rise. The branch's three work -- a three its own line pays let through and the line pressed to the payoff, the survival search turning a three into a four, a chain or a break -- is what keeps it alive; back to the branch at 786ce4bc, the rules added since taken out, with the three owed from its press kept (9a992ea7's front.c).
   Finish 22 on base 511 (b6899d0a, run 13402 -- 786ce4bc's sources with the three owed from its press: 0 wasted threes, 0 divergences; combo_storm 5, factory 7, large_garbage 6, endless 4). Each loss made a case (run13402_*) and walked back on gambit-breakpoint.yml (find, rates 1000-1550) to the takeover it is lost from: the fix is held to those.
   Run 13402's losses walked back (find, 1000-1550): combo_storm 3 lost from 6714 at every rate, combo_storm 5 from 11941, factory 4 from 4214, large_garbage 4 from 3236, large_garbage 8 from 11103; combo_storm 8 from no takeover. Combo_storm 5: from 11895 it flattens at 11940 (level 54, hold 50) and a break of 32 follows at 11985; from 11897 the board played on holds at 11942 (both 48) and it is lost -- the goal's never idle passed over. 1a230ccd (never idle before the board played on, the window a break's walk): from those takeovers, 0 of 20 against b6899d0a's 0 of 20, every loss on the same frame -- the window at 13 actions, a break's walk never left, the key never asked.
   De102db2 (never idle with a short walk let through): 0 of 20 again, every loss on the same frame as b6899d0a's. At 11942 the hold and the level are both lost at 48 on their own boards; the level's walk charged (lostOf), the test of the answers (test/main.c, a line lost a break's time sooner than one offered) counts it the sooner -- the survivor flattened at 11940 only because its level stood 4 frames longer, 54 against 50. A knife's edge, not a rule passed over: both reverted, the sources back to b6899d0a's.
   Run 11985's two losses (0c498507, finish 26): factory 1 and combo_storm 2 live from a second before the loss on 0c498507 itself (factory from 4080 and 4092, combo_storm from 20581) and are lost from 4100 and 20615, where every build replayed is lost alike and the replay's decisions after the takeover are cut before they judge anything. Live, factory 1 dropped the survival line as a wasted three at every decision from 4048 to 4098 (svw=1:2:0); combo_storm 2 dropped a break of 28 in progress at 20559 (a colour the slab revealed came to a clear) and the decision asked again at 20572 judged nothing. eb724b1f (the survival search held to the judge's threes) changes neither case.
   Finish 20 on base 511 (1ed97f70, run 12099 -- the line's due frame unclamped in a pair's wait: reverted, e4ce65ae).
   Finish 23 on base 511 (b8064932, run 12067 -- the survival beam begins 60 wide: 0 wasted threes; combo_storm 6, factory 6, large_garbage 7, endless 4). Run 12055's losses at their breakpoints: large_garbage 7 lost from 15687 (lives from 15686), large_garbage 8 from 6788 (6785), combo_storm 4 from 20582 (20577); on b8064932 large_garbage 7 lives from 15687, the other two lost as before.
   Finish 25 on base 511 (fdc5ba8f, run 12055 -- the loss frame asked once, its answer pressed out: 0 wasted threes; combo_storm 7, factory 8, large_garbage 6, endless 4). Run 12037's losses at their breakpoints: factory 5 lost from 7586 (lives from 7572: a break of 24 found there), factory 1 from 11519 (lives from 11503); the other three live from a second before.
   Finish 23 on base 511 (c305e234, run 12037 -- a frame asked sooner for a board lost is asked once: 0 wasted threes; combo_storm 6, factory 5, large_garbage 8, endless 4). Run 12013's three losses each live taken over a second before, on a runner's work and at 1100; combo_storm 1 and factory 1 had asked one frame up to 13 times in their last second, each answer replanning the line in hand.
   Finish 25 on base 511 (7c01cc7c, run 12013 -- the survival search never answers with a line whose later swap leaves the rise a three: 0 wasted threes; combo_storm 6, factory 7, large_garbage 8, endless 4; lines not played out 13.5% of the window). At the breakpoints, thinking on a runner's work: run 12004's large_garbage 7 from 18250 and run 11994's factory 7 from 1845 lost by the build before, live on 7c01cc7c; run 12004's factory 5 and large_garbage 2 live on both, and die on both at 1100 work a ms.
   Finish 25 on base 511 (d8e25614, run 12004 -- near the loss too the line in progress kept over one lost less than a break's time later where it is lost after its last swap: 0 wasted threes; combo_storm 8, factory 7, large_garbage 6, endless 4). Run 11994's losses at their breakpoints, thinking on a runner's work: factory 7 lost from 1845, lives from 1834; factory 4, factory 5 and large_garbage 7 live from a second before; on the runner's clock (949-1436 work a ms) each lost 1 of 3.
   Finish 24 on base 511 (a1c16ae5, run 11994 -- every later swap of a line in the rows the rise reaches tested for the rise's three: 0 wasted threes; combo_storm 8, factory 5, large_garbage 7, endless 4; lines not played out 14.5% of the window). Run 11985's combo_storm 2 at its breakpoint: lost from 20615, lives from 20581 -- the level line in progress put down at 20615 for a line lost 9 frames later.
   Finish 26 on base 511 (0c498507, run 11985 -- the judge's three test lands the garbage on its way; the line in hand keyed on its judged frame waits for its pair as the judge did; a commitment the guard began is never ended for an answer: 0 wasted threes; combo_storm 7, factory 7, large_garbage 8, endless 4).
   Finish 24 on base 511 (153e9e4d, run 11971 -- the commitment ends only before its three is made: 4 wasted threes -- factory 1's, the commitment ended between the guard letting the three through and its match; large_garbage 1's three, a break line's last swap keyed 5 frames past its judged frame, its pair held by its own clear past a reaction; combo_storm 6, factory 7, large_garbage 7, endless 4; lines not played out 14.9% of the window).
   Finish 25 on base 511 (7c82da81, run 11955 -- the commitment ends only where the line cannot pay before its board is lost; on a calm board the line in progress played out before a line that lives: 2 wasted threes, both combo_storm 6's, lines whose threes were made let go by the commitment's end; combo_storm 6, factory 7, large_garbage 8, endless 4; 1151 lines not played out, from 1266).
   Finish 20 on base 511 (5179fb18, run 11914 -- the line in progress owing a three kept, and its commitment held, where it pays a break's time before its board is lost: 1 wasted three; combo_storm 7, factory 2, large_garbage 7, endless 4; factory's losses its window run down under few breaks, four before frame 4700).
   Finish 25 on base 511 (24ceb7fe, run 11891 -- the line in progress ranked with its threes paid as carriedCand pays them: 1 wasted three, combo_storm 6's, a line in progress owing it cut by garbage unforeseen and put down for one lost later; combo_storm 7, factory 7, large_garbage 7, endless 4).
   Finish 24 on base 511 (ce64058d, run 11869 -- the judge's rise three counted as the press guard counts it: 0 wasted threes; combo_storm 7, factory 6, large_garbage 7, endless 4; 38 swaps refused at the press).
   Finish 23 on base 511 (e9518d21, run 11852 -- a line's first three paid where the swap that pays it is pressed within the guard's plan look: 0 wasted threes; combo_storm 7, factory 5, large_garbage 7, endless 4; carried lines dropped as a wasted three 528 actions, from 746; 40 swaps refused at the press, from 61).
   Finish 21 on base 511 (7f59de41, run 11822 -- every swap pressed logged, play as 0adf801a: 0 wasted threes; combo_storm 5, factory 5, large_garbage 7, endless 4).
   Finish 20 on base 511 (0adf801a, run 11808 -- a dig for a break leaves the window the break it digs for and the next: 0 wasted threes; combo_storm 6, factory 4, large_garbage 6, endless 4; factory 3 survived, three of the eight losses in the game's last 3000 frames).
   Finish 22 on base 511 (6cf47b43, run 11794 -- the line in progress gives way to the mode's earlier entry or the hold only where they are not lost a break's time sooner: 0 wasted threes; combo_storm 6, factory 4, large_garbage 8/8, endless 4; plans that collapse 1.9%, 1 of 6 losses with one in its last 300 frames. Factory 3 lost at 807 as at 801 in run 11571: the opening's window spent from 44 to 27 on digs, its break of six swaps then cut by the window).
   Finish 24 on base 511 (f07c6fc5, run 11772 -- the press guard holds a swap the judge saw no three in before refusing it: 0 wasted threes; combo_storm 6, factory 6, large_garbage 8/8, endless 4; none of its 4 losses had a refusal in the 150 frames before it).
   Finish 22 on base 511 (f1e995a8, run 11756 -- ff78ff5c's play, the guard's refusals logged by the swap's place: 1 wasted three; combo_storm 7, factory 3, large_garbage 8/8, endless 4. Of 52 refusals logged, 33 on the answer's own first swap or its second where the judge saw no three in it).
   Finish 24 on base 511 (ff78ff5c, run 11739 -- a question asked sooner where the board is lost before an answer could act; the survival search's widening back to four times: 0 wasted threes; combo_storm 7, factory 5, large_garbage 8/8, endless 4). Of the 37 losses of runs 11614-11739, 14 had the press guard refuse a swap in the 150 frames before the loss, 15 of those 19 refusals the rise's three on a swap the judge saw none in.
   Finish 21 on base 511 (5ffb1905, run 11732 -- the survival search begun twice as wide with 250 ms, widened to eight times: 0 wasted threes; combo_storm 6, factory 4, large_garbage 8/8, endless 3. Endless 1 lost at 2134: its survival line judged living from the board asked at 2079 and taken at 2104, its first swap keyed for 2142, the board lost at 2132).
   Finish 23 on base 511 (910ab7c4, run 11721 -- a line's second swap tested for the rise's three as its first is: 0 wasted threes; combo_storm 7, factory 6, large_garbage 6, endless 4; lines in progress taken out for the rise's three 42, against 52).
   Finish 24 on base 511 (3ae078a8, run 11710 -- 164a540a's play, logging the line in progress taken out as a wasted three (cw3=): 0 wasted threes; combo_storm 7, factory 6, large_garbage 7, endless 4. Of 212 taken out, 173 had no break, chain or combo of four after their three; of the 170 alive, 113 failed a first-swap test on the swap that had been their second -- 61 a three it makes for nothing, 52 a three it leaves the rise).
   Finish 23 on base 511 (164a540a, run 11697 -- 125c0ed3 with the line in progress kept over the top: 0 wasted threes; combo_storm 6, factory 5, large_garbage 8/8, endless 4; 16.7% on lines not played out, 758 held over).
   Finish 20 on base 511 (a0b01345, run 11680 -- a line in progress's own clears under way pay its threes; the window's cuts hold it again: 0 wasted threes; combo_storm 4, factory 5, large_garbage 7, endless 4; 16.4% on lines not played out, 599 held over, 772 a wasted three).
   Finish 20 on base 511 (7e95dc10, run 11669 -- the line in progress kept over the top is the top: 0 wasted threes; combo_storm 5, factory 5, large_garbage 6, endless 4; 15.8% of actions on lines not played out, against 17.1).
   Finish 20 on base 511 (1e31dcf0, run 11654 -- a line begun is finished, none of the cuts it was held to when begun taking it out: 2 wasted threes; combo_storm 5, factory 4, large_garbage 7, endless 4; 17.1% of actions on lines not played out, 1260 of them held over -- the hold put first 92 times over a line in progress that beat it head to head).
   Finish 22 on base 511 (3d011dbb, run 11637 -- a dig for a break leaves the window the break it digs for and the next: 0 wasted threes; combo_storm 4, factory 6, large_garbage 8/8, endless 4; 17.3% of actions on lines not played out).
   Finish 23 on base 511 (7ca22ccf, run 11622 -- a hold lost inside a break's time gives way to a line lost later: 0 wasted threes; combo_storm 7, factory 4, large_garbage 8/8, endless 4). Across runs 11408-11622 factory 3 lost 9 of 12: its early losses the opening's window spent on digs, then a break of 10 swaps the window could not finish. About 17% of every run's actions go to lines not played out.
   Finish 26 on base 511 (125c0ed3, run 11614 -- the line in progress judged by its threes' own payoff window (THREE_FOLLOW of each three), the reserve counted at rest again: 0 wasted threes; combo_storm 7, factory 7, large_garbage 8/8, endless 4).
   Finish 20 on base 511 (55969bf4, run 11593 -- under garbage, the window's reserve counted by the last frame a break can begin: 2 wasted threes; combo_storm 7, factory 3, large_garbage 6, endless 4. 773 actions spent on lines in progress taken out as a wasted three).
   Finish 25 on base 511 (a9ead5b0, run 11571 -- a break lost later than the hold ranks before it by any margin: 0 wasted threes; combo_storm 7, factory 6, large_garbage 8/8, endless 4. Of the losses, factory 3 at 801: the window spent from 47 to 28 on walks, readiness and levels that broke nothing with the board dying, its break then cut by the empty window).
   Finish 25 on base 511 (a713c062, run 11558 -- the survival search's next two answers, each begun by a swap of its own, judged where the judge takes its first out: 0 wasted threes; combo_storm 7, factory 6, large_garbage 8/8, endless 4).
   Finish 24 on base 511 (ce8024bc, run 11552 -- the survival line's lean pass held to the same three rules: 0 wasted threes; combo_storm 6, factory 6, large_garbage 8/8, endless 4).
   Finish 21 on base 511 (e07b1f01, run 11537 -- no survival line begins with a swap that leaves the rise a three: 0 wasted threes; combo_storm 5, factory 5, large_garbage 7, endless 4. Survival lines dropped as a wasted three: 2551 a three not followed through, 352 a combo the mode does not ask, 35 a three the rise makes, against 193 on bc7095d6's run).
   Finish 26 on base 511 (bc7095d6, run 11518 -- a survival line's step pays only what was owed before it, and its settle counts: 0 wasted threes; combo_storm 7, factory 7, large_garbage 8/8, endless 4. Replayed on 200 decisions of run 11497 that dropped the survival line, its line clean on 52 of 65 asked, against 47).
   Finish 15 on base 511 (99cf755c, run 11497 -- a survival line's three paid only by a chain or combo bigger than the board's own: 0 wasted threes; combo_storm 5, factory 1, large_garbage 5, endless 4. The survival line offered in 21587 decisions, dropped as a wasted three in 5040: 4562 its three not followed through (judge.c), 311 a combo the mode does not ask, 193 a three the rise makes. Replayed, a step's chain paid its own three in the survival search where the judge credits only a later step's).
   Finish 20 on base 511 (c4f8cf3f, run 11483 -- the survival search 16 swaps deep, widened to twice and four times its width with the time left: 0 wasted threes; combo_storm 3, factory 5, large_garbage 8/8, endless 4. In the last 600 frames of its losses the survival line was offered 258 times and dropped as a wasted three 78 times).
   Finish 21 on base 511 (1a023f40, run 11471 -- a break pays a survival line's three only past what standing still breaks: 0 wasted threes; combo_storm 3, factory 7, large_garbage 7, endless 4). The survival search on the logged boards of run 11448's lost games (1295 where the game's search found no line living): a line living with no three on 200 at 900 ms, 16 deep, 120 wide; with a three only on 46; on none either way 1049. Of the 200, the game's shape (10 deep, 30 wide) finds 75 at 110 ms and 76 at 400 ms; 16 deep 92; staged 16 deep, widened with the time left, 94 at 110 ms, 121 at 200, 159 at 400 -- decisions give the searches 200-600 ms.
   Finish 18 on base 511 (3a7a7199, run 11448 -- the survival search holds an owed three to the judge's payoff (THREE_TIMELINE): 0 wasted threes; combo_storm 6, factory 1, large_garbage 7, endless 4).
   Finish 21 on base 511 (105a1849, run 11432 -- the saves the no-three rule takes out logged (forgone=): 0 wasted threes; combo_storm 8/8, factory 2, large_garbage 7, endless 4. 1173 decisions where a line taken out for its three outlived every line kept by a break's time; the nearest four offered in 131 of them, as good as the three in 5 -- the escapes the searches find are threes: survive 372, entry 264, lineup 106, clear 89).
   Finish 19 on base 511 (5fac0fbd, run 11408 -- the hold first gives way to a line bringing the next break nearer: 0 wasted threes; combo_storm 7, factory 3, large_garbage 5, endless 4; the hold gave way about as often -- factory alone swings 2 to 7 of 8 run to run on builds this alike).
   Finish 19 on base 511 (fffb1654, run 11390 -- the hold first gives way to a four nearer or a row flatter: 0 wasted threes; combo_storm 5, factory 2, large_garbage 8/8, endless 4; the hold gave way no more often -- reverted).
   Finish 23 on base 511 (c61cc4d4, run 11377 -- the hold's giving way logged (holdWhy): 0 wasted threes; combo_storm 7, factory 6, large_garbage 6, endless 4. Of the lines beside a hold first: 12165 no better board, 7009 the window's reserve, 1070 lost sooner, 644 the answer's sooner).
   Finish 20 on base 511 (0b3428d5, run 11356 -- a three's payoff within the frames foreseen whole (THREE_TIMELINE 151): 0 wasted threes; combo_storm 6, factory 4, large_garbage 7, endless 3).
   Finish 21 on base 511 (aac068cf, run 11338 -- a three's payoff within 6 swaps of it: 0 wasted threes; combo_storm 5, factory 6, large_garbage 6, endless 4).
   Finish 17 on base 511 (0db5f4a1, run 11305 -- a three followed through only within 3 swaps of its own: 0 wasted threes; combo_storm 5, factory 4, large_garbage 4, endless 4 -- the long digs whose early three their own break pays are what the board lives on).
   Finish 25 on base 511 (0d75d25e, run 11285 -- the nearest four with no three on the way offered every decision on a board at rest: combo_storm 7, factory 6, large_garbage 8/8, endless 4; 2 wasted threes, both early threes of long break lines (11 and 17 swaps) put down before their payoff).
   Finish 23 on base 511 (3aae5d5d, run 11262 -- zip and flatten: a four held in reserve (FOUR_READY) measured on every line and kept over the hold: 0 wasted threes; combo_storm 5, factory 7, large_garbage 7, endless 4).
   The bisect of the 95 builds since main on base 512: 98c07c97 28, a4438fc2 27, cd76b9c3 27 (5 wasted threes), eed8348b 26 (4), ad53e9f3 0 (no three a save), c711cacf 5, ea8631c6 15 -- the survival lost with the saves.
   Finish 21 on base 512 (98bddb19, run 11095 -- the same build on a second base, to read it past one run's noise: 1 wasted three; combo_storm 7, factory 5, large_garbage 5, endless 4).
   Finish 22 on base 511 (98bddb19, run 11074 -- a bigger break puts the line in progress down only while the window holds two breaks' walks: 0 wasted threes; combo_storm 5, factory 5, large_garbage 8/8, endless 4).
   Finish 21 on base 511 (5c45ba48, run 11053 -- the hold ranked first gives way to a line no worse that leaves the board better for the next break (293 decisions): 0 wasted threes; combo_storm 4 -- two lost in the opener at 795 and 1212, the window spent from 76 to 2 in 500 frames of breaks begun and put down --, factory 5, large_garbage 8/8, endless 4).
   Finish 22 on base 511 (fefd616e, run 11026 -- the move in hand where nothing lives is the best ranked break lost no sooner than the hold: 0 wasted threes; combo_storm 5, factory 6, large_garbage 7, endless 4; 6 starved decisions pressed a move in hand, as before -- most starved ones already had a line in hand).
   Finish 23 on base 511 (6c4503ff, run 11005 -- a line in progress put down only for a break's time more life: 0 wasted threes; combo_storm 8/8, factory 5, large_garbage 6, endless 4; input spent for nothing 11.1%, against 13.7%).
   Finish 23 on base 511 (f3751adf, run 10983 -- a hold never ranks before a line whose own board is lost a break's time later where the line leaves the window a break's walk: combo_storm 7, factory 4, large_garbage 8, endless 4; 1 wasted three, its line put down by a break lost half a break later (rank.c, a break that keeps the board longer); the holds still first beside a longer life are ones the line would spend the window's reserve for).
   Finish 21 on base 511 (ab58070c, run 10959 -- a swap's rise three looked for once a clear it began has popped and fallen: 0 wasted threes; combo_storm 4, factory 6, large_garbage 7, endless 4).
   Finish 22 on base 511 (c02d4de4, run 10938 -- a committed line keeps the frame the judge pressed its next swap from: 0 swaps keyed late, against 29; combo_storm 6 -- one lost at 662 in the opener --, factory 5, large_garbage 7, endless 4; 2 wasted threes: one in the opener lost at 662, one in endless 4 where a carried set-up's last swap was put down as wasting a three and the panels it had moved fell into a three anyway).
   Finish 25 on base 511 (386322fc, run 10919 -- a chain a line's own three begins pays every three of that line, and the judge credits the line's own chain again: combo_storm 6, factory 7, large_garbage 8, endless 4; 2 wasted threes, both of one break line in large_garbage 5 whose sixth swap, judged to slide a panel out before its three matched, was keyed a frame late -- moved to a passed-over answer's frame -- and found the panel locked).
   Finish 16 on base 511 (f4c1917f, run 10895 -- the judge's follow-through credits only a break or a combo of four, no chain: 0 wasted threes; combo_storm 5, factory 2, large_garbage 5, endless 4 -- the lines that live by a chain their later three begins are the ones the board lives on).
   Finish 23 on base 511 (a2aa3861, run 10869 -- a line owing its three waits out its own clear, and the judge reads a three's follow-through from the frame it is made: combo_storm 5, factory 6, large_garbage 8, endless 4; 2 wasted threes, both in factory 6, each followed in the judge by a chain a later three of its line began).
   Finish 25 on base 511 (db43e477, run 10851 -- a line ended before paying its three logs why (GAMBITEO): combo_storm 7, factory 6, large_garbage 8, endless 4; 6 wasted threes -- four of committed break lines dropped with no keys while their next swap's panels were still in the line's own clear, two of survival lines whose break came after the count's 360 frames though the judge read it within 240).
   Finish 26 on base 511 (5f774024, run 10832 -- the guard's refusal log reads the line behind each refused three: combo_storm 7, factory 7, large_garbage 8, endless 4; 2 wasted threes, both of one 9-swap break put down after its fifth swap by a survival key while committed to).
   Finish 24 on base 511 (1b33f845, run 10813 -- a line owing its three waits for its next swap to be pressable: 0 wasted threes; combo_storm 6, factory 6, large_garbage 8, endless 4).
   Finish 25 on base 511 (59eb3570, run 10802 -- the board played on gives way to a line whose own board outlives the other's by a break's time: combo_storm 7, factory 7, large_garbage 7, endless 4; 3 wasted threes -- two set-up threes of a 13-swap break whose sixth swap had no keys on the frame it was due, the line dropped; one of a line owing it cut to keep the window, its swaps pressed late under the commitment).
   Finish 23 on base 511 (26058526, run 10789 -- a set-up three played where its own line pays it within 240 frames: 0 wasted threes; combo_storm 8/8, factory 5, large_garbage 6 -- one lost at 21590 --, endless 4. combo_storm 8, 547: the hold, lost at 39, put over a break lost at 212 on the board played on alone).
   Finish 22 on base 511 (b1a257c9, run 10776 -- a swap whose three waits on garbage still falling held, mid-line too: 1 wasted three; combo_storm 5, factory 5, large_garbage 8, endless 4. Eleven builds since 8368b034: 19-25, mean 22).
   Finish 24 on base 511 (991f3cb0, run 10745 -- the judge tests a line's first swap for a three and a rise three from the node its walk begins on: 0 wasted threes; combo_storm 5, factory 7, large_garbage 8, endless 4. combo_storm 3 lost at 710: the window spent 76 to 0 in seven seconds -- the opener's chain, levels, a 7 under garbage, a 9-swap dig pressed whole -- and nothing pressable after; combo_storm 2: a garbage line's first swap refused as a plain three, nothing beside it yet, 8 frames before the loss).
   Finish 22 on base 511 (bca2e7e7, run 10727 -- the guard lets a line's paid three through only while that line goes on: 0 wasted threes; combo_storm 6, factory 5, large_garbage 7, endless 4. combo_storm 1: a swap the judge read as extending the chain refused by the guard as a plain three 31 frames before the loss; combo_storm 3: the saving swap keyed to press on the loss's own frame).
   Finish 25 on base 511 (455c3761, run 10708 -- a clear that breaks nothing and leaves no break in reach of the block on its way cut: factory 8/8, large_garbage 8/8, endless 4/4, combo_storm 5; 3 wasted threes -- a set-up swap already keyed pressed after a hold ended its line (the guard let it through on the line's paid three), a line's paying swap pressed 56 frames late, and a line owing its three put down for one that outlives it).
   Finish 23 on base 511 (43632605, run 10693 -- a line cut as a stall under garbage only where it leaves the window less than a break's walk: 0 wasted threes; combo_storm 6, factory 6, large_garbage 7, endless 4. Of the 41 losses of runs 10598-10673, combo_storm's die with under 32 panels 9 times in 15 -- buried, nothing to break with; factory's mostly at 32-44).
   Finish 21 on base 511 (81b6e937, run 10673 -- the line owing its three, kept for its own payoff, tells the guard its threes are paid: 1 wasted three; combo_storm 5, factory 5, large_garbage 7, endless 4).
   Finish 24 on base 511 (a234a8ed, run 10662 -- a first swap setting up a three the rise makes judged as waste: the guard's rise refusals 77 to 19; 1 wasted three, a line owing its three put down for a break lost 222 frames later; combo_storm 7, factory 6, large_garbage 7, endless 4).
   Finish 20 on base 511 (1be3bbab, run 10655 -- the guard's break told by rows turned to panels, a last swap beside landing garbage held: 1 wasted three (endless 4); combo_storm 4, factory 5, large_garbage 7, endless 4. The guard refused 108 swaps: 77 for a three the rise makes (61 of them a line's first swap), 20 a plain three, 11 a chain spoiled; none for the garbage count; 4 of the 8 losses had one in their last 5 s).
   Finish 21 on base 511 (62239f93, run 10640 -- the window's floor keeps no hold over a line whose own board outlives the hold's best by a break's time: 0 wasted threes; combo_storm 7, factory 3, large_garbage 7, endless 4. Of the 22 losses of runs 10598-10640, 13 had a swap the press guard refused in their last 3 s; run10640_factory_6 from 1150: the guard refused a three beside a slab one frame landed as breaking nothing, its cells counted while the clear let the next block drop, and the board died at 1248 -- told by rows turned to panels, it lives).
   Finish 22 on base 511 (96568bb8, run 10613 -- a four the mode does not ask kept where nothing lives when lost no sooner; a break begun told by garbage cell id; the line owing its three kept over the floors when its own payoff pays it: 0 wasted threes; combo_storm 6, factory 5, large_garbage 7, endless 4; combos of four and up 7.5 a minute against 6.9).
   Finish 19 on base 511 (8368b034, run 10598 -- the nearest four walked so nothing clears before its last swap, offered where nothing lives: offered in 4061 decisions, played 43 times, cut as a combo the mode does not ask 2288; 2 wasted threes -- a three whose break the count missed behind another break still flashing, and a set-up three whose line the edge floor put down for the hold; combo_storm 4, factory 4, large_garbage 7, endless 4).
   Finish 14 on base 511 (2eb93132, run 10572 -- garbage games played as on 2d43d84c, which had 23 in run 10520: one run's count moves by nine on the same play; 0 wasted threes; combo_storm 3, factory 2, large_garbage 5, endless 4).
   Finish 14 on base 511 (32a458d3, run 10560 -- the board played on wherever nothing lives, garbage or none: 0 wasted threes; endless 4/4, but combo_storm 3 and factory 1 -- in garbage games it ran between the waves too, spending the decisions' time; narrowed to games with no garbage).
   Finish 19 on base 511 (d5409fc9, run 10541 -- the three taken out run to the host's hard stop, the set-up before its three judged too: 2 wasted threes; lines added that way in 6587 decisions, the hold still played in 1503 of them; combo_storm 4, factory 4, large_garbage 7, endless 4 -- reverted).
   Finish 23 on base 511 (2d43d84c, run 10520 -- never idle taking a line lost in its own play no sooner than the hold: 0 wasted threes; combo_storm 8/8, large_garbage 8/8, factory 4/8, endless 3/4).
   Finish 20 on base 511 (a1e4c50e, run 10492 -- the commitment passing over every answer: 1 wasted three, its line unable to press its next swap and another's break 70 frames on; factory 5/8, combo_storm 4, large_garbage 7, endless 4).
   Finish 16 on base 511 (b915af95, run 10460 -- never idle: 0 wasted threes; the hold given way 151 times and kept 2344 -- the level lines it had judged lost in their own play, where the hold was lost no later; factory 1/8, combo_storm 5, large_garbage 6, endless 4).
   Finish 20 on base 511 (28b390ad, run 10445 -- the press guard letting through a three the plan's keys pay off: 3 wasted threes, two where an answer pressing the committed line's next swap took it over and went another way; combo_storm 6, factory 3, large_garbage 7, endless 4; of run 10424's losses replayed from their breakpoints it lives combo_storm 3 and 4).
   Finish 16 on base 511 (9519825e, run 10424 -- the board played on saving itself with a four: 0 wasted threes; combo_storm 3, factory 2, large_garbage 7, endless 4).
   Finish 13 of 27 on base 511 (eadbfae8, run 10406 -- unplayable lines adjusted: 2 wasted threes; in the losses' last 600 frames the judge's cuts fell from ~29000 to ~1000 (2944 played settled, 837 cut to what it could press), the lines then dropped as wasted threes, breaks the engine did not make and swaps back; factory 1/8, combo_storm 2/7, large_garbage 6, endless 4; cases run10406_*).
   Finish 14 on base 511 (ef1bc222, run 10385: 3 wasted threes; combo_storm 2, factory 3, large_garbage 6, endless 3).
   Finish 14 on base 511 (399891e0, run 10375 -- the rise's break-up taken where lost no sooner than the move: 0 wasted threes; 5 still waiting for their line when the game ended -- 2 at the time limit, 3 in the last moments of a lost game; factory 1/8, combo_storm 4, large_garbage 6, endless 3).
   Finish 15 on base 511 (51183046, run 10352 -- the commitment from the answer taken: 2 wasted threes, each followed within the count's time by a combo of four or more of another line's (a 5 a second later; a 4, a 5 and an 8 in endless); factory 0/8, endless 2).
   Finish 11 on base 511 (452cdc96, run 10335 -- the commitment following its line through the answers that carry it on: 3 wasted threes, all in endless with the stack near the top -- two by the rise, the break-up judged lost in its play where the hold was too; combo_storm 2, endless 2, factory 2, large_garbage 5).
   Finish 20 on base 511 (b4851180, run 10313 -- a chain by any swap following a three through: 7 wasted threes, 0.05 a minute, 188 followed through; each a set-up three the guard let through whose line the next answer, taken ahead of the three, had already dropped; factory 2/8, combo_storm 6, large_garbage 8, endless 4).
   Finish 13 on base 511 (6c5b538d, run 10295 -- the line pressed on to its set-up three's payoff, 1675 answers passed over: 26 wasted threes, 127 followed through; 7 of the 26 had a chain within the count's time, 18 were in endless).
   Finish 12 on base 511 (6f5bdaef, run 10285 -- a set-up three played only where its line pays it off within 120 frames: 32 wasted threes, 98 followed through; most of the 32 the next decision let go (holding, a later-lost line, one that lives); factory 0/8, combo_storm 2).
   Finish 17 on base 511 (124ef61c, run 10279 -- a combo of four or more following a three counted as its follow-through: 66 wasted threes, 117 followed through; the lines ended by the order's survival keys most (rank.c lost later 186, lives before does not 177); factory 1/8).
   Finish 15 on base 511 (bec3eab0, run 10265 -- the line owing its three played on over any line that does not outlive it: 44 wasted threes, 140 followed through; factory 1/8 -- factory 6 lost from 3874 on bec3eab0 and alike with the survival line judged to the hard stop, lived there on 98c07c97, which went on by entries whose threes led to their combos; cases run10265_*).
   Finish 17 on base 511 (ea8631c6, run 10252 -- a three its own line follows through played: 54 wasted threes, 141 followed through by their line's break; of the 54, the next decision let the line go on 24 and carried it on 24, its break not coming in time; factory 1/8, combo_storm 5, large_garbage 7, endless 4).
   Finish 8 on base 511 (c711cacf, run 10241 -- the survival search turning threes into fours: endless 4/4, combo_storm 2, factory 0, large_garbage 2; 3 wasted threes). Finish 3 on base 511 (ad53e9f3, run 10224 -- no three a save, every line making one cut: 2 wasted threes). Every line whose three sets up its own break was cut with them.
   Finish 27 on base 511 (eed8348b, run 10211: 7 wasted threes, 0.04 a minute, and 3 still waiting at the game's end -- six by the rise in endless: two raised into by the floor's raise, the rest with the move a line the break-up alone was lost sooner than; one in combo_storm; combo_storm lost at 10441; the mode passed over in 65 decisions).
   Finish 26 on base 511 (0585f4b4, run 10199: 5 wasted threes, 0.03 a minute -- three by the rise, the break-up never played: the decision's clock was out by the time it was asked; one made by a line whose next swap the next line pressed and broke with, counted as another line's; one whose line was let go for a break lost 180 frames later; factory lost at 3073 and 9458; the mode passed over in 70 decisions, main 49).
   Fill 26 on base 477 (9229233f, run 10171: 3 wasted threes counted, each made in the last two seconds of its game and still waiting for its line when the game ended -- none that had its time was wasted; the rise's three met on 126 boards, left to its chain on 25, the break-up turned down on the rest a second or two from the board's loss; combo_storm lost at 10989, large_garbage at 7236; the mode passed over in 409 decisions).
   Fill 27 on base 477 (cd76b9c3, run 10153: 5 wasted threes, 0.03 a minute -- one by the rise, the break-up asked on 209 boards and played on none: it was turned down whenever another column also stood over the rising row, and where the walk charged put it a break's time short of the hold; factory lost at 12506; the guard let 165 threes through as the board's save, lost without them in 120 frames; the mode passed over in 465 decisions).
   Fill 24 on base 477 (447ba88f, run 10138 -- no line cuts short the chain our own three began: 1 wasted three, 0.01 a minute, made by the rise; the rise's three broken up on no board -- the swap was asked only where it lives, and every line was lost by the judge's horizon; combo_storm lost at 14094 and 19169, factory at 3906 and 19559 -- combo_storm 6 lost from 14020 on 447ba88f and 82db6d09 alike, lived there on 98c07c97; factory 6 not lost from a takeover a second before; the mode passed over in 496 decisions).
   Fill 26 on base 477 (82db6d09, run 10111 -- the guard refuses a swap that sets up the rise's three: 7 wasted threes, 0.04 a minute -- four made by the rise after a chain the line fired settled the column over the rising row's colour, two whose chain a break by the next line cut off; combo_storm lost at 5945 and 16529; the mode passed over in 421 decisions).
   Finish 26 on base 511 (3aa74363, run 10086 -- the line owing its three ranked no more: 4 wasted threes, three of them made by the rise 70-140 frames after a swap set the column up; combo_storm lost at 9410 and 13265; the mode passed over in 66 decisions, main 49).
   Switching 28/28 on base 503 (87a95ffe, run 10071: 6 wasted threes, 0.04 a minute; the mode passed over in 315 decisions).
   Fill 27 on base 477 (87a95ffe, run 10050: 7 wasted threes, 0.04 a minute; combo_storm 7 lost at 1658, case run10050_combo_storm_7_fill, lost from 1395 on 87a95ffe, 9db72c6b and 98c07c97 alike and lived played whole from frame 30 on each; the mode passed over in 445 decisions).
   Finish 27 on base 511 (87a95ffe, run 10034 -- the guard tightened: 4 wasted threes, 0.02 a minute, each formed 100-250 frames after its swap; large_garbage 7 lost at 8569, case run10034_large_garbage_7_finish_them, not lost from a takeover a second before; the mode passed over in 97 decisions).
   Finish 28/28 on base 511 (9dd2a845, run 10020 -- no three for nothing in any mode, the guard on every swap: 30 wasted threes, 0.18 a minute, against main's 136 there; the mode passed over in 88 decisions, main 49; the guard refused 297 swaps).
   Finish 27 on base 511 (a4438fc2, run 9975: combo_storm 8 lost at 9678, case run9975_combo_storm_8_finish_them, lost from 9619 on a4438fc2, 9db72c6b and 98c07c97 alike; 48 wasted threes, 0.29 a minute; the mode passed over in 93 decisions). Main's c4559764 on the same base: 28/28 (run 9996: 136 wasted threes, 0.82 a minute; the mode passed over in 49 decisions).
   Fill 27 on base 477 (9db72c6b, run 9960: combo_storm 4 lost at 3473, case run9960_combo_storm_4_fill, lost from 3046 on 9db72c6b and 98c07c97 alike -- the window run dry, 9 panels left; 87 wasted threes, 0.54 a minute; the mode passed over in 861 decisions).
   Finish 28/28 on base 501 (9db72c6b, run 9949: 42 wasted threes, 0.25 a minute; the mode passed over in 91 decisions).
   Switching 28/28 on base 493 (9db72c6b, run 9927: 66 wasted threes, 0.40 a minute; the mode passed over in 512 decisions).
   Switching 28/28 on base 493 (98c07c97, run 9910 -- the build before the night's keys, measured on the base 84ef0c4e, 33652893 and 8ac9ac8e each lost two to four on: 90 wasted threes, 0.54 a minute; the mode passed over in 653 decisions).
   Fill 27 on base 477 (8ac9ac8e, run 9904: combo_storm 8 lost at 20570, case run9904_combo_storm_8_fill, lost from 20451 on 8ac9ac8e, 84ef0c4e and 98c07c97 alike -- the input window run dry, six changes of line in the 400 frames before; 103 wasted threes, 0.62 a minute; the mode passed over in 671 decisions).
   Finish 27 on base 501 (8ac9ac8e, run 9887, its large_garbage 6 played again as run 9903 after its runner lost contact, and lived: factory 8 lost at 21237, case run9887_factory_8_finish_them, lost from 20938 on 8ac9ac8e, 84ef0c4e and 98c07c97 alike -- no break after 19718, the panels spent from 66 to 16 on combos that broke nothing; 38 wasted threes, 0.24 a minute; the mode passed over in 109 decisions).
   Switching 26 on base 493 (8ac9ac8e, run 9870: endless 2 lost at 7761, case run9870_endless_2, not lost from a takeover a second before, the window at 5 or fewer in 192 decisions; factory 5 lost at 771, case run9870_factory_5, lost from 572 on 8ac9ac8e, 84ef0c4e and 98c07c97 alike, the window run dry; 65 wasted threes, 0.41 a minute; the mode passed over in 347 decisions).
   Switching 24 on base 493 (33652893, run 9845: factory 8 lost at 818, factory 1 at 8910, factory 3 at 18297, factory 7 at 21256, cases run9845_factory_*, each lost from its breakpoint (579, 8824, 18121, 21194) on 33652893, 84ef0c4e and 98c07c97 alike; factory 8 played whole from frame 30 lives on all three at 1200, 1465 and 1800 -- factory 8 and 1 with the input window run dry, an owed break of 6 cells pressed from 483 to 651 in factory 8; 70 wasted threes, 0.45 a minute; the mode passed over in 315 decisions).
   Fill 28/28 on base 467 (33652893, run 9824: 112 wasted threes, 0.67 a minute; the mode passed over in 686 decisions).
   Finish 28/28 on base 491 (33652893, run 9811: 39 wasted threes, 0.23 a minute; the mode passed over in 96 decisions).
   Switching 26 on base 493 (84ef0c4e, run 9795: factory 4 lost at 15080, case run9795_factory_4, not lost from a takeover a second before; large_garbage 1 lost at 17080, case run9795_large_garbage_1, lost from 16901 on 84ef0c4e, 8572b31c, aab9184c and 98c07c97 alike -- the input window from 36 to 3 in the run-up; 93 wasted threes, 0.57 a minute; the mode passed over in 353 decisions).
   Fill 27 on base 467 (84ef0c4e, run 9777: combo_storm 8 lost at 20960, case run9777_combo_storm_8_fill, not lost from a takeover a second before; 122 wasted threes, 0.73 a minute, against 92 on 457 on the same build; the mode passed over in 666 decisions).
   Finish 27 on base 491 (84ef0c4e, run 9762: endless 2 lost at 10512, case run9762_endless_2_finish_them, lost from 10380 on 84ef0c4e, 8572b31c, aab9184c and 98c07c97 alike, and lived played whole from frame 30 on 84ef0c4e and 98c07c97 -- the input window at 5 or fewer in 206 decisions; 49 wasted threes, 0.30 a minute; the mode passed over in 72 decisions).
   Switching 28/28 on base 483 (84ef0c4e, run 9743: 85 wasted threes, 0.51 a minute; the mode passed over in 390 decisions) -- every mode clean once on 84ef0c4e.
   Fill 28/28 on base 457 (84ef0c4e, run 9712: 92 wasted threes, 0.55 a minute; the mode passed over in 668 decisions).
   Finish 28/28 on base 481 (84ef0c4e, run 9694: 44 wasted threes, 0.26 a minute; the mode passed over in 80 decisions).
   Switching 26 on base 483 (8572b31c, run 9682: combo_storm 8 lost at 8948, case run9682_combo_storm_8, lost from 8763 on 8572b31c, aab9184c and 98c07c97 alike and lived from 8650 on each; factory 7 lost at 7667, case run9682_factory_7, not lost from a takeover a second before; 77 wasted threes, 0.48 a minute; the mode passed over in 376 decisions).
   Fill 28/28 on base 447 (8572b31c, run 9666: 106 wasted threes, 0.64 a minute; the mode passed over in 657 decisions).
   Fill 26 on base 447 (aab9184c, run 9647: combo_storm 3 lost at 7445, case run9647_combo_storm_3_fill, not lost from a takeover a second before; factory 8 lost at 12607, case run9647_factory_8_fill, lost from 12415 on aab9184c, b5c0a7e2, 4d5dbedb and 98c07c97 alike and lived from 12100 on each -- no break after 11350, the panels spent from 59 to 16 on chains that broke nothing; 105 wasted threes, 0.66 a minute; the mode passed over in 610 decisions).
   Finish 28/28 on base 471 (aab9184c, run 9631: 56 wasted threes, 0.34 a minute, against 32 on 4d5dbedb with endless 4 lost at 6305; the mode passed over in 89 decisions, main 65).
   Fill 28/28 on base 437 (b5c0a7e2, run 9604: 121 wasted threes, 0.73 a minute, against 101 on 975a4e38; the mode passed over in 863 decisions, against 1176).
   Finish 25 on base 471 (4d5dbedb, run 9592: combo_storm 5 lost at 17285, case run9592_combo_storm_5_finish_them; combo_storm 7 lost at 8638, case run9592_combo_storm_7_finish_them; endless 4 lost at 6305, case run9592_endless_4_finish_them, which played whole from frame 30 lives on 4d5dbedb and on 98c07c97; 32 wasted threes, 0.20 a minute; the mode passed over in 85 decisions).
   Fill 27 on base 427 (44c55957, run 9348: factory 8 lost at 13506, case run9348_factory_8_fill, lost from a takeover at 13326 -- an extend line begun at 13305, the input window then spent; 147 wasted threes). Finish 27 on base 471 (44c55957, run 9381: combo_storm 6 lost at 686, case run9381_combo_storm_6_finish_them, lost from 316 -- the opener's planned 4 fired at 337 over a break of 16 cells lost 90 frames later, the board still for 230 frames and no panels left to break with; 39 wasted threes).
   STATUS (2026-12-04, 18:50 ET): finish at 0 wasted threes, 19-23 a run on builds this alike (factory 2-7 of 8 run to run). 1173 decisions a run where a three would outlive every line kept, a four as good in 5: the searches find no escape that is no three. Next: the survival search made to find one -- a four, a chain, a break, a let-down -- where the board is lost.

   **A live loss becomes a pattern (the owner: live deaths should never happen -- mimic the patterns for testing):** a lost live game's
   replay data is turned into a training attack file (`training-patterns/from_replay.py`), and `training.sh` plays any file there as a
   pattern; gambit-24's `patterns` input names it. A fix goes live only when it survives that pattern more often than the live build on
   the same seeds, and holds the normal runs. Live game r2875 (lost to Tai, the block landing on a window just spent): the live build
   18 of 24 games survived on `live_r2875` (seeds 301-303), the landing's reserve 22 of 24 -- live since 257a3617.
   **The runners (the owner): skip by model, never by vendor.** A game's result depends on the runner's CPU model: each decision has
   the same wall-clock time, so a slower model searches less and loses more. gambit-24, 43 runs (4799-4848), each model's losses
   against what its own runs' loss rate gave it: Intel Xeon Platinum 8573C 91 games, 1.73 -- skip; AMD EPYC 7763 289 games, 1.46 --
   skip; AMD EPYC 9V74 255 games, 1.33 -- skip; Intel Xeon 6975P-C 986 games, 0.78 -- play; AMD EPYC 9V45 146 games, 0.56, the best --
   play; any model not named -- play. Every workflow that plays games does this:
   1. The first step of every game job reads the model (`lscpu | sed -n 's/^Model name: *//p' | head -1`) and writes it to the game's
      `cpu.txt`, which the report reads.
   2. The match is on the model NUMBER, case-insensitive: 8573C, 7763, 9V74 -- never a vendor or brand word ("AMD", "EPYC",
      "Platinum": "Platinum" would also skip the 8370C, which lost 0 of 24).
   3. On a match the job stops before the game starts and starts the game again at once: it dispatches a run of that one game
      (same inputs, `parent_run` = the run it belongs to, `hops` + 1), writes "skipped runner: <model>" in the job summary, and ends
      green. No game is played or counted on that runner, and the run never waits for its other jobs before the game is replayed.
   4. The run's report waits for every run named "Gambit 28, a game for <run>" to end, then reads their games in beside its own.
   5. There is no limit: a game is skipped and dispatched again until it lands on a model that plays.
   6. The report lists games and losses by runner model (`gambit_summary.js`, the `runners:` line) and flags a game played on a
      skipped model.
   About a third of jobs are replayed once. It does not fix the bot on a slow machine: live games on Actions can still land on one.
   **The order (the owner's):** 22 of the 24 garbage games and all 4 endless is where a mode is left for the next -- a change made for
   one mode can undo another's, so the last two are won with the three run together, each change checked for a mode it set back,
   until all three are at 24, twice.
   Finish them reached 22 in run 432; big chain in run 1464 (lockstep). In real time, on the base (plans/gambit-since-base.md):
   pressure 23 in run 1555 and 21 in 1556 (factory 5 to 8 of 8, the other two 7 and 8); build 23 in run 1636 (combo_storm and
   large_garbage 8 of 8, factory 7); finish 23 in run 1641 (factory and large_garbage 8 of 8, combo_storm 7); big chain 23 in run 1644 (combo_storm and large_garbage 8 of 8, factory 7); switching 23 in run 1645 (large_garbage 7). On the owner's lists (110143e3): pressure 22 in run 1669, build 22 in run 1672, finish 22 in run 1679, switching 22 in run 1789; each mode to 22 again, one at a time. At level 11, 28 games a run (one per runner model that plays): finish 28/28 twice on 4f69f40b, runs 5089 and 5109 (seed base 141), no late move, no frame over, no divergence. Fill 28/28 twice on a184adc6, runs 5312 and 5327 (seed base 147), the same. Switching 28/28 twice on a184adc6, runs 5340 and 5358 (seed base 143), the same.

THE OPENER IS THE COUNTDOWN'S THREE SECONDS NOT WASTED (the owner): one great plan, never thrown away; once its chain is thrown, the mode plays. THE OPENER'S OWN TARGET (the owner): 100%. It has the countdown's three seconds to itself, so it never dies. And it attacks at once (the owner: the opener is the worst move now): the three seconds plan several chains and set-ups -- more
than one idea, each continued on its own -- so they are fired as soon as the game starts and top the enemy out within its first five
moves. Measured: the frames from the start to the enemy's first top-out, and the garbage sent in the first 15 s. It is measured as a
handover: from the start to the top-out, that garbage broken, then 15 s (900 frames) in the mode it gives way to -- each of finish
them, big chain, pressure and build on the same 8 seeds per pattern, never time attack (no garbage there). gambit-24.yml `then`
`["finish_them","big_chain","pressure","build"]`, `profile` gambit-opener.json, `frames` 5400 (a game not switched by 90 s is
reported, not failed); gambit_summary.js prints HANDOVER.

EVERY MODE IS MEASURED AS A LIVE FIGHT PLAYS IT (the owner): gambit-24.yml `fight` 1 with `profile` gambit.json (no mode pinned),
so the opener is found from the countdown as a fight finds it, and `then` the mode measured -- `["finish_them"]`, `["big_chain"]`,
`["pressure"]`, `["build"]` -- taken at the top-out for the rest of the game. A pinned profile never runs the path a live fight
does (the countdown's question, the opener by the table). Time attack is set aside for now (the owner).


## Where it stands

A SET is the 28 games a panel seed base gives (gambit-24.yml `seed`: 3 garbage patterns of 8 games and endless's 4, each its own panels) -- set 86 is those 28 games every run. A mode is measured on a set, never on a single game.

At `277e8159` (the survival search's save pass: where no line held to the list lives, it searches again free of the list, and the decision's save check decides), set 85: switching 23, pressure 23, finish them 22, build 19, big chain 20 -- 107 of 120 against 100 at `f9fc896d`. A board topped by its own panels with no garbage (switching combo_storm-5) had no move within the list but a plain three.

At `277e8159`, set 86: switching 21, pressure 21, finish them 22, build 24, big chain 22 -- 110 of 120. The panels kept in the survival search's choice (`24b7e1c3`, each panel left worth 9 frames among saves lost alike) on set 86: 21, 23, 22, 20, 21 -- 107. Not merged.

The opening's raise a row short while garbage is on its way (`3a086617`), set 86: finish them 23, switching 19, pressure 21, big chain 21, build 22 -- 106 against 110. Its target (an opening death after the raise, finish them combo_storm-8 at 381) lived. Not merged.

The away-from-garbage order lifted while a slab pops or the board's own chain falls (`1a6140e4`), set 86: switching 23, pressure 21, finish them 21, build 22, big chain 19 -- 106 against 110. Not merged. In those decisions the hold was 63% of answers during a pop and 32% during a cascade; the keys that put it first were the away-from-garbage order, the allowance's reserve (the window at 10-24 actions) and the mode.

Where the actions go (`fd6dd511`, the carried line logged as it is dropped, switching set 86, 22/24): 29% of actions are pressed for lines never played out, most of them a carried line dropped as a wasted three though it still breaks garbage (714 such drops in 24 games) -- the three made, its break never reached.

The same code run twice: main's build on set 86 survived 24 (`277e8159`) and 20 (`f9b7d641`, the same Gambit) -- one 24-game run moves by four games, so a change is read on all five modes over both sets, never on one run. Build's losses on main and on every variant since are the board out of breaks under the garbage (gambit_reach.js: 98 of 108 boards searched again had none to find); the deaths are decided before the last break, not at it.

The death and mode stack (`9699935c`, idea268: the board's own chain kept only as long as the list asks, the line in progress giving way to the mode's first entry, a hold pausing a line, death near ranked on the frame lost, the agent's save and "==8" fixes, the material kept only while a break is in reach, a dig anchored to the row not yet risen, and the line in progress alike with a break lost no sooner): set 85 build 22, finish them 22, pressure 17, switching 19 -- against main's 19, 22, 23, 23. Not merged. The same with the line in progress alike with any line lost no sooner (`6c96a8ff`, idea269): set 85 build 20 and 21, finish them 20, pressure 23, switching 23, big chain 21 -- 107, main's 107; set 86 build 18, finish them 17 (three combo_storm games lost before 1320). Not merged. The finish's mode share rose in both (49-50% of attacks met, 83 eights against main's 9 on set 85).

Main measured twice on both sets (`7df66d1a`, the Gambit of `277e8159`): set 85 107 and 112 (build 19/23, finish them 22/22, pressure 23/22, switching 23/23, big chain 20/22), set 86 110 and 105 (24/19, 22/22, 21/20, 21/22, 22/22) -- 217 both times over the two sets. One mode in one run moves by up to five; ten runs total move by none here. The fixes alone (`6ca4653b`, idea271: the agent's save fixes, "==8" read as an eight, a dig anchored below, the logs) 103 and 102 of 239 games -- 205, twelve under. Not merged; its two halves are measured apart.

MERGED (`b384cb13`, idea272): a dying board keeps its save -- a three the save check gave no answer on is kept as the save, a save line that outlives the hold is carried past the set-ups' tier, no walk charged where the sooner loss is within a break's time. Set 85: build 23, finish them 23, pressure 20, switching 20, big chain 20 -- 106, main's 107 and 112. Merged as doing as well once (the owner: if it does as well once, move on).

HELD UNJUDGED (about 150 decisions a run, a third with a break found): the move's frame comes while the searches still run (`out=1`), every line is dropped unjudged and the hold is played. The searches stopped JUDGE_FRAMES game frames early (`3134a367`, idea275): 155 such decisions against 150, set 85 build 17 -- not merged. The client runs frames in bursts, and one burst crosses the searches' stop and the move's frame together; the judging needs its time before the frame can come, not frames before it.

MERGED (`e433bc1d`): a decision the host let go takes its worker jobs back at once -- live run p49's 24 late answers each followed one (451-463 ms on the logged boards, 37-42 ms with it). Stopping them also when the frame came lost games in the test runs (set 85 build 21, finish them 23, pressure 20, switching 19): only the let-go half is kept.
MERGED (`e57a351e`, idea281): the line in progress never stands over a board that lives, or is lost a break's time later on the frame each is lost. Set 85, the 24 garbage games: 23, 21, 20, 21, 21 -- 106, main's 107 and 112. Endless (4 games, no garbage, six minutes): finish them 2, pressure 4, switching 0, big chain 2 -- 8 of 16; its deaths are the window spent (a 14-swap level line, 6-9-swap combo entries) with the stack at the top, and the cheap three that keeps it down dropped as wasted.
MERGED (`1abbaef9`, idea283): near death, a later loss bought with the window the next breaks need is no later loss. Set 85, 28 games: 117 of 140.
MERGED (`d2e34a60`, idea290): the board's own chain kept only as long as the mode's list asks (`rules.c` ownChainAsked), and finish them plays no chain. Set 85, 28 games: finish them 25, pressure 23, switching 25, big chain 22, build 23 -- 118 of 140. The wrong attacks stay at 52-72% a mode: under garbage the digging is done with combos, and of the chains the board makes alone in finish them, 685 of 717 come where no line lives (cutting them, `2ac75928`/`d2a12365`, changed nothing).
MERGED (`91e1c8f2`, idea298): the endless reserve read at the soonest a break is needed (none in time attack), the list deciding between breaks lost alike, the stack zipped between moves, the board's own chain cut past the longest the mode asks. Set 85, 28 games: finish them 24, pressure 26, build 26, big chain 23, switching 26 -- 125 of 140 against main's 118. The extra unchanged (51-71%); 8+ combos in finish them 0.28 to 0.49 a minute (the players 1.3-2.7). Tanycanayt's attacks in the same measure, 46 live games: under garbage finish 47%, pressure 23%, build 26%; their board clear, finish 78%.
MERGED (`bbbc0193`, idea301): THE FILL RULE (the owner: modes are dynamic) -- below ten rows the enemy's room asks the mode: the chains of three or more that fit the rows it will have free when they land, leaving it one (several fit as well as one: a 3x and a 4x; never a 2x), and with no room for a three, finish them's small combos (`decide.c` fillList, logged `fill=N`). Live play picks it by the enemy's height in place of big chain, pressure and build, which stay in the rules file for profiles that name them. Measured offline against the virtual enemy (`GC_GAMBIT_ENEMY=virtual`, `lua/GambitNative.lua`: a stack that drifts and digs as Tanycanayt's did, takes our garbage a flight after it is sent, shakes by the piece and dies topped with none left), set 85, the same code: the extra 52% against the old rules' 63%, kills 423 against 448 (23 and 24 frames from top-out), survived 22 against 24. A pass is now finish them, fill and switching.
MERGED (`8d678c9a`, idea309): the stack zipped harder (any gain, ten a decision, three rows free). Set 85: finish them 24, fill 25, switching 26 against 25, 25, 24; the garbage's own chains 607 and 603 against 654 and 640 -- the first change to move them. Measured and not merged: the longest-stop line offered (idea306, fill 20), a line's deadline at two rows of rise (idea307, no change in the inputs lost), the line in progress stripped of its three (idea308, finish them 22), the surface zipped twice (idea310, fill 21). The inputs counted lost on lines not played out (about 31%) include the part of a line that did its job; the waste is the swaps that came to nothing, 16% under garbage and 22% in endless, most of them set-ups played out and never fired.
THE EXTRA OF OUR OWN LINES (`outKey`, on main from `f1f35699`): of finish them's 2,428 attacks, about four in five off the mode are the board's own chains; of the decisions that played an attack the mode does not ask over a break within it lost no sooner, nearly all were the line in progress kept (rank.c 1, its horizon's credit: 900 of 1,032). Taking the credit away (idea314) moved them to the next key (no changing minds, 708) and the extra 51% to 50%; giving the line in progress up as well (idea315) cut them to 259 and left the extra at 50%, finish them 21. Not merged: the off-mode attack the line in progress makes is the cheapest dig there is, and a dig made the mode's way costs the inputs the board needs. Survived: idea314 finish them 25, fill 25, switching 22.
MAIN ON TWO SETS (`8132e3aa`, the 28 games a pass): set 85 finish them 24 and 25, fill 25 and 23, switching 26; set 86 finish them 23, fill 21 (combo_storm 4 of 8), switching 25. The extra 51-53% on both. An idea is weighed on both sets from here: one pass swings a mode four or five games.
MERGED (`5dd8d447`, idea317): where the list asks no chain, the planner's quick break the mode asks before a plain three before a chain. Sets 85 and 86: finish them 24 (main 23), fill 23 and 24 (main 23-25 and 21); the extra unchanged, 52-55%. Measured and not merged: zipped with two rows free, sixteen a decision (idea316, fill 19). The love download is cached in gambit-24 (`16fcff68`): the release returned 504 for an hour and cost two passes half their games.
THE COMBO DIG (`comboDig`, on main from `f50151fb`): under garbage, a line that breaks it with a combo the mode asks is offered in about 24% of decisions, and played in two of three of those. Searching every one- and two-swap combo of four or more touching the garbage (idea319) found one in 1,538 of 26,016 decisions and played 26: finish them 23, the extra 51%. The board seldom holds a combo dig two swaps away; the players stage the seam over several swaps first.
MERGED (idea321): with no garbage on the board, held or due, of two lines that survive alike the flatter by two rows first, whatever the window holds (rank.c 1'e). Endless deaths were canyons -- towers at the walls, a well one or two columns wide between them -- and the downtime key that weighs flatness needs a window of forty, which top speed leaves in 1% of endless decisions. Sets 85 and 86: finish them 25 and 24, fill 28 and 26 (the first 28), switching 24 on set 85; endless 2-4 of 4 against main's 1-2; the extra unchanged, 51-54%.
Measured and not merged: the combo dug over several swaps (idea320/322, the twin's shapes touching garbage at rest) -- finish them 24 and 25 against 25 and 24. Its lines broke nothing until each swap's row was moved up by the rows the stack rose before it (the judge presses a line at the rows it is given; `propose.c` riseLine); fixed, nearly every dig broke what a break line already broke, as soon, and the line in progress kept its place: played 13 of 440.
MERGED (idea325): in a game no garbage has reached -- garbage on the board once, or on its way -- no material floor, no floor's raise, and the opening raise only in its first 600 frames. Endless at level 11 never left the opening (the stand-in opponent never tops out), so it raised toward eleven rows all six minutes, and the forty-panel floor pruned every line that cleared the stack down: the board sat one to five seconds from the top. Endless alone (28 games, seeds 85-91): 27 against main's 15 (the raise off entirely 25, the raise gated with the floor on 15); the hardest seeds 15 of 16 against 10. Sets 85 and 86: finish them 27 and 25 of 27, fill 26 and 22, switching 26. Measured and not merged: the flatter by one row (idea324, endless 18 of 28), the opener asking chains of four and three and combos of four in endless (15 of 27), the twin's lines walked as the stack rises (idea323, finish them 23 and 23).
MERGED (idea326): every level its own timing -- the survival horizon, its rest and the planner's urgency scale with the level's break, the fill rule's link and the enemy's rows are read off the board, and the frames to the top are counted in the rise's units (they read sixteen times too long). Level 11's numbers unchanged. MERGED (idea332): the frames to the board's loss left alone, unanswered (the clock stopped it, -1), keep the stack's own estimate -- read as a frame count it made the planner's urgency and the log's dies say the board was safe at the end of games. Finish them, sets 86-88: 28, 26, 25 against main's 25, 25, 24 -- the first 28 in finish them. Measured and not merged: idea328 (ready for nothing, flat where nothing else is bought: 22, 24, 25, 20 against 27, 25, 25, 24), idea331 (near the end a later loss first: 27, 25, 27, 19), idea327 (in endless a three is a save within the horizon: 25 of 28 endless). MERGED (idea335): in the race -- the enemy topped out -- a later loss is a later loss before the line in progress, the mode, the reserve and the walk, and near the end a three that buys a break's time is the save. From the live fight L11 v L10 (a8c903e3, 19 games: L11 6 won, L10 13 won; the longest 44 min): every loss came in finish them with the winner topped too, and in 17 of 19 the last 15 s played a line lost a break's time sooner than one offered (rank.c walkTurns 83 times, the horizon's credit 52, the reserve 45, no slab 38, no changing minds 34). The test harness's enemy never tops out, so these keys never fire there; always on (idea334) they cost 8 games over sets 86-89. The fights measure it. Measured and not merged: no opening raise at all (idea336, live r392 and r410 raised twice in the first four seconds): finish them 23, 26, 24, 26 over sets 86-89 against main's 28, 26, 25, 26 -- the opening raise stays. Measured and not merged: a line that clears nothing and leaves the window under a break's walk idle under garbage (idea337): 25, 24, 24, 23 against main's 28 (27 again), 26, 25, 26. LIVE LOSSES are reviewed as they reach the stats page (panel-game gh-pages data/games.json and replay_rN.json.gz). MERGED (idea338): a decision rescued past the clock is not counted as closing work, so one slow rescue no longer takes the next 32 decisions' time (set 89 endless 4 had 97 starved): finish them 26, 23, 26, 24 over sets 86-89 against main's 27, 24, 24, 23 on the same day; the most starved decisions in a set-86 game 8 against 30. MERGED (idea340): no holding into a loss -- neither living, the hold lost within a break's time and a move lost 30 frames later or more (the frames each is lost, no walk charged), the move first: finish them 26, 26, 28, 24 over sets 86-89 against main's 27, 24, 24, 23 the same day (set 89 combo_storm 6 held twice into losses 95 and 56 frames off over lines lost 77 and 74 frames later). The log says what let the 2x rule take a line out (twoWhy, idea339): of 605 on set 89, 159 a line kept lives, 445 one is lost a break's time on, 1 the 2x lost no later. Measured and not merged: a save begun stands while it is lost a break's time after every line that keeps its threes (idea341): 25, 26, 24, 24 against idea340's 26, 26, 28 (26 again), 24; the actions on lines not played out unchanged (30.7-31.6% against 30.7-32.2%). Swaps over unbroken garbage are 2% of swaps (30% of them for nothing); with garbage on the board 17.8% of swaps come to nothing, without it 18.4%. Of 1541 lines put down, 625 with nothing new told, 334 of them by the later loss (rank.c walkTurns' neighbour): 482 of the 795 such put-downs for a line the decision before did not offer -- the search finds it a decision late. Measured and not merged: the walk's charge never makes alike two boards a break's time apart on the frames each is lost (idea342; set 86 combo_storm 5, 20757: a cut lost at 115 put before a save lost at 362 by FOCUS, the save's seven swaps charged 240 frames): 25, 25, 25, 25 against idea340's 26, 26, 28, 24. combo_storm 5 on set 86 is lost by every build (4 of 6 today), late in the game, the last 300 frames holds over lines lost 50 frames later. Measured and not merged: no holding into a loss within three breaks' time (idea343, idea340's rule widened from one): 25, 25, 23 over sets 86-88 against idea340's 26, 26, 28 -- one break's time stays. Measured and not merged: every line of two swaps or more carried whatever its tier (idea344: 26, 24 on sets 86-87), and anchored to the row rising in where the bottom row has no settled panel (idea345: 23 on set 86): the carry's refusals (cof 4 and 5) went to none, the actions on lines not played out did not move (30.3%, 30.7% against 30.8%) -- the 'none carried' actions (2000-2400 a set) are mostly lines whose first swap was never pressed, each charged the actions of the lines it continued (front.c lineEnds: a record carries its predecessor's acts). Measured and not merged: the line in progress follows through -- carried, a line whose three is on its way to the garbage it breaks not put down for the three (idea347): the input spent for nothing 18.2, 19.1, 19.6, 18.9% against 20.7% (set 86, `79cabb52`), the carried line put down as a wasted three halved (1480 actions against 2844), but wasted threes 0.15-0.23 a minute against 0.08-0.12 -- the threes the carried lines followed through were not followed through after all -- and 24, 27, 24, 25 survived against 26, 26, 28, 24. Of the lines not played out that no swap was pressed of (1073 on set 86, 3050 actions of their own), 1006 had their first swap pressed within 40 frames after: the next answer is taken before the keys of the swap before it are through, and puts the line down on the board that swap leaves -- lines put down after their first swap, not walks for nothing. THE EXTRA, WHERE IT COMES FROM (set 86, `79cabb52`): of the chains sent in finish them with a swap of ours in the 120 frames before, 978 followed a line the order played knowing it off the mode (opts' first ~) and 216 one judged on the mode -- the extra is survival choosing an off-mode line over every on-mode one offered (OFF_MODE_LIFE), so the mode's share rises with on-mode lines that survive as well (the break search proposing combos that break), not with the order. Of the off-mode lines played with an on-mode one offered lost no sooner (672), 443 were the line in progress breaking more garbage and the rest an off-mode line breaking garbage over an on-mode one breaking none -- the order's keys for the line in progress and the garbage broken, the owner's. Measured and not merged: the touch beam, as near a break, putting first a board with four of one colour under the garbage where the list asks a combo of four (idea348): 27, 24 survived on sets 86-87, the mode's share 48%, 49% against 48% -- a tie-break moves nothing; the beam has to grow toward the combo, not prefer boards that have one. Measured and not merged: the break built where the list asks a combo of four, the nearest four in a row or column touching garbage within two swaps of the nearest three (idea349): 26, 26 survived on sets 86-87, the mode's share 50%, 47% against 48%, 46-49% -- the built break is asked only where no first swap breaks and no slab pops, too seldom to move the share; the combos must come from the touch beam and the pop's line-ups, where the breaks are found. Measured and not merged: the touch beam searching one level on where its best break is not one the list asks (idea350): set 86 25 survived, the mode's share 48% against 48%, wasted threes 0.13 a minute (66 frames over the think budget, main 61) -- a level on finds no break the mode asks either: under garbage the boards hold none near, and the share is not the break search's to raise. THE HARD SEED: of every finish them game lost over 40 runs of the day's builds, set 86 combo_storm 5 lost 9 of 15 (6 survived, on every kind of runner); no other game lost more than 3. Its deaths come late (14876-21006 of 21600, two early at 3267 and 4265), buried 59-90% of the last 1200 frames and holding 55-75% of them; the games it survived look the same in frames 9000-15000 (buried 66-91%, holding 29-47%, lost within 150 frames 13-24% of decisions, against 8-26% in the lost) -- no mid-game sign marks the games it loses. MERGED AND TAKEN OUT (idea351): the line in progress without its three -- tried first among the lines that waste one, the swap that makes the three left out, and the line so judged the line in progress still: finish them 26, 27, 25, 25 over sets 86-89 against idea340's 26, 26, 28, 24; the input spent for nothing 20.4, 20.3, 20.7, 20.1% against 20.7%; wasted threes 0.06, 0.12, 0.05, 0.11 a minute against 0.08-0.12. The other modes on it: endless 28/28 (seed 85), fill 25/28 (seed 86), switching 28/28 (seed 85, the first). Taken out: switching 25/28 on the repeat, and fill on seed 86 25 and 23 against idea340's 26 (of 27) and 26 -- worse in one mode. MERGED (idea352): idea351 only where the mode's list asks no chain (a chain's line is its swaps' order): fill on seed 86 24, 26 against idea340's 26, 26; switching on seed 85 27, 26 against 25; finish them as idea351 (26, 27, 25, 25). THE LINE FOUND A DECISION LATE (sets 86-87 on idea351): the lines a later loss put the line in progress down for that the decision before did not offer are entry 359, break line 320, survive 131, break search 103 -- the break search's beam is carried on and grown a few levels a decision, in the decision's share of the think budget, so the deeper break is found a decision on by its make; finding it at once wants more time a decision (the game's budget) or holding off a line while the beam grows (idle, the first measure). Measured and not merged: the break search's share under garbage 90% of the searches' time against 75% (idea353): 25, 26, 26, 27 survived, the input spent for nothing 19.8-20.9%, wasted threes 0.04-0.12 a minute, the mode's share 47-49% -- all as main: more of the decision's time does not find the deeper break a decision sooner. ENDLESS ON MAIN (idea352): 25/28 on seed 86, 25 of 26 on seed 85 -- the deaths with 5-12 actions left on average, 0-1 at the least: the window spent on the mode's combos. Measured and not merged: the reserve kept with no garbage, a line that spends the window the next clear is pressed from taken out where one that keeps it -- the hold among them -- lives or is lost a break's time on (idea354): first as written inert (below the reserve every line spends it, the hold too: 25/28 on seed 86), then with the hold keeping it 21/28 -- held, the stack rises faster than the window comes back. MERGED (idea355): THE WINDOW BACK BEFORE THE TOP -- with no garbage, a line (the hold too) after which the input window does not hold a break's walk (BREAK_WALK) again, with PRESS_FRAMES an action to press it, before its board is lost to the rise is taken out where another line keeps that (log: windowCut=): endless 27/28 (seed 86), 28/28 (seed 85) against main's 25/28, 25/26; decisions under 8 actions left 22% against 30%; finish them 25/27, 27/28 on sets 86-87. MERGED (idea358, idea359): the set-up that leaves the board ready, nearest the cursor first (the ready searches took the first swap nearest the top: live r785, 8833, row 8 from row 3), and no swap of one colour (the line played judged again without its swaps of two like panels, a row walk's step past a panel like the one walked: samesTrimmed=): finish them 23, 28, 26, 26 over sets 86-89 against 103-104 of 112; the keys a ready set-up walks 2.0 against 3.8, ready set-ups for nothing 32% against 40%. MERGED (idea362-365, the owner: the zipper is the set-up, go toward it; flatten while zipping, drop the right piece down; organize when not needing to survive): a zip before other set-ups, the nearer of two zips first; the zip offers drops (a panel into the empty cell beside it, falling to a lower column, the stack flatter and no less zipped), on a high stack too; a zip, drop or level of six actions or fewer before the hold, or before an attack the mode does not ask, where the other lives or is lost three breaks' time on. Finish them 27, 24, 27, 25 (nearer zip alone), 26, 24 (drops), 25, 27/27 (drops on a high stack), 24, 26 (organizing) against main's 25, 28 then 25, 26, 26 -- the same within the noise; fill 26/28 on seed 86. It holds as often (37-38% of decisions): 81% of the holds are under garbage with the board lost within 300 frames and under 40 actions of the window left -- the window, not the order, holds it. The organizing key fired 15 times in 28 games. Measured and not merged: the line in progress not put down for one whose own board is lost sooner, later only by its readiness's promised break (idea366; of 802 lines put down by survival a median 31 frames into them, one in ten): 24, 27, 23/27, 27 against 25, 28/25, 26, 26; the input spent for nothing 18.8% against 20.4%. Measured and not merged: a save kept -- the line in progress begun as the save keeps its three while it still breaks garbage (idea367; of 670 lines in progress put down for a wasted three on set 86, 280 were begun as the save and dropped once the save was not needed): 25, 25, 24, 23; the input spent for nothing 19.1%. Main repeated on set 87: 25 (28 the first time). MERGED (idea356-357, the owner: play slower where it can, with a random factor): where the hold lives or is lost three breaks' time on, or the line played keeps the board that long, the next line waits the profile's gap and a jitter (front.c calmGap) -- never inside a line. Finish them 25, 24 on sets 86-87, endless 27/28 on seed 86, against main's 23-25, 25, 27; the swaps' gaps barely move (median 30 frames against 29): under garbage the board is seldom that calm. Measured and not merged: a level that leaves the stack flatter before the zip (idea368): 26/27, 24; the calm stack's bumpiness 6.46, 6.29 against main's 5.91 -- the stack measure (stack=, the summary's 'the stack') reads the calm board; 81% of the bumpy boards without garbage are panels still falling. TAKEN OUT (idea363-365, the owner's choice: the nearer zip only): main with the zipper and the pace, finish them 24, 26, 20, 22/27 over sets 86-89 (92 of 111); the zipper before the pace 23 on set 88, against the main before it 104 of 112 and the nearer zip alone 103 -- the drops, the zip before every set-up and organizing over the hold cost two to three games in 28. The nearer zip (idea362) stays. TAKEN OUT (idea356-357): the pause wherever the board was three breaks' time from loss -- main with it 23, 22 on sets 86-87, without it 26, 24 (the main before the zipper 28 on set 86 the same hour); the pause delays the next break. MERGED (the pace again): only after a line that lives, with no garbage on the board or on its way, nothing falling and the window at 60 or more -- finish them 27, 25 on sets 86-87 against main's 26, 24. MERGED (idea370): the mode over the most life counts garbage on its way as garbage on the board -- a hold breaking nothing is never put before an off-mode line that breaks the garbage coming (set 86 combo_storm 2, 14200: the hold lost at 245 over a line breaking the garbage 81 frames off, lost at 409; the board lost at 14666 with no break). Finish them 28, 27, 27, 27 over sets 86-89 (109 of 112) against main's 26, 24 and 103-105. NEVER IDLE MEASURED (GAMBITI, the summary's 'never idle'): main 24.4% of half-seconds in play with no key pressed, set 86. Measured and not merged: the flattening drops alone (98 of 112, sets 86-89); organizing over the hold alone (101 of 111); nothing new, no change -- the line in progress kept while no garbage is queued or sent since it began (idea371): 25, 25, 25, 21 (96 of 112), the input spent for nothing 17.4% against 20.0%, the swaps undone unchanged. THE SWAPS UNDONE: by panel ids (GAMBITM's), 1.5% of swaps undo the swap before, nearly all the next decision's -- a swap back is let through wherever the line makes any clear, however far after (idea374 under test). THE OPENER MEASURED TO ITS HANDOVER (gambit-24 stop_after, 900 frames after either stack tops out; the opener hands over at about 414 frames, our own stack topped by the opening raise): main's first attack 326 frames, the enemy at row 11 by 1116, 130 garbage cells a minute. The opener's chain planned (search/chainup.c chainPlan, a beam over set-ups scored by the garbage the trigger sends, a swap a decision, in a share of the decision's time): first attack 233-283 frames, the enemy at row 11 by 1081-1147, 125-132 cells a minute, 109-112 of 112 survived -- it attacks sooner, not harder: its triggers are 2-4 chains within five set-ups. Not merged yet. MERGED (idea373): a line of nothing but swaps of one colour is the hold (before, only lines of two swaps or more were trimmed of them): 26, 28 on sets 86-87. MERGED (idea375, the owner: zipping is among the most important things, and flattening): calm -- no garbage on the board or on its way -- the zip before any other set-up; a zip or level of six actions or fewer over the hold where the hold is not in danger. Finish them 25, 27, 24, 25 over sets 86-89 against main's 28, 28, 25/27, 24/27 the same day; zips 347 against 303, levels 414 against 401 a set -- calm is a fifth of the decisions. TAKEN OUT the same day: endless 23/28 and fill 22/28 on it (main's 27, 26-27) -- in endless every decision is calm, and in fill the zip put first passes over the chain's set-ups. Measured and not merged: a swap back let through for a clear only where it is the clear or the line breaks garbage (idea374): 25, 23; the swaps undone 1.24% against 1.5%. Measured and not merged: in garbage games the zip before set-ups the mode does not aim at (idea377): fill 21/28 on seed 86 against main's 27. MERGED (raise1, live r891 vs LAZGamer lost in 15 s: three opening raises took the board from 601 frames to its loss to 362, under the horizon a line with nothing coming must stand -- HORIZON + REST -- so from frame 286 no line lived, and the stack rose into its top at 874 with no garbage sent): the opening raise with nothing coming leaves the board standing HORIZON + 2 REST left alone. Opener 100/100 survived to its handover (first attack 300 frames, the enemy at row 11 by 1220), finish them 26/28 on set 86 (the day's builds 25-26), fill 25/28 (main 27; opening raises 10 against 12, the same games), endless 26/27 (main 28; opening raises 1 against 28, the loss at 8359). Measured and not merged: a three on the way to a break let through near the end, race or not, every other line lost within three breaks' time and the breaking line lost a break's time later (idea378; set 87 large_garbage 7, 3221-3294: the one break dropped as a wasted three four times, the board lost at 3763 with none found again): finish them 27, 26 on sets 87, 86, fill 26 on seed 86, against main's 25, 26 and 25 -- within the noise -- with wasted threes 46-65 a set against 16-18; on lines of four swaps or fewer only, 25, 24 on sets 86-87, wasted threes 26-29. Of the boards the break search came up empty on before the losses on set 87 (gambit_reach.js), 79 of 82 had no break to find. MERGED (idea379): with no garbage on the board or on its way and no line living, a three is asked of the survival search whatever the frames left (before, a board lost more than a break's time and a row's rise away kept every three out unasked: set 85 endless 2 round 6, 8363-8655, every line lost and every clear dropped as a wasted three for 300 frames). Endless 27, 27 on seeds 85, 86 against main's 26/28, 26/27; the threes the board needed 340 a set against 45-55, wasted threes 60-61 against 54-62. Finish them 24, 27, 26 on sets 86, 87, 86 (main 25-26, 25), fill 26 on seed 86 (main 25). ENDLESS 28/28 TWICE IN A ROW on main with idea379 (seeds 85, 86, runs 3008-3009; wasted threes 64, 68 a set). The two answers 217-227 frames late in runs 3002-3003, each before the set's one loss, did not come back (59, 82 at the worst; 3-97 over the 26 runs before). Measured and not merged: idea379 under garbage too -- no line living, a three asked of the survival search whatever the frames left (idea380): finish them 25, 25 on sets 86-87, fill 25 on seed 86, against main's 24-26, 27 and 26. Every opening raise in a garbage game is taken with garbage on its way (8-9 a set of 28); of 17 games lost over seven sets, 4 had one -- the rate of every game, not a cause. NOTHING JUDGED: 579 decisions a set of 31,000 (1.8%) end with every line unjudged and the hold played (rescued=1), every one with a chain or a pop under way; three of the seven turns before the losses of sets 3004-3007 were such decisions with a break found (gambit_reach.js). Measured and not merged: three workers in place of four, a thread left to the game (main, sets 86, 87, fill 86): 26, 24, 26 survived, the decisions with nothing judged 1666-1775 a set and the clock's cuts 6-8% against 2% -- the work a worker takes goes to Gambit's own thread. Measured and not merged: a chain or a pop under way, the judging keeps half the decision's time in place of a quarter (idea381): the decisions with nothing judged 180-241 a set against 579, the clock's cuts 0.5-0.7% against 2.1%, wasted threes 9-18; but finish them 24, 24, 24, 22 on sets 86, 87, 86, 87 against main's 24-26, 25-27, and fill 28, 25 on seed 86 and 23 on 87 -- the searches' time in a cascade (the extension, the planner) is worth more than the lines it starves. Measured and not merged: garbage on the board, the lines that break judged first (idea382): finish them 23, 26 on sets 86-87, fill 27 on seed 86 -- main's 24-26, 25-27, 25-26; the decisions with nothing judged 433-499 a set against 579. LIVE, KILL FAST AND THE ENEMY TOPPED (panel-game gh-pages data/games.json -- 'top' the share of the game's half-seconds the enemy's log says it is topped out, 'secs' the game's length): e8df314d, 52 live games, 52 won -- median 62 s a win (459 s the longest), the enemy topped out a median 30.5% of the game; 758cbfa4, 28 won of 28: 54 s, 23.5% -- against other opponents (KillGore, javi against Mako). Measured and not merged: the touch beam 20 wide in place of 30 (idea383): 25, 26 on sets 86-87, fill 26. HOW THE BEST PLAYER FINISHES (Tanycanayt, 119 ranked level-10 games against people from the public archive, re-simulated by eval/lua/attackState.lua, every game ending with the replay's winner): half his attacks combos and half chains at every height of the other board (topped 49%, four of six columns at row 10+ 51%, one tall column 55%, lower 52%), chains of 3+ about 4 a minute throughout; in the last 7 s of his 72 kills combos of 4-5 41, 2-chains 34, combos of 8+ 26, chains of 3-4 22, a 5-chain 1; 5 s before a kill the other board topped 37 times, four of six columns at row 10+ 9, one tall column 4, lower 22, its stop a median 118 frames (30 or less 11%). MERGED (the owner's call, from this): finish them reads the enemy as most of its board -- the row four of its six columns reach, topped out the top -- one tall column not counted, our garbage in the air not counted, its stop not waited on (GambitNative opponentOf; live needs panel-game BotClient's top4, 007ce4f7). Switching 26/28 on seed 85, finish them 25/28 on set 86, the truth held. HOW THE BEST PLAYER DIGS (attackState.lua's own board and its breaks; Tanycanayt's 119 games against people, beside the 157 the bots played him, older builds, 93 of them won): under garbage 83% and 84% of the time; breaks a minute under garbage 8.9 against 6.1; of his breaks threes 38%, combos of 4+ 37%, chain links 25% -- the bots' 69%, 17%, 14%; combos thrown a minute 8.1 against 2.3, chains of 3+ 3.9 against 5.0; colour panels under garbage a median 31 (24-38) against 36 (29-43); topped out 55% of the time under garbage against 71%. Calm, he holds 44 panels. IDLE, THE BEST PLAYER'S: half-seconds with no cursor move and no swap (attackState.lua, the engine's cursorMoved and panelsSwapped -- held keys and raises not counted, so not the summary's GAMBITI): Tanycanayt 33.5% of 36,204, the bots in his games 62.4% of 90,096. HOW STRONG PLAYERS OPEN (the same 119 games, both sides, beside Gambit's 81 latest live games read off the stats page's garbage queues): first attack made at a median 6.4 s (Tanycanayt) and 5.7 s (the people he played); first garbage landed 9.3 s, 9.1 s against Gambit's 14.6 s; 4-5 attacks begun in the first 20 s against the old bots' 3; cells landed by 20/30/45 s 33/53/85 and 33/52/77 against Gambit's 24/36/56. Their first 20 s: combos of 4 most, then 2- and 3-chains, combos of 5, 8, 9 and 4-chains; chains of 6+ rare. The owner: combos only where their row tops the enemy out -- finish them at 11 rows, most of the board and our garbage on its way counted (topout, e814b7fe, under test). MERGED (topout, e814b7fe; the owner: a combo only where it tops the enemy out, else it is free garbage and ammo): finish them from 11 rows, most of the board and our garbage on its way counted -- finish them 26/28 on set 86, fill 28/28 on seed 86, switching 26/28 on seed 85. MERGED (opener34, e7feb0fb): the opener asks chains of 4+, then 3+, in place of 8+, 6+, 4+ -- opener 109/110 survived, the enemy at row 11 by frame 1128 against 1220, first attack 296 against 300; finish them 26/28 on set 86. The truth held in every run. Main on afb52908: fill 24, 24 on seeds 86-87 (the 28 a high draw), finish them 26 on set 87. LIVE r1001 (vs javi, 7:50, a8632d55): buried the last two minutes, the panels under the garbage 40 to 9, the later loss (rank.c's) playing breaks that spent the next break's panels -- the owner: it wasted panels near the end instead of leaving enough to break the next thing. MERGED (keeppanels, the owner's instruction): under garbage below the floor, a later loss within two breaks' time bought with a three's worth of panels more is no later loss, and of two such breaks the one that leaves more panels first (deciding about 250 moves a set): finish them 24, 26 on sets 86-87, fill 24, 23/27 on seeds 86-87 -- level with main. As first written, after the rows and the list, it decided nothing (26, 25, 24). MAIN WITH TOPOUT, OPENER34 AND KEEPPANELS (d4ec0d79): finish them 27/28 (set 86), fill 27/28 (seed 86), switching 27/28 (seed 85), endless 27/27 (seed 85). Again on the other seeds: finish them 25/28 (set 87), fill 25/28 (seed 87), switching 27/28 (seed 86), endless 27/28 (seed 86). TAKEN OUT (opener34): on set 87 the short-chain opener lost games in the opening -- frames 791, 1201, 1299, 1313, 2392 over four runs, against none before frame 4000 on the old opener (17b2f656); factory 8 at 791: a 4-chain begun at 233 with garbage landing 106 frames on, the board under it at 30 panels and lost. The opener asks 8+, 6+, 4+ again. Main with the old opener on set 87: finish them 24, fill 25 (the earliest loss 1635). MERGED (openguard, 017c552c): the opener asks 4+, then 3+, and its chain fires before the next block lands or is not begun (decide.c: the opener's deadline is the next landing) -- finish them 28, 26 on set 87 and 28 on set 86 (the first 28 on 87), fill 26, 26 on seeds 87 and 86, opener 112/112 with the enemy at row 11 by 1167 against 1220; one loss at 394 (set 87 combo_storm 4). LIVE r1008 (vs Jdawson, 1:53): buried from 630 frames on; of the boards the live search found no break on in the last 15 s, 7 of 21 had one, 5 found again in the live search's own work. And the end: garbage hung over the board on the two tall columns, columns two and three near empty -- the owner: flattened, it lives; the level line (propose.c levelLine) was planned on the board before a clear under it popped and judged as no swap there every time. MERGED (flatten): the level line planned on the board once it has settled: finish them 26, 26 on sets 87, 86, fill 26/27 on seed 86 -- level with main. THE OPENING PLANNED (openplan branch, search/opening.c): one beam of set-up paths grown through the countdown and each opener decision, its best path and trigger handed on as one line. Opener 111/111, enemy row 11 by 1116; finish them 26, 27 (sets 87, 86); fill 23, 23 on seed 86 -- the opener rule holds until a top-out, so in fill it ran all game and fired 2- and 3-chains (445 a run). THE OPENER THROWS ONLY A CHAIN THE MODE ASKS FOR: fill 26, 26 (seeds 86, 87), finish them 26 (set 86), opener row 11 by 1236. The beam died at 1-3 levels: it kept only boards with a trigger on them, and a chain is set up for swaps before one is there. HALF THE BEAM KEPT FOR ITS PROMISE (pairs of one colour touching), scored on every thread, the pool taken back from the readiness beside the decision: 8-14 levels in the countdown's 0.8-1.0 s, plans 7-13 set-ups sending 17 cells (median) to 38; fill 27/28 (seed 86), opener 112/112 with row 11 by 1319 -- slower than main's 1167: the plan's swaps take longer to press than the short guarded chain takes to fire. The row 11 median counts only the 21-26 of 112 games that reach row 11 in any run -- main's own repeat read 1190 -- and the cells sent by frame 900 are 10.1-11.0 on main and every planner build alike: the opener measure does not tell them apart. MERGED (oppace): the plan is the one sending the most for the frames it takes to press and begin (search/opening.c opPacier) -- opener 111/112 (first attack by 235 against main's 249), finish them 27, 26 (sets 86, 87), fill 28, 27 (seeds 86, 87): the first 28 in fill. MERGED: the level line walks no panel above the cursor's top row (a row-12 swap was pressed a row below; gate_gambit_engine red since flatten). Measured and not merged: raiseguard (the opening raise with garbage coming stands the horizon and a rest) on this main -- finish them 25 (set 87), fill 26 (seed 87), opener 111/112. The level line that skipped a column taller than the cursor's top row cost fill: 22, 24 on seed 86. MERGED (508603ed): such a column walked from the cursor's top row, the panels above falling into its place -- fill 27, 26 (seed 86), switching 26 (seed 86), endless 28/28; finish them 27 (set 86) the build before. Measured and not merged: freshbreak (a frontier resumed with nothing found, the next break search begins fresh) -- finish them 26, 25 (sets 86, 87), fill 25, 26 (seeds 86, 87). Measured and not merged: the keep floor at 30 panels on this main -- fill 25, 26 (seeds 86, 87), finish them 27 (set 86). OPEN (fill 87 combo_storm 4, l3102, lost 13725): the enemy topped at row 12 from 11500 on -- the test enemy never dies -- and at 13158 the hold (lost at 205) was played over a line throwing a combo of four (lost at 433): the throw is off the mode (rank.c the mode, not the most life), and the hold still had OFF_MODE_LIFE breaks' time. A real enemy topped that long is dead; whether the mode should give way to the later loss when the enemy has been topped this long is the owner's. The owner: you can't choose to die, ever -- and the reason is dying: the rise is a countdown as garbage is. MERGED (survfirst): the mode decides only between lines that live (rank.c), and a board lost to the rise within the horizon and a rest is offered the level line, the perched drops and the flattening swap as one under garbage is (Read.dying). Seed 86: both -- endless 27, fill 28, finish them 26, switching 24; the rise alone -- switching 27, fill 27; the mode among the living alone -- switching 27, fill 26; main -- endless 28, fill 27, 26, finish them 27, switching 26. MERGED: the enemy's height counts the cells each column holds, as if settled (GambitNative.lua; BotClient.lua top4 on panel-game claude/newsey-game-ask-qa8u5e) -- live r1051 read Legshot at 11 from two slabs resting on one tall column over empty ones; its four-of-six by cells was 5. TIME ATTACK (the owner: no opponent, two minutes, the score is all; chains to 13 again and again, a combo worth nothing; flatten, raise, chain): measured on 28 two-minute endless games, seed 86, by the score the game logs (SCORE) -- the bot before: median 14,445, best 24,290, one 13. MERGED (time attack's own loop): a chain designed on full rows (search/chainbuild.c -- row orders annealed for the chain's time attack score, played in an order that sets nothing off, found again after every rise), short and fired soon; while a chain falls the extension takes it on, its longest line up to 13 in the fewest swaps (the chain puzzles: a link a swap); a line lengthening the chain is the mode's; never a build the board does not live through; raised to ten rows. Median 21,050, best 34,344, 28/28; repeat 19,608; the other modes on it: finish them 25 (main 26), fill 27 (main 27). The chain going finds its next link 65-75% of the time up to 5 links, 25-50% past 8: the panels run out. MERGED (time attack's danger, on the engine's clock): a board is in danger when the rise tops it out at its speed before the work in hand is done -- the garbage modes' HORIZON + REST (360 frames) read 92% of time attack's boards at rest as dying, so it never raised, held or saved its panels, and half its chains began on 24-35 panels (median 5 links; begun on 48-59, 8-9). Now: raised only the rows the board, raised, stands a design's 190 frames through (run on the engine); flattened first (an uneven stack raised lower); nothing cleared and a design held to while the board stands 120 frames, and a hold put in a line's place only where it tops out no sooner. Median 28,207, mean 28,266, best 39,921, 28/28 (chains 2:49 3:36 4:53 5:47 6:39 7:30 8:49 9:31 10:23 11:12 12:6 13:7); the danger line alone 29,852 with 2 lost, the hold rule 28,150 with 4 lost (both lost to the raise into the last frames). MERGED (time attack, the later loss): of two lines neither of which lives, the later loss decides, never the mode's goal -- nothing coming and the rise never still, 60% of its boards at rest have no line that lives, and the goal key held the board for the mode while it climbed (seed 87's two losses on main: the hold put before survive by k812). Seed 87: median 29,169 (main 26,236), best 48,330, 28/28 (main 26/28) -- chains 2:52 3:40 4:54 5:41 6:33 7:39 8:38 9:29 10:21 11:18 12:6 13:12; seed 86: 29,242 (main 28,207), 27/28 -- chains 2:61 3:40 4:58 5:40 6:41 7:31 8:36 9:32 10:23 11:15 12:10 13:8 14:1. Tried and not merged: a line lives by standing REST once its clears are over, no fixed horizon -- 29,757 and 28,445 but 1 and 3 lost; with a line that starts nothing held to twice the rest, 24,566, 1 lost; with the stack levelled first, 26,460, 2 lost. MERGED (time attack, never a sooner death for the chain going): the extension's longest line put in the rank's place only where it lives or its board is lost no sooner than the rank's line's -- seed 86's loss was a five-chain taken on over a tower ten rows above the floor, lost 77 frames after the chain ended. 56/56 (main 55/56); median 27,022 and 27,144 (main 29,242 and 29,169) -- chains 2:68 3:49 4:45 5:57 6:42 7:25 8:35 9:28 10:28 11:20 12:2 13:5 and 2:52 3:52 4:58 5:33 6:36 7:36 8:29 9:34 10:28 11:14 12:4 13:7. Merged for the owner's rule over the score: you can't choose to die. MERGED (fill's break search, its share): in fill, with garbage on the board, the break search takes 90% of the searches' time (75% in every other mode) -- all eight of fill's losses on main were combo storms and factories: the board full of converted panels and the next slab landing before a break on it was found. Seed 86: fill 27, 27, 27 of 28 at 90% (main 23 and 24, the build before today's 24 -- today's runners); at 90% for every mode finish them fell to 22 (main 27), so fill alone; finish them on it 26, its games never in fill. Main, seed 86, today: finish them 27, switching 27, endless 24/25 (three runners shut down). REVERTED: switching on it 24 and 24 of 28, the build before it 28/28 the same hour -- switching's fill stretches play worse with the break search's 90%; fill alone gains, switching loses more. Finish them at 60% in its own mode: 24/27 (75%: 27, 26). RESTORED: switching, seed 86, four runs on each, alternated -- with fill's 90%: 24, 24, 28, 26 (25.5); without: 27, 28, 23, 26, 26 (26.0). The same code scores 28 and 23 an hour apart: switching's run-to-run spread is five games, and one run against one measures nothing. Fill's gain (27, 27, 27 against 23, 24, 24) stands.

MERGED (readiness): under garbage only about 43% of landings found a break ready, and losses came where several slabs landed unready. propose.c readyBuild offers the one-swap moves that bring the nearest break nearer -- on the board the incoming garbage lands on, or on the board as it stands -- and one rank rule (1'r, READY FOR THE NEXT BLOCK) puts the readier of two moves first: a break in reach once the next block lands, else, under garbage, a swap that brings the nearest break nearer, the hold included; it replaces the separate readiness rule it was built beside. Fill's aim never empties: where the enemy has no room for a three-chain, fill still plays a three-chain (an empty list let combos through). Seed 86: finish them 26/27 (one runner shut down; main 23-25 that afternoon), switching 24 (main 20, 21, 22), fill 23 (main 20, 21, 22, 22); readiness swaps played about 200 times a run (45 before the rank rule).

MERGED (1'g, the hold): the rule that keeps a move near the garbage ranks two moves, never a move against the hold -- it held still for seconds over a cut or a set-up low on the board while the stack neared the top (the factory and combo-storm losses). Seed 86: fill 26/28 (23 the build before), switching 25 (24).

MERGED (holding for nothing): under garbage the input reserve is kept only where some line of the decision breaks garbage -- holding the inputs for a break that is not on the board builds none; and the hold wins on fewer actions only where the move would spend that reserve. Seed 86: finish them 24 (main 24), fill 26 (main 26); holds 28% and 30% of decisions (main 35% and 38%).

MERGED (set-ups lost alike): under garbage a set-up or a line toward the next break goes before the hold whenever the two are lost alike -- no longer only where it tops out no sooner by a frame. Seed 86: finish them 24 (main 24), switching 24 (main 23); holds under garbage unchanged (28-29%): the condition seldom decided.

MERGED (`5d2c595e`, run 7255, 2026-12-01 ET): the line in progress kept by the readiness key, finish's combo over a line of threes and fill's chain of three or more over a plain line under garbage. Switching base 283 against main's 154101b0 on the same 28: survived 28 (27), the mode passed over 827 (975), swaps that do nothing 1.4% (2.2%), input spent for nothing 13.0% (14.6%), finish aims met 47% (46%), fill's 3x 27% of its attacks (23%), wasted threes 0.91 a minute (0.89). Live loss r3359 (Corporate, 2026-11-30) turned at 3773 on main's readiness key putting a carried 6-cell break down for a set-up that promised one.

MERGED (`dcd65c8f`, runs 7759, 7697, 7709, 2026-12-02 ET): the modes' own lines first -- in finish them an eight or more over a smaller combo, any combo of four or more over a line of threes, an eight kept in the making over a small combo that breaks nothing; fill breaks with chains and counts any chain of three or more it makes as its own -- a break found over a break promised, the window's floor on the board played on, the opener's reserve and its break that keeps the window, a line no longer breaking offered as any line. Finish base 311: 28/28, eights 159 (main 62-73 a run), aims met 49% (48%), wasted threes 0.76 a minute (0.88). Fill base 357: 28/28, combos 506 a run (about 600). Switching base 333: 27/28, eights 69 (40), aims met 49% (47%), wasted threes 0.80 (0.91).

MERGED (`b52a40c2`, runs 8114, 8028, 8086, 8070, 2026-12-02 ET): fill breaks with chains of three or more and with lines that fire no combo before combo breaks, the window's allowance WALK_EARN wider for them; finish them keeps an eight in the making from a smaller combo; under garbage the window's floor puts a cheaper break first; the opener keeps its reserve only while holding is safe. Finish base 311 against main's dcd65c8f on the same 28: survived 28 (28), aims met 51% (49%), eights 134 (159), 8+ 0.98 a minute (1.08), wasted threes 0.80 a minute (0.76), input spent for nothing 15.9% (15.4%). Fill base 367: survived 28 (main 25). Fill 28/28 on 367 and 377, switching 28/28 on 343 and 353.

WHAT THE LOSSES ARE (runs 3226-3242, seed 86): floods -- combo storm, factory, large garbage; combo_storm-6 lost 8 of 15. Wins and losses of those patterns are alike on every count kept: time under garbage 73% and 77%, held under garbage 25% and 26%, breaking under garbage 42% and 42%, material under garbage median 36 both. The same game won and lost parts at its second decision (3.4 s): the searches are timed, the runner's speed decides what they find, and the two games are different games from there. What separates them is the end: a break ready after a landing in the last ten seconds 8-18% of the time in losses, 38-43% in wins. NOT MERGED (lost alike from five breaks' time, rank.c lostAlike, three on main): finish them 27 and 24, fill 25, switching 22 -- 98 of 112, main's runs beside it 98. NOT MERGED (under garbage, of two breaks lost alike, the more garbage for each action before FOCUS): finish them 23, fill 25 (main 24, 26); garbage cells per input 0.94 and 0.97, main's 0.94 and 0.96 -- the order does not change what a dig gets for its inputs. NOT MERGED (1'' -- the set-up, zip and level before the hold -- from the slab told of, not only landed): finish them 25 of 27, fill 25 (main 24, 25-26); before a landing the hold 24-36% and set-ups 7%, as main: nearly every decision before a landing is on a board lost inside eight seconds unless a break comes, where the survival keys decide before 1'' is reached. NOT MERGED (the hold played only over lines it beats -- the order is not transitive, and the merge put the hold first over a set-up 1'' itself puts before it in 456-775 decisions a run): finish them 24, fill 23 and 24 -- 71 of 84 on the sets main made 73 on; holds 3-11% fewer, a break ready after a landing 42-48% (main 41-45%). NOT MERGED (lost alike on the frame each board is lost, no walk charged -- 8 frames an action, a set-up of six charged half a break's time): finish them 24, fill 23 and 25 -- 72 of 84 against main's 73; holds 5-10% fewer, a break ready after a landing 1 point more. Two changes that cut the hold and survived as main did: the hold is not what loses the floods. NOT MERGED (zips under garbage -- the panels at rest below the lowest garbage zipped while it lies there and while it pops; propose.c zipLines offered none under garbage, 221 of 23,884 decisions): finish them 21, fill 22 and 23 -- 66 of 84 against main's 73; holds a third fewer, but decisions with 0-5 actions left 16% where main has 7%. Under garbage the input window is what runs out: an action spent on anything but a break is one the next break lacks. WHERE THE ACTIONS UNDER GARBAGE GO (main, runs 3246, 3250, 3256, floods): 37% break, 31% set a clear up, 10% clear, 20% come to nothing. Lines dropped before played out (front.c GAMBITE, counted once the swaps still planned are counted too -- before that a line was logged dropped while its last keys were still to press, half the count): about 5,600 actions of their own a run, 8% -- 1,422 a carried line dropped as a three the save did not confirm (decide.c, carryNone 20; the owner asked whether a three on the way to the line's own break may be played under garbage), 847 put down by survival first (rank.c 1.), 544 a 2x not taken to three. NOT MERGED (trial, the owner's rule on threes left as it is: under garbage the line in progress that still breaks garbage kept over the three on its way): finish them 24, fill 26 and 20 -- 70 of 84 against main's 72-73; the drops for a three about 1,000 actions a run where they were 1,422, the actions lost to lines dropped no fewer. THE NOISE FLOOR (main's finish them and fill runs, sets 86 and 87: 86% of games survived): one run of 28 has a spread of 1.8 games, so two runs differ by 2.6 by chance alone. A gap is real at two spreads: 5 games on one run each, 3 on three, 2 on six. Every change above moved 3 games or fewer on three runs -- none is told from main, better or worse, except zips under garbage (7 down). NOT A SETTING (two worker threads, gambit-24 workers=2, on main's code): finish them 21, 24, 24 against main's 24, 26, 24, 23 of 27; fill 27, 27, 24 against main's 24-26, 24, 24 on the same sets; switching 23 against 23 of 27 -- 145 of 168 against main's like-for-like 143: within the floor, the live machine keeps its one thread.

What is done next, and in what order: `plans/gambit-next.md` -- the one plan; the infra under it (threads, intentions, the schedule, the shape math, the warm start): `plans/gambit-infra.md`.

Those runs were not at level 10: nothing set the level, so the client's default, 5 (51 health), was played. `7ab7a861` sets it.

| mode | level 11 | runs |
|---|---|---|
| finish them | 14/24 (combo_storm 2, factory 7, large_garbage 5); aim 83% | `7ab7a861` |
| pressure | 18/24 (combo_storm 4, factory 8, large_garbage 6); aim 17% | `7ab7a861` |
| big chain | 12/24 (3, 5, 4); aim 3% | `50dba0ce` |
| build | 15/24 (2, 6, 7); aim 11% | `50dba0ce` |
| switching | | |

At `01290f76` (no assumed garbage; the board's own chain this decision's): finish them 19 (combo_storm 7, factory 5, large_garbage 7),
aim 83%; pressure 18 (6, 7, 5), aim 16%; big chain 13 (1, 6, 6), aim 3%; build 14 (1, 6, 7), aim 10%; switching 16 (4, 4, 8), 376
switches over all 12 directions. Walk 3.5-3.6 cells, 19-20% of jumps 6 or more.

Flags against it: keep -- big chain 16 and 15, build 16 and 15, finish 18, pressure 15: on for the chain modes (their profiles), off
for the attack modes. Attack first (of two breaks, the one that sends garbage) -- finish 15, pressure 17, and no more attacks a minute
(finish 13.2 against 13.5, pressure 10.9 against 10.7): gone. Aggression at the baseline: finish 13.5 attacks and 83 garbage cells a
minute, pressure 10.7 and 98.

A second run at `3250be09` (keep on in the chain modes): finish 17 (6, 5, 6), pressure 18 (6, 5, 7), big chain 12 (1, 6, 5), build 14
(2, 5, 7). The spread of one condition is about 2 games a run; keep is +1 over three runs in each chain mode, within it. combo_storm in
the chain modes (1-2 of 8) is where the games are lost. Aggression holds at 10-13 attacks and 83-102 garbage cells a minute.

The material floor at 30 in the chain modes (an experiment, gambit-rules-floor30.json; the rules keep 24): build 17, big chain 18 --
combo_storm 4 and 5 of 8 against 1-2. On combo_storm the chain modes held 26 panels under garbage against finish's 32: their own
5-chains spend what the board lives on.
Repeated: big chain 18 and 16 (13, 12 at the floor of 24), build 17 and 15 (14, 14); finish 16 (19, 17) and pressure 18 (18, 18) at
30 -- the chain modes gain, the attack modes do not. The rules' floor is 30 for every mode.
At `35e93c15` (the rules' floor 30, every mode): finish 18 (5, 6, 7), pressure 15 (2, 8, 5), big chain 15 (1, 8, 6), build 18 (4, 8,
6). Blocks thrown a minute: finish 15.0, pressure 16.8, big chain 17.3, build 17.8. Big chain's combo_storm 1 of 8 against 4-5 a
run before: the floor is within the noise; combo_storm is still where the games go.
On combo_storm under garbage (the games' own logs, 342 and 344), finish was offered 4379 entry lines, 2444 break lines and 982
clears; big chain 207, 1042 and 8. The searches aim at the list, and big chain's (8-chains, and the defence's combos of 4) holds
almost no break the board can make.
At `0a332d80` (the one rule: the list's entries, then a three that breaks, then the last resort; no defence entries): finish 16 (4, 7,
5), aim 81%; pressure 20 (6, 8, 6), aim 17%; big chain 16 (4, 7, 5), aim 1%; build 14 (4, 4, 6), aim 6%. Blocks thrown a minute 15.9,
17.2, 17.8, 18.3. combo_storm in the chain modes 4 of 8 against 1-4 before; build's factory 4 of 8 against 8.
The chain modes' early deaths (game 6 of combo_storm, frames 680-840, in four runs) were the keep flag: before the first volley lands
nothing lives, and keep put the line that spends fewest panels before the later loss -- big chain held where finish broke the volley
as it landed. A mode is only its list: the flags are gone.
At `27c2b421` (no flags): finish 17 (5, 7, 5), pressure 18 (4, 7, 7), big chain 20 (6, 8, 6), build 15 (4, 5, 6) -- 70 of 96 against
66. Big chain's early deaths are gone. Of the lines played that met the rule: finish 85% entries, 0% threes, 15% last resort;
pressure 22/55/23; big chain 2/71/27; build 13/63/24. Blocks thrown a minute 15.8, 16.6, 17.1, 16.4. Build's factory (4-5 of 8 in
two runs, 8 before) is where it loses.
Under garbage, 15-25% of decisions played a line that loses 60 frames or more before another offered (a carry or the three's break,
where a line breaking the same garbage and ending in a combo -- a last resort -- outlasted it by 100-180 frames): both outlived the
next decision, so they ranked alike and the list chose. Alike within a break's time of each other (`fa3305e0`): finish 14, pressure
13, big chain 14, build 17 -- 58 against 70, the last resorts up from 15-27% to 20-41% of the lines played. The frames a last resort
buys now the board pays for later: reverted.
At `e19b1870` (the breaks already found, kept across decisions -- plans/gambit-infra.md F): finish 19 (5, 7, 7), pressure 20 (6, 8,
6), big chain 22 (6, 8, 8), build 19 (6, 7, 6) -- 80 of 96 against 70, the best yet. 9% of the readiness checks answered by a break
already found; think 300 ms a decision; 0 divergences, 0 late moves.
At `c9638fca` (intentions kept across decisions, and routes -- gambit-infra.md A, B): finish 17 (5, 6, 6), pressure 16 (5, 6, 5), big
chain 20, build 15 (5, 7, 3) -- 68 of 96 against 80.
At `fd23d88f` (no line judged twice, the readiness time split over the checks still to ask, work on the way): finish 17 (4, 7, 6).
From here one mode at a time, finish first, on the latest build only; every mode again once finish holds, for regressions.
At `880cca5b` (the readiness searched on every thread, two workers): finish 14 (5, 5, 4) -- the readiness checks fell from 12 a
decision to 8, and two games died before frame 1400. The workers are off by default again. Next: the intentions and routes taken out.
At `f9a30f5c` (the intentions and routes taken out): finish 19 (7, 7, 5), the best's again. Of the boards after each loss's turn,
searched again with more time, 58 of 60 had no break to find (run 374): the board is lost at the turn, by the line played there.
Of two lines that do not live, the one leaving the nearer next break before the list's entry (`1659fda8`): finish 14 (2, 8, 4) --
the last resorts from 16% to 38% of the lines played, the material under garbage 25 to 22. Reverted: the list orders what the board
can afford, and a nearer break bought with a last resort is paid for in panels, as the narrower alike was.
The material floor (outcome.c) judged a line that leaves no break to build lost the frame it is done -- measured against the board
as it was asked, once a game: never asked again after the game's first decision under garbage, and blind to a board that loses its
break by itself (a slab's pop ending). In 384's large_garbage-2 it held through 14 decisions of a 424-frame stop, every walk toward
the break judged lost 41 frames before the hold. It is now measured against the board left alone, asked every decision.
At `e4aa58dc`: finish 22 (6, 8, 8) -- the best yet; one of its two losses 24 frames from the end. The other's turn played an entry
lost at 128 over a break lost at 371: the narrower alike measured again, now that the floor no longer marks lines lost early.
Narrower alike at `778441d5`: finish 18 (5, 8, 5), last resorts 25% -- reverted for good. At `f2edda00` the incremental infra whole
(plans/gambit-infra.md "E and F, built whole"), measured as one: with two workers 9 -- on a runner's two cores (its log: two threads a
core) a worker takes Gambit's own -- so the workers are off. At `145d58a5` (no workers, the readiness asked by its yield, every
landed board searched once a decision): finish 20 (6, 6, 8); 54,000 of 250,000 checks were a board searched already that decision.
Its early loss (factory, frame 723): 190 frames with no break in reach, every decision a line within the list lost 58 frames before a
last resort, the two "alike". Alike only while a break is in reach (`727c7248`): finish 14 (4, 7, 3), last resorts 27%, material
22.9 -- the third measure of the same thing (with the narrower alike twice): a later loss bought with a last resort is paid for in
panels. Reverted; the alike rule stands as it is.
A LIFE KEPT: of the lines played under garbage that lived, with nothing new told after (the next block landing on the same frame, as
many queued), the next decision had a line that lived 79% of the time (run 389) -- the engine predicts every frame, so it should be
all. One cause: readiness looked from a frame on past a line's end, the hold the next decision asked from where the board settled --
one trajectory, two boards a frame apart, so the break found on one was never found again by its key. Now a line past the landing is
ready from where it ends. The summary counts it ("a life kept"). The most of the rest (7 of 17): the line in progress itself -- it was
never asked readiness, so a line that lived by a break in reach lost it the moment it was carried on. It is asked now, as any line.
Measured: `284b3a33` finish 19 (5, 8, 6), a life kept 82% of 422; `2a8a1f38` finish 19 (4, 8, 7), a life kept 88% of 672 -- lines
that live half again as many. Two combo_storm games lost in the first wave (frames 387, 551): the opening raise toward the rules' ten
rows, then the rest of the wave shown after it -- new information, not a prediction gone wrong.
Ablation (`bd0cf187`, the kept plan's seeds, intentions and routes off): finish 17 (5, 8, 4) against 19 with them -- they stay. Builds
this close have run 17 to 22: one run of 24 games has a deviation near two, so a change of a game or two is under one run's noise. Kept lines played about 800 times in 20,000 decisions, routes 13. The readiness
checks rose from 10-11 a decision to 12-13 with every break search's share cut with them, and the decisions left no time to judge
anything doubled (6-17 to 14-31).

TWO DEATHS ARE TWO FRAMES: in large_garbage (run 393, games 6 and 7) the hold was played over a toward line known to die 61 and
53 frames later -- every line on the board a known death, and a dead line never beat the hold (rank.c beatsHold), so the later one
was marked idle and ranked under it. A known death beats holding now when the hold's is a death too, and later.
Measured (`22947c95`): finish 20 (6, 8, 6).
EVERY SWAP ON ITS JUDGED FRAME: combo_storm-3 of that run held four decisions for the line in progress waiting on the board
(carry_wait, lost at 478), then dropped it as dead -- its next swap was due between two decisions, and a decision takes about as long
as the gap. The judge presses a settled line's next swap as soon as its pair can be walked to, so the hold played was never the line
judged. Now the line played is handed to the frame loop whole, each swap with the frame the judge pressed it from (answer.c handAt,
front.c lineDue): a settled line's swaps after the board settles, a line whose first swap waits a hold with the whole line handed.
A JavaScript host (gambit.js) presses a hand as soon as it can, so it is handed only what the judge pressed so.
Measured (`5c374828`): finish 16 (4, 8, 4). In large_garbage-2 the line in progress lived (13047, its first swap two frames off), was
handed on behind a hold and never pressed: the frame loop followed a hand only while the question out was unpaced, and the question
after a hold is paced. A swap with its judged frame is now pressed on it, paced or not, and a line the frame loop cannot press on is
logged with why ("LINE dropped").
Measured (`595d88f3`): finish 21 (5, 8, 8) -- large_garbage 8 of 8; the three losses combo_storm, a life kept 90% of 644.
THE LINE IN PROGRESS AT ITS FIRST FRAMES (`9dc31485`, backed out): of the lives not kept, the line in progress judged again at the
next decision pressed its swaps as soon as it could, not when the decision that began it did, and could stop breaking
(carryDrop=3). Judging each carried swap no sooner than its first frame: finish 7 (2, 2, 3), a life kept 82% -- the carried line
judged to live to 559 while the game was lost at 1525 (factory-8), so the line judged and the line pressed parted.
NOISE, MEASURED: `da1c30e7` decides exactly as `595d88f3` (it only logs more) and scored 17 (4, 8, 5) against 21. One run of 24
spans at least 17 to 21 on the same code, so a single run tells nothing under about five games; a change is judged on two or more.
A LIFE NOT KEPT, LOOKED AT (GAMBITK, both boards logged): the four pairs of large_garbage-5 (run 398) are the horizon, not a fault --
a line lives when its board stands HORIZON + REST (360) frames past now, and a decision later the same lines are judged lost at 411
to 684: past where the last one looked. The engine did not disagree with itself.
THE HORIZON, LONGER (`dbdb4b3c`, backed out): HORIZON 240 -> 360, so a line that only outlasts 360 frames no longer reads as one
that lives: finish 20 and 18 against the same code's 21 and 17 at 240 -- no better, and the clock cut up to 152 decisions a run.
SAVING WEIGHS EVERY LINE (`66e29793`, backed out): while saving panels up under garbage, key 7 weighed every line's panels, the
hold among them, not only two breaks': finish 20 of 23 and 18 -- the same as without it, so the list keeps its place.
UNDER GARBAGE, THE MORE BROKEN: in combo_storm a line lives on 3-21% of the decisions under garbage -- nearly every choice is between
lines that are all lost, ordered by the list, which in finish them ranks attacks, not the garbage broken. Of two breaks under garbage
that neither lives, the one that breaks more now comes before the list (rank.c 7b). Measured (`9d55ecb4`): finish 21 (7, 7, 7) and
19 (5, 6, 8) -- combo_storm 12 of 16 against 9, aim met 80% as before. Kept.
ONE TRY OR TWO: large_garbage-4 (run 403, 3604) played a break lost at 109 over one lost at 348 -- alike, both past rankSave (97),
the list deciding. Two that do not live are no longer alike when the shorter leaves the board only one break's time (under twice
rankSave) and the other a break's time more. Narrower than `778441d5` (any gap of a break's time), which raised the last resorts to
25%. Measured (`4ee0bf1b`, and `31347edc` that decides alike): finish 21 (8, 7, 6), 22 (6, 8, 8), 21 (6, 8, 7) -- against about
19 before; the list's entries fell from 84% of the lines played to 79%. Kept.
WHERE THE MACHINE GOES (cpu_watch.sh, run 407): a game's runner is 53% idle -- Gambit's thread 0.86 of a CPU, the game's drawing
(llvmpipe) 0.84, the rest a tenth; its four CPUs are two cores (0 and 1 one, 2 and 3 the other), and Gambit could be put on CPU 1,
the drawing's own core. Now the game is on CPU 0, Gambit's thread alone on the other core, and its workers, at the idle class
(SCHED_IDLE), on the two CPUs left.
Measured: one worker, not pinned (run 408), finish 20 -- the worker 0.09 to 0.18 of a CPU, the machine still 49% idle; pinned, two
workers (run 410), 19 -- each 0.07 to 0.11. The workers had nothing to do: the readiness jobs are a few boards a decision. TWO PLANS AT
ONCE: with workers, the break search (92 ms of a decision's 310) runs on one of them beside the other searches (149 ms), in all of
their time (answer.c breakBegin, breakEnd), its judging its thread's own (judge.c judgeCtx, outcome.c cache: LOCAL).
With a second worker, the survival search (32 ms, asked after the judging when nothing lives) runs on it from the start too, in the
same time, its board the decision's alone; the judging takes it when it asks (decide.c svJob).
Measured: the break search on a worker (run 411) 19, the workers 0.20 to 0.31 of a CPU, Gambit's own thread down to 0.78 -- it waited
for the break search to reach the end of the searches' time; with the survival search on the second (run 412) 22 (7, 8, 7), the
workers 0.42 to 0.48 each, the machine 30% idle where it was 49. Now the workers are taken back the moment the other searches are
done, each keeping the best it found, so Gambit's thread never waits on them (answer.c breakEnd) -- measured with the next (run 415):
finish 14, 18 of 120 boards searched again had a break the live search missed where 1 to 3 had: the other searches end early, and
the break search was cut short with them. Backed out: the workers run to the end of the searches' time.
ALL THE SEARCHES AT ONCE: with three workers the decision's searches run side by side, each its own thread's nodes and buffers
(LOCAL): the break search, the survival search, the chain extended or begun (propose.c searchExt) and the planner's list split in two
-- its first entries planned on Gambit's thread, the rest on a worker, two beams each led by its own entries, their lines merged
(propose.c searchPrep, searchMerge; answer.c breakJob). Two workers by default became three.
Measured (`fc7867b1`, run 417): 15 of 24 games crashed in their first seconds. ThreadSanitizer on the C checks with three workers
found the races, 838 reports: the floor's scratch board (facts.c endFacts EB, ES), the board facts' (FB, FS), the fill's, one of the
planner's arrays (jobN), and poolBusy read unordered -- each thread's own, or atomic, now; 0 reports. `build.sh tsan` runs it, in
gambit-24's C checks and gate_gambit_engine. And the readiness the last decision left on the workers is taken back as a decision
begins, not at its judging: the pool was still busy when the searches were to begin, so none of them ran on a worker.
Measured (`ee9dfef7`, run 418): no game crashed, finish 17 (3, 7, 7); Gambit's thread 0.45 to 0.54 of a CPU, the workers 0.33 to 0.40
each, the machine a third idle -- every search side by side still took half of what was left, as one after another, and Gambit's
thread waited for the break search. Now each has the searches' whole time, Gambit's planner keeping back a fifth for the level and the
readiness lines (propose.c searchBeside).
Measured (`eb712c0e`, run 419): finish 21 (7, 6, 8), no crash, 0 boards predicted otherwise; aim met 81%, the list's entries 83% of
the lines played; the workers 0.47 to 0.53 of a CPU each, the machine 17 to 26% idle where it was 49; both factory losses after frame
19,700.
THE FLOOR KEPT BY RAISING: combo_storm-6 (run 419) spent its panels from 53 to 11 over 850 frames -- attacks, then breaks -- and was
lost with none left to break with; the raise was the opening's only ("never after"), and the rules' material floor only kept clears
that break nothing out. Now below the floor, not topped and under `to`, the stack is raised as the opening raises it -- a line that
lives or breaks before it (decide.c refill, answer.c).
Measured (`19e641e6`, run 420): finish 23 (7, 8, 8) -- the best yet; aim met 82%, the list's entries 83%, 0 boards predicted otherwise.
The one loss (combo_storm-3, 13995): at 13897 a break was there the live search missed and the reach report's wide search found in
148 ms.
TWO WIDTHS AT ONCE: the touch beam is searched 30 wide and then, if it finds nothing, 100 wide, one after the other in the break
search's time -- the wider is what the time cuts. Under garbage, a fourth worker searches the wider beam from the start beside the
narrower, and its break is played when the narrower finds none (answer.c JOB_WIDE, search/break.c touchFrom). Measured (`ff565443`, four workers,
run 421): finish 21 (7, 6, 8), 5 of 31 boards searched again had a break the live search missed where run 420 had 1 -- the misses
the narrower beam's, at 132 to 221 ms: four workers on the two CPUs the game and Gambit's thread leave are no more CPU, each search
slower. Three workers by default again; the wider beam runs only with a fourth.
The break search on Gambit's own thread under garbage, the planner on a worker in its place (`c60b511c`, run 422): finish 18 -- the
planner at the idle class lost more than the break search gained, and Gambit's thread still sat half idle (the break search ends early
once it has a break). Backed out: the layout of run 420.
EVERY STEP DOES SOMETHING: the lines with work on their way (propose.c wayLines) were offered 2,500 times a run and played 12 to 24:
of two that meet the same entry the order took the one the cursor walks less, and a line on the way walks a step more; a route (two
lines made one) walks more still. Now of two that meet the same entry, one that presses every swap of the other and more that helps --
work on its way, a route -- comes first, however far it walks (rank.c 8b, holdsLine).
Every run with 0 divergences and 0 late moves. Half the searches' time to the break search under garbage (share50): finish 13, pressure 16 -- no better. At the turn of every loss the move was mostly the hold (finish 437 of 443, pressure 112
of 118).
SEVERAL IDEAS AT ONCE (`8391d630`, run 424, finished 00:19 ET): finish 20 (5, 8, 7) -- combo_storm lost at 387, 3063, 16863,
large_garbage at 7093; combos and chains about as run 420; 0 frames over, 0 keys dropped, 0 late moves, 0 divergences. The clock cut
221 of 20,238 decisions where run 420 cut 17: every line ranked was asked its ideas, under garbage too, where they came to 0.06 on
average. Lines firing two ideas: 1,576 offered, 233 played; 1,691 lines threw two blocks or more; 380 clears begun while another
cleared. Every move on the way: 401 cells a minute; of 15,943 swaps 14% cleared, 31% set up, 38% broke, 16% nothing. Aggression 16.5
(420: 16.9), aim met 84%, the list 85%. Own chain cut 112 times: 108 with no line living, 4 with lines living -- the two in progress
(combo_storm-6, 1654 and 1679) cut a chain outside the list while the hold died. Now the ideas are asked only with no garbage on the
board, 8 lines a decision at most, and more thrown and more ideas decide only between lines that live; the log says how many living
lines kept the board's chain (`ownKept`).
Measured (`a141a6ae`, run 425, finished 00:36 ET): finish 22 (7, 8, 7) -- combo_storm-3 lost at 9700, large_garbage-6 at 6517;
0 frames over, 0 keys dropped, 0 late moves, 0 divergences; the clock cut 27 decisions (run 424: 221). Own chain cut 154 times: 0
while a line that lives kept it (the plan's 0), 14 while every line that lives cut it, 140 while none lived. Aggression 17.0 -- the
most yet -- aim met 81%, the list 85%. Every move on the way: 407 cells a minute; of 16,974 swaps 14% cleared, 32% set up, 37%
broke, 16% nothing; walk 3.2 cells, 17% jumps of 6 or more. Several ideas: 244 lines firing two played, 1,822 lines threw two
blocks or more, 394 clears begun while another cleared; the ideas were asked 12 times (the boards are under garbage 84 to 99% of
decisions). Both losses ran out of material under garbage: large_garbage-6 held 14 to 23 panels for 800 frames, combo_storm-3 went
from 45 to 26 in 500 frames of breaks, each with no break left to make -- the open question of a reserve before garbage lands.
THE RAISE IS A PLAY: the floor's raise (run 420) was a gate -- below 30 panels, the stack under 10 rows counting garbage, nothing
moving -- that in both of run 425's losses never opened: one raise each, the opening's, at frame 216, the board under a slab or popping
nine decisions in ten. Now after the opening a raise of one row and of two is a candidate whenever the board is still and not topped,
judged as the hold is on the board it leaves (garbage on its way landing as it comes, the frames it takes in its loss) and ranked with
the rest: played where it does better than holding -- a later loss, a break nearer or ready.
Measured (`35fb2778`, run 426, finished 01:50 ET): finish 16 (4, 6, 6) -- factory lost twice (3116, 10807) for the first time since
run 418; 1 late move, the clock cut 55, lines that lived 313 (run 425: 494). Factory-2 never raised: the raise judged its readiness on
every still decision, out of the time the lines' readiness had. Now the raise is judged only where nothing fits -- no line lives, or the
board is below the floor -- after the lines' readiness, in the time left; the log counts it (`raises=`).
Measured (`a8ab8ce6`, run 427, finished 02:04 ET): finish 19 (5, 8, 6); the raise was offered in no decision -- it waited for a board
with nothing moving, and a board where nothing lives always has something moving. Now it is offered where the floor's raise was (no
chain falling, the game allowing a raise) and the engine's raise says whether the rows come in.
Measured (`31a71b71`, run 428, finished 02:17 ET): finish 19 (5, 7, 7); the raise offered in 2 decisions -- judged after the lines'
readiness, in time the readiness had already spent. Runs with the floor's raise: 23, 22; with the raise as a judged play: 16, 19, 19.
The floor's raise is back, its 10 rows counted on the panels, garbage aside: a board under a slab is raised again.
Measured (`a3219524`, run 429, finished 02:31 ET): finish 19 (5, 8, 6); lines that lived 577, the clock cut 33, 0 late moves. Two
losses had a reason in the ranking: combo_storm-1 at 351 raised in the opening while nothing lived and the garbage landed that frame
(a break that lasted 310 frames was offered) -- now the opening's raise gives way to a break where nothing lives, as the floor's
does; large_garbage-3 at 2873 played a break lost in 46 frames over a hold lost in 290 -- of two that die a break came first while
it outlived the next decision's reaction (13 frames); now while it leaves the next decision a break's time (rankSave), the bar the
order's "lost alike" already reads.
Measured (`ee07a342`, run 430, finished 02:44 ET): finish 18 (5, 6, 7). Factory-4 was lost at 828 holding a line it could not press:
three answers running (797, 806, 821) were refused by the frame loop, their 14 keys over the input allowance (GUARDED), while the
judge had priced the walk under the allowance and kept the line -- two measures of one fact. Now the judge cuts a line whose first
swap's walk is over what the allowance leaves, as the frame loop refuses it, and the order takes one that can be pressed; the summary
counts the answers refused.
Measured (`68de6463`, run 431, finished 02:59 ET): finish 21 -- combo_storm 8/8 for the first time, factory 8/8, large_garbage 5/8
(4121, 12744, 12977); 0 answers refused by the input allowance, 0 late moves, 0 frames over, 0 divergences; aim met 81%, the list
85%, aggression 16.9; own chain cut while a living line kept it: 0. Every large_garbage loss ran out of material on a board topped
out under slabs (large_garbage-5: 23 panels for 2,000 frames, then 9): topped, the rules never raise ("A raise is never made on a
board topped out"), so the reserve there is kept only by what the breaks convert.
THE NEXT BREAK'S PANELS: topped under garbage, or below the floor -- where the stack is never raised, or is short -- of two breaks the
one that leaves more panels under the lowest garbage comes first (rank.c 7a, after the material and the saving keys, before the list):
what a break converts lands there, and the next break is made of it (`outcome.c matLeft`, the facts' own material reading).
Measured (`dd0f1f81`, run 432, finished 03:14 ET): finish 22 -- large_garbage 8/8, combo_storm 7/8 (7884), factory 7/8 (2105); 1
late move, 0 refused, 0 divergences; aim met 80%, the list 82%, aggression 15.8; own chain cut while a living line kept it: 0.
combo_storm-5 lived at 7642 and 7656 (5 lines of 13) and nothing lived from 7682: a life not kept. factory-3 was lost with breaks
there the live search did not find -- at 2063 (the break search cut by the clock, br=0/t3/cut; the reach report's touch search found
one with 5 touches in 74 ms) and 2097.
UNDER GARBAGE WITH NOTHING LIVING, THE WORKERS TO THE BREAK: the decision after one where no line lived does not split the planner
or extend the chain on a worker -- both stay on Gambit's thread, one after another -- so the break search and the survival search have
the two cores the game leaves (propose.c searchPrep, lastNoneLived).
Measured (`9b25576f`, run 433, finished 09:30 ET): finish 21 (8, 7, 6) -- a life kept 72% (run 432: 80%), aim met 78%, walk 3.5 cells
with 20% jumps of 6 or more. The chain, kept on Gambit's thread, ran first and took half the searches' time before the planner began.
Now only the planner's split is given up there -- its whole list on Gambit's thread in its full share -- and the chain stays on its
worker beside the break and survival searches.
Measured (`8345dccd`, run 434, finished 09:44 ET): finish 19 (4, 8, 7), a life kept 74% (run 432: 80%). The workers given to the
break search under garbage, two ways (runs 433, 434: 21, 19), against the layout of run 432 (22): the idea is kept open -- what costs
the lines that live is not found yet -- and the layout of run 432 is back while the next mode is worked on. Finish them is at 22 (run
432): big chain next.
BIG CHAIN, the first run (`0e077871`, run 438, finished 09:57 ET): 20 (combo_storm 4/8 -- 3501, 7854, 16748, 17981 -- factory 8/8,
large_garbage 8/8); 0 late moves, 1 frame over, 0 divergences; own chain cut while a living line kept it: 0; aim met 1% (17 of 1,327
attacks an 8-chain or more), the list 2%, threes that break 67%, last resorts 32%; aggression 18.1. Every loss ran out of panels (12
to 19) on boards the floor's raise left short, combo_storm-3 with no garbage on it at 7644: the floor's raise was held to readiness,
and a board too short to make a break leaves none once everything lands at any row count. Now below the floor the rows the board
lives through are raised when none is ready, and the log says what the floor's raise did (`refill=`).
Measured (`6dd968cf`, run 439, big chain, finished 10:14 ET): 20 (combo_storm 5/8, factory 8/8, large_garbage 7/8). The floor's
raise was asked in 1,057 decisions and pressed in none: 915 on a board busy with a cascade, 142 where the game took no raise -- in
combo_storm the board is falling or popping nearly every time it is asked. THE FLOOR'S RAISE, TIMED: a board busy now is run on, left
alone, to the first frame the engine would act on a raise (search/ready.c raiseOpenIn, the host's own test), the raise judged on that
board and handed to the frame loop to be pressed then (front.c, raiseWait) -- a line that lives or breaks still first.
Measured (`4f53d6f0`, run 440, big chain, finished 10:34 ET): 17 (combo_storm 4/8, factory 7/8, large_garbage 6/8); the floor's
raise asked in 785 decisions, pressed once: 784 times the board left alone took no raise within 120 frames by the test as written
(the host's, and no chain running). Now the test is the host's alone, and what held the raise shut on every frame searched is logged
(`refill=.../sN`) and summed.
Measured (`b27034b8`, run 441, big chain, finished 10:49 ET): 20 (combo_storm 4/8, factory 8/8, large_garbage 8/8). The floor's
raise, timed: shut on every one of 120 frames in 814 of 816 asks -- the rise locked 414, topped once the garbage lands 275, panels
moving 252, the shake 112: in combo_storm the garbage never stops, and a board left alone takes no raise until it is topped. The losses
there were not short (23 to 51 panels at the turn). Big chain's list is 8-chains only, so under garbage a combo that breaks is outside
it, and where nothing lives the order put every line within the list -- a plain three -- before it (key 5). Now between two breaks
under garbage that both die, the list's ask does not decide: the garbage broken and the material left do.
Measured (`d8c285ae`, run 442, big chain, finished 11:02 ET): 23 (combo_storm 7/8 -- 2418 -- factory 8/8, large_garbage 8/8); 0 late
moves, 0 frames over, 0 divergences; a life kept 86%; aggression 19.8; own chain cut while a living line kept it: 0; aim met 1%.
Big chain is at 22: pressure next.
PRESSURE, the first run (`b4344884`, run 443, finished 11:23 ET): 17 (combo_storm 3/8 -- 4578, 7673, 10008, 19832, 20525 -- factory
7/8, large_garbage 7/8); 1 late move, 0 divergences; own chain cut while a living line kept it: 0; aim met 12%, the list 12%, threes
that break 39%, last resorts 50%; aggression 18.6. Of two lines that die, a break came first while it left a break's time, however much
later the other was lost (combo_storm-5, 7359: a break lost at 193 over a line lost at 335). Now a break comes first only where the
other is lost less than a break's time later.
Measured (`d7e22a03`, run 444, pressure, finished 11:36 ET): 14 (combo_storm 3/8, factory 8/8, large_garbage 3/8 from 7/8). With
the break held to the later loss everywhere, large_garbage -- short boards, 23 panels -- lost the panels its breaks convert. Now the
break comes first as before on a board below the floor, and is held to the later loss only where the board has panels to spare.
Measured (`ecb6b40d`, run 445, pressure, finished 11:49 ET): 21 (combo_storm 5/8 -- 2019, 11957, 20808 -- factory 8/8,
large_garbage 8/8); 1 late move, 0 divergences; own chain cut while a living line kept it: 0; aim met 12%; aggression 18.1. One short
of 22, with no fault found in its losses the order is not built to make (combo_storm-6 at 7 panels after a break of 36 cells; -5 the
material key choosing the break that keeps the next one's panels; -4 a short board's break 91 frames sooner): pressure is left at 21,
to be won with every mode run together. Build next -- its first run.
BUILD, the first run (`3cd40adf`, run 446, finished 12:04 ET): 19 (combo_storm 6/8 -- 10501, 11135 -- factory 7/8 -- 11292 --
large_garbage 6/8 -- 7792, 17252); 1 late move, 0 divergences; own chain cut while a living line kept it: 0; aim met 7%, the list 9%,
last resorts 50%; aggression 18.9. Of two lines that die, any two lost past two breaks' time were alike (combo_storm-2, 10837: a line
lost at 266 taken over one lost at 385 that broke more). Now two survive alike when they leave the next decisions as many breaks'
time -- tries, a break's time each -- or three or more each.
Measured (`3219c4c1`, run 447, build, finished 12:18 ET): 20 (combo_storm 6/8 -- 13050, 17166 -- factory 8/8, large_garbage 6/8 --
16664, 21467); 0 late moves, 1 frame over, 0 divergences; own chain cut while a living line kept it: 0; aim met 5%; aggression 18.5.
combo_storm-2 was lost with a one-swap break there (the reach report's first search, 3 ms) that was never searched for: the question
was due sooner than the searches' share leaves the break search. Now short of that share it takes the judging's quarter, BREAK_MIN_MS.
Measured (`d0a4b449`, run 448, build, finished 12:31 ET): 17 (combo_storm 4/8, factory 8/8, large_garbage 5/8); 0 late moves, 0
divergences. Its 5 missed breaks searched again in the live search's own time (the reach report, written again by `21f64613`): 1
found, 4 not -- the live search had 3 to 27 ms, the breaks took 5 to 186. Near the end the frame loop asked a few frames ahead, as
recent answers had taken, and the answer had ms. Now after a hold on a board that dies with no break found, the question is asked a
reaction ahead at least (front.c), the board lost sooner asked for its last frame alive as before.
Measured (`a196edac`, run 450, build, finished 12:48 ET): 17 (combo_storm 6/8, factory 6/8, large_garbage 5/8); 1 late move, 0
divergences; missed breaks 1 of 78 boards searched again (run 448: 5), found in its own 237 ms -- the time was won; 77 had none to find.
At the turn of most losses the order took a line lost at 304 or 317 over one lost at 368 or 377 that broke as much: three tries or more
counted alike. Now two lines that die survive alike only when they leave as many tries.
Measured (`3844777e`, run 451, build, finished 13:02 ET): 15 (combo_storm 3/8, factory 8/8, large_garbage 4/8); material under
garbage down (large_garbage 19 from 23, combo_storm 25 from 26): the later loss taken past three tries spent the panels the material
key keeps. Three tries or more alike again; the turn of run 450's losses is still open -- to be won by the material, not the later loss.
THE NEXT BREAKS' PANELS, ONCE EVERYTHING LANDS: of two breaks on a short or topped board under garbage, the one that leaves more
panels under the lowest garbage on the board the readiness lands -- everything shown landed, settled (judge.c readyMat) -- comes first
(rank.c 7a); the line's own end board where the landing was not asked. Measured on the two patterns that lose (combo_storm,
large_garbage), twice -- the patterns input -- as much as one run of 24 costs.
Measured (`a22dd377`, runs 452 and 453, build, combo_storm and large_garbage only, finished 13:3x ET): 8 and 10 of 16 -- combo_storm 3/8
and 6/8 on the same build; the five build runs before it 12, 12, 9, 11, 7 of 16 on the same two patterns (10.2). THE NOISE: the same
build swings three games of eight in one pattern, so a change worth a game or two is invisible in one run, or two -- and most of the
single-run verdicts above (a game or two either way) are inside it. Measuring a change now needs the same games played again: a run
that plays each of the 16 games more than once, or fixed seeds.
A SET-UP KNOWN TO THE NEXT DECISION: the planner's set-up was one swap -- the first toward the board it built toward -- and once pressed
nothing kept where it was going, so the next decision might build something else and the set-up go unused. Now the set-up is offered
as its whole way there too (search/plan.c setupLine): its first swap played, the rest carried on as the line in progress, judged again
each decision (decide.c carryOf).
Seeded (`616dc8af`, runs 454 and 455, build, combo_storm and large_garbage, seed 1): 9 and 10 of 16. The seed holds -- combo_storm-2's
board at its first search (frame 364) is the same in both runs -- and the games part there, on the first answer the clock bounds: the
same panels, the bot's own timing the noise. The seed takes the panels out of it, not the timing.
A LINE WHOSE BREAK IS MADE IS PLAYED ON: large_garbage-7 (run 455) at 3932 carried a line that lived, its swap pressed then the break
(the board searched again: [2,2], one swap); at 3946 the rest of it was asked to break again, did not -- the slab was popping already --
and the line that lived was dropped for one that died (lost at 4092). Now a line begun for a break is carried on when the slab is
popping on its board and was not when it was begun (decide.c carriedCand): the rest is judged for what it makes, as every line is.
GARBAGE UNFORESEEN DROPS ONLY WHAT COMES AFTER IT: combo_storm-3 (run 455) at 6942 had one swap that broke 28 cells and lived to 290,
due at once on a board that died the frame after; garbage the decision had not counted on arrived, the whole plan was dropped, and the
board died before a question could be answered. Garbage lands on the stack's top and changes nothing before it lands, so now the keys
planned before it lands are pressed as planned and only the rest is dropped and asked again (front.c dropFrom).
Measured (`b7f4f47b`, run 456, build, combo_storm and large_garbage, seed 1, finished 13:46 ET): 8 of 16 (combo_storm 4/8,
large_garbage 4/8) against 9 and 10 on `616dc8af`; 1 late move, 0 divergences. Lost: combo_storm 1, 3, 7, 8; large_garbage 1, 6, 7, 8.
large_garbage-6 lost to the carried break dropped while its slab popped again (3749 to 3763), large_garbage-7 to the one late move (3508:
a carried line that lived to 334, its answer late, nothing pressed).
A LINE JUDGED PRESSED LATER IS PRESSED THEN: a line whose first swap the judge pressed after the answer's frame (answer.c timed) is
answered as a hold with the whole line handed on, and the hold's keys ran a reaction (12 frames) -- the first swap pressed at +12 where it
was judged at +1, and the line no longer the one judged (run 456, large_garbage-7, 3508: a line that lived to 334, lost at 3533). Now
the hold lasts until the line's first swap is due (front.c take).
Measured (`0f29137a`, run 457, build, combo_storm and large_garbage, seed 1, finished 13:52 ET): 13 of 16 (combo_storm 6/8 -- 1826,
12371 -- large_garbage 7/8 -- 20265) against 8, 9 and 10 on the builds before it on the same games, and 7-12 on every build before
the seed: the best yet on the two patterns that lose. 0 late moves, 0 divergences.
Measured (`31c9518b`, run 458, build, the same games): 8 of 16 (combo_storm 5/8, large_garbage 3/8) against 13 on `0f29137a` -- and
large_garbage met no garbage unforeseen (large_garbage-2: 0), so the change never ran there: four of its games lost in 458 and survived
in 457 on the same panels and the same play. THE NOISE IS THE BOT'S OWN TIMING, and it is as wide on fixed seeds as without them (7/8
against 3/8): one run of 16 games cannot tell a build from the one before it. Now a run plays rounds (gambit-24.yml `rounds`, each round
the patterns' games again on seeds of its own) and a build is measured over 32 games or more. The drop kept from the unforeseen garbage
on also tells the frame loop of that garbage at once (front.c dropFrom), so it is not dropped again every frame till the plan ends.
Measured (`9bba87af`, run 459, build, the same games): 8 of 16 (combo_storm 2/8, large_garbage 6/8); combo_storm-4 lost at 394 to an
early raise and garbage, no line pressed later in that game -- a game 457 survived. Noise, not the change. Run 460 measures `1d16e23c`
(every change since 456) over three rounds, 48 games.
Measured (`1d16e23c`, run 460, build, combo_storm and large_garbage, three rounds, finished 14:20 ET): 31 of 48 (combo_storm 16/24,
large_garbage 15/24), 65%, against 56 of 96 (58%) over runs 454-459 -- inside the noise of 48 games, the right way. 0 divergences, 1
late move. Of 7868 lines in progress dropped, 3955 at a step no longer there, 1881 of those at the very next swap; 96% of decisions are
made with 40 actions or fewer left of the input limit (76 in 600 frames), and the busiest windows reach 70-76. Whether those 1881 are
the allowance, a swap not there, or a walk not begun within a reaction, the log now says (carryDrop=2:...c0a|n|w), and every decision
logs the allowance it was made under (allow=); the summary sums both.
Measured (`f79188c7`, run 461, build, all three patterns, two rounds, finished 14:4x ET): 30 of 48 (combo_storm 8/16, factory 12/16,
large_garbage 10/16) -- 15 a 24. Of the 1809 lines in progress cut at their next swap, 1566 for a walk not begun within a reaction, 238
with no swap there, 5 over the allowance; the allowance is 6-40 left in 96% of decisions and 0-5 in none, so the input limit is not what
cuts them. combo_storm-7 (seed 1) lost at 837 in 459 and 461 and lasted to 6964+ otherwise: its first decision, on the same board, raised
in those two (the opening raise fires when the stack can raise on the frame asked) and cleared in the others -- the timing again, not a
change; over 96 games the opening raise is no worse (combo_storm 14/18 raised early, 10/22 not).
A SETTLED LINE IN PROGRESS WAITS FOR THE BOARD: a settled line's next step was judged again on a board still moving from the step before
and cut when its walk could not begin within a reaction -- where it was judged on that board settled. Now the line in progress is judged
on its board settled (decide.c carriedCand, waitTo), offered as the carry that waits, and judged so by the order (rank.c judgeCand).
Measured (`a2dcd5cf`, run 462, build, all three patterns, two rounds): 31 of 48 (combo_storm 12/16, factory 10/16, large_garbage 9/16)
against 30 on `f79188c7`; lines in progress cut at their next swap 234 against 1809 (68 for a walk not begun within a reaction, against
1566). FACTORY: 22 of 32 over 461 and 462, against 37 of 40 over runs 446-451 (random panels then): a regression since `3844777e`, or the
seeded games harder -- run 463 plays the Gambit of `3844777e` on the same factory games (gambit-24.yml `gambit_from`) to say which.
Measured (run 464, factory only, two rounds, the Gambit of `3844777e` on today's harness and seeds): 13 of 16, against 22 of 32 for the
builds since on the same games -- two games of sixteen apart, inside the noise: no regression; the seeded factory games are harder than
the random ones 446-451 played. Build stands at about 65% on all three patterns, 15-16 a 24.
THE BREAK SOONER (rank.c 7c): a break put off decision after decision -- each new line breaking as much a few frames later and lived a
few frames longer, alike by the tries -- till the board has no time to make it (run 457, combo_storm-6, 1585 to 1816). Now of two breaks
under garbage that neither lives and every key before leaves equal, the one whose last swap is pressed sooner comes first.
Measured (`c0e01ab1`, run 465, build, all three patterns, two rounds, finished 15:4x ET): 39 of 48 (combo_storm 12/16, factory 15/16,
large_garbage 12/16), 81%, against 30 and 31 of 48 on the two builds before it on the same games -- eight games of 48, two standard
errors: the break sooner holds. About 19.5 a 24. 0 late moves, 0 divergences. Finish next on the same commit, for what 7c does there.
Measured (`e038118b`, run 466, finish them, all three patterns, two rounds): 36 of 48 (combo_storm 9/16, factory 14/16, large_garbage
13/16), 18 a 24; aim met 63%.
A SWAP PLAYED FOR THE BREAK IT LEAVES IN REACH carries that break: a one-swap line played because a break is in reach once everything
lands (its readiness) now hands that break to the next decision as the line in progress, as a hold waiting for one does (decide.c
carryReady) -- run 465, large_garbage-6 round 2, 3543: a ready swap that lived by it, then a decision whose search was cut and found none.
Measured (`3a24e52a`, run 467, build, two rounds): 34 of 48 (combo_storm 13/16, factory 16/16, large_garbage 5/16) -- large_garbage
lost seven games to it. The line in progress is put first of its tier, and a break found on the board once everything lands is a break
on a board the stack is not yet: put first, it took the place of lines the order ranks above it. Now the break a ready swap leaves is
carried and offered, judged as every line is, and not put first (decide.c carriedFromReady).
Measured (`f4f9921a`, run 468, build, two rounds): 35 of 48 (combo_storm 10/16, factory 13/16, large_garbage 12/16): the ready break
offered, not first, is about even. THE BREAK SOONER BEFORE THE MATERIAL (rank.c 5a, where 7c was): the key that took run 465 to 39 of
48, asked before the material keys.
Measured (`4b9afcea`, run 469, build, two rounds): 35 of 48 (large_garbage 9/16, its material under garbage 21.8): the break sooner put
before the material spends the panels. Back after it (7c). The 7c builds over 192 games: 39, 34, 35, 35 of 48 -- 74%, about 18 a 24.
Measured (`4ad1c1ff`, run 470, build, two rounds, four workers -- the break search's wider beam on a thread of its own): 33 of 48
(combo_storm 6/16, factory 16/16, large_garbage 11/16): no better than three; the runner's four CPUs are shared with the client and its
renderer. Three stay.
Measured (`3a82fdae`, run 471, build, two rounds on seeds 3 and 4): 38 of 48 (combo_storm 10/16, factory 16/16, large_garbage 12/16).
The judge cut 49299 lines for a walk not begun within a reaction -- 13218 of them the break search's -- and 31365 for no swap there.
A SWAP THAT WAITS IS PRESSED WHEN ITS WALK BEGINS: a line whose swap could not be walked to within a reaction was cut, though the frame
loop presses every swap of a line from the frame its walk was judged to begin (the hand's frames, and a first swap's timed hold, which
ends when it is due). The cut is gone (judge.c); a swap is waited for as long as the press waits (core/nodes.h PRESS_WAIT).
Measured (`85ce8628`, run 472, build, four rounds on seeds 1-4, 96 games): 75 of 96 (combo_storm 25/32, factory 27/32, large_garbage
23/32), 78% -- the swap that waits pressed when its walk begins is even with the cut (36 of 48 on seeds 1-2, 38 on 3-4). The cut counts
then counted the walking order's trial judgings too; they are kept out now, as the drops are (rank.c judgeWalked).
Measured on `9d927c18`, two rounds each: pressure 35 of 48 (combo_storm 10/16, factory 15/16, large_garbage 10/16; aim met 8%), big
chain 33 of 48 (9/16, 14/16, 10/16; aim 1%). Every mode stands at 16.5-19 a 24. From here a run is one 24 (the owner's).
THE PLANNER'S BREAK, AS THE JUDGE COUNTS IT: in 2088 decisions of run 469's large_garbage the planner's entry said it broke 6 and the
judge 0 -- the planner counted what a step's settle converted, the board's own popping slab or cascade with it, where the judge and the
break search count what the line has broken beyond the board left alone. The planner now counts a step's break that way (search/plan.c
BROKE_OF, stillAt), so its beam is built on breaks the line makes.
Measured (`c9c12992`, run 475, build, one 24): 18 (combo_storm 4/8, factory 6/8, large_garbage 8/8 -- its first 8 on these games); the
planner's entry claiming a break the judge does not see went from 16% of large_garbage's decisions to 3%.
UNDER GARBAGE THE NEARER BREAK BEFORE THE PANELS KEPT: combo_storm-3 (run 475, 12294): a break made, 294 frames of stop, no break in
reach -- the hold kept, as the line whose panels give the board the most life, over lines that brought the next break nearer, and the
stop ran out on a board eight slabs deep. Now under garbage, within a tier, the line nearer its next break comes before the life its
panels leave (rank.c, nearAfter before lifeLeft).
Measured (`ca81b2c2`, run 476, build, one 24, finished 18:5x ET): 20 (combo_storm 6/8 -- 11509, 20060 -- factory 8/8, large_garbage 6/8
-- 3785, 9978); 0 divergences.
A LINE'S FIRST SWAP STILL WALKED WITHIN A REACTION: with the cut gone, the frame loop refused 204 answers in run 476 (144 in 475, none
before) -- a first swap whose walk could not begin within a reaction, on a line with no frames to hand on (a level line, a slab
popping): nothing pressed, asked again. The cut is back for a line's first swap; its later swaps are pressed from the frame their walk
begins. The summary's budgets now count the answers refused so (gambit_summary.js).
Measured (`8bdf75af`, run 477, build, one 24): 17 (combo_storm 4/8, factory 8/8, large_garbage 5/8); 0 answers refused (204 in 476).
A LINE THAT BREAKS IS CARRIED WHATEVER ITS TIER: three of run 477's four combo_storm losses were a line chosen for a break of 24-36
cells, its first swap pressed, and at its second swap's frame no line that lived -- the line forgotten: under garbage while the break
waits, a breaking line ranks in the last tier (facts.c tierOf, 6), and only lines of tier 4 or better were carried (decide.c carryOf).
Now a line that breaks is carried whatever its tier.
Measured (`f5b63ce4`, run 478, build, one 24): 17 (combo_storm 6/8, factory 5/8, large_garbage 6/8); none of its losses the line
forgotten after its first swap -- each a board with no break in reach for 200-300 frames before it died.
Every mode on `a83c820f`, one 24 each (runs 479-481): finish 17 (6, 7, 4; aim 64%), pressure 20 (8, 5, 7; aim 9%), big chain 18 (7, 7,
4; aim 0%); build 17-20 (476-478). large_garbage the weakest pattern in three modes of four.
THE BREAK A LINE LIVES BY IS CARRIED NEXT: one line in five judged to live had none that lived at the next decision (the summary's "a
life kept", 79-80%). Big chain's large_garbage (run 481, 11360): the line in progress lived by a break in reach once everything lands;
its swaps pressed, the next decision's break search did not find that break, and nothing lived. Now a line played that lives by its
readiness carries that break as well, made the line in progress once its own swaps are pressed (decide.c theCarryNext), offered and
judged as every line is.
Measured (`78ce3ee1`, run 482, build, one 24, finished 21:1x ET): 21 (combo_storm 7/8 -- 8902 -- factory 8/8, large_garbage 6/8 --
9682, 10660); a life kept 84% (79-80% before); 0 divergences.
Measured (`53fe0953`, run 483, build, one 24 on seed 3): 15 (combo_storm 5/8, factory 6/8, large_garbage 4/8). The breaks the live
search missed and found again in its own time (3418, 4762, 6217) ran on a worker given a second (brAt=1/1088) and ended in 1-3 ms with
none: on a board 0-28 frames from death, with the allowance tight, the search walks the cursor held from two cells, as the frame loop
then would -- later than the taps the search again took -- and the break is too late. 96% of decisions were tight at 40 actions left,
and the busiest 10 s used 53 of 76. THE ALLOWANCE TIGHT AT 20 LEFT, not 40 (core/nodes.h, survivor_keys.js HOLDTIGHT): a walk is tapped,
on time, till the input limit is near.
Measured (`96701edf`, run 484, build, one 24): 17 (combo_storm 5/8 -- 835 -- factory 6/8 -- 836 -- large_garbage 6/8): tight at 20
spent the allowance -- 53% of decisions made with 6-20 actions left where 19% had been -- and at 777-829 and 786-812 every line was
cut for a walk over it, the hold the only line left. Back to 40.
TAPPED NEAR THE END: a board topped with its stop and shake about to run out (45 frames) walks tapped while the allowance keeps 12 actions
to spare (core/nodes.h tightAt, pressTap) -- the decision says so and hands it on with the line it plays, and the frame loop presses
that line so (front.c lineTap); only where the host's frame loop reads it (the native one: native.c gn_setup).
Measured (`8d6adfc1`, run 485, build, one 24, finished 23:0x ET): 21 (combo_storm 5/8 -- 3759, 6080, 7023 -- factory 8/8,
large_garbage 8/8); 1 break missed (5 in 483), 0 divergences.
The same build on more games (runs 486, 487): seed 2 21 (combo_storm 6/8, factory 8/8, large_garbage 7/8), seed 3 19 (6/8, 6/8, 7/8)
against 15 there on `53fe0953` -- build 21, 21, 19 over three sets of games, 20.3.
UNDER A POP, THE TOUCH BEAM FIRST: with a slab popping the break search tried the popping slab's line-ups first and the touch beam on
the garbage elsewhere with what was left -- factory-1 (run 487, 6992-7019) missed breaks of 7 and 8 swaps searched again in 95-106 ms of
the 210-257 it had, each decision cut. Now under a pop the touch beam has the first half of what is left, the line-ups and the touch beam
after them the rest (search/break.c).
Measured (`d5e0df46`, run 488, build, seed 3): 18 (combo_storm 4/8, factory 7/8, large_garbage 7/8) against 19 on the same games.
TAPPED WHEN THE BOARD DIES SOON, NOT ONLY TOPPED: combo_storm-3 and -4 (run 488) lost one-swap breaks at 11525 and 12841 (found again in
0-1 ms), the boards 10-12 frames from their stop's end and not yet topped, or with 12 actions left -- no tap. Now a board lost within 60
frames left alone (its stop, or its rise to the top, and its health: facts.c framesToTop) taps while 8 actions are left to spare.
Measured (`008850af`, run 489, build, seed 3): 20 (combo_storm 7/8, factory 8/8, large_garbage 5/8) against 18 and 19 on the same games.
Measured (`73d8d6c6`, run 490, build, seed 1): 18 (combo_storm 5/8, factory 7/8, large_garbage 6/8), against 21 on 485's build. Build
over runs 482-490: 21, 15, 17, 21, 21, 19, 18, 20, 18 -- one 24 swings three games either way.
THE TAP KEEPS 16: factory-4 (run 490, 13331-13357) died with no actions left (allow=0), every line cut for a walk over the allowance --
the taps had spent down to the reserve of 8 and past it on the walks they made. The reserve is 16 (core/nodes.h TAP_RESERVE).
Measured (`0ef152bb`, run 491, build, seed 1): 19 (combo_storm 7/8, factory 8/8, large_garbage 4/8).
DYING UNDER GARBAGE, THE LIST DOES NOT ORDER, AND A BREAK BEATS THE HOLD IT OUTLASTS: run 491's large_garbage-6 (13932) played a hold lost
at 194 over a line toward a break lost at 212 -- the line outside the list, put after the hold by key 5 -- and large_garbage-4 (7531) a
hold lost at 44 over two breaks lost at 44, the breaks taken for lines no better than holding. Now under garbage, between two that both
die, the list orders only a line that spends panels below the floor (rank.c 5, J->spends); and a break lost no sooner than the hold beats
it (rank.c beatsHold).
Measured (`d8a50696`, run 492, build, seed 1): 18 (combo_storm 3/8, factory 8/8, large_garbage 7/8).
Measured (`b18d0d90`, run 493, build, seed 2): 20 (combo_storm 6/8, factory 7/8, large_garbage 7/8). Build stands at 19-20 a 24.
MORE BROKEN BEFORE THE PANELS KEPT (the owner: a board running out of panels is a board not breaking): of two breaks under garbage that
neither lives, the one that breaks more now comes before the material keys (rank.c 7b before 6 and 7a) -- the garbage a break gets off is
the board's next panels.
UNDER GARBAGE A BREAK FIRST, ALWAYS (the owner: breaking is how the board gets more blocks): of two lines that neither lives under
garbage, the one that breaks comes first whatever their losses (rank.c 2) -- before, a break gave way to a line lost a break's time
later on a board with panels to spare, and to any line when the break itself was lost within a break's time.
Measured (`687b06a7`, runs 494 and 495, build, seeds 1 and 2): 16 and 18 (34 against 38 on the same games before) -- and the share of
swaps that broke garbage the same, 31-32%: ranking breaks higher makes no more of them, the board has to have one in reach. Both order
changes taken back (rank.c as at `ba4c312f`).
BUILD THE NEXT BREAK RATHER THAN HOLD: under garbage a break was in reach in 50-66% of decisions (run 495), and in large_garbage 47% of
them had none in reach with more than 60 frames of stop -- and held in most (1028). Two dying lines alike by the tries were ordered by
the later loss before anything else (rank.c 9), which the hold nearly always is. Now, under garbage, of two alike the one nearer its next
break comes first.
Measured (`8e26111d`, run 496, build, seed 1, finished 01:4x ET): 22 (combo_storm 7/8 -- 10973 -- factory 8/8, large_garbage 7/8 --
7767): build's first 22.
Measured (`8e26111d`, run 497, build, seed 2): 23 (combo_storm 8/8, factory 8/8, large_garbage 7/8 -- 18471). BUILD AT 22: 22 and 23 on
two sets of games. Left at 22 for the next mode (the owner's order); every mode measured next on this build.
Every mode on `db5af9c7`, seed 1 (runs 498-500): finish 19 (7, 7, 5; aim 62%), pressure 20 (7, 7, 6; aim 8%), big chain 15 (5, 7, 3;
aim 1%); build 22 and 23. Big chain next.
Measured (run 501, big chain, seed 2): 17 (combo_storm 3/8, factory 7/8, large_garbage 7/8) -- with seed 1's 15, big chain stands well
below build (22, 23) on the same engine; the two differ only in the list. UNDER GARBAGE A LIST OF LONG CHAINS TAKES THE CHAINS THAT BREAK:
a list asking a chain over five (big chain's 8) led the searches toward nothing a buried board can make -- a chain of 2-7 that breaks met
no entry and was near none, where build's 5 made 2-4 near. Now such a list, under garbage, takes every chain of two or more that breaks,
after its own entries and before the three that breaks (rules.c withChains; decide.c read).
Measured (`89af27c3`, runs 502 and 503, big chain, seeds 1 and 2): 18 and 17 (15 and 17 before) -- combo_storm 3/8 on seed 2 again,
where build is 8/8; the panels on the board the same in both modes, off garbage (41) and under it (27). UNDER GARBAGE A LONG CHAIN IS
LED AS A CHAIN OF FIVE: the searches and the order under garbage take a list's chain over five as a chain of five or more, breaking --
the lead build plays under garbage by; the list itself, what fits and what meets, stays the mode's (rules.c guideShort, in place of
withChains).
Measured (`9814de13`, run 504, big chain, seed 2): 18 (combo_storm 7/8 -- 3/8 before -- factory 6/8, large_garbage 5/8).
THE OPENING RAISE LEAVES ROOM FOR THE GARBAGE ON ITS WAY: large_garbage-3 on seed 2 died at 421 in runs 495 and 504 -- the opening raise
took the stack to 42 panels under a slab 105 frames off. The rows raised to now lose the rows on their way (a slab its height, narrower
pieces their cells a row's worth at a time; decide.c read).
Measured (`dc1b4337`, run 505, big chain, seed 2): 21 (combo_storm 6/8, factory 8/8, large_garbage 7/8) against 17 and 18 there.
The opening raise taken back to as it was (the owner: raising at the start is important -- if anything it should raise more; the bot is
to be aggressive). Measured with it: big chain 21 on seed 2 against 17 and 18. decide.c as at `9814de13`.
THE OPENING RAISE TO 11 ROWS (the owner: if anything it should raise more): measured on big chain's seed 2, 18 at 10 rows.
Measured (`5f4e7ece`, run 507, big chain, seed 2, raised to 11 rows): 22 (combo_storm 7/8, factory 8/8, large_garbage 7/8) against 18
at 10 rows.
Measured (run 508, big chain, seed 1, 11 rows): 19 (combo_storm 7/8, factory 8/8, large_garbage 4/8) against 18 at 10. Big chain 22, 19.
Measured (run 509, build, seed 1, 11 rows): 20 (combo_storm 5/8, factory 8/8, large_garbage 7/8) against 22 at 10 -- inside a run's
three games. 11 rows stay (the owner's).
NEARER WHEN NONE IS NEAR: past breakNear's reach (no three lined up by walking panels along their rows, NEAR_MISS) every board was as
far as every other -- the break search's beam and the order's nearAfter had nothing to go by, and large_garbage played 200-400 frames
toward no break. Now there the makings of one count: of the panels touching garbage, the most of its colour in its row and the two
under it, and how many touch (search/break.c touchPotential) -- the beam's score and nearAfter both.
Measured (`daab542f`, run 510, big chain, seed 1): 12 (combo_storm 3/8, factory 5/8, large_garbage 4/8) against 19 -- the makings of a
break as nearness took the order's nearAfter (the tier, the alike rule, beating the hold) over by small differences, and the panels
went. Taken back (search/break.c as at `5f4e7ece`).
THE MAKINGS OF A BREAK, THE BEAM'S ONLY: the same measure as the break search's beam score past breakNear's reach, and nowhere else
(search/break.c nearScore); the order's nearness stays breakNear's.
Measured (`91dbdcf4`, run 511, big chain, seed 1): 23 (combo_storm 7/8, factory 8/8, large_garbage 8/8) against 19 on the same games.
Measured (`91dbdcf4`, run 512, big chain, seed 2): 15 (combo_storm 3/8, factory 6/8, large_garbage 6/8) against 22 -- 38 over both
seeds against 41. Past breakNear's reach the makings counted 100 a unit, up to 2,400, where the unevenness it is set against runs to
about a hundred: the beam no longer kept the stack level there at all.
THE MAKINGS WEIGH AS THE UNEVENNESS DOES: 25 a unit (up to 600), so a level stack still counts where no break is near.
Measured (`a10b61bb`, runs 513 and 514, big chain, seeds 1 and 2): 19 and 18 -- 37 over both seeds, against 38 at 100 a unit and 41
without the makings. Taken back (search/break.c as at `5f4e7ece`).
Big chain reached 22 at `5f4e7ece` (run 507); on to pressure and finish, measured on this build (`5f4e7ece`'s Gambit).
Measured (`92d19244`, runs 515 and 516, seed 1): pressure 18 (combo_storm 4/8, factory 8/8, large_garbage 6/8), finish 18
(combo_storm 5/8, factory 7/8, large_garbage 6/8). Every mode's combo_storm is its weakest pattern; two of its losses come before
frame 1600.
BOUGHT WITH THE PANELS: pressure's combo_storm-6 (run 515) spent 39 panels to 18 before garbage ever reached the board -- every
decision a clear lost later than the hold, each clear's stop holding the stack from rising, its chains keeping the rise locked (the
floor's raise asked and never open). Now the later loss a line that spends panels below the floor buys is no reason to pass over one
that spends none and leaves the next decision a try: the two survive alike, and the list puts the one that keeps its panels first
(rank.c key 3).
Measured (`9fb7b62c`, runs 517 and 518, seed 1): pressure 21 (combo_storm 6/8, factory 7/8, large_garbage 8/8) against 18, finish
19 (combo_storm 6/8, factory 7/8, large_garbage 6/8) against 18.
Measured (`5e78e866`, runs 519 and 520, seed 2): pressure 22 (combo_storm 6/8, factory 8/8, large_garbage 8/8) -- pressure at 22 --
and big chain 16 (combo_storm 3/8, factory 7/8, large_garbage 6/8) against 22 on `5f4e7ece` (seed 2's big chain has run 15 to 22:
504 18, 505 21, 507 22, 512 15, 514 18); its combo_storm-3 lost at 1016, under garbage from 516 at 26 panels.
Measured (`5e78e866`, run 521, finish, seed 2): 21 (combo_storm 7/8, factory 8/8, large_garbage 6/8). Finish 19 and 21.
Measured (`5e78e866`, run 522, big chain, seed 1): 21 (combo_storm 7/8, factory 8/8, large_garbage 6/8) against 19 and 19 there.
Measured (`5e78e866`, run 523, build, seed 1): 16 (combo_storm 4/8, factory 8/8, large_garbage 4/8) against 20 at `5f4e7ece` (run
509). Over the seeds measured on both builds the rule's runs are +3, +1, +2, -6, -4: inside a run's noise either way; it stays.
FOUR WORKERS: the runners' four CPUs sit 63% idle with three; a fourth gives the break search its wider beam (workers input).
Measured (`5e78e866`, four workers, runs 524 and 525, seed 1): build 17 against 16 with three, finish 21 against 19. Four is the
workflow's default.
Measured (`29e5ec1c`, run 526, build, seed 2): 16 (combo_storm 5/8, factory 7/8, large_garbage 4/8). Build 17 and 16 on this build;
the same games played with `92d19244`'s Gambit next (before the panels rule), to see whether the rule is what build lost.
Measured (run 527, build, seed 1, `92d19244`'s Gambit, four workers): 21 (combo_storm 7/8, factory 6/8, large_garbage 8/8) against 17
with the panels rule -- the rule costs build. Now it holds only with no garbage on the board, the case it was made for (pressure's
combo_storm-6 spent its panels before garbage reached it).
Measured (`073c8349`, runs 528 and 529, seed 1): build 22 (combo_storm 7/8, factory 8/8, large_garbage 7/8) -- build at 22 -- against
17 with the rule everywhere and 21 without it; pressure 19 (combo_storm 5/8, factory 8/8, large_garbage 6/8) against 21 and 18.
Measured (`7dc3b42c`, runs 530 and 531, seed 2): build 21 (combo_storm 8/8, factory 8/8, large_garbage 5/8) against 16, pressure 18
(combo_storm 8/8, factory 7/8, large_garbage 3/8) against 22. Build and pressure over both seeds: 80 with the rule off garbage, 76
with it everywhere -- it stays off garbage.
NEARER, IF THE ALLOWANCE AFFORDS IT: run 530's large_garbage-2 walked eight-swap lines toward a break through a slab's 170-frame pop,
chosen by the nearer-next-break key, and had 9 actions of the allowance left when the pop ended -- no break's walk. That key now
takes a nearer line only when its walk leaves a break's (BREAK_WALK 20 actions) in the allowance (rank.c).
Measured (`77b3b8b3`, runs 532 and 533, seed 2): pressure 21 against 18, build 17 against 21 -- 38 against 39. Seed 1 next.
Measured (`6a5231a3`, runs 534 and 535, seed 1): pressure 23 (combo_storm 7/8, factory 8/8, large_garbage 8/8) against 19, build 20
(combo_storm 6/8, factory 8/8, large_garbage 6/8) against 22. The allowance rule over both seeds: 81 against 80; it stays. Pressure
23 and 21; build 20 and 17.
THE ALLOWANCE'S RESERVE: run 533's factory-8 had 7 to 14 actions of the input allowance through its last 400 frames -- lines toward a
break and set-ups had walked it down -- and the break it found (18 cells) was carried 100 frames, pressed later at every decision,
and never made. Now of two lines lost alike, one that breaks nothing and walks the allowance below a break's walk ranks after one
that keeps it (rank.c, after key 3).
Measured (`8adc9abc`, runs 536 and 537, build): seed 2 17 against 17, seed 1 22 (combo_storm 6/8, factory 8/8, large_garbage 8/8)
against 20. It stays. Two of the losses are at 394 and 421, the first garbage on the opening raise.
Measured (`8adc9abc`+, runs 538 and 539, finish): seed 1 23 (combo_storm 8/8, factory 8/8, large_garbage 7/8) -- finish at 22 -- and
seed 2 21 (combo_storm 8/8, factory 8/8, large_garbage 5/8). Big chain on this build next.
Measured (`8adc9abc`+, runs 540 and 541, big chain): seed 1 22 (combo_storm 7/8, factory 8/8, large_garbage 7/8), seed 2 20. EVERY
MODE HAS REACHED 22 on this build's seeds: big chain 22, build 22 (537), finish 23 (538); pressure 23 on `6a5231a3` (534), measured on
this build next. Then every mode on one build, every change checked against all four.
Measured (`8adc9abc`+, runs 542 and 543, pressure): 22 and 22. EVERY MODE ON ONE BUILD (seed 1 / seed 2): big chain 22/20, build
22/17, finish 23/21, pressure 22/22 -- 169 of 192. The 23 losses: large_garbage 11, combo_storm 10, factory 2.
UNDER GARBAGE, THE PANELS KEPT: run 538's large_garbage-1 played clears through a slab's pops that bought 6 frames over the hold (236
against 230, 175 against 169) and took its panels from 19 to 7 -- the hold and the clear both outside the list, key 5 had nothing
to decide, and the nearer-next-break key took the clear. Now under garbage, of two lost alike, the one that spends no panels below the
floor comes first (rank.c, before the nearer-break key).
Measured (`0a952dc6`, runs 544-547, seed 1): big chain 23, build 20, finish 21, pressure 17 -- 81 against 89. Taken back (rank.c as at
`8adc9abc`). Pressure's combo_storm lost 4 of 8, three of them after frame 17900.
THE HORIZON 300: a line lives when its board is alive 240 frames on -- four seconds at level 11, where a line alive to 250 and one
alive to 600 are both "lives" and the list's keys, not survival, order them. Now 300 (outcome.c HORIZON).
Measured (`a5241725`, runs 548-551, seed 1, HORIZON 300): big chain 20, build 14, finish 19, pressure 20 -- 73 against 89. The
horizon decides a great deal; the other way next: HORIZON 200.
RANDOM SEEDS (the owner): every run plays new games -- the seed input's default is empty. The fixed-seed runs above measured the
same 24 games each time.
TWICE AS AGGRESSIVE (the owner, watching the fight: "still going for threes, which are worthless -- twice as aggressive"): every
mode's list now ends with every attack it can throw -- a chain of 2 or more, a combo of 4 or more (finish them: its own combos and
2-chain, then any combo of 4 or more and chain of 3 or more, before its three) -- so a line that throws ranks within the list, after
the mode's own aim and before the three that breaks (gambit-rules.json). Measured by the summary's blocks thrown a minute.
HORIZON 240 again, its runs cancelled: the aggression is measured alone.
Measured (`f80146c3`, runs 560-562, random seeds): big chain 20, build 17, finish 20; blocks thrown a minute 18.9, 19.4, 17.8 -- as
before (17-19). Under garbage -- 99% of training's decisions -- every entry asks a break, so an attack that leaves the garbage meets
none and ranks with the hold. THE ATTACKS UNDER GARBAGE: after the three that breaks, the mode's own entries again with no break
asked (rules.c withAttacks), so a board that lives throws rather than holds; breaks still first.
Measured (`7080a5de`, runs 564-567, random seeds): big chain 22, build 21, finish 20, pressure 20 -- survival held -- and 18.9, 19.0,
17.5, 19.4 blocks a minute: still as before. Between two breaks the material keys (6-7c) come before the list, and a three spends
fewer panels than a combo or a chain, so the three is played even where both lines live. TWO THAT LIVE: the list before the material
(rank.c 5a).
EVERY MOVE ON THE WAY, PRESSED THROUGH (the owner, watching the fight: big moves corner to corner, nothing done on the way): the fight
offered 2658 lines with a swap on the way and played 69 -- each pressed its way swap and then waited for the board to settle, so a
clear on the way put the line it led to off by that clear's time. Now each is offered pressed straight through too (propose.c
wayLines). NO WASTED THREE (the owner: "still wasting 3s for no reason"): of two lines that live, one whose clears break nothing and
throw nothing ranks after one that does not (rank.c 2a) -- 80 such decisions in the fight's 4781.
THE LINE THAT THROWS (the owner: "still randomly breaking 3s"): under garbage the three that breaks came before an attack that leaves
the garbage. Now of two lines that live, one that throws comes before one that throws nothing -- the three that breaks, a set-up, the
hold (rank.c 2b).
A LOW STACK RAISES (the owner: below six rows, raise high, if not topped; the break is held ready and made after it raises): the
floor's raise now asks for a stack under LOW_ROWS (6) rows of panels as well as below the material floor, not topped, raising toward
`raise.to` (11) -- and gives way to nothing (it gave way to any line that lived or broke, so in a fight it never raised). Its rows are
the ones that leave a break once everything lands (decide.c read, answer.c).
NO WASTED THREE, DYING TOO (the owner: "wasted 3s are the worst thing you can do"): where nothing lives, a three that breaks nothing
and throws nothing ranks after a line that wastes none, unless that line is lost within a break's time (rank.c 2a, neither lives).
NO WASTED THREE, EVER (the owner: "you shouldn't have to count the wasted, you just shouldn't allow"): a line whose clears break
nothing and throw nothing is dropped before it is ranked (rank.c, DROP_WASTE -- 'w' in the log's dropped counts); the rank keys that
ordered such lines last are gone.
A WASTED THREE ONLY TO STAY ALIVE (the owner: it should not die rather than take one -- it took them when it would not have died):
not dropped; it comes after every line that wastes none -- before the lives key -- unless that line is lost within a break's time
(rankSave): the horizon calling the hold lost 200 frames on is no reason to spend three panels (rank.c key 0).
NO WASTED THREE, NOT AN OPTION (the owner): a line whose clears break nothing and throw nothing is taken out of the order -- unless every
other line is lost before the next decision could make a break, when the three that saves the board is no waste (decide.c ranked,
'w' in the log's dropped counts). The rank key for it is gone.
Only topped out (the owner: "not allowed if not topped out, that's not a save"): the wasted three is let back only when the board is
topped and nothing else keeps it.
Measured (`d514b767`, runs 592-595, random seeds): big chain 19, build 20, finish 22, pressure 21 -- 82; 17.9-19.3 blocks a minute.
WASTED THREES COUNTED ON THE GAME, NOT THE PLAN: the frame loop counts every clear of three that broke no garbage and was no link of a
chain (front.c countAttacks, the match's moves.wasted; gambit_summary.js `wasted threes`) -- the number the owner wants at 0.
Measured (`079e0b86`, runs 596 and 597): finish 20, pressure 18; 9.2 and 10.0 wasted threes a minute on the game -- where 2 of a game's
984 decisions played a line the judge saw as one. The count now splits a swap's three (a panel a followed swap moved is in it) from
the stack's own (front.c, `wasted` and `wastedAlone`).
THE LOW RAISE INTO GARBAGE: the fight on `079e0b86` lost 26 of 26 in 22 minutes -- the low stack's raise, giving way to nothing, raised
rows the board lived through none of with garbage on its way, and the board topped out with 26-49 panels. With garbage on its way the
floor's raise now takes no more rows than the board lives through once it lands (decide.c read).
Topped, or about to be: 132 of that fight's decisions dropped a wasted three with nothing else living and the board not yet topped.
At one health a board that tops out is lost, so the three is let back when the hold is lost within a break's time too.
EVERY THREE IN THE LINE (the owner: fix the three problem): the judge took a line by its biggest clear, so a stray three beside a combo
passed. Now it counts each clear of three that breaks nothing and begins no chain, step by step, beyond the board left alone's
(judge.c threes), and a line with any is a wasted three (rank.c wastesThree) -- out of the order unless it is the save.
The fight on `ba9b51db`: 1 of 13, raising 4 rows with garbage ON the board (none on its way, so the cap did not hold). The floor's raise
now never takes the stack's top, garbage counted, up to the top row (decide.c read). Its wasted threes there: 15 a game, every one a
swap's (wastedAlone 0).
Measured (fight on `7fbcbd79`, 20 minutes, Gambit against the default on the fork's server at level 10): 2 won, 5 lost (1-12 and 0-26
before the raise was capped). 13 wasted threes over the run, every one a save -- nothing lived and the hold was lost within a break's
time; 1875 decisions dropped a wasted three.
Measured (`7fbcbd79`, runs 602-605, random seeds): big chain 24 (the first 24), build 20, finish 22, pressure 22 -- 88 of 96; 19.5-20.3
blocks a minute; 5.8-6.0 wasted threes a minute, every one a swap's -- where the decisions played 2 lines a game the judge saw as one.
THE FIRST SWAP'S THREE: run 606's wasted threes (GAMBITW) were each made 6 frames after the first swap of a line the judge took as an
attack -- a three now, a 2-chain 280 frames on: pressed straight through, the three falls in a step its later chain is counted in. Now
the first swap is settled alone too, and a three it makes for nothing makes the line a wasted three (judge.c).
Measured (`95df54f2`, run 607, factory, 8 games): 8/8, 21.9 blocks a minute, 6.5 wasted threes a minute -- the first-swap check missed:
under garbage the first swap's settle breaks the garbage already popping and runs the chain already falling, so a three of its own read
as part of them. Now the swap's threes are counted beyond the board left alone's, a break or a chain only when it is more than the
board's own (judge.c threesBeyond).
The game's wasted threes are real (run 609: 66 of 67 touched no garbage). The first swap's own clear is now read off the board, as the
frame loop counts it: the swap run 12 frames beside the board left alone, the panels it matched that the board did not -- three, none
beside garbage, its settle no longer a chain than the board's -- and that line is a wasted three (judge.c firstThree).
THE COUNT WAS WRONG: the frame loop booked a three as wasted the frame the chain counter read 0 -- before the panels it let fall made
their link (run 612, frame 1133: a three of 4s in column 1, its fall a three of 1s, the 2-chain the judge saw). A three is now counted,
and logged, once its clear and every panel falling from it have settled with no chain (front.c countAttacks). The 6 a minute were mostly
chains' first links.
Measured (`339bb3d9`, runs 613-616, random seeds, the count corrected): big chain 22, build 20, finish 23, pressure 22 -- 87 of 96; 20
blocks a minute; 0.77-1.00 wasted threes a minute (6 a minute was the miscount). Of 14 in three games: 4 from lines the judge saw as
lost (their threes were not read: now they are, rank.c wastesThree), 2 the save, 8 lines the judge saw none in.
Measured (fight on `339bb3d9`): 5 won, 6 lost against the default (6-6 before this round's raise and three changes; 0-26 and 1-12 while
the raise was uncapped).
THE PRESS GUARD (the owner: "why are threes still wasted"): the judge's word is a prediction, and where it is wrong a three gets through.
Now every swap about to be pressed is played first on a copy of the board as it is; one that makes a clear of three beside no garbage
whose fall makes no chain is not pressed -- the plan dropped, the next decision asked -- unless the board is topped out (front.c
wastedSwap; the summary's `swaps refused at the press`).
THE JUDGE READS CLEARS AS THE GAME COUNTS THEM (the owner: "fix the infra"): the engine now records, for each clear a step makes, whether
it is a chain's link (its panels fell from one) and whether garbage is joined to it (pa.c checkMatches, sLink and sTouch -- after the
board's bytes, no board changed). The judge's wasted three is the frame loop's own test a clear at a time: a three, no link, no garbage,
no link after it in the step -- where it read the step's chain counter, which a three made while the board's own chain falls shares.
Measured (`9ac440f5`, runs 625-627): big chain 21, build 23, finish 21; 0.58-0.75 wasted threes a minute, 6-11 swaps refused at the press.
Under garbage the board is topped with hundreds of frames of stop left, and "topped" let every three through. Now the save is only a
board lost within a break's time: the press guard lets a three through only topped with GUARD_SAVE (90) stop frames or fewer left, the
order only where the hold is lost within rankSave.
Measured (`9ac440f5`, run 628, pressure): 24 of 24 -- pressure's first 24 -- 0.55 wasted threes a minute. The fight there: 2 won, 5 lost.
A THREE ONLY WHERE NOT PLAYING IT LOSES THE BOARD (the owner). `12b4b919` let one through wherever the board left alone was lost
within 120 frames. Measured (runs 633-635): big chain 23, build 24, finish 19; 19.7 blocks a minute; but 1.4-2.2 wasted threes a
minute -- under garbage 99% of the time, the board left alone is nearly always lost. The fight there: 6 won, 4 lost against the
default, each side's log agreeing on every result.
Now (`05543891`) the press guard plays the board on both ways and lets a three through only when the board is lost without the swap
and alive with it (front.c savedByThree); the order keeps a three only when it lives and nothing else does, or all is lost and it is
lost a break's time (rankSave) later.
ON THE WAY (the owner: "going really far for moves"): 18 of 702 decisions in a fight played a line with work on its way. Now
(`fe49d86c`) wayLines also offers two useful swaps the cursor passes in turn, searches the way from three actions out, and no longer
counts a three for nothing as work; of two lines that live and both attack, one walking more than WALK_EARN (6) actions further loses.
Measured (`05543891`, runs 641-644): 0, 1, 2 and 0 of 24, 0.3-0.6 wasted threes a minute; the fight 2 won, 17 lost. Under garbage no
line is predicted to live, and a three that buys less than a break's time was dropped: reverted (`e5492043`). In a 12b4b919 game every
wasted three was the order's (w3 on the decision played), none the press guard's: lines that break garbage and make a three as well.
Measured (`fe49d86c`, runs 645-648, the walk alone): big chain 19, build 20, finish 22, pressure 22; 1.4-2.4 wasted threes a minute.
THE THREE TAKEN OUT (`e5c1638b`): the three best lines that waste a three are judged again with one swap left out at a time, so the
order has the same line without the three to keep in its place.
SELF-PLAY: each side calls a match from its own board -- lost when its own death comes before the other's -- so both sides can count a
loss when both boards die within the network's delay (13 of 38 on 05543891). Against another bot the logs agree on every result.
Measured (`e5c1638b`, runs 649-651): big chain 19, build 20, finish 21; 1.3-2.2 wasted threes a minute -- the three taken out changed
nothing. Of 47 wasted threes traced in six games, 37 were the order's own, played with every line predicted lost (32 within rankSave);
10 the judge did not see, let through by the press guard as the board left alone was lost. The fight there: 10 won, 6 lost.
`900b2b8a`: a three the plan did not see is pressed only when the board is lost without it and alive with it (the answer's `wastes`).
THE WALK WHEN NOTHING LIVES (the owner: "moving all over the board"): 94% of decisions have no line predicted to live, so the walk rule
for two that live seldom applied (15% of moves walked 6 cells or more). `d35d39cd`: two lost alike, both breaking or neither, are
ranked by the walk too (WALK_EARN). Runs on d35d39cd were dispatched, not yet read.
`d9245160`: GambitNative.lua's VIEW_FRESH is defined again (8e328efb dropped it; the live client on panelattack.com errored at its first
match).
Measured (`d35d39cd`, runs 657-660 -- the strict press guard of 900b2b8a and the walk for lines lost alike): 8, 7, 6 and 9 of 24;
75-116 swaps refused at the press a run. (`0cf136d2`, runs 661-662, on it): 16 and 12; 0.4-0.5 wasted threes a minute, 23-24 refused --
the order taking a three only where every other line is lost within rankSave. The walk rule reverted (`d69255a4`); `70ea377e` puts the
press guard back to the board lost without the swap. Both dispatched on all four modes (A: d69255a4, B: 70ea377e).
Measured (runs 665-672, each mode both ways): B `70ea377e` (the press guard lets a three through whenever the board is lost without it)
-- big chain 22, build 20, finish 19, pressure 21; 0.5-0.8 wasted threes a minute; 0-1 swaps refused a run. A `d69255a4` (a three the
plan did not see must also leave the board alive) -- 10, 14, 14, 11 of 23; 18-29 refused. A refused swap drops the plan, and dropped
plans under garbage are deaths: B stays. Against 12b4b919 the wasted threes fell from 1.4-2.2 a minute; what is left is the order's
save, every other line lost within rankSave.
Measured (`59ae4b9b`, runs 673-676: a three that buys a break's time kept however far off the loss): big chain 23, build 22, finish 20,
pressure 20 -- 85 of 96 to B's 82, within the noise -- with 0.9-1.2 wasted threes a minute to B's 0.5-0.8. Reverted to 0cf136d2's rule.
THE OPENING RAISE (run 676, combo_storm-3, lost at 376): raised to 48 panels as a slab landed, over lines lost 300 frames later. It now
has the floor raise's caps, and where nothing lives gives way to a line lost a break's time later than the hold (`1a67e26d`).
Measured (`1a67e26d`, runs 677-680): big chain 23, build 22, finish 17, pressure 21 (83 of 96); 0.50-0.58 wasted threes a minute.
THE INPUT RESERVE (run 680, factory-2, lost at 812): the game allows 76 actions in any 600 frames. Breaks and carries of 3-8 swaps took
the allowance from 33 to 1 in 250 frames; then 27 lines were cut for their walk and the board was lost. Now, where nothing lives, a line
that walks the allowance below BREAK_WALK loses to one that keeps it unless it is lost a break's time later (`a98fcad9`).
Measured (`a98fcad9`, runs 681-684): big chain 21, build 20, finish 19, pressure 19 (79 of 96); 0.54-0.60 wasted threes a minute.
No gain over 1a67e26d's 83: reverted (`7ba8a71b`).
THE MACHINE: in runs 677-684, most breaks the live search missed were found again in its own time (r678: 12 of 14) -- the runner's
four cores shared by four workers, the client and its software renderer. Measured with three workers (`9dccf512`, runs 685-688):
big chain 18, build 20, finish 23, pressure 22 (83 of 96, as with four); missed breaks 3 in 171 boards searched again, against 25.
Fewer misses, no more survival: the losses are elsewhere. Of ten traced on 1a67e26d, two spent the input allowance; the rest were
boards short of panels under garbage (large_garbage-8: 17 panels, no break, topped and so no raise) and lines cut for a swap not there.
Measured (`9b674af6`, runs 689-692: a three a save when every other line is lost within two breaks' time): big chain 21, build 23,
finish 17, pressure 21 (82 of 96); 0.7-0.9 wasted threes a minute. Reverted.
THE TURN, the last decision a break was there, in the losses of runs 677-688: mostly a break played, then none to make -- the board
spent of material under garbage, each line lost sooner than the last (combo_storm-5: 281, 237, 220 ... 59, 45 frames). Rule changes to
the order have stopped moving the total (79-85 of 96 since 12b4b919); what is left is the defence itself.
Measured (`6e09e4bf`, runs 693-696: of two lines lost within half a break's time, a row more material first): big chain 22, build
21, finish 19, pressure 19 (81 of 96); 0.51-0.58 wasted threes a minute. Reverted.
Measured (`c97fbb3c`, runs 697-700: the touch beam ten swaps deep, from eight): big chain 21, build 22, finish 21, pressure 21 (85 of
96, every mode 21 or more); 0.44-0.74 wasted threes a minute. Kept; twelve next.
Measured (`258dad7b`, runs 701-704: twelve deep): big chain 21, build 20, finish 23, pressure 22 (86 of 96); 0.46-0.65 wasted threes
a minute. Kept; the beam wider (TOUCH_BEAM 45) next.
Measured (`7339b7ad`, runs 705-708: the touch beam 45 wide, from 30): big chain 24, build 23, finish 21, pressure 22 (90 of 96 -- the
most yet); 0.59-0.65 wasted threes a minute. Kept; 60 wide next.
Measured (`eb5d0a9b`, runs 709-712: 60 wide): big chain 22, build 24, finish 21, pressure 21 (88 of 96); 0.53-0.64 wasted threes a
minute. Level with 45; kept. The wider beam (TOUCH_WIDE 150, from 100) next.
Measured (`aaee65b0`, runs 713-716: the wider pass 150, from 100): big chain 21, build 20, finish 21, pressure 22 (84 of 96); 0.62-0.74
wasted threes a minute. Reverted: the touch beam stands at 12 deep, 60 wide, its wider pass 100.
Measured (`04a8e7bd`, runs 717-720: the aimed line-up 12 wide, from 8): big chain 23, build 21, finish 24, pressure 23 (91 of 96 --
the most yet, finish's first 24); 0.44-0.64 wasted threes a minute. Kept; the line-up 10 deep next.
Measured (`7baf778b`, runs 721-724: the line-up 10 deep): big chain 24, build 17, finish 22, pressure 22 (85 of 96). Reverted; the
line-up 16 wide next.
Measured (`4df2894f`, runs 725-728: the line-up 16 wide): big chain 24, build 21, finish 22, pressure 21 (88 of 96). Reverted to 12
(`04a8e7bd`'s 91). The search now stands: touch beam 12 deep, 60 wide, wider pass 100; line-up 8 deep, 12 wide.
Measured (`e23514b2`, runs 729-732: the survival search 45 wide): big chain 22, build 23, finish 19, pressure 23 (87 of 96). Reverted.
Measured (`fd575ba0`, runs 733-736: the planner 60 wide): big chain 23, build 21, finish 21, pressure 21 (86 of 96). Reverted.
Of the search's widths and depths, two moved the total: the touch beam (8 to 12 deep, 30 to 45-60 wide: 83 to 88-90) and the line-up
(8 to 12 wide: 91). Wider still, deeper still, the survival search and the planner wider: 84-88, no better.
Measured (`a3a56192`, runs 737-740: touch beam 45 beside the line-up 12): big chain 22, build 22, finish 16, pressure 23 (83 of 96).
Reverted. Finish went 24 to 16 between two builds a beam width apart: one run of a mode on random seeds swings by up to eight games,
so the totals of runs 697-740 (83-91) do not tell the settings apart. Every mode at 24, twice, asks for a board that survives about 199
games in 200; the builds here survive about 9 in 10.
TWO AHEAD (`fda7e868`, runs 741-744): where nothing lives, each of the three best lines played to its end and the survival search
asked of the board it leaves; the line whose continuation is lost a break's time later first. Asked in 943 of 950 decisions of a
game. Big chain 24, build 21, finish 22, pressure 21 (88 of 96); 0.57-0.66 wasted threes a minute. No gain: reverted.
THE THREES LEFT (`04a8e7bd`, twelve games of runs 717-720): 36 wasted threes. 22 the order's own, every one with the board lost within
rankSave (the save the rule allows); 14 the judge did not see. Of those, one traced (factory-3, 15883): a 2-chain planned through a
slab popping (pop=232), its first link the three -- the colours the slab turned into were not the ones the judge played it with, the
chain did not follow, and the three stood alone. The colours a slab converts to are not shown until it pops: a line that needs them is
a guess, and the judge does not say so.
Measured (`f74f5421`, runs 745-748: a three starting a chain counted wasted while a colour is not shown): big chain 19 of 22, build 20,
finish 22, pressure 22; 0.47-0.62 wasted threes a minute -- no fewer. Reverted.
REAL GAMES (panel-game run 39702680320, Ranmaru_CPU live on panelattack.com, 3 hours): 31 matches, 17 won, 13 lost, 2 aborted
(desynced, clocks 1681 against 1435). The frame loop's board diverged from the game 482 times -- in training, never: 396 an incoming
piece the game had and the prediction had not yet received, 86 garbageCreatedCount a piece ahead. Each divergence drops the plan.
Measured against the decision before each: the game received the piece 6-8 frames before the prediction did (154 at 8, 57 at 6,
44 at 7). The cause: an opponent played here from its relayed keys runs behind this stack, and its transits are read against its own
stopWatch (front.c arrivalsOf: offset = mine - its), so every piece was predicted the frames it is behind too late. GambitNative.lua
now gives its stopWatch caught up (the frames behind added) -- nothing changes where the source keeps up (training, local play).
REAL GAMES, the rest: the two aborted matches are desyncs (this stack's clock 1681 against the opponent copy's 1435 -- the copy
246 frames behind); the other (match 23, 155 s) logged no desync, its board alive (stop 97) and its pace 0.37 frames off schedule
against 0.13 in the rest. Every one of the 13 losses ends on a board the frame loop has dead (stop 0, lost); every win with stop left.
THE DEATHS (351 losses of runs 657-748, the reports' last decisions): 176 broke garbage to the end and were lost anyway; 123 were short
of panels (24 or fewer) under garbage; 29 in the opening (before frame 1500); 23 found no break at all. Of the 2483 decisions made 30
or more frames before a loss, 993 played a line predicted to outlive the board by a break's time or more, or to live -- carries 283 of
464, breaks 227 of 330, entries 124 of 162 -- while holds and lines toward a break were predicted right (389 of 411, 302 of 321). The
lines that do something are the ones the prediction overrates; the frame loop never diverged in those games, so it is the judge's
horizon, not the board.
LINES PUT DOWN HALFWAY (runs 749-752, `3a0d69c8`, the log's seq=): of 5470 decisions that followed one playing a line of three or
more swaps, 59% carried it on (allowing a row's rise and a swap's timing), 39% switched to another line -- entry to entry 445, break
line to break line 270, break line to entry 182 -- and 3% held or raised. Each line was chosen on its forecast played whole; two in
five were put down at the next decision for a near-equal one. Now (1a, rank.c) the line in progress, judged again on the board as it
is, ranks before another of the same life unless the other is lost a break's time later or meets an earlier entry.
Measured (`3a0d69c8`, runs 749-752): big chain 22, build 21 of 23, finish 24, pressure 20.
Measured (`014e6f74`, runs 753-756, the line in progress kept): switches 39% to 27%; big chain 22, build 23, finish 22 of 23, pressure
20 (87 of 95); 0.65-0.83 wasted threes a minute. Of the switches left, 78% had no line in progress among the options at all -- the
carry turned it down (decide.c carriedCand): 48% dead once judged again (new garbage; a fair switch), 39% because the rest no longer
met the entry the line was begun for (the swaps pressed so far made part of it), 3% a break it no longer made. The last is now carried
on for no entry (carryDrop=5 in the log) and ranked as the line in progress.
Measured (`19ae0cec`, runs 757-760): switches 27% to 19%; big chain 23, build 21, finish 21, pressure 19 (84 of 96); 0.54-0.66 wasted
threes a minute. And the prediction: in the losses, lines played 30 or more frames out that outlived the board by a break's time or
more fell from 40% (runs 657-748) to 13%. The lines are played as judged now, and the board is lost where the judge said it would be:
what is left is a board with no line that lives -- the defence, not the infra.
THE POINT OF NO RETURN (the 12 losses of runs 757-760): at the last decision with a line that lives, every one played it (v=lives);
at the next, 15-40 frames on, none lived -- the garbage shown next (often landing 290-400 frames out) is what no line survives. "Lives"
is against the garbage shown; the board had no margin for the next. In large_garbage the board sits with 12-30 panels under the slabs
for thousands of frames, each break converting one row (broke=6) while the slabs come several rows tall: the breaks are a row at a
time and the garbage is not.
STOP TIME SPENT WAITING (the 12 losses' games, decisions under garbage with nothing that lives): with 60 or more frames of stop, 40%
were carry_wait -- the line in progress waiting for the board to settle before its next swap, mostly a slab converting -- and 24%
holds. Now, the board moving, the line in progress is offered pressed straight through as well, each swap as soon as the board lets
it, and the judge says which lives longer.
THE SURVIVAL BACKUP WAS NOT THERE (games of runs 753-760): of 19601 decisions with no line that lives, 92% had no survival line at all.
Two faults. The rank took the survival worker's line only while leftMs() > 0 -- the searches' time, always spent by the rank -- so a
line the worker had found was thrown away. And the survival job was the last of up to five handed to four threads, and a job no thread
has begun when the searches end is not begun at all (jobsDone). Now the worker's line is taken whenever it has finished, and the
survival job is handed out second, after the break search; the log's sv=1 when it finished, /asked when the rank asked it.
Measured (`3dcf4bfb`, runs 777-780, a three kept only when it lives and nothing else does): 2, 1, 3 and 6 of 24; 0.22-0.32 wasted
threes a minute, 0-10 played as saves. "Lives" is against the garbage shown, and nothing lives in 94% of the decisions of games the
board survives: the judge's verdict cannot say which three the board needs not to die, and a three that only buys time is what keeps
it alive until the next break. Reverted, with no-three-chosen (`3dcd7382`) and the rank's own time (`3d71201b`, runs 769-772: big
chain 21, build 17, finish 20, pressure 20 -- 78 of 96 to 84-87, 0.59-0.72 wasted threes a minute): main is c616fec3's Gambit.
THE SAVE ASKED (the owner: either it needs it not to die, or it is wasted): where the rule lets a three through -- every other line
lost within rankSave -- the best line that wastes one and the best that does not (the hold among them) are each played to the end and
the survival search asked of the board each leaves, garbage still on its way landing as it would. A three whose board, with the best
line on, outlasts the other's by less than half a break's time was not needed: it is dropped. In the decision's own time, SAVE_MS
(10) each at most, SAVE_KEEP_MS (4) kept; the log's saveAsk=not needed/asked.
Measured (`38da0132`, runs 781-784, the save asked): big chain 24, build 21, finish 22, pressure 20 (87 of 96); 0.44-0.64 wasted
threes a minute; of 42 saves asked in four games, none found not needed. The threes left are saves by the owner's rule, and the count
called them wasted. Now a three of a line the survival search found the board needed (saveOk) is counted saved, apart; the rest are
the wasted -- and the log gives both boards' loss (saveAsk=not/asked:with/without).
Measured (`453a3bc3`, runs 785-788): big chain 23, build 22, finish 20, pressure 18 (83 of 96); 0.45-0.57 wasted threes a minute, 0-6
saves confirmed a run. Of 42 saves asked, 34 could not finish the side without a three (no time left). Of 37 wasted threes in twelve
games, 26 the order's (carries 12, breaks 8, the survival line 5), 11 the judge did not see. The side without a three is now the
survival search's own line from now when it wastes none -- searched on its worker already -- and the decision's time goes to the
three's side.
THE THREES THE JUDGE DID NOT SEE (35 in the games of runs 717-788): 18 on a still board, the swap pressed within 30 frames of its
decision -- not a guess. Traced (785, factory-3, 13524): a three planned as a 2-chain's first link (chain=2); at the next decision,
the chain falling (casc=1), a break line lost at 353 was played through its column, the chain was cut, and the three stood alone.
Where nothing lives the board's own chain was kept only between lines lost alike. Now (1b) a line that cuts it ranks after one that
keeps it, unless keeping it loses the board within rankSave.
Measured (`e1987b02`, runs 789-792): big chain 21, build 21, finish 21, pressure 20 (83 of 96); 0.36-0.60 wasted threes a minute.
(`32bc7f2f`, runs 793-796, the board's own chain kept): 22, 17, 21, 23 (83 of 96); 0.47-0.64. Of 34 wasted threes in twelve of its
games 27 were the order's saves and 7 the judge's misses (35 of 35 sampled before were misses, 17 a chain cut by a later swap) -- the
misses are mostly gone; the saves are left. Of 142 saves asked, 51 confirmed needed, 6 found not needed, 85 without an answer: the
three's side not searched in 34, the other in 51. Now the three's side is searched first with the time, the other bounded below by
what is known (the best line's own loss, the survival line's) and searched only when the bound does not settle it.
Measured (`12e8207c`, runs 797-800): big chain 24, build 20, finish 22, pressure 16 (82 of 96); 0.53-0.67. Of 67 saves asked in six
games, 45 still without an answer -- and replayed (the games' own boards, test/main.c's replay), not for time: the line with the three
was lost before its end (the judge's `dead`), which the save asked counted as no answer, or the survival search found no line on its
end board. Now a line lost before its end is lost where the judge saw it, and a board with no line found is lost where it is lost left
alone; replayed, every save asked has an answer (8 not needed, 8 needed of 16).
THE DEATHS OF 798-800 (14): 12 short of material -- 8 to 20 panels, no break in reach, the clears each three panels fewer (factory-8,
800: 27 panels to 9 over 600 frames, every decision a clear for stop time, none touching the slab). Under garbage the board is topped
out: of 1,046 boards of four 800 games replayed, 1,017 topped, 2 taking a raise -- a raise is no way out there (asked of the survival
search as a first step and measured on those boards; not kept). Under garbage the board lives on the stop time its clears give, and
only a clear that breaks gives back the panels it spends.
Measured (`07c5950a`, runs 801-804, every save asked answered): big chain 17, build 15, finish 22, pressure 19 (73 of 96); 0.42-0.55.
Of 69 saves asked in six games, 63 needed, 6 not -- a three outlasting the other side by under half a break's time was called not
needed. Now not needed is the owner's rule as said: the board without the three lasts as long.
Measured (`9af27bf1`, runs 805-808, not needed only where the board without the three lasts as long): big chain 18, build 21, finish
23, pressure 20 (82 of 96); 0.40-0.51, the fewest yet, and 6-14 saves a run. Of 19 wasted threes traced in six games, 13 were made by
lines the survival search had found needed: the count read the save off the line in hand when the three cleared, which a later answer
had replaced. Now each swap pressed carries whether its line was a save, and the three is counted by the swap it came of.
THE LINE IN PROGRESS DROPPED: ~2,300 a run (carryDrop=2); in six games of 805-808, about 480 of 620 because the board was lost on the
rest of the line before its end -- dropped unoffered, where every other line was lost too, often sooner. Now a line the board is lost
on is offered and ranked by its loss as every line is; only a step no longer there to press drops it.
Measured (`4fb895f7`, runs 809-812, the count only -- the play unchanged from 9af27bf1): big chain 18, build 23, finish 19, pressure
18 (78 of 96: 82 on the same play, the run-to-run spread); 0.28-0.37 wasted threes a minute, 24-29 saves a run counted apart.
Measured (`8cd4a383`, runs 813-816, the line the board is lost on offered): big chain 21, build 20, finish 20, pressure 17 (78 of 96,
as before); 0.31-0.41; lines dropped halfway ~320 a run, from ~2,300. Of 18 losses, 1 spent the input allowance (813 factory-7: 37
candidates cut for it, a break found); at the turn of 7 of 12 the line in progress was played. 816 factory-7, 13534: a line lived by
the break the readiness found once everything lands; at 13548 that break, the line in progress, was cut at its first swap -- its walk
not begun within a reaction, the board still moving (~180 a run, carryDrop=2:c0w). Now a break the readiness found waits for the
board to settle, as a settled line does.
Measured (`9c8dc4d1`, runs 817-820, the readiness's break waits for the board): big chain 20, build 16, finish 20, pressure 21 (77 of
96); 0.13-0.19 wasted threes a minute (first measured with each key carrying its save: 53-62 saves a run); first walks not begun
within a reaction 110-147 a run, from 155-191. At the turn of the losses of 813-816 the line in progress, breaking nothing, was kept
over a break lost no sooner (816 large_garbage-2, 8469: the line in progress lost at 75 breaking none, a break lost at 75 breaking 6)
-- 1a ran before 2. Now the line in progress is not kept over a break 2 would put first while it breaks nothing.
THE REAL GAMES (panel-game run 39862813512, panelattack.com, 44 won, 7 lost, 1 aborted; Gambit from GameCreator main of 10-22 22:09):
- The live workflow runs Gambit with no workers (GAMBIT workers 0) and unpinned; training runs four, pinned (training.sh). Every
  measurement here is of a bot the live one is not: no survival search beside the decision, the break search on Gambit's own thread.
- Rollbacks ~4 a match (the opponent's keys arriving late), wins and losses alike; divergences 1-9 a match, a block of garbage a few
  frames off the forecast. Two losses were a rollback: 51 (Bowser) alive at 2404 with 266 frames of stop, rolled back to 2397 with
  the opponent's attack in it and dead; 29 (Tanycanayt), 11 of 18 lines living at 767, rolled back from 781 to 768, dead at 795.
- 44 (Bowser): a line waiting for the board to settle (carry_wait) kept first six decisions running while the stop ran from 74 to 17
  -- under garbage the board did not settle, nothing of the line was pressed, and its loss came no later -- over lines lost later
  (entry lost at 352 against its 280). Now a line that has waited CARRY_WAITS (2) decisions is offered as any line, not kept first.
- 5 (HARD_CPU): under garbage, nothing living, the floor's raise held for 117 frames with no decision asked; the stack rose from 28 to
  52 panels and topped out.
- The attacks are small: of the lines played, a chain of 4 or more 3-9% in every rule; 2.4 chains of 4+ a minute against 4.2
  2-chains. "finish them" (enemy.topped: garbage above its top row) was in force for 27% of decisions, in 96% of them with the enemy
  held up by a stop -- its aims run down to a plain three.
Measured (`e2b8998a`, runs 821-824, the line in progress not kept over a break): big chain 20, build 19, finish 23, pressure 20 (82 of
96, from 77); 0.10-0.18 wasted threes a minute, 30-68 saves a run. Kept.
THE LIVE RULES (gambit-rules.json, what Ranmaru_CPU and ForPDR_CPU play): "finish them" is in force only where the enemy is topped
and its stop is 120 frames or less (an attack made now lands as it runs out -- an estimate, to be held to the live games), its plain
three gone: a three sends nothing. Before that, the enemy's height picks pressure or build. Training has no enemy, so only the live
games measure it.
Measured (`d95231f4`, runs 825-828, a wait that does not end no longer kept first): big chain 18, build 21, finish 22, pressure 16 (77
of 96, from 82 -- within the spread of one play measured twice, 78 and 82); 0.14-0.21. Kept: it is the live loss 44's fault, which
training's boards rarely make.
- 5 (HARD_CPU), traced: the floor's raise put off 116 frames (refill=1/1/0/w116), until the stack would take it -- and the frame loop
  asked nothing until the raise's keys ended, so nothing was decided for 117 frames. Now the questions go on from the frame after the
  answer; one that comes before the raise is due takes its keys' place.
Measured (`48abaacb`, runs 829-832, the questions go on while a raise waits): big chain 18, build 23, finish 19, pressure 21 (81 of
96); 0.13-0.17 wasted threes a minute, 45-53 saves a run. Kept.
At the turn of the losses of 829-832 the line in progress was kept over lines lost later breaking as much: 831 factory-1, 11602, the
line in progress lost at 114 over entries lost at 204 (6 broken each); 829 large_garbage-8, 11845, 203 over 276 -- 1a kept it unless
the other was lost a whole break's time later, where 3 counts two losses alike only when they leave as many tries. Now 1a keeps the
line in progress only over a line lost no later, or alike as 3 counts it (lostAlike).
Measured (`8efd5afc`, runs 833-836): big chain 22, build 19, finish 19, pressure 19 (79 of 96, against 81); 0.13-0.22. Within the
spread; kept for the one order's own count of alike.
836 combo_storm-4, 16290: the line in progress, lost at 310 breaking 32, was found at 16308 three rows above where it was and cut at
its first swap; lost at 16325. Its anchor was a bottom-row cell mid-swap with no panel in it -- an empty cell keeps its id and goes up
the stack as panels fall into its place (pa.c switchPanels). Now a line is anchored only to a coloured panel at rest (judge.c
anchorIdAt), the line in progress, the intentions and the readiness's break alike.
Measured (`88d13e52`, runs 837-840, anchored to a panel): big chain 22, build 22, finish 19, pressure 23 (86 of 96, from 79-82); 0.14-0.22
wasted threes a minute; lines dropped halfway 221-260 a run. Kept.
THE DEATHS OF 837-840 (10): most a break played, then nothing in reach for 200-450 frames, held to the end. 839 large_garbage-6
replayed at 200 times the work (test/main.c replay): no break on any board from 8517 on -- the search finished, 8 to 14 panels. The
game was lost before: from 7654 to 7958 five breaks of one row each (broke=6) while the slab above stayed eleven rows (7689: rows
6-16; 7958: rows 4-14) and the panels under it went from 26 to 14. One row at a time does not keep up with large_garbage; what would
is a break whose converted panels match again (a row more broken a link).
Now the touch beam takes the level a break is found on whole, and plays the line that has broken most once its board settles, where it
played the first line found to break: a break whose converted panels match again is rows more of the slab.
THE PDR GAMES (ForPDR_CPU, panel-game run 39885790622, d95231f4: 10 won, 7 lost against PDR_Lava, workers 0):
- 4 and 6: the floor's raise under garbage -- in 4 over four lines that lived and broke (1077, live=4/14), refill=1/1/0: the board
  lives through no row raised, and one was raised; put off 116 frames with nothing asked (fixed since, 48abaacb), the raise ended the
  stop (73 frames) and the board was lost at 1333. 6 the same at 3645, stop 156 to 0. The cap -- never more rows than the board lives
  through -- was asked only with garbage on its way; now with garbage on the board too.
- 9: the line in progress kept over the survival line lost later (128 against 204, 49 against 135) -- the 1a fixed since (8efd5afc).
- 11: alive at 10576 with 168 frames of stop, rolled back to 10566 with the opponent's keys in it: 6.
- 8: breaks judged lost at 435 and later, lost at 51 the decision after, a rollback at the end.
- 16: short of material (15-18 panels). 7: a tall stack early (41-44 panels) and an attack no line lived through.
Measured (`1b386c69`, runs 841-844, the break that breaks most of its level): big chain 22, build 20, finish 23, pressure 20 (85 of 96,
as 86); 0.12-0.23. Kept.
The live workflow (panel-game bramp/multi-player 329c2c4) now gives Gambit the machine training does: four workers, the client on CPU 0,
Gambit's thread on the other core.
Measured (`614c0135`, runs 845-848, the raise held to what the board lives through under garbage): big chain 21, build 22, finish 22,
pressure 21 (86 of 96); 0.10-0.22, 38-60 saves a run. Kept.
THE THREES LEFT (845-848, six games): a GAMBITW line is logged for every three a swap makes, the saves too -- it now says which
(save=1). Of 24 there, 19 were saves; the 5 wasted were all lines the judge saw no three in (w3=0) that planned more -- a 2-chain from
one swap (848 combo_storm-2, 6347), an entry for a 2-chain and a combo of 6 (847 factory-3, 6139), one for a 3-chain (847
combo_storm-2, 16849) -- and made a three alone, with no board predicted otherwise (truth 0).
848 combo_storm-2, 6347: one swap for a 2-chain breaking 28 (traced on its board, GAMBITX 6352: the three, then column 4's 5s); at 6365,
the chain falling, a break line lost at 319 swapped a link of it away over the hold lost at 321, and the three stood alone. 1b never
saw the board's own chain: the hold is judged by a settle of up to 900 frames, the board is lost in it under garbage, and a step the
board is lost in was read for nothing -- aloneChain 0 (own= on 251 of 926 decisions with a chain falling). Now a settle the board is
lost in is read to the frame before, and the hold's chain counts whether it dies or not.
Measured (`2d796c6c`, runs 849-852, the hold's chain counted though the board dies after): big chain 22, build 23, finish 20, pressure 22
(87 of 96); 0.13-0.20. The board's own chain still cut in 400-447 decisions a run where nothing lives. Kept.
851 combo_storm-4, 12691: every line lived; the line in progress, waiting, was handed on with its swap due at 12706 -- and the next
question was asked for 12721, on a board predicted without that swap (follow() plans a swap only when it is due soon). Its answer took
the line's place: the swap was never pressed (the board at 12721 the one of 12691, garbage on top), carryDrop=3, lost at 12723. Now a
question is asked no later than the frame the line in hand's next swap is due.
Measured (`fe962673`, runs 853-856, asked no later than the line in hand's next swap): big chain 21, build 18, finish 23, pressure 23 (85
of 96, against 87: the spread); 0.11-0.21. Kept.
THE THREES LEFT (855-856, six games, save=0 only): 6. Five from lines judged to make a 2-chain or more; the decision after saw the
board's own chain (own=2/2) and judged the line it played to keep it, and the three stood alone all the same -- the judge's line and
the line the frame loop pressed part somewhere the boards do not show (truth 0). 854 combo_storm-8, 6043 (a line lost at 311, the next
decision's best at 64) was a second volley of fifty, not on its way at 6043: nothing to foresee.
855 combo_storm-2, 5240: an entry, swaps at 0 and 151; its first made a plain three (5271, by=swap, no link) and the judge counted
none (w3=0): the three falls in the next swap's step, 151 frames long, and a link later in it -- the next swap's own chain -- was read
as the three's (threesOf: any link after it in the step). Now only the link right after a three makes it a chain's first; a clear
between that is no link begins a chain of its own.
Measured (`1a2fa171`, runs 857-860, a three a chain's first only by the link right after it): big chain 23, build 21, finish 24,
pressure 23 (91 of 96, the best yet with 04a8e7bd's; finish 24/24 -- once); 0.15-0.19 wasted threes a minute, 41-51 saves a run. Kept.
THE THREES LEFT (857, 860, six games): 8, all lines the judge saw no three in. Three were one swap judged to start a chain (860
factory-3 21188, 857 combo_storm-2 17597 and 4157); each time the next decision played a break line judged to keep the board's own
chain (own=3/3, 2/2) and the chain did not come. 1b's test -- the line's longest chain at least the board's (apWhole) -- passes a line
that cuts the board's chain and makes one of its own: a chain's links count from 2 whichever chain they are (pa.c chainCounter), so the
step's clears cannot tell them apart. Next: the board's chain held to the frame its last link lands as the hold makes it, and a line
keeps it only where its own clears reach that link by then.
Now built: each decision a chain falls, the board left alone is run a frame at a time to the frame its last link comes (judge.c
ownChainOf); a line not settled keeps the chain only where its own board, at that frame, has the chain counter there (keepsChain), and
1b reads that. The speed check: 254,153 frames stepped a decision in the wall clock's time, against 244,165 before.
Measured (`d9b94a42`, runs 861-864, the board's own chain held to its last link's frame): big chain 24, build 21, finish 23, pressure 22
(90 of 96; big chain 24/24 -- once, as finish in 859); 0.18-0.24 wasted threes a minute (against 0.15-0.19: within the spread, or a cost
to watch). Kept.
THE LIVE GAMES (Ranmaru_CPU, panel-game run 39884311606, workers 0, from 01:34): 25 won, 4 lost (all Tanycanayt), 1 aborted. Three of
the four a rollback with the opponent's keys in it: 3 (a break lost at 449, three frames back, dead), 29 (23 of 46 lines living, 52
frames back, dead at 1489 -- nearly a second of lag), 24 (2734 to 2733); 30 a fifteen-minute game under steady garbage.
THE THREES LEFT (861, three games, save=0): 5, every one the first swap of a line judged a chain's first (chain=2) that stood alone.
861 factory-3, 282: one swap (4,2) for a 2-chain, the three at 293; at 313 a break line judged to keep the chain (own=2/2), at 339 the
board's counter at 2 (chain=2 on a waiting line) -- and the frame loop counted the three wasted, which it does only on a settled board
with no link since. Which side is wrong wants the board of 287 (GAMBITX) run a frame at a time: a replay from the dumped bytes to a
frame-by-frame step is the tool to build.
The tool built (test/decide_check.c gb_frames, gb_frames2, gb_frames_keep, gb_frames_ask): a dumped board, a swap pressed as the judge
presses it, a second from a frame, run a frame at a time (the chain counter, the panels active), and a decision asked on the board of
any frame. 861 factory-3, 287: (4,2) left alone links at 61 frames and the chain ends at 113; (3,5) pressed from 26 to 50 cuts it, (6,5)
at 26 does not. Asked on the board of 313 (26 frames on): a settled line -- the first swap pressed at once, the settle after it --
was never asked whether it keeps the chain (keepsChain -1) and fell to apWhole. Now a settled line's first swap alone is run on to the
frame of the chain's last link; one that waits for the board first keeps it by waiting.
Measured (`9cc59cd0`, runs 865-868, a settled line asked whether it keeps the chain): big chain 18, build 22, finish 23, pressure 21
(84 of 96, against 90 -- big chain's 18 the gap, within the spread); 0.07-0.13 wasted threes a minute, the fewest yet (from 0.18-0.24).
Kept.
Measured (`9844e304`, runs 869-872, the three taken out in the decision's own time): big chain 20, build 21, finish 23, pressure 21 (85 of
96, against 84); 0.12-0.17 wasted threes a minute, against 0.07-0.13. No more survival, more waste: reverted.
THE DEATHS OF 869-872 (11): 7 large_garbage, short of panels. 869 factory-4, 5619 (asked again with gb_frames_ask): the board alone
making a 7-chain, its last link at 105 frames; a break lost at 267 (6 broken) would cut it, so 1b held (the hold lost at 233) -- and
that break was the last in reach. Keeping the board's chain is the owner's rule, and a 7-chain is an attack worth having where there is
an opponent; Training has none, so there it buys nothing. Left as the rule says, for the owner to weigh.
870 large_garbage-8, 8300-10322, the material a decision's play spent or gained by the next decision: the holds spent 25 (38 holds),
the breaking lines gained 30, the clears that broke nothing spent 12. The material is the panels under each column's first garbage
(search/bits.c bitsShape): panels left on a lower slab are not counted until it breaks -- a break of an upper slab converts its row into
panels on the one below, out of reach, and the holds are where those land. Which slab a break converts decides the material it gives.
Measured (`b77e08c4`, runs 873-876, cutsShort asked of lines lost in their run): big chain 19, build 21, finish 21 of 23 (one game's
job failed), pressure 17 (78 of 95, against 84-85); 0.06-0.12 wasted threes a minute, against 0.07-0.13. The chain held more often
under garbage costs breaks (as 869 factory-4's 7-chain): survival down, waste hardly. Reverted.
Measured (`bc1e087d`, runs 877-880, 1b of lines lost in their run, never of a break under garbage): big chain 21, build 18, finish 21,
pressure 17 (77 of 96); 0.17-0.22 wasted threes a minute. Worse on both: the breaks let through cut the chains, and asking 1b of the
lines lost in their run is what both of the last two share with the survival lost. Reverted to 9cc59cd0's order.
The rank cannot have both -- held for the chain, the breaks go; let through, the chains go -- so the search is asked for breaks that
keep it: the touch beam's level, of its breaks, takes one whose board has the chain's last link by its frame first (search/break.c
keepsOwnChain), then the most broken; with none, the most broken as before.
Measured (`f9d93197`, runs 881-884, the touch beam's break that keeps the board's chain first): big chain 21, build 22, finish 22,
pressure 23 (88 of 96, against 84); 0.11-0.19 wasted threes a minute (against 0.07-0.13: within the spread). Kept.
THE THREES LEFT (881, 883, eight games, save=0): 4. Three a one-swap chain begun, cut by the next decision's break_line -- the planner's
quick break (search/plan.c), which the touch beam's preference does not reach. Now the quick break keeps the board's chain before it
cuts it too (quickBefore: the swap alone run on to the chain's last link -- the planner's steps settle, and by then the chain is over).
Measured (`cb6cd18c`, runs 885-888, the planner's quick break keeps the chain first): big chain 20, build 22, finish 23, pressure 18 (83
of 96, against 88); 0.10-0.15 wasted threes a minute (against 0.11-0.19). Both at the spread's edge; kept for the order it keeps.
Now the touch beam's level, after the chain kept, takes the break that leaves the most material once its board settles, then the most
broken: a slab broken above another leaves its row on the lower one, out of reach (870 large_garbage-8).
Measured (`9f00aa0b`, runs 889-892, the break that leaves the most material): big chain 22, build 20, finish 21, pressure 23 (86 of 96,
against 83; large_garbage 27 of 32, material under garbage 24 as before); 0.12-0.18. Within the spread; kept.
THE DEATHS OF 889-892 (10): nine lost where the decisions before them saw it coming -- large_garbage and combo_storm short of panels.
One the judge did not: 891 factory-8, 5661, a line judged lost at 504 whose third swap was keyed from +38 where the judge pressed it
from +32; the board lost at +36. A tight walk's delay was kept by cursor and swap alone, and a press refused on one board kept 0 for the
boards after it (1402 of 25935 kept delays not the board's, 300 decisions at allowance 6): now read off the board every time. And a line
the clock stopped the judge on was ranked as a board lasting almost forever (lostAt unasked); it is dropped now, as a line the judge
could not play out is. Both held by the C checks' "the line pressed as judged" (every swap of the line handed on keyed no later than
the judge pressed it, the input budget tight) and by each game's "as judged" count, which Gambit 24 is red on.
Runs 893-896 (`d284b704`) played nothing: their C checks failed on the second of those, with workers.
Measured (`387603f4`, runs 897-900, both of those): big chain 19, build 23, finish 21, pressure 20 (83 of 96, against 86: within the
spread); 0.12-0.16 wasted threes a minute; as judged 0 in all 96 games.
THE DEATHS OF 897-900 (13): twelve seen coming, each decision before the loss already lost within its next. One not: 900 factory-8, from
8619 a board lost in 18 frames left alone, a swap at 4,2 saving it from as late as 8635 -- and the frame loop asked its board for the
last frame alive, 8636, where no swap comes down in time (the frame loop and Gambit's thread playing it offline, the engine the game,
lose it the same way every time). Now a board on its way out is asked a reaction before that frame, or as soon as an answer can be had,
never for the frame itself; offline it lives. Held by the C checks' "a board on its way out" (test/front.txt). The game itself had
answered 4,2 at 8619 and still lost it as if never pressed, with nothing dropped, refused or late on record: not found.
Measured (`9cf0d3de`, runs 901-904, the board on its way out asked in time): big chain 22, build 20, finish 20, pressure 21 (83 of 96);
0.08-0.16 wasted threes a minute; as judged 0.
Measured (`afb16a24`, runs 905-908, a held key ends at the wall -- the owner's rule for DAS): big chain 3, build 1, finish 4, pressure 1
(9 of 96). The rule taps every walk that does not end at the wall, an action a cell, and the input budget (76 actions in 600 frames)
is spent within ten seconds: 905 factory-1 lost at 628 with 75 of 76 actions used, 18 decisions at an allowance of 1. Asked of the
owner: the cap raised or dropped under the rule, a slide to the wall and taps back, or the rule reverted.
Measured (`5790db63`, runs 909-911, the wall rule with a slide to the wall and taps back where that saves actions): finish 6, big chain
4, pressure 3 (13 of 72; build still playing). Short walks are tapped either way, and the input budget still runs out. The budget is
this repo's own, not the game's: 456 actions a minute in panel-game's common/engine/computerPlayers/InputBudget.lua (upstream has no
such limit). Asked of the owner: the budget raised or dropped under the wall rule, or the rule reverted.
Measured (`1d68f34c`, runs 913-916, the wall rule with Gambit's own input budget, 900 a minute): big chain 22, build 22, finish 22,
pressure 21 (87 of 96, against 83 before the rule); 0.11-0.16 wasted threes a minute.
Measured (`c1957f0c`, runs 917-920, a raise leaves the board a REST alive once the garbage lands): big chain 23, build 22, finish 19,
pressure 19 (83 of 96, against 87: within the spread); 0.14-0.19 wasted threes a minute. Of the 13 deaths none had a raise in its last
150 frames; all under garbage, material 10-34. Two had decisions judged alive past the loss: 917 factory-7, a carried break (18 cells,
judged lost at 298) dropped 26 frames later as no longer breaking, the board then lost in 16 -- the shape of 891 factory-8. Its boards
before 3197 were gone from the log's ring of last boards (11 kept of 32): the ring is to keep them before the next trace.
Measured (`3136c13c`/`07dd7b44`, runs 921, 922, 925, 926): big chain 21, build 22, finish 21, pressure 24 -- the first 24 of 24 in a mode
(88 of 96); 0.11-0.15 wasted threes a minute. THE LINES THAT NEVER BROKE (891 factory-8, 920 combo_storm-2, 922 combo_storm-1, 926
large_garbage-6): each a break judged lost far off, its rest found "no longer breaking" a decision later, the truth held throughout. With
the ring kept and the frames traced (926), the keys were pressed as planned -- the board was not the one judged: a colour the
question's board did not show (a broken slab's) came to a clear the engine could not foresee (unseen colours match nothing), 104 of
stop at 18028 the replay of the line does not make. Now a panel unseen when the plan was made coming to a clear drops it and asks
again (`adb566a6`).
Measured (`adb566a6`, runs 927-930, a colour shown coming to a clear drops the plan): big chain 24, build 23, finish 22, pressure 24
(93 of 96: pressure 24 of 24 twice in a row); 0.09-0.18 wasted threes a minute. THE THREES LEFT (929, 25): every one a line the
judge saw no three in, made at the press on a board lost either way, the survival search never asked -- the guard at the press let
any planned three through on "lost without it". Now only a three the plan made as the board's save passes so; any other passes only
where the board with it, the plan's keys after it pressed, lives (`f895fba8`).
Measured (`41f97c69`, runs 935-937, a break by a chain before one by clears alone, the three guard strict): finish 23, big chain 21,
pressure 22 (66 of 72); 0.09-0.14 wasted threes a minute. Breaks under garbage made with a chain: combo_storm 35-40%, factory 37-39%,
large_garbage 23-26% (21% before). large_garbage 19 of 24 (30 of 32 in 927-930), all five losses with no break found at the end;
material under garbage unchanged (24.0-24.7 against 23.7-25.7), so the chain breaks did not starve it. Now the attacking break goes by
the list's order (the mode's requirements), then blocks thrown, then a chain.
Measured (`ea66c57c`..`30c3361d`, runs 938-941 and 947-950, the attacking break; the judge and the press guard on one three test):
88 and 88 of 96; 12-20 wasted threes a run. Every one traced (947) passed the test at the press: its fall made a chain, which a later
decision then spoiled -- a line put down halfway (5987: a swap that moved the chain's last panel aside, its swap back dropped by the
next decision). A swap that spoils the board's own chain now wastes the three that began it (`720f2227`).
Measured (`720f2227`, runs 951-954): wasted threes 1, 1, 2, 0; survived 20, 21, 21, 19 (81 of 96), 80-89 swaps refused at the press a
run -- the guard asked the spoil of a swap alone where the judge asks it of the whole line. Now the guard plays the plan's keys after
the swap, and a line put in the place of the line in progress cuts its chain short when it makes a shorter one (`2e45e656`). A line
the clock stopped the judge on ranks as lost where it was judged alive to (947 combo_storm-4: every candidate dropped unjudged, the
hold played, lost with 53 panels) (`b23002d5`).
Measured on the standard input budget (InputBudget.standard, 456 a minute in a 600-frame window), the walks tapped, a held key only to the
wall (`062bd73a`, runs 959-962): 21 of 96 -- 93% of decisions made with 40 actions or fewer left, 213-273 swaps refused at the press a run.
Then, one infra fix at a time: survival first in the order (`251a36dc`, 22 of 96); the judge presses a line in the frame loop's own input
window, cutting a line at any swap the window cannot pay for (`ecec7fd5`, 42 of 96); the guard only where colours were shown since its
question (`9c4d0280`, 47); no swap spoils the board's own chain, a swap at a time (`080c2c20`, 50 of 96, 0-2 wasted threes); starved
under garbage, a break or the fewest actions (`22ff6536`, 58); the break search's cheaper break (`aaace2c5`, 51); the same at any
allowance (`82376367`, runs 987-990): 57 of 96, 0 wasted threes in all 96 games. The losses left are the window spent before it is needed:
an opening that spends 44 of 76 actions before the first garbage lands has them back only a window later.
Then the searches made to pay for actions: the reserve on every board (`a235c19b`, 50 of 96); of two breaks the more garbage per action
(`7fe12036`, runs 999-1002, 59); the survival search keeps a reserve of 20 actions unless spending them buys 120 frames (`18fc2d52`,
runs 1003-1006, 61); the planner's ties to the line of fewer actions (`e43866ff`, runs 1007-1010): finish 22, big chain 15, pressure 13,
build 15 -- 65 of 96, 0-1 wasted threes a run.
The break search one swap on for a cheaper break (`c3bac893`, runs 1015-1018, 60); two lines lost under a break's time apart survive
alike (`92272757`, runs 1019-1022): 18, 19, 17, 16 -- 70 of 96, combo_storm 28 of 32, large_garbage 26, factory 16; 0-1 wasted threes.
Finish them on seeds 1-24 (a seed each game, the same games every run). The work clock (`core/clock.h`, 300 engine frames a ms, under
a runner's slowest) and the reserve on the wall-paced client (`2e96f75a`, run 1055): 3 of 22, two games crashed (combo_storm-3,
factory-4). LOCKSTEP (`32fb0ff4`, run 1056: the game waits on every answer and plays unpaced, so a seed is one game on any runner and a
run takes 5 minutes, not 25): 0 of 24, every loss with the input window run dry -- no wait after a swap spent it. A 12-frame gap
measured on the same seeds: 10. THE PACE (`41e9bc3d`, run 1058: the wait after a swap grows as the window empties): 12 (4, 3, 5), 0
wasted threes. Moves that came to nothing: 15% of swaps, 87% of them a line put down before its later swaps -- by survival (1730),
the list (637). The line in progress before the list (`9c7c8948`, 1061): 8. Asked three reactions ahead on a board on its way out
(`c63d971c`, 1063): 10. The reach report under the live search's own press and work (`231055de`, 1064, finished 15:22 ET): 12 (4, 3,
5); 47 of 275 boards searched again after a loss had a break the live search missed, and 3 of the 47 are found again with the work it
had -- the search is short of work, not spending it wrongly.
Seeds 1-24, finish them, each change one run: the break search's frontier carried on under garbage, its beam half the carried
lines' (`9e16f1c1`, `367b9140`; 1067 13, 1068 10); one line check (`lineCheck`: not dead, pressed whole, no three wasted, the list),
asked by every search and the order, on the search's own question (`fc723ddc`..`c290c6b8`; 1069 13, 1070 11, 1071 4 -- the check on the
wrong board, 1072 10); the survival search ranks its lines and checks them after (`5fd65bfd`; 1074 0 with the toward line checked
on Gambit's own thread, 1075 10 without); the order's candidates judged on every thread (`905544f3`, 1076 8); the line in progress
kept for nothing new told (`f99c8afb`, 1081 0, gone). DETERMINISM: a readiness board searched in the window of the line that lands
it and on its own budget on any thread (`a8fb900e`, `e012a494`); every run plays factory's first game twice and the report holds
the two to every decision alike (1084, finished 18:29 ET: 1111 decisions alike; 9 -- combo_storm 2, factory 3, large_garbage 4).
The board's material (1080): games lost land 126 garbage cells a minute against 107 in games survived, and break less of it.
Garbage per action before the cheaper break (1085, 4); the order's tallies kept per candidate (1086, 8, the twin not alike); every
readiness pend keyed by its press and searched to the end on its own budget (1087, 4, the twin alike in 633 decisions; 1088, 7).
A readiness board asks only that a break is there, its line checked on the readiness question (`eacd7230`, 1089, seeds 1-48, finished
19:26 ET): 21 of 48 -- combo_storm 9, factory 5, large_garbage 7 of 16; the twin alike in 835 decisions. The losses left: no break in
the last 300 frames, the window run dry, and first-wave deaths before frame 1600 (large_garbage-2 at 663: holds and toward lines with
no break found from frame 471, the board's material 29 to 22).
Seeds 1-24 again (1090, finished 19:34 ET): 14 -- combo_storm 7, factory 3, large_garbage 4; the same ten games lost as 1089's first
round, in 6 minutes. Of two lines that break nothing, the line's own swaps counted with the next break's (`fadd3de9`, 1091, 19:43 ET):
9, gone. The reach report searched every lost board with no break again under a full window: 23 of 382 had one -- the input window
is not what the losses lack; the panels are.
Readiness asks that its break be pressed whole in the window as it will be (`5836931c`, 1092, 19:55 ET): 11 -- combo_storm 3, factory
2, large_garbage 6; gone.
The order's options log the frame each is read lost at where its readiness break leads (`3ec36fda`, 1093, 20:04 ET): 14, the same
games -- and at the turn of the losses no line played was read later than its own loss: the line lost sooner was taken over a break
lost later by the material, of two breaks lost alike. Without the material there (`4bb4d1b7`, 1094): 4. The material between any two
breaks a break's time away, alike or not (`a6c5feb0`, 1095, 20:18 ET): 8. Both gone; the order is 1090's.
The break search takes two breaks as the order does, the material before the actions (`dd8f3788`, 1096, 20:27 ET): 10 -- combo_storm
2, factory 4, large_garbage 4; gone. A chain through converted garbage cannot be searched for: its colours are unseen until drawn.
The owner's reserve: the floor's material (`keep.material`, 30) at 36 (`gambit-finish-m36.json`, 1097, 20:59 ET): 11 -- combo_storm
3, factory 1, large_garbage 7; at 42 (`gambit-finish-m42.json`, 1098, 20:56 ET): 8 -- combo_storm 0, factory 4, large_garbage 4.
The floor stays at 30.
A floor of its own under heavy garbage (`746cd764`, 1099, 21:07 ET): 14, the same games -- gone. The break search's breaks grown two
swaps more while their chains run (`47d55079`, 1101, 21:27 ET): 9 -- combo_storm 4, factory 2, large_garbage 3; links made by a swap 7,
as before; gone.
On the wall clock, the game paced (bot gambit-paced, 1103, 21:37 ET): 6 -- lockstep is not what holds it back. The 12-frame wait after
a swap again (`c85a14cb`, 1104, 21:39 ET): 10 -- combo_storm 1, factory 3, large_garbage 6; gone, the pace alone again.
What fell, from the history (runs 1043-1052, seeds 1-24 on the wall clock: 15-19): the work clock at 600 a ms (`70a2e191`, 1106,
22:24 ET: decisions 195 ms against 92, 11) -- the search's time is not it; no reserve of actions, the pace keeping the window
(`f74e676e`, 1107, 22:33 ET): **16** -- combo_storm 7, factory 5, large_garbage 4; actions x7, no-break x1.
REPLAYED (gambit-replay.yml: a game of the 24 again, one decision forced): factory-6, lost at 8230, survives with frame 7810's fourth
option (a setup ready for the next block over a break lost later that leaves none) and with the second at 7000, 7200, 7600. Readiness
before the later loss in every decision (`cc040a35`, 1109, 23:07 ET): 9 -- games lost later, more of them; gone.
Replayed, seven more losses of 1107: each lost game survives with another option at its turn or a decision before it in five of seven
(large_garbage-3, -5, -7, factory-2, factory-6); factory-2's line in progress, a break of 24 judged at 14093, was judged at 14121 with
the window's pace a frame slower and put down. The pace of a swap the window's at its frame, for the judge and the frame loop alike
(`5ad14bdf`, 1110, 23:31 ET): **17** -- combo_storm 6, factory 4, large_garbage 7; the twin alike.
With nothing new told, the line in progress before one lost alike (`9dc002df`, 1112, 23:56 ET): 8; gone.
Every walk as cheaply as the walls allow, whatever the window (`bb44c817`, 1114, 00:38 ET): 16 -- combo_storm 6, factory 5,
large_garbage 5; the window run dry in 4 losses where it was 8.
A walk's cost read as the frame loop will walk it, by every reader (`3f180d63`, 1115, 00:48 ET): **18** -- combo_storm 7, factory 5,
large_garbage 6.
A line in progress judged again as the frame loop presses it -- on the rows it was judged on (`0528ba5e`, 1116: 18), from the frame
its next swap was judged pressed at (`9c7e17f4`, 1119, 01:34 ET): **19** -- combo_storm 7, factory 6, large_garbage 6; lines put down
at a step no longer there 75 where they were 242.
Replayed, 1119's five losses: large_garbage-3 survives with the line in progress or the survival line (lost at 192) where it held
(119) at 19826; large_garbage-7 with the clear (326) over the hold (260) at 9315. A line lost later than the hold beats it, its own
death or not (`475680fa`, 1120, 01:54 ET): **20** -- combo_storm 8, factory 7, large_garbage 5.
Of two lines that break nothing lost alike, the later loss before the nearer next break (`2b2d1c14`, 1121, 02:05 ET): 13; gone.
Two lines lost alike only with as many breaks' time left, or three and more (`d207ca98`, 1122, 02:16 ET): 16; gone. The order of 1120
(`475680fa`) stands, at 20.
Under garbage, a line that breaks nothing lost later than the hold before it (`fd0ca6e5`, 1123, 02:29 ET): 15; gone. Changing the
order's keys has scored below 20 three times in a row (13, 16, 15): what moved it was making two readings of one fact agree.
Under garbage a line that breaks nothing meets no entry of the list (`2ec1c235`, 1124, 02:43 ET): **20** -- combo_storm 8, factory 4,
large_garbage 8.
REPLAYED (1124's four factory losses): each survives with another option forced 100-300 frames before the loss (factory-1 10706,
factory-2 9035, factory-5 2700, factory-7 4600), each a choice between lines lost alike, the window at 7 or fewer for hundreds of frames.
Lost alike is not transitive, so the sort could put a line under one it beats head to head; survival in classes headed by the latest
loss (`dc9f8917`, 1125, 02:58 ET): 16 -- combo_storm 6, factory 6, large_garbage 4 (two lost before 1200, the window at 0).
Chained (a line lost alike with the one lost next later is of its class; `8e6d1eea`, 1126, 03:09 ET): 15 -- combo_storm 5, factory 3,
large_garbage 7; gone, the pairwise rule again. 313 of 21761 decisions played a line beaten head to head by one under it (answer.c
beaten=).
The line in progress judged from its planned frame by every reader -- the rank, its readiness, its plan (`3a1a2820`, 1127, 03:24 ET):
**19** -- combo_storm 6, factory 6, large_garbage 7; carried lines judged lost on another frame, nothing new told, 85 (from 139).
The line in progress waiting for the board pressed no sooner than its planned frame too (`75eff719`, 1128, 03:36 ET): 15 --
combo_storm 5, factory 4, large_garbage 6; judged lost on another frame 101; gone.
The order's first put first again when a line under it beats it head to head (`3cb10066`, 1129, 03:48 ET): 18 -- combo_storm 7,
factory 7, large_garbage 4; the count unchanged (938: the order's cycles have no first), gone. A LIFE NOT KEPT (1127 combo_storm-2,
7883): the line in progress waiting for the board judged to live by a readiness break never played -- a judging with a wait before
it (waitTo) was taken for the readiness break's own, which asks no promise and reads no end board.
A line judged with a wait before it judged whole (`63a94a1c`, 1130, 04:04 ET): 18 -- combo_storm 6, factory 5, large_garbage 7; a
life kept 31 of 36 (86%, from 63-73%). The five left: the line in progress judged again with its walks tapped where it was chosen held
(pressTap, read off the decision's frame), and a readiness break carried pressed once the board settles, not where its promise found it.
The line in progress judged as it was chosen -- its walks tapped or held as then, a readiness break pressed where its promise found it
(`09c2ad80`, 1131, 04:19 ET): 17 -- combo_storm 6, factory 6, large_garbage 5; a life kept 51 of 58 (88%).
Of two lines lost alike, the fewer actions before the later loss (`ce0da41d`, 1132, 04:30 ET): **21** -- combo_storm 6, factory 7,
large_garbage 8; two of the three lost in the opening (836, 961), the window at 0.
Of two lines lost alike that meet the same entry, the fewer actions before the more thrown (`0397101d`, 1133, 04:42 ET): 15 --
combo_storm 6, factory 3, large_garbage 6; five lost short of panels (none in 1132) -- the more thrown is the more converted; gone.
REPLAYED (1132's openings): combo_storm-3 survives with frame 216's second option (a level line lost at 303 for the hold lost at
218 -- lost alike by "less than a break's time apart", though it leaves two breaks' time to the hold's one), 432's and 487's;
factory-2 with 327's, 366's and 544's.
Lost alike by tries alone again (`238d8da5`, 1134, 05:03 ET): 17 -- combo_storm 6, factory 5, large_garbage 6; gone.
THE CONTINUATION: where nothing lives, the order's first four lines played on from their end by the survival search (`52dafa56`,
1135, 05:17 ET): 19 -- combo_storm 7, factory 5, large_garbage 7; two lost to hold-creep (the hold's continuation, wait and play on,
is any line's).
The continuation asked of the lines, not the hold (`4a95586a`, 1136, 05:27 ET): 10 -- every line put above holding, the window spent;
the continuation gone, the code as 1132's.
Under garbage, the blocks thrown rank only a line that breaks (`baf4bf59`, 1137, 05:39 ET): 16 -- combo_storm 5, factory 5,
large_garbage 6; the same games lost as 1133's; gone, the code as 1132's. Over 1124-1137 every one of the 24 games was lost at least
twice: no game is the hard one -- the play is about 73% a game, and each loss has several decisions a replay saves it at.
The continuation again, each line and the hold played on with what the window leaves at its end (`4d751981`, 1138, 05:52 ET): 20 --
combo_storm 5, factory 7, large_garbage 8; combo_storm-5 lost to hold-creep: the hold put over a line lost later by the fewer actions
(rule 7, from 1132), decision after decision.
The fewer actions line against line only, not the hold (`de14d13a`, 1139, 06:04 ET): 18 -- combo_storm 5, factory 5, large_garbage 8;
the hold-creep gone, the window dry again. The continuation (19, 20, 18) gone with it: the code as 1132's.
Of two lines lost alike, the line in progress first (`9fdfddfa`, 1140, 06:14 ET): 17 -- combo_storm 4, factory 6, large_garbage 7;
lines put down with nothing new told 1139 (from ~1900), swaps that came to nothing 1820 (from ~2100), the score no better; gone, the
code as 1132's.
Toward a break, three of the break search's lines offered (`ddb423b8`, 1141, 06:28 ET): 11 -- combo_storm 3, factory 2,
large_garbage 6; more ways to dig, more digging, the window spent; gone, the code as 1132's.
MEASURED ON NEW SEEDS (round 2, seeds 25-48): 1132's code (the fewer actions before the later loss) 19 -- combo_storm 5, factory 6,
large_garbage 8 (run 1142); 1131's (`09c2ad80`) 13 -- 5, 3, 5 (run 1143). Over 48 games 40 against 30: the window kept is the gain.
Lost alike at two breaks' time each (`23bd32e2`, 1144, 06:56 ET): 15 -- combo_storm 4, factory 4, large_garbage 7; gone, the code as
1132's.
A board near its end walked held, never tapped (`8818b250`, 1146, 07:18 ET): 18 -- combo_storm 6, factory 5, large_garbage 7; the
tapped walk near the end is worth its actions; gone, the code as 1132's.
THE WINDOW SPENT (1147, 1132's code with the count -- 21 again, the same three games: every run its seeds' alone): games lost 336
actions a minute -- entry 103, carry 75, survive 35, extend 24; games survived 325 -- carry 104, entry 69, break search 30. The
lost spend half again as much on attacks; two of their three are openings, attacking while the first garbage falls.
With garbage on its way, a line that breaks nothing meets no entry (`3b945d4d`, 1148, 07:44 ET): 19 -- combo_storm 6, factory 5,
large_garbage 8 (the checks' tsan timed out at 15 minutes; it passes in 7 here). The owner: attack, and be ready to break.
Attack and be ready, under garbage and with it on its way (`76bdf904`, 1149, 08:13 ET): 15 -- combo_storm 4, factory 4,
large_garbage 7; under garbage the break-only rule kept, the readiness asked only of garbage on its way.
Attack and be ready, only with garbage on its way (`0dbaade9`, 1150, 08:44 ET): 18 -- combo_storm 5, factory 5, large_garbage 8;
gone, rule 3 as 1132's. THE OPENER (the owner: openers are big chains, the pressure from the start -- an opener mode): the rules'
opener table, played from a game's start until either board tops out (the owner), whatever the mode: chain >=8, >=6, >=4, >=3,
default.
The opener until either board tops out (`f0ac2613`, 1152, 09:02 ET): 18 -- combo_storm 4, factory 7, large_garbage 7; the two
openings lost in every run since 1132 survive (combo_storm-3 to 19538, factory-2 whole), the opener over at the first top-out
(combo_storm-1: 744); six others lost.
A settled line's swap pressed once its own blocks settle, the first swap's making read settled (`21207e31`, 1155): 16 -- combo_storm
6, factory 3, large_garbage 7; breaks by a chain in combo_storm 234 (from ~400): the searches still found the lines on the board settled
whole, the judge pressed them sooner -- two readings. Now the step itself: a settle after a swap ends when the swap's own blocks rest
(eval/native/search.h ns_ctx_blocks), for every search and the judge alike.
(1156 cancelled: three readers still read a swap's settle as the whole board's -- spoilsAt, a settled line's end board, the line in
progress waiting -- each now reads the swap's blocks, the one step, and the board let rest whole only where a whole board is asked.)
A swap's settle ending when its own blocks rest, every reader (`94d34688`, 1157): 8 -- combo_storm 1, factory 2, large_garbage 5;
the truth held, breaks by a chain in combo_storm 178 of 907: the searches build chains on the whole board at rest between swaps, and
on the swap's blocks alone they find worse ones. Gone, Gambit and the engine as 24a46a0e (1153, 19).
THE LINE IN PROGRESS BEFORE ITS ANSWER IS THE FRAME LOOP'S (1153 combo_storm-6, 14936/14919): a break of 28 asked ahead, its move due
at 14936; a question for 14919 came before that answer was the frame loop's, the carry held the line without its move -- judged so it
broke nothing (carryDrop 3) and was dropped, a level line played, the break never made. The carry keeps its answer's move: a question
for a frame no later than it, the frame loop holding another line, judges the line whole.
The carry keeping its answer's move (`dc006c16`, 1158): 21 -- combo_storm 1, factory 1, large_garbage 1; actions 2, panels 1; the
truth held. Kept.
THE STATE A DECISION STARTS FROM IS THE ANSWER PLAYED'S (plans/gambit-state.md): an answer the frame loop never played (unasked, late,
refused, guarded) had already changed what the next decision built on. Every carried piece is kept per answer in one ring; a decision
resumes from the answer the frame loop last put in its plan, logs `resumed=`/`lost=`, and Gambit 24 is red on a lost one.
WHAT WAS FOUND IS KEPT: the ring held the intentions too, so an unplayed answer's ideas were rolled back with its line. Now only what was
pressed follows the answer played; the intentions are one pool every decision adds to, and the line an unplayed answer chose joins it
whole (decide.c intentOfCarry), judged again on the board as it is now.
The ring, ideas rolled back with the line (`502b3de2`, 1159): 15 -- combo_storm 3, factory 5, large_garbage 1; actions 5, no-break 3,
panels 1; the truth held. 134 decisions resumed from the answer played. Its "lost" count read the line's own `lost=` field (the
frame it is lost at): the state's is `stateLost=` now.
What was found kept as ideas (`3eea03fb`, 1160): 17 -- combo_storm 3, factory 4; actions 4, panels 2, no-break 1; the state held
(0 lost, 159 resumed, 110 lines not pressed kept as ideas), the truth held.
NO SWAP BACK INSIDE A LINE (1160 factory-4): lines toward a break of 10-12 swaps ended `1,1;1,1;1,1` -- the same two panels swapped
and swapped back, the only way the searches had to wait, two swaps' actions each -- and walked the allowance from 36 to 7 before the
break was there; then nothing was left for it. 7-9% of the lines played held such a pair. Every search that grows a line a swap at a
time (the break search's beam, its line-ups and pairs, the planner, the chain continued, the survival search) now grows no swap that
undoes the line's last -- by the panels' ids, so a panel pushed into a gap and the next one pushed after it are still two moves
(search/break.c undoesLast).
No swap back inside a line (`13514bef`, 1161): 18 -- combo_storm 3, factory 3; actions 5, panels 1; the state and the truth held.
NO PAIR PUT BACK, ANYWHERE IN A LINE (1161 factory-5): level lines of 9-12 swaps -- `11,5;9,4;10,5;9,4;...`, the levelling walk
(propose.c levelLine) walking a panel onto a column and later back -- spent the allowance from 27 to 5 under garbage, breaking nothing.
One rule (judge.c movedUndoes): a swap that puts back two panels one of the line's own swaps moved -- by their ids, wherever the stack
has risen them -- is no swap; the judge cuts a line there, whoever proposed it, and every search grows none (any of the line's last
eight pairs, not only the last). The levelling walk never walks a panel back to the column it came from.
No pair put back anywhere in a line (`b44fe169`, 1162): 16 -- combo_storm 3 (one at 604, the opening), factory 3, large_garbage 2;
actions 4, no-break 3, panels 1; the state and the truth held.
NEARER IS COUNTED IN ACTIONS (1162 large_garbage-4): toward lines of 6-10 swaps were played over a hold lost at the same frame because
they left the garbage a swap or two nearer breaking (rule 1, nearAfter), and the allowance sat at 5-17 for 800 frames -- nothing left
to walk to a break when one was there. Nearer is now one measure (rank.c nearActsOf), read by the order, by a move beating the hold
and by the tier: the line's own walk and two actions (a swap and a cell's walk) for each swap it leaves to the break.
The same build with the ring off (`c73a4b4b` on the working branch, 1163): 17 -- combo_storm 2, factory 4, large_garbage 1; actions 5,
no-break 2. Against 16 with it on: the ring is not what the runs since 1158 lost.
Nearer counted in actions (`7c4610a9`, 1164): 17 -- combo_storm 5 (502, 1920, 7224, 10656, 15343), factory 2, large_garbage 0;
actions 5, panels 1, no-break 1; the state and the truth held.
A LAST SWAP THAT ONLY LETS TIME PASS (1164): 1,1 -- the first swap a search level tries -- ended 15 of 51 lines toward a break and 12
of 30 of the planner's lowest stacks (one cell in thirty by chance): a search scores the board after its line and the time it took,
so a corner swap bought the score, at a walk across the board. Each of those lines is offered beside itself without its last swap,
both judged on the engine (propose.c ADD_SHORT); the order's fewer actions takes the shorter where they are alike.
Measured (`359a030b`, 1165): 11 -- combo_storm 5, factory 7, large_garbage 1; actions 10. Gone, as `7c4610a9`: the trailing swap
is the search's own score's, and a line offered without it walked the allowance dry -- the shorter line is not the search's line.
THE WINDOW AS A SCHEDULE (the owner: keep the pressure on and stay alive): the telegraph says when the next block lands, and the window
ages until then. A line that breaks nothing spends the reserve when its own walk leaves fewer than a break's walk (LAND_RESERVE, 20) in
the window at that landing (outcome.c leftAtLanding, spendsReserve) -- not at the line's end, as the old reserve read it. Every reader
of the reserve asks it: the order ranks such a line after one that keeps the break in hand (rule 3, under survival), the searches' line
check looks past it. Attacks and walks are free while the next break stays affordable.
The window as a schedule (`cb346b2c`, 1166): 17 -- combo_storm 3 (502, 1920, 9271), factory 3, large_garbage 1; actions 6, no-break 1.
Kept: the rule is the owner's and the score is the build's.
THE LINE THAT SAVES IS JUDGED FIRST (combo_storm-3, lost at 502 on every build since 1162, survived in 1158): at 303 the survival
search's line -- lost at 255 where the hold is lost at 85, the line 1158 played -- was offered and never judged (survive:1-j1, the
judge's clock out): it was judged after every other line had been asked its readiness. Where nothing lives it is judged now before the
readiness pass (decide.c): not dying comes first.
Measured (`41b593b8`, 1167): **20** -- combo_storm 2 (502, 9392), factory 1, large_garbage 1; actions 2, no-break 1, hold-creep 1;
the state and the truth held. combo_storm-3 at 502 still: its survival line unjudged even so.
THE SURVIVAL SEARCH'S LINE IS NEVER DROPPED FOR THE CLOCK: on every build, 45-55% of the survival lines offered were left unjudged
(survive:N-jN: 192 of 391 in 1161 factory-5, 391 of 703 in factory-6) -- the line that keeps the board alive thrown away because the
decision's clock ran out. The survival search played it on the engine to its loss: one the judge has not played a frame of is ranked
lost there, on the search's word (rank.c judgeCand, Cand xLost).
Measured (`1b17c749`, 1168): 17 -- combo_storm 4, factory 2, large_garbage 1; actions 4, panels 3 -- and the C checks red: "the answers,
2 lost a break's time sooner than one offered" (a survival line on the search's word, lost at 360, played over a hold the judge saw lost
at 412). The search's word is not the judge's: gone, Gambit as `41b593b8` (1167, 20).
THE SURVIVAL LINE IN THE JUDGING'S OWN TIME: 1167 judged it before the second readiness pass but after the first -- every line asked
whether a break is there once everything lands, in the searches' share -- so the share was spent and the line still went unjudged
(combo_storm-3 at 502). The survival search's line is now asked first of the order's own searching, right after the order is made, and
judged in the judging's quarter, not the searches' share (decide.c ranked).
Measured (`e1b8f895`, 1169): 16 -- combo_storm 2 (8012, 13527: combo_storm-3 lives now), factory 3 (one at 419), large_garbage 3;
panels 3, no-break 3, hold-creep 1, actions 1.
ONLY LINES THE ORDER KEEPS ARE OFFERED (the owner: target only what will be used; no time on what is dropped): 35% of the lines offered
were dropped after their judging (11,732 offered, 4,053 dropped in six games: 1,469 a wasted three, 1,126 cut, 913 unjudged, 368 a swap
back) -- the survival search's line dropped for a wasted three 235 times, the levelling walk cut 520 of 1,370. One check, outcome.c
linePlayable (pressed whole, in time, no three wasted, lost or not -- the judging cached, so the order's own judging of it costs
nothing): the line toward a break is the first of the break search's that passes it, the levelling walk is offered only when it
passes, and the survival search returns the best line in its pool that wastes no three, one that does only where it has no other (a
three the board needs comes from it: the save).
Measured (`76cda3f8`, 1170): 5 -- combo_storm 5, factory 8, large_garbage 6; hold-creep 6, actions 5, panels 4, no-break 4. The checks
asked before offering judged lines the decision's searches had the time for (the line toward a break tried path after path), and the
order judged fewer. Gone with 1169's survival line in the judging's time: Gambit as `41b593b8` (1167, 20).
THE SURVIVAL SEARCH'S LINE WASTES NO THREE WHERE IT HAS ONE THAT DOES NOT (1169 factory-7, lost at 419: at 294 and 308 the board lost
in 120 frames, the survival line dropped for its three -- survive:1-w1): the survival search returns the best line of its pool that
wastes no three, one that does only where its pool holds no other (the save's three still comes from it). Its own check, on the worker
it searches on: no time of the decision's.
Measured (`27463e0f`, 1171): 13 -- combo_storm 4, factory 5, large_garbage 2; actions 6, no-break 3, panels 2; the state not held (2
decisions whose played answer the ring no longer held). Gone: Gambit as `41b593b8` (1167, 20).
THE SURVIVAL LINE FIRST, IN THE SEARCHES' SHARE: as 1169 asked it -- first of the order's own searching, before the first readiness pass
-- but judged in the searches' share as before, the judging's quarter left the save's and the answer's. And the state's ring holds 64
answers, not 16 (1171 lost two).
Measured (`589bba2d`, 1172): 16 -- combo_storm 2 (502 still), factory 2, large_garbage 4; actions 4, no-break 2, panels 2. The order's
searching as 1167 had it; the ring's 64 kept (it changes nothing a ring of 16 held).
THE ORDER SEARCHED IN A SHARE ALREADY OUT (every build): the order's own searching -- the readiness asked of each line, the survival
backup, the three taken out -- began its share at the searches' end (propose.c searchesEnd), and the searches spend theirs to its end:
in 4,888 of 7,295 decisions the searches ran past 80% of the decision, the order then searched nothing (the survival line unjudged,
64% of them), and the decision ended with the judging's quarter unspent (out=0: the deadline never reached). The order's searching has
its own share now, half of what the decision has left once the order is made (propose.c orderEnd); the rest is the save's and the
answer's. Everything within the decision's budget, and the budget spent.
Measured (`6918e92a`, 1173): 17 -- combo_storm 1 (combo_storm-3 lives), factory 4, large_garbage 2; actions 7; 2 wasted threes. Gone:
Gambit as `94949a3f` (1167's, the ring at 64). Every way of giving the survival line its judging -- 1169 16, 1172 16, 1173 17 -- saves
combo_storm-3 and loses factory to a window run dry: the line that buys frames spends the actions the next break needs.
THE SURVIVAL LINE JUDGED AND KEPT WITHIN THE WINDOW: the order's own share again (as `6918e92a`), and the survival search's reserve a
break's walk (search/outlive.c OUT_RESERVE, 20 actions; it read RESERVE, 0): the line it keeps leaves 20 actions of the allowance
unless one that spends them is lost 120 frames later still.
Measured (`34603111`, 1174): 16 -- combo_storm 3, factory 3, large_garbage 2; actions 4, no-break 3, panels 1; 6 wasted threes. Kept,
and on from it (the owner: no reverts, forward).
A THREE ONLY WHERE NOT PLAYING IT KILLS (the owner): the save let a three through whenever the board without it was lost sooner, both
lost; now only where the board with it lives on and the board without it is lost (decide.c the save). And the survival search's line
wastes no three where its pool holds one that does not (`27463e0f`, back).
Measured (`ca3ab3ae`, 1175): 1 -- no-break 15: a board that lives on past the save's horizon after a three is all but never, so every
line with a three in it went, the breaks among them. On from it: the rule asks the save only where every line without a three is lost
within a break's time; the save confirms the three where the board with it lives, or outlasts the board without it by a break's time.
THE MATERIAL LEDGER (the owner: it is about breaking blocks -- low, get more blocks than you spend): the judge counts what a line
converts and what its clears take, beyond the board left alone (judge.c netPanels); under its floor (the rules' keep, the saving
band), of two lines that survive alike, the one not in debt comes first (rank.c rule 1). Low is panels alone: the keep's material test or the saving band (decide.c lowOnPanels), never the height or evenness the floor also tests.
Measured (`268fcd7a`, 1176): 12 -- combo_storm 5, factory 5, large_garbage 2; actions 8, panels 2, no-break 2; 1 wasted three. On.
SURVIVAL FIRST, THE LEDGER UNDER IT (the owner: survival matters most): "alike" also holds two lines with three breaks' time left each
however far apart they are lost; the ledger now decides only between two that live or two lost less than a break's time apart.
Measured (`039f90d0`, 1177): 14 -- actions 9, panels 1. Measured (`915f29a8`, 1178): 14 -- actions 9, panels 1; 1 wasted three.
THE SAVE ASKED WHEREVER EVERY LINE WITHOUT A THREE IS LOST (1178 factory-5, lost at 4619 every run since 1175: its survival line
dropped for its three decision after decision, the hold lost at 145, 132, 99 -- the save never asked, for every line without a three
was lost more than a break's time away): the rule asks the save wherever every line without one is lost; the save confirms the three
where it outlasts them by a break's time.
Measured (`dbcd9b11`, 1179): 13 -- combo_storm 4, factory 4, large_garbage 3 (two at 776 and 787); actions 7, no-break 2, panels 2;
2 wasted threes. Its twin red: factory-1 and its twin alike in all 969 decisions but for ms_c, 263 against 262 -- the work charged from
the workers rounds a millisecond either way. "The game the same twice" compares the decisions now, not the time they took.
THE PRESS GUARD LETS A THREE THROUGH WHERE NOT PRESSING IT KILLS (1179 combo_storm-7: the survival line, a break of 24, lost at 256
pressed, refused at 8597 for a three a row shown since made -- the judge could not see it -- and the board lost at 8623; the next
decisions had no save to find in eight frames): a three the plan did not make is let through where the board is lost without it and
not with it, the plan's keys after it (front.c threeSaves); else refused, as before.
Measured (`f232e95d`, 1180): 15 -- combo_storm 3, factory 3, large_garbage 3; actions 5, no-break 2, panels 2; 4 wasted threes.
combo_storm-7 lives. The reach report: of 211 boards with no break, 23 had one under a full window -- the window spent before.
THE RESERVE IN THE ORDER, AS THE SURVIVAL SEARCH KEEPS IT: of two lines that do not live, one that breaks nothing and leaves the next
landing without a break's walk (outcome.c spendsReserve) comes first only lost OUT_LATER (120) frames later (rank.c rule 1) -- the
survival search's own rule (search/outlive.c), now the order's too.
Measured (`702ab916`, 1181): **16** -- combo_storm 2, factory 5, large_garbage 1 (7/8); hold-creep 3, panels 2, no-break 2, actions 1
(from 5); 1 wasted three; 10 boards with a break under a full window (from 23). The holds came: combo_storm-7 held 59 times lost sooner.
Survival first in the reserve rule: it holds only where the line that keeps the walk is itself lost OUT_LATER frames on or later.
Measured (`8f154f7b`, 1182): 12 -- combo_storm 3, factory 4, large_garbage 5; actions 9, panels 2, hold-creep 1. Bound that rarely,
the rule let the window run dry: dying on the way to the break.
ONE WINDOW PLAN (the owner: break things, but do not die on the way): `windowKeepsBreak` and `regainFrames` (core/nodes.h) are read by
the order, the line check and the survival search alike. The walk a break needs is the board's own (two actions a swap of its nearest
break, plus two); the frames a line must outlive the spender by are the window's own (until it holds that walk again). The hold never
comes first by the reserve.
Measured (`99a504b8`, 1183): 13 -- combo_storm 5, factory 4, large_garbage 4; actions 7, no-break 2, hold-creep 1, panels 1; 2 wasted
threes. The window still runs dry: the rule held only where the line keeping the walk lived the window's regain time itself.
THE RESERVE ON EVERY PAIR OF MOVES: of two lines that do not live, the one that keeps the next break's walk comes first unless the
spender is lost later by the window's regain time -- wherever the keeper is lost. The hold stays out of it (1181's hold-creep).
Measured (`4b7229b8`, 1184): 14 -- combo_storm 6, factory 3, large_garbage 5; actions 6, no-break 2, panels 2; no hold-creep; 1 wasted
three. THE HOLD UNDER THE SAME RULE: the hold keeps the walk, and comes first by it only while the spender buys less than the
window's own regain time -- not 1181's fixed 120 frames, so it cannot creep past the time the window takes to give the walk back.
Measured (`d52d964c`, 1185): 10 -- hold-creep 7, panels 3, actions 2, no-break 2. The regain time was wrong: the frames until the window
gives back a whole walk's worth of actions -- a full window (600) when it held fewer than that -- however little the line was short by.
REGAIN PER LINE: the frames after the line's own end (or the landing) until the window gives back what THAT line leaves it short of the
next break's walk, from the actions still in the window then (core/nodes.h regainAfter); zero for a line not short. The order, the
survival search and the hold all read it.
Measured (`509e3cb3`, 1186): 13 -- panels 4, actions 3, no-break 2, hold-creep 1, other 1. The hold still came first over lines lost
later (combo_storm-7 at 19079: hold lost at 151 over survive lines lost at 162-173, decision after decision).
THE SPEND THAT PAYS (the owner: break things, but do not die on the way): a line that spends the next break's walk comes first over
one that keeps it where it is lost only after the window has given the walk back -- it never dies on the way -- or where the keeper is
lost before it could press that walk at all (core/nodes.h spendPays). The order and the survival search ask it alike.
Measured (`24dbe2ae`, 1187): **16** -- combo_storm 6, factory 5, large_garbage 5; panels 3, no-break 2, actions 2, hold-creep 1;
0 wasted threes. combo_storm-3, lost near 800 every run since 1179: from 631 it held thirteen times, the hold lost at the landing
(90, 77, ... 25) over a toward lost 26-61 frames later (rule 1, the reserve) -- a walk kept by a board dead when it lands.
THE KEEPER MUST LIVE TO PRESS IT: a line keeping the walk counts as keeping it only lost after the walk's own frames past the landing
(or its own end); else the spender comes first by the later loss (core/nodes.h spendPays).
Measured (`e418e4ed`, 1188): 13 -- actions 4, panels 4, no-break 2, hold-creep 1; 2 wasted threes. combo_storm-3 lost at 792 still.
Its board at 387: the hold (lost at 132) over an attack lost at 186, by rule 1's nearer break -- the hold walks nothing, so it reads
nearer, while it leaves the break where it is with less time. A HOLD LOST SOONER IS NEVER NEARER BY IT (rank.c rule 1).
EVERY DECISION SAYS WHY: the order's key now names its clause (rank.c cmpWhy): sooner=play:lost:kRULE.CLAUSE and beaten=play:kRULE.CLAUSE
-- lives, reserve, later, ledger, material, ready, nearer, near; chain; list; carried, kept; thrown; walk; tier; first -- and the
summary counts by both.
Measured (`ae1f2a50`, 1189): **16** -- combo_storm 7 (combo_storm-3 lives), factory 4, large_garbage 5; panels 3, actions 3, hold-creep
2; 1 wasted three. Read by the clauses now logged: factory-6 at 349-380 held three times over lines lost 65 frames later by rule
7's walk (the two lost alike); factory-2's holds and waits came by rule 1's nearer.
A HOLD LOST SOONER NEVER WINS AFTER SURVIVAL (rank.c rule 1, clause `hold`): of a hold and a line lost later that keeps the board's own
chain, the line comes first -- whatever walk the hold saves or break it leaves where it was is the next decision's to spend again.
Measured (`a1be3f32`, 1190): **17** -- combo_storm 7, factory 3, large_garbage 7; no-break 2, panels 2, actions 2, hold-creep 1; 2
wasted threes. Still 7775 decisions played a line lost sooner than one offered: nearer 2165, ready 1369, ledger 1253 -- rule 1's own
clauses, reached because two losses within a break's time, or in the same break's-time band, counted as alike.
DEATH IS NEVER A CHOICE (the owner): two lines lost are alike only when both are lost three breaks' time away or more; nearer, the
later loss decides frame by frame, before any clause after it (rank.c lostAlike).
THE TIME TO MOVE (the owner: it is about the time to make the move): a line that does not live leaves the board the frames from its
end to its loss. With the time to make the next move in them -- a reaction and the nearest break's walk a cursor step each
(core/nodes.h moveFrames) -- it is alive for that move; without, it is death. Rule 1: lives, then time to move (clause `time`), then
of two without it the later loss frame by frame, of two with it the board's next break (rank.c timeToMove, lostAlike). The reserve's
keeper is asked the same time.
Measured (`906e1007`, 1192): 9 -- actions 9; C checks red ("the answers": 9 lines played lost a break's time sooner). The time rule and
the three-breaks alike were new rules on a broken piece; the order is 1190's again (the owner: stop adding rules, fix the infra).
THE BROKEN PIECE: "lives" asked only the board left alone -- 5% of a survived game's decisions had any line that lives, so rule 1's
first key all but never decided and the clauses under it decided instead. The plan infra already plays a line on: the readiness
break and the breaks after it (outcome.c readyNextOf, extLost). A line whose plan lives now lives (rank.c livesOf).
Measured (`aae74fad`, 1193): 17 -- move for move 1190's games: no line's plan lives under garbage that never stops. Every loss has a
turn after which no break exists anywhere (reach: none, not a miss).
Measured (`aa11b0e6`, 1194): 11 -- actions 7, panels 6. The reserve's keeper asked to live the walk's frames (92) rather than its
count of actions (20): right on factory-8's board at 2332, but under garbage nearly every keeper is lost within 92 frames, so the
reserve all but stopped holding and the window ran dry. Back to 1193's code; the decision that loses each game is found by the replay
(gambit-replay.yml: the same game, one decision forced to another option -- the one where another option survives lost it).
THE REPLAY FOUND IT (gambit-replay 27, factory-8, lost at 2608): forced at 2401, 2423 or 2438 it is lost at 2608 all the same; forced
to the order's second option at 2363 it lives to 5819, at 2267 to 4976, at 2240 to 3498. All three second options were the line lost
later, put under by rule 1's clauses because the two were "alike" (2363: 246 against 299, by ready; 2267: 271 against 308, by the
ledger; 2240: 298 against 331, by the ledger). The later loss now decides unless both are three breaks' time away (rank.c lostAlike).
Measured (`6bcb73bd`, 1195): 12 -- combo_storm **8/8**, factory 2, large_garbage 2. The later loss by the board left alone helps one
mode and costs the others: the loss left alone is too rough to settle two lines close together, either way.
THE ORDER ASKED AGAIN (the save's own question, for every decision that puts a sooner loss first): the first line and the latest
lost are each played to their end and the survival search asked of the boards they leave (decide.c contLostOf); the later comes first
where carried on it outlasts the other by a break's time, never cutting the board's own chain. lostAlike is 1190's again. Logged
recheck=first/latest[/moved]. On factory-8's board at 2332: the hold carried on is lost at 28, the survive line at 260 -- moved.
Measured (`cc136b80`, 1196): 14 -- combo_storm 6, factory **6**, large_garbage 2; panels 6, actions 4; 1 wasted three.
gambit-replay 28, large_garbage-5 (lost at 1529): forced to the order's second option at 307, 585, 626 or 654 it SURVIVES; at 394 it is
lost at 799, at 693 at 1529. The recheck's three moves: right at 394, wrong at 307 and 585. At 626 the second option was a line
predicted lost at 140 against 475 -- and it survives. On this board almost any change of path survives about half the time: neither
loss (left alone, or carried on) can settle two close lines there. The board lives on a knife edge; 24/24 asks a board with margin.
Back to the 17 (1190/1193's code, `04bfbafb`'s Gambit): the recheck is as often wrong as right (replay 28). Next: the losses of the 17
replayed, to find the pieces that fail in more than one game.
Replays 29-31 on the 17's code (`9f977401`): factory-4 (lost 7366) survives forced at 6700 and 6936, lives to 18786 / 11000 / 14660 at
6300 / 6500 / 6902; large_garbage-8 (lost 10413) survives at 10000 and 10245 (option 2), lives to 20067 at 9600; factory-6 (lost 9593)
survives at 8900 and 9118, lives to 18570-21486 at 9000-9087. Even after the reach report's turn (no break anywhere: factory-4 6936,
factory-6 9118) another move survives. In every lost game, about half the decisions changed survive or live thousands of frames more:
the losses are paths, not single decisions, and the board under them has no margin.
MARGIN FIRST WHERE THE LOSS CANNOT TELL (the cheapest test of it, on the infra that exists): of two lines lost alike, the one whose board
keeps the rules' floor -- the mode's own keep, material, height, evenness (outcome.c floorKept) -- comes first, before the ledger,
ready and nearer clauses (rank.c rule 1, clause `floor`).
Measured (`7114babb`, 1197): 9 -- actions 8, panels 3, hold-creep 3. The floor first among lines lost alike: worse. Out; Gambit is the
17's code again (`04bfbafb`).
Measured (`46f81ed7`, the 17's code, round 2 -- seeds 25-48, games it never played): 15 -- combo_storm 4, factory 4, large_garbage 7;
actions 5, panels 3, no-break 1. The 17 is about 15-17 on fresh games: large_garbage holds, combo_storm and factory are near half.
A SAVE CONFIRMED IS PLAYED: the save found the board lives on with the three, or outlasts every line without one by a break's time;
it only let the three back into the order, where the reserve or a clause could still put a line lost sooner over it (factory-8
2332: the save confirmed 260 against 28, the hold lost at 28 played). The confirmed line now comes first (decide.c saveLine).
Next (the owner: margin): the order ranks lines by the margin the board keeps, not by the frame it is lost left alone.
MARGIN (the owner): of two lines lost alike, the one that leaves the board more room once everything shown has landed -- the rows over
the stack and the rows of panels under its garbage, the fewer of the two, every line read on the board the same garbage landed on
(judge.c readyTop and readyMat, rank.c marginOf, clause `margin`), before the ledger, ready and nearer clauses. (1197's floor read each
line's own end board -- a hold's before its garbage lands -- and was a yes or no.)
Measured (`1461c644`, save confirmed played, 1199): 16 -- actions 6. Measured (`441dcc32`, margin in the order, 1200): 15 -- factory and
large_garbage the same games lost as 1199: the clause all but never decides.
THE DECISION PATTERN BEFORE DEATH (1199 factory-2, combo_storm-8, their last 900 frames): 1-3 decisions broke garbage; the rest were
survival lines of 4-12 swaps clearing panels to push the loss later -- material 38 to 7 and 44 to 7, the window 37 to 5 -- until there
was nothing to break with and no actions to break it. The survival search ranked its lines by the frame lost alone.
MARGIN IN THE SURVIVAL SEARCH: of its lines lost within the same break's time, the one whose board keeps more room (the rows over the
stack and the rows of panels under its garbage, the fewer) comes first; then the later lost, then the fewer actions (search/outlive.c
outBefore).
Measured (`c1bbc7ae`, margin in the survival search, 1201): 13 -- panels 4, actions 4, hold-creep 2, no-break 1; 0 wasted threes.
A BROKEN PIECE (1201 large_garbage-2, lost at 700, broke nothing all game): at 345 a 6x12 slab on an 8-row stack, five more queued; the
break search finds its break (6 broken, lost 344 against 159) at 50 times a decision's work, not at 1 or 10. The beam is carried
across decisions to grow deeper -- but only the lines that begin with the swaps played since; any other swap played (a level, a clear,
a survival line) dropped every carried line, and the search began again from the board as it was (brRes 0/0).
THE BEAM CARRIED PAST A SWAP ELSEWHERE: a carried line no swap played since touched (no swap on a cell it moves, or beside one) is
carried on whole (answer.c carriedPaths, touchedBy); the beam plays it again swap by swap within the rules before it grows it.
Measured (`6a791de9`, the beam carried past swaps elsewhere, 1203): 13 -- combo_storm 3, factory 4, large_garbage 6 (large_garbage-2
lives); actions 8, panels 3. Lines carried 416510, played again whole 160258 (1182: 406026 / 126928).
THE WINDOW, THE THIRD MARGIN: actions deaths are 8 of 11. The margin a line keeps is now the least of three shares -- the rows over the
stack, the rows of panels under its garbage, and the input window's actions left at its end or the landing, of the window's limit
(core/nodes.h windowShareAt) -- in the order's margin clause and the survival search's alike.
Measured (`c66af130`, the window as the third margin, 1204): 13 -- most losses at 1203's frames: the margin clause decides only between
lines lost alike, and the lines that empty the window are not alike (factory-6: a toward of 13 swaps at 9646 over a hold, the window 36
to 2 by the death at 10168). Survived and lost games spend alike, ~350 of 456 actions a minute.
THE RESERVE'S KEEPER TEST OUT: it counted the walk's actions as frames, and let a spender through wherever the keeper was lost within
20 frames of the landing -- under garbage, most boards. The keeper about to die is the save's to answer now (a confirmed save is
played); the reserve asks only whether the spender lives until the window gives the walk back (core/nodes.h spendPays).
Measured (`283717ec`, the reserve without its keeper test, 1205): 12 -- actions 2 (from 8), panels 6, hold-creep 3; losses later in
the games. combo_storm-1's holds by the reserve: a hold lost at 31, 18, 14 over lines lost at 83, 67, 62, the window at 9 -- the hold
"keeping" a walk its own window did not hold.
A KEEPER KEEPS ONLY WHAT ITS WINDOW HOLDS: the reserve puts the keeper first only where the keeper's own window holds the next break's
walk (rank.c, windowKeepsBreak on the keeper).
Measured (`37af0407`, a keeper keeps only what its window holds, 1206): 12 -- actions 9, panels 3, no hold-creep. The holds and the
window trade one for the other; under both, no break found in the last 300 frames of nearly every loss. The carried beam: 6 deep (90%
under 11), 39% of its lines played again whole.
WHERE THE CARRY IS LOST, LOGGED: brRes=played/in/held[/gid|/anchor] -- the lines kept, and a carry dropped whole for the garbage dug
at changed or the anchor panel gone -- and brResWhy= the lines not played again whole: a swap not there / a pair put back / the board
lost / outside the rules; the summary counts both.
Measured (`e3524ddb`, logging only, 1207): 12, 1206's games. The carry: of 541524 lines kept, 174568 played again whole; 99505 the
board lost before the line could be played out, 52348 a swap no longer there; 236 decisions dropped the carry for the garbage changed.
The break is found too late: once the block is down, the board dies before a deep line can be pressed.
THE BREAK ON THE BOARD TO COME (the owner: timing): readiness was asked only with no garbage on the board, a swap deep (search/ready.c
readyFor). Every decision with a block landing within LANDED_AHEAD (240) frames now runs the break search on the board that block lands
on and settles (landedBreak), and offers its line as PLAY_READY for the judge to try; logged landed= (0 found, 2 lost before it lands,
3 no garbage then, 4 none found), counted in the summary.
Measured (`fe8e28f4`, the break on the board to come, 1208): **14** -- combo_storm 5, factory 5, large_garbage 4; actions 7, panels 2,
no-break 1. Asked 17829 times: 1278 found, 10570 none in its 40 ms, 5716 the board lost before the block lands.
CARRIED TO THE LANDING: the board-to-come search's beam is carried from decision to decision while it is the same block landing on the
same frame, so it grows deeper until the block is down (search/ready.c landedBreak, landedKeep).
Measured (`0edd5ea7`, the board-to-come search carried, 1209): **15** -- combo_storm 6, factory 5, large_garbage 4; actions 6, no-break
2, panels 1; two lost within 500 frames of the end. Found 1302 of 18106 (1278 before): the carry barely moved it. Logged now with
landed=: the depth its beam reaches and its carried lines played again (/dDEPTH/rPLAYED/IN), counted in the summary.
Measured (`ef41da2b`, logging, 1210): 15, 1209's games. The board-to-come search's beam: 2 deep (90% under 3), its carried lines 65795
of 97396 played again -- the carry works, the search had no time: a third of what the proposers had left after the searches.
THE BOARD TO COME IN THE BREAK SEARCH'S TIME: with a block due within 240 frames the break search's job gives the board as it is 60% of
its share and the board to come the rest (answer.c breakRun, search/ready.c landedRun); the proposers offer its line.
Measured (`be062a85`, the board to come in the break search's time, 1211): 13 -- combo_storm 6, factory 1, large_garbage 6; actions 11.
Found 2932 of 15916 (1302 before), its beam 4 deep (90% under 7). C checks red: tsan -- the proposers read its answer while the break
job still wrote it -- and "decisions replayed" (5 of 207 answered differently a second time). Its answer is now read once the job is
taken back (propose.c searchMerge, after answer.c breakEnd), and its carried beam let go with every kept plan (answer.c modeLeft).
Measured (`e9465dd4`, the race fixed, 1212): 10 -- combo_storm 3, factory 2, large_garbage 5; actions 9, panels 4. The board-to-come
search found 2777, yet its lines are all but never played (ready: 1-3 actions a minute of ~350), while the 40% it took from the break
search on the board as it is cost the games: survival lines up from 66 to 87 actions a minute. Gambit back to `ef41da2b` (1209/1210's,
15): the board-to-come search in the proposers' time, as it was.
THE BOARD TO COME, OFFERED AS ITS SETUP: the break found on the board to come is offered without its last swap, its rows taken back by
the rise before the landing -- the setup pressed now, and the judge's readiness (a break in reach once the block lands) the last swap
(search/ready.c landedBreak). A break one swap deep has nothing to set up.
Measured (`7cd69e44`, the board to come offered as its setup, 1213): 11. Logged (`8d96ce22`, 1214): of the board-to-come setups not ready
for the next block, large_garbage-1 42 not answered in their time (:n?) against 4 none found (:n0), factory-1 6 against 1. The readiness
is asked of the order's lines in order, each a share of what is left, and a ready line ranks in the tail. Ready lines are now asked
first (decide.c ranked).
Measured (`58991f3d`, ready lines asked first, 1215): 9 -- actions 8, panels 6.
ONE STORE FOR EVERY SEARCH'S FRONTIER (the owner: an infra solution, plans passed along): search/frontier.c -- the break search, the
planner, the survival search and the board to come keep their lines one way and resume them one way (plans/gambit-state.md, "The
frontiers"); the survival search, which began afresh every decision, now plays its carried lines again first. Logged front= and svSeed=.
Measured (`0c28768c`, the one frontier store, 1216): 12 -- combo_storm 6, factory 3, large_garbage 3; actions 8, panels 4. C checks red:
a name the store took (frontHeld) was the C checks' own. Carried in: break 448299 of 581835, plan 151096 of 180258, survive 302127 of
369598, landed 86915 of 360216 (6464 decisions its block's frame had moved).
Measured (`a7d356b4`, the store's checks building, 1217): see below.
THE LANDED FRONTIER KEYED TO ITS BLOCK: the frame a block lands is an estimate a clear's stop or a raise moves (6464 decisions let the
carry go for it in 1216); the same block is now the same shape landing within KEY_SLACK (120) frames of where it was to
(search/frontier.c frontierResumeKeyed).
Measured (`cd67a774`, the landed frontier keyed to its block, 1218): 12 -- combo_storm 6, factory 2, large_garbage 4; actions 7, panels 5.
The landed carry now holds: 251396 of 301458 lines carried in (from 86915 of 360216). Its beam still 2 deep: the search has the
proposers' leftover time, and its carried lines take that to play again.
THE BOARD TO COME AS A JOB OF ITS OWN (answer.c JOB_LANDED, search/ready.c landedJobRun): with workers it runs beside the other
searches in the searches' time, on its own context, and takes from none of them; read once the jobs are taken back (propose.c
searchMerge). Without workers, the proposers' leftover as before.
Measured (`fc8f72ad`, 1219): 14 -- but the job never ran: the jobs are cut to the workers from the end, and it was last; the
proposers' leftover was off under workers. No `landed=` in any decision.
THE BOARD TO COME AHEAD OF THE WIDER BEAM: the job is listed before JOB_WIDE, and where the cut still drops it the proposers' leftover
runs it (`landedJobOn`).
Measured (`829887c7`, 1220): 12 -- the same games as 1218: four workers, and the break search, the survival search, the planner's
half and the extension take all four before the board to come is reached.
THE BOARD TO COME QUEUED BEHIND THE SEARCHES: listed after the cut, it is taken by the first worker whose search ends before the
searches do, in the time they have left.
THE READINESS SEARCH LEFT UNFINISHED KEPT (search/break.c readyBeams): a check whose time ran out keeps its frontier under the board's
own key, and the next check of that board grows it on (`rdyBeam=resumed/kept`).
Measured (`155299e1`, 1221): 15 -- combo_storm 7, factory 4, large_garbage 4. The board to come now runs: 5065 breaks found (from
1122), its beam 6 deep (from 2). Readiness checks out of time kept 93849 frontiers, 20710 grown on. Red: a worker searching past the
decision kept its frontier and counted it, so the log differed between twins (tsan, "the game the same twice").
THE UNFINISHED READINESS FRONTIER KEPT BY THE DECISION THAT READS IT: a worker leaves it on its pend; the decision keeps it, and a
lookup sees only what decisions before it kept.
Measured (`44baa515`, 1222): 16 -- combo_storm 6, factory 5, large_garbage 5; actions 4, panels 2, no-break 1, hold-creep 1. Red
only on the log: the frontiers grown on were counted where the decision searched a board itself and not where a worker had, and
which thread takes a board is timing. Now counted where the answer is read, and kept once per board.
Measured (`47d6cbf2`, 1223): 16 -- the same games as 1222, green throughout. Of the 8 lost, 7 found no break in nearly all of their last 300 frames.
THE ORDER ONE ORDER: 3489 of 19525 decisions (1223) played a line beaten head to head by one ranked under it. Lost alike was a
pair's own test (the same band, or less than a break's time apart), so A alike B alike C did not make A alike C. Now bands alone,
the survival search's (outBand), and the ledger asks the same band.
Measured (`93c5192a`, 1224): 7 -- combo_storm 3, factory 3, large_garbage 1; actions 8, panels 7. Beaten-by-a-lower 1285 (from
3489). Fixed band edges split two lines a few frames apart, and the later loss then overrode margin, ledger and nearer.
LOST ALIKE COUNTED BACK FROM THE LATEST LOSS: the bands between one and three breaks' time measured from the latest loss among the
lines ranked together (rankLostRef): less than a break's time apart is alike again, and alike stays one relation.
Measured (`ffd0542d`, 1225): 14 -- combo_storm 7, factory 3, large_garbage 4; actions 6, panels 4. Beaten-by-a-lower 2002 (from
3489 at 1223): what is left is mostly nearer x1030 against the hold and reserve clauses, both a pair's own test.
THE MARGIN ONE KEY: a line whose landed board was not read had no margin, and the clause skipped that pair only -- A over B by
margin, B and C past it, C over A by nearer. Now the board the line ends on where the landed one was not read (outcome.c topLeft,
matLeft), and a margin still unknown the least.
Measured (`3d3cdd60`, 1226): 12 -- combo_storm 4, factory 3, large_garbage 5; actions 7, panels 3. Beaten-by-a-lower 1990: the
unknown margins were not the cycles. large_garbage-5 lost at 607 holding with 25 actions in hand: the reserve put a hold lost at
70 over a toward lost at 158, and holds lost at 6-14 over levels lost at 12-17, 43 times -- a walk kept by a board dead before it
could press it.
THE KEEPER'S OWN TEST BACK, IN FRAMES: a spend pays where the keeper is lost before it could press the walk -- a cell every TAP_GAP
frames past the landing or its end (it was counted once as the walk's actions, as frames).
Measured (`3ef7ede0`, 1227): 11 -- combo_storm 7, factory 0, large_garbage 4; panels 6, actions 6; hold-creep 0. Under garbage
nearly every keeper is lost within a walk's frames of the landing, so the reserve all but stopped (played sooner by it 194 -> ~0)
and the window drained (large_garbage-5 now lost at 794 on actions).
THE KEEPER'S TEST WITH A BREAK'S TIME: a spend pays over a keeper dead before it could press the walk only where the spender
outlives it by a break's time (rankSave).
Measured (`c080250e`, 1228): 12 -- combo_storm 5, factory 2, large_garbage 5; panels 7, actions 3, no-break 2.
large_garbage-5 (1228) carried its break frontier in 0 lines at 601, 629, 692 and had all 60 refused on replay at 555, 570: a line
was let go where a swap played since touched its cells, and its swaps went to cells whose panels had fallen.
THE FRONTIERS RE-ROOTED BY THEIR PANELS: each kept swap carries the panel it moves; resumed, it is pressed where that panel is now
(search/frontier.c byIds), a line the played swaps touched carried too, the replay judging it (`frontId=` counts those).
Measured (`c20727b3`, 1229): 12 -- combo_storm 6, factory 2, large_garbage 4; actions 8, panels 4. The break frontier carried in
510345 of 570997 (89%, from 78%), but played again whole 168009 of 457858 (37%, from 40%): "a swap not there" 74331 (from 55697) --
the lines carried by their panels are refused on replay.
Lines in progress put down with nothing new told (1229): 1722 of 4291, by rule 1 1338 -- the same lines, ranked again, coming out
another way: the order still not one order (hold x312, nearer x976 in 1226).
THE HOLD'S PLACE ONE PLACE: the hold clause was a pair's own (under a line lost later, the margin deciding the rest), so a hold could
sit under A, over B, B over A. Now a hold lost sooner than any line lost alike that keeps the chain is under every line lost alike
(sortJudged holdSunk).
Measured (`0cc5e597`, 1230): 12 -- combo_storm 6, factory 2, large_garbage 4; actions 7, panels 4. Beaten-by-a-lower 669 (from
1990): the hold clause was the cycles' hub. Put down with nothing new told 1947 of 4534 -- not the cycles.
THE WIDER BEAM UNDER GARBAGE THIRD: listed after the planner's half and the extension, it was cut every decision the four workers
were full (no break from it in a whole game, 1228). Under garbage it is third now, after the break and survival searches.
Measured (`a573f79c`, 1231): 9 -- combo_storm 4, factory 2, large_garbage 3; actions 12, panels 3. The wider beam's breaks, taken
where the narrower finds none, are the deep ones: the window drained in every loss.
THE WIDER BEAM'S BREAK PRICED: taken where the narrower finds none only where the window keeps the next break's walk once its whole
walk is pressed (answer.c wideKeepsWindow).
Measured (`fd0795a9`, 1232): 10 -- combo_storm 4, factory 4, large_garbage 2; actions 12. Four losses on the frames 1231 lost on:
the drain is the job order, not the wider beam's breaks -- the planner's half and the extension off the workers, on the decision's
own thread. THE WIDER BEAM LAST AGAIN, its break still priced by the window.
Measured (`c9c8e876`, 1233): 12 -- the games of 1230 exactly: with four workers the wider beam never runs, so its pricing never asks.
THE TOUCH BEAM'S KEY UNDER A SLAB: about 60% of logged boards have no match that touches garbage (breakNear NEAR_MISS), and there
the beam's key was the stack's evenness alone. Now one order: the swaps to the nearest break, then the fewer empty cells under
garbage (bitsShape hollow -- a block let down as its supports clear), then evenness.
Measured (`a9be1ae4`, 1234): 13 -- combo_storm 7, factory 4, large_garbage 2; actions 7, panels 4. Decisions under garbage with
no break found 9986 (from 10679, 1229).
large_garbage-5 (1234) lost at 716 the way it lost at 794 and 607: the 6x12 slab, shown from frame 216, lands at 350 on a stack two
columns of which stand four rows over the rest -- it rests on one or two columns, and no match touches it after. The 130 frames
before it went on lines that throw a block.
THE MARGIN READS CONTACT: of the columns under garbage on the board once everything shown has landed, the share whose top panel
touches it (judge.c readyContact) -- the fourth share beside room, material and the window.
Measured (`08b1fa0a`, 1235): 13 -- the games of 1234 exactly: contact changed no decision. The margin decides only between lines
lost alike; before the slab lands the lines are lost apart, and "later" decides first.
THE BOARD TO COME'S BREAK HANDED ON (`3503764c`): its last swap, on the board once the block lands, a carried line of every readiness
search of the decision.
Measured (`3503764c`, 1236): 12 -- combo_storm 7, factory 3, large_garbage 2; red: the twins' readiness asked 12 and 13 checks (the
same move). large_garbage-5 lost at 716 still. The hand-on taken out: no game it was for changed, and it made the asks the clock's.
THE LINES LOST, PLAYED ON: where none lives, the order's first three and the hold are each played to their end and the survival
search asked of the board each leaves (decide.c contLostOf, the save's question); one that lives on a break's time longer than the
first goes first (`cont=moved/asked`).
Measured (`d1f38d25`, 1237): 12 -- combo_storm 7, factory 1, large_garbage 4; actions 11, panels 1. 13457 decisions played their
first lines on (47368 asked), 1097 putting another first.
The lines played on taken out: the survival search's continuations are its own spending, so the line it lives longest after was
the one it spends most to keep -- factory 4 to 1, actions 7 to 11.
WHAT IS NOT WORKING (1237): 1225 of 1940 swaps that came to nothing were the first of lines put down before their later swaps; a
line in progress is put down for a fresh one nearly every decision (factory-2: carryBy k1.later, k1.nearer, k1.margin, decision
after decision). Every decision searches as far from now, so a fresh line spends more and is lost later than the line in progress,
which has pressed part of its own -- and "later" counted the loss alone.
SURVIVAL IN ONE UNIT: a line's loss net of what it spends, each action the frames the window takes to give it back (core/nodes.h
actionFrames, rank.c lostNetOf) -- in "later", in the bands, in the hold's place.
Measured (`a0ec1607`, 1238): red -- "the answers": 16 decisions played a line lost a break's time sooner than one offered. Survival
first stands: the net loss decides only between lines lost alike (rule 1 "net", before the margin); the bands and "later" are the
loss itself.
Measured (`3dda4315`, 1239): 8 -- combo_storm 5, factory 0, large_garbage 3; panels 8, actions 6, hold-creep 2. Swaps that came to
nothing 1407 (from 1940), 836 of them lines put down (from 1225). Before the margin, the net loss overrode its material: the line
spending fewer actions taken over the one keeping the panels. The net loss after the margin now, what the margin leaves.
Measured (`a236872e`, 1240): 11 -- combo_storm 5, factory 3, large_garbage 3; actions 8, panels 4.
factory-1 (1240), read through: breaks of 18 to frame 474, the board calm at 510 (lost 305 on, 39 panels); at 523 an attack line
(entry, lost latest, a block thrown) cleared the middle of the stack under a six-row slab, and from 558 to 1029 no option broke
anything -- the slab on three columns over a hollow (breakNear none) -- and the panels went 39 to 12. On that board, unchanged from
558 to 669, the break search played 0 of its 60 carried lines again whole: it replayed every line a swap at a time together, and
where the clock ran out every line was part-played and none of them carried.
THE CARRIED LINES REPLAYED A LINE AT A TIME: each, in the order kept, played to its end before the next begins (search/break.c
touchBeam) -- the clock out leaves every line played so far carried whole.
THE BREAK FRONTIER IS WHAT THE SEARCH HELD WHEN ITS TIME ENDED: no frontier is let go whole for what changed -- the garbage dug toward
no longer the lowest, the anchor panel gone -- each line comes in by its panels, the replay its one judge; and the lines the clock left
unplayed in the replay are handed on as they came in (`brRes=played/in/held/left`).
Measured (`78008582`, 1242): 8 -- combo_storm 5, factory 1, large_garbage 2; actions 10, panels 6.
THE WHOLE GAME, read across the losses (scratchpad timeline: garbage on the board, panels, material, the window, the plays, every 300
frames): combo_storm and factory break often and live long, the window at 10-30 of 76 all game; a crunch -- garbage in a burst --
meets a window of 5-10 and no reserve, the break cannot be pressed, the panels collapse (35 to 12 in 300 frames) and it holds to
death. large_garbage carries 60-120 garbage cells all game, breaking a row of six at a time against slabs of 72. 15% of swaps came
to nothing (889 of 1337 the first of lines put down); survive lines spend ~80 actions a minute of ~330. The reserve kept one break's
walk for the next landing, whatever was on its way.
THE RESERVE FOR EVERY BLOCK ON ITS WAY: at each landing shown the window holds that block's break walk besides the walks the blocks
before it took, each pressed as its block lands and aged out as any action is (core/nodes.h windowKeepsBreak, landAts).
Measured (`f0b3e89f`, 1243): 4 -- combo_storm 2, factory 1, large_garbage 1; actions 13, panels 6. Red: the twins' readiness
beams read back 3 and 7 (the same move). The reserve's clause was yes or no -- the keeper keeps it, the spender not -- and with every
block owed a walk almost no line kept it: the clause went quiet and survive lines spent more (91 actions a minute from 83).
THE RESERVE A COUNT: windowCover, of the blocks on their way, soonest first, how many the window keeps a break walk for; of two lines
that do not live, the one covering more first unless the spend pays (rank.c coverOf). windowKeepsBreak is the cover's first. The
readiness beams' count off the decision line: which thread searched a board first is the clock's.
Measured (`168bb64a`, 1244): 8 -- combo_storm 6, factory 0, large_garbage 2; actions 11, panels 5; green. Eleven losses on 1242's
frames: the cover is equal between nearly every pair, so the reserve as a count decides almost nothing.
factory-4 (1244) at 13518, the board lost in 25 frames left alone, 13 actions: a setup (its own loss 98, its plan's break leading to
470) taken over an entry breaking 24 cells now (lost 456) -- lost alike, and the net loss chose the setup, spending fewer. Lost at
13542. The setup's loss was its plan's, its spend only its own swaps: the break the plan presses was not counted.
A PLAN'S SPEND WITH ITS LOSS: a line lost where its plan is spends what the plan presses, the line and its breaks (outcome.c
readyNextOf extSpent, rank.c lostNetOf).
Measured (`fc26f10a`, 1245): 11 -- combo_storm 7, factory 3, large_garbage 1; actions 8, panels 5; green.
large_garbage (1245), read whole: the games live 17000-19000 frames, the material 11-31 all game under 48-114 garbage cells, and die
when it falls under ten. Survive lines ~95 a game, 11-15 of them breaking, 31-32 clearing panels that break nothing. The margin is
the least of its shares, and under a big slab the room is the least: the line lowering the stack -- clearing panels -- wins until the
material is the least, so the board settles with both low. The keep floor's material is 30, so the board is low on panels all game
-- and the ledger (low: spend only what the breaks give back) was asked after the margin.
THE LEDGER BEFORE THE MARGIN: low on panels, of two lost alike the one whose ledger is not in debt first, then the margin.
Measured (`af3a29da`, 1246): 12 -- combo_storm 7, factory 2, large_garbage 3; actions 6, panels 5, no-break 1; green.
large_garbage (1245): 624 of 917 decisions made while a slab pops; a lineup proposed in 229, offered in 206, played in 27 -- "u":
the search said it broke, the judge that it did not. The extension counted the garbage converted once the cascade settles, the slab's
own conversion with it (base cells were taken off, base garbage not): every line in a pop met the break aim, and the beam ranked by
cells sent, not garbage broken.
A LINEUP'S BREAK ITS OWN: the extension's broke net of the board alone, as its cells are; and its beam ranked by the garbage converted
beyond the board alone, then what it sends (search/extend.c).
THE LOSSES REPLAYED (`./build.sh test replay LOG MODE`, a lost game's last 128 boards each answered at half to four times a decision's
work): on 25 to 30 of the last 128 boards of each of three finish losses (main `a4e2f556`, 3309), four times the work finds a line lost
30 frames or more later than the one played -- near the end too (combo_storm-8, 84 frames from its loss: twice the work, a line lost
at 173 where the one played was lost at 62). Nearly every loss reads "no break found, the search cut by the clock". The time binds.
THE QUEUE BY HALVES: a slab queued at its place found by halves, the order checked over the chains at the queue's end only (pa.c
receiveGarbage) -- the insertion sort's own result. A storm's queue holds 130 slabs and the search queued one on each arriving frame:
two thirds of the instructions on combo_storm's last boards.
Measured (`1b4d1b88`, 3313-3316, set 86): finish 26, fill 23, switching 22, opener 100/100 -- against `a4e2f556` (3309-3312): 23, 24,
26, 100/100. The answers on a given work are byte for byte the same: the gap between the two is the clock's, not the play's -- what one
run per mode cannot see past. Instructions on the profiled boards 12.7 G to 4.7 G; what is left is the boards copied (27%) and the
engine's frame (31%).
THE OPENING'S RAISE, A BREAK READY: with garbage on its way and no break ready after it, the raise waits a decision for a line that
leaves a break ready when the block shown lands (answer.c, the log's opReady=). THE BREAK THAT PAYS never puts the line in progress
down for a cheaper one lost sooner: its swaps are on the board, the other is a walk begun again. The frame loop counts a line put down
by any rank.c key under that key (front.c NEND), so the summary's window spent on lines not played out names each key.
Measured (`33e14979`, 4673-4676): fill 28 (seed 147), finish 26 (seed 141), switching 25 (seed 143); 0 late moves, 0 frames over, 0
divergences. Each run, 15.7% of the actions went to lines not played out; 8.5 actions a break.
Measured, one run each, not kept: the window's floor with garbage on its way (4668: fill 24); the perch not dug (4670, 4671: fill 26
each -- factory 2 lost to the perch both times, the rule holding under garbage over clears lost later); a 2x weighed on its own loss
(4674: fill 25).
A SURVIVE LINE IS NEVER LATE: the deadline a mode sets its lines (the opener's: before the next block lands) dropped the lines the
survival search found -- 132 decisions a run, every one in the opener, 94 of them with the board lost within 300 frames (combo_storm 8,
lost at 393 and 471 with its survive line dropped each decision). A DECISION NEVER BEGINS WITH ITS FRAME CUT: the allowance for the
client's burst took a decision's whole lead after a stall of Gambit's own (283 ms closing), and each decision then held with no time,
asked again a frame later (large_garbage 6: 282 such decisions, lost at 5938); a decision keeps THINK_FRAMES (native.c decBurst).
Measured (`2cc28c69`, 4681-4684): fill 26, 26 (seed 147), finish 26 (seed 141), switching 26 (seed 143); survive lines dropped late 0,
decisions begun cut 0; 0 divergences, 0 frames over; 1 late move in 4682 (a chain extension past its stop by 124 ms, large_garbage 7).
Measured, one run each, not kept: the garbage let down before a clear that digs the well (4677-4678: switching 26, fill 26); the flatness
key with garbage on its way (4685: switching 23).
NO DEEP WELL UNDER THE GARBAGE: on the board dumps of factory and large_garbage (runs 4673-4684), a board with 12 or more empty cells
under its garbage is lost within 600 frames 1.4% of the time, under that 0.35%; and 94% of those wells were dug under garbage already
resting (3613 of 3842), not landed on. Under garbage, where either of two lines leaves DEEP_WELL (12) or more such cells, the one that
leaves WELL_STEP (3) fewer goes first, lost alike or no sooner, never a line breaking none over one that breaks (rank.c; the hollow read
off the board the judge ends on, judge.c hollowOf). THE REAPER HOLDS SIXTEEN: past REAPN contexts waiting the searching thread emptied its
own, 120-220 ms with no clock asked -- a job past its stop (the planner 299 times and the extension 101 times past it by a frame or more,
of 250,589 decisions) and the decision's answer late.
Measured (`00d644b1`, 4687-4689): fill 27, finish 25, switching 26. (`770654c0`, never deeper, 4690-4692): finish 27, fill 28 (0 late,
0 divergences), switching 24 (3 late). (`006dc5a1`, the hollow read once and the reaper's sixteen, 4693-4695): switching 26 (0 late),
fill 26 and 27 (0 late).
THE GARBAGE LET DOWN, ITS OWN BOARD OUTLIVING THE HOLD'S: the let-down key now also puts a support walked off before a line that does
not let the garbage down where only the walk's charge puts it after, its own board lost later (rank.c walkTurns).
Measured (`8ddfabc8`, 4697-4699): switching 27 (seed 143), fill 28 (seed 147), finish 26 (seed 141); 0 late moves, 0 frames over, 0
divergences. Finish lost factory 1 and large_garbage 1, both near frame 15,100: the last break 1,100 and 340 frames before, then no
break found (the search cut by the clock in 49 of 63 and 10 of 21 decisions), the panels 52 to 18 and 21 to 9 spent on stop-time
clears that broke nothing, factory 1's 27 slabs held back behind them. Switching lost large_garbage 6 at 3401: the opener's chains
under the slab took the window to 3 and the panels 54 to 15 by frame 1400.
A BREAK BEGUN IS FINISHED: the window's floor put the hold before the line in progress that breaks garbage where that line left the
window under half a break's walk at the next landing -- 240 times in 4697-4699, each break's board lost 60 frames or more later than
the hold's, its walk pressed for nothing. It no longer puts such a line after any other. FLATTEN BETWEEN MOVES: under garbage the stall
cut let a set-up through only with 30 actions left at the next landing, and the board held 27,969 times in 4697-4699 with a set-up cut
in 23,378 of them, the window then 10-29. A set-up now passes where it walks no more than WALK_EARN, keeps a break's walk at the next
landing, wastes no three and lands the board better than the hold: flatter (the empty cells under resting garbage, else the stack's
tallest column less its lowest), or as flat and more zipped. Of two set-ups the flatter goes first, then the zip, then the more zipped.
Measured (`9b2a53e5`, the begun break alone, 4700): finish 25 (seed 141), 1 late -- holds over a break in progress 0; factory 3 lost to
the window, an eight-swap break carried from 32 actions to 6. (`45da3ee6`, both, 4701-4703): finish 28 (seed 141), switching 26 (seed
143, 1 late; combo_storm 1 and 6 lost to the window, a six-swap break from 16 actions and a level and a toward of five and seven swaps
from 13), fill 28 (seed 147); 0 frames over, 0 divergences. The zip under garbage 4.53 against 3.98.
THE PLAN NO WORSE: the line in progress is kept over a line found later wherever it lives or is lost no sooner than it was judged lost
when played, told something since or not (rank.c carriedSame); it was kept only where nothing had been told and its loss fell on the
very frame judged then. Measured (`bedb953b`, 4704): switching 26 (seed 143), 0 late; the input spent for nothing 12.4%.
THE FLATTEN OUT OF THE SURPLUS: a flatten between moves is pressed only out of what the window holds over a break's walk now as well as
at the next landing -- a landing far off counts the presses that leave the window by then, and six levels in a row took factory 1's
window from 18 to 4 (4704, lost at 8203). Measured (`94c1f98c`, 4705-4707): switching 28 (seed 143), finish 28 (seed 141), fill 28
(seed 147); 0 late moves, 0 divergences. Fill is 28 twice running (4703, 4707) with 0 frames over. Frames over the think budget: 1
(4705) and 3 (4706), each the board's load in the game thread, run by the interpreter -- 93 blocks queued (telegraph 5.5 ms, load 4.6),
and a board of 23-24 rows (its panels 7.0-10.6 ms); the frame loop under 0.1 ms in each.
FRAMES OVER THE THINK BUDGET: 9 in 25 runs (4680-4706), each 8-12 ms in the game thread's own work -- the board's load (its panels 7-10.6 ms
on boards of 23-24 rows) or the telegraph -- the frame loop under 0.1 ms; the load itself is 0.21 ms on 24 rows run by the interpreter.
Measured, not kept: the collector stepped before each frame, so none begins with its atomic phase pending (`23947a84`, 4708-4710):
finish 28 (seed 141, 0 over), switching 24 (seed 143), fill 25 (seed 147, 1 over) -- the switching and fill losses the break search cut
by the clock; the frame over 11.6 ms with 0.5 ms of CPU, three waits and the heap unchanged: the game thread waiting, not collecting.
A slow frame's log now carries the Lua heap at each part and the pages every thread released in it (paRelease).
Measured (`2574fffb`, main's play with the slow frame's logs, 4711-4713): finish 27 (seed 141), switching 27 (seed 143), fill 27 (seed
147); 0 late moves, 0 frames over. Finish lost factory 8 to the perch: edge towers 2-3 rows over the middle before the slab landed, the
slab on them over a 13-cell well, no break for 71 decisions -- every flatten cut, the window at 20-25 under the surplus rule's 20 after it.
A FLATTER LANDING OUT OF HALF A BREAK'S WALK: a flatten that lands the board flatter than the hold is let through where the window holds
half a break's walk after it now; one only more zipped, a whole one. Measured, not merged (`a4866fce`, 4714-4716): finish 28 (1 late),
switching 25, fill 28 (0 over, 0 late) -- 81 of 84 as main's 81; switching lost combo_storm 5 and factory 4 to the window (a level in the
1000 frames before each, the window spent on breaks, carries and an extension) and large_garbage 6 to a slab of nine rows over 19 panels.
THE HEAP IN CHUNKS: the native heap's blocks cut in turn from 512 MB mappings, not one calloc a block -- the process's memory map changed
once a chunk. Measured (`e38c93b1`, with the flatter landing's floor, 4717-4719): switching 26 (seed 143), finish 27 (seed 141), fill 27
(seed 147) -- 80 of 84; 0 late moves, 0 frames over (slowest 4-5 ms). Every loss a factory board, three of four no break found: the
slab on one tower over cleared middle columns, or a well a column deep beside the edges' towers.
Measured, not kept: under resting garbage, of two as hollow the landing with the flatter panels the flatter (`e6a8660e`, 4720-4722):
switching 24, finish 25, fill 25 -- 74 of 84 against 80; seven factory boards lost, the panels under a slab levelled for nothing.
THE HEAP IN CHUNKS TAKEN BACK: with it, 80 (4717-4719), 74 (4720-4722) and 74 on main (`9cca3943`, 4723-4725: switching 23, finish 26,
fill 25, 1 late twice); without it, on the same play, 84 (4705-4707), 81 (4711-4713) and 81 (4714-4716). Not yet known why -- most
likely whole mappings of 512 MB backed by huge pages, a board's pages released inside one splitting it, the search threads slowed.
The heap takes its blocks from calloc again; the slow frame's log keeps the heap and the pages released.
THE SAME PLAY, RUN AGAIN: main's play (434f557d's rules) scored 84 (4705-4707), 81 (4711-4713) and 76 (`ac3d2b2c`, 4726-4728:
switching 27, finish 25, fill 24) -- the heap in chunks did not make 74 and 80 on its own, and taking it back did not bring 84 back. One
run of three modes moves by 8 of 84 with nothing changed. By the runner's CPU, over every logged game since 4680: Xeon 6975P-C 5.9% of
648 lost, EPYC 9V74 9.9% of 162, EPYC 7763 14.1% of 198 -- the search is held to the clock, and a slower machine searches less; a run's
own mix of machines does not explain it alone (4728 lost 4 with 23 of 28 on the 6975P-C, 4705 none with 7 on the 7763). At 6% a game a
run is 28/28 about one time in five, and every mode twice running asks the games' loss nearer 1%.
THE BREAK SEARCH CUT BY THE CLOCK: in the 28 games lost in 4700-4728, of 1605 decisions under garbage with the break job beside
them, 1316 had their break at once (0 ms); in the other 289 the touch beam ran to its stop (median 208 ms) and was cut -- where a
slower machine searches less.
THE DIVE: each level of the touch beam, its first 30 lines played on along their own board's nearest break before the level is grown.
Measured (`ace9dcb6`, 4729-4731): switching 26 (seed 143), fill 28 (seed 147, 0 late, 0 over), finish 26 (seed 141) -- 80 of 84;
factory lost one board of 24, combo_storm three, each with the window spent before the end; 2 late in switching, one a decision out
by its frame 6 ms in while its break job kept a 178 ms share.
THE FRAME COME EARLY: a decision out by its frame with more than half its jobs' time to go takes them back -- their shares were set by
a deadline the client's catch-up frames overtook (4729: out 6 ms in, the break job's 178 ms kept, the answer 10 frames late); one out
near their end keeps them. Measured (`43c8c616`, 4732-4734): switching 27 (seed 143), fill 27 (seed 147), finish 28 (seed 141) -- 82 of
84; 0 late moves, 0 frames over, 0 divergences in each. Switching lost combo_storm 8 and fill factory 7 at 836, each with the window
spent before its end.
Measured, not merged (4735-4754; main 27/27/28 on seeds 143/147/141):
- A set-up judged on the board at rest while a slab pops (`fd43bf7e`): switching 27, fill 26 -- set-ups during pops 13.7% -> 13.4%,
  the hold still first there: the flatten's window floor decides before the board it lands.
- A flatten held to the window at the next landing, not now (`7f9b6b08`): switching 25, factory losing two boards to levels pressed
  under resting garbage with 4-17 actions left; held to both under resting garbage (`72260dff`): 27, 27, 26 -- set-ups on a clear board
  8.5% -> 11.4%.
- The reserve deciding nothing between two lines both keeping two breaks' walks (`65e41494`): finish 28, switching 28 (0 over), fill 25;
  the same only with no garbage resting (`3f49fad3`): fill 25, and without the board at rest (`2d29d63f`): fill 26.
- On an uneven board the attack on the tall columns first (`ee03b512`, the owner's: an eight on the tall): finish 26, switching 27 --
  the key decided 11 of 30825 decisions; an eight in the tallest columns offered a swap ahead (`878925d3`): finish 27.
- With no garbage resting, the reserve deciding only where a line leaves under a break's walk at the next landing (`953c7ad4`):
  switching 27, fill 26 -- holds on a clear board 28.5% -> 22.9%; the same for the set-up and fewer-actions keys (`786d27fe`): fill 28
  (0 over, 0 late), switching 26 (1 over), finish 25.
The losses across these runs, as they came: the opening raise to 54-60 panels before a large first slab (6 games, before frame 3500);
the touch beam cut by the clock for hundreds of frames on the slowest machines; combo_storm's window drained by survive lines and the
mode's lines; boards run down to 9-25 panels. Fill's own spread on seed 147, every run since 4700: 24-28.
THE TOWER: garbage rests on the tallest columns under it. Rows of three cross the middle columns three times as often as the edges, so
clears left to themselves leave the edges standing (under garbage, factory's edge columns a row taller than its middle on average,
large_garbage's half a row); combo_storm's staggered pieces all cover the middle, and a stack of them converts into a pyramid there --
each column gains exactly its garbage cells. The block then rests on a column or two whose panels make the fewest matches, and no break
is in reach. Under the training patterns every line is lost on the bot's own reckoning on 99% of decisions, so the order ranks the
later loss, and a three that breaks nothing outlives flattening.
THE FLATNESS FLOOR (the owner's: it prefers not dying, and flatness -- both floors; `rank.c`, `judge.c` towerOf): of two that do not live,
lost alike or the flatter no sooner, the line that leaves the tallest column of panels 4 rows or more over the lowest goes after one that
leaves it under, and of two both over, the one 2 rows higher goes after -- where the flatter breaks no less garbage, stands a break's time,
and is the hold, walks 6 actions or fewer, or keeps a break's walk at the next landing. With it: an eight in the tallest columns offered a
swap ahead (`propose.c` twinRank); a break in progress, no worse than when played, kept over a line breaking less; the opener's level by a
two-cell walk where no one swap flattens (`search/level.c` levelWalk). Measured (`dbc07add`, 4766-4768): finish 28 (seed 141), fill 27
(seed 147), switching 27 (seed 143) -- 82 of 84; 0 late moves, 0 frames over, 0 divergences in each. The floor decided 2% of decisions
under garbage; the boards 4 rows uneven or more stayed where they were (combo_storm 64%, factory 46%, large_garbage 21%).
Every run now reports, by pattern: the next break held at each landing (combo_storm 80%, factory 66%, large_garbage 71% in 4766), each
line's readiness for the next block (`rn=`), and the share towered.
THE READINESS GIVEN ITS TIME: the readiness checks are asked in the judging's quarter, after the searches' share has ended, and their
shares were cut from that share (`leftMs`) -- spent by then: 69-88% of them answered no break with no time to look (`rcut=`), while 43% of
the breaks found took over 5 ms (`rfound=`), and the landed boards were handed to the workers only while that share lasted -- 8 searched a
game (`rjob=`). The shares are now cut from the time to the decision's own deadline (`propose.c` judgeLeftMs), the pass that asks them runs
while it lasts, and the landed boards go to the workers whatever the searches' share. Cut by their share: 51-59%; breaks found a game:
600-1,000 (229 before); the workers' readiness searches: about 200 a game; lines ready for the next block 2-3x as many. Measured
(`55e66ebc`, 4776-4778): fill 28 (seed 147), switching 28 (seed 143), finish 27 (seed 141) -- 83 of 84; 0 late moves, 0 frames over,
0 divergences in each. Finish lost factory 5 at 883: the opening's window spent by 726 on an eight and two breaks before the next block.
THE LOSSES BY FAMILY (90 lost games, runs 4758-4792, each read off its last 300 frames): no break found on 80% or more of its decisions
under garbage 69, the window 5 actions or under on 30% or more 50, 25 panels or under on half 31, lost before 1500 13. Where no break
was found, the break search resumed its frontier every decision -- twenty decisions' search on the same garbage -- so no break was in its
reach: the board's shape, not the search's time. The block rests on a column or two -- the edges, where rows of three cross least
(landings with an edge 2 rows over its neighbour: 33-40% on main), or one side the board's own chain left standing -- and touches only
their top panels.
THE LET-DOWN WHERE NO BREAK IS FOUND: under garbage at rest, no slab popping, where the decision's break search ran and found no break
(`answer.c` brFoundNone), the lines that walk out the columns holding up a perched block (`search/break.c` perchedDrops) are offered as
they are topped or dying. Offered on every board under garbage instead (`c4a5b532`): finish 26, fill 23 -- 97-100% of resting garbage
has some hollow under it. Measured (`3242113d`, 4794-4796): fill 28 (seed 147), finish 28 (seed 141), switching 28 (seed 143) -- 84 of
84; 0 late moves, 0 frames over, 0 divergences in each.
