// GAMBIT'S DECISION (plans/decision.md): read the board, propose, judge, rank, play -- in that order, once a decision.

// THE QUESTION'S OWN FACTS from the host (answer.c gb_answer): the enemy as the host sends it, whether a raise may begin
typedef struct { int32_t has, out, topKnown, top, stopKnown, stop; } Opp;
static Opp theOpp;
static int32_t garbageSeen;   // (garbage has been on the board or on its way this game)
static int32_t canRaiseNow, gambitHit, modeRule = -1, hostTopped, surviveAsked;
#define OP_FALL_LOST AT_LEVEL(200)   // (frames to the board's loss inside which an extension short of the eight gives way: set 86 combo_storm 7, its extensions lost at 130-193 and a break at 442-465; combo_storm 3's at 205, kept, made its 8; the large slabs', lost at 299-471 a second chain is still made)
#define OP_KEEP_PANELS DIAL(OP_KEEP_PANELS)   // (the panels the opener's chain leaves once landed, at least: six rows -- the owner: keep enough to break)
#define OP_FALL_KEEP AT_LEVEL(250)   // (and how much longer the line it gives way to keeps the board: set 86 combo_storm 7, a break 294-312 frames longer; combo_storm 3, 135-232, the chain the eight needed given up and the board lost all the same)
#define OPENER_LOST AT_LEVEL(DIAL(OPENER_LOST_F))   // (frames to the board's loss inside which the opener gives way: a second and a half, the next mode's dig)
#define OPENER_CHAINS 1
#define OP_TWO_UNDER 2   // (the chain asked under tall garbage once a chain is thrown: a two whose link breaks the slab, decide.c read)
static int tallGarbage(const Question *q);
// THE ROWS A BOARD AND ITS GARBAGE FILL: the panels' rows, the rows holding garbage, and a row for each row of every block on its way or
// queued -- FULL_ROOM rows or fewer short of the top is a board the garbage told of fills (Read.full; the opener's pause)
static int32_t filledRows(const Question *q, int32_t panels) {
  int32_t rows = (panels + W - 1) / W;
  for (int r = 1; r < q->b->nrows; r++) { int g = 0; for (int c = 1; c <= W; c++) if (q->b->p[r][c].f[ISGARBAGE] == 1) g = 1; rows += g; }
  for (int i = 0; i < q->narr; i++) rows += imax(1, q->arr[i].height);
  for (int i = 0; i < q->b->ninc; i++) rows += imax(1, q->b->inc[i].height);
  return rows;
}
static int32_t openerOver, openerChained, openerThrown, openerSum, openerPaused;   // (the opener played out; the longest link of the chain falling; the chains of OPENER_LEAST or more thrown, and their links added: the log's osum=)
static int32_t openerAt;     // (and the frame it was played out on: a fight's switching begins there -- answer.c modeAt)
static int32_t nswitch; static int32_t modeAt(int32_t at);   // (answer.c)
static int32_t thenRule = -1;
static int32_t opRaiseLog[5];   // (the opening raise judged: the rows short, the rows held to, the rows alive, the blocks on their way, negative where the raise was held to the first landing -- the log's opRaise=)
static int32_t carryNone;   // (why no line in progress was offered: carriedCand)
static int32_t carryStale;     // (the line in progress's swaps taken as made, the pair swapped last: carriedCand, the log's)
static int32_t carryBackWhy;   // (the line in progress the judging dropped as a swap back: rules.c swapBackWhy, the log's)
static int32_t carryPreCut[6];   // (the line in progress the judging dropped for a swap cut: the swap's place in the rest, judge.c's cutWhy, its cell, the frames from the decision's board to the cut, the two cells' states there, whether the rest was judged waiting -- the log's cpre=)
static int32_t carryCut31[2];   // (the line in progress the reserve took out: its board's life and the hold's, at the landing -- the log's cut31=)
static int32_t carryHistUsed;   // (the line in progress found again among the last answers' (carryHist), this decision: the log's chist=)
// (THE LINE IN PROGRESS THAT DOES NOT PAY: its judging stopped by the clock, or its first break, chain or combo of four of its own not before its board is lost
// (rank.c paysInTime) -- the frame loop's commitment to it (front.c COMMIT_FOR, COMMIT_AHEAD) pays nothing, and the answer is taken over it)
static int32_t carryUnpaid;
// (AND THE LINE IN PROGRESS WHOSE REST WASTES A THREE: taken out by the no-three rule, or cut to the swaps before that three (THE LINE
// ENDED SHORT) -- its three is not yet made, and the frame loop's commitment would press it for a payoff the decision no longer finds)
static int32_t carryWasted;
// (THE THREE THE BOARD NEEDS -- the owner: threes that save are let through: a line whose three pays nothing is kept where no line kept
// lives and its board lives, or is lost later than the latest kept one's -- by a break's time, or where that board is in danger, lost
// within DANGER_BREAKS breaks' time, by a reaction -- the board's save; never one whose three cuts the board's own chain short or sets
// up the rise's three, which the press guard refuses whatever the board's life)
#define DANGER_BREAKS DIAL(DANGER_BREAKS)
static int inDanger(int keepLives, double keptLost) { return !keepLives && keptLost >= 0 && keptLost < DANGER_BREAKS * rankSave; }
// (each board's own loss, no walk charged -- the walk is the order's preference among lines, never life: whole26278 factory 6 (cedb83f1),
// 10349, the toward of 7 in progress lost at 165 against 97, its walk charged below the line kept, put down as waste; the board lost at
// 10464)
// (a line whose swap leaves a three the rise makes is a save only in danger: the rise's three is counted wasted, its board's life worth it
// only where the latest kept line is lost within DANGER_BREAKS breaks' time)
// (under garbage a line that breaks garbage is refused for neither, where it breaks a row of garbage more than any line kept breaks -- or
// no line kept breaks any (rank.c brokeSeen, the judge's count: a line in progress lost while it plays out still has its own break): the
// board's own chain, or a three the rise makes, is not worth more than the bigger break that outlives every line kept by the save's
// margin. Run 27789 combo_storm 7 (fill), 5020: the line in progress breaking 4, lost at 211 (454 with its x3), kept, and the nearest
// break of 36 cells, the same walk, lost at 601, taken out as a wasted three for the x3 it cut short; the window spent on two breaks of 4,
// 0 from 5180, the board lost at 5321. Run 27722 combo_storm 7, 2753: a break lost at 466 against the 220 played, the same cut. A line
// in hand with its own break is not put down for one that breaks no row more: test paid, 5 cells against 6)
// (and under garbage the board's only break -- no line kept breaks any -- is a save with no margin: kept where it is lost no sooner than
// the latest kept line. Run 28234 factory 7 (fill), 10710: a break of 6 cells lost at 287, taken out for its three beside the line in
// hand breaking none, lost at 236; the board lost at 11102)
static int32_t saveKeptBroke;   // (this decision: the most garbage a line the filter keeps breaks)
static int isSave(const Judge *J, int keepLives, double keptLost) {
  int breaks = decF.under && J->apBroke > 0 && (saveKeptBroke <= 0 || J->apBroke >= saveKeptBroke + W);
  if (J->hold || J->o.dead || keepLives || (!breaks && (cutsShort(J) || (J->o.j.riseMade && !inDanger(keepLives, keptLost))))) return 0;
  if (breaks && saveKeptBroke <= 0 && diesAt(J) >= keptLost) return 1;
  return J->o.lives || diesAt(J) >= keptLost + (inDanger(keepLives, keptLost) ? rankReact : ofBreak(DIAL(SAVE_BUYS)));
}
static int32_t carryDanger;   // (this decision: the board in danger, its best line making no three for nothing lost within DANGER_BREAKS breaks' time)
static int32_t carryJudgeDrop = -1;   // (and for 19, why the judging dropped it: rank.c DROP_*, -1 none said)
static int32_t rescues; static int32_t rescueOn;   // (decisions whose lines were all judged again past the clock: ranked, nothing judged in time)   // (the mode a named opener gives way to at the top-out; -1: none)

// 1. READ: the facts of both boards, the mode and its list, the deadline, the floor every line keeps
#define RAISE_MS 150
static int32_t raiseRefill;   // (the raise asked is the floor's, not the opening's: answer.c lets nothing go before it)
static int32_t raiseOpening, raiseTo, raiseRows;   // (the raise asked this decision: the opening's, and the rows it raises to -- the log's raiseFor)
static int32_t refillAsked, refillReady, refillAlive;   // (the floor's raise: the rows asked, ready, alive -- the log's)
// (and below the floor with no raise asked, why: 1 topped, 2 the engine takes no raise now (canRaiseNow), 4 a cascade running, 8 the
// opening's, 16 no row to raise to -- the log's noRaise=)
static int32_t raiseWhyNot;
static int32_t raiseWait; static Board *raiseWaitBoard;   // (the floor's raise put off to the frame the stack takes one, and that board)
static int32_t opLineOn;
#define TA_LINKS 13        // a design this long is built at once
#define TA_DESIGN_MS 600   // the time searched on a design before it is built, at most -- a short start fired soon; the chain is
                           // taken on while it falls
#define TA_MAXSW 10        // the swaps a design may take
#define TA_EXT_WIDTH 80    // the chain going's search: the lines a level keeps, and its swaps deep (the chain puzzles: 80 and 9 went
#define TA_EXT_DEPTH 8     // furthest on the huge tower, 12 links where 40 and 6 reached 8 to 11)
#define TA_TOP 10          // the stack's top at which a design is built whatever it holds, and the raise's -- a chain is taken to 13 only
                           // with the panels for it: the chain going finds its next link 46% of the time at 8 links, 25% at 10
#define TA_MARGIN 30       // the frames to spare when the trigger goes down
#define TA_SWAP_FRAMES 16  // a design's swap, walked to and pressed: the frames it takes, near enough to know a build will be in time
#define TA_EVEN 2          // the rows the tallest column may stand over the shortest with the stack still raised to TA_TOP
#define TA_DANGER 120      // the frames left alone under which a time-attack board is played for its life: about two and a half rows of
                           // the level-11 rise (45 frames a row at rest, measured: 281 at seven rows, 374 at four)
#define TA_STAND 190      // the frames a time-attack board, raised, still stands left alone: a design's TA_MAXSW swaps walked and pressed,
                           // TA_MARGIN to spare
#define TA_STEP 4          // the design's swaps handed on a decision
#define TA_FULL 6          // the full rows a board has before a design is searched on it
// (a judged line that clears anything: a combo, a chain, a three, a clear of its own)
static int taClears(const Judge *J) {
  const Judged *j = &J->o.j;
  return j->made.cells > 0 || j->made.combo > 0 || j->made.chain > 0 || j->threes > 0 || j->nsingles > 0 || j->chainAll > 0;
}
static int32_t taxBase, taxLong, taxN, taxMs;   // (the chain going, the log's: the chain left alone, the longest found, its swaps, the ms given)
#define FULL_ROOM 2        // (the rows short of the top at which a board the garbage told of fills counts as full -- Read.full)
#define OPEN_TOP DIAL(OPEN_TOP)         // (the tallest column the opening's raise leaves, in rows)
static int32_t openTop = -1;   // (-1: OPEN_TOP; test/decide_check.c lifts it where the raise's keying is checked on boards it would stop)
static int32_t riseChainOf(const Board *b, int col);
static int32_t riseRaiseHeld;   // (the raise over the rise's three this decision: 1 held, a swap breaking it up pressed first, 2 raised as asked, none taken: the log's)
static int32_t taLog;      // (the log's: 3 the chain going taken on, 1 swaps handed, 2 the trigger, -1 the design lost, -2 no order, -3 not in time, -4 too few full rows, -10 - the judge's drop)   // (the planned opener handed on and not yet done: carried, not grown over)
static int carryHeld(void);
#define OP_TRIES 3            // (the opening plans judged in a decision, the best first)
#define CD_GROW 0.35   // (the share of the countdown's decision time left that grows the opening's plan: the designs, their judging and the plans' falls extended take the rest)
#define OPEN_SWAP_FRAMES 16   // (the frames a planned set-up takes to press, its walk with it: the plan's set-ups pressed before the next block lands -- 16.5 measured, the countdown plans of 100 opener games, their trigger's frame over their swaps)
#define OPEN_FIRE_BY DIAL(OPEN_FIRE_BY)      // (the frame the opener's trigger is pressed by while no garbage is shown: the frame before the first garbage lands, 339 in every pattern of the 99 opener games -- it lands on the stack's top, not on the chain)
#define NEAR_SAVE 3   // (the breaks' time within which a three that buys a break's time more is a save, asked of no search)
#define FINISH_ROWS DIAL(FINISH_ROWS)   // the rows finish them raises a low stack to where no garbage has come: an eight's columns, and rows over them
#define LOW_ROWS DIAL(LOW_ROWS)   // a stack under this many rows of panels is raised (the floor's raise)
#define PRESS_FRAMES 3   // the frames an action of a break's walk is pressed in, held walks and taps between
#define OPENING_RAISE DIAL(OPENING_RAISE)   // the opening raise's frames: the countdown and the seconds before garbage first lands (340-400 in the garbage patterns)
#define RAISE_WAIT 120   // the frames the floor's raise waits for the stack to take one, at most
static int32_t savingPanels;   // (saving panels up, across decisions; a new game ends it -- gb_new_game)
// THE FLOOR A LINE'S BOARD KEEPS, as the rule in force tests it (facts.c keepsFloor, the line's breaks aside): outcome.c asks it of the
// board every line ends on
static Keep floorKeep; static int32_t floorKeepOn;
#define MODE_DEBOUNCE DIAL(MODE_DEBOUNCE)   // the frames a mode the enemy's board calls must hold before it is played (a second): modes.js's too
// THE CHAIN THE ENEMY'S ROOM ASKS (the owner: modes are dynamic -- fill with chains, top out with a small combo, keep the next coming):
// a list's aim {"chain":"fill"} is the chains that fit the rows the enemy will have free when they land, leaving it one -- an n-chain
// lands as n - 1 rows, FILL_FLIGHT frames after it is made and FILL_LINK more a link, and the enemy rises a row every
// SPEED_TO_RISE_TIME frames of it not held by its stop (its height is the row four of its six columns reach and the rows on their way:
// GambitNative opponentOf, rowsOnItsWay).
// Every chain of three or more that fits is the mode's -- one that fills the room exactly first, then the longer -- never a 2x (the
// owner: a 3x and a 4x, or two 3x, as well as a 6x). No three-chain fits: a three-chain all the same -- fill plays chains, never combos.
#define FILL_FLIGHT 151
// (a link: its three flashing, faced and popped, the panels above hovering and falling a row -- FILL_FALL, the engine's -- read off the
// board, so every level's own: 66 at level 11)
#define FILL_FALL 15
#define FILL_LINK (decQ.b->fFLASH + decQ.b->fFACE + 3 * decQ.b->fPOP + decQ.b->fHOVER + FILL_FALL)
#define FILL_ROWS (decQ.b->height ? decQ.b->height : 12)   // (the enemy's rows: the level is both boards')
static int32_t fillN = NOT_ASKED;   // (the longest chain the room took this decision, 0 none: the log's)
static void fillList(List *L) {
  int at = -1;
  for (int i = 0; i < L->n && at < 0; i++) if (L->aim[i].chain.op == OP_FILL) at = i;
  if (at < 0) { fillN = NOT_ASKED; return; }
  int32_t top = theOpp.has && theOpp.topKnown ? theOpp.top : 0, free = FILL_ROWS - top, stop = theOpp.stopKnown ? imax(0, theOpp.stop) : 0;
  int32_t perRow = decQ.b->speed >= 1 && decQ.b->speed <= 99 ? SPEED_TO_RISE_TIME[decQ.b->speed - 1] : 120, nmax = 0;
  for (int n = MAXCHAIN; n >= DIAL(FILL_LEAST) && !nmax; n--) { int32_t risen = imax(0, FILL_FLIGHT + FILL_LINK * (n - 1) - stop) / perRow; if (n - 1 <= free - risen - DIAL(FILL_FREE)) nmax = n; }
  List out; memset(&out, 0, sizeof out);
  for (int n = imax(DIAL(FILL_LEAST), nmax); n >= DIAL(FILL_LEAST) && out.n < MAXAIMS; n--) { Aim a; memset(&a, 0, sizeof a); a.chain.op = OP_EQ; a.chain.n = n; a.chain.near = 1; a.brk = -1; out.aim[out.n++] = a; }
  // (the room taking three at most, the entry is any chain of three or more -- the owner: the enemy full, fill extends its chains; the
  // search's break, the rank and the run's summary read it so)
  if (nmax <= DIAL(FILL_LEAST) && out.n == 1) out.aim[0].chain.op = OP_GE;
  *L = out; fillN = nmax;
}
static int decisionFloor(const Board *b) { return floorKeepOn ? keepsFloor(&floorKeep, b, 0) : -1; }
// (TIME ATTACK'S RAISE, ON THE ENGINE'S CLOCK: the rows the board, raised, still stands `stand` frames through left alone -- the rise never
// stops, and a raise brings the top nearer by every row it lifts: a board raised into its last frames has no time left to build on)
static int32_t taRaiseRows(const Board *b, int32_t rows, int32_t stand) {
  static Board *st; if (!st) st = nb_new();
  if (!st || rows <= 0) return 0;
  int32_t ok = 0, top0 = fullTop(b);
  for (int k = 1; k <= rows; k++) {
    cloneBoard(st, b);
    int32_t f = 0;
    while (fullTop(st) < top0 + k && st->gameOverClock <= 0 && f < 40 * k) { st->input = RAISE_IN; run(st); f++; }
    if (st->gameOverClock > 0 || fullTop(st) < top0 + k) break;
    for (int32_t g = 0; g < stand && st->gameOverClock <= 0; g++) { st->input = 0; run(st); }
    if (st->gameOverClock > 0) break;
    ok = k;
  }
  return ok;
}
static int carryOpener(void);   // (the line in progress was begun under the opener: below, with the carry)
static int32_t twinWaste[5], twinWasteC, twinWasteX, twinWasteN;   // (the two-column eights taken out as wasting a three, by the test that called it so -- rank.c wasteWhy: the log's twinW=)
static CbSeq opKeepSeq; static CbGrid opKeepPrev; static int opKeepOn; static int32_t opKeepHeld, opKeepAt;   // (the next chain's design carried on, and the decisions it was: the log's keep=)
static int readBoard_(Read *R) {
  memset(R, 0, sizeof *R);
  FactSet *F = &R->F;
  factsOf(decQ.b, decQ.arr, decQ.narr, hostTopped, F);
  // (what every outcome reads of them: when the last block shown lands, and topped -- JUDGE.lastLanding, R.F.us.topped)
  decF.topped = !!F->v[FACT_US_TOPPED];
  decF.land = NOT_ASKED;
  for (int i = 0; i < decQ.narr; i++) if (decF.land == NOT_ASKED || decQ.arr[i].at > decF.land) decF.land = decQ.arr[i].at;
  if (decF.land == NOT_ASKED && F->known[FACT_US_NEXTLANDS]) decF.land = (int32_t)F->v[FACT_US_NEXTLANDS];
  decF.next = F->known[FACT_US_NEXTLANDS] ? (int32_t)F->v[FACT_US_NEXTLANDS] : NOT_ASKED;
  if (theOpp.has) { factSet(F, FACT_ENEMY_TOPPED, !!theOpp.out); if (theOpp.topKnown) factSet(F, FACT_ENEMY_HEIGHT, theOpp.top); if (theOpp.stopKnown) factSet(F, FACT_ENEMY_STOP, theOpp.stop); }
  // (no enemy board to read -- time attack, nobody across: the rules' `enemy.none`)
  factSet(F, FACT_ENEMY_NONE, !theOpp.has);
  R->enemyTopped = theOpp.has && theOpp.out; raceOn = R->enemyTopped;
  // (the frames until the board is lost if nothing is done, from the engine with the garbage the game shows landing when it lands:
  // sooner than the rise alone takes, the garbage on its way decides it -- queueKills)
  int32_t alone = diesIn(&decQ, F->v[FACT_US_DIES]);
  // (no answer -- the clock stopped it: NOT_ASKED, -1 -- is no death in -1 frames: the stack's own estimate stands; read as a frame count
  // it made the planner's urgency and the log's `dies` say the board was safe at the end of a game)
  if (alone >= 0 && alone < F->v[FACT_US_DIES]) { factSet(F, FACT_US_QUEUEKILLS, 1); F->v[FACT_US_DIES] = alone; }
  // (the rule: the mode in force, else the first whose `when` the facts hold -- with no opponent to read, the rule asking `enemy.none`;
  // else the first of the rules, so a board with nobody across still plays)
  // (THE OPENER: in a fight with no mode named, from the game's start until its chain is thrown or either board tops out -- garbage
  // landed above its top row, not garbage sent -- the opener's rule, big chains; then the mode the enemy's board picks)
  // (the opener named and a mode to follow it -- the profile's `then`, answer.c gb_then: at the top-out the named mode becomes that one,
  // nothing carried let go, as the opener gives way to the enemy's mode in a fight)
  // (THE OPENER IS OVER ONCE ITS PLAN IS THROWN -- the owner: the opener is the countdown's three seconds not wasted: one great plan,
  // never thrown away, then the mode: each chain thrown its longest link, the board's chain counter at its height before it ends,
  // counted where it is OPENER_LEAST or more; over at the first such chain thrown (OPENER_CHAINS), at OPENER_SUM, or a board topped out
  // first)
  if (decQ.b->chainCounter > openerChained) openerChained = decQ.b->chainCounter;
  else if (openerChained && decQ.b->chainCounter == 0) { if (openerChained >= OPENER_LEAST) { openerSum += openerChained; openerThrown++; } openerChained = 0; }
  int thrown = openerSum >= OPENER_SUM || openerThrown >= OPENER_CHAINS;
  // (THE OPENER ENDS AT THE EIGHT -- the owner: get every opener to chains adding up to eight, survival after: its chains add up, or the
  // enemy tops out, or our board is about to be lost -- within OPENER_LOST, no chain of ours falling: a board topped out and standing is
  // the opener's to carry on from, the garbage broken and the next chain built from it; set 86 combo_storm 7, the opener carried on to
  // the last frame and the board lost at 697)
  int ownFalling = decQ.b->chainCounter > 0 || (opFiredAt >= 0 && decQ.b->clock - opFiredAt <= OP_FIRE_HOLD && (cascadeLive(decQ.b) || popLeft(decQ.b) > 0));
  // (nor while its plan is still pressed: a plan the board is lost under before it fires is put down for survival, and the opener ends
  // at the decision after; set 86 combo_storm 7, the opener ended at 297 with its 3's trigger a swap away)
  // (nor while a line it began is still pressed -- a break of the garbage: set 86 large_garbage 2, the opener ended at 499 with its break a
  // swap from done, and at 513 the board stood 409 frames)
  // (nor while the next chain's design is pressed and fires before the board is lost, its swaps and the slab's pop still to come counted:
  // a chain falling is a board that cannot top out --
  // set 86 large_garbage 6, a 5 designed and pressed after the 3, put down at 69 frames for a dig that left nothing to build with)
  int nextFires = opKeepOn && openerSum > 0 && decQ.b->clock - opKeepAt <= 40 && (opKeepSeq.n + 1) * OPEN_SWAP_FRAMES + popLeft(decQ.b) < F->v[FACT_US_DIES];
  // (and a board fuller than it lives longest with -- the life table's peak, or the rows it and its garbage fill (filledRows) FULL_ROOM
  // short of the top, not saving up -- with garbage on it or on its way is one about to be lost too: set 147 factory 6 switching, the opener chasing its eight on 45 to 60 panels from 1909 to 2422, the board 91 to 233 frames from
  // its loss throughout, paused at 2461 with 62 left and lost at 2533)
  int fullUnder = !savingPanels && (garbageOn(decQ.b) || decQ.narr > 0 || decQ.b->ninc > 0) && (panelsOn(decQ.b) > lifePeakOf() ||
                  filledRows(&decQ, panelsOn(decQ.b)) >= (decQ.b->height ? decQ.b->height : 12) - FULL_ROOM);
  // (the full board's pause held off only by a chain of its own falling -- the game's chain counter -- or a line of its own pressed: under a
  // stream of garbage something is always popping after a break, and that is no chain of the opener's)
  int aboutLost = (F->v[FACT_US_DIES] > 0 && F->v[FACT_US_DIES] < OPENER_LOST && !ownFalling && !opLineOn && !carryOpener() && !nextFires) ||
                  (fullUnder && decQ.b->chainCounter == 0 && !opLineOn && !carryOpener());
  // (A BOARD ABOUT TO BE LOST PAUSES THE OPENER, never ends it -- the owner: carry on after the garbage is broken: the mode after it plays
  // while the board is lost within OPENER_LOST, its breaks the board's way out, and the opener takes up again once it stands -- its
  // chains, thrown before or after, add up to the eight; set 86 combo_storm 2, a 4 thrown, the opener ended, and a 5 at 1027 the mode's)
  openerPaused = aboutLost && !openerOver;
  // (and over once either board tops out -- the owner's modes table: the opener, a fight's start until either board tops out, its top row
  // reached as the engine has it: ours topped is the mode after it from then on)
  if (((theOpp.has && theOpp.out) || thrown || F->v[FACT_US_TOPPED]) && !openerOver) {
    openerOver = 1; openerAt = decQ.b->clock;
    if (nswitch && modeRule < 0) modeRule = modeAt(0);   // (switching: the schedule's first mode from the opener's end on)
    int ni = modeRule >= 0 && thenRule >= 0 ? namedRule(modeRule) : -1;
    if (thenRule >= 0 && ((ni >= 0 && theTables.r[ni].table == 2) || modeRule < 0)) modeRule = thenRule;
  }
  inOpener = !openerOver;
  int oi = -1;
  for (int i = 0; i < theTables.n && oi < 0 && !openerOver && !openerPaused && modeRule < 0; i++) if (theTables.r[i].table == 2) oi = i;
  int pausedRule = openerPaused ? (thenRule >= 0 ? namedRule(thenRule) : nswitch ? namedRule(modeAt(0)) : -1) : -1;
  int ri = oi >= 0 ? oi : pausedRule >= 0 ? pausedRule : modeRule >= 0 ? namedRule(modeRule) : chooseRule(F);
  // (THE MODE DEBOUNCED -- the owner: a board flickering at a line does not switch the mode back and forth: the enemy topped out calls
  // finish them at once; any other change of the mode the facts call is played once it has been called MODE_DEBOUNCE frames running)
  if (oi < 0 && modeRule < 0 && ri >= 0) {
    static int32_t steady = -1, cand = -1, candAt = 0, lastClk = -1; int32_t now = decQ.b->clock;
    if (now < lastClk) steady = cand = -1;
    lastClk = now;
    if (steady < 0 || ri == steady || (theOpp.has && theOpp.out)) { steady = ri; cand = -1; }
    else { if (cand != ri) { cand = ri; candAt = now; } if (now - candAt >= MODE_DEBOUNCE) { steady = ri; cand = -1; } else ri = steady; }
  }
  if (ri < 0 && !theOpp.has && theTables.n > 0) ri = 0;
  if (ri < 0) return 0;
  const Rule *rule = &theTables.r[ri];
  R->rule = ri;
  ruleNoEnemy = asksNoEnemy(rule);
  // (A GAME WITH GARBAGE IN IT: garbage on the board once this game, or on its way -- a stack topped by its own rise is none. The floor,
  // the searches' and the rank's, and the floor's raise are the next break's material; with no garbage ever, endless, they hold the stack
  // seven rows high at forty-seven frames a row)
  if (F->known[FACT_US_CONTACT] || decQ.narr > 0 || decQ.b->ninc > 0) garbageSeen = 1;
  int garbageGame = garbageSeen;
  R->keep = rule->keep.on ? rule->keep : theTables.keep; R->keepOn = R->keep.on && garbageGame;
  floorKeep = R->keep; floorKeepOn = R->keepOn; floorOf = decisionFloor;
  R->list = rule->list; R->end = rule->end;
  // (EIGHT AND UP -- the owner: 8x plus, 9s and 10s alike: in a list that asks combos and no chain, an entry of exactly eight asks eight
  // or more -- a two-column eight of 11 or 12 panels is the attack asked, never a combo outside the list taken out as a wasted three;
  // set 86 combo_storm 1, 261 of 277 eights taken out so)
  { int chain = 0; for (int i = 0; i < R->list.n; i++) if (R->list.aim[i].chain.op) chain = 1;
    if (!chain) for (int i = 0; i < R->list.n; i++) { Test *c = &R->list.aim[i].combo; if (c->op == OP_EQ && c->n == 8) c->op = OP_GE; }
    // (ANY COMBO BEFORE A THREE -- the owner: in finish them a three is the last resort, and every combo beats it: in a list that asks combos
    // and no chain, its entry of exactly four asks four or more, so a 7 meets the list as a 4 does and is never a combo outside it)
    if (!chain) for (int i = 0; i < R->list.n; i++) { Test *c = &R->list.aim[i].combo; if (c->op == OP_EQ && c->n == 4) c->op = OP_GE; } }
  // (WHAT THE OPENER STILL NEEDS IS ASKED -- the owner: a 6 and a 3 are the eight: with chains thrown, the opener's list asks a chain of
  // what is still needed in its place among its own entries, where none of them asks it)
  // (and under tall garbage, a chain of two that breaks it after the rest of the eight: its link breaks the slab chaining, the chain lives
  // while it pops, and the converted row comes down as its next link -- the second chain begun a pop sooner)
  // (the opener in force, or paused for the board's life: its chains still add up, and what it still needs is asked all the same)
  int opOn = !openerOver && (theTables.r[ri].table == 2 || openerPaused);
  opNeed = opOn ? imax(OPENER_LEAST, OPENER_SUM - openerSum) : 0;
  needKept = 0; needLost = -1;
  if (opOn && openerSum > 0) {
    // (in its place: before the first entry asking a shorter chain, unless one asks it already)
    int32_t need = imax(OPENER_LEAST, OPENER_SUM - openerSum), at = R->list.n, have = 0;
    for (int i = R->list.n - 1; i >= 0; i--) { const Test *t = &R->list.aim[i].chain; int32_t n = t->op == OP_GE ? t->n : t->op == OP_GT ? t->n + 1 : 0;
      if (!n) continue; if (n == need) have = 1; if (n < need) at = i; }
    if (!have && R->list.n < MAXAIMS) {
      Aim a; memset(&a, 0, sizeof a); a.chain.op = OP_GE; a.chain.n = need;
      for (int i = R->list.n; i > at; i--) R->list.aim[i] = R->list.aim[i - 1];
      R->list.aim[at] = a; R->list.n++;
    }
    if (tallGarbage(&decQ) && need > OP_TWO_UNDER && R->list.n < MAXAIMS) { Aim a; memset(&a, 0, sizeof a); a.chain.op = OP_GE; a.chain.n = OP_TWO_UNDER; a.brk = 1; R->list.aim[R->list.n++] = a; }
  }
  fillList(&R->list);
  R->guides = R->list;
  R->by = deadlineOf(F, rule);
  // (THE OPENER BEFORE THE GARBAGE: an opening chain fires before the next block lands, or it is not begun -- a chain the block lands on
  // spends the panels the board digs out with; one already begun is the line in progress, never dropped for the frame: rank.c judgeCand)
  if (oi >= 0 && ri == oi && decF.next != NOT_ASKED && decF.next > 0 && (R->by == NOT_ASKED || decF.next < R->by)) R->by = decF.next;
  // (below the material floor a step that clears and breaks nothing is out, as the judge drops it)
  R->belowFloor = garbageGame && R->keepOn && R->keep.t[KEEP_MATERIAL].op && !test(F->v[FACT_US_MATERIAL], R->keep.t[KEEP_MATERIAL]);
  theList = R->list; listOn = 1; decF.belowFloor = R->belowFloor;
  // (an eight is set up ahead wherever some mode asks one -- outcome.c twinAfter, rank.c 7d)
  twinWanted = 0;
  for (int i = 0; i < theTables.n && !twinWanted; i++) for (int k = 0; k < theTables.r[i].list.n; k++) { const Test *t = &theTables.r[i].list.aim[k].combo; if ((t->op == OP_GE || t->op == OP_GT || t->op == OP_EQ) && t->n + (t->op == OP_GT) >= 8) twinWanted = 1; }
  // (garbage on the board: the search asks every entry to break it too; garbage on it or topped out, the deadline is a break's -- before
  // the board dies; the rule's `by` is an attack's)
  R->under = !theTables.underIgnore && F->known[FACT_US_CONTACT];
  if (R->under) { for (int i = 0; i < R->guides.n; i++) R->guides.aim[i].brk = 1; R->end = 1; }
  decF.under = R->under;
  // (the owner: the reason is dying -- the rise tops the board out as surely as garbage lands on it, and the moves that keep it alive are
  // the same)
  R->dying = R->under || (F->known[FACT_US_DIES] && F->v[FACT_US_DIES] > 0 && F->v[FACT_US_DIES] < HORIZON + REST);
  // (time attack's own line: the rise is never still, so at level 11 a board under eight rows is within HORIZON + REST of its top all
  // the time; the raise, the design and the hold give way to the board's life inside TA_DANGER frames only)
  R->taDying = R->under || (F->known[FACT_US_DIES] && F->v[FACT_US_DIES] > 0 && F->v[FACT_US_DIES] < AT_LEVEL(TA_DANGER));
  // (and after its entries, the one rule's three that breaks (rules.c withRule): the list as the board asks it, the searches' and the
  // rank's alike)
  // (the rank's list is the mode's as written -- a combo of eight is ranked before one of six whatever the searches are led toward)
  R->asked = R->guides;
  if (R->under) guideShort(&R->guides);
  // (A THREE IS FOR SURVIVAL in the modes that name what they throw -- the owner: in finish them no three unless it is absolutely
  // necessary; fill always extends and lines up its chains: there every entry the mode asks, breaking garbage or not, comes before the
  // three that breaks; the order's survival keys, before any entry, are where a three is necessary)
  rankFill = fillN != NOT_ASKED; rankFillN = fillN; askedThree = askedAttack0 = -1;
  // (FILL'S BREAK UNDER GARBAGE is a chain of its list or a three -- the owner: fill plays chains, never combos. A combo that breaks is
  // outside the list: the order's survival keys take it where it lives longer, the attack first puts a line sending nothing before it)
  if (R->under && (finishAsked() || rankFill)) {
    askedAttack0 = R->asked.n; withAttacks(&R->guides, &R->list); withAttacks(&R->asked, &R->list);
    if (askedAttack0 >= R->asked.n) askedAttack0 = -1;
    askedThree = R->asked.n; withRule(&R->guides); withRule(&R->asked);
    if (askedThree >= R->asked.n) askedThree = -1;
  } else if (R->under) {
    askedThree = R->asked.n; withRule(&R->guides); withRule(&R->asked);
    if (askedThree >= R->asked.n) askedThree = -1;
    askedAttack0 = R->asked.n; withAttacks(&R->guides, &R->list); withAttacks(&R->asked, &R->list);
    if (askedAttack0 >= R->asked.n) askedAttack0 = -1;
  }
  // (A LIST ENDED BY "default" -- every list under garbage -- falls back to the default's own move when none of it can be made: the
  // break search looks off it when it finds no break within it (breakSearch), the searches that aim keep to it, and the order takes a
  // line off it only by living where nothing within it does)
  R->topped = !!F->v[FACT_US_TOPPED]; R->breakWaits = !!F->v[FACT_US_BREAKWAITS];
  // (SAVING UP PANELS, as the raise holds a band: begun topped with four rows' worth of panels or fewer, and kept until the board holds
  // eight rows' worth and the panels sure to make the list's largest combo ((size - 1) x colours and one); then it spends again)
  {
    int32_t colours = decQ.b->colors > 0 ? decQ.b->colors : 1, panels = panelsOn(decQ.b), big = 3;
    for (int i = 0; i < R->list.n; i++) { const Test *t = &R->list.aim[i].combo; if (t->op == OP_GE || t->op == OP_EQ || t->op == OP_GT) big = imax(big, t->n + (t->op == OP_GT)); }
    int32_t low = DIAL(SAVING_BELOW), high = imax((big - 1) * colours + 1, DIAL(SAVING_UNTIL));   // (4 and 8 rows of W: the settings' saving_below, saving_until)
    if (!savingPanels && R->topped && panels <= low) savingPanels = 1;
    else if (savingPanels && panels >= high) savingPanels = 0;
    R->saving = savingPanels;
    // (the board fuller than it lives longest with -- the life table's peak -- and not saving: while the owner's band saves panels up,
    // the band decides, never the table)
    // (never under tall garbage, on the board or on its way: a slab of OP_TALL rows or more comes off a row a break, and the panels are
    // what each break is made of -- set 147 large_garbage 7 fill, 39 panels cleared to 17 under a twelve-row slab, no break left in them)
    int tallOn = tallGarbage(&decQ);
    R->full = DIAL(FULL_ON) && !savingPanels && !tallOn && panels > lifePeakOf();
    // (and a board the garbage told of fills: the panels' rows, the rows of garbage on it and a row for each row of every block on its way
    // or queued, FULL_ROOM rows or fewer short of the top -- set 143 combo_storm 8 switching, 33 panels and seven blocks four wide told,
    // the board lost 102 frames on while the list's lines held and cut)
    if (DIAL(FULL_ON) && !savingPanels && !tallOn && !R->full) R->full = filledRows(&decQ, panels) >= (decQ.b->height ? decQ.b->height : 12) - FULL_ROOM;
  }
  if (R->under || R->topped) R->by = NOT_ASKED;
  // (ready: garbage on its way and none on the board -- the frames until the next block lands, 0 for one queued to drop once settled)
  R->readyAt = NOT_ASKED;
  if (!R->under) { for (int i = 0; i < decQ.narr; i++) if (R->readyAt == NOT_ASKED || decQ.arr[i].at < R->readyAt) R->readyAt = decQ.arr[i].at; if (R->readyAt == NOT_ASKED && decQ.b->ninc) R->readyAt = 0; }
  // (the opening raise: until garbage first reaches the board, below `to` rows and no chain running -- and after it, the rules' material
  // floor kept by raising, a reserve: below it, not topped, the panels under `to` -- garbage on them aside, a slab is no panel to break
  // with -- the rows the next break is made of brought in)
  int32_t to = rule->raiseTo ? rule->raiseTo : theTables.raiseTo;
  int opening = !gambitHit && !F->known[FACT_US_CONTACT] && !R->topped && decQ.b->clock < OPENING_RAISE;
  // (and A LOW STACK: under LOW_ROWS rows of panels, not topped, it is raised all the same -- the owner's rule: below six rows, raise high;
  // in a game garbage has reached or is on its way to -- the owner: the opener raise changed only where it kills, and with no garbage
  // ever it does: endless at level 11, 15 of 28 raising, 25 of 28 not)
  int refill = !opening && garbageGame && (R->belowFloor || panelTop(decQ.b) < LOW_ROWS) && !R->topped;
  // (and FINISH THEM'S RAISE: the eights it fires need rows to sort -- three to five tall in two columns side by side -- so a stack
  // under LOW_ROWS is raised to FINISH_ROWS in a game garbage has not reached too; set 86 endless, a stack of four rows cleared by 4s
  // and 6s, no eight in reach in four decisions of five)
  int finishRefill = !opening && !refill && !garbageGame && finishAsked() && panelTop(decQ.b) < LOW_ROWS && !R->topped;
  if (finishRefill) { refill = 1; if (!rule->raiseTo || rule->raiseTo > FINISH_ROWS) to = FINISH_ROWS; }
  // (TIME ATTACK'S RAISE: no design being built and the stack under its top -- the owner: flatten, raise to the top, then the chain; no
  // garbage is coming, so the rows are raised as they are, never held to a break's readiness. The top is TA_TOP less each row the tallest
  // column stands over the shortest past TA_EVEN: an uneven stack raised to TA_TOP puts its tallest column where the rise ends it)
  int32_t taTo = TA_TOP - imax(0, evenOf(decQ.b) - TA_EVEN);
  int taRaise = ruleNoEnemy && !opening && !refill && !R->topped && !R->taDying && !taOn && panelTop(decQ.b) < taTo;
  if (taRaise) to = taTo;
  raiseRefill = refill; raiseOpening = opening; raiseTo = to;
  int32_t rowsUp = to - (opening ? fullTop(decQ.b) : panelTop(decQ.b));
  raiseRows = rowsUp;
  R->low = to && (opening || refill || taRaise) && rowsUp > 0; R->up = R->low && !cascadeLive(decQ.b) && canRaiseNow;
  raiseWhyNot = !R->belowFloor || R->up ? 0 : (R->topped ? 1 : 0) | (!canRaiseNow ? 2 : 0) | (cascadeLive(decQ.b) ? 4 : 0) | (opening ? 8 : 0) | (rowsUp <= 0 ? 16 : 0);
  refillAsked = refillReady = refillAlive = 0; raiseWait = 0; opRaiseLog[4] = 0;
  // (THE FLOOR'S RAISE, TIMED: a board busy now -- a cascade, panels moving, the shake -- is one the engine would not raise; it is run on,
  // left alone with the garbage shown landing as the game lands it, to the first frame it would (search/ready.c raiseOpenIn), and the
  // raise is judged on that board and pressed then)
  Question rq = decQ;
  // (and THE OPENING'S RAISE, TIMED THE SAME: the owner -- raise up to 11 before the first garbage; a chain begun first holds the raise
  // shut until it ends, and the garbage lands on the board short of it: set 86 combo_storm 5 fill, the raise asked from 192 and never
  // pressed, the chain's links spending the panels 36 to 11, the board lost at 766; the players raise in the first second, then build)
  if ((refill || opening) && R->low && !R->up && !clockOut()) {
    if (!raiseWaitBoard) raiseWaitBoard = nb_new();
    int32_t w = raiseWaitBoard ? raiseOpenIn(&decQ, RAISE_WAIT, raiseWaitBoard) : NOT_ASKED;
    if (w > 0) {
      rq.b = raiseWaitBoard; rq.holdLeft = 0; rq.holdStarted = 0;
      rq.narr = 0; for (int i = 0; i < decQ.narr; i++) if (decQ.arr[i].at > w) { rq.arr[rq.narr] = decQ.arr[i]; rq.arr[rq.narr++].at -= w; }
      rowsUp = to - panelTop(raiseWaitBoard);
      if (rowsUp > 0) { R->up = 1; raiseWait = w; }
    }
    if (!R->up) refillAsked = -(w == NOT_ASKED ? 1 : 2);   // (asked, and the stack takes no raise within RAISE_WAIT: -1, or nothing to raise once it does: -2)
  }
  // (the raise is held for as many rows as leave the board a plan once everything the game shows has landed -- and alive while they rise)
  if (R->up) {
    double l = leftMs(); if (l < 1) l = 1;
    raiseOpens = opening;
    int32_t rows = taRaise ? taRaiseRows(rq.b, rowsUp, AT_LEVEL(TA_STAND)) : raiseReady(&rq, rowsUp, l < RAISE_MS ? l : RAISE_MS);
    // (THE FLOOR'S RAISE ON A BOARD TOO SHORT TO BREAK: below the floor, no row count leaves a break once everything lands -- the panels
    // a break is made of are what the board lacks -- so the rows the board lives through once everything lands are raised all the same:
    // the panels are the next break's material, and the opening's raise is held to readiness, never the floor's)
    // (and THE OPENER'S RAISE, the same -- the owner: the opener raises the moment it is flat; its plan is built on the board raised and
    // fired before the block lands, so the readiness it is held to is its own, not the raise's)
    refillAsked = refill ? rowsUp : 0; refillReady = rows; refillAlive = raiseAlive;
    int opRaise = opening && R->rule >= 0 && theTables.r[R->rule].table == 2;
    if (rows <= 0 && (refill || opRaise)) rows = raiseAlive;
    // (and, the opening's raise and the floor's alike: garbage on its way or on the board, never more than the board lives through once
    // it lands -- a raise ends the stop the board is held up by -- and never the stack's top, garbage on it counted, up to the top row: a
    // raise into the garbage is a death)
    if ((rq.narr > 0 || R->under) && rows > raiseAlive) rows = raiseAlive;
    { int32_t h = rq.b->height ? rq.b->height : 12; rows = imin(rows, h - 1 - fullTop(rq.b)); }
    if (opening) { opRaiseLog[0] = rowsUp; opRaiseLog[1] = rows; opRaiseLog[2] = raiseAlive; opRaiseLog[3] = raiseFirstOnly ? -rq.narr : rq.narr; opRaiseLog[4] = 1; }
    // (the opening's raise a row a decision: the next decision looks again, and garbage told of meanwhile stops it where the board lives
    // through it -- set 86 large_garbage 2 finish: four rows raised at 192 in one go, a tall block told of at 209, the board lost at 744)
    if (opening && rows > 1) rows = 1;
    // (and the opening's raise never takes the tallest column past OPEN_TOP rows -- the owner: the opener raise changed only where it
    // kills: set 147 combo_storm 8 fill, a start whose right column stood seven rows raised twice to nine, six blocks four wide landing
    // on it at 455, the board lost by 900 in four runs of six; set 147 combo_storm 3 fill, six rows raised to seven at 192, the first wave
    // broken into panels at 378 and the second landing at 526 on 51 of them)
    if (opening) rows = imin(rows, (openTop >= 0 ? openTop : OPEN_TOP) - panelTop(rq.b));
    if (rows <= 0) { R->up = R->low = 0; raiseWait = 0; } else to = fullTop(rq.b) + rows;
  }
  // (THE RAISE AFTER THE RISE'S THREE IS BROKEN UP -- the owner: even on a raise it is preventable: a raise brings the rising row up under
  // a column it makes a three of, breaking nothing (judge.c riseThree). The decision is asked as if no raise were due, and where it
  // presses a swap breaking the column up (riseBroke), the raise comes at the next decision; where it does not, the raise is pressed as
  // asked. A three the board carries into a chain is raised into)
  riseRaiseHeld = 0;
  if (R->up && decQ.b->chainCounter == 0) { int c = riseThree(decQ.b); if (c > 0 && riseChainOf(decQ.b, c) < 2) { R->up = 0; riseRaiseHeld = 1; } }
  R->to = to;
  R->pop = popLeft(decQ.b) > 0;
  // (what the board left alone makes while a chain falls or a slab pops, as the game counts it -- for the log)
  ownChainBy = ownChainN = 0;
  if (cascadeLive(decQ.b) || R->pop) {
    ownChainOf(&decQ);
    Outcome a = leftAlone();
    if (!a.dead) { R->aloneChain = a.j.chainAll; Made z = { 0, 0, 0, 0 }; R->aloneOut = !fitsList(&R->list, z, &a.j, 0); }
  }
  return 1;
}

// 2-4. PROPOSE, JUDGE AND RANK: every candidate offered -- the hold among them -- judged by its outcome and put in the one order. With
// none that lives and time left, the survival search proposes its line too.
#define MAXCANDS 128
#define NINTENT 4   // the intentions a decision keeps (keepIntents)
#define NROUTE 10   // the routes a decision judges (routeJudged)
#define PROPOSED (2 * MAXCANDS)   // what the proposers may offer; past MAXCANDS, every play keeps its share (fairShare)
static Cand theCands[PROPOSED];
static int32_t cappedN;   // the candidates left unjudged past MAXCANDS, a decision (the log's capped=)
// EVERY PROPOSER ITS SHARE: past MAXCANDS, the candidates are taken a play at a time -- each play's first, then each play's second, in the
// order each offered them -- so a proposer offering last is never the one cut; how many are left, counted
static int fairShare(Cand *c, int n, int cap) {
  cappedN = n > cap ? n - cap : 0;
  if (n <= cap) return n;
  static Cand kept[MAXCANDS]; static uint8_t taken[PROPOSED];
  memset(taken, 0, sizeof taken);
  int k = 0;
  while (k < cap) {   // (a round: each play's next)
    int seen[NPLAYS] = { 0 }, any = 0;
    for (int i = 0; i < n && k < cap; i++) {
      if (taken[i]) continue;
      int p = c[i].play;
      if (seen[p]++ != 0) continue;
      kept[k++] = c[i]; taken[i] = 1; any = 1;
    }
    if (!any) break;
  }
  for (int i = 0; i < k; i++) c[i] = kept[i];
  return k;
}
#define NSTRIP 24   // the lines judged again with one swap left out or moved aside that waste no three (THE THREE TAKEN OUT)
#define STRIP_LINES 3   // the best lines that waste a three, each judged again so
#define STRIP_TAIL 3    // and each ended short, a swap fewer at a time, at most this many times (THE LINE ENDED SHORT)
#define STRIP_MS 16     // (the judging's time for each line judged so: a line's judging, its life with it, takes about this)
static Judge theJudged[MAXCANDS + 4 + NINTENT + NROUTE], *order[MAXCANDS + 6 + NINTENT + NROUTE + NSTRIP], stripped[NSTRIP];
static int32_t orderN;   // (the lines in the order the move was picked from: decide's n)
static int32_t phaseMs[3];
static Outlived svJob; static int32_t svJobDone;   // (the survival search already searched on a worker: answer.c breakJob)
static Outlived svMain; static int32_t svMainSet, svDoomed;   // (and searched on the decision's own thread where the question says the last answer found nothing living: answer.c)
static int carriedCand(const Read *R, Cand *k, int *wait);
static int32_t carryFree;   // (the line in progress judged whatever the clock says, this decision: the log's cfree=)
static int32_t carryCommitted;   // (the frame loop presses the line in progress on whatever this decision answers: the question's committed)
static int carryAsAny;   // (the line in progress begun for a break its rest no longer makes: offered as any line, not carried -- carryNone 38)
static void pvKeep(const Judge *k, int first, int32_t qid); static int32_t pvSet, pvId, pvNew, pvKind, pvV[5];   // (pvKind: 0 not asked, 1 same, 2 not played, 3 the line ends past this frame, 4 lost, 5 clock, 6 rows, 9 a cell -- pvV its row, column, field, foreseen, real -- 10 a head field -- its index in pa.c HEAD from 1, foreseen, real -- 11 the rise timer, thousandths)
static int32_t carryRule(void);   // (the mode the line in progress was begun in)
static int carriedFromReady(void), carryWaitsOut(void);
static void readySpread(int n), readyStop(void);
static int keptJudged(const Read *R, int n), routeJudged(const Read *R, int n);
static const Judge *carriedJ;   // the line in progress among the ranked, for the log
static const Judge *carryCrossJ;   // the line in progress begun in another mode, offered as any line (carryNone 23)
// (THE OPENER'S LINE IN PROGRESS -- the owner: the opener is one continuous string; only a line no longer possible is put down: the
// carried line, whatever the filters after its judging take out, while it lives or presses its last swap before the next block lands)
static const Judge *opCarried;
static int32_t carrySave;   // (the line in progress was begun on a three let through as the save: carryOf -- it keeps that leave while it is carried on)
static int32_t carryTwo;   // (and begun on a 2x let through: it keeps that leave too)
static const Judge *strippedCarry;   // (the line in progress without the swap that makes its three: THE THREE TAKEN OUT)
// THE BOARD AFTER A LINE AND THE BEST ON (contLostOf): the line played to its end, the survival search asked of the board it leaves with
// the garbage still on its way, for `give` ms (SAVE_MS at most, an equal part of the decision's own time each); the frame that board is lost, 1e9 if it lives, -1 if
// it could not be asked. The hold's board is the board left alone. A line lost before its end is lost where the judge saw it lost, and a
// board the search finds no line on is lost where it is lost left alone.
#define SAVE_MS 10
#define SAVE_KEEP_MS 4
static int32_t saveAsked, saveNot, saveOk;   // (saves asked of the survival search this decision, the threes it found not needed, and whether it found one needed: the log's, and the frame loop's count)
static int32_t saveBlind;   // (a three kept as the save because the save check gave no answer this decision: the log's)
static double saveCw = -1, saveCk = -1;
static Judge svEarlyJ; static int32_t svEarly;   // (the survival line judged before the lines proposed, on a dying board: the log's svFirst=)
static Judge svAltJ; static int32_t svAltUsed;   // (the survival search's next answer judged in the first's place: which, 0 none -- the log's svAlt=)
static double svLost = -1; static int32_t svClean, svWaste[3];   // (svWaste: the survival line dropped as a three wasted -- rank.c wasteWhy, its threes, those followed through: the log's svw=)   // (the survival search's loss from now this decision, and whether its line wastes no three: the save's other side)
static double saveRoomMs(void) { return C2.due ? C2.due - C2.margin - nowMs() : 1e9; }
#define CONT_LINES 6   // (the lines judged with the survival search run on after them, a decision: decide.c, the life after the line)
#define COMBO_TIMED 3   // (the combo lines judged pressed later, a decision: decide.c, the combo timed for its stop)
#define COMBO_WAIT 30   // (the frames between the waits tried)
#define COMBO_WAIT_MAX DIAL(COMBO_WAIT_MAX)
static int32_t comboTimed;   // (the frames waited for a combo this decision, 0 none: the log's timed=)
#define CUT8_LINES 4   // (the combos so tried a decision)
#define CUT8_MS 4      // (the judging's time for each eight tried with one swap more: decide.c, the eight without its chain)
#define CONT_MS 6      // (the survival search's time for each)
static int32_t contAsked;   // (the lines so judged this decision: the log's cont=)
// (READY FOR THE NEXT BLOCK, asked of each line where none lives: how many answered a break, none, or were not answered -- the clock, or
// no next block told -- the log's rn=)
static int32_t rnSeen[3];
static double contLostOf(const Judge *J, double give) {
  static Board *eb; if (!eb) eb = nb_new();
  if (J->o.dead) return J->o.lostAt >= 0 && J->o.lostAt != FOREVER ? (double)J->o.lostAt : -1;
  if (!eb) return -1;
  endNoKeep = 1;
  const Board *e = J->hold ? lineEnd(0, 0, 0) : lineEnd(J->k.seq, J->k.nseq, J->settled);
  endNoKeep = 0;
  if (!e) return -1;
  cloneBoard(eb, e);
  int32_t dt = imax(0, eb->clock - decQ.b->clock);
  Question q2 = decQ; q2.b = eb; q2.holdLeft = 0; q2.holdStarted = 0; q2.narr = 0;
  for (int a = 0; a < decQ.narr; a++) if (decQ.arr[a].at > dt) { q2.arr[q2.narr] = decQ.arr[a]; q2.arr[q2.narr++].at -= dt; }
  // (the moves after the line are pressed out of the window the line leaves, at the frame it ends: core/nodes.h winPast)
  winPast = dt; winGone = J->hold ? 0 : J->o.j.spent;
  Outlived c = outlive(&q2, HORIZON + REST, REST, give, OUT_DEPTH, 30);
  winPast = 0; winGone = 0;
  int32_t lost = c.set ? c.lostAt : diesIn(&q2, HORIZON + REST);
  if (lost < 0) return -1;
  return lost == FOREVER ? 1e9 : (double)dt + lost;
}
// THE BOARD PLAYED ON (the owner: there is no death -- plans/gambit-infra.md G): where nothing lives, each line, the hold too, is played
// on from the board it leaves to the horizon by one fixed policy: a break in reach pressed
// (search/break.c breakNearLine); else, where the board left alone is lost within a break's time, the nearest four (search/break.c
// clearNearLine: never a three, which the press guard refuses); else the garbage let down off the columns it rests on (propose.c letDownLineOf); else the tallest column's top walked
// onto a lower neighbour (propose.c levelLine); else PLAY_WAIT frames left alone. Each swap is pressed
// out of the window the line leaves, as the judge presses it. The frame that board is lost is the line's played life (Judge.played: from now, FOREVER alive at the
// horizon); the hold's policy begins once the next decision can press (HOLD_GAP). The order puts the later played life first among
// lines that do not live (rank.c), and the policy's own move is offered as a line, so what the scores count on is always there to press.
#define PLAY_STEPS 24   // the policy's moves at most, a line played on
#define PLAY_WAIT 24    // the frames left alone where the policy has nothing to press
#define PLAY_MS 4       // the time each line's playing on has
#define PLAY_LINES 10   // the lines played on a decision, the hold and the policy's own move besides
#define HOLD_GAP 16     // the frames until the next decision presses, for the hold
#define PLAY_SETTLE 12  // the frames a move's board is let settle at most before the next (a reaction): a board that never comes to rest is played on as it is
static int32_t playAsked, playOut, playBeat, playOffered;   // (lines played on this decision, those the clock left unanswered, those that outplayed the hold, the policy's move offered: the log's pl=)
static int32_t playTopLog = NOT_ASKED;   // (the played life of the line on top: the log's pl=)
// (THE POLICY'S MOVE ON THE BOARD AS IT STANDS, offered as a line: a break in reach, else the garbage let down, else the stack levelled)
static int policyLine(const Board *b, int32_t *line) {
  if (garbageOn(b)) { int nl = 0; if (breakNearLine(b, line, &nl) < NEAR_MISS && nl > 0) return nl; }
  int nl = letDownLineOf(b, line, 0);
  if (nl > 0) return nl;
  return levelLine(b, line, 1);
}
static LOCAL Ctx *playedCtx;
// (the board of q played on from its root, `wait` frames left alone first, to `to` frames from its root: the frame it is lost, FOREVER
// alive at `to`, NOT_ASKED no answer -- the clock, or `until`)
static int32_t playedOn(const Question *q, int32_t wait, int32_t to, double until) {
  Ctx *x = playedCtx = ctxOf(playedCtx);
  int nd = rootOf(x, q);
  if (nd < 0) return NOT_ASKED;
  int32_t acts = 0;
  #define PLAYED_STEP(w_) do { int w__ = (w_); if (w__ == STEP_DEAD) return deadAt; if (w__ < 0) return NOT_ASKED; nd = w__; } while (0)
  if (wait > 0) PLAYED_STEP(step(x, nd, MK_LONG, 0, 0, wait));
  for (int s = 0; s < PLAY_STEPS; s++) {
    if (nowMs() >= until) return NOT_ASKED;
    PLAYED_STEP(step(x, nd, MK_SETTLE, 0, 0, imax(1, imin(PLAY_SETTLE, to - NODE(x, nd)->t))));
    if (NODE(x, nd)->dead) return NODE(x, nd)->t;
    if (NODE(x, nd)->t >= to) return FOREVER;
    const Board *b = ensureBoard(x, nd);
    if (!b) return NOT_ASKED;
    int32_t line[MAXPATH];
    int nl = 0, pressed = 0;
    if (garbageOn(b)) { int k = 0; if (breakNearLine(b, line, &k) < NEAR_MISS && k > 0) nl = k; }
    // (no break in reach and the board left alone lost within a break's time: no break comes in time, and the nearest four is the life
    // (search/break.c clearNearLine) -- pressed as late as that, so a line is never put first for panels spent sooner than they need be)
    if (!nl) {
      int32_t la = lostAlone(x, nd, NODE(x, nd)->t + rankSave);
      if (la == NOT_ASKED) return NOT_ASKED;
      if (la != FOREVER && (b = ensureBoard(x, nd))) { int k = 0; if (clearNearLine(b, line, &k) < NEAR_MISS && k > 0) nl = k; }
    }
    if (!nl && (b = ensureBoard(x, nd))) { nl = letDownLineOf(b, line, 0); if (!nl) nl = levelLine(b, line, 1); }
    for (int i = 0; i < nl; i++) {
      const Board *pb = ensureBoard(x, nd);
      if (!pb) return NOT_ASKED;
      int32_t left = pressAllowance >= 0 ? allowLeftAt(NODE(x, nd)->t, acts) : HOLDTIGHT + 1;
      int a = actionsFor(pb->curRow, pb->curCol, CR(line[i]), CC(line[i]), left);
      if (pressAllowance >= 0 && a > left) break;
      int w = step(x, nd, MK_SWAP, CR(line[i]), CC(line[i]), 0);
      if (w == STEP_DEAD) return deadAt;
      if (w < 0) { if (clockOut()) return NOT_ASKED; break; }   // (a swap the board refuses: the line stops there)
      acts += a; nd = w; pressed++;
    }
    if (!pressed) PLAYED_STEP(step(x, nd, MK_LONG, 0, 0, imax(1, imin(PLAY_WAIT, to - NODE(x, nd)->t))));
  }
  #undef PLAYED_STEP
  return lostAlone(x, nd, to);
}
// (a judged line played on from the board it leaves, at the frame it ends, out of the window it leaves; the hold from the board as it
// stands now, left alone HOLD_GAP frames first: the frame from now its board is lost, FOREVER alive at the horizon, NOT_ASKED no answer)
static int32_t playedLostOf(const Judge *J, double give) {
  static Board *pb; if (!pb) pb = nb_new();
  if (J->o.dead) return J->o.lostAt >= 0 && J->o.lostAt != FOREVER ? J->o.lostAt : NOT_ASKED;
  if (!pb) return NOT_ASKED;
  endNoKeep = 1;
  const Board *e = J->hold ? decQ.b : lineEnd(J->k.seq, J->k.nseq, J->settled);
  endNoKeep = 0;
  if (!e) return NOT_ASKED;
  cloneBoard(pb, e);
  int32_t dt = imax(0, pb->clock - decQ.b->clock);
  Question q2 = decQ; q2.b = pb; q2.holdLeft = 0; q2.holdStarted = 0; q2.narr = 0;
  for (int a = 0; a < decQ.narr; a++) if (decQ.arr[a].at > dt) { q2.arr[q2.narr] = decQ.arr[a]; q2.arr[q2.narr++].at -= dt; }
  winPast = dt; winGone = J->hold ? 0 : J->o.j.spent;
  int32_t lost = playedOn(&q2, J->hold ? imax(0, HOLD_GAP - dt) : 0, imax(1, HORIZON + REST - dt), nowMs() + give);
  winPast = 0; winGone = 0;
  if (lost == NOT_ASKED || lost == FOREVER) return lost;
  return dt + lost;
}
static const Judge *openHold;   // (the decision's hold, for the opening's reserve: set before it is read)
static int openingSpends(const Judge *J) {
  if (!inOpener || decF.under || !J || J->hold || J->apBroke > 0 || pressAllowance < 0) return 0;
  // (only while holding is safe: the hold standing NEAR_LOSS breaks' time, and never over a line that lives beside a hold that does not
  // -- the reserve is for the garbage to come, never the board's life now)
  const Judge *H = openHold;
  if (!H || H->o.dead || (!H->o.lives && diesAt(H) < NEAR_LOSS * rankSave) || (J->o.lives && !H->o.lives)) return 0;
  return allowLeftAt(rankSave, lineWalk(J)) < BREAK_WALK + DIAL(OVER_MARGIN);   // (OVER_MARGIN, below)
}
static int32_t noopWaits;   // (swaps of the line played handed on as a wait: a swap and its swap back -- playOf)
static int32_t putOffCut;   // (clears taken out for blocks that have not landed: the log's)
static int32_t twoDropped, windowCut;   // (lines taken out as a 2x not taken to three -- the log's)
static int32_t twoWhy; static double twoLostLog, twoKeptLog;   // (what let the 2x rule take one out: 1 a line kept lives, 2 one is lost a break's time on, 3 the 2x is lost no later -- the log's)
static int32_t samesTrimmed;   // (the line played judged again without its swaps of one colour -- the log's)
static int32_t opGrew;   // (the opening grown this decision: 1 for its plan, 2 grown only, the stack being raised -- the log's)
static int32_t chainUp, chainNow, chainAfter;   // (the opener's second hand this decision: 2 a trigger fired, 1 a set-up pressed, -1 turned down; the trigger chain before and after: the log's)
#define OP_TRY_LOG 8
#define OP_NEXT_SHARE 0.5   // (the share of a decision's time the next chain's design is searched in)
#define OP_NEXT_COST 20   // (a swap's worth in the next chain's design: a 3 kept to some eleven swaps -- a long build is pressed late, its board lost under a slab before it fires)
static int32_t opNextCut, opNextCutCell, opNextSeq[16], opNextSeqN; static char opNextRows[200];   // (an unjudged design: the swap cut at and its cell, its swaps, the board -- the log's ndcut=)
static int32_t opNextCh, opNextLen, opNextMs, opNextDrop;   // (opNextDrop: an unjudged design's drop (rank.c DROP_*) * 10 + its cut's why)   // (and its chain designed, its swaps)
static int32_t opNextDesign;   // (the next chain designed this decision: its chain as judged; -1 none designed, -2 short of the need, -3 not judged, -4 its board lost -- the log's nd=)
static int32_t carryWaste[9];   // (the line in progress taken out as a wasted three: why (rank.c wasteWhy), its whole chain, the board's own, its threes, lost -- the log's waste=)
static int32_t carrySaveOf[7];   // (and as the save test read it (isSave): the latest kept loss, its own (diesAt), raw (lostAt), cut short, rise made, kept lives, wastes a three -- the log's csv=)
static int32_t opTryLog[OP_TRY_LOG][8], opTryN, opTrySeq[3][OP_DEPTH + 1], opTrySeqN[3];   // (the opener's plans judged: pass, swaps, planned chain, judged chain, fire frames from now, verdict -- the log's opTries=)
static int32_t opKept;   // (the opener's plan played over a line ranked above it for a later loss: the log's opKept=1)
static int32_t opLinkCands, opLinkBest;   // (the lines ranked this decision whose break is a chain's link, and the longest chain of them: the log's linkCands=)
static int32_t amidDropped; static double amidBest;   // (lines among the slabs that break nothing, not played, and the latest own loss of them -- the log's amid=count/lost)
static int32_t opSpent, opSpentMat, opSpentHeld;   // (the opener's chains refused for spending the board: 1 the extension, 2 the link, 4 the second chain, 8 a set-up while it lands; the panels the last refused leaves once landed, and holding's -- the log's spent=)
static int32_t opFallBar, opFallExt, opFallSeen, opFallTop, opFallDead, opFallWay, opFallLink, opFallLinkCh;   // (opFallWay: 1 the extension to the eight, 7 the line that keeps the board over an extension short of it that loses it, 2 a second chain that adds to it, 3 an extension short of it, 6 garbage broken by a link, 5 the garbage broken
                                                                                   // for the next chain, 4 a set-up short of it)
static int32_t opFallLine[8][6], opFallLineN;   // (each extension under the fall: its swaps, those the judge pressed, its chain as judged, lost, its chain as its search said, the frames to its loss -1 living: the log's fallLines=)   // (and the extensions in the order: how many, the longest judged chain of those not lost, those lost)   // (under the falling chain: the chain the hold reaches, the extension's played, 0 none -- the log's fallBar=)
static int32_t opTried, opFallHeld, opFalling, opFallAt = -1, opFiredAt = -1;   // (the opening plans judged this decision; the lines the opener's falling chain held off this decision: the log's; the opener's chain still falling)
static int32_t carryBeganAt = -1, carryBeganPlay = -1;
// (an extension of the falling chain: a line played as one -- PLAY_EXTEND, or PLAY_LINEUP, the same search's lines while a garbage slab
// pops beside the chain -- or the line in progress begun as one)
// (an extension of the chain falling: an extend or a lineup, or the line in progress begun as one -- or begun as finish's entry, the chain
// it fired still falling when the mode turns back to the opener: run 4148 combo_storm 6, 563, the entry's 8 in progress, lost at 366,
// passed for an extend's 5 lost at 231, the board lost at 804)
static int opExtLine(const Judge *J) { int p = J->k.play; int b = carryBeganPlay; return p == PLAY_EXTEND || p == PLAY_LINEUP || ((J->carried || J == carryCrossJ) && (b == PLAY_EXTEND || b == PLAY_LINEUP || b == PLAY_ENTRY)); }
// (an eight still loaded on the board the line ends on -- one swap from firing)
static int loadedAfter(const int32_t *seq, int n) {
  static Board *eb; if (!eb) eb = nb_new(); if (!eb) return 0;
  const Board *e = lineEnd(seq, n, 0);
  if (!e) return 0;
  cloneBoard(eb, e);
  return twinCostOn(eb) == 0;
}
// (lost sooner than a line offered, as the answer's own check reads it -- answer.c sooner: one offered is lost later, its walk charged,
// and not alike)
static int soonerThanOffered(const Judge *J, Judge **order, int n) {
  for (int q = 0; q < n; q++) { const Judge *K = order[q]; if (K == J || K->o.dead) continue;
    if (!(K->o.lives || lostOf(K) > lostOf(J))) continue;
    if (K->o.lives ? !J->o.lives : (!J->o.lives && !lostAlike(J, K) && !(walkTurns(J, K) && diesAt(J) > diesAt(K)))) return 1; }
  return 0;
}
static int32_t fourOffered;   // (the nearest four offered where nothing lives this decision: the log's)
static const Judge *fourOf;   // (and its judging, while the order holds it: the log's four= -- 2 kept by the waste cut, its combo, its threes owed, its loss)
static int32_t fourLog[4];
// (why each waiting-time move was turned down, counted: 0 none built, 1 judged no move, 2 lost sooner or dead, 3 a wasted three, 4 a
// chain cut short, 5 the reserve spent, 6 a swap back, 7 past the reach, 8 the opening's reserve, 9 not judged in time, 10 its walk past
// the actions left, 11 its swap not there to make, 12 its first swap waiting past the reaction (judge.c cutWhy) -- the log's idleWhy=
// when none passed; and for a line's wait, 1 not ahead of the line's own swaps, 3 makes less, 4 lives less, 5 a wasted
// three, 6 the reserve, 7 the reach, 8 not judged (10-12 as above, why), 9 its first swap due now -- the log's lineWhy=)
#define IDLE_WHYS 13
static int32_t idleWhy[IDLE_WHYS], lineWhy[IDLE_WHYS];
static int32_t lineFilled;   // (a line in progress played with a waiting-time swap before it: 2 the eight's step, 3 a zip -- the log's lineFill=, decide.c THE LINE'S WAIT FILLED)
static int32_t idleFilled;   // (the hold given way to: 1 a line the order kept, 2 the eight's next swap, 3 a zip, 4 the stack levelled, -1 none that does something passed: the log's)
static int32_t riseBroke;   // (the rise's three this decision: 1 a swap breaking it up pressed, -2 left alone it begins a chain, -3 to -8 each swap turned down (decide.c), 0 not asked: the log's)
// (the board left alone till the column's three is made and the board is still again: the chain its fall makes, 0 when it is not made
// in RISE_FOR frames)
#define RISE_FOR 900
static LOCAL Board *riseB;
static int32_t riseChainOf(const Board *b, int col) {
  if (!riseB) riseB = nb_new();
  if (!riseB) return 0;
  copyBoard(riseB, b); riseB->input = 0; riseB->pressSwap = 0;
  int made = 0; int32_t ch = 0;
  for (int f = 0; f < RISE_FOR && riseB->gameOverClock <= 0; f++) {
    run(riseB); riseB->input = 0; riseB->pressSwap = 0;
    ch = imax(ch, riseB->chainCounter);
    for (int r = 1; r <= 3 && r < riseB->nrows && !made; r++) made = riseB->p[r][col].f[STATE] == MATCHED;
    if (made && riseB->chainCounter == 0 && !hasActivePanels(riseB)) break;
  }
  return made ? ch : 0;
}
// (the swap pressed on a copy of the board and its panels let settle RISE_LOOK frames: 1 when the column is a three the rise makes no
// more, and no other column has become one)
static int riseLeft(const Board *b, int32_t sw, int col) {
  if (!riseB) riseB = nb_new();
  if (!riseB) return 0;
  int before = riseThrees(b) & ~(1 << col);
  copyBoard(riseB, b); riseB->curRow = CR(sw); riseB->curCol = CC(sw); riseB->input = 0; riseB->pressSwap = 1;
  for (int f = 0; f < RISE_LOOK && riseB->gameOverClock <= 0; f++) { run(riseB); riseB->input = 0; riseB->pressSwap = 0; }
  return riseB->gameOverClock <= 0 && !(riseThrees(riseB) & ~before);
}
static int32_t forgone[12];   // (a save the no-three rule took out this decision: the log's forgone=, and why its three wastes)
static int32_t holdLast, holdWhyN[8];   // (holdWhyN: of the lines beside the hold first, how many failed each test -- sooner, far from the best, no better, the answer's sooner, a three, the reserve, the floor, taken)   // (the hold ranked first gave way to a line no worse that leaves the board better: the log's holdLast=1)
static int32_t freeSetup;   // (the second hand this decision: 1 a set-up swap pressed over the hold, 2 one before the carried line, 3 the whole eight before it; -1 to -6 asked and turned down, -7 the whole eight turned down, -8 the second eight's swap unloading the first; 0 not asked: the log's)
static int32_t reachCut;   // (lines taken out for walking past the reach this decision: the log's reach=)
static int goalKeyOf(const Judge *J);
// (the swaps of a line before its first step past the reach)
static int reachPrefix(const Judge *J) {
  int r = decQ.b->curRow, c = decQ.b->curCol;
  for (int i = 0; i < J->k.nseq; i++) { int sr = CR(J->k.seq[i]), sc = CC(J->k.seq[i]); if (iabs(sr - r) + iabs(sc - c) > REACH_STEPS) return i; r = sr; c = sc; }
  return J->k.nseq;
}
static int reachesFar(const Judge *J) {
  int r = decQ.b->curRow, c = decQ.b->curCol;
  for (int i = 0; i < J->k.nseq; i++) { int sr = CR(J->k.seq[i]), sc = CC(J->k.seq[i]); if (iabs(sr - r) + iabs(sc - c) > REACH_STEPS) return 1; r = sr; c = sc; }
  return 0;
}
// (every line keeps to the reach -- breaks, attacks and set-ups alike: the owner's rule is the cursor's, not the line's kind)
static int farForNothing(const Judge *J) { return !J->hold && reachesFar(J); }
// (THE SWAP JUST PRESSED: the two panels the last swap pressed swapped, left and right as they stood after it -- for the next decision
// only: one that holds or raises lets it go, the board having moved on (answer.c, front.c set it))
static int32_t undoIdL = -1, undoIdR = -1, undoFresh;
static int32_t undoCut;   // (lines taken out for swapping them straight back this decision: the log's undo=)
// (A LINE THAT SWAPS THEM STRAIGHT BACK: its first swap trades the same two panels back where they were -- the owner: no flip and back,
// and a flip pressed by one decision and taken back by the next is two swaps for nothing). Never the line in progress: a swap of its own
// that trades back a pair it swapped was judged with the swaps between, which may still be walking)
static int undoesLast(const Judge *J) {
  if (J->hold || J->carried || !__atomic_load_n(&undoFresh, __ATOMIC_ACQUIRE) || J->k.nseq < 1) return 0;
  int r = CR(J->k.seq[0]), c = CC(J->k.seq[0]);
  if (r < 0 || r >= decQ.b->nrows || c < 1 || c + 1 > W) return 0;
  int32_t L = decQ.b->p[r][c].f[ID], R = decQ.b->p[r][c + 1].f[ID];
  return (L > 0 || R > 0) && L == __atomic_load_n(&undoIdL, __ATOMIC_RELAXED) && R == __atomic_load_n(&undoIdR, __ATOMIC_RELAXED);
}
// (THE LINES A FILTER TAKES OUT: every one it names, whatever the board -- the owner: everything is an emergency, that is not good enough.
// The hold names nothing and is always kept. Returns the lines kept)
// (each defense rule its own setting, by the code it cuts with: 0 leaves the rule out -- core/dials.h RULE_*)
static int ruleOn(int why) {
  switch (why) { case 30: return DIAL(RULE_STALL); case 39: return DIAL(RULE_AHEAD); case 31: return DIAL(RULE_SPEND); case 36: return DIAL(RULE_WINDOW);
    case 35: return DIAL(RULE_STOCK); case 37: return DIAL(RULE_LANDING); case 33: return DIAL(RULE_TOWER); case 34: return DIAL(RULE_PERCH);
    case 32: return DIAL(RULE_DEAR); default: return 1; }
}
static int cutAlways(Judge **ord, int n, int (*named)(const Judge *), int32_t *cut, int carryWhy) {
  if (!ruleOn(carryWhy)) return n;
  int m = 0;
  for (int i = 0; i < n; i++) { Judge *J = ord[i];
    // (the line in progress owing its three (carryOwed) is taken out neither by the stall, the dear break and the perch cuts nor by the
    // flip back: its spend is made, and dropped it is made for nothing; its swaps were judged together, a pair swapped again after it
    // fell among them. The reach still holds, and so do the cuts that keep the window and the panels for the next break -- overspends,
    // spendsStock, drainsWin, spendsLanding: the actions it has still to press are not spent yet, and survival comes first)
    if (named(J) && J == carriedJ && carryOwed && (carryWhy == 29 || carryWhy == 30 || carryWhy == 32 || carryWhy == 34)) { ord[m++] = J; continue; }
    if (named(J)) { xdCutBy(J, carryWhy); (*cut)++; if (J == carriedJ) { carriedJ = 0; carryNone = carryWhy; } if (J == opCarried) opCarried = 0; continue; }
    ord[m++] = J; }
  return m;
}
// THE NEXT BLOCK'S RESERVE (the owner: don't overspend if it's killing you; it's all about efficiency): with garbage on the board or on its
// way, while the hold's own board stands a break's time, a line that breaks none of it is taken out where it leaves less than the next
// break needs -- the panels it settles to under the rule's material floor and fewer than the hold keeps, or, where it does not live, the window
// under a break's walk (BREAK_WALK) by the sooner of the next block's landing and the hold's own loss. Taken out of the order and held to
// at the end of the move, whatever put the line there: the opener's chain, a set-up between moves, a dig
static const Judge *overHold; static int overMat; static Test overFloor; static int32_t overCut;
static int32_t overNeedAt(void) {
  int32_t t = EARLIEST_LANDING;
  for (int a = 0; a < decQ.narr; a++) if (decQ.arr[a].at >= 0 && decQ.arr[a].at < t) t = decQ.arr[a].at;
  { int32_t q = holdQueueAt(); if (q != NOT_ASKED && q >= 0 && q < t) t = q; }
  if (overHold && !overHold->o.lives && diesAt(overHold) < t) t = (int32_t)diesAt(overHold);
  return t < 0 ? 0 : t;
}
// (the margin over a break's walk a line that breaks nothing leaves: a break walks 15-25 actions -- 5.7 swaps at 3 actions each in
// factory -- and every lost game of runs 5607-5746 but one had the window at 6 actions or fewer in its last 600 frames)
#define OVER_MARGIN DIAL(OVER_MARGIN)
static double landLife(const Judge *X);
static int32_t overBegun, overBought;   // (lines the overspend let through: the line in progress outliving the hold, and with no break offered one buying a break's time)
static int fillExtends(const Judge *J);   // (below: a link on fill's chain falling, into its list)
static int overspends(const Judge *J) {
  if (!overHold || J->hold || J->o.dead) return 0;
  // (A LINE BEGUN IS FINISHED WHERE IT OUTLIVES THE HOLD: the rest of the line in progress is never taken out by the floors below where
  // its board stands a break's time longer than the hold's -- the swaps it pressed are spent either way, the rest buys the life, and the
  // life is the window's refill. Beside a hold that lives, it is held to them as any line is)
  if (J->carried && !overHold->o.lives && (J->o.lives || landLife(J) >= landLife(overHold) + rankSave)) { overBegun++; return 0; }
  // (NO BREAK OFFERED, THE LIFE BOUGHT KEPT: under garbage where no line of the decision breaks any (rank.c breakOffered), the reserve is
  // kept for a break that is not there -- a line whose board stands a break's time past the hold's is not taken out for the window it
  // spends: the life it buys is the window's refill, and the hold collects moves for no break. Never in the wait (rank.c waitOf): a
  // slab popping or the board's own chain falling, the board at rest is what the next break is set up on)
  if (decF.under && !breakOffered && !waitOf() && !overHold->o.lives && (J->o.lives || landLife(J) >= landLife(overHold) + rankSave)) { overBought++; return 0; }
  // (A BREAK THAT DOES NOT PAY -- the owner: keep enough panels to break the garbage: a break that clears more panels along its length than
  // the cells it converts is held to the material floor as any line is; one that pays its panels back is never held to it)
  if (J->apBroke > 0 && J->o.j.clearedPanels <= J->apBroke) return 0;
  // (FILL'S OWN LINE -- the owner: fill always extends and lines up chains: the chains are what fill's panels are for, as the eights are
  // finish them's -- where it breaks some, no floor of panels and no window kept over it: the window is kept to break with; the order's
  // survival keys rank it as any line. With garbage on the board or on its way, a chain that breaks none spends the panels and the window
  // every break is made of)
  if (fillChainLine(J) && J->apBroke > 0) return 0;
  // (and a link or two on fill's chain already falling, taking it into the list: the chain is under way whatever the line does, and the
  // link is the mode's attack -- decide.c fillExtends)
  if (fillExtends(J)) return 0;
  // (the floor holds a line that lives too: it lives through the garbage told, and the storm tells more -- the rule's floor is for the
  // breaks of what is not told yet)
  // (only beside a hold that lives as well: a life is never given up for the floor)
  if (overMat && (!J->o.lives || overHold->o.lives) && J->o.matSettled >= 0 && !test(J->o.matSettled, overFloor) && overHold->o.matSettled > J->o.matSettled) return 1;
  if (J->apBroke > 0) return 0;
  // (and the window, as the panels: a line that lives through the garbage told, beside a hold that lives as well, is taken out where it
  // walks the window under a break's walk by the next landing -- the storm tells more, and its first block is broken out of what is left)
  if (J->o.lives) return overHold->o.lives && pressAllowance >= 0 && allowLeftAt(overNeedAt(), lineWalk(J)) < BREAK_WALK;
  // (a dig toward a break, or a perch let down, with none offered: on the dig's own terms -- rank.c digPaid)
  // (the window left counted now as well as at the next landing: a line that breaks nothing leaves a break's walk in hand, not one
  // the refill promises -- the block lands on a board that may need more than one break, and the refill is spent on the first)
  // (FILL'S CHAIN IN PROGRESS -- the owner: fill always extends its chains; every mode's aim share to 60% first: a chain of three or more
  // already begun is held to half a break's walk, not a break's walk and its margin -- its pressed swaps are spent either way, and the
  // chain is the attack the mode asks: headless fill 28 of 148de6e4, 239 of 314 lines in progress cut here were judged a chain of three
  // or four)
  if (J->carried && fillChainLine(J)) return pressAllowance >= 0 && !digPaid(J) && (allowLeftAt(overNeedAt(), lineWalk(J)) < BREAK_WALK / 2 || pressAllowance - lineWalk(J) < BREAK_WALK / 2);
  return pressAllowance >= 0 && !digPaid(J) && (allowLeftAt(overNeedAt(), lineWalk(J)) < BREAK_WALK + OVER_MARGIN || pressAllowance - lineWalk(J) < BREAK_WALK + OVER_MARGIN);
}
// THE RESERVE UNDER STACKED GARBAGE (the owner: keep enough panels to break the garbage): under tall garbage (OP_TALL rows) or RESERVE_ROWS
// rows of garbage on the board, where the hold is lost within a break's time and the floor above is not asked, a line that breaks none of
// it and settles under the rule's material floor with fewer panels than the hold keeps is taken out -- where the line lost latest of
// those offered, or one living, keeps them: each break of a stack is made of the panels, and the stack is too tall to raise more under it
#define RESERVE_ROWS 6
static int32_t reserveCut;
static int keepsStock(const Judge *K) {
  return K->hold || K->apBroke > 0 || K->o.matSettled < 0 || test(K->o.matSettled, overFloor) || K->o.matSettled >= overHold->o.matSettled;
}
static int32_t stockBest;   // (the lines as offered: 1 where the one lost latest, or one living, keeps the panels)
static int spendsStock(const Judge *J) { return overHold && overMat && stockBest && !J->o.dead && !keepsStock(J); }
// (and THE WINDOW KEPT THE SAME WAY, under any garbage where the hold is lost within a break's time: a line that breaks none of it and
// leaves the window under a break's walk (BREAK_WALK), now or by the next landing, is taken out where the line lost latest of those
// offered, or one living, keeps it -- the next block is broken out of what is left)
static int32_t winBest; static int32_t winCut;
static int keepsWin(const Judge *K) {
  if (K->hold || K->apBroke > 0 || pressAllowance < 0) return 1;
  int w = lineWalk(K); return allowLeftAt(overNeedAt(), w) >= BREAK_WALK && pressAllowance - w >= BREAK_WALK;
}
static const Judge *leastOrd[MAXCANDS + 5 + NINTENT + NROUTE + NSTRIP]; static int leastN; static int32_t leastCut;
// (BREAK AND SURVIVE, SMALLEST FIRST -- the custom bot's def_smallest_clear 2: a big move is a combo of four or more, a chain, a set-up
// or a zip; under garbage every line not dead on its own play counts, elsewhere the lines alive at the horizon (o.lives, safe_if_alive))
static int32_t smallCut; static int smallHoldOnly, smallBig, smallBreak; static int32_t smallMin;
static int bigMove(const Judge *J) { return !J->hold && (J->apCombo >= 4 || J->apChain >= 2 || J->k.play == PLAY_SETUP || J->k.play == PLAY_ZIP); }
static int notSmallest(const Judge *J) {
  if (J->hold) return 0;
  if (smallHoldOnly) return 1;                                   // (no garbage on the board and holding lives: it holds)
  if (J->o.dead || (!decF.under && !J->o.lives)) return 0;      // (outside the lines counted: the order keeps it)
  if (smallBig && bigMove(J)) return 1;                          // (a big move where a smaller one lives)
  if (smallBreak) return !(J->apBroke > 0) ? J->o.j.clearedPanels > 0 : J->o.j.clearedPanels > smallMin;   // (under garbage: the smallest living break)
  return J->o.j.clearedPanels > smallMin;                        // (otherwise: the living line that clears least)
}

static int clearsMore(const Judge *J) {
  if (J->hold || J->o.dead || J->met >= 0 || J->o.j.clearedPanels <= 0) return 0;
  for (int i = 0; i < leastN; i++) { const Judge *K = leastOrd[i];
    if (K == J || K->o.dead || K->met >= 0 || (J->apBroke > 0 && !(K->apBroke > 0)) || K->o.j.clearedPanels >= J->o.j.clearedPanels) continue;
    if (K->hold && J->apBroke > 0) continue;
    if (J->o.lives ? K->o.lives : (K->o.lives || diesAt(K) >= diesAt(J))) return 1; }
  return 0;
}
static int drainsWin(const Judge *J) { return overHold && winBest && !J->o.dead && !keepsWin(J); }
// THE LANDING'S RESERVE (the owner: in finish them a combo only where it leaves the input allowance a break's walk at the next landing
// -- and the risk is the block landing on a window just spent): with garbage on its way or on the board, a line that breaks none of it
// and leaves the window under a break's walk and its margin (BREAK_WALK + OVER_MARGIN) at the next block's landing is taken out wherever a
// line that keeps it -- the hold, a break, or one that leaves the walk -- stands past that landing (on its own board, or played on: decide.c
// playedLostOf), and is lost no more than a break's time (rankSave) sooner, each read on its own board or played on, whichever stands
// longer (landLife). A line in progress keeps its swaps.
// (The log's landKept=)
#define LAND_KEEPERS 64
static int32_t landLog[3] = { -1, -1, -1 };   // (the log's lg=: the landing read, the keepers, a hold alive)
static int32_t landCut, landNext; static int nLandKeep; static const Judge *landKeep[LAND_KEEPERS];
// (the next landing: the telegraph's soonest, the queue's drop, and the board's own count to its next landing (facts.c
// FACT_US_NEXTLANDS, decF.next) -- a block already queued and on its way down lands before any the telegraph shows; a count of 1, a block held
// until the board comes to rest, lands when it does: the slab popping or the panels falling (propose.c popLeft, cascadeLive), else now)
static int landingAt(void) {
  int32_t t = EARLIEST_LANDING;
  for (int a = 0; a < decQ.narr; a++) if (decQ.arr[a].at >= 0 && decQ.arr[a].at < t) t = decQ.arr[a].at;
  { int32_t q = holdQueueAt(); if (q != NOT_ASKED && q >= 0 && q < t) t = q; }
  if (decF.next != NOT_ASKED && decF.next >= 0) {
    int32_t nx = decF.next > 1 ? decF.next : imax(1, popLeft(decQ.b));
    if (nx < t) t = nx;
  }
  return t;
}
static int keepsLanding(const Judge *K) { return K->hold || K->apBroke > 0 || allowLeftAt(landNext, K->hold ? 0 : lineWalk(K)) >= BREAK_WALK + OVER_MARGIN; }
// (a line's life as the guard reads it: its own board's, or played on where that was asked -- the walk is no part of it: the guard
// trades no life for the window, it only takes the spend where the life is kept)
static double landLife(const Judge *X) {
  double a = X->o.lives ? 1e300 : diesAt(X);
  if (X->played != NOT_ASKED) { double p = X->played >= FOREVER ? 1e300 : (double)X->played; if (p > a) a = p; }
  return a;
}
static const Judge *landHold;   // (the decision's hold, alive: the finish's combo is held to the landing's reserve beside it alone)
static int spendsLanding(const Judge *J) {
  if (J->hold || J->o.dead || J->carried) return 0;
  // (THE FINISH'S COMBO -- the owner: in finish them a combo only where it leaves the input allowance a break's walk at the next
  // landing: beside a hold that is not dead, a combo the finish asks that leaves less is taken out, the keeper's life aside -- a combo
  // that breaks a few cells on the way is a combo all the same, held to it unless it outlives the hold by a break's time: an eight of
  // nine swaps breaking two cells, lost 4 frames after the hold, spent the window from 18 to 1 and the next block found none)
  if (finishAsked() && landHold && J->apCombo >= 4 && J->apChainAll <= 2 && !J->o.lives &&
      allowLeftAt(landNext, lineWalk(J)) < BREAK_WALK + OVER_MARGIN && diesAt(J) < diesAt(landHold) + rankSave) return 1;   // (its own board, not the policy's guess past it: the guess is pressed out of the window the combo spends)
  if (J->apBroke > 0 || keepsLanding(J)) return 0;
  // (a link on fill's chain falling, into its list: the chain under way whatever the line does -- decide.c fillExtends)
  if (fillExtends(J)) return 0;
  double lj = landLife(J);
  // (THE HOLD'S GUESS KEEPS NOTHING: a hold whose own board is lost by the landing is a keeper only on the life the policy guesses past it
  // (played); nobody plays that guess -- the line taken out for it is the one that would have. Such a hold is read on its own board.
  // Run 28386 switching factory 8 (fill), 7580: survive of 4 swaps from 1,3 lost at 229, 15 actions left at the landing of 25 asked,
  // taken out for the hold, its board lost at 55 -- the landing's frame -- and guessed to 173; a level lost at 65 played, the board lost
  // at 7644. The same board asked with no line in hand asks the hold no guess and plays the survive)
  for (int i = 0; i < nLandKeep; i++) { const Judge *K = landKeep[i];
    double lk = K->hold && !K->o.lives && diesAt(K) <= landNext ? diesAt(K) : landLife(K);
    if (lk >= lj - rankSave) return 1; }
  return 0;
}
// THE DEAR BREAK (the owner: it's all about efficiency): with garbage on the board or on its way, a break that leaves the window under a
// break's walk (BREAK_WALK) -- now, or by the sooner of the next landing and the hold's loss -- is taken out where another break offered
// keeps it, converts as many garbage cells or more, and lives, or is lost no sooner where the dear one does not live: the actions it
// keeps are the next block's break. A break in progress is never taken out: its swaps are pressed
static const Judge *dearOrd[MAXCANDS + 5 + NINTENT + NROUTE + NSTRIP]; static int dearN; static int32_t dearCut;
static int keepsWindow(const Judge *J) { int w = lineWalk(J); return allowLeftAt(overNeedAt(), w) >= BREAK_WALK && pressAllowance - w >= BREAK_WALK; }
static int dearBreak(const Judge *J) {
  if (pressAllowance < 0 || J->hold || J->o.dead || J->carried || !(J->apBroke > 0) || keepsWindow(J)) return 0;
  for (int i = 0; i < dearN; i++) { const Judge *K = dearOrd[i];
    if (K == J || K->hold || K->o.dead || !(K->apBroke > 0) || K->apBroke < J->apBroke || !keepsWindow(K)) continue;
    if (K->o.lives || (!J->o.lives && diesAt(K) >= diesAt(J))) return 1; }
  return 0;
}
// THE TALL TOWER NOT GROWN (the owner: it prefers not dying, and flatness -- both floors): with garbage on the board or on its way, while
// the hold's board stands a break's time, a line that breaks none of it and leaves the stack's tower (judge.c towerOf) TOWER_HIGH rows or
// more and taller than the hold leaves it is taken out: the clears beside a tall column leave the garbage resting on it, where no break
// reaches (the log's tall=)
static const Judge *tallHold; static int32_t tallCut;
// (NOT DYING BEFORE FLATNESS: neither floor takes out a line that outlives by a break's time the latest life of those it leaves -- the hold
// standing a break's time, or a line standing one that grows neither: a floor is for a board that lives as long without the growth)
static double tallAlt;
static int outlivesBy(double a, double b) { return a >= 1e299 ? b < 1e299 : a >= b + rankSave; }
static int towerUp(const Judge *J) {
  return tallHold && !J->hold && !J->o.dead && !(J->apBroke > 0) && J->o.j.tower >= TOWER_HIGH && tallHold->o.j.tower >= 0 && J->o.j.tower > tallHold->o.j.tower;
}
// (and A LINE BEGUN IS FINISHED WHERE IT OUTLIVES THE HOLD, as at the window's floor: the line in progress whose board stands a break's
// time longer than the hold's is never taken out by either floor -- the line a floor leaves in its stead may be taken out by the next cut)
static int begunOutlives(const Judge *J) { return J->carried && !tallHold->o.lives && (J->o.lives || landLife(J) >= landLife(tallHold) + rankSave); }
static int growsTower(const Judge *J) { return towerUp(J) && !outlivesBy(landLife(J), tallAlt) && !begunOutlives(J); }
// THE GARBAGE NOT PERCHED (the owner: it prefers not dying, and flatness -- both floors): under the same hold, a line that breaks none of
// the garbage and leaves its lowest block resting on one or two columns PERCH_HIGH rows or more over the lowest column under it (judge.c restsFewOf),
// and higher than the hold leaves it, is taken out (the log's perch=)
static int32_t perchCut;
static int perchUp(const Judge *J) {
  return tallHold && !J->hold && !J->o.dead && !(J->apBroke > 0) && J->o.j.perch >= PERCH_HIGH && tallHold->o.j.perch >= 0 && J->o.j.perch > tallHold->o.j.perch;
}
static int growsPerch(const Judge *J) { return perchUp(J) && !outlivesBy(landLife(J), tallAlt) && !begunOutlives(J); }
static int32_t turnFull;   // (the garbage on the board all turning to panels, the board full once it has: the log's turnFull=)
static int32_t stallCut, enPlayed;   // (lines taken out as stalls under garbage this decision: the log's stall=)
static int digsForBreak(const Judge *J);
// (THE WAY TO THE ACTION -- the owner: instead of waiting, walk over to the area it needs to get to and flatten or zip along the way, so it
// is closer to the action: the target is the next swap of the line in progress that waits for the board, else under garbage the cell
// under the lowest garbage nearest the cursor -- where the next break is made. A level or zip line that ends nearer it than the cursor
// stands is on the way)
static int enOn, enR, enC;
static int enRoute(const Judge *J) {
  if (!enOn || J->hold || J->o.dead || J->k.nseq < 1 || (J->k.play != PLAY_LEVEL && J->k.play != PLAY_ZIP)) return 0;
  int lr = CR(J->k.seq[J->k.nseq - 1]), lc = CC(J->k.seq[J->k.nseq - 1]);
  return iabs(lr - enR) + iabs(lc - enC) < iabs(decQ.b->curRow - enR) + iabs(decQ.b->curCol - enC);
}
// (FILL LINES UP AND EXTENDS ITS CHAINS UNDER GARBAGE TOO -- the owner: when fill, always extend and line up chains: fill's own line is no
// stall where it leaves the window a break's walk and its margin at the next landing; the panels' floor holds it as any line -- rank.c
// fillChainLine, decide.c overspends)
static int fillKeepsWindow(const Judge *J) { return fillChainLine(J) && pressAllowance >= 0 && allowLeftAt(overNeedAt(), lineWalk(J)) >= BREAK_WALK + OVER_MARGIN; }
// (a stall only where it spends the next break's window: the line leaves the window less than a break's walk at the next landing --
// the owner: holding makes sense only to collect the moves; a set-up, a level or a zip that leaves the break its walk is something done)
// (THE MATERIAL FLOOR, AHEAD -- the owner: not breaking the blocks, spending too many when low: garbage on its way and none on the
// board, a line that clears panels and breaks nothing, after which the next block lands with no break in reach (readyNext) where the
// hold's board has one, has spent what that block's break is made of; one that lives is kept, and so is the opener's line in progress
// (opCarried: the opener is one continuous string -- its plan pressed out before the block lands is never put down for the block's break)
static int32_t aheadCut;   // (lines so taken out this decision: the log's ahead=)
static int spendsAhead(const Judge *J) { return !J->hold && !J->o.lives && !(J->apBroke > 0) && J->o.j.clearedPanels > 0 && J->readyNext == 0 && J != opCarried; }
// (FILL'S CHAIN FALLING, EXTENDED INTO ITS LIST: a line of the extension's search, the board's own chain under way, that makes it a chain
// fill's list asks -- a link or two on a chain already falling: the mode's attack, never a stall, and keeping no window reserve)
static int fillExtends(const Judge *J) { return rankFill && !J->hold && J->met >= 0 && (J->k.play == PLAY_LINEUP || (J->k.play == PLAY_EXTEND && cascadeLive(decQ.b))); }
static int stallSpends(const Judge *J) { return pressAllowance < 0 || allowAtLanding(lineWalk(J)) < BREAK_WALK; }
static int stallsUnder(const Judge *J) { return !J->hold && !J->o.lives && !(J->apBroke > 0) && !outplaysHold(J) && !digsForBreak(J) && !enRoute(J) && !flattenFree(J) && !finishFree(J) && !fillExtends(J) && J->k.play != PLAY_CONVERT && J->k.play != PLAY_CARRY && J->k.play != PLAY_CARRYWAIT && !fillKeepsWindow(J) && stallSpends(J); }
static int32_t needlessTrimmed;   // (swaps taken out of the line played that it lost nothing without: the log's)
static int32_t combosDropped;   // (combos the mode does not ask for, played as a line without one: the log's)
static void dropCombo(const Read *R, Judge *J) {
  static Judge t;
  // (in the time to the move's own frame, the host's hard stop, where there is one)
  double due = clockDue, share = clockShare;
  if (clockFrameOut) { clockDue = 0; clockShare = 0; }
  for (int i = 0; i < J->k.nseq && J->k.nseq >= 2 && !clockOut(); i++) {
    Cand c = J->k; c.nseq = J->k.nseq - 1;
    for (int q = i; q < c.nseq; q++) c.seq[q] = J->k.seq[q + 1];
    if (!judgeCand(R, &c, &t) || t.o.dead || J->o.dead || comboOutside(&t)) continue;
    if (!!t.o.lives < !!J->o.lives || lostOf(&t) < lostOf(J) || imax(0, t.apBroke) < imax(0, J->apBroke) || goalKeyOf(&t) > goalKeyOf(J)) continue;
    if ((wastesThree(&t) && !wastesThree(J)) || (cutsShort(&t) && !cutsShort(J))) continue;
    t.carried = J->carried; t.first = J->first; t.wait = J->wait; t.waitMax = J->waitMax; t.saving = J->saving; t.material = J->material;
    *J = t; combosDropped++; break;
  }
  clockDue = due; clockShare = share;
}
// A 2x MADE A PLAIN BREAK, AS AN OPTION (the owner: a 2x that cannot go to three may be made a plain break instead): the line is
// judged with each of its swaps left out in turn, and the first that makes no 2x not taken to three, lives as long, is lost no sooner
// and breaks as much is offered beside it
static int twoMadeThree(const Read *R, const Judge *J, Judge *out) {
  Judge t;
  double due = clockDue, share = clockShare;
  if (clockFrameOut) { clockDue = 0; clockShare = 0; }
  int done = 0;
  for (int i = 0; i < J->k.nseq && J->k.nseq >= 2 && !clockOut() && !done; i++) {
    Cand c = J->k; c.nseq = J->k.nseq - 1;
    for (int q = i; q < c.nseq; q++) c.seq[q] = J->k.seq[q + 1];
    if (!judgeCand(R, &c, &t) || shortChain(&t)) continue;
    if (!!t.o.lives < !!J->o.lives || lostOf(&t) < lostOf(J) || imax(0, t.apBroke) < imax(0, J->apBroke)) continue;
    if ((wastesThree(&t) && !wastesThree(J)) || (cutsShort(&t) && !cutsShort(J))) continue;
    t.carried = 0; t.first = J->first; t.wait = J->wait; t.waitMax = J->waitMax; t.saving = J->saving; t.material = J->material;
    *out = t; done = 1;
  }
  clockDue = due; clockShare = share;
  return done;
}
static int32_t twoRemade;   // (2x lines made a plain break: the log's)
static int32_t carryShort;   // (the swaps of the line in progress let go past a walk the window does not hold: the log's carryShort=)
// (THE THREE TAKEN OUT's time: the frame's own deadline, each line judged in STRIP_MS of it)
static int stripTime(void) { return !clockFrameOut || !clockFrameOut(); }
static int stripJudge(const Read *R, const Cand *k, Judge *J) {
  double due = clockDue, share = clockShare; clockDue = 0; clockShare = 0;
  double sh = clockShareBegin(nowMs() + STRIP_MS); int ok = judgeCand(R, k, J); clockShareEnd(sh);
  clockDue = due; clockShare = share; return ok;
}
static int ranked(const Read *R, const Found *S) {
  lateDead = 0; lateDeadBreaks = 0;
  memset(dropped, 0, sizeof dropped); memset(offered, 0, sizeof offered); memset(cutWhy, 0, sizeof cutWhy); memset(cutWhyBreak, 0, sizeof cutWhyBreak); memset(cutAdjusted, 0, sizeof cutAdjusted);
  forgone[0] = 0;   xdN = 0; cutLogN = 0; w3xCut = 0; carryDearer = 0; netNo[0] = 0; netN = 0; netCarried = 0; backLog[0] = 0; fourOffered = 0; fourOf = 0; aheadCut = 0; turnFull = 0; carriedJ = 0; carryOwed = 0; carryCrossJ = 0; opCarried = 0; orderN = 0; twoDropped = 0; windowCut = 0; putOffCut = 0; twoWhy = 0; twoRemade = 0; samesTrimmed = 0; needlessTrimmed = 0; reachCut = 0; stallCut = 0; overCut = 0; overBegun = 0; overBought = 0; dearCut = 0; leastCut = 0; smallCut = 0; tallCut = 0; perchCut = 0; reserveCut = 0; winCut = 0; landCut = 0; landLog[0] = landLog[1] = landLog[2] = -1; overHold = 0; enPlayed = 0; undoCut = 0; amidDropped = 0; amidBest = -1; noopWaits = 0; unbroken.set = 0; saveAsked = saveNot = saveOk = saveBlind = 0; saveCw = saveCk = -1; svLost = -1; svClean = 0; svWaste[0] = 0; svAltUsed = 0; svEarly = 0;
  ideaAims = &R->guides; ideasAsks = 0; rankHold = 0; flatHold = 0;
  double t0 = nowMs();
  int nc = fairShare(theCands, proposeAll(R, S, theCands, PROPOSED), MAXCANDS), n = 0;
  double t1 = nowMs();
  for (int i = 0; i < nc; i++) offered[theCands[i].play]++;
  readyDefer = 1;   // (the proposers above ask readiness whole; the judging below ranks first)
  readyStop(); readyPendClear(); readyCollect = 1;   // (and keeps each landed board: searched once, its nearest break measured)
  rankReact = C2.reaction + 1;
  rankSave = rankReact + decQ.b->fFLASH + decQ.b->fFACE + decQ.b->fPOP * (3 + W);   // (pa.c matchGarbagePanels: a row of W cells)
  abandonNow = chanceOf(DIAL(ABANDON_PCT), decQ.b, 3);
  // (THE LINE IN PROGRESS JUDGED FIRST: its swaps are already on the board, so it is read before any proposed line, while the decision
  // has its time -- judged after them it was let go unread hundreds of times a run, the move's own frame reached before its judge pressed
  // a swap. Its judging runs to the host's hard stop (clockFrameOut) all the same)
  static Judge carryPre; Cand ckPre; int ccPre = 0, cwaitPre = 0, carryPreOk = 0;
  carryNone = 21; carryHistUsed = 0; carryJudgeDrop = -1; carryWaitAt = -1; carryShort = 0; carryUnpaid = 0; carryWasted = 0; carryDanger = 0;
  rankBreakOwn = -1; rankBreakClock = decQ.b ? decQ.b->clock : -1;   // (the breaks judged this decision: rank.c breakSeen)
  { double pd = clockDue, ps = clockShare; if (clockFrameOut) { clockDue = 0; clockShare = 0; }
    carryFree = 0;
    if (R->guides.n && (ccPre = carriedCand(R, &ckPre, &cwaitPre))) {
      lastDrop = -1; swapBackWhy = 0; lastCut = -1; lastCutWhy = 0; lastCutCell = -1; lastCutClock = -1; lastCutStates = -1;
      if (carryFree) { __atomic_store_n(&clockIgnore, 1, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 1, __ATOMIC_RELAXED); }
      carryPreOk = judgeCand(R, &ckPre, &carryPre);
      if (carryFree) { __atomic_store_n(&clockIgnore, 0, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 0, __ATOMIC_RELAXED); }
      if (!carryPreOk) { carryNone = 19; carryJudgeDrop = lastDrop; carryBackWhy = swapBackWhy;
        carryPreCut[0] = lastCut; carryPreCut[1] = lastCutWhy; carryPreCut[2] = lastCutCell; carryPreCut[3] = lastCutClock >= 0 && decQ.b ? lastCutClock - decQ.b->clock : -1; carryPreCut[4] = lastCutStates; carryPreCut[5] = cwaitPre; } }
    clockDue = pd; clockShare = ps; }
  carryUnpaid = ccPre && carryPreOk && !paysInTime(&carryPre);
  enOn = 0;
  if (ccPre && cwaitPre && ckPre.nseq > 0) { enR = CR(ckPre.seq[0]); enC = CC(ckPre.seq[0]); enOn = 1; }
  else if (decF.under) {
    const Board *b = decQ.b; int gr = 0;
    for (int r = 1; r < b->nrows && !gr; r++) for (int c = 1; c <= W && !gr; c++) if (b->p[r][c].f[ISGARBAGE]) gr = r;
    if (gr > 1) { int bc = -1; for (int c = 1; c <= W; c++) if (b->p[gr][c].f[ISGARBAGE] && (bc < 0 || iabs(c - b->curCol) < iabs(bc - b->curCol))) bc = c;
      enR = gr - 1; enC = imin(bc, W - 1); enOn = 1; }
  }
  // (THE SURVIVAL LINE FIRST ON A DYING BOARD: the worker's survival line, searched beside the decision, judged before the lines proposed,
  // to the host's hard stop -- judged after them, a decision the clock starved let it go unread and held the board to its loss; it
  // takes its place there and is not judged again)
  int nEarly = 0; svEarly = 0;
  if (DIAL(SURVIVE_LINE) && R->dying && __atomic_load_n(&svJobDone, __ATOMIC_ACQUIRE) && svJob.set && svJob.nseq) {
    Cand ek; double ed = clockDue, es = clockShare; if (clockFrameOut) { clockDue = 0; clockShare = 0; }
    if (candOf(&ek, PLAY_SURVIVE, svJob.seq, svJob.nseq, -1, 0)) { ek.settled = 0;
      if (judgeWalkedIn(R, &ek, &svEarlyJ, ek.nseq) && !wastesThree(&svEarlyJ)) { order[n++] = &svEarlyJ; nEarly = 1; svEarly = 1; } }
    clockDue = ed; clockShare = es;
    if (svEarly) { offered[PLAY_SURVIVE] = 1; svClean = 1; svLost = svJob.lostAt == FOREVER ? 1e9 : svJob.lostAt; }
  }
  for (int i = 0; i < nc; i++) if (judgeWalked(R, &theCands[i], &theJudged[n])) { order[n] = &theJudged[n]; n++; }
  // (NOTHING JUDGED IN TIME: the searches and the proposing took the decision's time and the clock stopped the judge on every line --
  // every line is judged again up to the move's own frame, the host's hard stop (clockFrameOut): a board is never held for want of a
  // look at its lines. The line in progress and the hold are judged in that time too.)
  double rescueDue = clockDue, rescueShare = clockShare; int rescue = 0;
  judgeStarved = n == nEarly && nc;
  if (n == nEarly && nc && clockFrameOut && clockOut()) {
    rescue = 1; clockDue = 0; clockShare = 0;
    // (its hard stop RESCUE_FRAMES sooner, for the rest of the decision -- the line in progress and the hold judged after it, the ranking
    // and the answer are frames too: native.c frameOut; the host clears it at the next question)
    rescueOn = 1;
    for (int i = 0; i < nc; i++) if (judgeWalked(R, &theCands[i], &theJudged[n])) { order[n] = &theJudged[n]; n++; }
  }
  n = keptJudged(R, n);   // (the intentions the last decision kept, found again)
  // (the line in progress: first of its tier when its next step is due now; one whose next step must wait for the board is a hold
  // until then -- it ranks with the hold)
  Cand ck = ckPre; int cwait = cwaitPre, cc = ccPre;
  // (THE LINE IN PROGRESS IS JUDGED WHATEVER THE DECISION'S CLOCK SAYS: it comes after every proposed line, and where their judging took
  // the decision's time -- or a search's share of it still in force -- the clock stops its judge before a swap is pressed: a line whose
  // swaps are already on the board would be let go unread for a line read in time. Its judging always runs to the move's own frame, the
  // host's hard stop (clockFrameOut), as the judging of a decision with nothing judged in time does)
  double carryDue = clockDue, carryShare = clockShare; int carryOwnTime = !rescue && clockFrameOut;
  if (carryOwnTime) { clockDue = 0; clockShare = 0; }
  if (cc && carryPreOk) theJudged[n] = carryPre;   // (judged first, above)
  if (R->guides.n && cc && carryNone != 19) {
    carryNone = 0;
    Judge *cj = &theJudged[n];
    cj->wait = cwait;
    if (cwait) cj->waitMax = 1; else if (!carriedFromReady()) cj->first = 1;   // (its place: rank.c tierView)
    // (A WAIT THAT DOES NOT END: a line that has waited CARRY_WAITS decisions for a board that has not settled -- under garbage it may
    // never -- is offered beside the same line pressed straight through, below, ranked with the hold as every wait is: the owner, no lazy
    // waits -- a wait is taken only where it outranks every line that presses -- and a line is put down only when it is no longer there)
    if (carryAsAny) { order[n] = cj; n++; carryNone = 38; carryCrossJ = cj; }
    else if (cwait && carryWaitsOut()) { cj->carried = 1; order[n] = cj; n++; carriedJ = cj; carryNone = 22; }
    // (A LINE BEGUN IN ANOTHER MODE -- the owner: the modes as the enemy's board calls them: past a switch the line in progress is carried
    // on only where it meets the new mode's first entry or breaks garbage; else it is offered as any line, ranked on what it makes)
    else if (carryRule() != R->rule && !goalLine(cj) && !(cj->apBroke > 0)) { order[n] = cj; n++; carryNone = 23; carryCrossJ = cj; }
    else { cj->carried = 1; order[n] = cj; n++; carriedJ = cj; if (opLineOn && (cj->o.lives || decF.next == NOT_ASKED || (cj->apNats > 0 && cj->apAts[cj->apNats - 1] < decF.next))) opCarried = cj; }
    carryOwed = threeOwed && carriedJ && !carriedJ->hold;
    // (and, the board still moving, the same line pressed straight through -- each swap as soon as the board lets it, not once the
    // board has settled: a slab converting is frames the line can be pressed in)
    static Judge thru;
    // (its swaps' frames are its own judging's, never the wait's that ck carries (xAts, the board settled first): lost on its way, it is
    // handed on from the frames this judging pressed it from (rank.c judgeCand) -- from the wait's, a swap the board stands by is keyed
    // after the board is lost)
    Cand k2 = ck; k2.settled = 0; k2.play = PLAY_CARRY; k2.xNats = 0;
    if (cwait && !carryAsAny && judgeCand(R, &k2, &thru)) { thru.carried = 1; order[n] = &thru; n++; }
  }
  if (carryOwnTime) { clockDue = carryDue; clockShare = carryShare; }
  // (the hold, always: the chain the board makes alone is the board's, however far past the list it runs -- never one to stop)
  Judge *H = &theJudged[n];
  holdCand(R, 0, H);
  if (rescue) { clockDue = rescueDue; clockShare = rescueShare; rescues++; }
  order[n] = H; n++; flatHold = H;
  for (int i = 0; i < n; i++) if (order[i] != H && digWaits(order[i], H, C2.reaction + 1)) order[i]->wait = 1;
  breakOffered = 0; for (int i = 0; i < n && !breakOffered; i++) breakOffered = order[i]->apBroke > 0;
  sortJudged(order, n);
  // (THE ROUTE: the best lines that make something, two on columns apart made one line, judged whole and ranked with the rest)
  { int n0 = n; n = routeJudged(R, n); if (n > n0) sortJudged(order, n); }
  // (READY, ASKED BEST FIRST: every option is ranked on what the judging alone says; then, in the time left and best-ranked first, each
  // that does not live yet is asked whether a break is there once everything lands -- the break search on the landed board, an equal
  // part of the time left each of those still to be asked -- and the order is made again)
  readyDefer = 0; readyCollect = 0; readyFresh = 1;
  // (the line in progress too: a line that lived by a break in reach lives on by it, its landed board the one already searched)
  #define READY_ASKS(J_) (!(J_)->o.lives && !(J_)->o.dead && (J_)->o.ready == NOT_ASKED)
  // (THE KEPT PLAN'S LINES -- intentions and routes -- take none of the decision's own search: their readiness is what the workers or
  // the kept breaks already hold, so the time is shared only over the lines the decision would ask with no plan kept)
  #define EXTRA(J_) ((J_)->k.kept || (J_)->k.route)
  readySpread(n);
  int toAsk = 0;
  for (int i = 0; i < n; i++) toAsk += READY_ASKS(order[i]) && !EXTRA(order[i]);
  // (BY YIELD: a board with a break in reach by the shape math has one found for it half the time; one with none, settled, once in
  // fifty, in nearly all of the time a decision spends on readiness -- so those in reach are asked first, best-ranked first, and the
  // rest in the time left)
  for (int pass = 0; pass < 2; pass++)
  for (int i = 0; i < n && judgeLeftMs() > 0; i++) {
    Judge *J = order[i];
    if (!READY_ASKS(J) || (J->o.j.readyNear < NEAR_MISS) != (pass == 0)) continue;
    readyKnownOnly = EXTRA(J);
    if (!readyKnownOnly) readyShare(toAsk--);
    if (J->hold) holdCand(R, J->wait, J);
    else {
      static Judge again; Cand kc = J->k;
      if (judgeCand(R, &kc, &again)) {
        again.wait = J->wait; again.first = J->first; again.waitMax = J->waitMax; again.carried = J->carried;   // (its place in the order kept: the line in progress)
        again.outside = again.outside || J->outside;
        *J = again;
      }
    }
  }
  readyShare(0); readyFresh = 0; readyKnownOnly = 0;
  sortJudged(order, n);
  // (none lives, or garbage is on the board or on its way: each is asked too whether a break is in reach once the next block lands -- the
  // order puts those first)
  if (!(n && order[0]->o.lives) || decF.under || garbageComing()) {
    int own = 0; for (int i = 0; i < n; i++) own += !EXTRA(order[i]);
    for (int i = 0; i < n; i++) if (!EXTRA(order[i])) { readyShare(own--); readyNextFor(order[i]); }
    readyShare(0); sortJudged(order, n);
    for (int i = 0; i < n; i++) if (!EXTRA(order[i])) { int32_t r = order[i]->readyNext; rnSeen[r == 1 ? 0 : r == 0 ? 1 : 2]++; }
  }
  // (THE GARBAGE LET DOWN (the perch -- the owner: break the garbage, set up the break): under garbage, nothing living and no line of
  // the decision breaking, the swap that lets the garbage down off its tallest column is offered too (propose.c letDownCand), and the
  // order is made again with the boards at rest read (rank.c letsDown) -- once every line's readiness has been asked: a decision that
  // has a break, or a line that lives, is the same decision without it)
  if (decF.under && !breakOffered && n && !order[0]->o.lives) {
    int breaks = 0; for (int i = 0; i < n && !breaks; i++) breaks = order[i]->apBroke > 0;
    if (!breaks) {
      static Cand lk; static Judge letJ;
      // (judged to the host's hard stop, as the line in progress is: offered after every other line is judged, it is judged in what the
      // decision has left -- none, mostly: run 16234 fill factory 3, the let-down dropped unjudged decision after decision)
      // (and offered whether or not the decision's share is spent: it comes after every line is judged, so a share run out -- most
      // decisions on a board this hard, run 16234 fill factory 3 -- skipped it, and the one line made for a perched slab went unseen)
      if (letDownCand(&lk)) { offered[PLAY_LEVEL]++;
        double pd = clockDue, ps = clockShare; if (clockFrameOut) { clockDue = 0; clockShare = 0; }
        int ok = judgeCand(R, &lk, &letJ);
        clockDue = pd; clockShare = ps;
        if (ok) { order[n] = &letJ; n++; } }
      rankHold = H; sortJudged(order, n);
    }
  }
  double t2 = nowMs();
  surviveAsked = 0;
  // (the survival search's line, the backup where nothing lives: the worker's whenever it has finished -- it was searched beside the
  // decision, in the searches' time -- else searched here in what time the decision has left)
  int svDone = __atomic_load_n(&svJobDone, __ATOMIC_ACQUIRE);
  if (DIAL(SURVIVE_LINE) && !svEarly && !(n && order[0]->o.lives) && (svDone || leftMs() > 0)) {
    surviveAsked = 1;
    Outlived sv = svDone ? svJob : outliveSave(&decQ, HORIZON + REST, REST, leftMs(), OUT_DEPTH, OUT_WIDTH);
    // (and the decision's own, where it searched one: the one that lives, else the one lost later)
    if (svMainSet && svMain.set && svMain.nseq && (!sv.set || !sv.nseq || (svMain.lostAt == FOREVER ? sv.lostAt != FOREVER : sv.lostAt != FOREVER && svMain.lostAt > sv.lostAt))) sv = svMain;
    offered[PLAY_SURVIVE] = sv.set && sv.nseq ? 1 : 0;
    Cand sk;
    // (judged to the host's hard stop, as the line in progress is: it comes after every line proposed, and dying is not an option)
    double svDue = clockDue, svShare = clockShare; if (clockFrameOut) { clockDue = 0; clockShare = 0; }
    if (sv.set && sv.nseq && candOf(&sk, PLAY_SURVIVE, sv.seq, sv.nseq, -1, 0)) { sk.settled = 0; if (judgeWalkedIn(R, &sk, &theJudged[n + 1], sk.nseq)) { readyNextFor(&theJudged[n + 1]); svClean = !wastesThree(&theJudged[n + 1]); if (!svClean) { svWaste[0] = wasteWhy; svWaste[1] = theJudged[n + 1].o.j.threes; svWaste[2] = theJudged[n + 1].o.j.threesThrough; }
          // (THE NEXT ANSWER: the survival line taken out as a three wasted, the survival search's next, each begun by a swap of its own,
          // judged in turn -- the first that wastes none takes its place: search/outlive.c altsOn)
          for (int a2 = 0; !svClean && a2 < sv.nalt; a2++) { Cand ak; if (!candOf(&ak, PLAY_SURVIVE, sv.alt[a2], sv.altN[a2], -1, 0)) continue; ak.settled = 0;
            if (judgeWalkedIn(R, &ak, &svAltJ, ak.nseq) && !wastesThree(&svAltJ)) { readyNextFor(&svAltJ); theJudged[n + 1] = svAltJ; svClean = 1; svAltUsed = a2 + 1; } }
          // (THE NEXT ANSWER, SENDING NONE THE MODE DOES NOT ASK: the survival line sending an attack outside the list, the survival search's
          // next judged in turn -- the first that wastes none, sends nothing outside the list and lives as it does, or is lost no sooner,
          // takes its place: the board's life the same, the attack the mode's: the log's svAlt= 100 and up)
          if (svClean && extraAttack(&theJudged[n + 1])) { const Judge *s0 = &theJudged[n + 1]; int live0 = s0->o.lives; double l0 = lostOf(s0);
            for (int a2 = 0; a2 < sv.nalt; a2++) { Cand ak; if (!candOf(&ak, PLAY_SURVIVE, sv.alt[a2], sv.altN[a2], -1, 0)) continue; ak.settled = 0;
              if (judgeWalkedIn(R, &ak, &svAltJ, ak.nseq) && !svAltJ.o.dead && !wastesThree(&svAltJ) && !extraAttack(&svAltJ) && svAltJ.met >= s0->met && (svAltJ.o.lives || (!live0 && lostOf(&svAltJ) >= l0))) {
                readyNextFor(&svAltJ); theJudged[n + 1] = svAltJ; svAltUsed = 100 + a2 + 1; break; } } }
          order[n] = &theJudged[n + 1]; n++; sortJudged(order, n); } }
    clockDue = svDue; clockShare = svShare;
    if (sv.set) svLost = sv.lostAt == FOREVER ? 1e9 : sv.lostAt;
  }
  // (THE NEAREST FOUR -- the owner: you could always turn it into a 4; zip and flatten, there is always a way that is no three: every
  // decision on a board at rest, the fewest swaps that line up four of a colour anywhere with no three on the way (search/break.c
  // clearNearLine) offered as a line, pressed straight)
  fourOffered = 0; fourOf = 0;
  if (!R->pop && !hasActivePanels(decQ.b) && !clockOut() && n < (int)(sizeof order / sizeof order[0]) - NSTRIP - 1) {
    int32_t fl[MAXPATH]; int nf = 0;
    if (clearNearLine(decQ.b, fl, &nf) < NEAR_MISS && nf > 0 && nf <= MAXLINE) {
      Cand fk; static Judge fourJ;
      // (pressed straight, rooted: each swap where its panels have risen to by then, and handed on named so)
      if (candOf(&fk, PLAY_CLEAR, fl, nf, -1, 0)) { fk.settled = 0; offered[PLAY_CLEAR]++;
        outRooted = 1; int ok = judgeCand(R, &fk, &fourJ); outRooted = 0;
        if (ok) { for (int s2 = 0; s2 < fourJ.o.j.nats && s2 < fourJ.k.nseq && s2 < MAXLINE; s2++) fourJ.k.seq[s2] = (CR(fourJ.k.seq[s2]) + fourJ.o.j.risen[s2]) * 8 + CC(fourJ.k.seq[s2]);
          readyNextFor(&fourJ); order[n++] = &fourJ; sortJudged(order, n); fourOffered = 1; fourOf = &fourJ;
          fourLog[0] = 1; fourLog[1] = fourJ.apCombo; fourLog[2] = fourJ.o.j.threes - fourJ.o.j.threesThrough; fourLog[3] = fourJ.o.lostAt; } }
    }
  }
  // (THE BOARD PLAYED ON: where nothing lives, the policy's own move offered as a line, then the
  // hold, that line and the best PLAY_LINES others each played on (playedLostOf), each its own PLAY_MS, up to the move's own frame, and
  // the order made again -- before the life after the line, which takes CONT_MS a line to the move's own frame)
  playAsked = playOut = playBeat = playOffered = 0; playTopLog = NOT_ASKED; playedHold = NOT_ASKED; playedHoldClock = decQ.b->clock;
  // (and in a game with no garbage at all, where nothing lives: the stack rising into the top is lost as surely, and what the line leaves the
  // window to clear with -- a four, never the three the press guard refuses -- decides it as much: endless, run 10520 endless 3, the
  // window spent to 5 on the mode's combos and the board lost at 1048 where only a three would have saved it)
  if ((decF.under || garbageComing() || !garbageSeen) && n && !order[0]->o.lives && clockFrameOut && !clockFrameOut()) {
    double due = clockDue, share = clockShare; clockDue = 0; clockShare = 0;
    static Judge playJ; Judge *PJ = 0;
    if (!R->pop) {
      int32_t pl[MAXPATH]; int np = policyLine(decQ.b, pl);
      // (kept to the reach: its swaps up to the first past it; where the first is past it, the cursor walks toward it while the bot
      // holds -- the way to the action)
      int r0 = decQ.b->curRow, c0 = decQ.b->curCol, p = 0;
      for (; p < np && iabs(CR(pl[p]) - r0) + iabs(CC(pl[p]) - c0) <= REACH_STEPS; p++) { r0 = CR(pl[p]); c0 = CC(pl[p]); }
      if (np > 0 && !p) { enR = CR(pl[0]); enC = CC(pl[0]); enOn = 1; }
      np = p;
      policyN = imin(np, MAXPATH); for (int q = 0; q < policyN; q++) policySeq[q] = pl[q]; policyClock = decQ.b->clock;
      int have = 0;
      for (int i = 0; i < n && !have && np > 0; i++) { const Judge *J = order[i]; have = !J->hold && J->k.nseq >= np; for (int q = 0; q < np && have; q++) have = J->k.seq[q] == pl[q]; }
      Cand pk;
      if (np > 0 && !have && candOf(&pk, PLAY_LEVEL, pl, np, -1, 0)) { pk.settled = 0; offered[PLAY_LEVEL]++;
        if (judgeCand(R, &pk, &playJ)) { readyNextFor(&playJ); order[n] = &playJ; PJ = &playJ; n++; playOffered = 1; } }
    }
    const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    int asked = 0;
    for (int pass = 0; pass < 3; pass++)
      for (int i = 0; i < n && !clockFrameOut(); i++) {
        Judge *J = order[i];
        if (pass == 0 ? J != H : pass == 1 ? J != PJ : (J == H || J == PJ || asked >= PLAY_LINES)) continue;
        if (J->o.lives || J->played != NOT_ASKED) continue;
        double sh = clockShareBegin(nowMs() + PLAY_MS);
        J->played = playedLostOf(J, PLAY_MS); playAsked++;
        clockShareEnd(sh);
        if (J->played == NOT_ASKED) playOut++;
        if (pass == 2) asked++;
        if (J == H) playedHold = J->played;
      }
    clockDue = due; clockShare = share;
    for (int i = 0; i < n; i++) playBeat += outplaysHold(order[i]);
    if (playAsked) sortJudged(order, n);
    playTopLog = order[0]->played;
  }
  // (THE LIFE AFTER THE LINE -- the owner: survival is not the line that buys the most frames alone, with nothing pressed after it: in
  // every mode, where nothing lives, the best lines -- in finish them the combos first -- are each judged with the survival search run on
  // from the board they leave (contLostOf), with the window that line leaves, and ranked on the later of that and their own loss: a line
  // lost at 137 if nothing more is pressed, on a board with room for the next block made by the next moves, is no emergency that only a
  // chain answers, and a line that walks the window out has no moves after it)
  // (asked up to the move's own frame, the host's hard stop, as the judging is -- the decision's own time is spent by then -- each line its
  // own CONT_MS)
  contAsked = 0;
  if (n && !order[0]->o.lives && clockFrameOut && !clockFrameOut()) {
    double due = clockDue, share = clockShare; clockDue = 0; clockShare = 0;
    for (int pass = 0; pass < 2; pass++)
      for (int i = 0; i < n && contAsked < CONT_LINES && !clockFrameOut(); i++) {
        Judge *J = order[i];
        if (J->hold || J->o.lives || J->o.dead || (pass == 0) != (finishAsked() && J->apCombo >= 4)) continue;
        double sh = clockShareBegin(nowMs() + CONT_MS);
        double c = contLostOf(J, CONT_MS); contAsked++;
        clockShareEnd(sh);
        if (c > 0) { int32_t f = c >= 1e9 ? FOREVER : (int32_t)c; if (J->extLost == NOT_ASKED || f > J->extLost) J->extLost = f; }
      }
    clockDue = due; clockShare = share;
    if (contAsked) sortJudged(order, n);
  }
  // (THE COMBO WITHOUT ITS CHAIN -- the owner: make the eight, and before or after it move the panels so the ones that fall make no
  // chain: in finish them, a combo of four or more on offer that sends a chain -- the best CUT8_LINES of them -- is judged
  // again with one swap more, after its trigger, then before its first, near its trigger's rows; the first whose combo is no smaller,
  // that sends no chain and whose board is lost no sooner, or is safe (FINISH_SAFE), takes its place -- a combo with a 2x tried as well;
  // for one past 2x, a 2x where no swap stops the chain whole)
  if (finishAsked() && n && clockFrameOut && !clockFrameOut()) {
    double due = clockDue, share = clockShare; clockDue = 0; clockShare = 0;
    int cut = 0, tried = 0;
    for (int i = 0; i < n && !clockFrameOut(); i++) {
      Judge *E = order[i];
      if (E->hold || E->o.dead || E->apCombo < 4 || E->apChainAll < 2 || E->k.nseq + 1 > MAXLINE || tried >= CUT8_LINES) continue;
      tried++;
      int tr = CR(E->k.seq[E->k.nseq - 1]), done = 0;
      static Judge CE, C2E; int have2 = 0;
      for (int side = 0; side < 2 && !done; side++)
        for (int r = imax(1, tr - 1); r <= tr + 4 && !done && !clockFrameOut(); r++)
          for (int c = 1; c < W && !done && !clockFrameOut(); c++) {
            int32_t seq[MAXLINE]; int ns = 0;
            if (side == 1) seq[ns++] = r * 8 + c;
            for (int q = 0; q < E->k.nseq; q++) seq[ns++] = E->k.seq[q];
            if (side == 0) seq[ns++] = r * 8 + c;
            Cand k; if (!candOf(&k, PLAY_ENTRY, seq, ns, E->k.aim, 0)) continue;
            k.settled = 0; k.twin = E->k.twin; k.x = E->k.x;
            double sh = clockShareBegin(nowMs() + CUT8_MS);
            int ok = judgeCand(R, &k, &CE);
            clockShareEnd(sh);
            if (!ok || CE.o.dead || CE.apCombo < E->apCombo || CE.apChainAll > 2) continue;
            // (lost no sooner, or safe at the finish -- FINISH_SAFE on, where key 1 counts both as living and the shorter chain wins)
            if (!(CE.o.lives || finishSafe(&CE) || (!E->o.lives && diesAt(&CE) >= diesAt(E)))) continue;
            // (no chain at all first -- the owner: finish them sends combos, not chains; a 2x kept for a line past it where none is found)
            if (CE.apChainAll >= 2) { if (E->apChainAll >= 3 && !have2) { C2E = CE; have2 = 1; } continue; }
            *E = CE; done = 1; cut++;
          }
      if (!done && have2) { *E = C2E; cut++; }
    }
    clockDue = due; clockShare = share;
    if (cut) sortJudged(order, n);
  }
  // THE THREE TAKEN OUT: each of the best lines that waste a three, judged again with one of its swaps left out at a time -- the line
  // without the swap that makes the three, where it does as well, is a line the order below keeps
  strippedCarry = 0;
  { int ns = 0, tried = 0, none = !(n && order[0]->o.lives), n0 = n;
    // (the line in progress first, whatever its place: without the swap that makes its three it is still the line in progress -- carried,
    // its swaps pressed so far not for nothing -- where otherwise the order puts it down whole as a wasted three)
    // (not where the list asks a chain: a chain's line is its swaps' order, and one swap left out is a chain begun from another place --
    // fill on seed 86, 25 and 23 against 26 and 26 with it on)
    int asksChain = 0; for (int i = 0; i < theList.n; i++) if (theList.aim[i].chain.op) asksChain = 1;
    int ci = -1; if (!asksChain) for (int i = 0; i < n0; i++) if (order[i] == carriedJ) ci = i;
    for (int i0 = -1; i0 < n0 && tried < STRIP_LINES && ns < NSTRIP && (leftMs() > 0 || stripTime()); i0++) {
      int i = i0 < 0 ? ci : i0;
      if (i < 0 || (i0 >= 0 && i == ci)) continue;
      const Judge *J = order[i];
      if (J->hold || !wastesThree(J) || J->k.nseq < 1) continue;
      tried++;
      // (a line that breaks garbage is judged so on the frame's own deadline, STRIP_MS each -- the searches have spent theirs by now;
      // any other in what the searches leave)
      int brk = J->apBroke > 0;
      // (THE LINE ENDED SHORT: a line that pays and then wastes a three in the swaps after its payoff -- a tail toward a next break that
      // does not come in it -- is the same line ended before that three: its longest such prefix that wastes none is kept)
      // (on the frame's own deadline, as the eight without its chain is -- the searches have spent theirs by now -- and only a line that
      // breaks garbage: its tail is the next break's set-up)
      for (int m = J->k.nseq - 1, tries = 0; J->apBroke > 0 && m >= 1 && tries < STRIP_TAIL && ns < NSTRIP && stripTime(); m--) {
        tries++;
        Cand k;
        if (!candOf(&k, J->k.play, J->k.seq, m, J->k.aim, J->k.extend)) continue;
        k.settled = J->k.settled; k.way = J->k.way;
        if (!stripJudge(R, &k, &stripped[ns]) || wastesThree(&stripped[ns])) continue;
        if (J == carriedJ && !asksChain && !strippedCarry) { stripped[ns].carried = 1; strippedCarry = &stripped[ns]; }
        if (none) readyNextFor(&stripped[ns]);
        order[n++] = &stripped[ns++];
        break;
      }
      for (int s = 0; s < J->k.nseq && J->k.nseq >= 2 && ns < NSTRIP && (brk ? stripTime() : leftMs() > 0); s++) {
        int32_t seq[MAXLINE]; int m = 0;
        for (int q = 0; q < J->k.nseq; q++) if (q != s) seq[m++] = J->k.seq[q];
        Cand k;
        if (!candOf(&k, J->k.play, seq, m, J->k.aim, J->k.extend)) continue;
        k.settled = J->k.settled; k.way = J->k.way;
        if (!(brk ? stripJudge(R, &k, &stripped[ns]) : judgeCand(R, &k, &stripped[ns])) || wastesThree(&stripped[ns])) continue;
        if (J == carriedJ && !asksChain && !strippedCarry) { stripped[ns].carried = 1; strippedCarry = &stripped[ns]; }
        if (none) readyNextFor(&stripped[ns]);
        order[n++] = &stripped[ns++];
      }
      // (THE THREE MOVED ASIDE -- the owner: a swap that lines up three, put one row up or down or one column over, lines up none: each
      // swap of the line in turn on each neighbouring pair, the rest as they were, judged again -- one that wastes no three is kept)
      static const int DR[4] = { 1, -1, 0, 0 }, DC[4] = { 0, 0, 1, -1 };
      for (int s = 0; s < J->k.nseq && ns < NSTRIP && (brk ? stripTime() : leftMs() > 0); s++)
        for (int d = 0; d < 4 && ns < NSTRIP && (brk ? stripTime() : leftMs() > 0); d++) {
          int r = CR(J->k.seq[s]) + DR[d], c = CC(J->k.seq[s]) + DC[d];
          if (r < 1 || r >= decQ.b->nrows || c < 1 || c + 1 > W) continue;
          int32_t seq[MAXLINE]; for (int q = 0; q < J->k.nseq; q++) seq[q] = J->k.seq[q];
          seq[s] = r * 8 + c;
          Cand k;
          if (!candOf(&k, J->k.play, seq, J->k.nseq, J->k.aim, J->k.extend)) continue;
          k.settled = J->k.settled; k.way = J->k.way;
          if (!(brk ? stripJudge(R, &k, &stripped[ns]) : judgeCand(R, &k, &stripped[ns])) || wastesThree(&stripped[ns])) continue;
          if (J == carriedJ && !asksChain && !strippedCarry) { stripped[ns].carried = 1; strippedCarry = &stripped[ns]; }
          if (none) readyNextFor(&stripped[ns]);
          order[n++] = &stripped[ns++];
        }
    }
    if (ns) sortJudged(order, n);
  }
  // NO WASTED THREE (the owner: no wasted threes, no excuses): a line whose clears break nothing and throw nothing is taken out of the
  // order, whatever the board's life -- no three is a save
  {
    // (every line that wastes one goes, the hold always left -- the press guard refuses what the order lets through, a walk spent for
    // nothing)
    // (and never the line in progress owing its three, where what is left of it makes no three of its own or ends in the chain, combo or
    // break that pays every one of them: the input pressed of it is spent, and taken out now it is spent for nothing -- a payoff that
    // comes before its board is lost (carryUnpaid): the answer tells the guard a line paid late is unpaid, and the guard refuses the
    // three of its own it makes at the press. Such a line making any three of its own is taken out, its threes followed through or not --
    // the line pressed straight through too: the answer tells the guard the same of every line carried)
    memset(twinWaste, 0, sizeof twinWaste); twinWasteC = twinWasteX = twinWasteN = 0;
    // (A COMBO THE MODE DOES NOT ASK -- a four is no wasted three (the owner: you could always turn it into a 4) -- is kept where no line
    // that wastes nothing lives and it lives, or is lost no sooner than the best of them: dying is not an option)
    // (the lines this cut keeps whatever they save: none that wastes a three, nor the line in progress paid too late making a three)
    int keepLives = 0; double keptLost = -1;
    for (int i = 0; i < n; i++) { if (wastesThree(order[i]) || (order[i]->carried && carryUnpaid && order[i]->o.j.threes > 0)) continue; if (order[i]->o.lives) keepLives = 1; else if (diesAt(order[i]) > keptLost) keptLost = diesAt(order[i]); }
    saveKeptBroke = 0; for (int i = 0; i < n; i++) if (!order[i]->hold && !(wastesThree(order[i]) || (order[i]->carried && carryUnpaid && order[i]->o.j.threes > 0)) && brokeSeen(order[i]) > saveKeptBroke) saveKeptBroke = brokeSeen(order[i]);
    carryDanger = inDanger(keepLives, keptLost);
    // (A SAVE FORGONE, for the log: a line taken out for its three that lives where none kept does, or is lost a break's time later than
    // the latest kept -- its play, its loss, the kept one's, and the nearest four's loss where one was offered: forgone=)
    forgone[0] = 0; forgone[2] = -1;
    if (!keepLives) for (int i = 0; i < n; i++) { const Judge *J = order[i]; int32_t ww = wasteWhy; int w = wastesThree(J); wasteWhy = ww;
      if (!w || J->hold || J->o.dead) continue;
      double l = J->o.lives ? 1e9 : lostOf(J);
      if ((J->o.lives || l >= keptLost + rankSave) && l > forgone[2]) { forgone[0] = 1; forgone[1] = J->k.play; forgone[2] = (int32_t)imin((int)l, 9999); forgone[3] = (int32_t)keptLost; forgone[4] = fourOf ? (int32_t)imin((int)lostOf(fourOf), 9999) : -1;
        // (and why its three wastes: the test (wastesThree), its threes and those followed through, the first three's frame, the payoff's
        // frame and why it did not pay -- 1 not the line's own, 2 not in time -- and its swaps)
        int32_t w2 = wasteWhy; wastesThree(J); forgone[5] = wasteWhy; wasteWhy = w2;
        forgone[6] = J->o.j.threes; forgone[7] = J->o.j.threesThrough; forgone[8] = J->o.j.w3At; forgone[9] = J->o.j.payAt; forgone[10] = J->o.j.payWhy; forgone[11] = J->k.nseq; } }
    // (the settings: a save taken saves_pct of decisions, a three for nothing let through pointless_pct of them -- every one at 100 and 0)
    // (the line in progress paid too late is taken out for its threes -- never where it is the board's save: run 25751's headless
    // large_garbage 5, 6566, a toward lost at 164 taken out beside every other line lost at 53, the board lost at 6619)
    int savesLet = chanceOf(DIAL(SAVES_PCT), decQ.b, 1), pointlessLet = chanceOf(DIAL(POINTLESS_PCT), decQ.b, 2);
    { int m = 0; for (int i = 0; i < n; i++) { if ((order[i]->carried && carryUnpaid && order[i]->o.j.threes > 0 && !(savesLet && isSave(order[i], keepLives, keptLost) && (order[i]->keptSave = 1)) && (wasteWhy = 1)) || (!pointlessLet && wastesThree(order[i]) && !(wasteWhy == 2 && !keepLives && (order[i]->o.lives || diesAt(order[i]) >= keptLost)) && !(savesLet && isSave(order[i], keepLives, keptLost) && (order[i]->keptSave = 1)) && !(order[i] == carriedJ && ((carrySave && !(order[i]->o.j.threes > 0)) || (carryOwed && (order[i]->o.j.threes <= 0 || (!carryUnpaid && (order[i]->apBroke > 0 || order[i]->apChain >= 2 || order[i]->apCombo >= 4))))))) ) { dropAs(order[i]->k.play, DROP_WASTE); xdCutBy(order[i], 1); if (order[i]->k.twin == 1 && wasteWhy >= 1 && wasteWhy <= 4) { twinWaste[wasteWhy]++; if (wasteWhy == 2) { twinWasteC = order[i]->apCombo; twinWasteX = order[i]->k.x.combo; twinWasteN = order[i]->apChain; } } if (order[i] == carriedJ) { carryWasted = 1; carryWaste[0] = wasteWhy; carryWaste[1] = order[i]->o.j.whole.chain; carryWaste[2] = aloneChain; carryWaste[3] = order[i]->o.j.threes; carryWaste[4] = order[i]->o.dead; carryWaste[5] = order[i]->o.j.w3At; carryWaste[6] = order[i]->o.j.payAt; carryWaste[7] = order[i]->o.j.payWhy; carryWaste[8] = order[i]->o.j.w3Path; { int32_t ww = wasteWhy; carrySaveOf[0] = (int32_t)(keptLost > 99999 ? 99999 : keptLost); carrySaveOf[1] = (int32_t)(diesAt(order[i]) > 99999 ? 99999 : diesAt(order[i])); carrySaveOf[2] = order[i]->o.lostAt; carrySaveOf[3] = cutsShort(order[i]); carrySaveOf[4] = order[i]->o.j.riseMade; carrySaveOf[5] = keepLives; carrySaveOf[6] = wastesThree(order[i]) ? wasteWhy : 0; wasteWhy = ww; } carriedJ = strippedCarry; if (!carriedJ) carryNone = 20; } } else order[m++] = order[i]; } n = m; } }
    if (fourOf) for (int i = 0; i < n; i++) if (order[i] == fourOf) fourLog[0] = 2;
  // THE WINDOW KEPT FOR A BREAK (the owner: the window reserve saves enough to make a break; spending too many actions is a dangerous
  // move): in the opener, or after it with the window already under half a break's walk, a line that lives by no break and leaves the
  // input window under a break's walk (BREAK_WALK) at the next block's landing (rank.c allowAtLanding) is taken out, the line in progress
  // and the hold kept; unless no line keeping it lives and its board lives or is lost a break's time later than the latest kept one's --
  // half a break's time where that one is lost within DANGER_BREAKS breaks' time (inDanger), and lost no sooner where it is lost within
  // a break's time
  // -- and after the opener, whatever the window now, never under half a break's walk at the next landing. A game no garbage has reached
  // or is on its way to keeps no reserve after the opener: the reserve is for the garbage to come
  if (pressAllowance >= 0 && !ruleNoEnemy && (garbageSeen || inOpener)) {
    int reserve = inOpener || pressAllowance < BREAK_WALK / 2 ? BREAK_WALK : BREAK_WALK / 2, keepLives = 0; double keptLost = -1;
    // (a line that breaks garbage passes: the reserve is kept to break with -- a break is pressed when it is there, or once everything has
    // landed, never held back to keep the window. After the opener, with no garbage on the board, what a line breaks is the first
    // of what lands, and the reserve is what the rest of the landing is broken with: there it passes as a break only where it breaks
    // a row (W cells) for each break's walk (BREAK_WALK) it presses -- BREAKS)
    // (and under garbage with no break offered, a line digging for one passes -- a toward, a ready, the garbage let down off its perch
    // (propose.c letDownCand) among them (rank.c digsForBreak): the break the reserve is kept for is not on the board, and the line that
    // digs for it is what the reserve is for -- run 16234 fill factory 3, the slab on one column for 450 frames, the let-down cut here
    // each time, nothing broken, the board lost)
    // (and under garbage the line in progress too -- the goal: never the next break pushed out of reach: a line begun that breaks none
    // and walks the window under the reserve at the next landing is the next break's window spent, begun or not)
    // (and FILL'S CHAINS WITH THE WINDOW SHORT -- put to the owner: under garbage, with the window under two breaks' walks, a chain line
    // that breaks nothing and is not the line in progress spends as any line keeping no reserve does)
    // (and fill's chain falling, extended into its list: decide.c fillExtends)
    #define EXTENDS_OWN(J) fillExtends(J)
    #define CHAIN_SHORT(J) (rankFill && decF.under && pressAllowance < 2 * BREAK_WALK && !(J)->hold && !(J)->carried && !((J)->apBroke > 0) && fillChainLine(J) && !EXTENDS_OWN(J))
    // (and under garbage with the window under two breaks' walks, a break passes only where it breaks a row for each break's walk it
    // presses, as it must with the garbage still on its way: a break walking the window out for a few cells leaves the next break none --
    // run 26309 fill factory 7, 14460: a break of 6 in 13 swaps begun with 31 actions, the window at 2 to the loss. Held to the reserve,
    // it is still the line the board keeps where it is lost a break's time later than every line that keeps the reserve)
    #define BREAKS(J) ((J)->apBroke > 0 && ((decF.under && pressAllowance >= 2 * BREAK_WALK) || inOpener || (J)->apBroke * BREAK_WALK >= W * lineWalk(J)))
    #define SPENDS(J) (CHAIN_SHORT(J) || (!EXTENDS_OWN(J) && !(J)->hold && !((J)->carried && !decF.under) && !BREAKS(J) && !(decF.under && !breakOffered && digsForBreak(J)) && allowAtLanding(lineWalk(J)) < reserve))
    for (int i = 0; i < n; i++) { if (SPENDS(order[i])) continue; if (order[i]->o.lives) keepLives = 1; else if (lostOf(order[i]) > keptLost) keptLost = lostOf(order[i]); }
    // (the reserve is for the garbage to come, never the board's life now -- the opener's own rule, openingSpends)
    double margin = !keepLives && keptLost >= 0 && keptLost < rankSave ? 0 : inDanger(keepLives, keptLost) ? rankSave / 2 : rankSave;
    int m = 0;
    for (int i = 0; i < n; i++) { const Judge *J = order[i];
      if (SPENDS(J) && !(!keepLives && !J->o.dead && (J->o.lives || lostOf(J) >= keptLost + margin))) { dropAs(J->k.play, DROP_FLOOR); xdCutBy(J, 2); continue; }
      order[m++] = order[i]; }
    n = m;
    #undef SPENDS
    #undef BREAKS
    #undef CHAIN_SHORT
    #undef EXTENDS_OWN
  }
  // THE REACH (the owner: can't move more than five, keep moves close by -- and no emergency lets one through): no line may walk the
  // cursor more than REACH_STEPS steps, rows and columns, from the cursor to its first swap or from one swap to the next
  // (THE LINE UP TO ITS FIRST FAR STEP: a line past the reach is offered as its swaps before the step that leaves it -- re-judged as a line
  // of its own, the cursor carried toward what the whole line was for within the reach -- and the rest let go; a line whose first swap is
  // past the reach has nothing to offer)
  { static Judge within[64]; int nw = 0, n0 = n;
    for (int i = 0; i < n0 && nw < 64 && !clockOut(); i++) { const Judge *J = order[i]; if (J->hold || !reachesFar(J)) continue;
      int p = reachPrefix(J); if (p < 1) continue;
      Cand c = J->k; c.nseq = p; c.settled = 0;
      if (judgeCand(R, &c, &within[nw]) && !within[nw].o.dead && !reachesFar(&within[nw])) { readyNextFor(&within[nw]); order[n++] = &within[nw]; nw++; reachCut--; }
    }
    // (and played on, where the decision's lines were: decide.c playedLostOf)
    if (nw && playedHoldClock == decQ.b->clock && playedHold != NOT_ASKED && clockFrameOut && !clockFrameOut()) {
      double due = clockDue, share = clockShare; clockDue = 0; clockShare = 0;
      for (int i = 0; i < nw && !clockFrameOut(); i++) {
        if (within[i].o.lives) continue;
        double sh = clockShareBegin(nowMs() + PLAY_MS);
        within[i].played = playedLostOf(&within[i], PLAY_MS); playAsked++;
        clockShareEnd(sh);
        if (within[i].played == NOT_ASKED) playOut++;
      }
      clockDue = due; clockShare = share;
    }
    if (nw) sortJudged(order, n); }
  // (THE WAY TO THE LINE THE REACH CUT: once the opener is over, under garbage with no break offered, the best line past the reach that
  // digs toward a break, lets a perch down, or outplays the hold (rank.c outplaysHold) is where the cursor is going: the way to the action
  // (enRoute, its own checks: lost no sooner, the reserve kept) walks it there in hops within the reach, unless a line in progress waits
  // for its own next swap)
  if (openerOver && decF.under && !breakOffered && !(ccPre && cwaitPre)) for (int i = 0; i < n; i++) { const Judge *J = order[i];
    if (!J->hold && !J->o.dead && J->k.nseq > 0 && farForNothing(J) && (digsForBreak(J) || outplaysHold(J))) { enR = CR(J->k.seq[0]); enC = CC(J->k.seq[0]); enOn = 1; break; } }
  // (NO STALLING UNDER GARBAGE -- the owner: efficiency is key, no wasted moves: under garbage, while the hold's own board stands a break's
  // time, a line that breaks none of it, does not live, does not dig toward a break (rank.c digsForBreak, a perch let down among them)
  // and is no flatten the window has room for (rank.c flattenFree) nor the finish's attack (rank.c finishFree) is taken out: the actions it
  // spends are the next break's, and the hold keeps them. Where the hold is lost within a break's time, a stall may be the life)
  // (NOT WHILE THE GARBAGE TURNS TO PANELS ONTO A FULL BOARD: every garbage cell on the board matched or popping, and the panels with
  // its cells over the life's peak -- there is nothing left to break, and the room a line clears is where those panels go. The window's
  // and the panels' cuts after it still hold: the next block's break is pressed out of what is left)
  // THE REACH AND NO FLIP AND BACK FIRST: a line either takes out whatever the board never stands as the life the spending cuts below
  // keep -- a line cut for what it spends where the best that keeps it is one the reach then takes out is a life given up for nothing
  n = cutAlways(order, n, farForNothing, &reachCut, 28);
  // NO FLIP AND BACK ACROSS DECISIONS: a line that swaps straight back the two panels the last decision swapped is taken out, whatever
  // the board
  n = cutAlways(order, n, undoesLast, &undoCut, 29);
  { int32_t t = turningOnly(decQ.b); turnFull = t > 0 && panelsOn(decQ.b) + t > lifePeakOf(); }
  { const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    if (decF.under && !turnFull && H && !H->o.dead && (H->o.lives || diesAt(H) >= rankSave)) n = cutAlways(order, n, stallsUnder, &stallCut, 30); }
  { const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    if (!decF.under && garbageComing() && H && !H->o.dead && H->readyNext == 1) n = cutAlways(order, n, spendsAhead, &aheadCut, 39); }
  { const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    overHold = 0;
    if ((decF.under || garbageComing()) && !ruleNoEnemy && H && !H->o.dead && (H->o.lives || diesAt(H) >= rankSave)) {
      overHold = H; overMat = R->keepOn && R->keep.t[KEEP_MATERIAL].op; overFloor = R->keep.t[KEEP_MATERIAL];
      { const Judge *cj0 = carriedJ; double cl = cj0 ? landLife(cj0) : -1;
        n = cutAlways(order, n, overspends, &overCut, 31);
        if (cj0 && !carriedJ && carryNone == 31) { carryCut31[0] = (int32_t)(cl < 1e9 ? cl : 99999); carryCut31[1] = (int32_t)(landLife(H) < 1e9 ? landLife(H) : 99999); } }
    } else if (decF.under && !ruleNoEnemy && H && !H->o.dead) {
      {
        overHold = H;
        const Judge *best = 0, *bestKeep = 0;
        for (int i = 0; i < n; i++) { const Judge *J = order[i]; if (J->o.dead) continue;
          if (!best || (J->o.lives && !best->o.lives) || (J->o.lives == best->o.lives && diesAt(J) > diesAt(best))) best = J;
          if (keepsWin(J) && (!bestKeep || (J->o.lives && !bestKeep->o.lives) || (J->o.lives == bestKeep->o.lives && diesAt(J) > diesAt(bestKeep)))) bestKeep = J; }
        winBest = best && bestKeep && (bestKeep->o.lives || (!best->o.lives && diesAt(bestKeep) >= diesAt(best)));
        n = cutAlways(order, n, drainsWin, &winCut, 36);
        overHold = 0; winBest = 0;
      }
      int rows = 0;
      for (int r = 1; r < decQ.b->nrows; r++) { int g = 0; for (int c = 1; c <= W; c++) if (decQ.b->p[r][c].f[ISGARBAGE] == 1) g = 1; rows += g; }
      if (rows >= RESERVE_ROWS || tallGarbage(&decQ)) {
        overHold = H; overMat = R->keepOn && R->keep.t[KEEP_MATERIAL].op; overFloor = R->keep.t[KEEP_MATERIAL];
        // (only where the best of the lines offered keeps them -- one living, else the one lost latest: a life is never given up for them)
        const Judge *best = 0, *bestKeep = 0;
        for (int i = 0; i < n; i++) { const Judge *J = order[i]; if (J->o.dead) continue;
          if (!best || (J->o.lives && !best->o.lives) || (J->o.lives == best->o.lives && diesAt(J) > diesAt(best))) best = J;
          if (keepsStock(J) && (!bestKeep || (J->o.lives && !bestKeep->o.lives) || (J->o.lives == bestKeep->o.lives && diesAt(J) > diesAt(bestKeep)))) bestKeep = J; }
        stockBest = best && bestKeep && (bestKeep->o.lives || (!best->o.lives && diesAt(bestKeep) >= diesAt(best)));
        n = cutAlways(order, n, spendsStock, &reserveCut, 35);
        overHold = 0; stockBest = 0;
      }
    } }
  if ((decF.under || garbageComing()) && pressAllowance >= 0 && !ruleNoEnemy) {
    landNext = landingAt(); nLandKeep = 0; landHold = 0;
    for (int i = 0; i < n && !landHold; i++) if (order[i]->hold && !order[i]->o.dead) landHold = order[i];
    for (int i = 0; i < n && nLandKeep < LAND_KEEPERS; i++) { const Judge *K = order[i];
      if (!K->o.dead && keepsLanding(K) && (K->o.lives || diesAt(K) > landNext || (K->played != NOT_ASKED && K->played > landNext)))
        landKeep[nLandKeep++] = K; }
    landLog[0] = landNext; landLog[1] = nLandKeep; landLog[2] = landHold ? 1 : 0;
    if (nLandKeep || landHold) n = cutAlways(order, n, spendsLanding, &landCut, 37);
    nLandKeep = 0;
  }
  // (and where the hold is lost within a break's time, the same lines are taken out while a line that grows neither lives or stands a
  // break's time: the life is kept, and taken from a line that leaves the garbage no tower to rest on)
  { const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    tallHold = (decF.under || garbageComing()) && H && !H->o.dead ? H : 0;
    if (tallHold) {
      double alt = H->o.lives || diesAt(H) >= rankSave ? landLife(H) : -1;
      for (int i = 0; i < n; i++) { const Judge *J = order[i];
        if (!J->hold && !J->o.dead && (J->o.lives || diesAt(J) >= rankSave) && !towerUp(J) && !perchUp(J)) { double l = landLife(J); if (l > alt) alt = l; } }
      if (alt < 0) tallHold = 0;
      tallAlt = alt;
    }
    if (tallHold) { n = cutAlways(order, n, growsTower, &tallCut, 33); n = cutAlways(order, n, growsPerch, &perchCut, 34); }
    tallHold = 0; }
  if ((decF.under || garbageComing()) && !ruleNoEnemy && pressAllowance >= 0) {
    dearN = 0; for (int i = 0; i < n; i++) dearOrd[dearN++] = order[i];
    n = cutAlways(order, n, dearBreak, &dearCut, 32);
  }
  // THE SMALLEST CLEAR (the custom bot's def_smallest_clear): a line that meets none of the style's aims and clears panels is taken out
  // where another line offered clears fewer, breaks garbage if it does, and lives as long or is lost no sooner -- what survives alike
  // is played with the least it can clear
  if (DIAL(CLEAR_LEAST) == 1) { leastN = 0; for (int i = 0; i < n; i++) leastOrd[leastN++] = order[i]; n = cutAlways(order, n, clearsMore, &leastCut, 40); }
  // BREAK AND SURVIVE, SMALLEST FIRST (def_smallest_clear 2): with no garbage on the board and holding alive at the horizon, it holds;
  // otherwise of the lines counted (under garbage every one not dead on its own play, elsewhere those alive at the horizon) a big one (a combo of four or more, a chain, a set-up or a zip) is taken out where a
  // smaller one lives, and of those left under garbage the breaks clearing fewest panels are kept and the clears that break nothing
  // taken out, elsewhere the lines clearing fewest. Where none is counted the order is as it was
  if (DIAL(CLEAR_LEAST) == 2) {
    const Judge *H = 0; int anySmall = 0, anyBreak = 0; int32_t minAll = 1 << 30, minBrk = 1 << 30;
    for (int i = 0; i < n; i++) { const Judge *J = order[i]; if (J->hold) H = J; }
    smallHoldOnly = !decF.under && H && !H->o.dead && H->o.lives;
    #define SMALL_COUNTS(J) (!(J)->o.dead && (decF.under || (J)->o.lives))
    for (int i = 0; i < n; i++) { const Judge *J = order[i]; if (!SMALL_COUNTS(J)) continue; if (!bigMove(J)) anySmall = 1; }
    for (int i = 0; i < n; i++) { const Judge *J = order[i]; if (!SMALL_COUNTS(J) || (anySmall && bigMove(J))) continue;
      if (J->apBroke > 0) { anyBreak = 1; if (J->o.j.clearedPanels < minBrk) minBrk = J->o.j.clearedPanels; }
      if (J->o.j.clearedPanels < minAll) minAll = J->o.j.clearedPanels; }
    smallBig = anySmall; smallBreak = decF.under && anyBreak; smallMin = smallBreak ? minBrk : minAll;
    n = cutAlways(order, n, notSmallest, &smallCut, 41);
    #undef SMALL_COUNTS
  }
  // THE WINDOW BACK BEFORE THE TOP (no garbage: the board is lost to its own rise, and saved only by a clear the window has the actions
  // for): a line -- the hold too -- after which the window does not hold a break's walk (BREAK_WALK) again, with the frames to press it
  // (PRESS_FRAMES an action), before its board is lost, leaves a board that cannot save itself; where another line does, it is taken out.
  // The rise and the window both counted: the presses leaving the window by each frame (core/nodes.h allowLeftAt), the frame each line's
  // board is lost (diesAt). Endless on main: the deaths with 5-12 actions left; held whatever the rise, 21 of 28 (idea354)
  if (!garbageSeen && pressAllowance >= 0 && DIAL(RULE_TOP)) {
    int n0w = n;
    int ok[MAXCANDS + 5 + NINTENT + NROUTE + NSTRIP], anyOk = 0;
    for (int i = 0; i < n; i++) {
      const Judge *J = order[i]; ok[i] = 1;
      if (J->o.lives || J->apBroke > 0) { anyOk = 1; continue; }
      double d = diesAt(J); if (d < 0 || d >= 1e299) { anyOk = 1; continue; }
      int walk = J->hold ? 0 : lineWalk(J), back = -1;
      // (the window is whole again once its length has passed -- every action in it gone -- so the frames asked end there: a board lost
      // far off asked to its frame was millions of steps, 5 s a decision and the board lost holding: endless on seed 86, 15754)
      int last = d < winLen ? (int)d : winLen;
      for (int t = 0; t <= last; t += 4) if (allowLeftAt(t, walk) >= BREAK_WALK) { back = t; break; }
      ok[i] = back >= 0 && back + BREAK_WALK * PRESS_FRAMES <= d;
      if (ok[i]) anyOk = 1;
    }
    if (anyOk) { int m = 0; for (int i = 0; i < n; i++) { if (!ok[i] && order[i] != opCarried) { xdCutBy(order[i], 3); if (order[i] == carriedJ) { carriedJ = 0; carryNone = 25; } } else order[m++] = order[i]; } n = m; windowCut = n0w - n; }
  }
  // NO 2x NOT TAKEN TO THREE (the owner: a 2x is taken to three, and one that cannot be is not made): a line whose chain ends at two
  // (rank.c shortChain) is taken out of the order -- unless every other line is lost within a break's time (rankSave) and a 2x lives,
  // or is lost later: only there is a 2x a save
  // (each such line, the best ranked first, offered beside it as a plain break where it can be: twoMadeThree)
  { static Judge remade[4]; int n0 = n;
    for (int i = 0, tries = 0; i < n0 && tries < 4 && n < MAXCANDS + 5 + NINTENT + NROUTE + NSTRIP && !clockOut(); i++)
      if (shortChain(order[i])) { if (twoMadeThree(R, order[i], &remade[tries]) && !farForNothing(&remade[tries])) { order[n++] = &remade[tries]; twoRemade++; } tries++; }   // (the reach holds for it as for every line: THE REACH, above)
    if (twoRemade) sortJudged(order, n); }
  { int keeps = 0, twoLives = 0; double twoLost = -1, keptLost = -1;
    for (int i = 0; i < n; i++) {
      if (shortChain(order[i])) { if (order[i]->o.lives) twoLives = 1; else if (lostOf(order[i]) > twoLost) twoLost = lostOf(order[i]); }
      else if (spendsReserve(order[i])) continue;   // (a line that spends the window the next break is pressed from keeps nothing)
      else if (order[i]->o.lives) keeps = 1; else if (lostOf(order[i]) > keptLost) keptLost = lostOf(order[i]);
    }
    int why = keeps ? 1 : 0;
    // (the owner: don't die -- a 2x is kept out only where a line that makes none lives, or is lost no sooner than the best 2x)
    if (!keeps && !twoLives && keptLost >= 0 && twoLost <= keptLost) keeps = 1, why = 3;
    twoWhy = why; twoLostLog = twoLives ? 1e300 : twoLost; twoKeptLog = keptLost;
    // (not where the list asks no chain: a 2x taken to three is a bigger slab the mode does not ask)
    // (nor the line in progress begun on its 2x: the input pressed of it is spent, and taken out now it is spent for nothing)
    if (DIAL(NO_TWO) && keeps && listChainCap() > 0) { int m = 0; for (int i = 0; i < n; i++) { if (shortChain(order[i]) && order[i] != opCarried && !(order[i] == carriedJ && (carryTwo || carryOwed))) { dropAs(order[i]->k.play, DROP_TWO); xdCutBy(order[i], 4); twoDropped++; if (order[i] == carriedJ) { carriedJ = 0; carryNone = 24; } } else order[m++] = order[i]; } n = m; } }
  // NO CLEAR FOR BLOCKS THAT HAVE NOT LANDED (the owner: low, spend less and break): garbage queued behind the board's own motion and
  // none on the board (outcome.c holdQueueAt), below the material floor, nothing living -- a clear that breaks nothing (spends) is taken
  // out of the order where a line that leaves more of the panels is offered, unless its board lasts a break's time (rankSave) longer
  // than that line's once the blocks have landed, the drop it puts off taken out (outcome.c putOff). However near the kept line's loss,
  // so long as its board is still there a reaction after the blocks drop, when the first move can answer them: no line breaks a block
  // before it lands, and the break after it is made of the panels kept. The line in progress is held to it like any other
  if (n && !order[0]->o.lives && holdQueueAt() != NOT_ASKED && DIAL(RULE_PUTOFF)) {
    const Judge *kept = 0;
    for (int i = 0; i < n; i++) { const Judge *J = order[i];
      if (J->spends || J->o.dead || J->o.matLeft < 0 || diesAt(J) < holdQueueAt() + rankReact) continue;
      if (!kept || J->o.matLeft > kept->o.matLeft || (J->o.matLeft == kept->o.matLeft && diesAt(J) > diesAt(kept))) kept = J; }
    if (kept) { int m = 0;
      for (int i = 0; i < n; i++) { const Judge *J = order[i];
        if (J->spends && J != opCarried && J->o.matLeft >= 0 && J->o.matLeft < kept->o.matLeft && diesAt(J) - diesAt(kept) < rankSave) { putOffCut++; xdCutBy(J, 6); if (J == carriedJ) { carriedJ = 0; carryNone = 27; } }
        else order[m++] = order[i]; }
      n = m; }
  }
  // (NO COMBO THE MODE DOES NOT ASK FOR, where a three does as well: the line ranked first making one is played with each of its swaps
  // left out in turn, and one that makes none, lives as long, breaks as much and makes as much of the list is the line -- a fourth panel
  // walked in by a swap the break did not need is a panel and a walk for nothing (the owner: no mode asks a combo of four))
  if (n && order[0] && !order[0]->hold && comboOutside(order[0])) dropCombo(R, order[0]);
  // (EVERY SWAP THE LINE NEEDS, NO OTHER -- the owner: everything is about efficiency: the line ranked first, each of its swaps left
  // out in turn; one it loses nothing without -- it lives as long, breaks as much, chains and combos as much, leaves its next break no
  // farther, and is ranked no lower -- is taken out and the line judged again: the walk to that swap and its press are inputs for
  // nothing. A swap and its swap back, a swap of two panels alike and a swap back of the last pair pressed are such swaps.)
  // (NO SWAP AMONG THE SLABS THAT BREAKS NOTHING -- the owner: it shouldn't go up there to make any swap that doesn't break; if it goes
  // there, it breaks: under garbage, a line that swaps among the garbage and breaks none of it is not played while any line that does
  // not, the hold among them, is not lost already)
  // (the one exception, the owner's -- a Shogun: the garbage under the swap about to convert -- matched and popping, not converted yet --
  // and the swap setting up
  // that drop to make something: a clear or a chain once it lands)
  #define AMID_BANNED(J) (amidGarbage(J) && !(popLeft(decQ.b) > 0 && ((J)->apChainAll >= 2 || (J)->apCombo >= 3)))
  if (decF.under && n > 1) {
    int other = 0; for (int i = 0; i < n && !other; i++) if (!order[i]->o.dead && !AMID_BANNED(order[i])) other = 1;
    if (other) { int m = 0; for (int i = 0; i < n; i++) { if (AMID_BANNED(order[i]) && order[i] != opCarried) { amidDropped++; xdCutBy(order[i], 5); if (!order[i]->o.dead) { double dl = order[i]->o.lives ? 99999 : lostAtOf(order[i]->o.lostAt, 0); if (dl > amidBest) amidBest = dl; } if (order[i] == carriedJ) { carriedJ = 0; carryNone = 26; } } else order[m++] = order[i]; } n = m; }
  }
  #undef AMID_BANNED
  // DYING IS NOT AN OPTION, AFTER EVERY CUT (the owner: dying is not an option): each cut above keeps a line as the board's save by
  // its own measure -- against the best line it leaves, which a later cut may take out, or with the walk charged -- so a row of cuts can
  // leave the hold alone beside lines that outlived it. One net for them all: where after every cut nothing left outlives the hold by a
  // break's time (rankSave), the best line any cut took out -- not lost on its own board, cutting no chain of the board's short, its
  // swap leaving the rise a three only where the hold's board is in danger (isSave's own terms: the press guard refuses the others) --
  // never one that walks the wait's window out for no break while the hold's own board stands a break's time (rank.c waitSpent) --
  // that lives or is lost (diesAt: no walk charged, the walk is the order's preference, never life) a break's time after the hold goes
  // back; the line in progress first among equals, its hand given back -- and never beside a line in progress the cuts left: the board
  // has its line, and a line put back over it is the line in hand put down (the check: the line in progress paid before its loss, kept). Cut as a wasted three it goes back the board's save (keptSave:
  // answer.c wastes 1). Run 26728 fill large_garbage 3, 19441: the toward in progress lost at 243 cut as waste, the lines it was
  // measured against cut by the floor and the landing, the hold lost at 23 played, the board lost at 19464; the same run's factory 6,
  // 10435: a break lost at 305 cut by the floor beside the hold lost at 51; run 26811 factory 1, 12476: survive lost at 140 cut as waste
  // beside the hold lost at 33. The log's back=play:lost:the hold's:the cut
  // (the margin a line outlives the hold by: a break's time, and in danger -- the hold lost within DANGER_BREAKS breaks' time -- a
  // reaction's, as the save test's (isSave). Run 27110 switching factory 2, 2458-2630: a line cut by the floor or the landing outliving
  // the hold by about 70 frames at each decision, the hold played each time to the loss)
  if (netN && n) {
    Judge *H = 0, *B = 0; int out = 0, bw = 0;
    for (int i = 0; i < n; i++) if (order[i]->hold) H = order[i];
    double mg = H && inDanger(0, diesAt(H)) ? rankReact : rankSave;
    for (int i = 0; i < n && H && !out; i++) if (!order[i]->hold && (order[i]->carried || (!order[i]->o.dead && (order[i]->o.lives || diesAt(order[i]) >= diesAt(H) + mg)))) out = 1;
    if (H && !H->o.lives && !out) {
      int danger = inDanger(0, diesAt(H));
      for (int k = 0; k < netN; k++) { Judge *J = netJ[k]; int in = 0;
        for (int i = 0; i < n && !in; i++) in = order[i] == J;
        if (!(netWhy[k] == 1 || netWhy[k] == 2 || netWhy[k] == 36 || netWhy[k] == 37)) continue;   // (the waste cut, the floor, the window kept, the landing's reserve: the cuts that keep something for later. The reach, the swap back, the stall and the block's reserve are the owner's rules whatever the board's life, each with its check)
        // (A LINE THE JUDGE CALLS DEAD THAT BROKE GARBAGE ON THE WAY is still a line: dead is the judge seeing the board lost before it
        // had followed the line to its end, at a frame it reports (o.lostAt) -- not a line worse than the others. It is read by that
        // frame, under the same bar. Run 26811 fill large_garbage 2, 14809: the search's break of six in nine swaps judged dead, lost at
        // 235, cut by the floor; survive lost at 113 played, no break found again, the board lost)
        #define NET_DEADOK(J) ((J)->o.dead && (J)->o.j.made.broke > 0 && (J)->o.lostAt > 0 && (J)->o.lostAt != FOREVER && (J)->o.lostAt != NOT_ASKED)
        #define NET_LOST(J) ((J)->o.dead ? (double)(J)->o.lostAt : diesAt(J))
        if (in || J->hold || (J->o.dead && !NET_DEADOK(J)) || cutsShort(J) || (J->o.j.riseMade && !danger) || waitSpent(J, H) || !(J->o.lives || NET_LOST(J) >= diesAt(H) + mg)) continue;
        // (AND NOT THE LINE THAT BREAKS NOTHING AND WALKS THE WINDOW OUT FOR LESS THAN A SAVE'S TIME: in danger the bar above is a
        // reaction's time, and a line a few frames past the hold goes back whatever it spends. One that breaks no garbage and walks the
        // allowance to within one where the allowance is eight or under (a long toward at fifteen or twenty is the net's to return as
        // before), lost a few frames after the hold -- under a third of a break's time, rank.c fewOverHold's bar: run 29732 fill factory 3,
        // 10359, a setup of two lost 66 frames after the hold walked eight of eight and the board lived by it -- buys those frames with the window the next
        // break needs: it stays cut. Run 29526 fill factory 1, 6045: a level of two swaps lost at 115 beside the hold lost at 93, cut by
        // the floor and put back, walked five of an allowance of five; the hold there found a survive lost at 363 at 6063 and a break
        // at 6077 (the takeover from 6032), the game none, the board lost at 6203)
        if (!in && !J->hold && J->apBroke <= 0 && !J->o.lives && pressAllowance >= 0 && pressAllowance <= 8 && lineWalk(J) >= pressAllowance - 1 && NET_LOST(J) < diesAt(H) + rankSave / 3) continue;
        if (!B || (J->o.lives && !B->o.lives) || (J->o.lives == B->o.lives && (NET_LOST(J) > NET_LOST(B) || (NET_LOST(J) == NET_LOST(B) && J == netCarried)))) { B = J; bw = netWhy[k]; } }
      // (the log's netNo=: nothing put back -- the line the four cuts took that the judge has lost latest, and what refused it: 1 dead,
      // 2 the board's chain cut short, 3 the rise's three, 4 the wait's window spent, 5 its loss, played on, inside the margin)
      if (!B) { const Judge *N = 0;
        for (int k = 0; k < netN; k++) { const Judge *J = netJ[k]; int in = 0;
          for (int i = 0; i < n && !in; i++) in = order[i] == J;
          if (in || J->hold || !(netWhy[k] == 1 || netWhy[k] == 2 || netWhy[k] == 36 || netWhy[k] == 37)) continue;
          if (!N || (J->o.lives && !N->o.lives) || (J->o.lives == N->o.lives && lostAtOf(J->o.lostAt, 0) > lostAtOf(N->o.lostAt, 0))) N = J; }
        if (N) { netNo[0] = N->k.play; netNo[1] = N->o.lives ? -1 : (int32_t)imin((int)lostAtOf(N->o.lostAt, 0), 9999); netNo[2] = N->extLost == NOT_ASKED ? -2 : (int32_t)imin((int)lostAtOf(N->extLost, 0), 9999);
          netNo[3] = N->o.dead && !NET_DEADOK(N) ? 1 : cutsShort(N) ? 2 : N->o.j.riseMade && !danger ? 3 : waitSpent(N, H) ? 4 : 5; netNo[4] = (int32_t)imin((int)diesAt(H), 9999); } }
      if (B) { if (bw == 1 || bw == 20) B->keptSave = 1; order[n++] = B;
        backLog[0] = B->k.play; backLog[1] = B->o.lives ? -1 : (int32_t)imin((int)NET_LOST(B), 9999); backLog[2] = (int32_t)imin((int)diesAt(H), 9999); backLog[3] = bw + (B->o.dead ? 1000 : 0); backLog[4] = bw == 1 && B->o.j.threesUnused > 0;   // (1000 and the cut: a line the judge called dead)
        if (B == netCarried && !carriedJ) { carriedJ = B; carryNone = netNone; if (bw == 1) carryWasted = 0; }
        sortJudged(order, n); }
    }
    // (AND THE BAR IS THE BEST LINE LEFT, FOR A BREAK: a line left that only buys frames outlives the hold and the net above stays out --
    // and the break the same cuts took out, lost a save's time later than every line left, stays cut. Where no line left lives and none
    // is a line in progress that breaks garbage, the best line cut by the same four that breaks garbage (apBroke), under the same exclusions, lost a
    // save's time after the last of the lines left, goes back. Run 26811 fill factory 1, 12333 (the takeover at 12251): a break of six
    // lost at 302 cut by the floor, a clear lost at 176 that breaks nothing played beside the hold lost at 49; no break found from
    // 12351 on, the board lost. The log's back= with 2000 and the cut)
    else if (H && !H->o.lives) {
      double M = diesAt(H); int stop = 0;
      for (int i = 0; i < n && !stop; i++) { const Judge *L = order[i];
        if (L->hold) continue;
        // (THE LINE IN PROGRESS THAT BREAKS NOTHING IS A LINE LEFT: it stops the net only where it breaks garbage itself -- else its loss
        // is the bar, and the break lost two saves' time after it goes back. Run 28975 fill factory 8, 7000: a carry two swaps
        // from its end, breaking none, lost at 193, kept; the search's break of six in eleven swaps, judged dead and lost at 539, cut by
        // the floor and left out; 7013 the same; no break found again, the board lost at 7262. The takeover at 6972, a toward in hand
        // that made no list, put the same break back (back=break_search:539:240:w3002) and lived)
        // (and the one that breaks garbage stops it only where its own board stands a save's time: lost sooner, it is a line left too, its
        // bar the same -- run 29209 switching factory 2, 11718: the line in hand as a wait, breaking six, lost at 24 with the hold; the same
        // line pressed now, lost at 393, cut as a waste and left out, the board lost at 11741)
        if ((L->carried && L->apBroke > 0 && diesAt(L) >= rankSave) || (!L->o.dead && L->o.lives)) stop = 1;
        // (its bar a save's time higher: the swaps it pressed are spent, and a break one save's time later is the walk begun again --
        // run 23640 finish large_garbage 8, 17293, test paid: the line in hand lost at 260, a break lost at 376, the line carried on)
        else if (L->carried) { if (diesAt(L) + rankSave > M) M = diesAt(L) + rankSave; }
        else if (!L->o.dead && diesAt(L) > M) M = diesAt(L); }
      if (!stop) {
        int danger = inDanger(0, diesAt(H));
        for (int k = 0; k < netN; k++) { Judge *J = netJ[k]; int in = 0;
          for (int i = 0; i < n && !in; i++) in = order[i] == J;
          if (!(netWhy[k] == 1 || netWhy[k] == 2 || netWhy[k] == 36 || netWhy[k] == 37)) continue;
          if (in || J->hold || J->apBroke <= 0 || (J->o.dead && !NET_DEADOK(J)) || cutsShort(J) || (J->o.j.riseMade && !danger) || waitSpent(J, H) || !(J->o.lives || NET_LOST(J) >= M + rankSave)) continue;
          if (!B || (J->o.lives && !B->o.lives) || (J->o.lives == B->o.lives && (NET_LOST(J) > NET_LOST(B) || (NET_LOST(J) == NET_LOST(B) && J == netCarried)))) { B = J; bw = netWhy[k]; } }
        if (B) { if (bw == 1 || bw == 20) B->keptSave = 1; order[n++] = B;
          backLog[0] = B->k.play; backLog[1] = B->o.lives ? -1 : (int32_t)imin((int)NET_LOST(B), 9999); backLog[2] = (int32_t)imin((int)M, 9999); backLog[3] = bw + 2000 + (B->o.dead ? 1000 : 0); backLog[4] = bw == 1 && B->o.j.threesUnused > 0;   // (2000 and the cut: a break put back over the best line left, whose loss is the third field)
          if (B == netCarried && !carriedJ) { carriedJ = B; carryNone = netNone; if (bw == 1) carryWasted = 0; }
          sortJudged(order, n); } }
    }
  }
  // (THE SWAP BACK THAT IS THE BIGGER BREAK: the flip back is the owner's rule whatever the board's life, with its check -- never for a
  // line lost a break's time sooner (the reach step below). The order's own cut of it had no such check, and the nets above leave it cut:
  // under garbage, where no line left lives, the line the flip back took out that breaks more garbage than every line left and is lost a
  // save's time after the last of them -- two after a line in progress, as the net above counts it -- goes back, under the nets' own
  // exclusions. The log's back= with 4000 and the cut)
  if (netN && n && !backLog[0] && decF.under) {
    Judge *H = 0, *B = 0; double M = -1; int32_t most = 0; int stop = 0;
    for (int i = 0; i < n; i++) { Judge *L = order[i];
      if (L->hold) { H = L; if (L->o.lives) stop = 1; else if (diesAt(L) > M) M = diesAt(L); continue; }
      if (!L->o.dead && L->o.lives) stop = 1;
      else if (L->carried) { if (diesAt(L) + rankSave > M) M = diesAt(L) + rankSave; }
      else if (!L->o.dead && diesAt(L) > M) M = diesAt(L);
      if (L->apBroke > most) most = L->apBroke; }
    if (H && !stop) {
      int danger = inDanger(0, diesAt(H));
      for (int k = 0; k < netN; k++) { Judge *J = netJ[k]; int in = 0;
        for (int i = 0; i < n && !in; i++) in = order[i] == J;
        if (netWhy[k] != 29) continue;
        if (in || J->hold || J->apBroke <= most || (J->o.dead && !NET_DEADOK(J)) || cutsShort(J) || (J->o.j.riseMade && !danger) || waitSpent(J, H) || !(J->o.lives || NET_LOST(J) >= M + rankSave)) continue;
        if (!B || (J->o.lives && !B->o.lives) || (J->o.lives == B->o.lives && NET_LOST(J) > NET_LOST(B))) B = J; }
      if (B) { order[n++] = B;
        backLog[0] = B->k.play; backLog[1] = B->o.lives ? -1 : (int32_t)imin((int)NET_LOST(B), 9999); backLog[2] = (int32_t)imin((int)M, 9999); backLog[3] = 29 + 4000 + (B->o.dead ? 1000 : 0); backLog[4] = 0;
        sortJudged(order, n); } }
  }
  for (int pass = 0; pass < 4 && n && order[0] && !order[0]->hold && order[0]->k.nseq >= 2 && !clockOut(); pass++) {
    static Cand w; static Judge JL; Judge *J = order[0]; int took = 0;
    for (int i = 0; i < J->k.nseq && !took && !clockOut(); i++) {
      w = J->k; w.nseq = 0; w.xNats = 0;
      for (int q = 0; q < J->k.nseq; q++) if (q != i) w.seq[w.nseq++] = J->k.seq[q];
      if (!judgeCand(R, &w, &JL) || JL.o.dead) continue;
      // (a swap whose life bought is less than the time its own walk takes, and less than a break's time, is a swap for nothing --
      // pointless moves, the far ones above all, waste the window; a swap that buys a break's time is never one)
      double walkSaved = (double)WALK_FRAMES * imax(0, lineWalk(J) - lineWalk(&JL)), bought = diesAt(J) - diesAt(&JL);
      int forNothing = !J->o.lives && !JL.o.lives && bought <= walkSaved && bought < rankSave && walkSaved > 0 && lostAlike(J, &JL);
      if (!JL.o.lives && (J->o.lives || (diesAt(&JL) < diesAt(J) && !forNothing))) continue;
      if (imax(0, JL.apBroke) < imax(0, J->apBroke) || JL.apChain < J->apChain || JL.apCombo < J->apCombo || JL.apChainAll < J->apChainAll) continue;
      if (J->o.nearAfter >= 0 && JL.o.nearAfter > J->o.nearAfter) continue;
      // (nor a swap of a line that lets the garbage down, unless the line lets it down as far without it: rank.c letsDown)
      if (letsDown(J) && !(restOn(&JL) >= 0 && restOn(&JL) <= restOn(J))) continue;
      // (nor one that, a swap less, clears panels below the floor and breaks nothing where the line clears none: the panels are what it loses)
      if (JL.spends && !J->spends) continue;
      if (!forNothing && compareJudged(&JL, J) > 0) continue;
      JL.carried = J->carried; *J = JL; took = 1; needlessTrimmed++;
    }
    if (!took) break;
  }
  // (and a line of one swap that buys less than its own walk takes, making, breaking and bringing nothing nearer, is the hold -- a far
  // swap for nothing is the waste the owner sees most; a plain three is no chain, and a break brought nearer that keeps the board no
  // longer is a walk for nothing -- only a board left ready where the hold leaves none is kept)
  // (nor the swap that lets the garbage down onto more of the stack where no break is offered: rank.c letsDown)
  // (but never a flatten the window has room for: rank.c flattenFree -- the board it leaves is the one the next break is walked on)
  if (n && order[0] && !order[0]->hold && order[0]->k.nseq == 1 && !order[0]->o.lives && !letsDown(order[0]) && !flattenFree(order[0])) {
    Judge *J = order[0]; const Judge *h = 0; int hi = -1;
    for (int i = 1; i < n; i++) if (order[i]->hold) { h = order[i]; hi = i; break; }
    if (h && !h->o.dead && !(J->apBroke > 0) && (J->apChainAll <= h->apChainAll || J->apChainAll < 2) && J->apCombo < 3 && !(J->o.j.ready == 1 && h->o.j.ready != 1) &&
        !(J->o.nearAfter >= 0 && h->o.nearAfter >= 0 && J->o.nearAfter < h->o.nearAfter && diesAt(J) >= diesAt(h)) &&
        diesAt(J) - diesAt(h) <= (double)WALK_FRAMES * lineWalk(J) && diesAt(J) - diesAt(h) < rankSave && lostAlike(J, h) && lineWalk(J) > 0) {
      Judge *hh = order[hi]; for (int k = hi; k > 0; k--) order[k] = order[k - 1]; order[0] = hh; needlessTrimmed++; outlivingFirst(order, n); }
  }
  // (and a line of nothing but swaps of two panels alike is the hold: the board it leaves is the board as it is)
  if (n && order[0] && !order[0]->hold && order[0]->o.j.sames && order[0]->k.nseq >= 1) {
    Judge *J = order[0]; int all = 1;
    for (int i = 0; i < J->k.nseq && all; i++) if (!(i < 64 && (J->o.j.sames >> i & 1))) all = 0;
    if (all) for (int i = 1; i < n; i++) if (order[i]->hold) { Judge *h = order[i]; for (int k = i; k > 0; k--) order[k] = order[k - 1]; order[0] = h; samesTrimmed = 2; outlivingFirst(order, n); break; }
  }
  phaseMs[0] = (int32_t)(t1 - t0); phaseMs[1] = (int32_t)(t2 - t1); phaseMs[2] = (int32_t)(nowMs() - t2);
  return n;
}

// 5. PLAY: the raise when the opening calls for it, a hold while the raise waits for a busy board, else the first candidate in the one
// order -- a line's first swap, or the hold
typedef struct { const Judge *top, *line; int32_t name, nlive, ncands, urgent, wait, deferred; } Played;
// (the hold put in a line's place only where the board it leaves is lost no sooner, as the engine has it: the owner -- you can't choose to
// die)
static int taHoldNoSooner(const Judge *line, int n) {
  if (!line) return 1;
  for (int i = 0; i < n; i++) if (order[i]->k.play == PLAY_HOLD) return diesAt(order[i]) >= diesAt(line);
  return 0;
}
// THE BOARD THE OPENER BUILDS ON (opTarget): the question's board flattened -- search/level.c's swap, played and settled, again and again
// while one is found, OP_FLAT at most, into opFlat -- then raised `rows` rows on the engine, the raise key held as the game would take
// it. 0 where the board is lost on the way.
#define OP_FLAT 8
static int32_t opFlat[OP_FLAT], opFlatN, opFlatPlayed;
static Ctx *opTCtx;
static int opTarget(const Question *q, int32_t rows, Question *out) {
  static Board *cur, *tgt; if (!cur) { cur = nb_new(); tgt = nb_new(); } if (!cur || !tgt) return 0;
  cloneBoard(cur, q->b); opFlatN = 0;
  for (int k = 0; k < OP_FLAT && !clockOut(); k++) {
    Question t = *q; t.b = cur; t.narr = 0;
    int32_t sw = level(&t, NOT_ASKED), walk[2], nw = 0;
    // (with no one swap that flattens, a panel walked two cells -- search/level.c levelWalk)
    if (!sw && opFlatN + 2 <= OP_FLAT) nw = levelWalk(&t, NOT_ASKED, walk);
    if (!sw && !nw) break;
    Ctx *x = opTCtx = ctxOf(opTCtx);
    int root = rootOf(x, &t); if (root < 0) break;
    int nd = sw ? step(x, root, MK_SETTLE, CR(sw), CC(sw), 0) : step(x, step(x, root, MK_SETTLE, CR(walk[0]), CC(walk[0]), 0), MK_SETTLE, CR(walk[1]), CC(walk[1]), 0);
    if (!liveNode(x, nd)) break;
    const Board *b = ensureBoard(x, nd); if (!b) break;
    cloneBoard(cur, b);
    if (sw) opFlat[opFlatN++] = sw; else { opFlat[opFlatN++] = walk[0]; opFlat[opFlatN++] = walk[1]; }
  }
  cloneBoard(tgt, cur);
  int32_t top0 = fullTop(tgt);
  for (int32_t f = 0; fullTop(tgt) < top0 + rows && tgt->gameOverClock <= 0 && f < 60 * rows; f++) { tgt->input = RAISE_IN; run(tgt); }
  if (tgt->gameOverClock > 0) return 0;
  tgt->input = 0;
  *out = *q; out->b = tgt; out->narr = 0;
  return 1;
}
// (an opening plan the decision may press: set-ups to press, a chain longer than the board's own trigger's and one the mode asks for,
// its set-ups pressed before the next block lands)
// (and, no garbage shown yet, its trigger pressed by OPEN_FIRE_BY: the opener's chain goes before anything can land on it)
static int opBefore(void) { return decF.next == NOT_ASKED && decQ.b->clock < OPEN_FIRE_BY; }
// (pass 0: a chain the mode asks for, fired by OPEN_FIRE_BY; 1: a chain of OP_FAST_CH or more fired by then -- a chain going is a board
// that cannot top out, and the extension grows it while it falls; 2 -- the owner: start with a 2 and extend: a chain of two fired by then,
// its fall extended to the eight -- before a longer plan fired late, whose many swaps are as many chances to come apart; 3: a chain of
// OP_FAST_CH or more fired within OP_LATE of it; 4: a chain the mode asks for, fired when it can)
#define OP_FAST_CH 3
#define OP_LATE 60   // (the frames past OPEN_FIRE_BY pass 3 takes a chain fired in: about four set-ups' worth)
#define OP_PASSES 5
#define OP_START_CH 2
static int32_t opFireBy(int pass) { return OPEN_FIRE_BY + (pass == 3 ? OP_LATE : 0); }
static int32_t opPassLeast(int pass) { return pass == 1 || pass == 3 ? OP_FAST_CH : pass == 2 ? OP_START_CH : 0; }
static int opFits(const OpPath *p, int32_t trigCh, int pass) {
  int32_t frames = (p->len + 1) * OPEN_SWAP_FRAMES; int by = pass < 4;
  return p->len > 0 && p->ch > trigCh && (opPassLeast(pass) ? p->ch >= opPassLeast(pass) : opAsked(p->ch)) && !(decF.next != NOT_ASKED && decF.next <= frames) &&
         !(by && opBefore() && decQ.b->clock + frames > opFireBy(pass) + OPEN_SWAP_FRAMES);
}
// THE SECOND CHAIN BUILT UNDER THE FIRST (the owner: two 4-chains): the board the falling chain leaves once it has landed, the opening's
// plan grown there in a share of the decision's time; the plan's next set-up pressed now where it would be pressed then -- its two panels,
// and every panel under them in their columns, where they will be once the chain lands and none of them moving -- and only where the
// chain falls on as long as it does left alone. 0 where there is none.
#define OP_SECOND_DESIGN 0.6   // (the designer's part of it)
#define OP_SECOND_SHARE 0.9   // (the share of what the decision has left that the second chain's plan takes: the extension has had its share)
#define OP_CB_COST 30
#define OP_CB_MAXSW 14
#define OP_NEXT_MAXSW 10   // (and the next chain's: its swaps pressed while garbage lands and the game's clock runs -- set 86 large_garbage 7, a 4 of 14 swaps half pressed and never fired)
static int opDesign(const Board *b, double ms, OpPath *out, int maxSw);
static int32_t opDesignCost = OP_CB_COST;   // (a swap's worth in a design's score: the opening's race, or the next chain's OP_NEXT_COST)   // (the last design asked: 1 no full row, 2 no time, 3 no chain of OP_TWO_FROM (its links), 4 no order, 5 made)
static int32_t opDesignLeast = OP_TWO_FROM;   // (the chain a design must make: the opening's OP_TWO_FROM, the next chain's what is still needed)
static int opDesignAsIs;   // (a design on a board that is not the board as it stands -- the landed board: the row under it left out)
static char opLandedRows[160], opCdRows[160];   // (the log's landed= and, at the countdown's decision, cdboard=)
// (a board as rows bottom up, a digit a panel's colour, g garbage, . empty)
static void boardRows(const Board *b, char *out, int cap) {
  int k = 0;
  for (int r = 1; r < b->nrows && k < cap - 9; r++) { if (r > 1) out[k++] = '/';
    for (int c = 1; c <= W; c++) { const int32_t *f = b->p[r][c].f; out[k++] = f[ISGARBAGE] ? 'g' : f[ID] > 0 && f[COLOR] > 0 ? (char)('0' + f[COLOR] % 10) : '.'; } }
  out[k] = 0;
}   // (the log's landed=)
static int32_t opSecondCh, opSecondWhy, opSecondMs, opSecondN;   // (and the time it had, the boards its beam grew: the log's)   // (the second chain's plan, its chain; how far the try went -- 1 begun, 2 no landed board, 8 its chain still counting, 3 time, 4 a plan, 5 a swap on the board, 6 still panels, 7 pressed:
                                            // the log's)
// TALL GARBAGE: a slab OP_TALL rows or more on the board or on its way -- one broken gives back one row, a pop at a time, so the next
// chain's panels come slowly (the large slabs; a factory's are two rows)
#define OP_TALL 6
static int garbageRows(const Question *q, int rows) {
  for (int i = 0; i < q->narr; i++) if (q->arr[i].height >= rows) return 1;
  for (int i = 0; i < q->b->ninc; i++) if (q->b->inc[i].height >= rows) return 1;
  for (int r = 1; r < q->b->nrows; r++) for (int c = 1; c <= W; c++) { const int32_t *f = q->b->p[r][c].f; if (f[ISGARBAGE] && f[ISGARBAGE] != NUL && f[GHEIGHT] >= rows) return 1; }
  return 0;
}
static int tallGarbage(const Question *q) { return garbageRows(q, OP_TALL); }
static int32_t opSecondFall;   // (the chain falling as the fall rule reads it -- its hold's -- with the need left: what a second chain must make is the rest)
// (the chain a second chain must make: with the first thrown, any of OPENER_LEAST or more; with one falling, the rest of the eight
// after it, OPENER_LEAST or more)
static int32_t opSecondLeast(void) { return openerSum > 0 ? OPENER_LEAST : imax(OPENER_LEAST, imax(OPENER_LEAST, opNeed) - opSecondFall); }
// (a swap's panels, and every panel under them, where the landed board has them and at rest: a swap there can be pressed now)
static int opAtRest(const Board *landed, int32_t sw) {
  const Board *b = decQ.b; int r = CR(sw), c = CC(sw);
  if (r < 1 || r >= b->nrows || c < 1 || c >= W) return 0;
  for (int cc = c; cc <= c + 1; cc++) for (int rr = 1; rr <= r; rr++) {
    const int32_t *now = b->p[rr][cc].f, *then = landed->p[rr][cc].f;
    if (now[ID] != then[ID] || (now[ID] > 0 && now[STATE] != NORMAL)) return 0;
  }
  return 1;
}
// (the frames until the chain falling has landed and the board is still: the root run on to its settle -- 0 when it is still already)
static int32_t opLandIn(void) {
  static Ctx *lx; lx = ctxOf(lx);
  int root = rootOf(lx, &decQ), calm = root >= 0 ? settleOf(lx, root) : -1;
  return root >= 0 && liveNode(lx, calm) ? imax(0, NODE(lx, calm)->t - NODE(lx, root)->t) : 0;
}
// (and the panels the board keeps once it has landed, left alone: the hold's, where the order no longer holds the hold)
static int32_t opRootMat(void) {
  static Ctx *mx; mx = ctxOf(mx);
  int root = rootOf(mx, &decQ), calm = root >= 0 ? settleOf(mx, root) : -1;
  const Board *b = liveNode(mx, calm) ? ensureBoard(mx, calm) : 0;
  return b ? materialOn(b) : -1;
}
static const Judge *opSecondSwap(const Read *R, int n) {
  static Board *landed; static Ctx *sx;
  if (!landed) landed = nb_new();
  opSecondWhy = 1;
  if (!landed || clockOut()) return 0;
  sx = ctxOf(sx);
  int root = rootOf(sx, &decQ), calm = root >= 0 ? settleOf(sx, root) : -1;
  const Board *lb = liveNode(sx, calm) ? ensureBoard(sx, calm) : 0;
  // (garbage landing on top while the chain falls adds rows above ours: the swap's panels are checked one by one below, panel for panel)
  opSecondWhy = 2;
  if (!lb) return 0;
  opSecondWhy = 8;
  if (lb->chainCounter != 0) return 0;
  cloneBoard(landed, lb);
  Question lq = decQ; lq.b = landed;
  // (the landed board, once a fall, for the log: each row bottom up, a digit a panel's colour, g garbage, . empty)
  { static int32_t loggedFor = -1;
    if (loggedFor != opFallAt) { loggedFor = opFallAt; int k = 0;
      for (int r = 1; r < landed->nrows && k < (int)sizeof opLandedRows - 9; r++) { if (r > 1) opLandedRows[k++] = '/';
        for (int c = 1; c <= W; c++) { const int32_t *f = landed->p[r][c].f; opLandedRows[k++] = f[ISGARBAGE] ? 'g' : f[ID] > 0 ? (char)('0' + f[COLOR] % 10) : '.'; } }
      opLandedRows[k] = 0; } else opLandedRows[0] = 0; }
  double left = C2.due ? C2.due - C2.margin - nowMs() : 50, ms = left * OP_SECOND_SHARE;
  opSecondWhy = 3;
  if (ms < 2) return 0;
  // (the designer's chain first, in OP_SECOND_DESIGN of the time: its whole plan at once; the beam in the rest, grown on decision after
  // decision -- the landed board is the same board every decision of the fall -- where the designer finds none)
  static OpPath dp; const OpPath *pl = 0; double t0 = nowMs();
  opDesignAsIs = 1; opDesignCost = OP_NEXT_COST; opDesignLeast = opSecondLeast();
  // (THE NEXT CHAIN KEPT: the design pressed a swap at a time is the one carried on -- on each landed board the fewest of its swaps still
  // to press that make a chain of opDesignLeast or more; a new design only where none does: one swap from each of a new design every
  // decision is a chain never built, set 86 factory 3)
  if (opKeepOn) {
    static CbGrid KG, KT; cbPartial = 1; cbOfBoard(landed, &KG);
    // (its first swap pressed already where the landed board shows it so -- its two cells swapped since the last decision: never pressed
    // again, which is a swap and its swap back)
    int minK = 0;
    if (opKeepSeq.n > 0) { int r = opKeepSeq.r[0], c = opKeepSeq.c[0]; cb8 a = opKeepPrev.g[r][c], b = opKeepPrev.g[r][c + 1];
      if (a != b && KG.g[r][c] == b && KG.g[r][c + 1] == a) minK = 1; }
    for (int k = opKeepSeq.n; k >= minK && !pl; k--) {
      CbSeq s; s.n = opKeepSeq.n - k; for (int i = 0; i < s.n; i++) { s.r[i] = opKeepSeq.r[k + i]; s.c[i] = opKeepSeq.c[k + i]; }
      int32_t tk = 0; int lk = 0;
      if (cbSeqPlay(&KG, &s, &KT) && cbBest(&KT, &tk, &lk) > 0 && tk && lk >= opDesignLeast) {
        memset(&dp, 0, sizeof dp); dp.len = s.n; for (int i = 0; i < s.n; i++) dp.path[i] = s.r[i] * 8 + s.c[i]; dp.trig = tk; dp.ch = lk; dp.design = 1;
        opKeepSeq = s; pl = &dp; opKeepHeld++; opKeepAt = decQ.b->clock; }
    }
    cbPartial = 0;
    if (!pl) opKeepOn = 0;
    else opKeepPrev = KG;
  }
  // (the next chain that reaches what is still needed looked for first, in half the time, a shorter one only where none does -- a 3 and a
  // 4 is a 7: set 86 large_garbage 6, 3s and 4s designed after the 3 with 5 still needed)
  int32_t want = openerSum > 0 ? imax(opDesignLeast, opNeed) : opDesignLeast; int fresh = 0;
  // (in the swaps that can be pressed before the board is lost, the slab's pop still to come counted: a design that fires after it is put
  // down for the dig -- set 86 large_garbage 6, the 5 the eight needed designed in 11 swaps with the board lost in 119 frames)
  int maxSw = OP_NEXT_MAXSW;
  if (R->F.known[FACT_US_DIES] && R->F.v[FACT_US_DIES] > 0) maxSw = imax(1, imin(maxSw, (int)((R->F.v[FACT_US_DIES] - popLeft(decQ.b)) / OPEN_SWAP_FRAMES) - 1));
  if ((!pl || pl->ch < want) && want > opDesignLeast) {
    static OpPath dw; int32_t lo = opDesignLeast; opDesignLeast = want;
    if (opDesign(landed, ms * OP_SECOND_DESIGN * 0.5, &dw, maxSw)) { dp = dw; pl = &dp; fresh = 1; }
    opDesignLeast = lo;
  }
  if (!pl && opDesign(landed, ms * OP_SECOND_DESIGN * (want > opDesignLeast ? 0.5 : 1), &dp, maxSw)) { pl = &dp; fresh = 1; }
  if (fresh) {
    opKeepOn = dp.len <= CB_SEQ_MAX; opKeepSeq.n = imin(dp.len, CB_SEQ_MAX); opKeepAt = decQ.b->clock; cbOfBoard(landed, &opKeepPrev);
    for (int i = 0; i < opKeepSeq.n; i++) { opKeepSeq.r[i] = (cb8)CR(dp.path[i]); opKeepSeq.c[i] = (cb8)CC(dp.path[i]); } }
  opDesignAsIs = 0; opDesignLeast = OP_TWO_FROM; opDesignCost = OP_CB_COST;
  double rest = ms - (nowMs() - t0);
  static int32_t grownFor = -1;
  if (grownFor != opFallAt) { openingReset(); grownFor = opFallAt; }
  if (!pl && rest > 1) {
    double keepDue = clockDue, keepShare = clockShare; clockDue = 0; clockShare = 0;
    { double sh = clockShareBegin(nowMs() + rest); openingGrow(&lq, decQ.b); clockShareEnd(sh); }
    clockDue = keepDue; clockShare = keepShare;
  }
  opSecondWhy = 4; opSecondCh = opHave ? opBest.ch : -1; opSecondMs = (int32_t)ms; opSecondN = opGrewN;
  if (!pl && opHave && opBest.ch >= (opSecondLeast())) pl = &opBest;
  if (!pl) return 0;
  opSecondCh = pl->ch;
  // (a plan of its trigger alone -- the landed board's own chain one swap away -- is that swap)
  // (a design's swap whose panels are not yet at rest gives way to another of its swaps that is, where the design pressed in that order
  // still makes its chain: a chain falling through one column holds back a swap in it, not the whole design -- set 86 combo_storm 2, a
  // 3 kept 200 frames under a 6, its first swap in the 6's column)
  if (pl == &dp && dp.len >= 2 && !opAtRest(landed, dp.path[0])) {
    static CbGrid RG, RT; cbPartial = 1; cbOfBoard(landed, &RG);
    for (int i = 1; i < dp.len && i < CB_SEQ_MAX; i++) {
      if (!opAtRest(landed, dp.path[i])) continue;
      CbSeq s; s.n = imin(dp.len, CB_SEQ_MAX); s.r[0] = (cb8)CR(dp.path[i]); s.c[0] = (cb8)CC(dp.path[i]);
      for (int j = 0, k = 1; j < s.n; j++) if (j != i) { s.r[k] = (cb8)CR(dp.path[j]); s.c[k] = (cb8)CC(dp.path[j]); k++; }
      int32_t tk = 0; int lk = 0;
      if (cbSeqPlay(&RG, &s, &RT) && cbBest(&RT, &tk, &lk) > 0 && tk && lk >= dp.ch) {
        for (int j = 0; j < s.n; j++) dp.path[j] = s.r[j] * 8 + s.c[j]; dp.trig = tk;
        if (opKeepOn) opKeepSeq = s;
        break;
      }
    }
    cbPartial = 0;
  }
  int32_t sw = pl->len >= 1 ? pl->path[0] : pl->trig;
  opSecondWhy = 5;
  if (!opAtRest(landed, sw)) return 0;
  opSecondWhy = 6;
  // (and the chain no shorter for it: the hold's chain, all of it, is the bar)
  int32_t bar = 0; for (int i = 0; i < n; i++) if (order[i]->hold) bar = order[i]->apChainAll;
  static Judge J; Cand k; int32_t one[1] = { sw };
  if (!candOf(&k, PLAY_SETUP, one, 1, -1, 0)) return 0;
  k.settled = 0; lastDrop = -1;
  if (!judgeCand(R, &k, &J) || J.o.dead || J.apChainAll < bar) return 0;
  // (nor a set-up that makes a link: a link short of what is needed spends the next chain's panels on a chain that does not count, or on
  // the falling chain short of the eight -- set 86 large_garbage 3, the 3's set-ups linked into the 5 as it fell, a 7 and no 3)
  opSecondWhy = 9;
  if (pl->len >= 1 && J.apChainAll > bar && J.apChainAll < imax(OPENER_LEAST, opNeed)) return 0;
  opSecondWhy = 7; opPressed = sw;
  return &J;
}
// THE OPENER'S CHAIN DESIGNED (search/chainbuild.c, time attack's designer): the board's full rows ordered, a swap at a time, into the
// best chain OP_CB_MAXSW swaps or fewer make, a swap worth OP_CB_COST of a chain's score -- the opener's chains are a few swaps, never time
// attack's long builds -- and its swaps put in an order that sets nothing off, the trigger last: a plan, into *out, where its chain is
// OP_TWO_FROM or more
#define OP_CB_FEWEST 3
#define OP_PROVE_MAX 4   // (the designs judged at most: the plans' falls extended need the countdown's time after them)
static int32_t opDesignWhy, opDesignLinks, opSeqLinks;   // (and the swaps' design's links, -1 none)
static int32_t opProveTried, opProved, opProvedBest;   // (the countdown's designs judged, those that chain as judged, the longest: the log's opgrew /p)
static int32_t opDesigned, opDesignedQuick;   // (the chain of the design offered this decision, 0 none: the log's)
static int opDesignIn(const Board *b, double ms, OpPath *out, int maxSw) {
  static CbGrid G, D; static int32_t seq[CB_MAXSWAPS + 1], sseq[CB_SEQ_MAX + 1];
  cbOfBoard(b, &G); if (!opDesignAsIs) cbPreview(b, &G);
  int full = 0; for (int r = 1; r <= G.rows; r++) full += cbRowOk(&G, r);
  opDesignWhy = 2;
  if (ms < 1) return 0;
  // (the rows ordered, in half the time)
  int n = 0, links = 0;
  if (full) {
    int keepSw = cbJMaxSw; int32_t keepCost = cbJSwapCost; cbJMaxSw = maxSw; cbJSwapCost = opDesignCost; cbJPartial = 1;
    int32_t tr = 0; int sw = 0;
    int32_t v = cbDesignAll(&G, 0, ms * 0.5, &D, &tr, &links, &sw);
    cbJMaxSw = keepSw; cbJSwapCost = keepCost; cbJPartial = 0;
    opDesignWhy = 3; opDesignLinks = links;
    if (v > 0 && tr && links >= opDesignLeast) {
      cbCurR = b->curRow; cbCurC = b->curCol;
      n = cbOrder(&G, &D, tr, seq, OP_DEPTH + 1);
      cbCurR = 0;
      opDesignWhy = 4;
      if (n < 1) n = 0;
    } else links = 0;
  }
  // (and the swaps themselves, panels moved into gaps and between rows, in the other half: kept only where its chain is longer -- the
  // rows' order is the one walked shortest)
  { int32_t keepCost = cbSwapCost; cbSwapCost = opDesignCost;
    int32_t str = 0; int sl = 0, sn = cbSeqDesign(&G, ms * 0.5, imin(maxSw, OP_DEPTH), sseq, &str, &sl);
    cbSwapCost = keepCost; opSeqLinks = sn >= 0 ? sl : -1;
    if (sn >= 0 && sl >= opDesignLeast && (!n || sl > links)) { for (int i = 0; i < sn; i++) seq[i] = sseq[i]; seq[sn] = str; n = sn + 1; links = sl; opDesignLinks = sl; } }
  if (n < 1) return 0;
  opDesignWhy = 5;
  memset(out, 0, sizeof *out);
  out->len = n - 1; for (int i = 0; i < n - 1; i++) out->path[i] = seq[i]; out->trig = seq[n - 1]; out->ch = links; out->design = 1;
  if (maxSw == OP_CB_MAXSW) opDesigned = links;
  return 1;
}
// (the opener's designs order rows with gaps too: search/chainbuild.c cbPartial)
static int opDesign(const Board *b, double ms, OpPath *out, int maxSw) { cbPartial = 1; cbSeqSlot = opDesignAsIs ? 1 : 0; int ok = opDesignIn(b, ms, out, maxSw); cbPartial = 0; cbSeqSlot = 0; return ok; }
// THE PLANS' FALLS EXTENDED (the countdown's: the owner's three seconds): each plan kept, its chain OP_FAST_CH or more, played to its trigger
// on the engine and its fall searched for the longest extension in an equal share of `ms` -- the chain it reaches into chx; the best
// ranked again
#define OP_EXT_PLANS 6
static int32_t opExtBest, opExtMs, opExtN, opExtCh[OP_EXT_PLANS][3];   // (and its time, and each plan ranked: swaps, chain, chain its fall reached extended -- the log's opExt=)   // (the longest chain a plan's fall reached extended: the log's opgrew /x)
static void opExtendAll(const Question *q, double ms) {
  const OpPath *pl[OP_EXT_PLANS]; OpPath *mut[OP_EXT_PLANS]; int np = 0; opExtBest = 0; opExtMs = (int32_t)ms; opExtN = 0;
  for (int ln = 1; ln <= OP_DEPTH && np < OP_EXT_PLANS; ln++) if (opByLenHave[ln] && opByLen[ln].ch >= OP_FAST_CH) { pl[np] = &opByLen[ln]; mut[np++] = &opByLen[ln]; }
  if (!np) return;
  static Ctx *ex; Ctx *x = ex = ctxOf(ex);
  for (int i = 0; i < np && !clockOut(); i++) {
    int root = rootOf(x, q); if (root < 0) return;
    int at = opReplay(x, root, pl[i]); if (at < 0) continue;
    int out = step(x, at, MK_SWAP, CR(pl[i]->trig), CC(pl[i]->trig), 0);
    for (int k = 0; k < 6 && liveNode(x, out); k++) { const Board *bb = ensureBoard(x, out); if (bb && cascadeLive(bb)) break; out = step(x, out, MK_LONG, 0, 0, 2); }
    const Board *fb = liveNode(x, out) ? ensureBoard(x, out) : 0;
    if (!fb || !cascadeLive(fb)) continue;
    static Board *fall; if (!fall) fall = nb_new(); if (!fall) return;
    cloneBoard(fall, fb);
    Question fq = *q; fq.b = fall;
    List L; memset(&L, 0, sizeof L); L.n = 1; L.aim[0].chain.op = OP_GE; L.aim[0].chain.n = 2; L.aim[0].brk = -1;
    ExtOpts eo = { 40, 6, &L, NOT_ASKED, 0, ms / np, 2 };   // (longest, unjudged -- the fall is a board played forward: the chain it reaches extended; without it chx is the chain left alone)
    static Ext E; extend(&fq, &eo, &E);
    int32_t c = E.longest.set ? E.longest.chain : E.baseChain;
    mut[i]->chx = c; if (c > opExtBest) opExtBest = c;
    if (opExtN < OP_EXT_PLANS) { opExtCh[opExtN][0] = pl[i]->len + 1; opExtCh[opExtN][1] = pl[i]->ch; opExtCh[opExtN][2] = c; opExtN++; }
    x = ex = ctxOf(ex);
  }
  for (int ln = 1; ln <= OP_DEPTH; ln++) if (opByLenHave[ln] && (!opHave || opPacier(&opByLen[ln], &opBest))) { opBest = opByLen[ln]; opHave = 1; }
}
// THE SECOND CHAIN EACH PLAN LEAVES, the countdown's (the owner: chains of three or more adding up to eight -- a 5 and a 3 alike): each
// plan kept whose chain is short of OPENER_SUM played out by the judge as the game will play it -- rooted, the stack rising under its
// swaps, its chain landed and the garbage on its way with it (outcome.c lineEnd) -- and the next chain designed on the board it leaves, as the next chain is after it (opDesign as it stands, OP_NEXT_COST a swap) -- its chain into
// ch2; the best ranked again (search/opening.c opMakesEight)
static int32_t opPairBest, opPairN;   // (the longest second chain designed, and the plans asked: the log's opgrew /r)
static void opPairAll(const Question *q, double ms) {
  int np = 0; opPairBest = 0; opPairN = 0;
  for (int ln = 1; ln <= OP_DEPTH; ln++) if (opByLenHave[ln] && opByLen[ln].ch >= OPENER_LEAST && imax(opByLen[ln].ch, opByLen[ln].chx) < OPENER_SUM) np++;
  if (!np) return;
  int32_t kLeast = opDesignLeast, kCost = opDesignCost, kDesigned = opDesigned, kWhy = opDesignWhy, kLinks = opDesignLinks, kSeq = opSeqLinks; int kAsIs = opDesignAsIs;
  for (int ln = 1; ln <= OP_DEPTH && !clockOut(); ln++) {
    OpPath *p = &opByLen[ln];
    if (!opByLenHave[ln] || p->ch < OPENER_LEAST || imax(p->ch, p->chx) >= OPENER_SUM) continue;
    int32_t seq[OP_DEPTH + 1]; int ns = 0; for (int k = 0; k < p->len; k++) seq[ns++] = p->path[k]; seq[ns++] = p->trig;
    // (judged with no garbage on its way: the next chain fires as this one lands, and a chain falling is a board the garbage cannot top
    // out -- the slab lands on top of it; that judging is never kept, the game's own is)
    int rd = readyDefer, kn = decQ.narr, kk = endNoKeep; int32_t kl = decF.land; readyDefer = 1; endWanted = 1; outRooted = p->design;
    static Board *quiet; if (!quiet) quiet = nb_new();
    Board *kb = decQ.b; if (quiet) { cloneBoard(quiet, kb); quiet->ninc = 0; decQ.b = quiet; }
    decQ.narr = 0; decF.land = NOT_ASKED; endNoKeep = 1;
    Outcome oo = outcome(seq, ns, 1);
    decQ.b = kb; decQ.narr = kn; decF.land = kl; endNoKeep = kk;
    outRooted = 0; int got = endWanted == 2; endWanted = 0; readyDefer = rd;
    p->ch2 = 0; opPairN++;
    const Board *lb = got ? endBoard : 0;
    if (!lb || oo.dead || imax(chainOf(oo.j.made), oo.j.chainAll) < p->ch || lb->chainCounter != 0 || cascadeLive((Board *)lb)) continue;
    OpPath dp; opDesignAsIs = 1; opDesignCost = OP_NEXT_COST; opDesignLeast = OPENER_LEAST;
    p->ch2 = opDesign(lb, ms / np, &dp, OP_NEXT_MAXSW) ? dp.ch : 0;
    if (p->ch2 > opPairBest) opPairBest = p->ch2;
  }
  opDesignLeast = kLeast; opDesignCost = kCost; opDesigned = kDesigned; opDesignWhy = kWhy; opDesignLinks = kLinks; opSeqLinks = kSeq; opDesignAsIs = kAsIs;
  opBest.ch2 = 0;   // (the plan held is ranked again on the second chains just designed, its own among them where it is one of these)
  for (int ln = 1; ln <= OP_DEPTH; ln++) if (opByLenHave[ln] && (!opHave || opPacier(&opByLen[ln], &opBest))) { opBest = opByLen[ln]; opHave = 1; }
  opGrewCh2 = opHave ? opBest.ch2 : 0;
}
static Played playOf(const Read *R, int n) {
  Played P; memset(&P, 0, sizeof P);
  // (the opening's wait for the raise is a hold, so only while the hold lives: where it does not, the order decides -- a line that lives
  // is never passed over for a raise to come)
  int holdLivesNow = 0;
  for (int i = 0; i < n; i++) if (order[i]->hold && order[i]->o.lives) holdLivesNow = 1;
  // (and never while a chain falls: the raise cannot come then, and the chain is extended)
  P.wait = R->low && !R->up && !(n && order[0]->k.extend) && holdLivesNow && !cascadeLive(decQ.b) && decQ.b->chainCounter == 0 && !cdAsk;
  // (THE ATTACK FIRST, PLAYED -- rank.c attackFirst: the order is no total one, so the line meeting the mode's earliest entry that the
  // attack first puts before the line ranked first is moved to the front, once)
  if (n > 1 && !R->up && !P.wait) {
    int gi = -1; for (int i = 1; i < n; i++) { const Judge *J = order[i]; if (!J->hold && J->met >= 0 && (gi < 0 || J->met < order[gi]->met)) gi = i; }
    if (gi > 0 && (order[0]->met < 0 || order[gi]->met < order[0]->met) && attackFirst(order[gi], order[0], 0) < 0) {
      Judge *g = order[gi]; for (int i = gi; i > 0; i--) order[i] = order[i - 1]; order[0] = g; }
  }
  P.top = R->up || P.wait ? 0 : (n ? order[0] : 0);
  // THE HOLD GOES LAST AMONG EQUALS (the owner: holding only makes sense when you're trying to collect enough moves; otherwise you should
  // be doing things -- setting, flattening, zipping): the hold ranked first, the best ranked line lost no sooner than it by its own
  // judging (or living where it lives) and within a break's time of the longest life offered, that leaves the window its reserve, wastes
  // no three, spends no panels below the floor for nothing, and leaves the board better for the next break -- a break ready next where the
  // hold's is not, the next break nearer (setting), a four held in reserve (FOUR_READY swaps off) where the hold's has none, or flatter
  // by FLAT_ROWS, or more zipped and no less flat -- is played instead
  holdLast = 0; memset(holdWhyN, 0, sizeof holdWhyN);
  if (P.top && P.top->hold && !P.top->o.dead) {
    const Judge *h = P.top; double dh = lostAtOf(h->o.lostAt, 1), best = -1;
    for (int i = 0; i < n; i++) { const Judge *J = order[i]; if (J->hold || J->o.dead) continue; double v = J->o.lives ? 1e300 : J->o.lostAt == NOT_ASKED ? -1 : lostAtOf(J->o.lostAt, 0); if (v > best) best = v; }
    for (int i = 0; i < n && !holdLast; i++) {
      const Judge *l = order[i];
      if (l->hold || l->wait || l->o.dead || l->k.nseq < 1) continue;
      double dl = l->o.lives ? 1e300 : l->o.lostAt == NOT_ASKED ? -1 : lostAtOf(l->o.lostAt, 0);
      int noSooner = h->o.lives ? l->o.lives : (dh >= 0 && dl >= dh);
      int nearBest = best >= 1e299 ? l->o.lives : dl > best - rankSave;
      int better = FOUR_READY_BY(l) && !FOUR_READY_BY(h) && (l->o.j.even < 0 || h->o.j.even < 0 || l->o.j.even <= h->o.j.even) ? 1 :
                   (l->readyNext == 1 && h->readyNext != NOT_ASKED && h->readyNext != 1) ||
                   (l->o.j.near >= 0 && h->o.j.near >= 0 && l->o.j.near < h->o.j.near) ||   // (setting: the next break nearer -- search/break.c nearOf)
                   (l->o.j.even >= 0 && h->o.j.even >= 0 && h->o.j.even - l->o.j.even >= FLAT_ROWS) ||
                   (l->o.j.even >= 0 && h->o.j.even >= 0 && l->o.j.even <= h->o.j.even && l->o.j.spread > h->o.j.spread);
      // (and never one the answer would call played over a line lost later -- answer.c sooner, the hold among them: the walk charged)
      const Judge *late = 0;
      for (int q = 0; q < n; q++) { const Judge *j = order[q]; if (j != l && (j->o.lives || lostOf(j) > lostOf(l)) && (!late || (j->o.lives && !late->o.lives) || (j->o.lives == late->o.lives && lostOf(j) > lostOf(late)))) late = j; }
      int soon = !l->o.lives && late && !late->o.lives && !lostAlike(l, late) && !(walkTurns(l, late) && diesAt(l) > diesAt(late));
      if (late && late->o.lives && !l->o.lives) soon = 1;
      int lw = wastesThree(l), lr = spendsReserve(l), lf = decF.belowFloor && clears(l) && !(l->apBroke > 0);
      // (the first reason each line fails, counted for the log: holdWhy=)
      holdWhyN[!noSooner ? 0 : !nearBest ? 1 : !better ? 2 : soon ? 3 : lw ? 4 : lr ? 5 : lf ? 6 : 7]++;
      if (noSooner && nearBest && better && !soon && !lw && !lr && !lf) { P.top = l; holdLast = 1; }
    }
  }
  // (the line in progress that waits for the board is played as it was judged: its next swap from the frame the judge pressed it from)
  P.line = P.top && !P.top->hold && (!P.top->wait || P.top->k.play == PLAY_CARRYWAIT) ? P.top : 0;
  // (A SWAP AND ITS SWAP BACK ARE A WAIT -- the owner: no flip and back: two swaps of the line played that swap a pair and straight back
  // (judge.c noops) leave the board as it stood, so the line is handed on without them, every swap left pressed from the frame the judge
  // pressed it from; a line of nothing else is the hold)
  if (P.line && !P.line->o.dead && P.line->o.j.noops) {
    static Judge Wt; const Judge *L = P.line; int64_t m = L->o.j.noops; int q = 0, nq = 0;
    Wt = *L;
    for (int i = 0; i < L->k.nseq; i++) {
      if (i + 1 < L->k.nseq && i + 1 < 64 && ((m >> (i + 1)) & 1)) { i++; noopWaits++; continue; }
      Wt.k.seq[q] = L->k.seq[i];
      if (i < L->apNats) Wt.apAts[nq++] = L->apAts[i];
      q++;
    }
    Wt.k.nseq = q; Wt.apNats = nq;
    int kept = q;
    // (THE LINE AS IT WILL BE KEYED: the judge walked to each flip and paid for it out of the window; the frame loop presses neither, so
    // the swaps left are judged again as it keys them -- the cursor from where it stands, the window unspent, each walk begun no sooner
    // than the judge began it -- and handed on from the frames that judging presses them: a swap is never handed on from a frame
    // sooner than its keys can begin. The swaps it presses are the line; one it cannot press ends it there, and with none the hold.)
    if (q && nq == q) {
      int32_t nb[MAXLINE]; Judged wj;
      for (int i = 0; i < q; i++) nb[i] = decQ.b->clock + Wt.apAts[i];
      JudgeOpts jo = { L->settled, decQ.tight, NOT_ASKED, 0, 0, -1, 0, 0, 0, 0, 0, 1 };
      jo.notBefore = nb; jo.nNotBefore = q; jo.winWait = L->apBroke > 0;
      __atomic_store_n(&clockIgnore, 1, __ATOMIC_RELAXED); judge(&decQ, Wt.k.seq, q, &jo, &wj); __atomic_store_n(&clockIgnore, 0, __ATOMIC_RELAXED);
      q = wj.late ? 0 : imin(q, wj.nats);
      for (int i = 0; i < q; i++) Wt.apAts[i] = wj.ats[i];
      Wt.k.nseq = q; Wt.apNats = q;
    }
    // (and where the swaps left cannot be keyed as judged -- the walk without the flips takes longer than the frames the judge pressed
    // them from -- the line is played as it was judged, flips and all: the board it was judged on is the board the frame loop makes,
    // and the hold in its place is a board nobody judged it would keep)
    P.line = q ? &Wt : kept ? L : 0;
  }
  // (JUST IN TIME: a line whose first swap clears nothing and whose next is not due until well after the next decision is held while it
  // does as well with that swap pressed later -- the next decision plans it again, so a first swap pressed early is undone by the next
  // plan's)
  // (held only while the board left alone lasts to the frame the swap would be pressed)
  double holdLost = -1;
  // (the hold's loss as the order reads it, rank.c lostOf: a hold whose loss was not judged is lost now, never 'never' -- an unknown
  // never licenses waiting)
  // (and only while the hold lives: on a board left alone that is lost, a swap put off is put off again by the next plan until the board
  // is gone -- a line that saves it is played now)
  int holdLives = 0;
  for (int i = 0; i < n; i++) if (order[i]->hold && !order[i]->o.dead) { holdLost = lostOf(order[i]); holdLives = !!order[i]->o.lives; }
  if (P.line && holdLives && P.line->apNats >= 2 && P.line->apAts[1] - P.line->apAts[0] > 2 * rankReact && holdLost > P.line->apAts[1] &&
      firstClear(&decQ, P.line->k.seq, P.line->k.nseq, 0) != 0 && !clockOut()) {
    const Judge *L = P.line;
    Outcome d = outcomeOf(L->k.seq, L->k.nseq, L->settled, 0, L->apAts[1] - rankReact);
    // (the line pressed later must be known to last as long: a loss it was not judged for never licenses waiting)
    double dl = d.lostAt == NOT_ASKED ? -1 : lostAtOf(d.lostAt, 0), ol = lostAtOf(L->o.lostAt, 0);
    if (!d.late && !d.dead && d.lives >= L->o.lives && d.j.made.broke >= L->apBroke && dl >= ol) { P.line = 0; P.deferred = 1; }
  }
  // (THE COMBO TIMED FOR ITS STOP -- the owner: wait to do a combo to give more time, not as soon as it can be: in finish them, where
  // nothing lives, each of the best COMBO_TIMED combo lines (four or more, a 2x at most) is judged pressed later, COMBO_WAIT frames on and
  // on; one whose board then stands at least as long as the line on top's -- the stop its clear gives coming when the board needs it --
  // and still makes its combo is waited for: this decision presses nothing, the next one asks again)
  comboTimed = 0;
  // (never with an eight on top -- it is fired -- nor on a board left alone lost within two breaks' time: a wait there is a wait the
  // board does not survive the next decision getting wrong; set 86 combo_storm 1, an eight waited for at 92 frames from the loss, lost)
  if (finishAsked() && P.line && n && !order[0]->o.lives && !P.deferred && clockFrameOut && !clockFrameOut() &&
      !(P.line->apCombo >= 8 && P.line->apChain < 2) && !(holdLost >= 0 && holdLost < 2 * rankSave)) {
    double due = clockDue, share = clockShare; clockDue = 0; clockShare = 0;
    double topLost = diesAt(P.line);
    int tried = 0;
    for (int i = 0; i < n && tried < COMBO_TIMED && !clockFrameOut() && !comboTimed; i++) {
      const Judge *J = order[i];
      if (J->hold || J->o.dead || J->o.lives || J->apCombo < 4 || J->apCombo >= 8 || J->apChainAll > 2) continue;
      tried++;
      for (int w = COMBO_WAIT; w <= COMBO_WAIT_MAX && !clockFrameOut(); w += COMBO_WAIT) {
        if (holdLost >= 0 && w + rankSave >= holdLost) break;   // (a wait ends a break's time before the board left alone is lost)
        double sh = clockShareBegin(nowMs() + CUT8_MS);
        Outcome d = outcomeOf(J->k.seq, J->k.nseq, J->settled, 0, w);
        clockShareEnd(sh);
        if (d.late || d.dead) continue;
        double dl = d.lives ? 1e9 : d.lostAt == NOT_ASKED ? -1 : lostAtOf(d.lostAt, 0);
        if (d.j.made.combo >= J->apCombo && d.j.chainAll <= 2 && dl >= topLost && dl > diesAt(J)) { P.line = 0; P.deferred = 1; comboTimed = w; break; }
      }
    }
    clockDue = due; clockShare = share;
  }
  // (THE SECOND HAND -- the owner: set up between moves, never at the cost of the board's life: where the decision is the hold, the next
  // swap toward the eight kept as the target (propose.c twinNextSwap), judged on the engine, is pressed instead -- only where it lives
  // as the hold does or is lost no sooner, breaks the board's chain no shorter, wastes no three and keeps the window's reserve)
  freeSetup = 0;
  if (!P.line && P.top && P.top->hold && !P.deferred && !R->up && !P.wait && twinWanted && !clockOut()) {
    int32_t sw;
    if (twinNextSwap(decQ.b, &sw)) {
      static Judge FS; Cand k; int32_t one[1] = { sw };
      const Judge *H = P.top;
      if (candOf(&k, PLAY_SETUP, one, 1, -1, 0)) {
        k.settled = 0; k.twin = 2; freeSetup = -1;
        // (turned down: -1 not played out, -2 lost sooner, -3 the chain cut short, -4 a wasted three, -5 the reserve -- the swap is the kept
        // eight's own, so it brings that eight a swap nearer by its making)
        if (!judgeCand(R, &k, &FS) || FS.o.dead) freeSetup = -1;
        else if (!(H->o.lives ? FS.o.lives : (FS.o.lives || (FS.o.lostAt != NOT_ASKED && diesAt(&FS) >= diesAt(H))))) freeSetup = -2;   // (an unknown loss is never no sooner)
        else if (cutsShort(&FS)) freeSetup = -3;
        else if (wastesThree(&FS)) freeSetup = -4;
        else if (spendsReserve(&FS)) freeSetup = -5;
        else if (twinSecond && !loadedAfter(one, 1)) freeSetup = -8;   // (the second eight's swap: never one that unloads the first)
        else { P.line = &FS; freeSetup = 1; }
      }
    }
  }
  // (and IN THE CARRIED LINE'S WAIT -- the owner: build the eight in increments, between breaks and smaller combos: where the line in
  // progress waits for its next swap, the kept eight's next swap is pressed first and the line carried on after it, the two one line,
  // judged whole: only where it is lost no sooner than the line alone, breaks as much, meets as early an entry, cuts no chain short and
  // wastes no three)
  if (freeSetup == 0 && P.line && P.line->k.play == PLAY_CARRYWAIT && !P.line->o.dead && !P.deferred && !R->up && twinWanted && !clockOut()) {
    int32_t sw; const Judge *C = P.line;
    if (C->k.nseq + 1 <= MAXLINE && twinNextSwap(decQ.b, &sw)) {
      static Judge FW; Cand k; int32_t seq[MAXLINE + 1]; int ns = 0;
      seq[ns++] = sw; for (int i = 0; i < C->k.nseq && ns < MAXLINE; i++) seq[ns++] = C->k.seq[i];
      freeSetup = -6;
      if (candOf(&k, PLAY_SETUP, seq, ns, -1, 0)) {
        k.settled = C->settled; k.twin = 2;
        if (judgeCand(R, &k, &FW) && !FW.o.dead &&
            (C->o.lives ? FW.o.lives : (FW.o.lives || (FW.o.lostAt != NOT_ASKED && diesAt(&FW) >= diesAt(C)))) &&
            imax(0, FW.apBroke) >= imax(0, C->apBroke) && (FW.met < 0 ? MAXAIMS : FW.met) <= (C->met < 0 ? MAXAIMS : C->met) &&
            !cutsShort(&FW) && !wastesThree(&FW)) { P.line = P.top = &FW; P.wait = 0; freeSetup = 2; }
      }
    }
  }
  // (THE WHOLE EIGHT BEFORE THE LINE IN PROGRESS -- the owner: eights between breaks: in finish them, where the decision carries a line
  // on, an eight offered whole (propose.c twinLines) is pressed first and the carried line after it, the two one line, judged whole:
  // taken where it fires the eight and is lost within a break's time of the carried line alone, or later -- each judged alone is lost
  // as if it were the last thing pressed, so an eight beside a break is never seen to leave the time for the break)
  if (freeSetup == 0 && P.line && P.line->carried && (P.line->k.play == PLAY_CARRY || P.line->k.play == PLAY_CARRYWAIT) && !P.line->o.dead &&
      !(P.line->apCombo >= 8 && P.line->apChain < 2) && !P.deferred && !R->up && finishAsked() && !clockOut()) {
    const Judge *C = P.line, *E = 0;
    for (int i = 0; i < n; i++) if (order[i]->k.twin == 1 && !order[i]->o.dead && order[i]->apCombo >= 8 && (!E || diesAt(order[i]) > diesAt(E))) E = order[i];
    if (E && E->k.nseq + C->k.nseq <= MAXLINE) {
      static Judge EW; Cand k; int32_t seq[MAXLINE]; int ns = 0;
      for (int i = 0; i < E->k.nseq; i++) seq[ns++] = E->k.seq[i];
      for (int i = 0; i < C->k.nseq; i++) seq[ns++] = C->k.seq[i];
      freeSetup = -7;
      if (candOf(&k, PLAY_ENTRY, seq, ns, -1, 0)) {
        k.settled = C->settled; k.twin = 1; k.x.combo = E->k.x.combo;
        if (judgeCand(R, &k, &EW) && EW.apCombo >= 8 && (finishEightBy(&EW, C) || (!EW.o.dead && diesAt(&EW) >= diesAt(C)))) { P.line = P.top = &EW; P.wait = 0; freeSetup = 3; }
      }
    }
  }
  // (THE OPENER'S SECOND HAND -- the owner: the opener has the time to set its chain up and goes for its goal: where its decision is the
  // hold, on a board with no garbage on it and not raising (a block on its way is judged with the line), the trigger of a chain the mode's first entry asks for is
  // pressed, else the set-up swap the trigger chain is longest after (search/chainup.c) -- each judged as any line, pressed only living)
  chainUp = chainNow = chainAfter = 0; opTried = 0; opFallHeld = 0; opSecondCh = 0; opSecondWhy = 0; opLandedRows[0] = 0; opCdRows[0] = 0; opFallBar = opFallExt = 0; opFallWay = 0; opSpent = opSpentMat = opSpentHeld = 0; opFallLink = opFallLinkCh = 0; opDesigned = 0; opDesignedQuick = 0; opGrew = 0; opTryN = 0; opProveTried = opProved = opProvedBest = 0; opPairN = opPairBest = 0;
  // (not while a chain falls: that chain is extended -- the extension's lines are the move -- and nothing is begun or flattened under it)
  // (and the next chain, the first thrown, is planned under garbage too: its panels are the ones under it)
  int opNext = openerSum > 0 && opNeed > 0;
  int opWants = (!R->under || opNext) && R->rule >= 0 && theTables.r[R->rule].table == 2 && theList.n > 0 && (theList.aim[0].chain.op || opNext) && clockFrameOut && !clockFrameOut() &&
                (opNext || !cascadeLive(decQ.b)) && decQ.b->chainCounter == 0;
  // (THE OPENER AS ONE PLAN -- the owner: the opener includes everything it is going to do, the flattening too, and raises the moment
  // it is flat: while the opening raise is due and done before the next block lands, the plan is made on the board it will build on -- the stack
  // flattened (opFlatten), then raised the rows the raise asks on the engine -- and grown there in the decision's time. The flattening
  // is pressed first, as one line; with none left, the raise; then the plan, kept through the rows risen)
  opFlatPlayed = 0;
  // (not the countdown's: a plan made on the board raised is made on rows not yet dealt -- the countdown plans the board as it is, and
  // the raise is play's)
  if (opWants && !opLineOn && raiseOpening && !cdAsk) {
    double keepDue = clockDue, keepShare = clockShare; clockDue = 0; clockShare = 0;
    double left = C2.due ? C2.due - C2.margin - nowMs() : 100, grow = left * (cdAsk ? CD_GROW : 0.7); if (grow < 2) grow = 2;
    opGrowMs = (int32_t)grow; readyStop();
    static Question tq; tq = decQ;
    // (the flattening and the raise done before the next block lands: the plan is built on the board raised, the block judged with it)
    if (opTarget(&decQ, raiseRows, &tq) && (R->readyAt == NOT_ASKED || R->readyAt > tq.b->clock - decQ.b->clock)) {
      double sh = clockShareBegin(nowMs() + grow); openingGrow(&tq, decQ.b); clockShareEnd(sh);
      opGrew = 2;
      if (opFlatN > 0) {
        static Judge FL; Cand k;
        if (!decF.under && candOf(&k, PLAY_LEVEL, opFlat, opFlatN, -1, 0)) { k.settled = 1; if (judgeCand(R, &k, &FL) && !FL.o.dead && (FL.o.lives || !P.top || diesAt(&FL) >= diesAt(P.top))) { P.line = P.top = &FL; P.wait = 0; opFlatPlayed = 1; } }
      }
    }
    clockDue = keepDue; clockShare = keepShare;
  }
  // (the plan takes the move whenever the move chosen lives and breaks nothing -- a level, a set-up, a line in progress, the hold -- not
  // only where the hold was chosen: the opening's whole time is the plan's)
  opLinkCands = 0; opLinkBest = 0;
  for (int i = 0; i < n; i++) if (!order[i]->hold && !order[i]->o.dead && order[i]->o.j.brokeLink > 0) { opLinkCands++; if (order[i]->apChainAll > opLinkBest) opLinkBest = order[i]->apChainAll; }
  const Judge *opTop = P.line ? P.line : P.top;
  // (the planned opener in progress goes on: no plan is grown or begun over it -- the carry presses it, and survival alone puts it down)
  // (and no other line takes its place while it can still be pressed and either lives or presses its last swap before the next block
  // lands -- one that cannot fire in time is survival's to decide)
  // (but not with garbage on the board: there the opener's line competes as every line does -- the owner: efficiency is key -- and the
  // window it would spend is the next break's)
  if (opLineOn && opCarried && !decF.under && !(P.line && P.line->carried)) { P.line = P.top = opCarried; P.wait = 0; P.deferred = 0; }
  // (THE OPENER'S CHAIN FALLING -- the owner: as long as you extend, you can't die: the stack is still while it falls and the garbage
  // waits for it, so nothing is pressed under it but its extension -- a swap of anything else is a link taken from it)
  // (the opener's chain: one falling while the opener is the mode, held to until it lands whatever mode comes after it)
  // (the opener's chain: from the frame its trigger was handed on -- its first clear and the fall after it, before the chain counter
  // shows a link -- while the board still moves, and on while the chain counter runs; a slab popping with no trigger of ours is none)
  { int ours = opFiredAt >= 0 && decQ.b->clock - opFiredAt <= OP_FIRE_HOLD && (cascadeLive(decQ.b) || popLeft(decQ.b) > 0);
    int falling = decQ.b->chainCounter > 0 || ours;
    if (!falling) { opFalling = 0; if (opFiredAt >= 0 && decQ.b->clock - opFiredAt > OP_FIRE_HOLD) opFiredAt = -1; }
    else if (!opFalling && R->rule >= 0 && theTables.r[R->rule].table == 2) { opFalling = 1; opFallAt = decQ.b->clock; } }
  if (opFalling) {
    // (the best extension the order holds is played, the line on top too, whatever it is called; with none, the second chain's set-up or the hold)
    // (AN EXTENSION ONLY PAST THE CHAIN PLANNED -- the owner: planned for a 4x, the extension is only needed at the 5x: a line is played
    // only where its chain, as judged all of it, is longer than the chain left alone reaches -- the longest of them; anything else holds,
    // and the planned links fall untouched)
    // (AND ONLY UP TO WHAT THE OPENER STILL NEEDS -- the owner's eight, less the chains already thrown: a chain taken past it spends the
    // panels the garbage it brings back is dug with. A chain left alone that reaches it is not extended; of the extensions, the shortest
    // that reaches it, else the longest)
    const Judge *ext = 0; int32_t bar = 0, need = imax(OPENER_LEAST, OPENER_SUM - openerSum);
    for (int i = 0; i < n; i++) if (order[i]->hold) bar = order[i]->apChainAll;
    for (int i = 0; i < n && bar < need; i++) {
      const Judge *J = order[i];
      if (J->hold || J->o.dead || !opExtLine(J)) continue;
      if (J->apChainAll <= bar) continue;
      int32_t c = J->apChainAll, e = ext ? ext->apChainAll : 0;
      // (SHORT OF IT, THE BOARD KEPT -- the owner: survival comes after the eight, and a board lost after the chain makes no second one:
      // of two extensions short of what is still needed, the one whose board lives, else the one lost a break's time later, before the
      // longer)
      if (ext && c < need && e < need) {
        int la = J->o.lives, lb = ext->o.lives;
        if (la != lb) { if (la) ext = J; continue; }
        if (!la && J->o.lostAt != NOT_ASKED && ext->o.lostAt != NOT_ASKED && iabs(J->o.lostAt - ext->o.lostAt) >= rankSave) { if (J->o.lostAt > ext->o.lostAt) ext = J; continue; }
      }
      // (AND REACHING IT, THE BOARD KEPT ALL THE SAME -- the opener survives as well as making the eight: of two extensions that reach
      // what is needed, the one whose board lives, else the one lost a break's time later, before the shorter -- set 86 large_garbage 2,
      // an 8 extended to a board lost 74 frames after it)
      if (ext && c >= need && e >= need) {
        int la = J->o.lives, lb = ext->o.lives;
        if (la != lb) { if (la) ext = J; continue; }
        if (!la && J->o.lostAt != NOT_ASKED && ext->o.lostAt != NOT_ASKED && iabs(J->o.lostAt - ext->o.lostAt) >= rankSave) { if (J->o.lostAt > ext->o.lostAt) ext = J; continue; }
      }
      // (OF TWO ALIKE, THE ONE THAT COSTS FEWER ACTIONS -- the owner: distance matters, a swap nearby before one further away: the same
      // chain, the boards alike -- both living, or lost within a break's time of each other -- the one the window pays less for; the
      // window is the game's 76 actions in 600 frames, and run 4165 large_garbage 8 spent 74 of them in 340 frames, the opener's extends
      // walking row 8 to row 1, and held at 1 to 2 as the garbage landed)
      if (ext && c == e && J->o.lives == ext->o.lives && (J->o.lives || (J->o.lostAt != NOT_ASKED && ext->o.lostAt != NOT_ASKED && iabs(J->o.lostAt - ext->o.lostAt) < rankSave))) {
        if (lineWalk(J) < lineWalk(ext)) ext = J;
        continue;
      }
      if (!ext || (c >= need ? (e < need || c < e) : (e < need && c > e))) ext = J;
    }
    // (NO LINK PAST WHAT A SECOND CHAIN LEAVES TO DO -- the owner: a 5 and a 3: short of what is still needed, the next chain must be a
    // chain of OPENER_LEAST or more however long this one runs, so links that do not reach need spend the panels the next chain is made
    // of: past need - OPENER_LEAST the chain as it falls is kept, and below it the extension that reaches there in the fewest links -- in
    // a garbage game, where the panels the next chain is made of come back slowly)
    int tall = tallGarbage(&decQ); const Judge *two = 0; int twoAsked = 0;
    // (THE CHAIN NEVER SPENDS THE BOARD -- the owner: keep enough to break the garbage: an extension that leaves fewer than OP_KEEP_PANELS
    // panels once its chain has landed (matSettled) is not played where holding keeps more and is lost no sooner (run 4151 large_garbage 8, 519: an
    // extend lost at 155 refused for a set-up lost at 99) -- the chain falling kept as it is, the raise
    // pressed once it lands; r1412: three chains back to back, the panels 54 to 27 before any garbage landed, the board lost at 2538)
    // (the hold measured on the board itself where the order has dropped it: run 4153 combo_storm 4, 767-921, the hold out of the order
    // and lineups the floor never saw took the chain 4 to 13 and the panels 26 to 5 under garbage, the board lost at 1533)
    const Judge *heldJ = 0; for (int i = 0; i < n; i++) if (order[i]->hold) heldJ = order[i];
    int32_t heldMat = heldJ ? heldJ->o.matSettled : opRootMat();
    double heldDies = heldJ ? diesAt(heldJ) : R->F.v[FACT_US_DIES];
    // (and under garbage, a chain that leaves the next break farther than holding does: run 4159 large_garbage 6, 541-680, lineups to
    // the eight took the stack down from under the slab, left perched on one column, no break proposed again, the board lost at 858)
    // (and under garbage, a chain that spends the input window's reserve for the next break (rank.c spendsReserve) -- the game allows 76
    // actions in 600 frames: run 4166 large_garbage 1, 571-749, the opener's lineups under the slab took the window 27 to 0 and the
    // board was held to its loss at 976. With no garbage on the board the opener spends freely: the reserve everywhere cost the eights)
    #define FARTHER_OFF(J) (decF.under && heldJ && (J)->o.nearAfter >= 0 && heldJ->o.nearAfter >= 0 && (J)->o.nearAfter > heldJ->o.nearAfter)
    // (a chain that buys less than a break's time over holding buys no break with the panels it spends; and the window's reserve is kept
    // for the break once garbage is on its way -- telegraphed, or queued behind the chain falling (rank.c garbageComing) -- not only once
    // it has landed)
    // (AND NEVER A CHAIN THAT LEAVES THE BOARD UNREADY WHERE ANOTHER WAY KEEPS IT READY -- the owner: just don't die: the chain falling
    // holds the garbage back, and when it lands the whole queue drops at once, so a chain that leaves no break ready once everything
    // lands (judge.c breaksAfterLanding, the window counted) is refused where the hold or another line leaves one -- however much longer
    // its own chain postpones the loss. Runs 4223-4231: 9 of 13 early losses, the opener's chain run to x8-x12 and 5-12 pieces dropped
    // on a board with no break, g4228 logging no line ready at 510 and spending 22 actions more on the eight)
    int readyElse = 0; for (int i = 0; i < n && !readyElse; i++) if (!order[i]->o.dead && order[i]->o.j.ready == 1) readyElse = 1;
    #define UNREADY(J) ((J) && readyElse && (J)->o.j.ready == 0)
    #define SPENDS_BOARD(J) ((J) && !(J)->o.lives && ((heldDies + rankSave > diesAt(J) && ((heldMat >= 0 && (J)->o.matSettled >= 0 && (J)->o.matSettled < OP_KEEP_PANELS && heldMat > (J)->o.matSettled) || FARTHER_OFF(J) || ((decF.under || garbageComing()) && spendsReserve(J)))) || UNREADY(J)))
    opSpentHeld = heldMat;
    if (SPENDS_BOARD(ext) && (ext->apChainAll < need || UNREADY(ext))) { opSpent |= 1; opSpentMat = ext->o.matSettled; ext = 0; }   // (the eight made is never refused)
    // (AND NEVER THE NEXT BREAK'S ACTIONS -- the owner: don't overspend if it's killing you: in any game with an enemy, an extension that
    // breaks no garbage and leaves the window under a break's walk where the next break can be needed (rank.c spendsReserve: now under
    // garbage, else at its landing or the soonest an attack can land) is refused, the eight included and however long its chain keeps the
    // stack still: when the garbage lands the window is empty and the garbage unbroken)
    if (ext && !(ext->apBroke > 0) && spendsReserve(ext)) { opSpent |= 4; ext = 0; }
    // (and in any game, a chain that counts already held where the board it lands on has the rest: the next chain designed there a chain
    // of need - bar or more -- the countdown's pair, a 4 and the 4 it leaves, never spent on links that stop short of need)
    if (ext && ext->apChainAll < need && bar >= OPENER_LEAST) { opSecondFall = bar; two = opSecondSwap(R, n); twoAsked = 1; if (opSecondCh >= opSecondLeast()) ext = 0; }
    if (ext && ext->apChainAll < need && (tall || garbageSeen)) {
      int32_t enough = need - OPENER_LEAST;
      // (held for the next chain only where the board the chain lands on has one: the next chain designed there (opSecondSwap) a chain of
      // OPENER_LEAST or more; with none the chain falling is all there is, extended as any chain short of need)
      // (under smaller garbage held all the same: the board it lands on is full of colours its pops have not shown, a next chain seldom
      // designed there, and the 5 and the 3 come; under tall garbage, a 5 often leaves no 3 at all)
      if (bar >= enough && !tall) ext = 0;
      else if (bar >= enough) { if (!twoAsked) { opSecondFall = bar; two = opSecondSwap(R, n); twoAsked = 1; } if (opSecondCh >= OPENER_LEAST) ext = 0; }
      else if (ext->apChainAll > enough) {
        const Judge *fit = 0;
        for (int i = 0; i < n; i++) { const Judge *J = order[i];
          if (J->hold || J->o.dead || !opExtLine(J) || J->apChainAll <= bar || J->apChainAll < enough || J->apChainAll >= need) continue;
          if (!fit || J->apChainAll < fit->apChainAll || (J->apChainAll == fit->apChainAll && J->o.lives && !fit->o.lives)) fit = J; }
        if (fit) ext = fit;
      }
    }
    opFallBar = bar; opFallExt = ext ? ext->apChainAll : 0;
    opFallSeen = 0; opFallTop = -1; opFallDead = 0; opFallLineN = 0;
    for (int i = 0; i < n; i++) { const Judge *J = order[i]; if (J->hold || !opExtLine(J)) continue;
      opFallSeen++; if (J->o.dead) opFallDead++; else if (J->apChainAll > opFallTop) opFallTop = J->apChainAll;
      if (opFallLineN < 8) { int32_t *t = opFallLine[opFallLineN++]; t[0] = J->k.nseq; t[1] = J->apNats; t[2] = J->apChainAll; t[3] = J->o.dead; t[4] = J->k.x.chain; t[5] = J->o.lives ? -1 : J->o.lostAt; } }
    P.wait = 0; P.deferred = 0; opFallHeld++;
    // (THE WAY TO THE EIGHT -- the owner: two 4s, a 5 and a 3, or an 8: an extension that reaches what is still needed is played; else a
    // second chain set up where its chain and the falling one's add up to it -- the panels an extension short of it would spend are the
    // second chain's; else the extension, else the second chain's set-up)
    if (!twoAsked && !(ext && ext->apChainAll >= need)) { opSecondFall = bar; two = opSecondSwap(R, n); }
    int twoReaches = two && opSecondCh >= OPENER_LEAST && bar + opSecondCh >= need;
    // (THE GARBAGE BROKEN FOR THE NEXT CHAIN -- the owner: break the garbage and the second chain is there: with no extension at all --
    // extending comes first, any extension -- nor a second chain that adds to the eight, the line that breaks the most garbage beyond the hold, the chain as long as the
    // hold's -- the panels the garbage turns into are the next chain's)
    const Judge *brk = 0;
    if (bar < need && !(ext && ext->apChainAll >= need) && !twoReaches && (R->under || garbageComing())) {
      int32_t holdBroke = 0; const Judge *hj = 0; for (int i = 0; i < n; i++) if (order[i]->hold) { holdBroke = imax(0, order[i]->apBroke); hj = order[i]; }
      // (a hold that loses the board: a break that keeps it longer may end the chain falling short of the hold's, down to need -
      // OPENER_LEAST -- a 6 or a 5 the next chain a 3 all the same; the board left alone does not live)
      int32_t floor = hj && !hj->o.lives ? imin(bar, imax(OPENER_LEAST, need - OPENER_LEAST)) : bar;
      for (int i = 0; i < n; i++) {
        const Judge *J = order[i];
        if (J->hold || J->o.dead || J->apChainAll < floor || !(J->apBroke > holdBroke)) continue;
        if (J->apChainAll < bar && !(J->o.lives || (hj->o.lostAt != NOT_ASKED && J->o.lostAt != NOT_ASKED && J->o.lostAt > hj->o.lostAt))) continue;
        // (of breaks as large, the one that keeps a break's walk in the window first, then the longer chain, then the shorter walk -- the
        // window is what the next block's break is pressed from, and the opener's first actions come back only 600 frames after them)
        int kw = keepsWindow(J), kb = brk ? keepsWindow(brk) : 0;
        if (!brk || J->apBroke > brk->apBroke ||
            (J->apBroke == brk->apBroke && (kw > kb || (kw == kb && (J->apChainAll > brk->apChainAll || (J->apChainAll == brk->apChainAll && lineWalk(J) < lineWalk(brk))))))) brk = J;
      }
    }
    // (THE CHAIN CARRIED INTO THE GARBAGE -- the owner: break the garbage and the next chain is there: garbage a link breaks is converted
    // chaining (pa.c convertGarbagePanels) and the chain lives while it pops, its panels the next links as they come down. With no
    // extension reaching what is still needed nor a second chain adding to it, the line whose link breaks the most garbage, its chain as
    // long as the extension short of it, is played over that extension and over a break after the chain has ended -- never where the
    // chain left alone already reaches it)
    const Judge *lnk = 0;
    if (bar < need && !(ext && ext->apChainAll >= need) && !twoReaches)
      for (int i = 0; i < n; i++) {
        const Judge *J = order[i];
        if (J->hold || J->o.dead || J->o.j.brokeLink <= 0 || J->apChainAll < bar || (ext && J->apChainAll < ext->apChainAll)) continue;
        if (!lnk || J->apChainAll > lnk->apChainAll || (J->apChainAll == lnk->apChainAll && J->o.j.brokeLink > lnk->o.j.brokeLink)) lnk = J;
      }
    if (lnk) { opFallLink = lnk->o.j.brokeLink; opFallLinkCh = lnk->apChainAll; }
    // (SHORT OF IT, NOT AT THE BOARD -- the owner: a board lost after the chain makes no second one: an extension short of what is still
    // needed whose board is lost within OP_FALL_LOST gives way to the line ranked first of those whose board lives, or is lost
    // OP_FALL_KEEP later; never under a slab of two rows or more, where the loss foreseen counts neither the panels its pop brings -- their
    // colours not shown till then -- nor the time its pop stops the board: combo garbage, a row a piece, only)
    // (and the hold the rule falls back on with nothing else to play, alike, where its chain is short of need; never for a line that makes
    // the chain falling shorter than the hold's)
    const Judge *keep = 0, *held = 0;
    for (int i = 0; i < n; i++) if (order[i]->hold) held = order[i];
    // (THE OPENER NEVER DIES FOR ITS CHAIN -- the owner: the opener must not die: the hold the chain falls in, its chain made (bar >= need)
    // too, gives way the same; under a slab of two rows or more to a line that breaks it, and to a break that cuts the chain short -- set 86
    // large_garbage 1 finish, 819-1040: an 8x falling held, the board lost at 206, over a break lost at 586, the panels 39 to 16)
    // (and whatever the rule would play -- the chain carried into the garbage, a break, the second chain: set 86 combo_storm 8 finish,
    // 627-667, the chain carried on lost at 166-206 over a break of 36 cells lost at 348-369, the board lost at 832)
    const Judge *pick = ext && ext->apChainAll >= need ? ext : twoReaches ? two : lnk ? lnk : ext ? ext : brk ? brk : two ? two : held;
    const Judge *base = pick ? pick : held;
    int slab = garbageRows(&decQ, 2);
    // (lost too soon: before the chain falling has landed and a break could be made after it -- the board's own time, never a fixed count)
    int32_t fallLost = opLandIn() + rankSave;
    // (and under garbage, a break that keeps the board a break's time longer whatever the danger -- the owner: break the garbage
    // immediately: run 4158 large_garbage 8 fill, 475-585, extensions lost at 162-200 played over a break lost at 444-469, the board
    // lost at 811)
    int danger = base && base->o.lostAt != NOT_ASKED && base->o.lostAt < fallLost;
    if (base && !base->o.lives && base->o.lostAt != NOT_ASKED && (danger || decF.under))
      for (int i = 0; i < n && !keep; i++) { const Judge *J = order[i];
        if (slab && !(J->apBroke > 0)) continue;
        if (!danger && !(J->apBroke > 0)) continue;
        if (J != base && !J->hold && (J->apChainAll >= bar || J->apBroke > 0) && (J->o.lives || (J->o.lostAt != NOT_ASKED && J->o.lostAt - base->o.lostAt >= rankSave))) keep = J; }   // (a break's time: set 86 factory 8 finish, 612, a break 156 frames longer passed at OP_FALL_KEEP's 250, the board lost at 776)
    // (AND UNDER GARBAGE, A CHAIN THAT SPENDS THE WINDOW'S RESERVE GIVES WAY TO A BREAK LOST NO SOONER -- the eight too: the chain that
    // breaks nothing and leaves no walk for the next break leaves the garbage where it is and the window empty; a break that keeps the
    // board as long is the break made now)
    // (and a break kept a break's time longer under garbage is played over the eight too: the garbage broken is the board kept)
    int keepEight = keep && decF.under && keep->apBroke > 0;
    if (!keep && decF.under && base && base != held && !base->hold && !base->o.lives && !(base->apBroke > 0) && spendsReserve(base) && base->o.lostAt != NOT_ASKED)
      for (int i = 0; i < n && !keep; i++) { const Judge *J = order[i];
        if (J != base && !J->hold && !J->o.dead && J->apBroke > 0 && (J->o.lives || (J->o.lostAt != NOT_ASKED && J->o.lostAt >= base->o.lostAt))) { keep = J; keepEight = 1; } }
    if (!keep) { if (SPENDS_BOARD(lnk)) { opSpent |= 2; opSpentMat = lnk->o.matSettled; lnk = 0; } if (SPENDS_BOARD(two)) { opSpent |= 4; opSpentMat = two->o.matSettled; two = 0; twoReaches = 0; } }
    opFallWay = ext && ext->apChainAll >= need && !keepEight ? 1 : keep ? 7 : twoReaches ? 2 : lnk ? 6 : ext ? 3 : brk ? 5 : two ? 4 : 0;
    if (opFallWay == 7) { P.top = keep; P.line = keep->hold ? 0 : keep; }
    else if (opFallWay == 1 || opFallWay == 3) P.line = P.top = ext;
    else if (opFallWay == 6) P.line = P.top = lnk;
    else if (opFallWay == 5) P.line = P.top = brk;
    // (never the second chain over the line ranked first where that line outlives it by a break's time: the opener gives way to survival
    // -- r1351, 807: a set-up lost at 103 played over an extend lost at 428, the board lost at 1119)
    else if (two && P.line && !P.line->hold && outlives(P.line, two)) { }
    else if (two) P.line = P.top = two;
    else {
      // (WHILE IT LANDS, THE CURSOR WORKS -- the owner: can it not do something while it waits? organize, zip, set up: the best set-up,
      // lineup, zip, level or line toward a break in the order that keeps the chain falling as far as the hold does, wastes no three,
      // keeps the window's reserve and is lost no sooner than the hold -- else the hold)
      const Judge *h = 0, *sk = 0;
      for (int i = 0; i < n; i++) if (order[i]->hold) { h = order[i]; break; }
      const Judge *kp = 0;   // (no give-way while the chain lands: set 86 combo_storm 1, a line kept a break's time longer taken at 514, the board lost at 800 all the same -- main's opener survives it)
      // (A BREAK FIRST WHILE IT LANDS -- the owner: it can break with threes while it is still doing things: a line that breaks garbage,
      // keeps the chain falling as far as the hold does and is lost no sooner, is played over the hold and any set-up)
      for (int i = 0; i < n && !sk && h; i++) { const Judge *J = order[i];
        // (the chain cut short only by a break that outlives the hold by a break's time -- the garbage broken is the board kept: run 4151
        // large_garbage 8, 497, a break lost at 390 passed for a set-up lost at 121, the board lost at 733)
        // (and under garbage, the break the order itself puts first stands whatever chain it cuts: the garbage on the board is broken now,
        // and a set-up played in its place spends the window that break is pressed from)
        int first = decF.under && J == order[0];
        if (J->hold || J->o.dead || !J->k.nseq || !(J->apBroke > 0) || (!first && (cutsShort(J) || chainReach(J) < chainReach(h)) && !outlives(J, h))) continue;
        if (!(J->o.lives || (!h->o.lives && diesAt(J) >= diesAt(h)))) continue;
        sk = J; }
      for (int i = 0; i < n && !sk; i++) { const Judge *J = order[i];
        if (J->hold || J->o.dead || !J->k.nseq || !setupKind(J) || wastesThree(J) || spendsReserve(J) || cutsShort(J)) continue;
        if (SPENDS_BOARD(J)) { opSpent |= 8; opSpentMat = J->o.matSettled; continue; }   // (a set-up that spends what an extension may not)
        if (h && chainReach(J) < chainReach(h)) continue;
        if (!(J->o.lives || (h && !h->o.lives && diesAt(J) >= diesAt(h)))) continue;
        sk = J; }
      #undef SPENDS_BOARD
      #undef FARTHER_OFF
      #undef UNREADY
      if (sk) { P.line = P.top = sk; opFallWay = kp ? 8 : 9; }
      else { P.line = 0; P.top = h ? h : P.top; } } }
  // (THE OPENER'S PLAN IS NOT PUT DOWN FOR A LATER LOSS -- the owner: nothing stops the opener's chain but survival: the plan in progress,
  // as judged still a chain of OPENER_LEAST or more and its board not lost while it is pressed, is played over any line ranked above it
  // for a loss after it -- what comes after the chain is the next decision's, and its stop time is the board's)
  // (but not with garbage on the board, as the line in progress below: there the opener's line competes as every line does -- the owner:
  // breaking garbage is super important -- switching 413 (run 8751) large_garbage 5, 341: the slab landed, the chain lost at 344 kept over
  // a break of 6 lost at 439, the board lost at 422)
  opKept = 0;
  if (opLineOn && carriedJ && carriedJ->carried && P.line != carriedJ && !carriedJ->o.dead && carriedJ->apChainAll >= OPENER_LEAST && !R->up && !opFalling &&
      !decF.under) {
    P.line = P.top = carriedJ; P.wait = 0; P.deferred = 0; opKept = 1;
  }
  if (opLineOn && !(carryHeld() && P.line && P.line->carried)) opLineOn = 0;
  // (THE NEXT CHAIN DESIGNED -- the owner: chains of three or more adding up to the eight: the first thrown and the eight not yet made,
  // no chain falling -- garbage may be popping, a slab's pop lasting longer than the rest of the game -- and no plan of the opener's carried, the designer plans the chain still needed on the board as it stands, its
  // full rows under any garbage, judged ROOTED as the opener's first plans are; a plan whose chain as judged is what is still needed, its
  // board standing till it fires, is the opener's line -- any chain of OPENER_LEAST or more: every one adds to the eight, and a chain
  // short of what is still needed leaves the rest to the one after it)
  opNextDesign = 0;
  if (opNeed > 0 && openerSum > 0 && !opLineOn && decQ.b->chainCounter == 0 && !R->up && clockFrameOut && !clockFrameOut()) {
    double left = C2.due ? C2.due - C2.margin - nowMs() : 0;
    OpPath dp;
    opNextDesign = -1; opNextMs = (int32_t)(left * OP_NEXT_SHARE); opDesignWhy = 0;
    // (on the board as it stands only while nothing on it moves: a panel hovering above a swap refuses it, and a board in motion is not the
    // one its swaps meet -- moving, the next chain is designed on the board it settles to, below)
    // (what is still needed looked for first, in half the time, then any chain that counts)
    int32_t wantAll = imax(OPENER_LEAST, opNeed); int got = 0;
    opDesignCost = OP_NEXT_COST;
    if (left > 8 && !hasActivePanels(decQ.b)) {
      if (wantAll > OPENER_LEAST) { opDesignLeast = wantAll; got = opDesign(decQ.b, left * OP_NEXT_SHARE * 0.5, &dp, OP_NEXT_MAXSW); }
      if (!got) { opDesignLeast = OPENER_LEAST; got = opDesign(decQ.b, left * OP_NEXT_SHARE * (wantAll > OPENER_LEAST ? 0.5 : 1), &dp, OP_NEXT_MAXSW); }
    }
    opDesignCost = OP_CB_COST; opDesignLeast = OP_TWO_FROM;
    if (got) {
      opNextDesign = -2; opNextCh = dp.ch; opNextLen = dp.len + 1;
      int32_t seq[OP_DEPTH + 1]; int ns = 0; for (int i = 0; i < dp.len; i++) seq[ns++] = dp.path[i]; seq[ns++] = dp.trig;
      static Judge ND; Cand k;
      // (each swap pressed once its two panels are still, not once the whole board is: under a slab popping, a board let settle after
      // every swap waits out the pop each time)
      if (dp.ch >= OPENER_LEAST && candOf(&k, PLAY_ENTRY, seq, ns, -1, 0)) {
        k.settled = 0; lastDrop = -1; lastCut = -1;
        outRooted = 1; int ok = judgeCand(R, &k, &ND); outRooted = 0;
        opNextDesign = !ok ? -3 : ND.o.dead ? -4 : ND.apChainAll; opNextDrop = !ok ? lastDrop * 10 + (lastCut >= 0 ? lastCutWhy : 0) : -1;
        if (!ok) { opNextCut = lastCut; opNextCutCell = lastCutCell; opNextSeqN = imin(ns, 16); for (int i = 0; i < opNextSeqN; i++) opNextSeq[i] = seq[i]; boardRows(decQ.b, opNextRows, sizeof opNextRows); }
        if (ok && !ND.o.dead && ND.apChainAll >= OPENER_LEAST) {
          for (int s2 = 0; s2 < ND.o.j.nats && s2 < ND.k.nseq && s2 < MAXLINE; s2++) ND.k.seq[s2] = (CR(ND.k.seq[s2]) + ND.o.j.risen[s2]) * 8 + CC(ND.k.seq[s2]);
          P.line = P.top = &ND; P.wait = 0; P.deferred = 0; opLineOn = 1;
        }
      }
    }
    // (and with the board still moving -- a slab popping, its panels' colours shown one by one -- the next chain designed on the board it
    // settles to (opSecondSwap), its next swap pressed as soon as its panels stand where that board has them: a chain of what is still
    // needed built as the colours show)
    // (over the line ranked first, unless that line's board lives and the swap's does not)
    if (opNextDesign < 0 && opNextDesign != -4 && cascadeLive(decQ.b)) {
      const Judge *t2 = opSecondSwap(R, n);
      // (the design's swap is judged alone, a board left as it is after it; its chain fired before the board is lost keeps the board -- a
      // chain falling cannot top out -- so it gives way only where it does not fire in time: set 86 large_garbage 6, a 3's design half
      // pressed, put down at 190 frames for a break that made a 2)
      int fires = opKeepOn && decQ.b->clock - opKeepAt <= 40 && R->F.known[FACT_US_DIES] && (opKeepSeq.n + 1) * OPEN_SWAP_FRAMES + popLeft(decQ.b) < R->F.v[FACT_US_DIES];
      // (nor over a line ranked first that outlives the swap by a break's time, where the swap's chain does not fire in time -- r1351, 1048: a
      // set-up lost at 71 over a line in progress lost at 306, the board lost 71 frames later)
      // (under garbage, nor over a break lost no sooner than it at all)
      // (nor over a break that outlives it, fired in time or not -- the garbage broken is the board kept: g4226 combo_storm 8, 715, a
      // design lost at 51 over a break of 28 cells lost at 646; g4230 factory 6, 1131)
      // (and under garbage, never a swap whose walk spends the next break's reserve (rank.c spendsReserve): the design's chain is built
      // out of the same window the break is pressed from)
      if (t2 && opSecondCh >= OPENER_LEAST && !(decF.under && spendsReserve(t2)) && !(P.line && P.line->o.lives && !t2->o.lives && !fires) && !(P.line && !P.line->hold && !fires && outlives(P.line, t2)) && !(P.line && !P.line->hold && P.line->apBroke > 0 && (outlives(P.line, t2) || (decF.under && !P.line->o.dead && (P.line->o.lives || diesAt(P.line) >= diesAt(t2)))))) { P.line = P.top = t2; P.wait = 0; P.deferred = 0; opNextDesign = 100 + opSecondCh; }
      // (and while it waits for its panels to come to rest, the board is held: a clear short of what is needed spends the panels it is
      // made of -- set 86 factory 5, a 3's design half pressed, two 2s played in its waits and no 3)
      else if (!t2 && fires && opKeepOn && (opSecondWhy == 5 || opSecondWhy == 9) && P.line && !P.line->hold &&
               (P.line->apCombo > 0 || P.line->apChain > 0) && P.line->apChainAll < imax(OPENER_LEAST, opNeed)) {
        const Judge *h = 0; for (int i = 0; i < n; i++) if (order[i]->hold) h = order[i];
        if (h) { P.top = h; P.line = 0; P.wait = 0; P.deferred = 0; opNextDesign = 200; }
      }
    }
  }
  // (in its order: the flattening pressed, then the raise -- no plan begun over either)
  if (opWants && !opLineOn && !opFlatPlayed && opTop && (opNext || (opTop->o.lives && !(opTop->apBroke > 0))) && !P.deferred && !R->up && !P.wait) {
    double keepDue = clockDue, keepShare = clockShare; clockDue = 0; clockShare = 0;
    // (THE OPENING PLANNED, search/opening.c: the plan grown in the most of this decision's time the judging leaves, its next set-up
    // pressed while the plan's chain is longer than the chain of the trigger the board has now, its set-ups can be pressed before the next block lands and
    // its chain is one the mode asks for; else that trigger fires, if its chain is one the mode asks for)
    double left = C2.due ? C2.due - C2.margin - nowMs() : 100;
    double grow = left * (cdAsk ? CD_GROW : 0.7); if (grow < 2) grow = 2;
    opGrowMs = (int32_t)grow;
    // (the pool taken back from the readiness beside the decision, which would search on past it: the beam is scored on every thread)
    readyStop();
    { double sh = clockShareBegin(nowMs() + grow); openingGrow(&decQ, decQ.b); clockShareEnd(sh); }
    // (and the design: a chain the board's full rows make, offered as a plan beside the beam's -- in the countdown's time, or a slice of
    // the decision's)
    // (the countdown's design in 0.3 of what is left: on a slower runner a smaller share finds no plan at all -- set 86 factory 3)
    // (and a second design, in the swaps that can be pressed before the first garbage lands -- OPEN_FIRE_BY, OPEN_SWAP_FRAMES a swap: the
    // chain that fires in time, where the first design's fires past it)
    { double l3 = C2.due ? C2.due - C2.margin - nowMs() : 0, dms = cdAsk ? l3 * 0.3 : l3 * 0.2; OpPath dp;
      int quickSw = opBefore() ? (OPEN_FIRE_BY - decQ.b->clock) / OPEN_SWAP_FRAMES - 1 : 0;
      if (quickSw >= 2 && quickSw < OP_CB_MAXSW) opDesignedQuick = -quickSw;   // (tried in quickSw swaps, none found: the log's /q-N)
      for (int pass = 0; pass < (quickSw >= 2 && quickSw < OP_CB_MAXSW ? 2 : 1); pass++)
        if (opDesign(decQ.b, pass ? dms * 0.5 : dms * (quickSw >= 2 ? 0.5 : 1), &dp, pass ? quickSw : OP_CB_MAXSW)) {
          if (pass) opDesignedQuick = dp.ch;
          if (!opHave || opPacier(&dp, &opBest)) { opBest = dp; opHave = 1; }
          if (!opByLenHave[dp.len] || opPacier(&dp, &opByLen[dp.len])) { opByLen[dp.len] = dp; opByLenHave[dp.len] = 1; } } }
    // (THE DESIGNS PROVED, the countdown's: the designer asked at every swap budget from OP_CB_FEWEST to OP_CB_MAXSW -- it works on the
    // panels standing, not on the frames, so a design is judged as the game will play it at once: a design
    // whose chain as judged is OP_FAST_CH or more is kept at that chain, any other let go -- the plans tried are then plans that chain)
    if (cdAsk) {
      int32_t lastLen = -1;
      for (int sw = OP_CB_FEWEST; sw <= OP_CB_MAXSW && opProveTried < OP_PROVE_MAX && !clockOut(); sw++) {
        double l4 = C2.due ? C2.due - C2.margin - nowMs() : 0; if (l4 < 40) break;
        OpPath dp; if (!opDesign(decQ.b, l4 * 0.04, &dp, sw) || dp.ch < OP_FAST_CH || dp.len == lastLen) continue;
        lastLen = dp.len; opProveTried++;
        int32_t seq[OP_DEPTH + 1]; int ns = 0; for (int k = 0; k < dp.len; k++) seq[ns++] = dp.path[k]; seq[ns++] = dp.trig;
        static Judge PJ; Cand k; if (!candOf(&k, PLAY_ENTRY, seq, ns, -1, 0)) continue;
        k.settled = 1; lastDrop = -1;
        outRooted = 1; int pok = judgeCand(R, &k, &PJ); outRooted = 0;
        if (!pok || PJ.o.dead || !PJ.o.lives || PJ.apChainAll < OP_FAST_CH) continue;
        dp.ch = PJ.apChainAll; opProved++; if (dp.ch > opProvedBest) opProvedBest = dp.ch;
        if (!opByLenHave[dp.len] || opByLen[dp.len].ch < OP_FAST_CH || opPacier(&dp, &opByLen[dp.len])) { opByLen[dp.len] = dp; opByLenHave[dp.len] = 1; }
        if (!opHave || opPacier(&dp, &opBest)) { opBest = dp; opHave = 1; }
      }
    }
    // (the countdown's: the plans kept scored on the second chain each leaves, in the time the grow left)
    if (cdAsk) { double l2 = C2.due ? C2.due - C2.margin - nowMs() : 0; if (l2 > 4) { double sh = clockShareBegin(nowMs() + l2 * 0.6); opExtendAll(&decQ, l2 * 0.55); clockShareEnd(sh); } }
    // (and the second chain each leaves, at every decision until the first chain is thrown -- a plan grown longer later is kept only where
    // it makes the eight too: in the most of what the countdown's extensions left, a share of any other decision's)
    if (openerSum == 0) { double l5 = C2.due ? C2.due - C2.margin - nowMs() : 0; if (l5 > 8) { double sh = clockShareBegin(nowMs() + l5 * (cdAsk ? 0.5 : 0.3)); opPairAll(&decQ, l5 * (cdAsk ? 0.45 : 0.25)); clockShareEnd(sh); } }
    opGrew = 1;
    int32_t trig = 0, trigCh = 0;
    triggerSendOf(&decQ, &trig, &trigCh);
    chainNow = trigCh; chainAfter = opHave ? opBest.sent : 0;
    // (ONE MOVE, START TO FINISH -- the owner: the opener is a continuous move; once started it goes on, nothing stops or replans it but
    // survival: the plan's set-ups and its trigger handed on as one line, judged whole, then carried as the line in progress)
    // (THE PLANS TRIED, a pass at a time (opFits): each pass's plans, OP_TRIES at most, the best first -- the best of each length, ranked as
    // the plan is (search/opening.c opPacier) -- judged in turn; a plan that does not live, or as judged fires past OPEN_FIRE_BY in a pass
    // that asks it by then, gives way to the next, and a pass that plays none to the next pass; with none in any, the board's own trigger)
    opTried = 0;
    if (cdAsk) boardRows(decQ.b, opCdRows, sizeof opCdRows);
    // (a plan of OP_TWO_FROM or more that fires within OP_LATE is tried before a 2 to extend: half the eight in one chain, against a 2
    // that grows to a 3 -- set 86 factory 3, every 4 fired at 344-354 and the 2 taken made a 3)
    int late4 = opHave && opBest.ch >= OP_TWO_FROM && opFits(&opBest, trigCh, 3);
    for (int ln = 1; ln <= OP_DEPTH && !late4; ln++) late4 = opByLenHave[ln] && opByLen[ln].ch >= OP_TWO_FROM && opFits(&opByLen[ln], trigCh, 3);
    // (and before the 3 fired in time: a 4 and the 4 after it come sooner than a 3 and the 5 after it, the game's clock running out on
    // the second chain -- set 86 large_garbage 6, the 5 after the 3 landing at 1265 of a game that ends at 1300; the early slot takes plans
    // of OP_TWO_FROM or more only, the judge's board living all the same)
    static const int passOrder[2][OP_PASSES + 1] = { { 0, 1, 2, 3, 4, -1 }, { 0, 3, 1, 2, 3, 4 } };
    for (int pi = 0; pi < OP_PASSES + 1 && passOrder[late4][pi] >= 0 && chainUp <= 0; pi++) {
      int pass = passOrder[late4][pi], fourOnly = late4 && pi == 1;
      const OpPath *tries[OP_TRIES]; int nt = 0;
      if (opHave && opFits(&opBest, trigCh, pass) && (!fourOnly || opBest.ch >= OP_TWO_FROM)) tries[nt++] = &opBest;
      for (int ln = 1; ln <= OP_DEPTH; ln++) {
        const OpPath *c = &opByLen[ln];
        if (!opByLenHave[ln] || !opFits(c, trigCh, pass) || (fourOnly && c->ch < OP_TWO_FROM) || (nt && tries[0] == &opBest && !memcmp(c, &opBest, sizeof *c))) continue;
        int at = nt < OP_TRIES ? nt++ : OP_TRIES;
        // (passes 2 and 3 ask a chain in time: their plans tried fewest swaps first -- the one pressed soonest fires soonest; the others the plan's own
        // order)
        #define OP_BEFORE(a, b) (pass == 2 || pass == 3 ? (a)->len < (b)->len : opPacier(a, b))
        if (at == OP_TRIES) { if (!OP_BEFORE(c, tries[OP_TRIES - 1])) continue; at = OP_TRIES - 1; }
        tries[at] = c;
        for (int j = at; j > 0 && OP_BEFORE(tries[j], tries[j - 1]) && !(pass != 2 && pass != 3 && tries[j - 1] == &opBest); j--) { const OpPath *t = tries[j]; tries[j] = tries[j - 1]; tries[j - 1] = t; }
        #undef OP_BEFORE
      }
      for (int t = 0; t < nt && chainUp <= 0; t++) {
        int32_t seq[OP_DEPTH + 1]; int ns = 0;
        const OpPath *pl = tries[t]; for (int k = 0; k < pl->len; k++) seq[ns++] = pl->path[k]; seq[ns++] = pl->trig; opTried++;
        static Judge CU; Cand k;
        if (!candOf(&k, PLAY_ENTRY, seq, ns, -1, 0)) continue;
        k.settled = 1;
        // (turned down: -10 less the judge's drop code where it took it out (rank.c DROP_*), -2 its board is lost, -3 it does not live,
        // -4 it fires past OPEN_FIRE_BY in a pass that asks it by then, -5 a second chain under the floor, -6 judged short of the chain asked:
        // the log's, the first plan's)
        // (a design is judged ROOTED: its swaps are named on the board as it stands now (search/chainbuild.c), each pressed in the row its
        // panels have risen to by its frame -- the stack rises while a plan is pressed -- and handed on named where it is pressed. The
        // search's plans are named where each swap is pressed already, the rise in them, and are judged as named)
        lastDrop = -1; lastCut = -1;
        outRooted = pl->design;
        int jok = judgeCand(R, &k, &CU);
        outRooted = 0;
        int why = !jok ? -10 - lastDrop : CU.o.dead ? -2 : !CU.o.lives && !opNext ? -3 : 0;
        if (!why && pass < 4 && opBefore() && decQ.b->clock + (CU.apFire >= 0 ? CU.apFire : CU.apNats > 0 ? CU.apAts[CU.apNats - 1] : 0) > opFireBy(pass)) why = -4;
        // (-5 a second chain, in a garbage game, that leaves the board under its material floor: the panels the garbage is dug with)
        if (!why && openerThrown >= 1 && garbageSeen && CU.o.floorKept == 0) why = -5;
        // (-6 the chain as judged is not the chain the pass asks -- the judge plays the plan as the game will, the stack rising under it and
        // the rows it brings up, so a plan the search counts a chain and the judge counts none is a plan on a board that never was)
        if (!why && (opPassLeast(pass) ? CU.apChainAll < opPassLeast(pass) : !opAsked(CU.apChainAll))) why = -6;
        if (opTryN < OP_TRY_LOG) { int32_t *t = opTryLog[opTryN++]; t[0] = pass; t[1] = pl->len + 1; t[2] = pl->ch; t[3] = jok ? CU.apChainAll : -1;
          t[4] = jok ? (CU.apFire >= 0 ? CU.apFire : CU.apNats > 0 ? CU.apAts[CU.apNats - 1] : -1) : -1; t[5] = why; t[7] = pl->design; t[6] = jok ? CU.o.j.clearStep : lastCut >= 0 ? -1000 - lastCut * 100 - lastCutWhy * 10 - lastCutRisen : -2;
          if (opTryN <= 3) { opTrySeqN[opTryN - 1] = ns; for (int s = 0; s < ns; s++) opTrySeq[opTryN - 1][s] = seq[s]; } }
        if (!why) { if (pl->design) for (int s = 0; s < CU.o.j.nats && s < CU.k.nseq && s < MAXLINE; s++) CU.k.seq[s] = (CR(CU.k.seq[s]) + CU.o.j.risen[s]) * 8 + CC(CU.k.seq[s]);
          P.line = &CU; chainUp = 3; openingReset(); opLineOn = 1; }
        else if (!chainUp) chainUp = why;
      }
    }
    if (chainUp <= 0 && trig && opAsked(trigCh)) {
      static Judge CT; Cand k; int32_t one[1] = { trig };
      if (candOf(&k, PLAY_ENTRY, one, 1, -1, 0)) { k.settled = 0; lastDrop = -1; if (judgeCand(R, &k, &CT) && !CT.o.dead && CT.o.lives) { P.line = &CT; chainUp = 2; openingReset(); opLineOn = 0; } }
    }
    clockDue = keepDue; clockShare = keepShare;
  }
  // (TIME ATTACK, THE CHAIN DESIGNED -- the owner: flatten, raise to the top, then one chain that uses every block, up to 13, again and
  // again; the score is all there is, a combo is worth nothing: the design searched on in each decision's time (search/chainbuild.c) until
  // it holds TA_LINKS links, TA_DESIGN_MS have gone on it, or the stack is at the top; then its swaps are pressed TA_STEP at a time, worked
  // out afresh each decision from the board as it is, and its trigger last. A design the board no longer holds is let go.)
  taLog = 0; taxMs = -1;
  // (A CHAIN GOING, TIME ATTACK: the extension given the decision's time, and its longest line -- up to 13 -- played, every decision the
  // chain falls; the panel-game puzzles' way: a chain is taken a link at a time, a swap a link, in the time its own clears stop the rise)
  if (ruleNoEnemy && !R->under && !R->topped && clockFrameOut && !clockFrameOut() && (cascadeLive(decQ.b) || decQ.b->chainCounter > 0)) {
    double keepDue = clockDue, keepShare = clockShare; clockDue = 0; clockShare = 0;
    double left = C2.due ? C2.due - C2.margin - nowMs() : 100, ms = left * 0.8; if (ms < 2) ms = 2;
    readyStop();
    List L; memset(&L, 0, sizeof L); L.n = 1; L.aim[0].chain.op = OP_GE; L.aim[0].chain.n = 2; L.aim[0].brk = -1;
    ExtOpts eo = { TA_EXT_WIDTH, TA_EXT_DEPTH, &L, NOT_ASKED, 0, ms };
    static Ext E; extend(&decQ, &eo, &E);
    taxBase = E.baseChain; taxLong = E.longest.set ? E.longest.chain : 0; taxN = E.longest.set ? E.longest.nseq : 0; taxMs = (int32_t)ms;
    if (E.longest.set && E.longest.nseq > 0) {
      static Judge CU; Cand k;
      if (candOf(&k, PLAY_EXTEND, E.longest.seq, E.longest.nseq, -1, 1)) {
        k.settled = 0; lastDrop = -1;
        // (never a sooner death: the extension in the rank's place only where it lives or its board is lost no sooner than the rank's line's
        // -- a chain taken on over a tower ends with the tower at the top)
        if (judgeCand(R, &k, &CU) && !CU.o.dead && (CU.o.lives || !P.line || diesAt(&CU) >= diesAt(P.line))) { P.line = &CU; taLog = 3; }
        else taLog = -20 - lastDrop;
      }
    }
    clockDue = keepDue; clockShare = keepShare;
  }
  else if (ruleNoEnemy && !R->under && !R->topped && clockFrameOut && !clockFrameOut() && !cascadeLive(decQ.b) && !R->pop) {
    double keepDue = clockDue, keepShare = clockShare; clockDue = 0; clockShare = 0;
    static CbGrid G; cbOfBoard(decQ.b, &G);
    if (taHave) { int sft = cbShiftOf(&G, &taD); if (sft < 0) { taReset(); taLog = -1; } else cbShiftUp(&taD, &G, sft); }
    int nfull = 0; for (int r = 1; r <= G.rows; r++) nfull += cbFull(&G, r);
    // (flattened and raised first -- the owner's order: a design is searched only on a board with TA_FULL full rows; till then the board
    // is played as any is, levelled and raised)
    if (!taOn && nfull < TA_FULL) { if (taHave) { taReset(); taLog = -4; } }
    else if (!taOn) {
      double left = C2.due ? C2.due - C2.margin - nowMs() : 100, ms = left * 0.7; if (ms < 2) ms = 2;
      readyStop();
      static CbGrid D; int32_t tr = 0; int links = 0, sw = 0;
      // (no more swaps than the board lives to press: the frames it has left alone, a swap's frames each, TA_MARGIN to spare)
      int32_t dies = R->F.known[FACT_US_DIES] && R->F.v[FACT_US_DIES] > 0 ? (int32_t)R->F.v[FACT_US_DIES] : NOT_ASKED;
      cbJMaxSw = imin(TA_MAXSW, dies == NOT_ASKED ? CB_MAXSWAPS : imax(1, (dies - TA_MARGIN) / TA_SWAP_FRAMES - 1));
      if (taHave && cbSwapsTo(&G, &taD) > cbJMaxSw) { taReset(); taLog = -3; }
      int32_t v = cbDesignAll(&G, taHave ? &taD : 0, ms, &D, &tr, &links, &sw);
      taMs += ms;
      if (tr && v > 0 && (!taHave || v >= taVal)) { taD = D; taTr = tr; taLinks = links; taSwaps = sw; taVal = v; taHave = 1; }
      if (taHave && (taLinks >= TA_LINKS || taMs >= TA_DESIGN_MS || panelTop(decQ.b) >= TA_TOP)) taOn = 1;
      // (and while it is searched, the board is left as it is -- a swap played meanwhile changes the rows the design is of -- unless it
      // is dying or raised: a raise only lifts the rows)
      else if (taHave && !R->taDying && !R->up && taHoldNoSooner(P.line, n)) P.line = 0;
    }
    // (both held to the engine's clock: the hold is put in the line's place only where it tops the board out no sooner -- an uneven stack
    // whose tall column a clear brings down is never held up while the rise takes it to the top)
    // (and till a design is on, nothing cleared on a board that lives -- the owner: flatten, raise, then the chain that uses every block; a
    // clear made on the way spends the panels the design is made of, and starts a chain too short to take to 13)
    if (!taOn && !R->taDying && P.line && taClears(P.line) && taHoldNoSooner(P.line, n)) P.line = 0;
    if (taOn) {
      int32_t seq[CB_MAXSWAPS + 1]; int n = cbOrder(&G, &taD, taTr, seq, CB_MAXSWAPS + 1);
      // (never a build the board does not live through -- the owner: you can't choose to die: the swaps left and the trigger, walked and
      // pressed, inside the frames the board has left alone with TA_MARGIN to spare -- the chain's clears stop the rise; else the design is
      // let go and the board is played for its life)
      int32_t dies = R->F.known[FACT_US_DIES] && R->F.v[FACT_US_DIES] > 0 ? (int32_t)R->F.v[FACT_US_DIES] : NOT_ASKED;
      if (n > 0 && dies != NOT_ASKED && dies < n * TA_SWAP_FRAMES + TA_MARGIN) { taReset(); taLog = -3; n = 0; }
      else if (n <= 0) { taReset(); taLog = -2; }
      else {
        int hand = n == 1 ? 1 : imin(TA_STEP, n - 1);
        static Judge CU; Cand k;
        if (candOf(&k, PLAY_ENTRY, seq, hand, -1, 0)) {
          k.settled = 1; lastDrop = -1;
          int jok = judgeCand(R, &k, &CU);
          if (jok && !CU.o.dead) { P.line = &CU; taStep = hand; taLog = n == 1 ? 2 : 1; if (n == 1) taReset(); }
          else { taLog = -10 - lastDrop; if (n == 1) taReset(); }
        }
      }
    }
    clockDue = keepDue; clockShare = keepShare;
  }
  // (AND NO WAITING WHERE THERE IS A WAY TO THE ACTION: where the move is the hold or a line in progress waiting for the board, the best
  // line on the way to the action (enRoute) is played instead -- lost no sooner than the hold, the next break's reserve kept)
  if (!R->up && !P.wait && enOn && (!P.line || P.line->k.play == PLAY_CARRYWAIT)) {
    const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    const Judge *T = P.top ? P.top : H;   // (the line it would take the place of: the order's first, the hold among them)
    for (int i = 0; i < n && H && T && !H->o.dead; i++) { const Judge *J = order[i];
      if (!enRoute(J) || farForNothing(J) || undoesLast(J) || spendsReserve(J)) continue;
      // (lost no sooner than the line it takes the place of, nor a break's time sooner than any line offered)
      if (!(J->o.lives || (!T->o.lives && diesAt(J) >= diesAt(T)))) continue;
      if (soonerThanOffered(J, order, n)) continue;
      P.line = P.top = J; P.deferred = 0; enPlayed++; break; }
  }
  // (THE REACH HELD TO THE END: a line put in the order's place after the cut -- a set-up, a plan, a trigger -- keeps to the reach and
  // takes no flip back as the order does: the best line the order kept is played instead, the hold among them)
  // (and THE OPENING'S RESERVE: the window comes back only 600 frames after its first action, so the opening's actions are the first
  // block's break too -- in the opener, no garbage on the board, a line that breaks none leaves a break's walk and its margin in the window
  // a break's time from now; openings that spent it to five or under lost 5 of 66 games, the rest 3 of 158)
  openHold = 0; for (int i = 0; i < n && !openHold; i++) if (order[i]->hold) openHold = order[i];
  // (but never for a line lost a break's time sooner -- the owner: it prefers not dying: the reach and the reserve are the order's
  // preferences, and a line in their place that the cut line outlives (rank.c outlives) -- the hold where none is left -- trades the
  // board's life for them: fill 9397 (run 8784) factory 8, 9458, a survival line lost at 367 that walked 20 of the 23 actions left cut
  // for a level line lost at 36, the board lost at 9517)
  if (P.line && !R->up && (farForNothing(P.line) || undoesLast(P.line) || overspends(P.line) || openingSpends(P.line))) {
    const Judge *in = 0; for (int i = 0; i < n && !in; i++) if (!farForNothing(order[i]) && !undoesLast(order[i]) && !overspends(order[i]) && !openingSpends(order[i])) in = order[i];
    const Judge *after = in ? in : openHold;
    // (and A DEAD LINE THE NET PUT BACK IS READ AS THE NET READ IT: a line the judge calls dead that broke garbage on the way stands to the
    // frame it reports (NET_DEADOK, NET_LOST above) -- the net puts it back for that life, and the line in its place here is held to the
    // same life: lost a break's time sooner, it does not take its place)
    int deadOut = after && NET_DEADOK(P.line) && !after->o.lives && diesAt(after) >= 0 && diesAt(after) < 1e299 && NET_LOST(P.line) - diesAt(after) >= rankSave;
    if (!(after && ((!P.line->o.dead && outlives(P.line, after)) || deadOut))) {
      P.line = !in || in->hold || (in->wait && in->k.play != PLAY_CARRYWAIT) ? 0 : in; P.top = in; P.wait = 0; P.deferred = 0; reachCut++;
    }
  }
  // (NEVER IDLE -- the owner: holding is a dumb move; it only makes sense when collecting enough moves -- otherwise be doing things:
  // setting up, zipping toward a four, five or six, flattening. Where the move is the hold and nothing waits on it (no raise, no combo
  // timed, no line in progress waiting for the board), the best line the order kept that does something is played instead -- lost no
  // sooner than the hold or any line offered, wasting no three, cutting no chain short, and leaving the next break's reserve (the moves
  // being collected: spendsReserve) -- else one built for it: the eight's next swap, a zip, the stack levelled)
  idleFilled = 0; memset(idleWhy, 0, sizeof idleWhy); memset(lineWhy, 0, sizeof lineWhy);
  // (the settings: idle_in_waits builds through the raise's wait and a timed combo's deferral too, idle_after_think after the search's
  // time is spent, judged to the host's hard stop as below)
  if (!P.line && (!P.top || P.top->hold) && !R->up && ((!P.wait && !P.deferred) || DIAL(IDLE_IN_WAIT)) && (!clockOut() || (DIAL(IDLE_CLOCK) && !clockAborted)) && chanceOf(DIAL(IDLE_PCT), decQ.b, 4)) {
    double pd = clockDue, ps = clockShare; if (clockFrameOut) { clockDue = 0; clockShare = 0; }
    const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    // (a line lost in its own play is taken where the hold is lost too and no sooner: doing something beats holding to the same loss)
    // (and never one whose second swap swaps its first straight back (judge.c noops): pressed alone -- the line handed on or not -- its
    // first swap is half a flip, the board left as no line was judged to leave it)
    // (the settings: idle_no_sooner_loss, idle_no_wasted_three, idle_keeps_reserve and idle_keeps_reach, each 0 leaving its test out)
    #define DOES_OK(J) (!(J)->hold && (J)->k.nseq > 0 && !((J)->o.j.noops & 2) && (!DIAL(IDLE_SAFE) || ((!(J)->o.dead || (H && !H->o.lives && diesAt(J) >= diesAt(H))) && (!H || (H->o.lives ? (J)->o.lives : ((J)->o.lives || ((J)->o.lostAt != NOT_ASKED && diesAt(J) >= diesAt(H))) || ((J)->o.dead && diesAt(J) >= diesAt(H)))) && \
                        !soonerThanOffered((J), order, n))) && (!DIAL(IDLE_THREES) || !wastesThree(J)) && !cutsShort(J) && (!DIAL(IDLE_RESERVE) || !spendsReserve(J)) && !undoesLast(J) && (!DIAL(IDLE_REACH) || !farForNothing(J)) && !openingSpends(J))
    for (int i = 0; i < n && !idleFilled && chanceOf(DIAL(IDLE_SEARCHED), decQ.b, 5); i++) if (DOES_OK(order[i])) { P.line = P.top = order[i]; idleFilled = 1; }
    if (!idleFilled) {
      static Cand built[16]; static Judge BJ[16]; int nb = 0; int32_t sw, lv[MAXLINE];
      // (the settings: idle_eight_pct, idle_zip_pct with idle_zips -- how many -- and idle_flatten_pct, each drawn once a decision)
      if (chanceOf(DIAL(IDLE_EIGHT), decQ.b, 6) && twinNextSwap(decQ.b, &sw) && candOf(&built[nb], PLAY_SETUP, &sw, 1, -1, 0)) { built[nb].settled = 0; built[nb].twin = 2; nb++; }
      if (chanceOf(DIAL(IDLE_ZIP_PCT), decQ.b, 7)) { zipPopOk = DIAL(IDLE_IN_WAIT); nb = zipLines(R, built, nb, imin(12, nb + DIAL(IDLE_ZIPS))); zipPopOk = 0; }
      if (chanceOf(DIAL(IDLE_FLAT), decQ.b, 8)) { int nl = levelLine(decQ.b, lv, 1); if (nl > 0 && candOf(&built[nb], PLAY_LEVEL, lv, nl, -1, 0)) { built[nb].settled = 1; nb++; } }
      // (idle_after_think: the first of each kind -- the eight's step, the best zip, the levelling -- judged whatever the clock says, a
      // fixed piece of work as moveWhy's, so none is dropped half judged; the answer comes that much later)
      int late = DIAL(IDLE_CLOCK), lateZip = 0;
      if (!nb) idleWhy[0]++;
      for (int i = 0; i < nb && !idleFilled && (late || !clockOut()); i++) {
        if (late && built[i].play == PLAY_ZIP && lateZip++) continue;
        if (late) { __atomic_store_n(&clockIgnore, 1, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 1, __ATOMIC_RELAXED); }
        lastCutWhy = 0; int judged = judgeCand(R, &built[i], &BJ[i]);
        if (late) { __atomic_store_n(&clockIgnore, 0, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 0, __ATOMIC_RELAXED); }
        if (!judged) { idleWhy[lastCutWhy >= 1 && lastCutWhy <= 3 ? 9 + lastCutWhy : 9]++; continue; }
        { const Judge *J = &BJ[i];
          idleWhy[(J->hold || J->k.nseq <= 0 || (J->o.j.noops & 2)) ? 1 : (DIAL(IDLE_SAFE) && !(((!J->o.dead || (H && !H->o.lives && diesAt(J) >= diesAt(H))) && (!H || (H->o.lives ? J->o.lives : (J->o.lives || (J->o.lostAt != NOT_ASKED && diesAt(J) >= diesAt(H))) || (J->o.dead && diesAt(J) >= diesAt(H))))) && !soonerThanOffered(J, order, n))) ? 2 :
                  (DIAL(IDLE_THREES) && wastesThree(J)) ? 3 : cutsShort(J) ? 4 : (DIAL(IDLE_RESERVE) && spendsReserve(J)) ? 5 : undoesLast(J) ? 6 : (DIAL(IDLE_REACH) && farForNothing(J)) ? 7 : openingSpends(J) ? 8 : 0]++; }
        if (DOES_OK(&BJ[i])) { P.line = P.top = &BJ[i]; idleFilled = 2 + (built[i].play == PLAY_ZIP) + 2 * (built[i].play == PLAY_LEVEL); }
      }
      if (!idleFilled) idleFilled = -1;
    }
    #undef DOES_OK
    if (idleFilled > 0) { P.wait = 0; P.deferred = 0; }
    clockDue = pd; clockShare = ps;
  }
  // THE LINE'S WAIT FILLED (the custom bot's idle_in_waits): a line in progress whose own swaps leave time before the first of them is
  // played with one waiting-time swap ahead of them -- the eight's next swap or a zip -- where the line judged with it makes as much (chain, combo, break, the list's entry: a swap that makes it late shows there)
  // and keeps the waiting-time rules that are on (idle_no_sooner_loss: lives as long). With idle_after_think the first of each kind only, judged whatever
  // the clock says
  lineFilled = 0;
  if (DIAL(IDLE_IN_WAIT) && P.line && P.line->carried && !P.line->hold && P.line->k.nseq > 0 && P.line->k.nseq < MAXLINE &&
      P.line->apNats == P.line->k.nseq && !R->up && chanceOf(DIAL(IDLE_PCT), decQ.b, 9) && (!clockOut() || (DIAL(IDLE_CLOCK) && !clockAborted))) {
    const Judge *CL = P.line;
    double pd = clockDue, ps = clockShare; if (clockFrameOut) { clockDue = 0; clockShare = 0; }
    static Cand wc[16]; static Judge WJ[16]; int nw = 0, late = DIAL(IDLE_CLOCK), lateZip = 0; int32_t sw;
    lineWhy[0] = -1;   // (the step ran: logged even where nothing was built)
    if (chanceOf(DIAL(IDLE_EIGHT), decQ.b, 6) && twinNextSwap(decQ.b, &sw) && candOf(&wc[nw], PLAY_SETUP, &sw, 1, -1, 0)) nw++;
    if (chanceOf(DIAL(IDLE_ZIP_PCT), decQ.b, 7)) { zipPopOk = 1; nw = zipLines(R, wc, nw, imin(12, nw + DIAL(IDLE_ZIPS))); zipPopOk = 0; }
    if (!nw) lineWhy[0] = 1;
    if (CL->apAts[0] <= 0) { lineWhy[9]++; nw = 0; }
    for (int i = 0; i < nw && !lineFilled && (late || !clockOut()); i++) {
      if (late && wc[i].play == PLAY_ZIP && lateZip++) continue;
      int32_t s = wc[i].seq[0];
      int32_t seq[MAXLINE]; seq[0] = s; for (int q = 0; q < CL->k.nseq; q++) seq[q + 1] = CL->k.seq[q];
      Cand k;
      if (!candOf(&k, CL->k.play, seq, CL->k.nseq + 1, CL->k.aim, CL->k.extend)) continue;
      k.settled = CL->k.settled; k.way = CL->k.way;
      if (late) { __atomic_store_n(&clockIgnore, 1, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 1, __ATOMIC_RELAXED); }
      lastCutWhy = 0; int judged = judgeCand(R, &k, &WJ[i]);
      if (late) { __atomic_store_n(&clockIgnore, 0, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 0, __ATOMIC_RELAXED); }
      if (!judged) { lineWhy[lastCutWhy >= 1 && lastCutWhy <= 3 ? 9 + lastCutWhy : 8]++; continue; }
      const Judge *J = &WJ[i];
      if ((J->o.dead && !CL->o.dead)) { lineWhy[4]++; continue; }
      if (J->apNats != CL->apNats + 1 || J->apAts[0] >= CL->apAts[0]) { lineWhy[1]++; continue; }
      if (J->apChain < CL->apChain || J->apCombo < CL->apCombo || J->apBroke < CL->apBroke || (CL->met >= 0 && (J->met < 0 || J->met > CL->met))) { lineWhy[3]++; continue; }
      if (DIAL(IDLE_SAFE) && (CL->o.lives ? !J->o.lives : (!J->o.lives && diesAt(J) < diesAt(CL)))) { lineWhy[4]++; continue; }
      if (DIAL(IDLE_THREES) && J->o.j.threes > CL->o.j.threes) { lineWhy[5]++; continue; }
      if (DIAL(IDLE_RESERVE) && spendsReserve(J) && !spendsReserve(CL)) { lineWhy[6]++; continue; }
      if (DIAL(IDLE_REACH) && farForNothing(J)) { lineWhy[7]++; continue; }
      WJ[i].carried = 1; P.line = P.top = &WJ[i]; lineFilled = wc[i].play == PLAY_ZIP ? 3 : 2;
    }
    clockDue = pd; clockShare = ps;
  }
  // (THE RISE'S THREE BROKEN UP -- the owner: zero wasted threes: a column whose two lowest panels share the colour of the rising row's
  // panel under them makes a three when the row comes up, breaking nothing (judge.c riseThree). Where no chain is going and the move
  // is no line in progress owing its three, a swap moving one of the two out sideways is pressed first, the move's own line after it --
  // judged whole on the engine: the nearest that leaves no such three, lives as the move does or is lost no sooner than any line offered,
  // breaks and makes no less, wastes no three, cuts no chain short and keeps the window's reserve. A three the board left alone carries
  // into a chain of its own is left to make it)
  riseBroke = 0;
  { double pd = clockDue, ps = clockShare; if (clockFrameOut) { clockDue = 0; clockShare = 0; }   // (judged to the host's hard stop, as the line in progress is)
  if (!R->up && !P.deferred && !clockOut() && decQ.b->chainCounter == 0) {
    int col = riseThree(decQ.b);
    const Judge *H = 0; for (int i = 0; i < n && !H; i++) if (order[i]->hold) H = order[i];
    const Judge *T = P.line ? P.line : P.top ? P.top : H;
    int mine = T && !T->hold && T->k.nseq > 0 && CR(T->k.seq[0]) >= 1 && CR(T->k.seq[0]) <= 2 && (CC(T->k.seq[0]) == col || CC(T->k.seq[0]) == col - 1);
    int owes = T && T->carried && threeOwed;   // (a line in progress owing its three is carried on as it is: front.c sameLine)
    // (ours: one of the two panels over the rising row a swap of ours moved -- the count holds that swap to the three, the rise's or not)
    int ours = col > 0 && (movedByUs(decQ.b->p[1][col].f[ID]) || movedByUs(decQ.b->p[2][col].f[ID]));
    if (col > 0 && T && !T->o.dead && !mine && !owes && (T->hold || T->k.nseq + 1 <= MAXLINE)) {
      riseBroke = -1;
      if (riseChainOf(decQ.b, col) >= 2) riseBroke = -2;
      else {
        int32_t sw[4]; int ns = 0;
        for (int r = 1; r <= 2; r++) { if (col > 1) sw[ns++] = (r << 3) | (col - 1); if (col < W) sw[ns++] = (r << 3) | col; }
        for (int a = 0; a < ns; a++) for (int b = a + 1; b < ns; b++)   // (the nearest first)
          if (actionsFor(decQ.b->curRow, decQ.b->curCol, CR(sw[b]), CC(sw[b]), HOLDTIGHT + 1) < actionsFor(decQ.b->curRow, decQ.b->curCol, CR(sw[a]), CC(sw[a]), HOLDTIGHT + 1)) { int32_t t = sw[a]; sw[a] = sw[b]; sw[b] = t; }
        // (each turned down says how far it got, the furthest kept: -3 the clock out, -4 the three still made, -5 judged dead, -6 lost
        // sooner than the move, -7 lost sooner than a line offered, -8 a wasted three, a chain cut short or the reserve spent)
        int far = -3;
#define RISE_NO(c) { if ((c) < far) far = (c); continue; }
        for (int i = 0; i < ns && riseBroke < 1; i++) {
          if (clockOut()) break;
          if (!riseLeft(decQ.b, sw[i], col)) RISE_NO(-4)
          // (the swap, and the move's own line after it where the move is a line: judged whole, it makes what the move makes)
          static Judge RB; Cand k; int32_t seq[MAXLINE]; int nq = 0;
          seq[nq++] = sw[i]; if (!T->hold) for (int q = 0; q < T->k.nseq && nq < MAXLINE; q++) seq[nq++] = T->k.seq[q];
          if (!candOf(&k, T->hold ? PLAY_LEVEL : PLAY_SETUP, seq, nq, -1, 0)) RISE_NO(-4)
          k.settled = T->hold ? 0 : T->settled;
          if (!judgeCand(R, &k, &RB)) RISE_NO(-5)
          if (RB.o.dead && !(T->o.dead || (!T->o.lives && diesAt(&RB) >= diesAt(T)))) RISE_NO(-5)   // (lost in its play, but no sooner than the move: near the top every line is)
          // (a hold that lives on a three the count holds a swap of ours to is no living board beside a line that breaks it up and is not
          // lost within NEAR_LOSS breaks' time: the decisions after it keep that board alive -- the owner: no wasted threes, and no loss)
          int heldOff = ours && T->hold && !RB.o.dead && (RB.o.lives || (RB.o.lostAt != NOT_ASKED && diesAt(&RB) >= NEAR_LOSS * rankSave));
          if (!heldOff && !(T->o.lives ? RB.o.lives : (RB.o.lives || (RB.o.lostAt != NOT_ASKED && diesAt(&RB) >= diesAt(T))))) RISE_NO(-6)   // (an unknown loss is never no sooner)
          if (!T->hold && (imax(0, RB.apBroke) < imax(0, T->apBroke) || RB.apChain < T->apChain || RB.apCombo < T->apCombo)) RISE_NO(-6)   // (and makes no less)
          if (soonerThanOffered(&RB, order, n)) RISE_NO(-7)
          // (the reserve is the next break's: with no garbage on the board or on its way, a three the count holds us to is not kept for it)
          if (cutsShort(&RB) || wastesThree(&RB) || (spendsReserve(&RB) && !(ours && !decF.under && !garbageComing()))) RISE_NO(-8)
          P.line = P.top = &RB; P.wait = 0; P.deferred = 0; riseBroke = 1;
        }
#undef RISE_NO
        if (riseBroke < 1) riseBroke = far;
      }
    }
  }
  clockDue = pd; clockShare = ps; }
  P.name = P.line ? P.line->k.play : R->up ? -2 : PLAY_HOLD;   // -2: the raise
  for (int i = 0; i < n; i++) if (order[i]->o.lives) P.nlive++;
  P.ncands = n; orderN = n;
  // (the opener's trigger handed on now -- its line's last swap, or a plan or trigger it begins with nothing before: the chain it fires is
  // held to from here, its first clear and fall too)
  if (P.line && P.line->k.nseq == 1 && R->rule >= 0 && theTables.r[R->rule].table == 2 && ((opLineOn && P.line->carried) || chainUp >= 2)) opFiredAt = decQ.b->clock;
  return P;
}
// THE LINE IN PROGRESS (carryOf): the line of the move played, when it has more than one swap and is a play -- not a hold or a clear. It
// keeps how it is pressed, what it was begun for (its entry, a break), and a panel of the bottom row it does not touch, by which it is
// found again once the stack has risen. A line handed to the frame loop is the line in progress too: the next decision judges what is
// left of it once the swaps the frame loop pressed of it since (carryFrom, carryPressed: the question's lineFrom, linePressed) are
// played, so a line begun is played on unless something ranks above it.
// (popping: a slab of garbage was popping on the board it was begun on -- a break the next decision finds popping is the line's own
// only when none was then)
// (ready: a break found on the board once everything lands, carried from a swap played for it -- offered, not put first: it was found
// on a board the stack is not yet)
// (made: what the line was ranked as making when it was played -- the judge's count, or the search's word for a line whose board is lost
// during it (rank.c judgeCand): the rest of such a line is read on it too, carriedCand)
enum { WHY_NONE, WHY_CHAIN, WHY_COMBO, WHY_BREAK, WHY_TWIN, WHY_FLAT, WHY_ZIP, WHY_DROP, WHY_LIVE, WHY_READY };   // (WHY_NONE: no reason -- a bug)
typedef struct { int32_t kind, a, b; } Why;
typedef struct { int32_t set, id, nrest, rest[MAXLINE], risen[MAXLINE], at[MAXLINE], settled, hasAim, broke, popping, ready, anchorRow, anchorCol, anchorId, waits, rule, prev; Aim aim; Made made; Why why; } Carry;   // (rule: the mode it was begun in; why: the reason it was begun, the log's aim=; prev: the line's swap before rest[0], named as rest is, -1 none)
static Carry theCarry;
static int carryHeld(void) { return theCarry.set; }
static int carryOpener(void) { return theCarry.set && theCarry.rule >= 0 && theCarry.rule < theTables.n && theTables.r[theCarry.rule].table == 2; }
// THE BREAK A LINE LIVES BY, NEXT: a line played that lives only by a break in reach once everything lands (its readiness) carries that
// break too, to be the line in progress once the line's own swaps are pressed -- the next decisions need not find it again
static Carry theCarryNext;
static int carriedFromReady(void) { return theCarry.ready; }
#define CARRY_WAITS 2
static int carryWaitsOut(void) { return theCarry.waits >= CARRY_WAITS; }
static int32_t carryFrom = -1, carryPressed;
static int32_t carrySkipLog[4];   // (the line in progress carried on: its swaps skipped as pressed, the carry's swaps, whether the frame loop's line is the carry's, the swaps it says it pressed -- the log's cskip=)
// THE LINE WHOSE FIRST SWAP WAS NEVER PRESSED: the frame loop drops its plan when the board is not the one it was made for, and the
// swap an answer played can go with it, unpressed. The line played is kept whole beside the line in progress, and where the next
// question says the swap never went down (carryMoveOff: native.c, the question's moveOff) the whole line is the line in progress
// -- judged on the board as it is, as any carried line: a break begun is pressed while the board still allows it.
static Carry theCarryOff;
static int32_t hostMoveOff, carryMoveOff;
// THE LINES THE FRAME LOOP MAY STILL BE PRESSING: the line in progress each of the last CARRY_HIST answers left, by its answer. An answer
// the frame loop does not take -- its swap already keyed as the line in hand's -- leaves the frame loop on an earlier answer's line, and
// the swaps it says it pressed are that line's: the line in progress is that answer's, its pressed swaps skipped
#define CARRY_HIST 8
static Carry carryHist[CARRY_HIST];
static void carryHistKeep(void) {
  if (!theCarry.set || theCarry.id < 0) return;
  for (int i = 0; i < CARRY_HIST; i++) if (carryHist[i].set && carryHist[i].id == theCarry.id) { carryHist[i] = theCarry; return; }
  for (int i = CARRY_HIST - 1; i > 0; i--) carryHist[i] = carryHist[i - 1];
  carryHist[0] = theCarry;
}
static Judged carryJ;   // (the line in progress as its own judging found it: the log's cj=)
// THE ANCHOR a line in progress is found again by: the first panel of the bottom row (its ids, row1) that no swap of the line touches,
// into theCarry -- or, where its swaps touch every one, the first panel of the bottom row: a swap moves a bottom-row panel along its row,
// never up or down, so carriedCand finds it in whatever column the line's swaps have put it. 0 with no panel in the bottom row. carryOf and
// carryReady ask it.
static int anchorInto(Carry *C, const int32_t *row1, const int32_t *seq, int n) {
  int any = 0;
  for (int c = 1; c <= W; c++) {
    if (row1[c] == NUL) continue;
    if (!any) any = c;
    int touched = 0;
    for (int i = 0; i < n; i++) if (CR(seq[i]) == 1 && (CC(seq[i]) == c || CC(seq[i]) + 1 == c)) touched = 1;
    if (!touched) { C->anchorRow = 1; C->anchorCol = c; C->anchorId = row1[c]; return 1; }
  }
  if (any) { C->anchorRow = 1; C->anchorCol = any; C->anchorId = row1[any]; return 1; }
  return 0;
}
static int anchorOf(const int32_t *row1, const int32_t *seq, int n) { return anchorInto(&theCarry, row1, seq, n); }
// (first: the line's first swap left to carry -- 1 when it is the move played, 0 when the whole line is handed on, nothing pressed now)
// (waits: the decisions in a row the line has waited for the board to settle -- carryWaitsOut)
// (WHY THE LINE PLAYED WAS NOT HANDED ON, for the log: 0 it was, 1 no line, 2 it waits, 3 nothing of it left, 4 a tier past the set-ups
// that breaks nothing, 5 no bottom-row panel to anchor it to; -1 none asked)
static int32_t carrySkip = -1;
// (THE LINE IN PROGRESS, WHERE IT BEGAN: the frame and the kind of line it was begun as -- carried on, it is played as `carry` from then on;
// the log's `from`, so a reader sees what the swap pressed now is for)
// (WHAT LAST LET THE LINE IN PROGRESS GO, for the log of a decision that found none carried (answer.c ended 16): 1-5 the decision before
// played no line to hand on (carrySkip's), 6 a hold's break in reach not anchored, 7 the mode changed, 8 a new game)
static int32_t carryClr;
// (A SAVE: the line played outlives the hold -- it lives where the hold does not, or both are lost and it is lost later. Its swaps after
// the first are what the board lives by, whatever its tier: the next decision is asked before they are pressed, often with little
// time, and without the line in progress its answer -- a hold -- takes their keys' place)
static int savesOverHold(const Judge *k) {
  const Judge *H = 0;
  for (int i = 0; i < orderN && !H; i++) if (order[i]->hold) H = order[i];
  if (!H || !k || k->hold || k->o.dead || H->o.lives) return 0;
  return k->o.lives || diesAt(k) > diesAt(H);
}
// (the line from its swap `first` on, into C: anchored, each swap named in the rows of the board it was begun on; 0 with no anchor)
static int carryInto(Carry *C, const Read *R, const Judge *k, int32_t qid, int first) {
  int32_t row1[W + 1];
  for (int c = 1; c <= W; c++) row1[c] = anchorIdAt(decQ.b, c);
  // (the anchor is a panel of the board as it is now that no swap of the line moves: each swap named in this board's rows, the rows risen
  // by its press taken off)
  int32_t root[MAXLINE], nroot = imin(k->k.nseq, MAXLINE);
  for (int i = 0; i < nroot; i++) root[i] = (CR(k->k.seq[i]) - k->o.j.risen[i]) * 8 + CC(k->k.seq[i]);
  if (!anchorInto(C, row1, root, nroot)) return 0;
  // (each swap kept in the rows of the board it was begun on: a swap the judge pressed after the stack rose is named in the rows of the
  // board it is pressed on, so the rows risen by then are taken off, and only the rows risen since the line began beyond those are put
  // back when it is carried on -- a rise foreseen is never counted twice)
  C->set = 1; C->id = qid; C->nrest = k->k.nseq - first;
  C->prev = first > 0 && first <= k->k.nseq ? (CR(k->k.seq[first - 1]) - (first - 1 < MAXLINE ? k->o.j.risen[first - 1] : 0)) * 8 + CC(k->k.seq[first - 1]) : -1;
  for (int i = first; i < k->k.nseq; i++) { int32_t up = i < MAXLINE ? k->o.j.risen[i] : 0; C->rest[i - first] = (CR(k->k.seq[i]) - up) * 8 + CC(k->k.seq[i]); C->risen[i - first] = up;
    // (and the clock each swap's walk was judged to begin on: the carried line is judged pressing it no sooner)
    C->at[i - first] = i < k->o.j.nats && i < MAXLINE ? decQ.b->clock + k->o.j.ats[i] : 0; }
  C->settled = k->settled; C->broke = k->apBroke > 0; C->popping = popLeft(decQ.b) > 0;
  C->made = (Made){ k->apCombo, k->apChain, k->apBroke, k->k.x.cells };
  if (k->aim >= 0) { C->hasAim = 1; C->aim = R->guides.aim[k->aim]; }
  C->rule = R->rule;
  return 1;
}
static void carryOf(const Read *R, const Judge *k, int32_t qid, int first) {
  pvKeep(k, first, qid);
  if (k && !k->carried && k != carryCrossJ && !k->hold) { carryBeganAt = decQ.b ? decQ.b->clock : -1; carryBeganPlay = k->k.play; }
  else if (!k) carryBeganAt = carryBeganPlay = -1;
  int32_t waits = k && k->k.play == PLAY_CARRYWAIT ? theCarry.waits + 1 : 0;
  Why keepWhy = k && k->carried ? theCarry.why : (Why){ WHY_NONE, 0, 0 };
  carrySave = k && !k->hold && ((k->carried && carrySave) || wastesThree(k));
  carryTwo = k && !k->hold && ((k->carried && carryTwo) || shortChain(k));
  memset(&theCarry, 0, sizeof theCarry);
  theCarry.why = keepWhy;
  theCarry.waits = waits; carriedSunk = -1;
  // (a line that breaks garbage is carried whatever its tier: under garbage while the break waits, a breaking line ranks in the last
  // tier, and its swaps after the first are the break it was chosen for)
  carrySkip = !k ? 1 : (k->wait && k->k.play != PLAY_CARRYWAIT) ? 2 : k->k.nseq < first + 1 ? 3 : (k->t.tier > 4 && !(k->apBroke > 0) && !savesOverHold(k)) ? 4 : 0;
  // (the whole line kept, its first swap too, for the answer whose swap is played now: the same lines the line in progress keeps)
  memset(&theCarryOff, 0, sizeof theCarryOff);
  if (first == 1 && k && !k->hold && k->k.nseq >= 1 && !(k->wait && k->k.play != PLAY_CARRYWAIT) && !(k->t.tier > 4 && !(k->apBroke > 0) && !savesOverHold(k))) {
    theCarryOff.why = keepWhy;
    if (!carryInto(&theCarryOff, R, k, qid, 0)) memset(&theCarryOff, 0, sizeof theCarryOff);
  }
  if (carrySkip) { carryClr = carrySkip; return; }
  if (!carryInto(&theCarry, R, k, qid, first)) { carrySkip = 5; carryClr = 5; return; }
  carriedSunk = lineWalk(k);
  carriedTold = toldNow(); carriedLostAbs = k->o.lives ? -2 : (k->o.lostAt == NOT_ASKED || k->o.lostAt == FOREVER) ? -1 : (int64_t)decQ.b->clock + k->o.lostAt;
}
static int32_t carryRule(void) { return theCarry.rule; }
// THE BREAK A HOLD WAITS FOR is the line in progress too: a hold chosen because a break is in reach once everything lands is a promise
// of that break, kept by carrying it -- anchored to a bottom-row panel of the board it was found on -- so the next decision plays it on
// as soon as it lives. A swap played for the break it leaves in reach once everything lands (one swap: nothing of it handed on) is the
// same promise.
static void carryNextOf(const Judge *L) {
  memset(&theCarryNext, 0, sizeof theCarryNext);
  const Judged *j = L ? &L->o.j : 0;
  if (!j || L->hold || L->o.ready != 1 || j->readyN < 1 || !theCarry.set) return;
  if (!anchorInto(&theCarryNext, j->readyRow1, j->readyLine, j->readyN)) return;
  theCarryNext.set = 1; theCarryNext.id = -1; theCarryNext.nrest = j->readyN;
  for (int i = 0; i < j->readyN; i++) { theCarryNext.rest[i] = j->readyLine[i]; theCarryNext.at[i] = 0; }   // (found on the board once it lands: no frame judged)
  theCarryNext.settled = 0; theCarryNext.broke = 1; theCarryNext.ready = 1; theCarryNext.made = (Made){ 0, 0, 1, 0 };
}
static void carryReady(const Judge *H, int32_t qid) {
  const Judged *j = &H->o.j;
  if ((!H->hold && H->k.nseq != 1) || H->o.ready != 1 || j->readyN < 1) return;
  memset(&theCarry, 0, sizeof theCarry);
  if (!anchorOf(j->readyRow1, j->readyLine, j->readyN)) { carryClr = 6; return; }
  theCarry.set = 1; theCarry.id = qid; theCarry.nrest = j->readyN;
  for (int i = 0; i < j->readyN; i++) theCarry.rest[i] = j->readyLine[i];
  theCarry.settled = 0; theCarry.broke = 1; theCarry.popping = popLeft(decQ.b) > 0; theCarry.ready = !H->hold; theCarry.made = (Made){ 0, 0, 1, 0 };
}
// THE READINESS BESIDE THE DECISION (search/break.c readyJob): the boards the order will ask readiness of handed to the workers,
// worst-ranked first -- the decision asks them best-ranked first -- each searched by whichever thread begins it first. They search on
// past the decision, until the next one takes the pool back (readyStop): a break found then is kept for the decisions after. The
// decision itself runs as it would with no workers.
static Ctx *jobCtx;   // (the phase's own: the jobs make nodes only on their threads' contexts)
static void readySpread(int n) {
  if (pool.nworkers <= 0 || !readyPendN) return;   // (whatever the searches' share: the workers search on past the decision)
  uint8_t queued[READYPEND] = { 0 };
  int nj = 0;
  for (int i = n - 1; i >= 0 && nj < READYPEND; i--) {
    const Judge *J = order[i];
    int32_t p = J->o.j.readyPend - 1;
    if (!READY_ASKS(J) || p < 0 || p >= readyPendN || queued[p] || readyPend[p].gen != readyPendGen || readyPend[p].state != PEND_WAITING) continue;
    queued[p] = 1; readyJobs[nj++] = p;
  }
  if (!nj) return;
  if (!jobCtx) jobCtx = ctxOf(0);
  readyJobWork = clockWork; readyJobEnd = 0;   // (no share: each searched whole, unless the next decision comes first)
  __atomic_store_n(&jobStop, 0, __ATOMIC_SEQ_CST);
  startJobs(jobCtx, readyJob, nj);
}
static void readyStop(void) {
  if (!poolBusy) return;
  __atomic_store_n(&jobStop, 1, __ATOMIC_SEQ_CST);
  jobsDone(jobCtx);
}
// THE INTENTIONS (plans/gambit-infra.md A, F): besides the line in progress, the best lines a decision ranked that make something -- a
// clear, a chain, a combo, a break -- each kept with a bottom-row panel it does not touch (found again by it once the stack has risen,
// as the line in progress is) and what it made; the next decision offers each as it is, judged on the engine like every line, so what
// one decision found the next need not search for again. A kept line that no longer makes something is let go.
typedef struct { int32_t set, play, nseq, seq[MAXLINE], settled, anchorRow, anchorCol, anchorId; } Intent;
static Intent theIntents[NINTENT];
static int32_t keptOffered, keptPlayed, routeOffered, routePlayed;   // (the log's, this decision)
static int clearsSomething(const Judge *J) { return !J->hold && (J->apCombo > 0 || J->apChain > 0 || J->apBroke > 0); }
static int anchorFor(const int32_t *row1, const int32_t *seq, int n, int32_t *row, int32_t *col, int32_t *id) {
  for (int c = 1; c <= W; c++) {
    if (row1[c] == NUL) continue;
    int touched = 0;
    for (int i = 0; i < n; i++) if (CR(seq[i]) == 1 && (CC(seq[i]) == c || CC(seq[i]) + 1 == c)) touched = 1;
    if (!touched) { *row = 1; *col = c; *id = row1[c]; return 1; }
  }
  return 0;
}
static void keepIntents(int n, const Judge *played) {
  memset(theIntents, 0, sizeof theIntents);
  int32_t row1[W + 1];
  for (int c = 1; c <= W; c++) row1[c] = anchorIdAt(decQ.b, c);
  for (int i = 0, k = 0; i < n && k < NINTENT; i++) {
    const Judge *J = order[i];
    if (J == played || J->wait || J->o.dead || !clearsSomething(J) || J->k.nseq < 1) continue;
    Intent *I = &theIntents[k];
    if (!anchorFor(row1, J->k.seq, J->k.nseq, &I->anchorRow, &I->anchorCol, &I->anchorId)) continue;
    I->set = 1; I->play = J->k.play; I->nseq = J->k.nseq; I->settled = J->settled;
    for (int q = 0; q < J->k.nseq; q++) I->seq[q] = J->k.seq[q];
    k++;
  }
}
// (a line judged already this decision -- the same swaps, pressed the same way -- is the same answer: never judged twice)
static int judgedHas(int n, const Cand *k) {
  int st = k->settled >= 0 ? k->settled : settledPlay(k->play);
  for (int i = 0; i < n; i++) {
    const Judge *J = order[i];
    if (!J->hold && J->settled == st && J->k.nseq == k->nseq && !memcmp(J->k.seq, k->seq, sizeof k->seq[0] * k->nseq)) return 1;
  }
  return 0;
}
static int keptJudged(const Read *R, int n) {
  keptOffered = 0;
  for (int i = 0; i < NINTENT && !clockOut(); i++) {
    const Intent *I = &theIntents[i];
    if (!I->set) continue;
    // (a line taken from a chain falling or a slab popping is timed to it: the board a decision later is not the one it was found on)
    if (I->play == PLAY_EXTEND || I->play == PLAY_LINEUP) continue;
    int dr = NOT_ASKED;
    for (int r = 0; r < decQ.b->nrows && dr == NOT_ASKED; r++) if (decQ.b->p[r][I->anchorCol].f[ID] == I->anchorId) dr = r - I->anchorRow;
    if (dr == NOT_ASKED) continue;
    int32_t seq[MAXLINE];
    for (int q = 0; q < I->nseq; q++) seq[q] = (CR(I->seq[q]) + dr) * 8 + CC(I->seq[q]);
    Cand k;
    if (!candOf(&k, I->play, seq, I->nseq, -1, 0)) continue;
    k.settled = I->settled; k.kept = 1;
    if (judgedHas(n, &k)) continue;
    keptOffered++;
    if (judgeWalked(R, &k, &theJudged[n]) && clearsSomething(&theJudged[n])) { order[n] = &theJudged[n]; n++; }
  }
  return n;
}
// THE ROUTE (plans/gambit-infra.md B): of the lines ranked so far, the best that make something and are pressed settled, two at a time
// on columns apart -- one's clears cannot move the panels the other swaps -- made one line, pressed in the order the cursor reaches its
// swaps soonest (rank.c judgeWalked), judged whole on the engine and ranked with the rest: one walk that does both. And the same two
// pressed at once, the second while the first still clears (two ideas fired together): both attacks out in the time of one, where the
// engine says the second swap is still there to press.
#define ROUTE_TOP 4
static int routeCols(const Judge *J) { int m = 0; for (int q = 0; q < J->k.nseq; q++) m |= 3 << CC(J->k.seq[q]); return m; }
static int routeJudged(const Read *R, int n) {
  routeOffered = 0;
  const Judge *top[ROUTE_TOP]; int nt = 0;
  for (int i = 0; i < n && nt < ROUTE_TOP; i++) {
    const Judge *J = order[i];
    if (J->wait || J->o.dead || !clearsSomething(J) || !J->settled || J->k.route || J->k.play == PLAY_EXTEND || J->k.play == PLAY_LINEUP) continue;
    top[nt++] = J;
  }
  for (int a = 0; a < nt && routeOffered < NROUTE && !clockOut(); a++)
    for (int b = a + 1; b < nt && routeOffered < NROUTE && !clockOut(); b++) {
      const Judge *A = top[a], *B = top[b];
      if ((routeCols(A) & routeCols(B)) || A->k.nseq + B->k.nseq > MAXLINE) continue;
      int32_t seq[MAXLINE], m = 0;
      for (int q = 0; q < A->k.nseq; q++) seq[m++] = A->k.seq[q];
      for (int q = 0; q < B->k.nseq; q++) seq[m++] = B->k.seq[q];
      Cand k;
      if (!candOf(&k, A->k.play, seq, m, -1, 0)) continue;
      k.settled = 1; k.route = 1;
      if (!judgedHas(n, &k)) { routeOffered++; if (judgeWalked(R, &k, &theJudged[n])) { order[n] = &theJudged[n]; n++; } }
      if (routeOffered >= NROUTE || clockOut()) break;
      k.settled = 0; k.pair = 1;
      if (!judgedHas(n, &k)) { routeOffered++; if (judgeWalked(R, &k, &theJudged[n])) { order[n] = &theJudged[n]; n++; } }
    }
  return n;
}
// CARRIED ON: the rest of the line in progress, found again on this board by its bottom-row panel and
// played on as it is pressed, while every step is legal and it still makes what it was begun for. wait: its next step must wait for
// the board to settle.
// (why the line in progress was not carried on, for the log: 0 carried or none, 1 its anchor panel gone, 2 a step no longer there to
// press, 3 it no longer breaks and its swaps pressed did not, 4 it no longer makes what it was begun for)
static int carryDrop;
static int32_t carryLandWait;   // (lines in progress whose last swap waits for the block on its way to land, breaking more: the log's cland=)
static int32_t carryLastWait;   // (the last swap of a break kept waiting where its walk cannot begin within a reaction: the log's clast=)
static int32_t carryHeldWait;   // (lines in progress the board held at their next pair, kept waiting for it this decision: the log's cwait=)
static int32_t carrySoonest;   // (lines in progress begun for a break, judged again pressed as soon as they can be: the log's csoon=)
static int carryLate;   // (the line in progress dropped only because the clock stopped its judging: answer.c gives no answer then)
// (and for the log, the line dropped: the steps it had left, and for 2 how the judge ended it -- cut at, the steps it pressed)
static int32_t carryDropN, carryDropRest[MAXLINE], carryDropDead, carryDropCut, carryDropWhy, carryDropNats;
// (WHY NO LINE IN PROGRESS WAS OFFERED, for the frame loop's count of what ended its line -- answer.c ended: 0 one was; 16 none was
// carried by the last answer; 17 the frame loop asked on another line than the one carried; 18 every swap of it pressed; 19 the judge
// gave no judgement of it; 20 it wastes a three the save did not confirm; 21 the mode's list asks nothing)
// THE PLAN'S BOARD CHECKED (the log's pv=): the board the decision that played the line in progress was asked on, the swaps of it
// pressed since pressed on it as soon as the board lets them, run on to this frame -- against the board as it is: pv=same, or the first
// thing that differs
static Board *pvBoard; static Question pvQ; static int32_t pvSeq[MAXLINE], pvN, pvFirst;
static void pvKeep(const Judge *k, int first, int32_t qid) {
  // (a hold or a wait keeps the line before it: nothing is pressed, and the board it foresaw is checked on)
  if (!k || k->hold || !decQ.b) return;
  pvSet = 0; pvId = qid; pvNew = 1;
  if (!pvBoard) pvBoard = nb_new();
  if (!pvBoard) return;
  cloneBoard(pvBoard, decQ.b); pvQ = decQ; pvQ.b = pvBoard; pvN = imin(k->k.nseq, MAXLINE); for (int i = 0; i < pvN; i++) pvSeq[i] = k->k.seq[i]; pvFirst = first; pvSet = 1;
}
#define PV_UNSEEN_ROWS 70   // (unseenRows' place in pa.c HEAD, unseenBreaks after it)
static void pvCheckIn(int32_t skip) {
  pvKind = 0;
  int32_t pressed = pvFirst + skip;
  if (!pvSet || pressed <= 0 || pressed > pvN) return;
  Question q = pvQ;
  static Ctx *pvCtx; Ctx *x = pvCtx = ctxOf(pvCtx);   // (its own nodes: the judge's are read on after it)
  int n = rootOf(x, &q);
  for (int i = 0; n >= 0 && i < pressed; i++) {
    int from, out = pressWalk(x, n, MK_SWAP, CR(pvSeq[i]), CC(pvSeq[i]), stepTapped, &from);
    n = liveNode(x, out) ? out : -1;
  }
  if (n < 0 || !liveNode(x, n)) { pvKind = 2; return; }
  int t = decQ.b->clock - pvBoard->clock - NODE(x, n)->t;
  if (t < 0) { pvKind = 3; pvV[0] = -t; return; }
  if (t > 0) n = step(x, n, MK_LONG, 0, 0, t);
  const Board *p = liveNode(x, n) ? ensureBoard(x, n) : 0, *b = decQ.b;
  if (!p) { pvKind = 4; return; }
#define PV(k, a, bb) do { pvKind = (k); pvV[0] = (a); pvV[1] = (bb); return; } while (0)
  if (p->clock != b->clock) PV(5, p->clock, b->clock);
  if (p->nrows != b->nrows) PV(6, p->nrows, b->nrows);
  if (p->riseTimer != b->riseTimer) PV(11, (int32_t)(p->riseTimer * 1000), (int32_t)(b->riseTimer * 1000));
#undef PV
  // (every field of the stack's head, as the host loads it -- pa.c HEAD: 10 its index there, riseTimer first -- but the count of rows
  // and breaks dealt unseen, which the host does not keep)
  { int hi = 1;
#define PVH(f, lua) if ((double)p->f != (double)b->f && hi != PV_UNSEEN_ROWS && hi != PV_UNSEEN_ROWS + 1) { pvKind = 10; pvV[0] = hi; pvV[1] = (int32_t)p->f; pvV[2] = (int32_t)b->f; return; } hi++;
    HEAD(PVH)
#undef PVH
  }
  // (and every field of every panel, the row coming up included -- 9: row, column, field, foreseen, real)
  for (int r = 0; r < p->nrows; r++) for (int c = 1; c <= W; c++) for (int f = 0; f < NF; f++) {
    if (f == COLOR && p->p[r][c].f[COLOR] >= 30) continue;
    if (p->p[r][c].f[f] != b->p[r][c].f[f]) { pvKind = 9; pvV[0] = r; pvV[1] = c; pvV[2] = f; pvV[3] = p->p[r][c].f[f]; pvV[4] = b->p[r][c].f[f]; return; }
  }
  pvKind = 1;
}
// (a log's check, never the decision's: run whatever the clock says, and its work not charged to the decision)
static void pvCheck(int32_t skip) {
  int64_t w0 = clockWork;
  __atomic_store_n(&clockIgnore, 1, __ATOMIC_RELAXED);
  pvCheckIn(skip);
  __atomic_store_n(&clockIgnore, 0, __ATOMIC_RELAXED);
  clockWork = w0;
}
static int carriedCand(const Read *R, Cand *k, int *wait) {
  Carry *C = &theCarry;
  *wait = 0; carryDrop = 0; carryLate = 0; carryAsAny = 0; carryHeldWait = 0; carryLastWait = 0; carryLandWait = 0; carrySoonest = 0;
  if (carryMoveOff && theCarryOff.set && theCarryOff.id == carryFrom) {
    *C = theCarryOff; memset(&theCarryOff, 0, sizeof theCarryOff); memset(&theCarryNext, 0, sizeof theCarryNext); carriedSunk = -1; carryPressed = 0;
  }
  carryHistUsed = 0;
  if (C->set && C->id != carryFrom) for (int i = 0; i < CARRY_HIST; i++) if (carryHist[i].set && carryHist[i].id == carryFrom) { *C = carryHist[i]; carryHistUsed = 1; break; }
  // (THE LINE THE FRAME LOOP PRESSES ON: committed to the line in progress for its three's payoff, the frame loop passes over a hold that
  // put it down -- the next decision finds it again, by the line the frame loop says it is on, and judges the board it is pressed on.
  // Headless fill 28 at 900, combo_storm 2, 1361-1407: four holds judged on a board without the lineup's last three swaps, all pressed)
  if (!C->set && carryCommitted && carryFrom >= 0) for (int i = 0; i < CARRY_HIST; i++) if (carryHist[i].set && carryHist[i].id == carryFrom) { *C = carryHist[i]; carryHistUsed = 2; break; }
  carryNone = !C->set ? 16 : C->id != carryFrom ? 17 : 0;
  int skip = C->id == carryFrom ? carryPressed : 0;
  carrySkipLog[0] = skip; carrySkipLog[1] = C->set ? C->nrest : -1; carrySkipLog[2] = C->id == carryFrom; carrySkipLog[3] = carryPressed;
  if (C->set && C->nrest <= skip && theCarryNext.set) {
    // (the line's own swaps all pressed: the break it lived by is the line in progress now, popping or not as the board is now)
    *C = theCarryNext; memset(&theCarryNext, 0, sizeof theCarryNext); carriedSunk = -1; C->popping = popLeft(decQ.b) > 0; skip = 0;
  }
  if (C->set && C->nrest <= skip) carryNone = 18;
  if (!C->set || C->nrest <= skip) return 0;
  int dr = NOT_ASKED;
  // (from the row not yet risen: the board a waited-for break was found on may have risen past this one; in every column, its own first)
  for (int r = 0; r < decQ.b->nrows && dr == NOT_ASKED; r++) if (decQ.b->p[r][C->anchorCol].f[ID] == C->anchorId) dr = r - C->anchorRow;
  for (int r = 0; r < decQ.b->nrows && dr == NOT_ASKED; r++) for (int c = 1; c <= W && dr == NOT_ASKED; c++) if (decQ.b->p[r][c].f[ID] == C->anchorId) dr = r - C->anchorRow;
  if (dr == NOT_ASKED) { carryDrop = 1; return 0; }
  // (THE SWAP ALREADY MADE: the line's next swap is the pair swapped last, at its cell -- pressed by the frame loop after the question
  // the line was handed on from was posted, and not pressed again (front.c staleBack: its other keys go on, on the board with the swap
  // made) -- taken as pressed, never judged as a swap back: headless fill 28 of 37419d03's endless games, 124 of the 141 lines in
  // progress dropped as swaps back were dropped for the pair swapped last, none of their swaps counted pressed)
  // (but never a swap of the pair the line's swap before it swapped, at the same cell: the line swaps that pair twice, and the pair
  // swapped last is its first swap of it -- headless fill 28 at 900, combo_storm 3, 18883: 4,1;5,1;5,1 breaking 32, its second 5,1
  // taken as made and the line ended a swap short of its break)
  carryStale = 0;
  while (skip < C->nrest && swappedBack(CR(C->rest[skip]) + dr, CC(C->rest[skip])) && C->rest[skip] != (skip > 0 ? C->rest[skip - 1] : C->prev)) { skip++; carryStale++; }
  if (C->nrest <= skip) { carryNone = 18; return 0; }
  int32_t rest[MAXLINE], nrest = C->nrest - skip;
  // (each swap named on the board as it is now: the rows risen since; the judge presses it where its panels have risen to by the frame
  // it is pressed -- rooted -- and the line is handed on named so, the rows the stack rose while it was pressed put back)
  for (int i = 0; i < nrest; i++) rest[i] = (CR(C->rest[skip + i]) + dr) * 8 + CC(C->rest[skip + i]);
  // (judged as every line is -- one replayer, what the line makes counted one way -- each step settled when the line was begun so; a
  // settled line waits while the board still moves)
  // (a settled line's next step is pressed on the board settled from the step before, as it was judged: on a board still moving the
  // step is judged once it has settled -- waitTo -- not cut for a walk that cannot begin within a reaction; and a break the readiness
  // found, on the board once everything lands, is pressed on that board: on one still moving it waits as a settled line does)
  int moving = (C->settled || C->ready) && (hasActivePanels(decQ.b) || decQ.b->swappingCount > 0);
  JudgeOpts jo = { C->settled, decQ.tight, NOT_ASKED, 0, 0, -1, 0, 0, 0, moving ? 1 : 0, 0, 1 };
  // (each swap's walk begun no sooner than it was judged to begin: the line in progress played in the frames it was judged in)
  int32_t notBefore[MAXLINE]; for (int i = 0; i < nrest; i++) notBefore[i] = C->at[skip + i];
  jo.notBefore = notBefore; jo.nNotBefore = nrest;
  jo.winWait = C->broke > 0;   // (a break begun waits for the window: judge.c)
  jo.inProgress = 1;   // (its threes' payoff timed from each three: judge.c inProgress)
  carryNBn = imin(nrest, 64); for (int i = 0; i < carryNBn; i++) carryNB[i] = notBefore[i];   // (and the line's ranking judged so: rank.c judgeCand)
  carryWaitAt = -1;
  Judged j;
  judge(&decQ, rest, nrest, &jo, &j);
  // (NEVER LET GO FOR THE CLOCK: a judging of it the clock stopped before it pressed every swap is no reading of the line -- its swaps
  // are on the board. It is judged again whatever the clock says, and so is every judging of it after: one line of a few swaps.
  // Headless fill 28 at 900, factory 7, 1921: the searches took the decision's time, the break of 18 in progress was judged with
  // none of its last swap pressed and let go, the board lost at 2067)
  if (j.late && !j.dead && j.nats < nrest && !carryFree) {
    carryFree = 1; __atomic_store_n(&clockIgnore, 1, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 1, __ATOMIC_RELAXED);
    judge(&decQ, rest, nrest, &jo, &j);
  }
  // (THE WINDOW SHORT AT A LATER SWAP: the judge pressed the line's next swaps and cut it where a walk is over what the input window
  // holds then (judge.c cutWhy 1) -- the swaps before the cut are still the line's, pressable as they were judged, and what they make
  // was begun for with the swaps already on the board. The line in progress is those swaps, judged as its own line and ranked on what
  // they make; the swaps past the cut are let go, as the frame loop drops them (front.c follow))
  if (!j.dead && j.cutWhy == 1 && j.cut > 0 && j.cut < nrest) {
    carryShort = nrest - j.cut; nrest = j.cut; jo.nNotBefore = nrest; carryNBn = imin(nrest, 64);
    judge(&decQ, rest, nrest, &jo, &j);
  }
  // (A BREAK IN PROGRESS PRESSED AS SOON AS IT CAN BE: a line begun for a break whose rest, pressed in the frames it was judged in, breaks
  // nothing -- a swap of it pressed later than judged moves the frames the next swaps break in, sooner as often as later -- is judged
  // again with each swap pressed as soon as it can be; where that breaks garbage, that is the line in progress, its frames these)
  if (C->broke > 0 && !(!j.dead && j.nats == nrest && j.made.broke > 0)) {
    int32_t none[MAXLINE] = { 0 };
    JudgeOpts js = jo; js.notBefore = none; Judged k;
    judge(&decQ, rest, nrest, &js, &k);
    if (!k.dead && k.nats == nrest && k.made.broke > 0) {
      j = k; for (int i = 0; i < nrest; i++) notBefore[i] = 0;
      for (int i = 0; i < carryNBn; i++) carryNB[i] = 0;
      carrySoonest++;
    }
  }
  // (A LINE IN PROGRESS WHOSE NEXT PAIR THE BOARD HOLDS -- a fall or a clear of the board's own, past the press's wait (core/nodes.h
  // PRESS_WAIT) -- waits for the board as a settled line does, judged on the board settled and offered as carry_wait, ranked as any
  // line: dropped, it is a line begun and abandoned for a few frames -- the goal: a line begun is pressed to its end unless survival
  // needs another. Run 16310: 203 of 328 lines in progress dropped at a step, cut at their next swap on a board still moving)
  if (!j.dead && j.nats < nrest && j.nats == 0 && j.cutWhy == 2 && !moving && (hasActivePanels(decQ.b) || decQ.b->swappingCount > 0)) {
    JudgeOpts jw = jo; jw.waitTo = 1; Judged jl;
    judge(&decQ, rest, nrest, &jw, &jl);
    if (!(!jl.dead && jl.nats < nrest)) { j = jl; jo = jw; moving = 1; carryHeldWait++; }
  }
  // (AND ONE WHOSE LATER PAIR ITS OWN SWAPS HOLD: a swap of the line clears, and the next swap's pair is in that clear or falling after
  // it -- the line waits there for the board to settle, as the judge's break waited for does (rank.c judgeCand), its swaps before it
  // pressed as judged; dropped, its break is lost to a line found on a board the swaps pressed have changed)
  else if (!j.dead && j.nats < nrest && j.nats > 0 && j.cut == j.nats && j.cutWhy == 2 && !moving) {
    JudgeOpts jw = jo; jw.waitTo = 1; jw.waitAt = j.cut; Judged jl;
    judge(&decQ, rest, nrest, &jw, &jl);
    if (!jl.dead && jl.nats == nrest) { carryWaitAt = j.cut; j = jl; jo = jw; carryHeldWait++; }   // (the wait handed on: outcome.c carryWaitAt)
  }
  // (AND THE LAST SWAP OF A BREAK WHOSE WALK CANNOT BEGIN WITHIN A REACTION: the judge cuts a line's first swap there (judge.c cutWhy 3) --
  // the frame loop does not press it yet -- and a line in progress with one swap left was dropped at it, its break with it. A line begun
  // for a break, one swap from its end, waits for the board as the lines above do, where pressed on the board settled it breaks garbage:
  // offered as carry_wait and ranked as any line. Run 29886 fill factory 8, 8146: a break of eighteen in six swaps, five pressed, the
  // last beside the cursor with two of the window left, cut at its walk and dropped; no break again, the board lost at 8242. The log's
  // clast=)
  else if (!j.dead && nrest == 1 && j.nats == 0 && j.cutWhy == 3 && !moving && C->broke > 0) {
    JudgeOpts jw = jo; jw.waitTo = 1; Judged jl;
    judge(&decQ, rest, nrest, &jw, &jl);
    if (!jl.dead && jl.nats == nrest && jl.made.broke > 0) { j = jl; jo = jw; moving = 1; carryHeldWait++; carryLastWait = 1; }
  }
  // (A BREAK PRESSED ONCE THE BLOCK HAS LANDED -- the owner: breaking sooner is better, but wait till everything lands: under garbage, a
  // line in progress that breaks, with a block on its way landing after its last swap would be pressed, is judged too with that swap
  // pressed no sooner than the block has landed; where it then breaks more garbage, its last swap waits for the landing -- the block
  // landed on the slab comes off with it)
  if (!j.dead && !moving && decF.under && nrest > 0 && j.nats == nrest && j.made.broke > 0) {
    int32_t land = NOT_ASKED;
    for (int a = 0; a < decQ.narr; a++) if (decQ.arr[a].at > 0 && (land == NOT_ASKED || decQ.arr[a].at < land)) land = decQ.arr[a].at;
    if (land != NOT_ASKED && land > j.ats[nrest - 1]) {
      int32_t nbl[MAXLINE]; for (int i = 0; i < nrest; i++) nbl[i] = notBefore[i];
      nbl[nrest - 1] = decQ.b->clock + land + 1;
      JudgeOpts jl = jo; jl.notBefore = nbl; Judged kl;
      judge(&decQ, rest, nrest, &jl, &kl);
      if (!kl.dead && kl.nats == nrest && kl.made.broke > j.made.broke) {
        j = kl; jo = jl; notBefore[nrest - 1] = nbl[nrest - 1]; jo.notBefore = notBefore;
        if (nrest - 1 < 64) carryNB[nrest - 1] = nbl[nrest - 1];
        carryLandWait++;
      }
    }
  }
  for (int i = 0; i < j.nats && i < nrest; i++) rest[i] = (CR(rest[i]) + j.risen[i]) * 8 + CC(rest[i]);
  carryJ = j;
  if (carryFree) { __atomic_store_n(&clockIgnore, 0, __ATOMIC_RELAXED); __atomic_store_n(&stepSolo, 0, __ATOMIC_RELAXED); }
  carryDropN = nrest; for (int i = 0; i < nrest; i++) carryDropRest[i] = rest[i];
  // (a step no longer legal: the judge pressed fewer than the line has. A line the board is lost on is offered all the same -- judged
  // lost, as any line is, and ranked by its loss: where every line is lost, the line in progress may be lost latest)
  if (!j.dead && j.nats < nrest) { carryDrop = 2; carryLate = j.late || clockOut(); carryDropDead = -1; carryDropCut = j.cut; carryDropWhy = j.cutWhy; carryDropNats = j.nats; return 0; }
  *wait = moving;
  // (the chain as the game counts it -- one already falling is the line's, begun by its first swap -- as the list's check counts it)
  // (A REST THE BOARD IS LOST DURING is read on what the line was played as making, as the rank reads a line the judge could not play
  // out on the search's word (rank.c judgeCand). The judge and the rank then say of this line what they said when it was begun; the
  // next judging ranks it by its loss, as any line lost)
  // (but not for a line that has waited out (carryWaitsOut): nothing of it is pressed while it waits, and read on the search's word it
  // would be the break first every decision it waits. It is read on the judge's count, which counts the step the board is lost in up
  // to the frame before (judge.c): a break made and the board lost in the settle after it is a break made, and the line is carried on)
  Made x = j.dead && !(moving && carryWaitsOut()) ? C->made : (Made){ j.made.combo, imax(j.made.chain, j.chainAll), j.made.broke, 0 };
  int32_t done = j.done, fire = j.fire, nats = j.nats, ats[MAXLINE];
  for (int i = 0; i < nats; i++) ats[i] = j.ats[i];
  // (a line begun for a break whose swaps pressed so far made it -- the slab popping now, none when it was begun -- is carried on for
  // what the rest of it makes: the rest is what the line was judged to live by)
  // (and where its rest no longer breaks, it is no longer the line in progress -- but its rest is still a line on the board: offered as
  // any line, ranked on what it makes and how long its board stands (carryNone 38), as a line begun in another mode is)
  // (but not a line owing its three whose rest still pays it -- a chain of two or a combo of four, front.c FOLLOW_FOR: put down, the three
  // is wasted -- the owner: zero wasted threes; it stays the line in progress, the three owed carried through, rank.c THE THREE OWED)
  if (C->broke && !(x.broke > 0) && !(!C->popping && popLeft(decQ.b) > 0) && !(threeOwed && (x.chain >= 2 || x.combo >= 4))) carryAsAny = 1;
  // (the rest no longer meeting the entry it was begun for -- the swaps pressed so far made part of it -- it is carried on for no entry,
  // ranked as the line in progress is: rank.c 1a)
  int aimGone = C->hasAim && !meets(&C->aim, x);
  if (aimGone) carryDrop = 5;
  int aim = -1;
  if (C->hasAim && !aimGone) for (int i = 0; i < R->guides.n && aim < 0; i++) if (!memcmp(&R->guides.aim[i], &C->aim, sizeof(Aim))) aim = i;
  if (!candOf(k, *wait ? PLAY_CARRYWAIT : PLAY_CARRY, rest, nrest, aim, 0)) return 0;
  k->settled = C->settled;
  k->x.combo = x.combo; k->x.chain = x.chain; k->x.broke = x.broke; k->x.cells = x.cells; k->xDone = done; k->xFire = fire;
  k->xNats = nats; for (int i = 0; i < nats; i++) k->xAts[i] = ats[i];
  return 1;
}
// WHY THE MOVE PLAYED (the log's aim=, every decision that presses a swap -- the owner: no move without its reason): what the line makes,
// or for a move that shapes the stack the shape it leaves, or what the board it leaves fires one swap on, or the combo a set-up sorts;
// none of them is a move made for nothing -- a bug, logged as such
static int32_t bumpOf(const Board *b) {
  int32_t hg[W + 2] = { 0 }, bump = 0;
  for (int c = 1; c <= W; c++) for (int r = 1; r < b->nrows; r++) if (b->p[r][c].f[COLOR] > 0 || b->p[r][c].f[ISGARBAGE]) hg[c] = r;
  for (int c = 1; c < W; c++) bump += iabs(hg[c] - hg[c + 1]);
  return bump;
}
static Ctx *whyCtx;
#define WHY_TRIES 6   // (the lines after the one chosen asked for a reason, where it has none)
static int32_t noReason, nrKey, nrLost[2];
static int32_t ckKey, ckLost[2];   // (the line in progress played over a later loss: the key and the two losses -- answer.c, the log's ck=)
static Why whyPlayed;   // (the reason of the move played, measured when it was chosen: the log's aim=)   // (the log's: 1 the line chosen had no reason and the next with one was played, 2 none had one and the hold was)
static Why moveWhy(const Judge *L) {
  Why w = { WHY_NONE, 0, 0 };
  if (!L || L->hold || L->k.nseq < 1) return w;
  int play = L->k.play;
  // (what it makes, the line itself)
  int shapes = play == PLAY_LEVEL || play == PLAY_ZIP || play == PLAY_SURVIVE || play == PLAY_READY || play == PLAY_TOWARD;
  if (!shapes || L->apBroke > 0) {
    // (a line that breaks garbage with a chain of two is for the break: the 2x is what the dig makes, never its goal)
    if (L->apBroke > 0 && L->apChain <= 2) { w.kind = WHY_BREAK; w.a = L->apBroke; return w; }
    if (L->apChain >= 2) { w.kind = WHY_CHAIN; w.a = L->apChain; return w; }
    if (L->apBroke > 0) { w.kind = WHY_BREAK; w.a = L->apBroke; return w; }
    if (L->apCombo >= 3 && !shapes) { w.kind = WHY_COMBO; w.a = L->apCombo; return w; }
  }
  if (L->k.drop) { w.kind = WHY_DROP; return w; }
  // (the board it leaves: every swap played, settled -- after the decision, outside its clock)
  __atomic_store_n(&clockIgnore, 1, __ATOMIC_RELAXED);
  Ctx *x = whyCtx = ctxOf(whyCtx);
  int nd = rootOf(x, &decQ), n0 = nd;
  for (int q = 0; q < L->k.nseq && liveNode(x, nd); q++) { int o = step(x, nd, MK_SETTLE, CR(L->k.seq[q]), CC(L->k.seq[q]), 0); if (!liveNode(x, o)) break; nd = o; }
  const Board *eb = liveNode(x, nd) ? ensureBoard(x, nd) : 0;
  if (eb && play == PLAY_LEVEL) { w.kind = WHY_FLAT; w.a = bumpOf(decQ.b); w.b = bumpOf(eb); }
  else if (eb && play == PLAY_ZIP) { w.kind = WHY_ZIP; w.a = spreadOf(decQ.b); w.b = spreadOf(eb); }
  else if (play == PLAY_READY || play == PLAY_TOWARD) { w.kind = WHY_READY; w.a = L->k.readyGain > 0 ? L->k.readyGain : 1; }
  else if (play == PLAY_SURVIVE) {
    const Judge *H = 0; for (int i = 0; i < orderN && !H; i++) if (order[i]->hold) H = order[i];
    w.kind = WHY_LIVE; w.a = H && !H->o.lives && !L->o.lives ? (int32_t)(diesAt(L) - diesAt(H)) : 0;
    w.b = H && !H->o.lives && L->o.lives ? 1 : !H || H->o.lives || w.a <= 0 ? 2 : 0;   // (1 it lives where the hold does not, 2 it gains nothing on the hold: the log's)
    // (a survive line that gains nothing on the hold has no reason: its swaps are inputs for nothing -- r1335, 15 such lines played, 9
    // swaps that came to nothing, one of them a ten-row walk at 3195)
    if (H && w.b == 2) w.kind = WHY_NONE;
  }
  if (w.kind == WHY_NONE && eb && nd != n0) {
    // (what the board it leaves fires one swap on: the longest chain, else the biggest combo)
    static int32_t ms[MAXROWS * W];
    int m = swapsOfNode(x, nd, ms), bestX = 0, bestC = 0;
    for (int i = 0; i < m; i++) {
      int o = step(x, nd, MK_SETTLE, CR(ms[i]), CC(ms[i]), 0);
      Stats st; if (!liveNode(x, o) || !statsOf(x, o, &st)) continue;
      for (int c = 0; c < st.n && c < MAXCOMBOS; c++) { if (st.chainAt[c] > bestX) bestX = st.chainAt[c]; if (st.size[c] > bestC) bestC = st.size[c]; }
    }
    // (in finish them a chain set up, or a lone three, is no reason -- the owner: combos, not chains, and a 3 the last resort; set 86
    // combo_storm 1, 1644-2250: set-ups toward a 2x and a three pressed for nothing)
    int fin = finishAsked();
    if (bestX >= 2 && !fin) { w.kind = WHY_CHAIN; w.a = bestX; }
    else if (L->k.aimC > 0 && L->k.aimLeft > 1) { w.kind = WHY_TWIN; w.a = L->k.aimC; w.b = L->k.aimLeft; }
    else if (bestC >= (fin ? 4 : 3)) { w.kind = WHY_COMBO; w.a = bestC; }
  }
  if (w.kind == WHY_NONE && L->k.aimC > 0) { w.kind = WHY_TWIN; w.a = L->k.aimC; w.b = L->k.aimLeft; }
  ns_reset(x);
  __atomic_store_n(&clockIgnore, 0, __ATOMIC_RELAXED);
  // (and the board's life: a line that lives where the hold does not, or is lost later than the hold, is pressed for the frames it buys)
  if (w.kind == WHY_NONE && !L->o.dead) {
    const Judge *H = 0; for (int i = 0; i < orderN && !H; i++) if (order[i]->hold) H = order[i];
    if (H && !H->o.lives && (L->o.lives || diesAt(L) > diesAt(H))) { w.kind = WHY_LIVE; w.a = L->o.lives ? 0 : (int32_t)(diesAt(L) - diesAt(H)); w.b = L->o.lives ? 1 : 0; }
  }
  return w;
}
