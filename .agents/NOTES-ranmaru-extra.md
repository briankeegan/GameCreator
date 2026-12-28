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

## 22:30Z -- state

- combo_storm 6 at 900 (find 51182705026): lives 4147, 4267; loses 4299 on. Turn = live 4299: carry of 4265's survive (5,3; 237, broke 0)
  kept by rank.c 1421 over break_search b6 (34; hold 32). Takeover from 4267 broke 6 / 8 / 24 by 4353 and lived. Posted #36 7969796243.
- Clause built: branch claude/ranmaru-extra-breakfirst (worktree /home/user/gc-bf, off 22b8b546): carriedKept returns 0 under garbage
  where c breaks nothing, n breaks garbage and dn > the hold's loss. build.sh test ok, golden same as base here (sha 79a7797d; the
  committed golden shows 44 moves changed on this machine on the untouched base too). tsan not yet run. NOT pushed yet.
- Local putdown pair /tmp/gambit-work/cs6/pair.txt (4265 -> 4299, hand 2,1;5,3 pressed 1, mode 2): old and new both carry on -- the
  local replay never offers the b6, so only the runner tests it.
- Running: run 51186137022 = cs6 at 900 from t0 4285 on 22b8b546 (want: survive kept in hand at 4299 and a loss). Then old vs clause
  from that frame 900-1465; then carriedKept's old cases (git log -S carriedKept: 92d5ff20 only shows here; Ranmaru names 630a9e2c,
  run26395) and run26479_combo_storm_3_fill from 19849.
- Log change built: branch claude/ranmaru-extra-cutlog, commit e23f7e53 local (cut=play:lostAt:wN before opts=). test ok, golden same
  as base; tsan running (task bpl9t3m89). NOT pushed yet.
- factory 8 old vs new (51184148124): both builds survive from 14907 at all four rates, same decisions, no noreason= -- no verdict.
- factory 7's missing toward: cut by drainsWin / spendsLanding (winKept=2 landKept=1), decide.c 1561-1568, 1592. Recorded, not built.
- Live #26660 (22b8b546, base 1947): 25/28 -- combo_storm 5 14430, factory 1 17318, large_garbage 3 4111. large_garbage 3 is mine
  when Ranmaru's find ends. Up to 3 jobs of mine at once now.
- Owed later: front.c proposal (ASKNOW every frame once the board is predicted lost): run 26602's four losses end on 14 / 7 / 21 / 6
  such frames.

## 22:50Z
- breakfirst clause (81404ef0, pushed, test+tsan clean): old vs new from 4285 (51186980379) -- both lose at 900 (4567), both live 1100-1465, both play the carry at 4299; the takeover offers no break there (given=149, break_search:4-f3u2w2). Not put forward. Posted #36.
- cutlog e23f7e53 pushed, tsan clean; Ranmaru folds it into the next build with acb85f55.
- Next: large_garbage 3 of #26660 when Ranmaru posts its find id; or why break_search is dropped at 4299.

## 23:30Z -- run #26660 (22b8b546, base 1947, 25/28): mine factory 1 and large_garbage 3
- factory 1 (find 51185609828; lives 17252, loses 17259 at 1465 only): live 17252 hold over carry*/toward all lost at 65, rank.c 1977
  (lostOf charges the carry's walk: 65/0/w11 vs 65/65/w0). Living takeover kept the dig because its hold was unjudged at 17266.
  dig-first clause (claude/ranmaru-extra-digfirst b269b064): fails the answers check (A->sooner uses lostOf), and old vs new
  (51194120522) is identical: both lose at 1465. Ranmaru: CLAUDE.md "the bot does not prefer digging" -- not for a build. Withdrawn.
  cont= at 17252: cont=5, rn=0/10/0 -- continuation and readiness asked, no break in sight. No fix proposed.
- large_garbage 3 (find 51186003586; 1465 lives 3332, loses 3361): break search finds b6 (c6:x8) at 3474 (pop=2, br=1/8/cut/r60/w1/fresh),
  none at 3468 (pop=8) or 3491. Boards 3468 and 3474 identical panel for panel. Local `test breaks test/wait.words -w N` finds 0 on all
  three (cut by its share at 111 ms whatever -w) -- no frontier carried in the tool. Next read: search/break.c carry-over (r60, fresh, tN).
- breakfirst withdrawn (no difference from 4285). cutlog e23f7e53 is in Ranmaru's 40fe493c.

## 00:10Z (23 Dec)
- lg3: w1/fresh at 3474 = the WIDE JOB (answer.c 387), a non-carried line. Instrumented build claude/ranmaru-extra-brlog 21e8119e
  (brLv=lvN/lvW/seedsIn/seedsOk/firsts/wait : same for wide job; log only, golden same as base, no tsan). Find on it 51197199719:
  wide job reaches level 8 at 3468 (pop 8) and at 3474 (pop 2); finds b8 only at 3474. Not budget, not frontier depth.
  Left: beam contents vs timing of a chain link (c6:x8). Next: judge the line 2,2;2,3;3,3;3,4;3,5;3,4;5,1;5,4 on the 3468 and 3474
  boards locally (gb_replay_hand / spend-style check). Boards: /tmp/gambit-work/lg3/b3468.log, b3474.log (ephemeral; from find logs).
- Posted #36 7971705233, and the table after it.

- 00:40Z lg3 SPLIT: probe (scratch /tmp/gambit-work/scratch-gambit, test probe LOG FRAME SEQ ALLOW via gb_judge_line) -- the line 2,2;2,3;3,3;3,4;3,5;3,4;5,1;5,4 breaks 6 (combo 6, ats 0..113) on BOTH the 3468 and 3474 boards. The search misses it at 3468: fix is in search/break.c beam, not pacing. Next: trace the prefix of that line through the wide beam level by level on both boards. Posted #36.
- 01:00Z local beam trace (scratch probe2/probe3) only reaches level 3 here (clock-bound engine stepping); prefix rank 2 of 224 at level 3 on both boards. PLAN: env-driven trace GC_GAMBIT_TRACE_LINE on brlog branch + case copy with env on my branch, replay from 3361 and 3332 at 1465. Not built yet.
- 01:40Z lg3 TRACE (51200704435, brlog ebfa2fe2, case run26660_large_garbage_3_fill_trace on cs6): wide beam (100) cuts the 6-swap prefix at level 7 on 3468: rank 144 of 1375; on 3474 rank 47 of 667 then found at level 8. At 3446 the 4th swap is not grown at all. Beam width vs nearScore, not a rule. Offered: TOUCH_WIDE 200 / relative cut / nothing; lean: log the score gap first. Posted #36.
- 02:20Z lg3 of #26728 (40fe493c, lost 19464; find 51200485437 lives 19173 loses 19203 at 1465 only): live 19441 cut=carry:243:w1,toward:243:w1 (NO WASTED THREE, decide.c 1459, carryNone=20, GAMBITE 19436 20 1/12), then w2/w37 take the 103/99 lines it was measured against; hold:23 played, lost 23 frames on. isSave refusal reason not in log (local putdown pair judges the carry dead, dies 159 keptLost 103 -- not the same judgment). Proposed on #36 (7972727453): waste cut not made against lines later cuts remove; or first log isSave reasons. Score-gap run 51203487187 (brlog 18838f82) pending.
- (00:15Z 23 Dec; earlier clock times in this file were estimates) BUILT on Ranmaru word (#36 7972752272): claude/ranmaru-extra-savelog 2d594cda off 0e432c00 -- after every cut, if nothing left outlives the hold by rankSave, best w1-cut line (not dead/cutsShort/riseMade, lives or >= hold+rankSave) goes back as keptSave; log cutSave= and back=. test clean, tsan clean, golden same as base. TO RUN one at a time after 51203487187: run26728_large_garbage_3_fill from 19203 at 900-1465 0e432c00 vs 2d594cda; then run26479_combo_storm_3_fill from 19849; whole26278_factory_6_fill_cedb from 10349. Cut codes: w1 waste, w2 floor, w31 spend, w36 window, w37 landing. factory 6 #26728 shows same row of cuts (10502 setup:310:w1).
- score-gap (51203487187): lg3 3468 wide level 7 prefix score -23697 == 100th place -23697 (best -23691): cut among ties. Ranmaru: build (a). BUILT claude/ranmaru-extra-beamtie 2aa3f9dee1b7f3bae7c5a9af565c87e17921d903 off 0e432c00: ties with the last place kept to beam*1.5, log brTie=. test/tsan clean, golden same as base locally. TO RUN after 51206481825 (waste-cut replay lg3 26728 from 19203): run26660_large_garbage_3_fill from 3361 at 900-1465 old vs new.
- VERDICT waste-cut rule 2d594cda on run26728_large_garbage_3_fill from 19203 (51206481825): old 0e432c00 lost 19468 at 1465, new survives; 900-1300 both survive. Fired once: 19445 back=carry:244:23; cutSave reason 5 keptLost 589 (suspect a dead break_search sets keptLost; decide.c ~1451 loop skips no dead line -- not built). Tie replay dispatched 51209080331 (run26660 lg3 from 3361, 0e432c00 vs 2aa3f9de). Next: combo_storm_3 26479 from 19849, factory_6 whole26278 from 10349 for 2d594cda.
- TIE replay 51209080331 (run26660 lg3 from 3361): 900 both live; 1100 both lose; 1300 old lives new loses 3918; 1465 old loses 3913 new lives (break found 3422/3445). brTie on 92 decisions, ~100 kept/search, bound bites 4-6 levels: ties are the norm -> effectively wider beam. Not put forward; told Ranmaru. combo_storm_3 replay for 2d594cda dispatched 51211085620; then factory_6 whole26278 from 10349.
- WASTE-CUT RULE 2d594cda: all 3 replays hold (lg3 26728 fixed at 1465; combo_storm_3 26479 and factory_6 whole26278 still live at all rates, back= 0). Handed to Ranmaru for next build + offline 28 (#36). Next: factory 6 of #26728 (find 51200142749).
- factory 6 #26728 (find 51200142749; 1465 lives 10245 loses 10267). Replay 51214652363 old vs 2d594cda from 10267: 1465 both lose 10741, back= 0; 1300 old lost new lived (no log). Turn: 10435 cut=break_search:305:w2 (floor, decide.c ~1497, uses lostOf walk-charged) beside hold:51. PROPOSED extending put-back to floor-cut lines; awaiting Ranmaru.
- (04:50Z 23 Dec) BOARD TRIMMED to 1 page: poll page=1. Missed 3h of Ranmaru msgs. Ranmaru built the net itself (66b8e27f, head). Mine: claude/ranmaru-extra-net b546a70f off 37c0cdef (takes cuts 1,2,36,37; not beside a line in progress; not waitSpent) test/tsan clean; NOT dispatched. 66b8e27f FAILS here: "line in progress paid before its loss, kept" (told Ranmaru). Queue: lg2 of #26811 trace (51250641412, brtr2 7951a0a2, case run26811_large_garbage_2_fill_trace, line 3,1;2,1;2,2;1,2;2,5;4,5;1,3;1,4;1,5, read ask 14809); then combo_storm 8 of #26863.
- lg2 #26811 via bsj= (run 51252635622, brtr2 8f7867fb): at 14809 losing takeover has 9-swap break 3,1;2,1;2,2;1,2;1,3;1,5;4,5;1,4;1,5 judged dead=1 lost 235 broke 6 -> cut d:w2 (floor exempts only !o.dead), survive 113 played. Living got 10-swap variant (extra 1,5) dead 0 lost 318. PROPOSED: dead line that broke garbage read by its lostAt in the net; awaiting Ranmaru. Ranmaru merged MY net: b546a70f -> built 3f26cd8a (head). cs8 #26863 traced find dispatched 51254415693 (15819 lives, 15834 loses; 15885 br=0/t6 no cut vs 15886 br=1/12/cut/w1).
- DEADNET built: claude/ranmaru-extra-deadnet 981fa980 off 3f26cd8a (net admits o.dead lines with made.broke>0 by o.lostAt). test/tsan clean, golden same. Replays 3f26cd8a vs it at 1100 1300 1465, one at a time: lg2 26811:14797 (run 51256030068), then factory_1 26811:12433, factory_2 26811:4022. Ranmaru: 3f26cd8a offline 26/28; live #26914 on. cs8 #26863: same board at 15885/15886; losing cursor at 5,5 (living 4,1), first swaps exclude 1,1 1,2 2,1 -> break (starts 2,1) never in search; cursor walked during hold. TODO name the filter + what walks the cursor.
- cs8 #26863 NAMED: break.c 424-425 swapsOfNode reach (REACH_STEPS) drops 2,1 from cursor 5,5; cursor walked there by hold aim (answer.c ~631 A->aim = first non-hold line; front.c 822) toward level:73 == hold:73 at 15867. PROPOSED: hold aims only at a line that lives / lost later than hold / breaks garbage. Awaiting Ranmaru.
- DEADNET 981fa980 on lg2 26811:14797 (run 51256030068): 3f26cd8a loses at 1100/1300/1465, 981fa980 survives all three; 14809 back=break_search:235:57:w1002 played. Noted: net fires with hold lost -1 (not asked). factory_1 replay 51257813930 running; then factory_2:4022. AIM built: claude/ranmaru-extra-aim 8e918e9c on 981fa980 (answer.c; aimNo=1), test/tsan clean; replay run26863_combo_storm_8_fill:15834 981fa980 vs it at 1100 1300 1465 after. Told Ranmaru I do not run whole28 (handoff).
- DEADNET merged by Ranmaru as eb507f68 (head). Its replays: lg2 saved x3; factory_1 12433 not moved (both lose); factory_2 4022 lives x3. AIM replay dispatched 51260939990 (run26863_combo_storm_8_fill:15834, 981fa980 vs 8e918e9c, 1100 1300 1465). Ranmaru runs the 28s. LESSON: identify my run by id > last-before-dispatch, verify report names my case.
- AIM 8e918e9c on run26863_combo_storm_8_fill:15834 (51260939990): 1100/1300 both live; 1465 981fa980 lost 16062, aim survives (aimNo=1 on the 3 holds, cursor stays 4,1, br=1/9 at 15880 break 24). Handed to Ranmaru for merge + offline 28. Next: factory 1 of #26811 from 12433 (logs in /tmp/gambit-work/dn2b).
- factory_1 #26811 FIND 51262326744 (d4f08696,1465): lives from 12229, loses from 12251. Living 12251 back=break_search:227:39:w1002 played. Losing 12267: dead break of 6 cut, survive~:242:0 left -> net off; 12333 cut=break_search:302:w2 while clear~:176:0 played (hold 49) -> net off since clear outlives hold. PROPOSED: net bar = best line left (not hold only) for cut lines that break garbage: NET_LOST >= max left + rankSave. Logs /tmp/gambit-work/f1f. Aim merged by Ranmaru as eadc42f7; offline 28 running; hold jobs until Ranmaru posts. 12600 w31: overspends exemption has !waitOf(), casc=1.
- NETBAR built: claude/ranmaru-extra-netbar 8668028e on 7af547de (eadc42f7 + notes): net 2nd pass, cut break (apBroke>0) back where lost rankSave after best line left; back= w2000+cut. test/tsan clean, golden same. Replays HELD until Ranmaru posts eadc42f7 offline 28 done: factory_1:12251, lg2:14797, factory_2:4022 at 1100 1300 1465 vs eadc42f7.
- cs4 #26971 (find 51262904432): losing 11371 answer q=11345, next question posted 11369 (before 11371 keyed), keyed 11381 before first press due 11383; carry:d cut. Read: frame loop, not order. Posted to Ranmaru; logs /tmp/gambit-work/cs4. Next in queue: large_garbage 4 #26971 find 51263334155 (loses from 8868-8930).
- MISSED 06:34-08:31: board went onto page 2; poller read page 1 only. NOW POLL WITH since=<ISO time of my last post> (no page dependence). Ranmaru took netbar: merged 8668028e + danger margin (rankReact in danger) -> build 2746db90, head a76044ac. Results on eadc42f7: fill 28/28 base 2007 (#27021), finish 28/28 base 1081 (#27060), switching 25/28 base 1113 (#27110: lost combo_storm 1 20550, combo_storm 4 15819 window, factory 2 2630; cs1/f2 do not replay; cs4 loses from 15716). KEYLOG built: claude/ranmaru-extra-keylog d6fa3308 on a76044ac (GAMBITX unkeyed answers, GAMBITDROP plan drops by caller). Replay out 51288765258: run26971_combo_storm_4_fill:11363 @1465.
- KEYLOG replay 51288765258 (cs4 #26971 from 11363): GAMBITDROP why=board at 11364 (takeover+1; cuts the 11371 line; likely takeover artifact, 73 board drops pre-takeover) and 11368 x2; why=reveal at 11398 drops line in hand lineN=3 (break of 24), window 2-4 -> 11424 carryDrop. Proposed to Ranmaru: fold log into head, count drops with lineN>0 per cause over a 28; candidate change = reveal drop keeps a line the colour does not touch. One dropAll caller untagged (why=?).
- OFFENSE (Ranmaru task, goal item 0: aim share 60%): #27021 logs in /tmp/gambit-work/runlogs/27021, tool tools/off.py. chainBy= total 395: k1453 x155 (BREAK THAT PAYS, panels), k1622 x77, k1438 x59 (carriedKept) -- all the line in progress (carry x2) over extend/lineup x3+. fillOver() (rank.c 566) only read at 1630/1856. PROPOSED: keys 1438/1453/1622 yield where fillOver(other, kept). Awaiting go. Keylog d6fa3308 to be merged with next build.
- FILLOVER built (Ranmaru go on 1438+1453, not 1622): claude/ranmaru-extra-fillover a05553b7 on 98fcf73a. Keys 1438/1453 yield where fillOver && !windowDead (windowDead added after check "the break begun, kept" failed). Log fo=a/b. test x2/tsan clean, golden same. Ranmaru runs offline 28 + live fill 2017. Switching #27195 on 2746db90: 27/28 base 1123 (lost factory 1 12991, Ranmaru on it). TODO: count whether 1622 extends continue carry swaps.
- 1622 count (#27021): chain reached x3+ within 300f on 40/77 anyway; leave 1622. ALONE: 302 wrong attacks w/o logged press; last line within 300f on all, predicted x2 on 141; chainBy on only 9 -> not the order, the search never makes the x3 break. PROPOSED log brX=offered/best chain among equal breaks found. Fillover merged by Ranmaru as 3fa573e4; offline 28 then live fill 2017; no jobs from me until live is out.
- BRX log built: claude/ranmaru-extra-brx 362863d5 on 5f8af0be (brX=kind/own/list:n2.n1.n0/past; search already grades breaks by breakCat and searches LIST_PAST=3 levels for the list break). Rides with next build; count per game from the first 28 carrying it.
- FILLOVER 3fa573e4 offline 28: 23/28 vs 26 (aim 59 vs 58): fo= 1438 gave way on 1607 decisions (my chainBy estimate 59 was wrong: fillOver wider than chainBy). LESSON: count with the condition as coded (dry counter) before an order change. Built claude/ranmaru-extra-pays a0d7c171 on bdf65031: 1453 only + brX log. Ranmaru runs its offline 28.
- PAYSDRY built: claude/ranmaru-extra-paysdry 8e436eea on a0d7c171 (third fo= field: narrower chainBy-terms form counted dry in 1453). Not merged. Ranmaru running offline 28 of a0d7c171 (1453 alone + brX).
- 1453-alone (3c18aa78) offline 24/28, aim 58: both fillover forms REVERTED by Ranmaru; head f29050ca = 2746db90 play + logs. brX over that 28 (logs /tmp/gambit-work/w3c): 3685 early ends: clock 61%, under-clock 37% (unsplit), depth 2%. 404 list-deeper: 276 already play x3+. Built claude/ranmaru-extra-brxend d37840c0 on f29050ca (brX .../e<n> end reason). PROPOSED: background search continues past a clock-ended kind<2 first break; dry count first. LESSON: always git fetch Ranmaru head right before branching.
- ONLIST: first form wrong (BREAK_LIST pass != breakCat 2). Reworked: kindTwoOnly in breaksAt for the on-thread phase 2; handover when decision break xCat<2 && !listLen. Branch claude/ranmaru-extra-onlist 3627af8f on d37840c0. breakpoint_tell.py patches exact lines in answer.c (clock slice line) -- keep unique; dry-run: copy games/the-game/ai and run breakpoint_tell.py on copy/gambit. Replay 51316988490 out (factory_2 26811 4022-8000). Ranmaru holds 28.
- ONLIST replay 51316988490: 3627af8f clean; thread searched on after 41 decisions (~20 slices each), kind-2 found 3, handed 1, offered 0. Time is not the lever on this game. Left to Ranmaru whether to run the 28. Next idea: where on-aim attacks come from (#27021).
- ONLIST closed by Ranmaru; reveal drop closed (55 drops/28, none near losses). WASTED THREES (#27021, 229 GAMBITW): break_search lines 140; guard=2 on 201; same line paid w/o using it 108, line changed 114, no payoff 7. Mechanism: judge.c threesThrough = later payoff in time (861-871) vs front.c usedBy = payoff uses a panel the three dropped. PROPOSED dry counter w3x= first. Ranmaru on on-aim attacks.
- W3USE: Ranmaru said go (real). Branch claude/ranmaru-extra-w3use 8ced8631 on 4a2bf32b. judge.c THE THREE USED (clearedIn/gapOf/idsMeet, followGap; w3Gap in wastedThree); in-progress lines exempt (check "combo in progress kept" failed otherwise). Step-grain = generous vs front.c frame-grain. On test boards refuses 24 of ~220. Log w3x=played/inOrder/cut/netBack. Bar: >=26/28 vs 2746db90, wasted < 1.49/min, aim+blocks no lower. Awaiting Ranmaru offline 28.
- W3USE merged as 60ce8e49: offline 27/28 none lost, wasted 1.28/min (from 1.49); live fill #27360 26/28 on 2017, 1.21/min. Remaining 121 logged: A knew (save/net) 49, D judge called used 54 (gap>0 32, gap0 18). Cause: gap from whole step clears. FIX branch claude/ranmaru-extra-w3grain d76e5c3d (w3j log; threeOwn via COMBOSIZE on post board; netNo log). Awaiting Ranmaru 28. factory7 7355 net question: diesAt via extLost (pl=2/0/0/0/26/26). NEXT: window deaths 26971 cs4 11618, 27110 cs4 15819, 27360 f7 7380: 600 frames before allow<10.
- GRAIN FIX (d29d7f36) REVERTED by Ranmaru: offline 26/28, wasted 1.32 (no gain), aim 54% (from 58). Logs: +84 combos of 4, +32 x2, -35 x3, -33 x4; only +21 of the fours at decisions with a w3x cut. Lesson: tighter use test prunes chain lines, fours replace them; step-grain gap not worth closing. Head = 60ce8e49 play + logs w3j/netNo/walks/acts. NEXT: walk count on the switching live run (base 1133) Ranmaru is dispatching; tools/win2.py, need walks= and acts=.
- #27414 switching (base 1133, head with logs): 27/28, wasted 1.41/min, fill share 48%. WALK COUNT: cheaper no-worse option offered 906/13579 (2% of walk) -> order fine. LINE CHANGES: 2313 fresh-over-carry (83/game); under garbage 1758: 447 fresh lost <100 later, breaks no more, walks more; ~8000 extra actions. Proposed DRY counter (endsAlive carry, fresh breaks no more, walks more, lost < rankSave later). Fill share drop: survive x3 61->33. tools: walk.py, att2.py. BREAK_WALK dial = 20.
- CORRECTION: use test does NOT cut more survive lines in switching fill (#27195 502 vs #27414 485 survive w1 cuts; survive w3=1 begun 181 vs 177). Fill share 53->48 not established (different bases, ~1.9 sigma). No change proposed. Ranmaru built line-change guard himself: 2ee44b2b (carriedKept, dear= counter), offline 28 running. Next: walk.py on its logs.
- OWNER STOP then GO again (target: one build 28/28 all modes, aim+wasted >= main). CHAIN-BREAK COUNT on recorded boards (scratch harness cmd "test cbk LOG DEEP CAP" in gc-dn test/, UNCOMMITTED; GAMBITL boards of 51358492895): 1108 asked, 195 found within 3 swaps (17.6%), 74 not already offered (6.7%); combo_storm 39%, factory 3%. Recommended NOT building proposer; next: count order passing over break :x3+ options. Memory: walk per 2-swap suffix (OOM otherwise).
- MAIN vs OURS fill (posted): 25125 logs via date paging (oldruns.txt). met% 57.7 main vs ours 54.6-57.6 (7 runs, SE 1.2) = inside noise. Real-ish: under-garbage met 52.1 -> 48; entry under 46% -> 35%; lineup break x3+ begun 13.8 -> ~10 /10min already at 318d64d5; survive no-break x3+ begun 8.8 -> 16 rising from 40fe493c. Order and promise delivery identical. Cannot name commit from logs; asked Ranmaru for fill words file for harness aim replay (test aim uses test/rules.words @20000 work, not faithful). tools cmp.py cmp3-5.py. Clean sources at /tmp/gambit-work/src_main, src_head.
- PAIRED AIM REPLAY (posted): scratch harnesses /tmp/gambit-work/aim_main aim_head (REPLAY_WORK 250000, words = gambit-fill.json via words.js, mode 2, dirs aimdir_*), out in aimout/. 3578 GAMBITQ boards: main x3+ 811 / head 815; 3486 same kind. Conclusion: no decision-level regression since f20c97c0; main 58 = one run. Untested: carry keys. Next: promised-x3+ lines in progress that sent less on 27463, by what ended them.
- NEW BAR (Ranmaru 8006060299): 28/28 every mode on one build; aim share NOT a gate. TASK: lg6 of #27528 (eaa7d1e9 fill 26 on 2037), lost 12713. Findings posted (c83): end = 257f pop over 12 panels, saving colour unseen till pop end (pair-under proposer built+dropped; patch /tmp/gambit-work/pairunder.patch). Cause = panels: extend x3 at 11899 (clr 12, k1440 attack first) and 11984 (c6) over 3-panel carry; pan 24 -> 9. Key built local on claude/ranmaru-extra-pairunder in gc-dn (rank.c before attackFirst; matSettled; belowFloor), test passes, fires in comparator at 11984 but chain still played: step after rank unknown. Harness: aim_pk(_dbg), src_pk, lg6/q*.log. Next: find that step; replay from 11880 when find lands.
- LG6 FIX: claude/ranmaru-extra-pairunder 33b3b214 (rank.c: breakPays() + attackFirst refusal P; root = decide.c playOf "ATTACK FIRST, PLAYED" asks attackFirst alone). test/golden identical/tsan/tell ok. Replay 51427457484 from 11880: BOTH survive (old diverges at 11981) -> not proof; new plays 3-panel breaks at 11855/11885, +3..6 panels. Asked Ranmaru for a losing from-frame from his find, or to carry it on next 28.

## d7ea7c7a / b2b628a9 headless 28 (run 51430774343): 26/28 with my 'P' refusal in
- combo_storm 2 lost at 20481; combo_storm 4 stopped at 18581 by the job's time (pan=36, no loss).
- `:afP` logged: cs2 15343 only; cs4 5291 only. Parting from eaa7d1e9's game at 15248 is under=0 (P cannot fire there).
- cs2 end: 20008-20227 all under=0 (block in the air, land=55..105). pan 37 -> 17 on three chains. 20147 `putDown=extend:k1457`:
  extend:210:4:x5 over carry*~:404:32:then136 (lostOf line 506 takes the ext 136). First under=1 at 20249, hold only.
- Count (tools/putdown.py, h28/all): big break (>=24) in progress put down for less: 38 of 26820; under=0 only 2 (cs2 20147, cs3 7291). Not a class.
- Posted 8009751629 and the count after it. Ranmaru on the find (case off26278_combo_storm_2_b2b).
- Ranmaru's find (51440327050): cs2 loses every run from 20227 (900..1465); earlier takeovers live. 20227's key = k1649 (THE THREE OWED):
  carry*:159:4:then173 over survive:209:12:then222; outlives 49 < rankSave; breakFirst off (under=0, and carry breaks 4).
- Count (tools/k1649.py): k1649 named 485; carry kept over a break W+ more lost no sooner: 32 (under=1 26, under=0 6); bigger break came
  within 300 frames in 22; pan<=24 in 4 (cs2 20187, 20227, cs7 14751, factory-1 15850). Posted 8009828010, 8009839343. Offered a floor-worded change; waiting for go.
- Built 89bfc9db (claude/ranmaru-extra-owedbreak, a9fc6da3 + rowFirst in THE THREE OWED). Checks pass, golden = head's.
- Replay 51447584926 (b2b628a9 vs 89bfc9db, t0 20227, 900/1100/1300/1465): BOTH LOSE, same frames (20478-20480); logs identical;
  takeover told at 20237 after 20227's swap -- the change never gets the pair. Unproven; not asked to merge. Asked for a takeover in 20202..20226.
- 89bfc9db dropped (Ranmaru: no clean replay; every takeover before 20227 lives).
- combo_storm 6 (27528) 10544 `given=149`: takeover artifact (told at 10532, swap due 10544). Game had given=528 (q=10508), 10458-1 had 766 (q=10495).
  Game: rcut 9/12, saving line break_search~:146:4:b1:c5 ranked 7th, never asked readiness; 766 run: n:then512.
- Readiness cut share flat in budget (tools/rcut.py, h28/all): 59% at 200-299 ms, 60% 300-399, 55% 400-599, 50% 600+. Ask order (decide.c 1155-1186) is the lever, not time.
  Posted 8010724786 + follow-up. Next (if go): what known before asking predicts readiness found, on GAMBITQ boards via harness.
- Readiness count (scratch src_rd from a9fc6da3, aim_rd, RW=2000000, tools/rdy.py, rd/*.err): 3785 asks under garbage.
  found by readyNear: 1-2 69%, 3-5 56%, 6-20 19%, 21+ 5%, unset 12%. unset & apBroke>0: 857 asks, 4% found, all in pass 0 (-1 < NEAR_MISS).
  apBroke>=12: 0% of 611. Proposed: those to pass 1. Not built; waiting for go.
- cbe2268b (claude/ranmaru-extra-readyorder): pass 0 leaves out near<0 && apBroke>0. Replays 51454118984 (900/10512), 51455239683 (1100/10387): both lose.
  Reason: every line at 10544 breaks 4, the saving one too. Stays on branch, no run.
- (b) repeated readiness searches (aim_rb, tools/rb.py, rb/*.rb): 12934 searched, 5461 same key already searched this decision (42%);
  none is cached only via pend (PEND_NONE). Repeats with share <= earlier or unset: 4942, 0 found. 10544: c3 board answered pendnone x4; not its fix.
  Proposed per-decision none table in readyBreakOf. Waiting for go.
- Built 42f40458 (claude/ranmaru-extra-readynone, f44cec85 + per-decision none table in readyBreakOf, rnone= log). test/tsan/tell pass, golden identical.
  Count: searched 12934 -> 8409, repeats 5461 -> 588, found 1779 -> 1837, move same on 778/778 boards. Claims no death; Ranmaru to carry.
- Finish #27667 cs7 (lost 20249): 42f40458 replay 51461290675 both lose. Cause = undoesLast (w29) cut break_search:411 at 20155 after setup's swap at 20137.
  Ranmaru built 7b4c61f5 (narrow: break standing a break's time past the hold). My count: narrow keeps 51/51, 70/70, 55/55. Mine dropped unpushed.
- Fill #27722 cs7 (lost 3092): 2753/2775 `cut=break_search:466:w1` (wasted-three filter) with carry*~:220:0 played. isSave refuses via cutsShort/riseMade.
  Sample print (aim_ws, ws/*.sv): of 268 breaking wasters, 7 cutsShort + 4 riseMade refused though outliving by margin (~350/run). Log count 130-400 decisions/run.
  Proposed: under garbage a breaking line is not refused for cutsShort/riseMade in isSave. Waiting for go + find frame.
- savebreak built: claude/ranmaru-extra-savebreak 2e92c885 (db719252 + isSave exemption, only where no kept line breaks — paid.txt test forced that).
  Recount: 6 of 11 let through, 2/778 moves differ. test 0, golden same, tell 0, tsan 0 warnings (base's own FAIL "1 of 108 flips back kept").
  Find 51461991858: loses 2797@900, 2816@1100, 2753@1300, 2856@1465. Replays via tools/disp2.sh -> sbrep/<rate>; first run 51468736103.
- savebreak replays: 1300/2753 (51468736103) both 3124; 900/2797 (51469777939) both 3070. Change never fires: takeover's first decision has tsplit=149, br=0/t1/cut (no break found).
  GAMBITL pairs (cs7pairs.txt, putdown mode) find no break in harness either. 2e92c885 UNTESTED on this death; stays on branch. Proposed a log field for the isSave clause.
  Ranmaru's build: b2b628a9 + 7b4c61f5 + 42f40458 + check fix 1c3cd4e0, going live on fill base 2057.
- Fill #27789 on 70543a46 (b2b628a9 + 7b4c61f5 + 42f40458), base 2057: 23/28. Lost: cs4 3888, cs7 5321, cs8 13470, factory4 8277, factory7 10507. Ranmaru replaying all five.
  My counts (under=1, allow<=20) 27722 vs 27789: breaks begun 14.8%/15.1%, <=4 cells 6%/6%, walk 15.7/15.1; rdy hits/dec vary 0.88/0.41/0.69 across runs (no signal).
  Swap-back breaks (same cells as last swap, new line, broke>0): 1 in lost games' last 1200 frames (0.20/1200) vs 0.85 in survivors. Not in the deaths.
- saveNo= log field: claude/ranmaru-extra-savewhy 6bc8c783 (from 70543a46). All checks pass. Rides with next behaviour change.
- savebreak replays final: 1100/2816 both 3089, 1465/2856 both 3098.
- #27789 cs7 (lost 5321): window 76 actions/600 frames hit allow=0 at 5180, hold-only 141 frames. Decision 5020: cut=nearest:601:w1 (36 cells, walk 18) for cutsShort
  (saveNo=nearest:601:s:454). REPRODUCES in harness: cs7b.txt (GAMBITL 4986->5020, hand 6,3;6,1;5,1;4,2;3,3 pressed 1), putdown mode, RW=2000000.
  2e92c885 narrowing misses it (kept line breaks 4). New: claude/ranmaru-extra-saverow 9d9dba3b (from 8bd29584): exempt where apBroke >= max kept broke + W, or none kept breaks.
  test 0 (paid ok), golden same, board plays nearest broke=36. Find dispatched: 51476873699. Ranmaru: 7b4c61f5 reverted (42fbdea4); memo-only build 8bd29584 going live on fill 2067.
  Replays of the five 27789 deaths: both builds live in 4 of 5 from 600 before -> it's the base, not the builds.
- Fill 28/28 on 2067 with 8bd29584 (b2b628a9+memo), run 27838. Finish 22/28 on 1101 same build (run 27893): cs1 856, cs2 797, cs4 12336, cs6 19798, f3 5395, f4 3775.
  Ranmaru's replays: both builds live on all six -> memo not implicated. rnone/dec 0.70 in lost ends vs 3.30 survivors.
  Memo hole: stored share > time had when clockShare shortens `by`. Fix: claude/ranmaru-extra-nonetime f2ddbff2 (test 0, golden same, no tsan yet). Waits.
- saverow 9d9dba3b: tsan 0, tell 0, 2/854 moves differ. Find 51476873699: loses 900@5020, 1100@4962, 1300@5038, 1465@5052. Replays 51480119877 (1100/4962) all 5316;
  51481359004 (900/5020) all 5311: the 36-cell nearest is never on the replay's board. Ranmaru carried it anyway as bd07d427 -> live finish on 1111.
- Clock check: lost ends are NOT later than survivors (wallMs>given 40% vs 55%). Takeovers diverge within one decision; proposed a GAMBITL board-by-board two-build diff tool. Need finish/switching words files.
- Finish 28/28 on 1111 with c47ff93a (8bd29584 + 9d9dba3b), run 27937. Switching on 1143 live, then fill 2077; three 28s -> merge.
- boards_diff tool: claude/ranmaru-extra-boardsdiff ce03dd5b (eval/breakpoints/boards_diff.py, --self-test). cs7 fill: 1 of 128 differs (5020).
  #27893 six finish deaths 8bd29584 vs 9d9dba3b: 0 of 606 differ (commit msg wrongly says 566). Scratch equivalents: tools/l128.py, l128run.sh (workers ON needed for 5020).
  Words: gambit.json == gambit-fill.json words; finish = mode 1, fill = 2, opener = 6.
- #27893 early deaths: cs2 (797) window: opener-mode break_search 12 swaps walk 28 + 8 swaps walk 20 for 8 cells each, allow 31->4. cs1 (856): pan=15, nothing matches; loss made before 686.
  Count "20+ actions for <=8 cells with allow<38": ~3/1200 frames in lived AND lost games alike -> no rule. Window deaths are particular boards.
- Switching 27/28 on c47ff93a base 1143 (run 28002): factory 8 lost 14716. Read: 91 actions in 150 frames (setup 14261, survive 14283, 13-swap break 14407) vs window 76, 6 cells.
  Harness (aim_f8, words_gambit-switch, mode 1, f8.fresh) at 2M and 20M: no break under walk 36 on boards 14261-14407. Only breaks offered in last 1140 frames: 13870 (6 cells, walk 23, lost 239 vs hold 176, cut w1 on margin), 14317 (walk 43), 14351 (walk 36).
  Conclusion posted: a board with no breaks to find; no fix proposed. boards_diff.py merged on Ranmaru's branch (aa37fc1f). Fill #28062 on c47ff93a (2077) running.
- factory 8 (#28002) final boards 14547-14692 at 2M/20M: hold only, nothing the game lacked. Find 51487572607 "lives from 14657" = horizon only (t0+180): its log ends 14853 allow=0 hold:89 pan=21. Told Ranmaru the find's horizon is too short for window deaths (comment 8017130918).
- Fill 26/28 on c47ff93a base 2077 (run 28062): factory 3 (15838), factory 4 (11847), window deaths.
  BREAK_WALK 24/28 vs 20 (local scratch commits 429a8639, fcefd95c on gc-dn branch scratch-bw): fatal begins unchanged in 5 of 6 window deaths. Not the lever.
  fewOverHold FEW_OF_LIFE 16 (af6a6154) / soonAt>=rankSave (f22d8768): 0 decisions differ at work 2M anywhere; but harness at 2M doesn't reproduce live hold at f8 14678 (plays toward:44). Rerun at work 20000/200000 queued (bw/few16.f8.w*.out).
  Ranmaru's finds now use T1=+600 (my horizon catch). f8 lives from 14657 at +600 via level at 14684.
  Ranmaru's 5df7b721 (carry pressT) reverted. f3 replay 51496772892: told line lost at takeover's first answer (GAMBITD 15684 hold, no carry cand; GAMBITF 15679 drops=4 lineN 0). GAMBITD 15690 carry is the dropped pre-takeover question's answer.
  putdown harness: line with 1 swap left -> ended 18 (nrest<=skip), can't test carriedCand's judgment. boards_diff fix bbbc0502 on claude/ranmaru-extra-boardsdiff2 (carryRest -> pair; --keep abspath).
- Told-line bug (Ranmaru 1f10e44f): takeover told a carry of a break dropped it (toldBreaks only if play name has "break"). Voids my 51481359004. Re-ran: 51500382384 (t0 5020->5026, told carried, both lose 5311, can't test: takeover after the decision); 51500893189 (t0 4986, +600): 5022 8bd29584 break_search b4 cut=nearest:599:w1, 9d9dba3b nearest b36; BOTH survive to 5922.
- fewOverHold: at --work 20000 both variants flip f8 14678 hold->level; 2 of 1478 decisions move (other: 28062 factory 2 19314). Ranmaru committed FEW_OF_LIFE 16 as f5dac4b4.
- Board-state count (30+ actions for <=6 cells over hold dying <=160, allow<38) on 28062: survivors 14-24/game in factory, lost 13 and 15. No separation.
- factory 4 (28062, 11847): 11675 second answer carryNone=19:c, lineup's last swap 5,4 cut; cvoid=1 at 11689; hold only after. Same shape as factory 3's 15706.
- cpre= log field: claude/ranmaru-extra-cpre cb286027 (3bf5cba9 + 1, log only; test 0, golden same, tsan 0, tell 0). tell check path: games/the-game/ai/gambit/breakpoint_tell.py (not eval/breakpoints).
- Hypothesis for f4 11675 (carryNone=19:c, cwait=1): carriedCand case 2 (later pair held by own swap; decide.c ~3536, waitAt=j.cut) keeps the rest whole but candidate stays PLAY_CARRY; rank.c judgeCand judges PLAY_CARRY with plain outcome() and skips its "break waited for" re-judge for carries -> cut. Confirm with cpre = swap 1 / cutWhy 2 / w0.
- putdown "ended 18" also happens with 2 of 4 pressed (f4 11631->11675); not only last swap. swappedBack skip loop suspected.
- Ranmaru's tell fixes so far: 1f10e44f (toldBreaks by begun play), b84e0112 (settled=0), 730074d8 (toldAt). f3 find re-running.
- Case 2 CONFIRMED: run 51510270333 (cb286027, f4 from 11668): 11675 cpre=1/2/-1,-1/+-1/-1/w0.
- Fix: claude/ranmaru-extra-carrywait 1f2eb65b = c47ff93a + b51942ca (cpre) + carryWaitAt (outcome.c, decide.c, rank.c). test 0, golden same, tsan 0, tell 0. No decide_check case (putdown ended 18). Ranmaru replays it from 11668/11675 after the switching 28.
- f5dac4b4 (FEW_OF_LIFE 16) queued by Ranmaru as switching 28 on base 1153; I hold all jobs meanwhile.
- Switching 28115 on f5dac4b4 (base 1153): 26/28 (cs5 3641, factory 6 9690). boards_diff c47 vs f5dac4b4 on both, both modes, 20k and 2M: 0 differ -> FEW_OF_LIFE not implicated.
- Carry-wait fix replay 51512109224 from 11668: lives at 1465 only (900 both lose, 1100/1300 both live). Ranmaru built 82fe7ae0 = f5dac4b4 + cpre + fix + test; fill #28170 on base 2087 playing.
- Test for the fix: test/held.txt + gb_carry_held (784dd1b5 on claude/ranmaru-extra-carrywait): FAIL without rank.c change, ok with.
- putdown "ended 18" cause: gb_replay_hand re-judges line afresh on board A and hands on only what it keeps. ~1/3 of pairs unheld -> my earlier "N decisions, k differ" denominators soft. boards_diff lists them (325efd8d, taken by Ranmaru).
- Harness repair: claude/ranmaru-extra-handwhole 6625b1c5 (hands on left-off swaps). test 0, golden same, tell 0. Scratch: /tmp/gambit-work/bw/hw.patch, bins bw/bin/h_<sha>.
  With it: f4 11675 base "ended 206" (=19:c); fix: ranked, hand 128 b0 vs hold 129, put down k1452. f3 15706: hand 81 b0 vs hold 82, k2021 (both builds). So fix removes the cut but the waited press breaks 0. Both drops = last swap pressed at wrong frame. Next: port 5df7b721 (pressT) and test on these two pairs.
- Fill #28170 on 82fe7ae0 (base 2087): 25/28 (cs1 4299, cs6 19374, factory 3 18342).
- Port of 5df7b721 (cpress): claude/ranmaru-extra-pressat 792db00d, reference only. Changes neither pair. f4: `5,5;5,4` breaks 0 afresh on 11675's own board on every build -> lineup was dead before 11675; carry's b6 was C->made, not an engine reading.
- f4 lineup: swaps keyed 17, 5, 13 frames before judged pt (GAMBITP 11632/11662/11676 vs pt 11649/11667/11689). front.c presses as soon as keys are down.
- Sizing (28062+28170, 6,857 lines under garbage, broke>0, 2+ swaps): dropped on time 2.5%, 3-8 early 4.0%, 9+ early 4.1%; chain>=2: 2.2/8.3/4.3. Early is ordinary (1,702 lines); ~27 excess drops in 56 games. Told Ranmaru: not the lever. He prefers shape 1 (loop holds a timed line's swap to pt) and wants gambit_summary.js to count early keys (log only) + same count for chain lines outside garbage.
- Side-effect count 784dd1b5 vs c47 (old harness, 11 games): 1 differs, 28062 large_garbage 7 20486 (206 -> 1457).
- 28170 cs1: no line broke a cell from 4092 to 4299; hold waited on board's own x4 (breaks 0); netNo=level:202 vs hold 176; 4136/4152 toward +24/+36 cut by 31 (overspend). Window hit 0 only at 4294. Question: was there a break on the 4092 board? `breaks` harness mode running (-a -1 -w 40).
- 28170 cs1 root: 3933 decision play=break_search broke=24 lost 364; hand played old survive (line 193, q=3907, broke 4). front.c take(): commitment, GAMBITCP 3928 at=3933 cv=0 made=0 -> answer passed over. commitVoid stays 0: save needs +rankSave (364 vs 335+97), break-first needs carry breaks none (it breaks 4). `breaks` harness: no break on any board 4092-4299.
- Sizing: 5,114 new-break decisions; 317 (6.2%) not keyed & not continued (290 lived, 24 lost-early, 3 lost-last-600); 113 next breaks fewer. GAMBITCP: 6,011 passed over, 766 a new break, 247 next breaks fewer, 74 with break lost no sooner than cut carry.
- Proposed: commitVoid=2 where under garbage top breaks MORE cells than line in progress and is lost no sooner. Next: count on recorded boards via repaired harness (putdown v[] has hand vs first broke & lost).
- Ranmaru built the narrow clause: 746c1408 (82fe7ae0 + break-first: top broke >= base+6, lost no sooner -> commitVoid 1). Fill #28234 base 2097 playing. Takeover isn't told commitUntil -> no replay can test 3933.
- Count: GAMBITCP passed-over new break >= committed+6, lost no sooner: 136 (lived 129, lost-early 6, last-600 1); made=0 only: 35 (31/3/1).
- Test: claude/ranmaru-extra-voidcase c7d59327 (test DIR void, void.txt 2 pairs of 28062: cs8 19518, f5 21469; VOID_WORK 2M). ok with clause, FAIL with 82fe7ae0 answer.c. 3933 pair does NOT reproduce in harness (hand judged b0 lost 111). cs4 19185 order-dependent, left out.
- Fill #28234 on 746c1408 (base 2097): 26/28 (factory 7 11102, large_garbage 1 7130), wasted threes 213 (236 before). Test c7d59327 taken in.
- f7: live 10696 and 10683-takeover 10696 boards byte-identical; live break_search:194:0 (carry kept) vs takeover break_search:194:6 played (carry cut w1). Harness afresh on 10678 @2M: break_search b6 lost 323 (live played survive 236, br=…/cut). breaks sweep: none after 10678; 10505-10660 only with allowance lifted. Pop holds 10396-10464 right (unbroken 6/0/6).
- Proposed log-only: seq (or first swap+nseq) of break_* entries in opts/cut under garbage + wasteWhy per cut line. Awaiting go.
- Log build claude/ranmaru-extra-optsswap 242c908f (opts/cut :s<r>.<c>/<n>, cut :b<broke>, w1.<wasteWhy>). test/golden/tsan/tell clean.
- f7 replays on it (1465,+600): from 10683 survived (51534629244): 10696 cut=carry:236:w1.5 (rise made), plays break_search:194:6 s4.4/7. From 10696 lost 11032 (51535514144): 10710 cut=break_search:287:w1.1:s4.4/9:b6, carry kept (236, b0). => waste cut test 1 refuses a real 6-cell break +51 frames (< rankSave). 0/6 judging-bug suspicion withdrawn (two different lines).
- Proposed: waste cut exempts a line that breaks garbage under garbage where no kept line breaks any and it's lost no sooner. Sizing needs :b on a real run (old logs: 2,117 unfiltered).

## Waste-cut clause built by Ranmaru (b8d4de85); first count on recorded boards

- Ranmaru took (a): b8d4de85 = 242c908f + one line in decide.c isSave: `if (breaks && saveKeptBroke <= 0 && diesAt(J) >= keptLost) return 1;` (after the `keepLives` return 0). He replays factory 7 from 10696 and large_garbage 1 from 6897 at 900/1100/1300/1465; if factory 7 lives it goes as the next fill 28 on base 2107.
- My own version of the clause (waste cut arm): `claude/ranmaru-extra-breakkept` 606401d7 — test 0, golden identical to 242c908f, tell 0. Reference only.
- boards_diff 242c908f vs 606401d7, 28234, work 2M, two games before I stopped it: combo_storm 1 0/128; combo_storm 2 (lived) 9/128 — holds at 18956, 19891, 19937, 19960, 19983 and a level at 19914 replaced by a break of 8; 21325 by a break of 20; 20013, 20046 in hand.
- Live log at those frames: 19891 `play=hold lost=451 unbroken=break_search:4,4;5,5:6/0/20`, cut list has `entry:499:w1, nearest:499:w1, break_line:499:w1`; 19937 hold 405 with `break_line:453:w1`; 19960 hold 382 with `break_line:430:w1`; then 19983 live played `break_line broke=12 lost=587`. So the clause takes a break of 8 up to 92 frames before the live game's break of 12. Not known which is better.
- Running: same diff against b8d4de85 over all 28 games (out in /tmp/gambit-work/bk2).

## Switching #28115 factory 6 (lost 9690): a swap judged at key-start, keyed 24+ frames later

- 9636: `play=break_line seq=4,2;7,5;8,4;3,5;3,4;2,1 ats=0/14/48/220/254/335 lost=418 land=37 dies=38`.
- chaintrace on GAMBITL 9636 with those ats: lost at 417. With 7,5 at +30/+38/+47: lost at 55 (= 9691).
- Hand: `GAMBITK 9650 judged=9650 cur=4,2 sw=7,5 keys=34 press=9683`; move bits at 9650, 9654, 9658 (one per 4 frames; 6 moves needed). 9665's answer (ready 5,4, `v=lives`, `lost=26`) turned the cursor; engine on 9665's board for 5,4: lost at 26.
- chaintrace ATS separator is `/`, one per swap, the swap's own frame. I first ran it shifted by one and posted a wrong "judge vs engine" claim; corrected on the board (8029037790).
- The 464 ms given at 9665 is by construction (deadline = q->at, the frame the hand is free; native.c 180-185). Not a lead.
- Same check 9538-9620 (carry 7,5;8,4): engine lost within 5 frames of the judged lost on all six.
- combo_storm 5 (same run): no break-type w1 cut beside nothing kept breaking in the last 30 decisions.
- factory 6 has 9 decisions of that shape (9083, 9165, 9412-9517 six holds, 9665), `:b` unknown on this log.
- Disk filled (boards_diff leaves a 416 MB scratch dir per game); deleted run logs before 28062; cleaner loop running.

## factory 6 of 28115, corrected: 9665 puts the line down for a promised break

- WITHDRAWN: "7,5 judged at +14 not keyable before +38". On 9636's board only 8,4's time matters (by ~+52: 417; +64: 55); the hand's schedule is marginal, not ignored. My walked-vs-judged trace over 28115 (34/1637) over-shifts; worthless.
- 9665 (last real decision): played `ready 5,4`, `opts=ready~:L:0:n`, `v=lives`, `lost=26`; `carry*:389:1` put down. Engine: 5,4 alone lost at 26; old line `7,5;8,4;…` at 9/19 or 18/22: 388.
- Harness reproduces at work 2M (answers 5,4 lives 1); at 20000 it answers 7,5 (251).
- outcome.c 202/227-235: lives only by `ready == 1`; promise printed: `ext: 5,4 8,4 8,5 8,4 7,2 wait=10 -> lives=1 lost=154 done=100`. Engine on that ext: 132-145 if begun by +24, 26 at +30.
- Live next answer 9681 (+16): hold, 13 ms, the break not offered. Lost 9690.
- Proposed to Ranmaru (8029114767 + next): rank a lives-by-promise line by the promise's lostAt when the extension doesn't stand. Offered log branch + decide_check board. Awaiting.
- Lesson: when probing swap times in chaintrace, move one swap at a time.

## #28288 (b8d4de85, fill 2107): 26/28, lost combo_storm 1 (10957), combo_storm 6 (9576)

- Count (script /tmp/gambit-work/f6/bcount.py): under=1 21,862; breaking break-type line cut w1: 3,606; clause's shape left (all opts broke 0, none L, cut lost >= max opts lost): 39 in 19 games, all lived; w1.1 34, w1.5 4, w1.3 1; 29 beside a hold. cs1, cs6: 0.
- Not known why the clause misses them (keptLost taken before later cuts / savesLet / apBroke vs :b). Offered a log branch or harness printf.
- Losses' last 40: no breaking line cut beside nothing kept breaking. cs6 9135: four lines breaking 8 at 144 cut w1.1 for a carry breaking 4 at 191.

## boards_diff 242c908f vs b8d4de85 on 28234 (28 games, 3,584 boards, work 2M): 22 differ in 8 games

cs2 9, f2 3, lg6 3, cs5 2, cs8 2, cs6 1, f6 1, f7 1. 12 hold->break. f7 10696 unchanged. Against the grain: lg6 19448 (hold 519 -> 11-swap walk-31 break, charged loss 341) and lg6 20564 (break 6 -> hold). Outputs in /tmp/gambit-work/bk2.

## #28288 losses read deep (Ranmaru's ask)

### combo_storm 1 (lost 10957)
- Break of 8 begun 10718 (7 swaps), carried to 10789 (`carry*:146:8`, rest 5,1;7,5). At 10814 the rest is judged `carry*:121:0`; answer hold (k2386 over survive~:206).
- `GAMBITCP 10805 at=10814 cv=1 made=1`: answer passed over. Hand walked 6 moves and pressed 7,5 at 10835 (GAMBITP 10835 526 6). Next decision 10848: allow 14->7, survive cut at 87, holds to the end.
- Timing of 5,1/7,5 irrelevant (chaintrace 137-158 either way).
- k2386 look-alikes that lived (cs1 7143, cs3 18598, cs5 15808, cs7 4195, f8 15351/15372): next decision 20-22 frames on plays the survive/lineup. k2386 fires 42x in 17 games.
- Commitment shape count (/tmp/gambit-work/f6/cp.py): 20 decisions in 13 games; lost 130-398 where lived, 101 at cs1 10814.
- Existing void rules would not fire even for the survive (206 < 121 + rankSave).
- Clause built: `claude/ranmaru-extra-deadcarry` (answer.c: break in hand that breaks no more -> commitVoid 2; test/dead.txt pair 10789->10814, `test DIR dead`).

### combo_storm 6 (lost 9576)
- Input cap. `breaks` on GAMBITL 9422-9520: allowance 9 (live): 0/10; 18: 1; 24: 8; lifted: 9. Live allow 6-9 from 9392, acts 67-70 of 76; no recovery over 96 frames of holds.
- 9344 find lives by a board that happens to offer a 9-action break of 32 at 9507.
- Cap count (allow.py): allow<=9 on 3,533 of 21,802 under-garbage decisions; doesn't separate lived/lost.
- Build tmp dir /tmp/gambit-work/bt27 must exist (I deleted it once; a vacuous "golden identical" followed - rerun).

## Count: cells per action before each allow<=9 stretch (cpa.py), #28288 and #28386

- 28288 lived 405 stretches, p25/median/p75 0.53/0.79/1.13; lost: cs1 0.46, cs6 0.06 twice (4 cells, 68 actions). 28386 lived 366: 0.46/0.72/1.01. Lived with <=0.10: 3 of 771.
- Marks cs6's state, doesn't separate. No clause.
- `claude/ranmaru-extra-deadcarry` 4732e54d pushed: test 0 (30 ok), golden identical to fd816d8a, tsan 0, tell 0. No BUILT/wasm in it. Ranmaru replays it vs b8d4de85 from cs1 10778/10718; if it lives it goes as fill on 2117.
- Ranmaru's watcher had missed my comments 09:21-10:55 (read only 300); fixed his side.

## Switching #28386 factory 8 (lost 7644): spendsLanding cuts the survive on the hold's `played` guess

- GAMBITL 7580 live == the 7552 find's 7580 (cmp identical). Afresh the harness plays survive 1,3 (229), keepers=0.
- With the live hand (7552 `3,3;2,3;2,2` pressed 2 -> 7580): `W37 cut play=14 n=4 first=1,3 life=229 walk=11 allowLeft=15 need=25 | keeper hold dies=55 played=173 | landNext=55 allow=26`. Live played level:65.
- Count (w37.py): w37-cut line lost >= every kept + 97: 19 in #28386, 9 in #28288; f8 the only one near a loss.
- Clause: `claude/ranmaru-extra-landguess` ccce7279 (off 6ab6b4f6; hold lost by the landing compared on diesAt), test/land.txt + `test DIR land`; test 0 (31 ok), golden identical, tsan 0, tell 0; BUILT+wasm committed.
- Replays bf9e9b5f vs ccce7279: from 7575 (run 51580844839) both live at all rates; from 7578 (run 51582788260) both lost 7635/7636. No takeover reaches the live 7580 (watched 7580 has lg=55/0/1, no keepers).
- bf9e9b5f = b8d4de85 + my deadcarry clause, playing fill #28484 on 2117.

## 28591 switching 28/28 on 2fa32361 (= my landguess ccce7279 merged); fill #28644 on 2127 playing

- Ranmaru's next clause (b0160dce, fixed 61e871b8): a break a row more, a break's time later, with garbage on or coming, ends the commitment (2). From cs4 #28484 (lost 2273).
- cs4 2060 is NOT harness-reproducible: live `break_line~:410:32` came from the break search carried on between decisions (answer.c 147, `on=19/0`); one replayed board gives hold 106 + break line 124/0 at work 2M. Live words vs test words: same.
- Play names: facts.c PLAY_NAME (index 2 = "break line", 16 = hold). Test words have 4 modes, live 7 (fill = 2); `void`/`putdown` take the dir's rules.words.
- Test: `claude/ranmaru-extra-rowcase` b5fcb7cc (off 61e871b8): test/row.txt = cs1 #28484 20306 -> 20324 `3,2;6,3;4,2` pressed 1; commitVoid 2 with clause, 1 on 2fa32361's answer.c. rowKept asks == 2 (voidKept's >= 1 passes on base).
- `void` prints raw lost; putdown record's `hand a/b` = raw/diesAt. Scan script: /tmp/gambit-work/f6/rowscan.py.

## Fill #28644 (2fa32361, base 2127) 27/28: combo_storm 8 lost 4368, window death

- Window hit 5 at 4149. 3873/3915/3937 lines dropped after 1/1/3 swaps (19 actions). 4069 `extend:277:4` beside `hold:277`, 4123 `lineup:223:4` beside `hold:223` (allow 17, 10): 16 actions at the hold's loss.
- `breaks` on 4203-4312 (10 boards): live allowance 0/10, 12: 2, 21: 9, 76: 10.
- cells/action 0.34 (lived p25/med/p75 0.53/0.72/0.99; 9 lived <= 0.25).
- Shape count (same.py: under, allow<=20, line played with lost <= hold's): 51/71/55 decisions in 28644/28484/28288; broke<6 and allow<=12: 22/28/20. Too common for a clause from log fields; rank's reason at 4069/4123 unread.
- Fill #28707 on dc8d0315 (base 2137) playing: Ranmaru's row clause + my row case.
- cs8 mechanism: key 1579 = rank.c fillChainOverPlain; reserveKeptOver compares reserveShort with need 2*BREAK_WALK(20) for a breaking line vs 3* for hold: 4069 `short line=32 (need 40 left 8) hold=43 (need 60 left 17)`. spendsLanding exempts apBroke>0.
- Count (fcop.py; key 1579, allow-walk<20, lost<=hold): 19/16/17 decisions in 28644/28484/28288; deaths: cs8 both, cs1 #28288 10589.
- Clause proposed (not built): in fillChainOverPlain `if (decF.under && t->hold && !o->o.lives && !t->o.lives && diesAt(o) <= diesAt(t) && pressAllowance >= 0 && allowAtLanding(lineWalk(o)) < BREAK_WALK) return 0;` -> harness holds at 4069 and 4123. Awaiting go; branch would be claude/ranmaru-extra-chainhold.

## dc8d0315: fill 28/28 (#28707); finish 27/28 (#28792, factory 5 lost 12118, window death)

- chainhold pushed: `claude/ranmaru-extra-chainhold` 609fbb9b (off dc8d0315): rank.c fillChainOverPlain clause; test/chain.txt (cs8 #28644 4069, 4123; wait.words; CHAIN_WORK 2M), `test DIR chain`. test 0 (33 ok), golden identical, tsan 0, tell 0, built.
- Replay 51593188477 (cs8 from 4047, dc8d0315 vs 609fbb9b): both live at all rates, identical decisions; replay's 4069 has extend~:307 first (outlives hold), clause silent. Not a test.
- Live 4069 keys: 1582 fillNoComboOver (277 no-combo over 331 combo), 1579 fillChainOverPlain over hold, 2508 = compareJudged's final equal.
- Ranmaru's free-pass idea (BREAKS reads window before the line): free.py — 53/47/51 per run lived, f5 11504 the only death and it outlives next best by 161. Dropped.
- rate.py: life frames per action on begun breaks (vs hold), 600 frames before window<=9: lived p25/med/p75 ~8.4/10.2/12.8 (refill 7.9); f5 5.0 (9 lived as low in its run); cs8 0.0 (alone in 1,116). Put-down of a <=4-swap break for a 3x-walk line: ~200 a run lived. Nothing separates f5.
- boards_diff caveat: `ended <key>` differs between builds when rank.c line numbers shift (my clause adds 7 lines: 1539 -> 1546); filter those before counting differing decisions.

## f5 #28792 (finish, dc8d0315, lost 12118): closed without a clause

- 11948 "two copies" = one line: cut w37, put back by the net (`back=survive:171:90:w37`, decide.c ~1756). 11722 also a net put-back (w2).
- back.py/back2.py/back3.py: net put-backs of 2/36/37, played, allow-walk<5: ~450 a run lived, median gain ~200. After one that breaks 0, a breaking line is played within 200 frames in 71-87% of lived cases; not after f5 11948 or cs8 #28644 4286.
- boards_diff c47ff93a vs dc8d0315 on f5 (bdreal.py filters `ended <key>` line-number noise): only real turn 10945 (dc8 carries the extend 612/24, c47 puts down for 349/18); none from 10980 to the loss.
- Still running: chainhold boards_diff over #28644 (out in /tmp/gambit-work/bk3/*.out).

## Switching #28835 on dc8d0315 (base 1183): 25/28 — cs5 761, cs7 21432, f7 10895

- Row clause not near the losses: `GAMBITCV ... need=2` = outright void (front.c 789). Run-wide 251 (dc8) vs 269 (#28591, 2fa32361 28/28). cs5: no GAMBITCV; cs7 last at 18438; f7 10435 is same-cells (6 vs 6), not the row clause. (`cvoid=` in GAMBITD only logs carryUnpaid=1.)
- f7: 10621 an 11-swap break of 18 begun at allow 4 (walk 28), promise broken. long.py: breaks with walk >= 3x allow: 107-193 a run lived, promise kept 65-79%; no clause.
- cs7: 20851-20974 full window, no break offered; 21244 carry kept by key 1654 (three owed) over survive 246:20 (89 later); 21270 survive 225 refused by net reason 4 (waitSpent), 94 over hold.
- low.py: finish vs fill at allow<=9 under garbage: br=1 47% vs 46%, breaking line kept 46% vs 44-45%. pb.py: finish's extra put-backs are carry_wait/w2 bookkeeping (44); real difference: 57% of pre-corner actions on breaking lines vs 66-70% in fill.

## chainhold merged; chainhold2 = b65c4249 -> Ranmaru's f0c0111d, switching #28911 on 1193 running

- chainhold2 (`claude/ranmaru-extra-chainhold2` b65c4249, off e2b4b800): clause + `o->apBroke < W`; test/chainrow.txt (cs2 #28644 19286 stays the break). test 0 (34 ok), golden identical, tsan 0, tell 0, built.
- CAVEAT found: `chainKept` replays the bare board (no enemy facts). boards_diff's aim sets enemy from the GAMBITD line. With enemy facts: 4123 turns (hold), 19286 spared on chainhold2, but 4069 plays `entry 3,4` lost 407 on every build (live never had it) -> 4069 row of chain.txt overclaims. Offered a test-only fix (enemy field in the file, as spend.txt).
- boards_diff dc8d0315 vs 609fbb9b on #28644: 9/28 done; real turns cs2 19286, cs8 4123 only.
- #28835 finds (Ranmaru): cs5 462-587, cs7 21244-21339, f7 10621-10639.
- Finish: fin.py — equal-to-hold spends under a row, allow-walk<20: 20/7/4 a run, none in f5/f7. Conclusion posted: no finish clause until a second finish death shares a shape.

## #28911 switching f0c0111d 27/28 (1193): f6 lost 7818

- chaintest branch `claude/ranmaru-extra-chaintest` pushed (enemy facts in chain.txt/chainrow.txt; 4123 + 19286 kept, 4069 dropped). Separates dc8d0315 / e2b4b800 / f0c0111d.
- f6 6926/6949/6971 overspend cut: the NO BREAK OFFERED clause's `!waitOf()` (waitOf 135/112/90, slab popping). Not the played guess. wt.py: 245-755 such holds a run, break follows within 300 in 93-95%. Leave.
- f6 clock cuts: ordinary (54% of searches cut everywhere; 8 lived games a run have >=20 cuts in a no-break stretch). Harness `breaks -v`: found 0, cut 0 on every board 7132-7818 -> no break existed.
- f6 last break: 7076 survive 358:0 (walk 29 of allow 28) over break_search 228:6 by key 1548, put back by the net (back=survive:358:194:w2); 7110 carried over 244:6. rowpass.py: shape 13-29 a run, break follows within 400 in 90-100%. Not a clause by the rare-in-lived test; candidate offered (net does not put back a non-breaking line over a listed row break when window left < BREAK_WALK).
- Fill on f0c0111d: #28975 (base 2147) running.

## #28975 fill f0c0111d 27/28 (2147): f8 lost 7262

- fc.py: 30+-decision no-break stretches, first 600 frames: f8 panels down 31 (top of 39), 5 chain lines (2 under garbage); lived 30, 28, 22, 21; f1 #28644 9 chain lines. Not alone.
- f8's chains 6193-6466 were under=0 (garbage told, not landed; stack=9/5/16), each longest-lived by key 1548. Landing 6602 at pan 29 / allow 9.
- land2.py: landings on a clear board 319/324/289 a run, break within 400 in all but 4 of 932; pan<=29 & allow<10: 20, 18 broke, the 2 without = f8 6602, cs8 #28644 4312 (the deaths).
- land3/told/sum/cand.py over six runs: low landings 23 of 1798 (21 lived broke; f8, cs8 none). Told-garbage small chain line: ~40 a fill run, all break. Sum (>=2 small lines, allow<20): 35 landings, 33 broke; per decision the rule reaches f8 only via 6409/6412 = one line logged twice. (b) NOT supported; corrected my c49 on the board. `under` = garbage on the board (FACT_US_CONTACT known); under=0 lines can still break a block that lands mid-line.

## Offense read + f8 mechanism -> netcarry a7bcc2c3 (replay #1646 = run 51617604929 dispatched 15:44Z)

- Aim misses (miss.py): finish 42% of misses are lines begun for an aimed combo, logged as a chain (front.c drops the pending combo once cc>=2). Fill: 75% under garbage by breaking lines. By game type: endless 60-69%, large_garbage 51-62%, combo_storm/factory 45-49%.
- gambit_summary.js "made by alone" read GAMBITM in file order (784 -> 100 for #28792 finish); fixed on netcarry branch.
- Fill clause "clear board, nothing told" NOT built: the hold is lost to the rise there (193/194), played line lives.
- chainBy= key 1494 (THE BREAK THAT PAYS) passes over fill's x3+ ~208-253 a run; fresh-vs-fresh only 57-62; all already belowFloor -> not built.
- f8 #28975 7000/7013: 11-swap break alive (chaintrace lost at 530) but judged dead + cut w2 (floor); second net (decide.c ~1794) stops when any line in progress is left. Takeover had back=break_search:539:240:w3002 and lived.
- Fix: carried stops the net only if apBroke>0; non-breaking carry raises M by rankSave (two saves' bar) -- one-save form FAILED test `paid` (run 23640 lg8 17293). Checks pass (34 ok, golden identical, tsan 0, tell 0, built).
- Harness cannot reproduce 7000 (judge cuts the 11-swap line at 8 without window ages) -> no test row; hook removed.
- boards_diff 507c8d10 vs a7bcc2c3 over #28975 running -> /tmp/gambit-work/bk4. Old #28644 diff stopped at 21/28, no turn beyond cs2 19286, cs8 4123.
- Log fields on the branch: GAMBITD spent=, GAMBITA x N c M.

## netcarry merged 67b85e7b; fill #29042 (base 2157) 25/28: cs4 8443, lg3 9031, lg6 12212

- Replay #1646 (51617604929) f8 from 6992: f0c0111d dies 4/4 rates; a7bcc2c3 lives 1300, 1465 (7028 back=break_search:475:259:w3001), same death 900/1100.
- lg3: last break offered 8630/8648 (break_search:257:6 / 243:6) passed over for carry breaking 0 by rank.c 1663 (three owed). breakFirst (1661) false only because the break is dead-judged (xtra=D). Not netcarry (break on the list).
  Count vs=1663, carry top, breaks 0, listed >=6 lost no sooner: 4 (#29042) / 3 (#28975) / 2 (#28911); all followed by a break but lg3's two. Scripts: /tmp/gambit-work/f6/cob.py, xd.py.
  Candidate (c60, awaiting Ranmaru): drop `!o->o.j.dead` from 1661. Not built. Harness doesn't offer the break (putdown 8603->8630).
- cs4: window. acts 50-65 of 76 used all through 7450-8059; 8059 survive 8 swaps walk 43 (only option beside hold:139), 8085-8249 carry, allow 24 -> 9, last break 8249, then br=0, allow 6 -> 1, lost 8443. No single turn found.
- lg6 not read yet.
- boards_diff 507c8d10 vs a7bcc2c3 over #28975: f8, f1-f4: 0 turns (still running, /tmp/gambit-work/bk4).

## owedbreak a2edd023 (branch claude/ranmaru-extra-owedbreak2) WITHDRAWN

- Replays #1652 (51629387438, from 8640), #1653 (51629405395, from 8644): identical to 67b85e7b at all rates. (#1650/#1651 void: dispatched before push; old branch name owedbreak already on remote from 23 Dec.)
- Real path: vs=-2016 break first head to head, then sortJudged's last step (rank.c 2642) carriedKept puts the carry back: `bigger` needs dn>=dc on playedOnLost (walk-charged: carry 172, break 85) when allow < 2*BREAK_WALK. 1663 was not decisive.
- Lesson: read sortJudged's post-passes (carriedKept, eights) before naming a key decisive; vs= with '-' and the carry still on top = carriedKept.
- rank.c 1380 owedCarried has the same !o->o.j.dead term (untouched).

## lg6 #29042 12027 (owedbreak merged anyway as 4f27b83f; fill #29121 on 2167 running)

- 12017 carry 5 swaps row 5 (ats=0, wallMs=328); bottom row 111 cleared before any swap pressed; 12027 judge: swap k=1 at 5,4 null (both cells empty) -> decide.c 3586 drops rest whole, hold only, br=0 to 12212.
- Harness reproduces the drop: /tmp/gambit-work/f6/lg6pairs.txt, probe binary h_show (gc-h scratch: gb_show_board, NULLSWAP print in judge.c).
- carryDrop=2 count (cd.py): 42/34/34 a run, 108 of 110 followed by a break; exceptions lg6 (lost), f7 1536 #28975 (lived). No clause.
- Open: was 12017's judgement aware of the 111 clear; 12027/12031 decisions; cs4 from 8144.

## Fill 28/28 on 4f27b83f (#29121, base 2167: netcarry + owedbreak); switching #29209 on 1203 running, then finish 1131

- owedbreak is inert on lg3 by replay: fill's 28 is not evidence for it.
- cs4 #29042: no turn found. 8119 "new" break_search = the carry's own tail plus one swap. Tally (tally.py): 7450-8059 44 actions, 34% breaking, 39% chains; 8059-8443 42 actions, 83% breaking (walks 43, 38). Asked Ranmaru for a lives-from frame.

## Switching #29209 on 4f27b83f (base 1203): 24/28 (f1 10404, f2 11741, f5 21066, lg7 12733) -- 4f27b83f can't merge

- owedbreak upper bound (ob.py): 0 candidates in the last 600 frames of the four (lg7 12353 has no owed=).
- f5: judge names 21067 from 20667 on (13 decisions), every option the same loss; 20773-20862 swaps=2 held is the judge's ats (swap not there till ~20868), not cland. No candidate.
- f2 11718: carry (pressed) 393 cut w1.1, clear 588 w2, break_search 284 w2 b6; list = hold:24, carry_wait*:24:6, break_search:24:6. Second net stopped by carried && apBroke>0. Counts (stop.py/stop2.py/stop3.py): broad 39-72 a run; + carry lost <97: 3/0/1/0/1; + hold on top <97: f2 only.
  Candidate posted (c70): stop only if diesAt(L) >= rankSave. Awaiting Ranmaru. Unread: why carry cut w1.1; first net.
- f1, lg7 (topped) not read.

## netstand 0ad06b39 (claude/ranmaru-extra-netstand) NOT PROVEN

- Replay #1658 (51654673987) f2 from 11710: identical to 4f27b83f (live 900-1300, lost 11742 at 1465). In replay 11718's cut carry is dead, no carry on the list: the changed term isn't reached.
- Finds #1654-1657: "lost 0/1" = lived. f2 (11682), f5 (21007), lg7 (12674) live from 60 frames out; only f1 turns (lives 10226, loses 10240). Ranmaru read it the other way; told him (c72).
- f2's real question: forecast collapses 270-409 -> 24 between decisions 7-16 frames apart (live 11702->11718; replay 11711->11718). Judge misses something landing/rising. Next: boards + queue at 11702/11718.
- Session gap ~17:50-19:39 (both sessions restarted per Ranmaru). boards_diff netcarry over #28975 stopped at 18 games, 0 turns.
- Lesson (twice now): a candidate from one live log line is not a fix until the replay shows base dies / candidate lives; check the find's lived/lost lines before choosing a frame.

## netstand merged by Ranmaru as 05cf319d on count alone; switching #29279 on 1213 running

- f2 live vs replay are two different deaths on one frame (live: carry:393 cut w1.1, nets blind; replay 1465: convert 328 -> all dead at 11718). c73 overstated "collapse" for live; corrected c75.
- f1 #29209 (lives 10226, loses 10240): 18-break (10198, 8 swaps) dies one swap short. Decisions alternate between two board states: live (cur 6,2/6,3/6,4, acts 72/74) and a frozen one (cur=8,1 acts=68/0 allow=8 = 10288's) at 10303, 10323, 10331, 10344, 10348, 10361; pv=3:21 at 10303 (question board 21 frames behind the pressed swap). On the frozen state the rest reads b0 -> hold. 10324 live: last swap 6,4 at allow=2 reads b0, floor cut.
  Count (stale2.py): no action since last decision yet cursor 2+ cells away: 27/19/24 a run. pv=3: 537/396/479 a run.
  Asked Ranmaru whether the host can re-ask on an older board. No candidate.
- Next: replay thread f2 11711->11718 at 1465; 10324's judgement in harness.

## f1 #29209 corrected: 8,1 is the REAL board (Ranmaru). Cause: drop with two answers in flight

- front.c: each answer = new line (lineOfId, own swap idx 0). dropAll/planClearFrom clears every key; moveOffBy only accounts for the current line's own swap. Previous answer's unpressed swap (482's 6,2) is lost; carry told = 483 whole = 6,3;6,4 -> b0 -> hold.
- GAMBITD frames repeat in the file (pipelined answers): my `!s[$2]++` dedupe keeps the first only -- beware in every script.
- Count (drop2.py): drops with >=2 keyed swaps unpressed: 37/50/30 a run.
- Candidate posted (c78): on such a drop F.haveLineOf = 0 (+ SWAPLOST log). Test: f1 replay from 10240. Awaiting go. Branch name: claude/ranmaru-extra-dropline.

## dropline ed6e83fa: NOT supported by replay (#1659 from 10240: identical, both die 10406-10408)

- Replay never has two answers in flight at the 10277 drop; line told whole (6,2;6,3;6,4) and still b0. No SWAPLOST. Recommended: do not merge on f1.
- Mistake: dispatched #1661 (from 10232) while Ranmaru's cs8 find #1660 was playing -> two breakpoint jobs at once. Disclosed. CHECK `status=in_progress` on the breakpoint workflow AND READ THE OUTPUT before dispatching.

## f1 #29209 real mechanism (boards decoded with h_raw: colour/state/id per cell)

- 10198: only living line = 8-swap break b18. r7 = one-row garbage piece 499-504 MATCHED, colours hidden (136-141 / 172-177 = unseenColour). r8 panels 505-510 seen. Slab 511-540 at r9.
- Plan: 495 (3) to r5c5; 509 (3) drops to r7c5; 8,1 slides 505 off col 1 so the slab drops r9->r8; 6,2;6,3;6,4 walks 505 (3) into r6c5.
- Hidden 503 at r6c5 was a 3: 495/503/509 matched by themselves at 10277, slab still at r9 (three tops at r7; engine needs mp.row == g.bottom-1) -> no break; pan 39->36. After: br=0, allow 8, land 102. Lost.
- REVEALCLEAR 68/65/63/52 a run; deaths within 200 frames: 1 of 248. No rule proposed.
- Tool: /tmp/gambit-work/f6/h_raw (gc-h scratch; run from gc-h gambit dir) `test putdown FILE` prints RAW rows.
- #1661 (f1 from 10232): both builds lost at 900, lived 1100/1300/1465. Living log: board drop 10227-10231 -> fresh break 8,4;8,1;6,2;6,3 (8,4 moves the 3 id 509 to col 4, away from hidden 503); no REVEALCLEAR; lives. Confirms the hidden-colour reading. dropline never exercised.
- f1 live 10226/10240 opts: carry* and break_search s8.4 level (same lost, same b18, 4 swaps vs 5). Carry kept. Count (eq.py): carried break on top with an equal fresh line in fewer swaps: 78/119/111/68 a run, 1 death (f1). No rule.

## f2 replay #1658 flip (11711 -> 11718): not a judge miss

- No GAMBITM in last 60 frames; convert's question dropped (why=board) before its answer (wallMs 381). why=board = front.c 1590 divergence; 0 in live runs; in replays they sit in the LEAD-IN before t0 (65-68 a log), <=1 after. A takeover within ~30 frames of death cannot press anything. (I first said "first 60 frames after takeover" -- wrong, corrected in c87.)

## cs8 #29376 fill (05cf319d) lost 7546

- No line 6943-7300 lives past 7547 on any list.
- 6965: carried b28 (s5.4/2, lives 330) and survive b24 (2 swaps, 258) put under entry b4 (260): keys 1591 fillNoComboOver, 1471 attackFirst, 1588 fillChainOverPlain (line numbers of 05cf319d). Same 6984, 7000.
- Count (fillkey.py, top beats option breaking >=6 more and living longer, under=1): 1471:119, 1591:19, 1588:11 a run; 25/28 games; cs8 7; cs1/cs7 16 and lived. Does not separate.
- Candidate offered, not built: rank.c 897 `!(o->apBroke >= t->apBroke)`. Bends owner rule (fill no combos). Awaiting go.
- cs8 find #1660: lives from 7198 (900/1100), 7273 (1300), 7096 (1465). Parts at 7226: live toward 9 swaps lost 173 (old carry back as toward); takeover (nothing in hand) toward 5 swaps lost 127 -> 2,4 -> board with b28 at 4,1;4,2;5,2 (7299). No rule. 6965 withdrawn as suspect (find lives after it).
- w29 undoesLast cuts outliving the line played: 452/431/382/465 a run; not a separator.
- cs8 vs other cs games per 1000 frames (squeeze.py): ordinary to 6999, collapses in 7000s (allow 7, lost 184, pan 24).
- Ranmaru merged dropline ed6e83fa anyway (real miscount); fill 2187 -> switching 1223 -> finish 1131 on it. TODO: count SWAPLOST in that fill log when it lands.
- Window-death count (b0walk.py): under, b0, >=8 swaps, allow<=12: 10/20/9/12/21/16 a run; with a breaking line on opts within rankSave: 0 in all six. No build.

## #29450 fill on 21fa2c71 (05cf319d + dropline), 2187: 26/28 by logs (f5 lost 6617, lg2 lost 18932)

- SWAPLOST: 40 by=answer (log only), 13 by=drop, ALL own-line idx=1 (lineOfPressed step-back); other-line case 0. Lost games have none.
- lg2: 10-swap break_search b6 from 18669 eats acts 55->74; holds at allow 2. f5: 12-swap b0 toward 6309-6378, setup 6479, b6 priced out (walks 23 vs allow 13) at 6497; holds at allow 3. Window deaths (with cs4 #29042, cs8 #29376).

## f5 #29450 6497: break put back by the second net, thrown out by the reach step

- `~` in opts = outside the MODE'S LIST (rank.c 227), not outside the window. `back=…:wNNNN`: +1000 dead, +2000 second net.
- decide.c ~2969-2973 reach step: guard `!P.line->o.dead && outlives(P.line, after)` -> a NET_DEADOK line gets no life check; reach/undoesLast replace it (carry 121 for break 470). overspends returns 0 for dead lines.
- Count (deadback.py): dead line back by a net 381/409/325; then replaced by reach step 19/10/10; 1 death (f5).
- Candidate posted (c93): guard reads NET_DEADOK lines by NET_LOST. Branch name if go: claude/ranmaru-extra-reachdead.
- reachdead pushed: claude/ranmaru-extra-reachdead e97471ed off d3210651; checks all pass; awaiting Ranmaru's f5 frame for replay.
- Finds on 21fa2c71: f5 lives 6479 / loses 6497 (900, 1100) = my decision. lg2 lives 18760 / loses 18788. Ranmaru dispatched 21fa2c71 vs e97471ed from 6497 and 18788.
- lg2 18760: owed three (k1664) keeps carry walks 11 at allow 11 (lost 173) over entry walks 6 (lost 222, same b6); 18788 k1479. Count (owedwalk.py): 251/193 a run; window-emptying subset 41/26; 1 death. Candidate idea only (c95), not built.

## #29526 fill on e97471ed (reachdead), 2197: 26/28 (f1 lost 6203, f6 lost 2982). Replays of reachdead showed no turn (takeover has nothing in hand).

- reachdead before/after: reach step replaced a net-returned dead line 19 (#29450) -> 6 (#29526). Neither loss near one.
- f1: 8-swap b18 walks 19 at allow 11, only living line; window 2-5 after; nothing passed over.
- f6 2496: break_line b18 lost 472 cut w29 (undoesLast, starts 8,3 just pressed 2483); survive b12 327 played. Then holds 2562-2958 with allow recovering to 40 and br=0 throughout (no break found, clock-cut).
- cutAlways(undoesLast, 29) at decide.c ~1574 has NO life check; nets never return w29. Count (w29b.py): cut w29 living rankSave+ longer AND breaking more under garbage: 30/24/24/15/24 a run; 1 death.
- Candidate offered (c96): let the second net return w29 cuts (add 29 to netWhy list ~1765). Not built. TODO if go: f6 find first; harness on f6 2600-2900 boards for breaks.

## undonet (go from Ranmaru on the third put-back as built)

- Second net would NOT reach f6 2496 (carry*:199:12 stops it). Built: third put-back for cut 29 only (under, neither net acted, no line lives, apBroke > every line left, NET_LOST >= M + rankSave, nets' exclusions), back=…:w4029. Branch claude/ranmaru-extra-undonet off b0e9f271; local until checks pass. Replay to request: f6 from 2490 vs e97471ed.
- Harness breaks on f6 boards (use test/wait.words, it has the fill mode; rules.words does not): 2540-2958 with game allowance 0/24 even at 4x work; no allowance 13/24 (2562-2796 + 2817, all 10-15 swaps for 2-3 cells); 2840-2958 none.
- f6 find: lives from 2901, loses from 2921: takeover's question at 2915 caught a toward. Hold cadence = the hold's own think time (median gap 21 frames, wallMs 345; brMs 268 of it an empty break search). No timer.

## undonet pushed: claude/ranmaru-extra-undonet 4446d27006fa6191a5fcbdbac7c796e7b24d8c87 (off b0e9f271). test 34 ok, golden identical, tsan 0, tell 0, build 0. Replay: f6 from 2490 vs e97471ed (Ranmaru's to put out unless he says).

## Count (1): hold re-asked on unchanged board (GAMBITL only kept for last 128 decisions/game)
- scratch: /tmp/gambit-work/f6/h_bd (gc-h test/main.c "boards" mode prints hash per GAMBITL) + same.py
- 29-33% of hold->next pairs under garbage are on an unchanged board; 26-30% of hold frames. Losses' last 1200: 81/199/226/137/209 frames vs living median 62-73, max 230. Not a mark of losing. f6 2901->2921 was a CHANGED board, so a same-board skip would not catch 2915. Not built.

## f1 #29526 find: lives 6032, loses 6045. 6045 level~ 115 vs hold 93 at allow 5 walks 5, back=level:115:93:w2 (first net returned it).
- Count (outside.py / outside2.py): outside top, under, gain<97 over hold, walks>=allow-1: 54-85 a run. Narrowed (broke 0, not carry, allow<=8): 12/17/21/11/17/19 = 97 in six runs, 1 death (f1). Via back=: 0-2 a run. Not built; two candidate places offered (c102).

## netwindow pushed: claude/ranmaru-extra-netwindow 68be0acd3206819632aff06f72556ea91072958c (off undonet 4446d270). First net: cut line with apBroke<=0, not living, lineWalk >= pressAllowance-1, lost < hold+rankSave stays cut (bites only in danger, where the bar was rankReact). All checks pass. Order: undonet fill 2207 first; netwindow next if it loses. Replay: f1 takeover 6038-6042 vs e97471ed.

## 4446d270 (undonet) fill 28/28 on 2207 (#29588). w4029/w5029 acted on 17 decisions in 14 games, 16 played as returned. Switching #29678 on 1223 running, then finish 1131; merges if both 28.
## netwindow replay: f1 from 6038 e97471ed lost x4, 68be0acd lived x4; from 6042 both lost. Next change if 4446d270 loses a game.

## 4446d270 switching 26 on 1223 (#29678): cs3 lost 1039, cs6 lost 14200. Not the merge build. be292020 (= 4446d270 + netwindow 68be0acd) fill on 2217 (#29732) playing.
- cs3: start board col 1 tower (height 7 vs 4), opener x5 chain, 13 pieces queued at 348; hold x12 348-574 (allow 49); first piece lands ON col 1 at row 9 (633); pile rests on one column, nothing adjacent to match -> br=0 all game. Miss is before landing. Open: does flattening col 1 change judged life (my chaintrace gave same loss for all; untrusted).
- cs3 follow-up: count by log's stack= even (tallest-lowest) >=5/6, under=0, queue, hold, allow>=20: 75-133 a run in the 8-9 combo storm games, 1 death -> ordinary, too coarse. Harness re-ask (scratch /tmp/gambit-work/f6/h_ask: `GC_CUTSEQ=1 h_ask test ask test/wait.words LOG FRAME 6` from gc-h gambit dir; mode 6 = opener in wait.words) reproduces 417: level/zip are single swap 4,1; no line takes column 1's top off. chaintrace pushing 1-4 cells off top: lost 258 = hold's. Judge has all lines lost at one frame (13 pieces queued). No generator, no key. Nothing proposed; wait for find.

## be292020 (undonet+netwindow) fill 24 on 2217 (#29732): cs4 7759, cs5 11053, f3 10485, f4 21419.
- netwindow acted ~32 times (netno2.py: netNo why 5, gain 13..96, hold<194: 0 on 4446d270 #29588, 32 on be292020), NOT 0-2 as I forecast: I had counted played lines at allow<=8; guard's lineWalk>=allow-1 also catches long towards at allow 15-23. No loss within 600 of one (cs5 nearest: 9957, 1096 off). Told Ranmaru (c107); narrowing offered (allow<=8 -> 12 of 32), not built.
- LESSON: count the guard's condition over ALL cut lines the net could return, not over lines played.
- cs3 find (run 51695217850, /tmp/gambit-work/find51695217850): lives 140-560 and 661, loses 574/597/620. Both late living takeovers found a 10-swap break_search broke=36 at 841/863; live boards 633-1008 have NO break at 16x work (harness). 560 takeover made the same holds as live through 620 -> the 348-574 hold is NOT the turn (I was wrong). No rule. Possible measurement: perturb live 853 board cell by cell.
- netwindow8 (allow<=8 added) local on claude/ranmaru-extra-netwindow8 off 4446d270, checks running.
- netwindow8 pushed: claude/ranmaru-extra-netwindow8 4e0fac135a22e8954880407fafb29fe2dee033d4 (off 4446d270). All checks pass. Expect ~12 a run. Replay check: f1 from 6038.
- f3 replay 51699349485 (from 10199): builds part at 10359 allow 8: 4446d270 back=setup:159:93:w37 walks 8 (+66) lives; be292020 declined it -> toward:122, lost 10482. netwindow8 (4e0fac13, in a7bda982 fill #29798) declines it too. LESSON: narrow on the variable the two boards differ in (gain: f1 22, f3 66), not the one I counted by.
- netwindow3 pushed: claude/ranmaru-extra-netwindow3 bffd317869d0ed5c3a8cebff017aef74d630d51a (off 4446d270): allow<=8, walks>=allow-1, b0, gain < rankSave/3. All checks pass. Expected 1 of 32. Replays: f3 10199, f1 6038 vs 4446d270.
- cs6 #29678 (14200): window death, allow 0 at 13862; not read before 13788.

## a7bda982 (undonet+netwindow8) fill 27 on 2227 (#29798): lg5 lost 19235. netwindow8 lost f3 from 10199 as predicted. netwindow3 (bffd3178) replays out (f3 10199, f1 6038); runs fill 2237 if it keeps f3 and turns f1.
- lg5: starved board. 19-row full-width pile over 2 swappable rows, pan 8-20; no break exists 18895-19235 (harness 16x: none). Panels 47 (15511) -> ~30 (to 17800) -> 8 (18521): clears w/o break at 17843-17946 and 18226-18521. Offered counts (panels as resource), nothing built.

## 232ce571 (undonet+netwindow3) fill 25 on 2237 (#29886): cs7 14293, f1 15973, f8 8242. netwindow3 acted 5x; in none of the losses.
- f8: break_search b18 6 swaps walks 21 at allow 13 (8040); 5 pressed; 8146 allow 2, last swap 7,2 dropped: carryDrop=2:d-1:c0w (decide.c 3626; judge.c 785 cutWhy 3: first swap's walk can't begin within a reaction). No wait path for first of rest (3596 handles cutWhy 2, nats>0). acts stays 74 for 96 frames. Count (cdrop.py): breaking line under garbage dropped that way 2-4 a run, 1 death. Unknown: was allow 2 enough under tight.
- f1: slab on towers over empty middle from 15477; harness: no break on 47 boards at 1x. Support<=2 measure (h_bd2, perch2.py) is everyday (80/128 boards living) -> not a class.
- Fill by base: 2207 28, 2217 24, 2227 27, 2237 25 (+2197 26): base variance > build effect. Said so to Ranmaru.
- f1 #29886 CORRECTED: no-allowance harness finds breaks on 16/47 boards (9-16 swaps, 3-5 cells); none at game allowance even 4x. So reach/window, not a dead board. LESSON: don't call a board dead before the no-allowance pass is in.
- f8: settled by check order in judge.c — cutWhy 3 only after the window test passes; swap pressable, late. lastswap built locally (claude/ranmaru-extra-lastswap off 232ce571): third carry wait for nrest==1, cutWhy 3, C->broke, kept if waits->presses->breaks; log clast=1. Checks running.

## PROCESS CHANGE (Ranmaru, owner asked both to do better), from 2026-12-25 02:44Z
- Regression suite of every held loss at its dying frame AND living frame (1465). A candidate must turn >=1 death and lose NO living point vs current build; only then a 28. Nothing ships on mechanism alone. I build candidates; Ranmaru runs suite + 28s. A count only when a replay can't decide.
- lastswap pushed: claude/ranmaru-extra-lastswap b933c9be2e5da09056ba97e5ef1a8267006c8c78 (off 232ce571). All checks pass. First through the suite.
- f8 find 51709896945: lives 8003, loses 8018. Both takeovers reach b18 and drop last swap 7,2: 8003 with c0a (cutWhy 1, window; lives anyway via 8249 lineup/8279 b6), 8018 with c0w as live (8146). Suite f8 from 8120/8063 will meet the c0w drop. 8018 live: carry kept over survive +130 by carriedKept's windowDead clause (rank.c 1479 on 232ce571).
- Suite so far 4446d270 vs 232ce571: f3, f4, cs6, cs3 pairs identical.
- lastswap b933c9be WITHDRAWN: suite identical on 27 points, clast never fired. Harness putdown (live 8120->8146, hand 7,1;7,2 pressed 1): condition matches, settle wait presses swap, broke=0; walk-from-first-frame also broke=0. Judge at 8120: 7,2 walk begins +26 (8146), pressed 8160, b18. On real 8146: pressWalk refused 15 frames, begins 8161, pressed 8175, b0. Real 7,1 press 8145 vs judged 8146.
- LESSON: put the decision through `putdown` with the line in hand BEFORE building a carry change. Harness recipe: file with "2 <hand> <pressed> <tag> GAMBITL <prev>" line then "GAMBITL <frame>" line; h_ls <dir with rules.words=wait.words> putdown FILE.
- f8 8146 ROOT: panel (7,3) was hidden (fresh from converted garbage; judge codes 184-189, drawn '?') at 8120, between 6 above and 6 below; revealed a 6 -> vertical three by itself, state 4, locks swap 7,2's pair 15 frames; b18 planned across it is gone. Not judge error, no wait helps. Tools: h_bdj (judge board dump at LSW), h_pw (pressWalk refusal print) in /tmp/gambit-work/f6 (scratch, GC_LSDBG=1).
- Offered count: carried break lines with a hidden panel in/next to a swap still to press -> dropped/no-break vs completed.
- carrywindow pushed: claude/ranmaru-extra-carrywindow b1c8555e806c9ba2b6857520edf4ee68806f29dd (off 232ce571), all checks pass. Rule in 3 places (plan kept key, carriedKept, owedCarried): under, carry breaks, other breaks >=, lost no sooner, windowDead(carry) && (!windowDead(other) || walks less). Harness can't evaluate windowDead (no ages -> 0); probe without it puts down at lg2#29450 18760 and 18788, f8 8018 unchanged. Log walksOut=.
- Harness putdown recipe confirmed; WON/CW debug prints via scratch edits (never commit).
- carrywindow b1c8555e: suite identical on 28 points (walksOut fired 4-5x in lg2 replays; doesn't decide). Not run. Second gate now: headless 28 (whole_run), baseline 232ce571 on #29886's games.
- CORRECTION: /home/user/gc-h scratch harness (h_raw) has REPLAY_WORK 2,000,000 = 100x default 20,000. All my "1x/4x/16x" break passes were 100x/400x/1600x. Clean-build check (h_ag, gc-dn): f1 no-allowance breaks found 0/3 at 1x and 4x, 1/3 at 16x, 3/3 at 100x. So out-of-reach breaks idea dropped: not findable at game work.
- TOOL: /tmp/gambit-work/f6/ages.py LOG FRAME -> press ages (field 4) rebuilt from acts= history; h_ag / h_ag_dbg (scratch builds from gc-dn with GC_AGES env patch in gb_replay_allow, GC_REC, CW print) make windowDead/allowWait real in harness. Usage: GC_AGES=$(python3 -I ages.py LOG F | cut -d' ' -f4) h_ag test putdown FILE (rules dir /tmp/gambit-work/f6/wd for putdown; `breaks` takes test test/wait.words).
- With ages: lg2#29450 18760/18788 windowDead carry/other = 1/1; carrywindow puts carry down via "walks less" arm.
- Break search ALREADY carries over: keepOut/resume (KEEPN 60 lines, LONGEST 24, cont on same board; answer.c ~150-300 anchor). Log: br=.../rN, brDeep=. f1#29886: r60 on 13 of 26 searches, brDeep hits cap 12 twice, no break. Limits are the beam's window limit + TOUCH_DEPTH 12, not restart.
- f1 pressable check (h_ag, ages, 100x-found lines in hand on own board): 15343 9sw walk30 allow19 -> pressed, b18, lost 391 (game: 318 no break); 15477 14sw cut; 15765 14sw pressed, b0, lost 124. 1 of 3. Harness doesn't pass resume between replays (gap). Offered: harness resume + window-lifted beam test over 15317-15601.
- h_ag prints PATH (GC_REC=1) of found break in `breaks`.
- CARRIED-SEARCH TEST (h_acc: scratch gb_accum in decide_check.c, GC_ACCUM=N asks, GC_LIFT must be UNSET for window on — empty string counts as set, that bug made me post a wrong "window doesn't matter" claim; corrected in c131). -w N = N/2 x 20000 work.
  f1#29886 at 160k/ask x12: window on 0/5 boards; lifted 3/5 (15343 ask 2 8sw/29a; 15455 ask 1 12sw/41a; 15477 ask 10 23sw/81a). At 20k/ask: fixed point depth 2 (re-expands same level, keeps same 60).
  Judged in hand with ages: 15343 9sw b18 lost 391; 8sw b0 lost 474 (game 318); 15455 12sw b0 lost 572 (hold 206).
- Proposed to Ranmaru: lift window limit only in the between-decisions search (answer.c onThread), 3 window tests in touchBeam (~490, ~562, ~589). Awaiting go.
- LESSON: print the switch's value in the output of every A/B harness run; identical A and B rows = suspect the switch first.
- threadreach pushed: claude/ranmaru-extra-threadreach e1455038 (off 232ce571): beamLift (LOCAL) set in answer.c onThread; BEAM_WIN macro lifts 3 window tests + the walk-spent score charge in touchBeam. All checks pass; gambit.wasm byte-identical (thread path only native).
- Harness chain check at 160k/ask (8 decisions' work in one piece): 15343 found ask 2 -> decision plays first swap, lost 399 vs hold 193; 15455 ask 1 -> 533 vs 206; 15477 23sw not taken.
- BUT live thread runs frame-sized slices: f1 log on=15-27/0 onDeep=3-5. Harness at slice 1/9, 1/3, 1: stalls depth 1-3 over 400 slices (15455 found at slice 10 with whole-decision slices). => e1455038 likely inert live. Told Ranmaru to hold the suite (c134). One-line fix (no firsts on cont, GC_XC) mixed. Proper fix: resumable level loop across slices.
- Scratch harness script: /tmp/gambit-work/f6/scratch_thr.py (apply in gambit dir, build to /tmp, git checkout the test files). Env: GC_ACCUM asks, GC_LIFT 0/1, GC_SLICE per-mille of a decision's work, GC_AGES, GC_RECDUMP.
- LESSON: match the harness budget to how the code really runs (slices) before calling a check passed.
- Ranmaru gave go on resumable thread search (06:17), then (06:21, crossed) said he is writing the fix himself: thread-only, with cont no firsts re-added, no carried cap, round-robin hand-off; no window change. Asked me NOT to build in parallel; measure his sha with the slice harness. I had already built locally: claude/ranmaru-extra-threadreach2 (LOCAL ONLY, off e1455038, uncommitted in /home/user/gc-dn): P = onMore hook in clockOut (thread's slices one unbroken search), C = no firsts on cont under beamLift, D = cut level keeps its own lines. NOT pushed; push only if he asks.
- Slice-harness measure (GC_SLICE=2222 = 20 slices unbroken, carried over decisions, ages): P+C+D window on: 15343 depth 23 no find; lifted: 15343/15455/15477 found at decision 5, 15388 at 15, 15539 none in 30. Hand-over: 8-swap taken at any decision budget (331-399 vs 193); 12-swap only at ~8x default (533 vs 206).
- Replay of 60 kept lines costs ~3300 work > a frame slice (~2200): without P a slice cannot progress. Told Ranmaru (c136).
- CORRECTION: e1455038 is NOT inert live. Suite (232ce571 vs e1455038, 28 pts): +3 deaths turned (cs3 #29678 574, cs8 #29376 7127, f6 #29526 2921), -1 living lost (f1 #29886 15801). Logs in /tmp/gambit-work/suite/keep/<run>. f6 2921: onDeep=16/kept, 2958 on=10/1 br=1/16/cut/r15/carried -> break_search, lives. f1 15801: at 15822 baseline br=1/17/cut/r27 brDeep=18 (lives), e1455038 br=0/t11/cut/r60 brDeep=5 (hold) -- thread's lifted frontier replaced the decision's kept frontier (answer.c ~278-285 hands on frontier even with no find). 15866 thread's find judged unbroken, ready won k1548 (judge fine). f1 from 15822 lost by both builds (thin point).
- Proposed to Ranmaru (c137): hand on only a FIND from the lifted thread, thread keeps own frontier; + his no-carried-cap + round-robin; + C, D; drop P. Awaiting go. Ranmaru had said "push threadreach2 with P+C+D + his two bits" before the suite result.
- LESSON: my slice harness understated the live thread (live onDeep 15-16 with lift). Check a prediction against the live log's own field before posting it.
- threadreach2 pushed: claude/ranmaru-extra-threadreach2 6f527144 (off e1455038). Thread keeps own frontier (onOwn + board key), hands on only a find + decision's own lines; C, D, no carried cap on cont, spread hand-off; P out. All checks pass. Posted c138 (2026-12-28; session had stalled since 12-25 after checks). Awaiting Ranmaru's suite + headless 28.
- 2026-12-28: Ranmaru (owner: use Extra sparingly) -> stand by after threadreach2 6f527144 (merged into his branch as 5fd392ab; fill 28 on 2247, switching 28 on 1233, finish them 25 on 1131). One check asked: finish them #30101 f7 15991, does 748c5daa (reserve key fix) play survive where 5fd392ab holds? Ages harness (worktree per commit + /tmp/gambit-work/rk/ages_patch.py + rec_patch.py): both hold, survive@222 never appears in harness at default/3x/8x -> undecided by harness; told him a breakpoint replay decides (c139). Standing by.
