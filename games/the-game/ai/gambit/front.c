// GAMBIT'S FRAME LOOP: one match, a frame at a time, in the game's own process (native.c). Each frame the host hands it the board as the
// player sees it and the garbage the senders' telegraphs show, and it returns the keys pressed. Decisions are asked ahead, of the board
// predicted for the frame they are due, and answered on Gambit's thread (native.c); the frame never waits on one.
//
// THE BOARD PLAYED IS THE BOARD DECIDED ON. The board after each frame is predicted from the board and the keys pressed; the next
// frame's board is compared with it, and anything the prediction could not know (a row's or a break's colours) aside, a difference
// drops every plan and question made before it. So does garbage shown that the plan was not made knowing, and a broken slab's
// colours shown.

#define STAGING (45 + 45 + 1)   // a sender stages garbage this long, then it lands LAND frames later
#define LAND 60
#define PLANN 4096         // frames of plan kept, by clock
#define ASK_IDLE 30        // frames with no keys planned past which the next question is asked anyway
#define ANSWER_MIN 6       // the fewest frames ahead a question is answered in: native.c's THINK_FRAMES and MARGIN_FRAMES before the frame it is cut at, and that frame
#define MAXKEYS 2048
#define MAXARRIVALS 1024
#define FTHINK 8           // the answers' times kept, for how soon the next comes

typedef struct { int32_t at, capped; Incoming g; } Arrival;   // at: the stopWatch it is received on; capped: held back (search.h CAPPED_AT)
typedef struct { int32_t bits, holdLeft, holdStarted, swap, save, asked, play, lid, idx, keyed, qat; } Planned;   // save: a key of a line the survival search found the board needed; asked: the frame the question it came of was posted on; play: the kind of line it is a key of, plus one (0: none); lid, idx: the answer whose line it is, plus one, and the swap's place in it; keyed: the frame it was planned on (planSet); qat: the frame the question it came of was asked for -- its board is predicted with the keys planned before it, never one pressed from it on (planSet)
typedef struct { int32_t n, ins[MAXKEYS], hl[MAXKEYS], hs[MAXKEYS], held; } Keys;

// what the worker is asked, and what it answers (native.c carries them across)
typedef struct {
  int32_t id, epoch, at, lead, allowance, topped, lineFrom, linePressed, holdLeft, holdStarted, narr;
  int32_t moveOff;                           // the swap the answer `lineFrom` played was never pressed and no key of it is planned: its plan was dropped
  int32_t oppHas, oppOut, oppTop, oppStop;   // the opponent's stop: the frames it is held up by at the question's frame
  int32_t refA, refB, refUntil;              // a pair the press guard refused (a wasted three), its panels' ids, kept out until a frame
  int32_t swapA, swapB;                      // the pair the last swap pressed swapped, its panels' ids (0: none): the swap back the judge refuses
  int32_t nages, ages[512], window;          // the input window at the question's frame: how long before it each action inside went down
  int32_t noRaise;                           // a raise not offered: the countdown's, asked before any garbage is shown (frontCountdown)
  int32_t threeOwed;                         // the line in progress made a three it has not yet followed through (FOLLOW_FOR): decide.c carryOwed
  int32_t doomed;                            // the last answer held a board that dies and judged no line that lives: answer.c svDoomed
  int32_t threeOpen;                         // a three a swap of ours made is on the board unsettled: the chain it begins is ours (judge.c chainOurs)
  int32_t committed;                         // the frame loop presses the line in progress on to its three's payoff, answers that would drop it passed over: decide.c carriedCand
  int32_t nmoved, moved[MOVED_MAX];          // the panels swaps of ours moved that the count still holds them to (rank.c movedIds)
  double ms, posted;
  Arrival arr[MAXARRIVALS];
  Board *b;
} FQuestion;
typedef struct {
  int32_t id, epoch, at, kind, move, raiseNow, raiseAfter, nhand, hand[MAXLINE], holdLives, brk, urgent, error;
  int32_t lineKept;            // the line handed on breaks garbage, lives, or outlives the hold by a break's time (answer.c): carried across a switch of the mode
  int32_t tap;                 // the board near its end: the line's walks tapped while the allowance has some to spare (core/nodes.h pressTap)
  int32_t raiseWait;           // a raise held from this many frames after `at`, the first the stack takes one (0: from `at`)
  int32_t handAt[MAXLINE];     // the frame each swap handed on was judged pressed from (0: as soon as the one before is done)
  int32_t empty;               // a hold the clock left no time to judge anything for
  int32_t commitVoid;          // the line in progress judged lost before its payoff (decide.c unpaidCarry): the commitment to it ends
  int32_t wastes;              // the line's threes: 1 a three for nothing kept by the order as the board's save, 2 threes on its way to the garbage it breaks or its own chain (answer.c)
  int32_t play;                // the kind of line played (facts.c PLAY_NAME; -2 the raise)
  int32_t ended;               // what ended the line in progress before it (front.c lineEnds; answer.c)
  int32_t nalt, alt[MAXLINE];  // the move in hand: the best line that lives and is no hold, its swaps (0: none)
  int32_t aim;                 // a hold's: where the best line that is no hold begins (answer.c), the cursor walked there (0: none)
  int32_t live;                // a line the decision judged lives (answer.c nlive)
  int32_t guardAll;            // finish them's: every swap of the line tested at the press for a wasted three, the board just shown or not
  int32_t modeFrom;            // the frame the switching schedule runs from: the opener's end once it is played out (decide.c openerAt), 0 before
  double ms, idleMs, closeMs;
} FAnswer;
static void postQuestion(FQuestion *q);   // native.c
static int takeAnswer(FAnswer *a);        // native.c: 1 when one was waiting
static int32_t modeOn(int32_t at);
static int answerWaiting(int32_t id);     // native.c
static void abortTo(int32_t id);          // native.c: every question up to id is no longer wanted
static void flog(const char *s);          // native.c: a line into the run's log
static void dumpBoard(const char *tag, int32_t at, const Board *b, const Arr *arr, int narr, int32_t allow);   // native.c: a board into the log
// (the boards the last swaps were pressed on, a ring: the one a wasted three came of is logged with it)
#define SWAPRING 4
static Board *swapRing[SWAPRING]; static int32_t swapRingAt[SWAPRING], swapRingN;

typedef struct {
  int32_t frames, decisions, played, late, diverged, refused, guarded, unasked, idle, followed, noLine, unforeseen, reasked, revealed,
          raiseCut, actions, maxWindow, overInput, heldWalks, paced, swaps, starved, inHand, aimed;
  int32_t winChecked, winShort, winShortWorst;   // (THE WINDOW HELD: a line's later swaps checked against the window as the judge read it, those it held too few actions for, and by how many at most)
  int32_t behind, behindWorst;   // (a line's swaps whose keys began later than the frame the judge pressed them from, and by how much at most)
  int32_t clearWaits;   // (frames a line owing its three waited for its next swap's panels to finish a clear: CLEAR_WAIT)
  int32_t askedSooner;  // (questions asked sooner for a board lost before an answer asked for later could act)
  int32_t revealCleared;         // (plans dropped for a panel unseen when they were made coming to a clear: front.c revealClears)
  int32_t early;                 // (frames the queue held garbage the telegraph had due a frame or few later: front.c arrivedEarly)
  int32_t queueOnly;             // (divergences in the queue alone, the plan kept: front.c frontFrame)
  int32_t combo[64], chain[32];
  // each chain link past the list's two, by its cause: panels out of garbage (colours not shown when it was decided), a swap pressed
  // since the link before it, or neither (the stack alone)
  int32_t linkBy[3][32];
  // EVERY MOVE ON THE WAY: each swap pressed by what it came to (moveOn) -- a clear before the next swap, a set-up (a clear after it),
  // a break, or nothing -- and the cells the cursor walked
  int32_t moveClear, moveSetup, moveBreak, moveNone, cursorCells;
  int32_t noneBy[NPLAYS];   // (the swaps that came to nothing, by the kind of line that pressed them)
  int32_t noneDropped, noneOn, noneLast;
  int32_t noneWhy[4096];   // (and dropped, by what ended the line: lineEnds)
  int32_t actsBy[NPLAYS + 1], actsLost[4096];   // (THE WINDOW SPENT: the actions pressed, by the kind of line -- 0 none -- and those of a line put down or dropped before its end, by what ended it)   // (and by what became of their line: dropped before its later swaps, those pressed, its last swap)
  int32_t together;   // (several ideas at once: a clear begun, no link of a chain, while another is still clearing)
  int32_t swapBack;   // (a swap pressed straight back: the same two panels at the same cell as the swap before it, within SWAP_BACK frames)
  int32_t staleBack;   // (a swap straight back not pressed: keyed by another answer whose question was posted before the swap it undoes)
  int32_t wasted, wastedAlone, wasteRefused, wasteRepaired, saved, guardLet, refusedSpoil, through, unused, threeBroke;   // (unused: a three a break,
  // a chain or a combo of four or more came after holding no panel the three dropped, or by another line: no set-up; through: one
  // its own line's payoff came after clearing a panel it dropped) (threeBroke: a clear of three that broke garbage, made by a swap -- the break a combo could have made; a wasted three: a clear of three that broke no garbage, was no link of a chain and whose line broke none after it -- a swap's, the stack's own; saved: one of a line the survival search found the board needed not to die; through: a three whose line broke garbage after it)
} FStats;
enum { LINK_GARBAGE, LINK_SWAP, LINK_ALONE };
// (a swap pressed, followed: the ids of the panels it moved -- the two swapped, and those above them that fall in the frames after
// it -- and how many swaps were pressed since)
#define LOGGED_MAX 4000   // (the frame loop's notes a game -- a line dropped, an answer refused, guarded, late, a line behind: every one, for the reader)
#define MOVE_OPEN 64
#define MOVE_IDS 32
#define MOVE_FOR 600
#define SWAP_BACK 60   // (the frames after a swap in which the same pair swapped at its cell is a swap straight back)
#define LOGGED_KEYS 400   // (the swaps keyed logged at most, a game: GAMBITK)
#define NOKEY_TRIES 12   // (the frames a line owing its three waits for its next swap's panels to be pressable before it is dropped)
#define CLEAR_WAIT 90    // (and at most, while those panels are in a clear -- flashing or popping: a clear lasts FLASH + FACE + POP a panel)
#define FOLLOW_FOR (DIAL(SETUP_DEADLINE) + 60)   // (the frames a swap's three waits for a break by a later swap of its line: past them, unbroken, it was wasted)
#define COMMIT_FOR DIAL(COMMIT_FOR)   // (the frames a line whose set-up three the guard let through is pressed on to its payoff, the answers that would drop it passed over: judge.c THREE_FOLLOW and the payoff's own clear)
#define COMMIT_AHEAD DIAL(SETUP_DEADLINE)   // (the frames from a set-up three's answer its line is held to before the three is made: its walks and swaps)
#define MOVE_FALL 60
typedef struct { int32_t at, n, ids[MOVE_IDS], moved[MOVE_IDS], swapsAfter, save, guard, play, lid, idx, row, col, acts, pa, pb; } MoveOpen;   // pa, pb: the ids of the two cells swapped (0: none there)   // row, col: where it was pressed; acts: the actions pressed since the swap before, its own included   // save: pressed as a key of a save (Planned.save); guard: what the press guard saw (0 no three, 2 a three let through as the board's save)
// (the lines whose swaps are followed: each answer's swaps in all and how many of them were pressed, by the answer's id)
#define LINE_RECS 64
typedef struct { int32_t id, total, pressed, why, next, acts, inh, q, dropped; } LineRec;   // dropped: its swap's keys cleared by a board not foreseen (dropFrom, dropAll) before it was pressed   // q: the frame of the decision that played the line   // inh: the actions it took over from the line it carried on   // why: what ended the line (END_*, or the order's key that put it down); next: the answer's line it was carried on as (END_ON)
static LineRec lineRecs[LINE_RECS];
static LineRec *lineRec(int32_t lid) { LineRec *r = lid > 0 ? &lineRecs[(lid - 1) % LINE_RECS] : 0; return r && r->id == lid ? r : 0; }
static int lineToCome(void);   // (the line in hand still to come: below)
// WHAT ENDED A LINE, for the swaps of it that came to nothing (noneWhy): the answer's word (answer.c ended: carried on, held, not
// carried, dropped by the carry -- or the line number of the order's key that put it down, rank.c cmpKey), or the frame loop's own drop
enum { END_ON = 1, END_HELD, END_NOTCARRIED, END_ANCHOR, END_STEP, END_NOBREAK, END_RAISE, END_MODE = 10, END_NOBOARD, END_NOKEYS, END_NOFIT, END_OVERWALK, END_DROPPED, NEND = 4096 };   // (16-21: answer.c ended, decide.c carryNone)
static void lineEnds(int32_t why);

static struct {
  int32_t now, epoch, nextAt, lastSwapEnd, haveSwapEnd, jitterFor, jitterGap, raiseCutUntil;
  int32_t holdLeft, holdStarted, overLogged, loggedAskNow, loggedRefused, loggedKeys, nalt, alt[MAXLINE];
  Planned plan[PLANN]; int32_t planAt[PLANN];
  Board *truth, *expect, *pr, *scratch;
  int32_t haveExpect;
  Arrival arr[MAXARRIVALS]; int32_t narr;            // garbage on its way, this frame
  Arrival knew[MAXARRIVALS]; int32_t nknew;          // the garbage on its way the plan was decided knowing
  Arrival nextPend[MAXARRIVALS]; int32_t nnextPend;  // still to land after the predicted next frame
  Arrival prPend[MAXARRIVALS]; int32_t nprPend;
  int32_t prOpen;   // (a three of ours open on the board predicted into pr, as the count would hold it there: predict, predOpen)
  // the question out: its id and frame, the board it was asked of, its raise and garbage, the garbage known when it was asked
  int32_t pending, pId, pEpoch, pAt, pPaced, pHoldLeft, pHoldStarted, pNarr, pNknew;
  int32_t countdownAsked;   // (the opening asked during the countdown: frontCountdown)
  int32_t askNoRaise;       // (the question asked next offers no raise: ask)
  Board *cdBoard;           // (and the board it was asked of)
  Board *pBoard; Arrival pArr[MAXARRIVALS], pKnew[MAXARRIVALS];
  int32_t nextId;
  // the line after the move, pressed as it was decided: its swaps, each from the frame it was judged pressed from (lineAt, 0: as soon as
  // the one before is done)
  int32_t lineN, line[MAXLINE], lineAt[MAXLINE], lineOfId, lineOfPressed, haveLineOf, lineOfSwap, lineOfMoved;   // (lineOfSwap: the answer played a swap; lineOfMoved: that swap was pressed)
  int32_t actsAtSwap;   // (the action count at the last swap pressed: moveBegin)
  int32_t lineGuardAll, altGuardAll;   // (the answer's guardAll for the line in hand and the move in hand)
  int32_t lineMode, altMode, lineTap, lineKept;   // the mode each was handed under (answer.c modeAt): a line is never pressed into another mode's game
  int32_t modeFrom;            // the last answer's modeFrom: the frame loop reads the schedule from where the decisions read it (modeOn)
  int32_t lastHold, lastBrk, lastUrgent, havePace, lastLive;   // lastLive: the last answer judged a line that lives
  int32_t lineWastes;   // the line in hand was played for a three, as the board's save
  int32_t linePlay;     // and the kind of line it is, plus one
  double thinking[FTHINK]; int32_t nthinking;
  double msPerFrame, wall;
  // the input budget: its limit and window, the frames the keys still inside it were pressed, the keys held last frame
  int32_t limit, window, pressFrames[512], npress, prevBits;
  int32_t oppHas, oppOut, oppTop, oppStop;
  int32_t toppedNow;
  // the attacks made, read off the board as it is shown
  int32_t chainMax, pendCombo[16], npendCombo, dropCombo, pendThree, pendThreeAlone, pendSave, pendLogWaits, matchedIds[MAXROWS * W], nmatched, swapSince;   // (pendLogWaits: the three logged is a swap's, waiting for its line's break)
  // the swaps pressed still followed, the garbage cells matched last frame, and the cursor where it was and whether it was walked
  MoveOpen moves[MOVE_OPEN]; int32_t nmoves, gMatched, curRowWas, curColWas, curWalked;
  int32_t gIds[MAXROWS * W], ngIds;   // (the garbage cells matched last frame, by id: a cell matched now that was not is a break begun now)
  int32_t unseenIds[MAXROWS * W], nunseen;   // (the panels whose colours the plan in force was made without: revealClears)
  int32_t reaction, ahead, gap, jitter;
  uint32_t rnd;
  FStats st;
  char pendLog[200];   // (the wasted three's log line, written once it is counted)
  struct { int32_t lid, until, open, save; char log[200]; int32_t tid[3], gap[48], ngap; } w3[16]; int32_t nw3, matchLid;   // (a swap's three waiting for its line's break: FOLLOW_FOR; save: one the board needed not to die)
  int32_t commitLine, commitUntil, committed, commitVoided, commitLet;
  int32_t voidSaveLid, voidSaveUntil;   // (a line whose commitment the board's save ended, its three made: that three, matched after, a save)
  int32_t soonerLast;   // (the last frame asked sooner for a board lost: each frame asked so once)   // (commitLet: the commitment begun by a three the guard let through -- never ended for an answer)   // (the line pressed on to its set-up three's payoff, the frame that ends it, and the answers passed over for it)
  int32_t noKeyTries;   // (frames a line owing its three has waited for its next swap to be pressable: NOKEY_TRIES)
  int32_t noKeyClear;   // (frames of them its next swap's panels were in a clear: CLEAR_WAIT)
  int32_t refWhy[5];   // (swaps the guard refused, by why: 0 the rise's three or a chain spoiled, 1 its time ran out, 2 beside garbage it broke none, 3 nothing beside it)
  int32_t deferUntil, deferRow, deferCol, deferSave, deferPlay, deferLid, deferIdx, deferred, deferPressed;   // (a swap held for the garbage beside its three to come to rest: GUARD_DEFER)
  int32_t loggedDiffer, matchAt, matchAfter, matchSave, matchGuard, loggedWasted, loggedThreeBroke, pendSwapAt, refA, refB, refUntil, guardSpoil, loggedRefusedBoards, swapA, swapB, prSwapA, prSwapB, swapRow, swapCol, swapFrame, swapKeyed, swapLid, loggedBack;
  int32_t keyQAt, lineQAt;   // (the frame the question of the keys being planned was asked for, and of the line in hand: Planned.qat)
  int32_t pPosted, lineAsked, altAsked, lastReveal;   // (the frames questions were posted on, and colours were last shown on)
  int32_t altAt, lastPressAt, loggedAltStale, loggedSooner;   // (the frame the move in hand was judged for, the last swap's press, ALTSTALE lines logged)   // (the followed swap a clear came of: pressed at, swaps since, a save's -- for the wasted three's count and log)
} F;

static double fNow(void) { return clock_ms(); }

// ---------------------------------------------------------------- the garbage on its way
// What the senders' telegraphs show, as the garbage this board will receive and the stopWatch it arrives on (garbage due at T is
// received once the frame before T has run): a source's transit by the stopWatch it lands on, its staged shipped from the end of the
// list, none before the one ahead of it; a chain still going ships once it ends, at the soonest. The host's words (gn_tele):
// nsrc, then per source its stopWatch, whether it is held back (an attack engine's queue: GarbageDelivery delivers it only while fewer
// than CAPPED_AT are queued, a transit a frame, the late ones too), ntransit, each transit's at and npieces and pieces -- every transit
// not yet delivered, the finished ones held back as well -- nstaged and pieces; a piece is width, height, isChain, isMetal,
// frameEarned, finalized (NUL, 0, 1).
static int32_t tele[1 << 15];
// (THE RECEIVER'S OWN TIME, as upstream Panel Attack delivers it -- Match:pushGarbageTo before the frame runs, after the frame's keys
// are asked: a transit due on this stack's stopWatch now is still on its way when the question is asked, and lands before the frame
// runs. The host says so (lua/GambitNative.lua, no GarbageDelivery); elsewhere a transit due now has landed already.)
static int32_t receiverTimed;
EXPORT(gn_receiver_timed) void gn_receiver_timed(int32_t on) { receiverTimed = !!on; }
static void arrivalsOf(const Board *b) {
  const int32_t *w = tele;
  int32_t mine = b->stopWatch, nsrc = *w++;
  F.narr = 0;
  for (int s = 0; s < nsrc; s++) {
    int32_t sw = *w++, capped = *w++, offset = mine - sw, floor = mine + (receiverTimed ? 0 : 1), nt = *w++, free = floor;
    for (int t = 0; t < nt; t++) {
      int32_t at = *w++ + offset, np = *w++;
      // (a held-back source delivers a transit a frame, in order: its transits are given frames one apart, none before the next free)
      if (capped) { if (at < free) at = free; free = at + 1; }
      else if (at < floor) at = floor;
      for (int k = 0; k < np; k++, w += 6)
        if (F.narr < MAXARRIVALS) { Arrival *a = &F.arr[F.narr++]; a->at = at; a->capped = capped; a->g = (Incoming){ w[0], w[1], w[2], w[3], w[4], w[5] }; }
    }
    int32_t ns = *w++, ship = sw, lastRaw = NUL, lastAt = NUL;
    const int32_t *g0 = w;
    w += 6 * ns;
    for (int i = ns - 1; i >= 0; i--) {
      const int32_t *g = g0 + 6 * i;
      int32_t chainGoing = g[2] && g[5] != 1 ? sw + 1 : 0;
      ship = imax(ship, imax((g[4] == NUL ? sw : g[4]) + STAGING, chainGoing));
      // (pieces shipped together are one transit, landing together)
      int32_t raw = ship + LAND + offset, at = imax(raw, capped ? free : floor);
      if (capped) { if (raw == lastRaw) at = lastAt; else free = at + 1; lastRaw = raw; lastAt = at; }
      if (F.narr < MAXARRIVALS) { Arrival *a = &F.arr[F.narr++]; a->at = at; a->capped = capped; a->g = (Incoming){ g[0], g[1], g[2], g[3], g[4], g[5] }; }
    }
  }
  // (sorted by when they arrive, the order they came in kept between equals)
  for (int i = 1; i < F.narr; i++) { Arrival x = F.arr[i]; int j = i - 1; while (j >= 0 && F.arr[j].at > x.at) { F.arr[j + 1] = F.arr[j]; j--; } F.arr[j + 1] = x; }
}
// A COLOUR SHOWN THAT CLEARS (the plan made without it): the panels whose colours the question's board did not show -- a broken slab's,
// a row not yet risen -- kept when its answer's keys are planned; one of them coming to a clear is a board no line of that plan was
// judged on (an unseen colour matches nothing in the engine), and the frame loop's check, a frame at a time, never sees it differ
static int unseenColour(int32_t c);
static void unseenOf(const Board *b) {
  F.nunseen = 0;
  for (int r = 0; r < b->nrows; r++) for (int c = 1; c <= W; c++) {
    const int32_t *f = b->p[r][c].f;
    if (!f[ISGARBAGE] && unseenColour(f[COLOR]) && F.nunseen < MAXROWS * W) F.unseenIds[F.nunseen++] = f[ID];
  }
}
static int revealClears(const Board *t) {
  for (int r = 1; r < t->nrows; r++) for (int c = 1; c <= W; c++) {
    const int32_t *f = t->p[r][c].f;
    if (f[ISGARBAGE] || f[STATE] != MATCHED) continue;
    for (int i = 0; i < F.nunseen; i++) if (F.unseenIds[i] == f[ID]) return 1;
  }
  return 0;
}
// The garbage of `now` a decision made knowing `knew` did not count on: each piece of `knew` accounts for one no bigger, due no sooner;
// the stopWatch the soonest of it is due (0x7fffffff: none), and whether any of it is due by `by`.
static int32_t unforeseenFirst(const Arrival *knew, int nk, const Arrival *now, int nn) {
  static uint8_t used[MAXARRIVALS];
  memset(used, 0, (unsigned long)nk);
  int32_t first = 0x7fffffff;
  for (int i = 0; i < nn; i++) {
    const Arrival *a = &now[i];
    int found = 0;
    for (int k = 0; k < nk && !found; k++) {
      const Arrival *b = &knew[k];
      if (!used[k] && b->at <= a->at && b->g.width == a->g.width && b->g.height >= a->g.height && !!b->g.isChain == !!a->g.isChain &&
          !!b->g.isMetal == !!a->g.isMetal) { used[k] = 1; found = 1; }
    }
    if (!found && a->at < first) first = a->at;
  }
  return first;
}
static int unforeseenBy(const Arrival *knew, int nk, const Arrival *now, int nn, int32_t by) { return unforeseenFirst(knew, nk, now, nn) <= by; }
// Garbage due by the frame just reached, received as the server receives it; what lands is taken out of `pend`.
// (garbage held back lands as the search lands it, search.h runFrame: only while fewer than CAPPED_AT are queued, the earliest due a frame)
// THE QUEUE A BOARD HOLDS: fuller than MAXINC, the board keeps the pieces that drop soonest, as the host loads it -- the piece to drop
// last is let go; a board asked of the search keeps MAXINC - MAXARR of them, room for the MAXARR the search lands (keepQueue).
static void receiveKept(Board *b, const Arrival *a) {
  Incoming g = { a->g.width, a->g.height, a->g.isChain ? 1 : 0, a->g.isMetal ? 1 : 0, a->g.frameEarned == NUL ? b->stopWatch : a->g.frameEarned, a->g.finalized };
  if (b->ninc >= MAXINC) {
    if (orderBefore(&g, &b->inc[0])) return;
    for (int i = 1; i < b->ninc; i++) b->inc[i - 1] = b->inc[i];
    b->ninc--;
  }
  nb_receive(b, g.width, g.height, g.isChain, g.isMetal, g.frameEarned, g.finalized);
}
static void keepQueue(Board *b, int keep) {
  if (b->ninc <= keep) return;
  int drop = b->ninc - keep;
  for (int i = drop; i < b->ninc; i++) b->inc[i - drop] = b->inc[i];
  b->ninc = keep;
}
static void landOn(Board *b, Arrival *pend, int32_t *n) {
  int k = 0, first = 0x7fffffff;
  for (int i = 0; i < *n; i++) if (pend[i].capped && pend[i].at <= b->stopWatch && pend[i].at < first) first = pend[i].at;
  int open = first != 0x7fffffff && b->ninc < CAPPED_AT;
  for (int i = 0; i < *n; i++) {
    Arrival *a = &pend[i];
    if (a->at > b->stopWatch || (a->capped && !(open && a->at == first))) { pend[k++] = *a; continue; }
    receiveKept(b, a);
  }
  *n = k;
}
// The same, as the search takes it: frames from this board, the 64 soonest.
static int arrivalsFrom(const Board *b, const Arrival *arr, int n, Arr *out) {
  int k = 0;
  for (int i = 0; i < n && k < MAXARR; i++) {
    const Arrival *a = &arr[i];
    if (a->at <= b->stopWatch) continue;
    out[k++] = (Arr){ imax(1, a->at - b->stopWatch), a->g.width, a->g.height, a->g.isChain ? 1 : 0, (a->g.isMetal ? 1 : 0) | (a->capped ? 2 : 0) };
  }
  return k;
}

// ---------------------------------------------------------------- the board, as predicted
static int unseenColour(int32_t c) { return (c >= 30 && c <= 119) || (c >= 130 && c <= 219); }
static int sameInc(const Incoming *a, const Incoming *b) {
  return a->width == b->width && a->height == b->height && a->isChain == b->isChain && a->isMetal == b->isMetal && a->frameEarned == b->frameEarned &&
         a->finalized == b->finalized;
}
// The queue the game has is the one predicted less pieces it has not let in yet: a plan made with them is made with more garbage than there is.
static int heldBack(const Board *want, const Board *got) {
  if (got->ninc >= want->ninc) return 0;
  static uint8_t used[MAXINC];
  memset(used, 0, (unsigned long)want->ninc);
  for (int i = 0; i < got->ninc; i++) {
    int found = 0;
    for (int k = 0; k < want->ninc && !found; k++) if (!used[k] && sameInc(&got->inc[i], &want->inc[k])) { used[k] = 1; found = 1; }
    if (!found) return 0;
  }
  return 1;
}
// THE QUEUE AHEAD OF THE TELEGRAPH (loose sync: the server delivers a wired source's garbage a frame or three before its copy here
// says it is due): the queue the game has is the one predicted and, after it, pieces the telegraph shows on their way and due within
// EARLY_MAX frames -- known garbage come early, not garbage unforeseen; the plan made knowing it stands (counted: F.st.early)
#define EARLY_MAX 4
static int arrivedEarly(const Board *want, const Board *got) {
  if (got->ninc <= want->ninc) return 0;
  for (int i = 0; i < want->ninc; i++) if (!sameInc(&want->inc[i], &got->inc[i])) return 0;
  static uint8_t used[MAXARRIVALS];
  memset(used, 0, sizeof used);
  for (int i = want->ninc; i < got->ninc; i++) {
    int found = 0;
    for (int k = 0; k < F.narr && !found; k++)
      if (!used[k] && F.arr[k].at - got->stopWatch <= EARLY_MAX && sameInc(&got->inc[i], &F.arr[k].g)) { used[k] = 1; found = 1; }
    if (!found) return 0;
  }
  return 1;
}
static const int PANEL_FIELDS[] = { COLOR, STATE, TIMER, ISGARBAGE, CHAINING, METAL, GARBAGEID, XOFF, YOFF, GWIDTH, GHEIGHT, COMBOINDEX, COMBOSIZE,
                                    MATCHANYWAY, PROPCHAIN, STATECHANGED, DONTSWAP, QUEUEDHOVER, SHAKETIME, FELL, POPTIME, POPINDEX, INITIALTIME };
// Where two boards first disagree (0: they agree), into `why`.
static int differQ(const Board *w, const Board *g, char *why, int cap, int queue);
static int differ(const Board *w, const Board *g, char *why, int cap) { return differQ(w, g, why, cap, 1); }
static int differQ(const Board *w, const Board *g, char *why, int cap, int queue) {
#define DIFF1(f) if (w->f != g->f) { snprintf(why, (unsigned long)cap, "stack." #f " %d vs %d", (int)w->f, (int)g->f); return 1; }
  DIFF1(clock) DIFF1(speed) DIFF1(displacement) DIFF1(riseLock) DIFF1(hasRisen) DIFF1(manualRaise) DIFF1(manualRaiseYet)
  DIFF1(preventManualRaise) DIFF1(stopTime) DIFF1(preStopTime) DIFF1(shakeTime) DIFF1(peakShakeTime) DIFF1(health) DIFF1(chainCounter)
  DIFF1(nActive) DIFF1(nPrevActive) DIFF1(curRow) DIFF1(curCol) DIFF1(topCurRow) DIFF1(queuedSwapRow) DIFF1(queuedSwapCol) DIFF1(curTimer)
  DIFF1(cursorDirection) DIFF1(metalPanelsQueued) DIFF1(garbageCreatedCount) DIFF1(highestGarbageIdMatched) DIFF1(gameOverClock)
  DIFF1(panelsCleared) DIFF1(swapCount)
#undef DIFF1
  if (w->riseTimer != g->riseTimer) { snprintf(why, (unsigned long)cap, "stack.riseTimer"); return 1; }
  int sameQ = w->ninc == g->ninc;
  for (int i = 0; sameQ && i < w->ninc; i++) sameQ = sameInc(&w->inc[i], &g->inc[i]);
  if (queue && !sameQ && !heldBack(w, g)) {
    if (!arrivedEarly(w, g)) { snprintf(why, (unsigned long)cap, "incoming %d vs %d", w->ninc, g->ninc); return 1; }
    F.st.early++;
  }
  int sameS = w->nstall == g->nstall;
  for (int i = 0; sameS && i < w->nstall; i++)
    sameS = w->stall[i].leftId == g->stall[i].leftId && w->stall[i].rightId == g->stall[i].rightId && w->stall[i].row == g->stall[i].row &&
            w->stall[i].col == g->stall[i].col && w->stall[i].clock == g->stall[i].clock;
  if (!sameS) { snprintf(why, (unsigned long)cap, "swap-stall log"); return 1; }
  if (w->nrows != g->nrows) { snprintf(why, (unsigned long)cap, "rows %d vs %d", w->nrows, g->nrows); return 1; }
  for (int r = 0; r < w->nrows; r++) for (int c = 1; c <= W; c++)
    for (unsigned k = 0; k < sizeof PANEL_FIELDS / sizeof PANEL_FIELDS[0]; k++) {
      int f = PANEL_FIELDS[k];
      if (f == COLOR && unseenColour(w->p[r][c].f[COLOR])) continue;
      if (w->p[r][c].f[f] != g->p[r][c].f[f]) { snprintf(why, (unsigned long)cap, "panel %d,%d field %d %d vs %d", r, c, f, w->p[r][c].f[f], g->p[r][c].f[f]); return 1; }
    }
  return 0;
}
// A broken slab's colours shown: a panel predicted with a garbage row's unseen colour that the game now shows.
static int revealed(const Board *w, const Board *g) {
  for (int r = 0; r < w->nrows && r < g->nrows; r++) for (int c = 1; c <= W; c++) {
    int32_t p = w->p[r][c].f[COLOR], q = g->p[r][c].f[COLOR];
    if (p >= 130 && p <= 219 && q >= 1 && q <= 10) return 1;
  }
  return 0;
}

// ---------------------------------------------------------------- the plan
static Planned *planOf(int32_t t) { int i = t & (PLANN - 1); return F.planAt[i] == t ? &F.plan[i] : 0; }
static void planSet(int32_t t, Planned p) { int i = t & (PLANN - 1); p.keyed = F.now; p.qat = F.keyQAt; F.plan[i] = p; F.planAt[i] = t; }
static void planDrop(int32_t t) { int i = t & (PLANN - 1); if (F.planAt[i] == t) F.planAt[i] = NUL; }
// THE FRAMES TRACED (GAMBITF, the last FTRACE frames, written when the match ends beside the last boards): each frame's clock, the keys
// pressed, whether they were planned, the question out, the plan's end, the line in hand and its next swap's frame, and what was
// dropped in it (1 all, 2 from a frame, 4 cleared for an answer's keys) -- where a swap a decision played went, when one never comes down
#define FTRACE 512
typedef struct { int32_t clock, bits, planned, pend, nextAt, lineN, lineAt, drops; } FTrace;
static FTrace ftrace[FTRACE]; static int32_t ftraceN, ftraceDrops;
// (A SWAP OF THE LINE IN HAND CLEARED BEFORE IT IS PRESSED, the first few logged -- SWAPCUT: the frame, the line and the swap's place in
// it, the frame it was planned on, the frame cleared from and by what: an answer taken, the line dropped, the plan from a frame on)
static const char *clearBy = "?"; static int loggedSwapCut;
// (A SWAP CLEARED BEFORE ITS PRESS WAS NEVER MADE: answers are taken ahead of the frames they press from, so a drop can clear the swaps of
// two answers at once, and a line's handed swaps with them. One of the line in hand, handed on, comes off the count of its swaps pressed
// (planLostTo: the least place cleared); one of an earlier answer's line is no part of the line in hand at all -- that line was judged on
// a board with it made, so it is no line on this board (planLostOther; dropAll and dropFrom then tell no line in hand). SWAPLOST: the
// frame, the swap's line and place, the line in hand. Run 29209 switching factory 1, 10277: a reveal dropped 6,2 of one answer and
// 6,3 of the next, the line in hand told as 6,3 and 6,4, breaking none where 6,2 6,3 6,4 broke eighteen; held, the board lost at 10404)
static int32_t planLostTo, planLostOther, loggedSwapLost;
static void planClearFrom(int32_t t) {
  ftraceDrops |= 4;
  planLostTo = -1; planLostOther = 0;
  for (int i = 0; i < PLANN; i++) if (F.planAt[i] != NUL && F.planAt[i] >= t) {
    if ((F.plan[i].bits & IN_SWAP) && F.plan[i].swap && F.haveLineOf && F.plan[i].lid > 0 && F.planAt[i] > F.now) {
      int own = F.plan[i].lid == F.lineOfId + 1;
      if (own && F.plan[i].idx >= 1 && (planLostTo < 0 || F.plan[i].idx < planLostTo)) planLostTo = F.plan[i].idx;
      if (!own) planLostOther++;
      if ((!own || F.plan[i].idx >= 1) && loggedSwapLost < 400) { char l[128]; snprintf(l, sizeof l, "SWAPLOST %d line=%d idx=%d planned=%d inHand=%d by=%s", F.now, F.plan[i].lid, F.plan[i].idx, F.planAt[i], F.lineOfId + 1, clearBy); flog(l); loggedSwapLost++; }
    }
    if ((F.plan[i].bits & IN_SWAP) && F.plan[i].swap && F.haveLineOf && F.plan[i].lid == F.lineOfId + 1 && F.planAt[i] > F.now && loggedSwapCut < 40) {
      char l[128]; snprintf(l, sizeof l, "SWAPCUT %d line=%d idx=%d planned=%d from=%d by=%s", F.now, F.plan[i].lid, F.plan[i].idx, F.planAt[i], t, clearBy); flog(l); loggedSwapCut++;
    }
    F.planAt[i] = NUL;
  }
}
// Everything planned and asked is dropped: the board is not the one it was made for.
static void boardTookLine(void);
// (for the log: who dropped the plan and the question out with it -- GAMBITDROP frame why from pending/the question's frame/posted line left)
static const char *dropWhy = "?"; static int32_t loggedDrops;
static int32_t loggedUnkeyed;
static void dropLog(int32_t t) {
  if (loggedDrops < 400) { char l[160]; snprintf(l, sizeof l, "GAMBITDROP %d why=%s from=%d pending=%d q=%d posted=%d id=%d lineN=%d next=%d", F.now, dropWhy, t, F.pending, F.pending ? F.pAt : -1, F.pending ? F.pPosted : -1, F.pending ? F.pId : -1, F.lineN, F.nextAt); flog(l); loggedDrops++; }
  dropWhy = "?";
}
static void dropAll(void) {
  dropLog(-1);
  ftraceDrops |= 1; F.nunseen = 0; boardTookLine();
  if (F.pending) abortTo(F.pId);
  F.epoch++; clearBy = "drop"; planClearFrom(NUL + 1); F.nextAt = 0; F.lineN = 0; F.pending = 0;
  if (planLostOther) F.haveLineOf = 0; else if (planLostTo >= 1 && F.lineOfPressed > planLostTo - 1) F.lineOfPressed = planLostTo - 1;
}
// Everything planned from frame `t` and asked is dropped: the board is the one it was made for until then. (from the next frame or
// sooner: all of it)
static void dropFrom(int32_t t) {
  if (t <= F.now + 1) { dropAll(); return; }
  dropLog(t);
  ftraceDrops |= 2;
  if (F.pending) abortTo(F.pId);
  F.epoch++; clearBy = "from"; planClearFrom(t); boardTookLine(); if (F.nextAt > t) F.nextAt = t; F.lineN = 0; F.pending = 0;
  if (planLostOther) F.haveLineOf = 0; else if (planLostTo >= 1 && F.lineOfPressed > planLostTo - 1) F.lineOfPressed = planLostTo - 1;
  // (the garbage now on its way is what the keys kept are pressed knowing: told once, not again every frame till they end)
  memcpy(F.knew, F.arr, sizeof(Arrival) * (unsigned long)F.narr); F.nknew = F.narr;
}

// The board at `at`, from `b` now, pressing what is planned till then, and the garbage still to land after it (from).
static int32_t predictErr;   // (the engine's error flags the last prediction failed on, for the log)
// A RAISE HELD, a frame of it: the engine's own step (search.h raiseStep, its hold-through as Gambit sets it), so the frame loop
// presses what every search and the judge plan with
static void holdRaise(Board *b, int32_t *hl, int32_t *hs, int32_t *bits) {
  Bot h; memset(&h, 0, sizeof h);
  h.raiseFrames = *hl; h.raiseStarted = *hs;
  raiseStep(&h, b, bits);
  *hl = h.raiseFrames; *hs = h.raiseStarted;
}
// A THREE OF OURS OPEN, ON THE BOARD PREDICTED (judge.c chainOurs): the count's own rule (countAttacks) played on the predicted frames --
// a clear of exactly three, no garbage broken and no chain counting, with a panel in it a swap of ours moved (front.c movesOn's, or a
// swap pressed on the way) opens one; a chain counting or a swap's clear of four or more pays it; the board at rest settles it. The
// decision is judged on the board at its frame, so a three our swap makes between the question and that frame is the board's
#define PRED_IDS 64
static int32_t predIds[PRED_IDS], npredIds, predMatched[MAXROWS * W], npredMatched;
static int predOurs(int32_t id) {
  for (int i = 0; i < npredIds; i++) if (predIds[i] == id) return 1;
  for (int i = 0; i < F.nmoves; i++) for (int j = 0; j < F.moves[i].n; j++) if (F.moves[i].moved[j] && F.moves[i].ids[j] == id) return 1;
  return 0;
}
static int predOpen(const Board *b, int open) {
  static int32_t now[MAXROWS * W];
  int nn = 0, fresh = 0, ours = 0, broke = 0;
  for (int r = 1; r < b->nrows; r++) for (int c = 1; c <= W; c++) {
    const int32_t *f = b->p[r][c].f;
    if (f[STATE] != MATCHED) continue;
    if (f[ISGARBAGE]) { broke = 1; continue; }
    if (f[COLOR] <= 0 || f[ID] == NUL) continue;
    now[nn++] = f[ID];
    int seen = 0; for (int i = 0; i < npredMatched && !seen; i++) seen = predMatched[i] == f[ID];
    if (!seen) { fresh++; ours |= predOurs(f[ID]); }
  }
  memcpy(predMatched, now, sizeof(int32_t) * (unsigned long)nn); npredMatched = nn;
  int32_t cc = b->chainCounter;
  if (cc >= 2 || (ours && fresh >= 4)) return 0;
  if (ours && fresh == 3 && !broke) return 1;
  if (cc == 0 && open && !hasActivePanels((Board *)b)) return 0;
  return open;
}
static int predict(const Board *b, int32_t at, int32_t holdLeft, int32_t holdStarted, const Arrival *from, int32_t nfrom, Board *out,
                   int32_t *hL, int32_t *hS) {
  copyBoard(out, b);
  int open = 0; for (int i = 0; i < F.nw3; i++) if (F.w3[i].open) open = 1;
  npredIds = 0; npredMatched = 0;
  for (int r = 1; r < out->nrows; r++) for (int c = 1; c <= W; c++) { const int32_t *f = out->p[r][c].f; if (f[STATE] == MATCHED && !f[ISGARBAGE] && f[COLOR] > 0 && f[ID] != NUL && npredMatched < MAXROWS * W) predMatched[npredMatched++] = f[ID]; }
  memcpy(F.prPend, from, sizeof(Arrival) * (unsigned long)nfrom); F.nprPend = nfrom;
  int32_t hl = holdLeft, hs = holdStarted;
  if (receiverTimed) landOn(out, F.prPend, &F.nprPend);   // (a transit due now lands before the frame runs)
  // (and the last swap planned before `at`, its pair's ids: the swap a question for `at` must not swap back -- pressed by then, not yet now)
  F.prSwapA = F.prSwapB = 0;
  while (out->clock < at && out->gameOverClock <= 0) {
    Planned *p = planOf(out->clock);
    int32_t bits = 0;
    if (p) { bits = p->bits; hl = p->holdLeft; hs = p->holdStarted; }
    else if (hl > 0) holdRaise(out, &hl, &hs, &bits);
    out->input = bits & ~IN_SWAP;
    if (bits & IN_SWAP) {
      out->pressSwap = 1;
      if (out->curCol >= 1 && out->curCol + 1 <= W && out->curRow >= 0 && out->curRow < out->nrows) {
        int32_t a = out->p[out->curRow][out->curCol].f[ID], z = out->p[out->curRow][out->curCol + 1].f[ID];
        if (a != NUL && z != NUL) { F.prSwapA = a; F.prSwapB = z; }
        if (a != NUL && npredIds < PRED_IDS) predIds[npredIds++] = a;
        if (z != NUL && npredIds < PRED_IDS) predIds[npredIds++] = z;
      }
    }
    run(out);
    if (out->err) { predictErr = out->err; return 0; }
    open = predOpen(out, open);
    landOn(out, F.prPend, &F.nprPend);
  }
  if (out == F.pr) F.prOpen = open;
  *hL = hl; *hS = hs;
  return 1;
}

// ---------------------------------------------------------------- the keys
// One decision from a board as keys: the search's own walk, swap and wait (search.h advance), every frame it plays.
static Ctx *keyCtx;
// (THE LINE IN HAND KEYED ON ITS JUDGED FRAME: follow() keys the line's next swap from the frame the judge pressed it from -- the judge's
// step waited for its pair as long as it held, so the keys may too)
static int keyWaitAny;
static int keysOf(const Board *b, int32_t holdLeft, int32_t holdStarted, const Arrival *arr, int32_t narr, int kind, int mr, int mc, Keys *k) {
  keyCtx = ctxOf(keyCtx);
  Question q; memset(&q, 0, sizeof q);
  q.b = (Board *)b; q.holdLeft = holdLeft; q.holdStarted = holdStarted; q.narr = arrivalsFrom(b, arr, narr, q.arr);
  int root = rootOf(keyCtx, &q);
  if (root < 0) return 0;
  static LOCAL int32_t buf[3 * MAXKEYS];
  tape = buf; tapeN = 0; tapeCap = MAXKEYS;
  // (a swap whose pair still moves is pressed as the judge presses it: core/nodes.h pressWalk -- the frames before its walk waited, nothing pressed)
  int from = root, r = kind == MK_SWAP ? pressWalk(keyCtx, root, kind, mr, mc, advance, &from) : advance(keyCtx, root, kind, mr, mc, 0);
  // (a swap whose walk cannot begin within a reaction -- its pair held up by a pop, say -- is no keys: waited for in the plan, no question
  // is asked until its keys are done, and the board goes on moving undecided; refused, the next question is asked at once)
  int32_t waited = from >= 0 ? NODE(keyCtx, from)->t - NODE(keyCtx, root)->t : 0;
  tape = 0;
  ns_reset(keyCtx);
  if (r == STEP_NULL || r == STEP_ERR || from < 0 || (waited > F.reaction && !keyWaitAny)) return 0;
  k->n = tapeN; k->held = 0;
  for (int i = 0; i < tapeN; i++) { k->ins[i] = buf[3 * i]; k->hl[i] = buf[3 * i + 1]; k->hs[i] = buf[3 * i + 2]; }
  return 1;
}
// A walk of n cells in one direction is played as n taps four frames apart; from four cells up (three where another walk follows) a held
// key gets the cursor to the same cell on the same frame or sooner, so it is held for as long as the cursor needs and released.
// (only a walk that ends at the wall: core/nodes.h legHeld; the cursor at (row, col) when the keys begin)
static void fHoldWalks(Keys *k, int row, int col) {
  Keys o = *k;
  int held = 0, i = 0, n0 = k->n;
  while (i < n0) {
    Leg L;
    if (!walkLeg(k->ins, n0, i, &L)) { i++; continue; }
    legMove(L.v, L.cells, &row, &col);
    if (L.cells >= MIN_LEG && L.last <= L.end && legHeld(L.v, row, col)) { for (int f = i; f <= L.end; f++) o.ins[f] = f <= L.last ? L.v : L.base; held++; }
    i = L.p + 1;
  }
  o.held = held;
  *k = o;
}
// The same walks held from two cells, when the allowance is tight; the frames the cursor is late by are put in before the next key,
// each carrying the raise held of the frame it follows.
static void fSlowWalks(Keys *k, int row, int col) {
  static Keys o;
  int held = 0, i = 0, n0 = k->n;
  o.n = 0;
#define PUSH(v, f) do { if (o.n < MAXKEYS) { o.ins[o.n] = (v); o.hl[o.n] = k->hl[f]; o.hs[o.n] = k->hs[f]; o.n++; } } while (0)
  while (i < n0) {
    Leg L;
    if (!walkLeg(k->ins, n0, i, &L)) { PUSH(k->ins[i], i); i++; continue; }
    int w, b, shape = legShape(L.v, L.cells, row, col, &w, &b);
    legMove(L.v, L.cells, &row, &col);
    // (slid to the wall and tapped back: core/nodes.h legSlide, the keys the judge's slowWalks presses)
    if (shape == 2) { static int32_t sl[MAXKEYS]; int ns = legSlide(L.v, L.base, w, b, L.end - i + 1, sl, MAXKEYS); for (int g = 0; g < ns; g++) PUSH(sl[g], imin(i + g, L.end)); held++; i = L.end + 1; continue; }
    if (shape != 1) { for (int f = i; f <= L.end; f++) PUSH(k->ins[f], f); i = L.end + 1; continue; }
    for (int g = i; g <= imax(L.last, L.end); g++) PUSH(g <= L.last ? L.v : L.base, imin(g, L.end));
    held++;
    i = L.end + 1;
  }
#undef PUSH
  o.held = held;
  *k = o;
}

// ---------------------------------------------------------------- the input budget
#define COUNTED (IN_SWAP | IN_UP | IN_DOWN | IN_LEFT | IN_RIGHT)
// How many actions the game still allows a move starting on frame `at`: the allowance less the presses made and planned in the window.
static int allowanceAt(int32_t at) {
  int32_t lo = at - F.window, used = 0, prev = F.prevBits;
  for (int i = 0; i < F.npress; i++) if (F.pressFrames[i] > lo) used++;
  used += F.deferUntil != 0;   // (a swap held for its garbage to rest is pressed again outside the plan: it is spent)
  for (int32_t t = F.now; t < at; t++) {
    Planned *p = planOf(t);
    int32_t bits = p ? p->bits : 0, down = bits & COUNTED & ~prev;
    prev = bits;
    for (int b = 1; b <= 16; b <<= 1) if ((down & b) && t > lo) used++;
  }
  return imax(0, F.limit - used);
}
// Whether the keys from frame `at` stay inside the allowance in every window.
static int keysFit(int32_t at, const Keys *k) {
  static int32_t spent[1024];
  int ns = 0, head = 0;
  for (int i = 0; i < F.npress && ns < 1024; i++) spent[ns++] = F.pressFrames[i];
  int32_t prev = F.prevBits;
  for (int32_t t = F.now; t < at + k->n; t++) {
    Planned *p = planOf(t);
    int32_t bits = t >= at ? k->ins[t - at] : (p ? p->bits : 0), down = bits & COUNTED & ~prev;
    prev = bits;
    for (int b = 1; b <= 16; b <<= 1) if (down & b) {
      while (head < ns && t - spent[head] >= F.window) head++;
      if (ns - head + (F.deferUntil != 0) >= F.limit) return 0;
      if (ns < 1024) spent[ns++] = t;
    }
  }
  return 1;
}
static void countActions(int32_t bits, int32_t now, int32_t play, int32_t lid) {
  int32_t down = bits & COUNTED & ~F.prevBits;
  F.prevBits = bits;
  LineRec *lr = lineRec(lid);
  for (int b = 1; b <= 16; b <<= 1) if ((down & b) && F.npress < 512) {
    F.pressFrames[F.npress++] = now; F.st.actions++;
    F.st.actsBy[play >= 0 && play <= NPLAYS ? play : 0]++; if (lr) lr->acts++;
  }
  int k = 0;
  for (int i = 0; i < F.npress; i++) if (now - F.pressFrames[i] < F.window) F.pressFrames[k++] = F.pressFrames[i];
  F.npress = k;
  if (k > F.st.maxWindow) F.st.maxWindow = k;
  if (k > F.limit) F.st.overInput++;
}
// (b: the board the keys begin on)
#define AIM_RESERVE 40   // (the actions a hold's walk to the next work leaves the window at least: two breaks' walks)
static void walkKeys(Keys *k, int32_t at, const Board *b) { if (tightAt(allowanceAt(at))) fSlowWalks(k, b->curRow, b->curCol); else fHoldWalks(k, b->curRow, b->curCol); }

// ---------------------------------------------------------------- pacing
// How soon an answer can be had, in frames: half again the slowest of the last few.
static int soon(void) {
  double worst = 300;
  if (F.nthinking) { worst = 0; for (int i = 0; i < F.nthinking; i++) if (F.thinking[i] > worst) worst = F.thinking[i]; }
  return imax(6, imin(600, (int)__builtin_ceil(worst / F.msPerFrame * 1.5)));
}
static int aheadOf(void) { return imax(F.ahead, soon()); }
static uint32_t frand(void) { F.rnd = F.rnd * 1664525u + 1013904223u; return F.rnd >> 8; }
// THE SLACK: after a swap whose decision found the hold lives and nothing urgent, the next swap waits the profile's gap and a jitter.
// (never while a chain of ours falls: its links are pressed in the frames they were judged in -- a link pressed a gap late is no link, set 86
// large_garbage 2, a swap judged for 353 pressed at 358 and a 5 come down a 3)
static int calmGap(const Board *next) {
  if (F.gap < 0 || !F.haveSwapEnd || !F.havePace || !F.lastHold || F.lastUrgent) return -1;
  if (next->chainCounter > 0 || cascadeLive(next)) return -1;
  int32_t stop = next->stopTime + next->preStopTime;
  if (F.toppedNow && !(stop > F.gap)) return -1;
  if (F.jitter) {
    if (F.jitterFor != F.lastSwapEnd) { F.jitterFor = F.lastSwapEnd; F.jitterGap = F.gap + (int)(frand() % (uint32_t)(F.jitter + 1)); }
    return F.jitterGap;
  }
  return F.gap;
}

// ---------------------------------------------------------------- questions and answers
// (THE LINE'S SWAPS PRESSED BY A FRAME: those handed to the keys, less those with a key still planned at the frame or after -- the answer
// taken then clears the keys from that frame on, so a swap whose keys run past it is never pressed, and the line is carried on from it.
// A swap whose own press is planned before the frame is pressed, whatever waits of its walk are planned after it: the answer clears
// those waits and not the swap, and a line carried on from that swap presses it again, a swap straight back)
static int32_t linePressedBy(int32_t at) {
  int32_t n = F.lineOfPressed; uint32_t open = 0, swapped = 0;
  for (int i = 0; i < PLANN; i++)
    if (F.planAt[i] != NUL && F.plan[i].swap && F.plan[i].lid == F.lineOfId + 1 && F.plan[i].idx >= 1 && F.plan[i].idx < 32) {
      if (F.planAt[i] >= at) open |= 1u << F.plan[i].idx;
      else if (F.plan[i].bits & IN_SWAP) swapped |= 1u << F.plan[i].idx;
    }
  open &= ~swapped;
  while (open) { n -= (int32_t)(open & 1); open >>= 1; }
  return imax(0, n);
}
// (THE ANSWER'S OWN SWAP NEVER PRESSED BY A FRAME: not pressed yet, and its press not planned before the frame -- the plan was dropped
// with it still to come; the line it began is carried on whole, decide.c theCarryOff)
static int32_t moveOffBy(int32_t at) {
  if (!F.haveLineOf || !F.lineOfSwap || F.lineOfMoved) return 0;
  for (int i = 0; i < PLANN; i++)
    if (F.planAt[i] != NUL && F.planAt[i] < at && F.plan[i].swap && (F.plan[i].bits & IN_SWAP) && F.plan[i].lid == F.lineOfId + 1 && F.plan[i].idx == 0) return 0;
  return 1;
}
static int sameLine(int32_t from, int32_t lid);
static int32_t askedN, askedShort;   // (the questions asked in play, and those asked with fewer blocks on their way than the telegraph shows past their frame)
static void ask(int32_t at, const Board *b, int32_t hl, int32_t hs, const Arrival *pend, int32_t npend) {
  static FQuestion q;
  F.pending = 1; F.pPosted = F.now; F.pId = F.nextId++; F.pEpoch = F.epoch; F.pAt = at; F.pPaced = 0; F.pHoldLeft = hl; F.pHoldStarted = hs;
  if (!F.pBoard) F.pBoard = nb_new();
  copyBoard(F.pBoard, b);
  keepQueue(F.pBoard, MAXINC - MAXARR);
  F.pNarr = 0;
  for (int i = 0; i < npend; i++) if (pend[i].at > b->stopWatch) F.pArr[F.pNarr++] = pend[i];
  // (THE QUESTION CARRIES WHAT THE TELEGRAPH SHOWS: every block on its way due after the board asked on is in it -- a question with
  // fewer is a decision made on a board the garbage never lands on; counted for the checks: test/asked.txt)
  if (pend) { int32_t due = 0; for (int i = 0; i < F.narr; i++) due += F.arr[i].at > b->stopWatch; askedN++; if (F.pNarr < due) askedShort++; }
  memcpy(F.pKnew, F.arr, sizeof(Arrival) * (unsigned long)F.narr); F.pNknew = F.narr;
  q.id = F.pId; q.epoch = F.epoch; q.at = at; q.lead = at - F.now; q.ms = (at - F.now) * F.msPerFrame; q.posted = fNow();
  q.allowance = allowanceAt(at); q.topped = F.toppedNow; q.lineFrom = F.haveLineOf ? F.lineOfId : -1; q.linePressed = F.haveLineOf ? linePressedBy(at) : 0;
  q.moveOff = moveOffBy(at);
  q.noRaise = F.askNoRaise;
  q.threeOwed = 0;
  q.doomed = F.havePace && !F.lastHold && !F.lastLive;
  q.threeOpen = 0; for (int i = 0; i < F.nw3; i++) if (F.w3[i].open) q.threeOpen = 1;
  q.committed = F.commitUntil > at && F.haveLineOf && sameLine(F.commitLine + 1, F.lineOfId + 1) && lineToCome();
  if (b == F.pr) q.threeOpen = F.prOpen;   // (the board asked on is the one predicted: its own, at its frame)
  q.nmoved = 0; for (int i = 0; i < F.nmoves; i++) for (int j = 0; j < F.moves[i].n && q.nmoved < MOVED_MAX; j++) if (F.moves[i].moved[j]) q.moved[q.nmoved++] = F.moves[i].ids[j];
  for (int i = 0; F.haveLineOf && i < F.nw3; i++) if (F.now < F.w3[i].until && sameLine(F.w3[i].lid, F.lineOfId + 1)) q.threeOwed = 1;
  // (and the line in progress played for its threes -- on its way to a break, or as the save -- begun by the frame asked for: its first
  // swap pressed or planned before it. The board asked on has the three made, or on its way, whatever frame it pops on)
  if (F.haveLineOf && F.lineOfSwap && F.lineWastes && !moveOffBy(at)) q.threeOwed = 1;
  q.holdLeft = hl; q.holdStarted = hs; q.narr = F.pNarr; memcpy(q.arr, F.pArr, sizeof(Arrival) * (unsigned long)F.pNarr);
  { int32_t prev = F.prevBits; q.nages = 0; q.window = F.window;
    for (int i = 0; i < F.npress && q.nages < 512; i++) if (at - F.pressFrames[i] < F.window) q.ages[q.nages++] = at - F.pressFrames[i];
    for (int32_t t = F.now; t < at; t++) { Planned *p = planOf(t); int32_t bits = p ? p->bits : 0, down = bits & COUNTED & ~prev; prev = bits;
      for (int b = 1; b <= 16; b <<= 1) if ((down & b) && at - t < F.window && q.nages < 512) q.ages[q.nages++] = at - t; } }
  q.swapA = F.prSwapA ? F.prSwapA : F.swapA; q.swapB = F.prSwapA ? F.prSwapB : F.swapB;
  q.refA = F.refUntil > at ? F.refA : 0; q.refB = F.refUntil > at ? F.refB : 0; q.refUntil = F.refUntil;
  q.oppHas = F.oppHas; q.oppOut = F.oppOut; q.oppTop = F.oppTop; q.oppStop = imax(0, F.oppStop - (at - F.now));
  q.b = F.pBoard;
  postQuestion(&q);
  F.st.decisions++;
}
// The answers: an answer's keys go in the plan, and the next decision is due on the frame they end on. One that came after its frame is
// not played (a swap is pressed only on the board it was judged on); the next question is asked of the board as it is.
static int follow(void);
// A RAISE'S KEYS: the button down for the frames the row has left (raiseNow), and raiseAfter held after them for the rows on to the
// decision's `to` -- the rows the decision judged the board alive through and no more. A button down past the row's end begins the
// next row, which the engine then brings in whole whether or not the button stays down (pa.c handleManualRaise).
static void raiseKeys(const FAnswer *a, Keys *k) {
  k->n = imin(imax(1, a->raiseNow), MAXKEYS); k->held = 0;
  for (int q = 0; q < k->n; q++) { k->ins[q] = IN_RAISE; k->hl[q] = q == k->n - 1 ? a->raiseAfter : 0; k->hs[q] = q == k->n - 1 && a->raiseAfter > 0; }
}
// (a raise answered for the board b: no keys where the search's own raise step makes none there; else the answer's own, whatever
// that step holds)
static int raiseKeysOn(const FAnswer *a, const Board *b, int32_t holdLeft, int32_t holdStarted, const Arrival *arr, int32_t narr, Keys *k) {
  if (!keysOf(b, holdLeft, holdStarted, arr, narr, MK_RAISE, 0, 0, k)) return 0;
  raiseKeys(a, k);
  return 1;
}
static void take(void) {
  static FAnswer a;
  static Keys k;
  while (takeAnswer(&a)) {
    F.modeFrom = a.modeFrom;
    if (F.nthinking == FTHINK) { memmove(F.thinking, F.thinking + 1, sizeof(double) * (FTHINK - 1)); F.nthinking--; }
    // (how soon an answer can be had: what it took, up to a reaction's frames -- a decision given longer, because its move was further
    // off, used time it was given, not time the next one needs)
    double took = a.ms - a.idleMs > 0 ? a.ms - a.idleMs : 0, most = (F.reaction + 1) * F.msPerFrame;
    F.thinking[F.nthinking++] = took < most ? took : most;
    // (for the log: an answer taken and not keyed, and why -- GAMBITX frame answer's-frame id why pending/its id)
    #define UNKEYED(why) do { if (loggedUnkeyed < 400) { char l[160]; snprintf(l, sizeof l, "GAMBITX %d at=%d id=%d why=%s pending=%d pid=%d epoch=%d/%d", F.now, a.at, a.id, why, F.pending, F.pending ? F.pId : -1, a.epoch, F.epoch); flog(l); loggedUnkeyed++; } } while (0)
    if (!F.pending || a.id != F.pId) { F.st.unasked++; UNKEYED(F.pending ? "superseded" : "dropped"); continue; }
    F.pending = 0;
    if (a.error || a.kind < 0) { UNKEYED("error"); continue; }
    if (a.epoch != F.epoch || a.at < F.now) {
      F.st.late++; UNKEYED(a.epoch != F.epoch ? "epoch" : "late");
      if (a.epoch == F.epoch && F.st.late <= 40) { char l[160]; snprintf(l, sizeof l, "LATE answer for %d taken at %d: %.0f ms, closing %.0f ms, %.1f ms a frame", a.at, F.now, a.ms, a.closeMs, F.msPerFrame); flog(l); }
      continue;
    }
    int32_t at = a.at;
    // (THE SET-UP THREE PAID OFF -- the owner: no wasted threes: a line whose three the guard let through for its own payoff is pressed on
    // to it, the swaps it has left followed as they come due, whatever answer comes meanwhile)
    // (the line followed through the answers that carried it on: sameLine; an answer whose first swap is the line's next swap is passed
    // over too -- what it presses after that swap is its own, and the line's payoff is in the line's own swaps)
    int committedOn = F.commitUntil > F.now && F.haveLineOf && sameLine(F.commitLine + 1, F.lineOfId + 1);
    // (passed over, it moves nothing: the line's next swap is keyed from the frame the judge pressed it from, never the answer's -- a
    // frame late is a panel its own three has locked)
    // (save where the decision judged that line lost before its payoff and no three of it is yet made: a set-up three the board does not
    // live to see paid is not begun -- the answer is taken. A three made is paid: the owner, zero wasted threes)
    int owesMade = F.commitLet; for (int i = 0; committedOn && i < F.nw3 && !owesMade; i++) owesMade = sameLine(F.w3[i].lid, F.commitLine + 1);
    // (and where the board needs another line (commitVoid 2: answer.c THE BOARD'S SAVE OVER THE COMMITMENT) the answer is taken though the
    // three is made -- that three, its line put down, counted a save)
    int voids = a.commitVoid == 2 || (a.commitVoid && !owesMade);
    if (committedOn && lineToCome() && !voids) {
      F.committed++;
      // (THE LINE AS THE LATEST JUDGE PRESSES IT: an answer that carries the committed line on -- its swap the line's next, its hand the
      // line's rest -- judged it on the board as it stands; where it presses a swap sooner than the line in hand was judged to, that swap
      // is keyed from the answer's frame: the line kept, its timing the newest judge's -- run 26728 combo_storm 8, 14461: the extend
      // in progress judged pressed from 14461 and 14475, keyed from 14469 and 14483 as judged at 14350, pressed 14482 and 14486 with the
      // window at 9, the board lost at 14486)
      if (a.kind == 1 && F.lineN == a.nhand + 1 && a.move == F.line[0]) {
        int same = 1; for (int i = 0; i < a.nhand && same; i++) same = a.hand[i] == F.line[i + 1];
        if (same) { int moved = 0;
          if (at < F.lineAt[0]) { F.lineAt[0] = at; moved = 1; }
          for (int i = 0; i < a.nhand; i++) if (a.handAt[i] > 0 && a.handAt[i] < F.lineAt[i + 1]) { F.lineAt[i + 1] = a.handAt[i]; moved = 1; }
          if (moved && F.loggedSooner < 40) { char l[112]; snprintf(l, sizeof l, "LINESOONER %d line=%d first=%d", F.now, F.commitLine + 1, F.lineAt[0]); flog(l); F.loggedSooner++; } } }
      // (each passed over, the first few hundred: the answer's frame, what it said of the commitment, whether the line's three is made)
      if (F.committed <= 200) { char l[112]; snprintf(l, sizeof l, "GAMBITCP %d at=%d cv=%d made=%d line=%d", F.now, at, a.commitVoid, owesMade, F.commitLine + 1); flog(l); }
      continue;
    }
    if (committedOn && voids) {
      F.commitVoided++; F.commitUntil = 0; committedOn = 0;
      if (owesMade) for (int i = 0; i < F.nw3; i++) if (sameLine(F.w3[i].lid, F.commitLine + 1)) F.w3[i].save = 1;
      // (and its three pressed but not yet matched -- the clear is seen frames after the swap: a save when it is)
      if (owesMade && a.commitVoid == 2) { F.voidSaveLid = F.commitLine + 1; F.voidSaveUntil = F.now + CLEAR_WAIT; }
      if (F.commitVoided <= 200) { char l[112]; snprintf(l, sizeof l, "GAMBITCV %d line=%d lineN=%d need=%d made=%d", F.now, F.commitLine + 1, F.lineN, a.commitVoid, owesMade); flog(l); }
      // (and its threes no longer told paid: the decision found the line's payoff does not come before its board is lost -- each three
      // of it still to press is the guard's to test itself, planFollows, never passed on the word of the answer that began it)
      F.lineWastes = 0;
      for (int i = 0; i < PLANN; i++) if (F.planAt[i] != NUL && F.plan[i].lid == F.commitLine + 1) F.plan[i].save = 0;
    }
    if (F.commitUntil && (!committedOn || !lineToCome())) F.commitUntil = 0;
    // (THE MOVE IN HAND: a hold the clock left no time to judge for is no answer -- the line already in hand, or else the last answer's
    // line that lives and is no hold, is played on, from the frame it was asked for, each swap checked by the keys it makes)
    if (a.kind == 0 && a.empty) {
      F.st.starved++;
      if (F.nalt && F.altMode != modeOn(at)) F.nalt = 0;
      // (and never on a board that is gone: a swap pressed from the frame the move in hand was judged for on -- its own answer's, or the
      // line in progress's -- leaves a board that move was never judged on, its first swap perhaps one already pressed: run 26602
      // combo_storm 1, 7000, a break of 16 three swaps in, the move in hand of 6986 pressed from 8,4 -- the break's own first swap, taken
      // back -- the break lost at 3, the board at 7018)
      if (F.nalt && F.lastPressAt >= F.altAt) {
        if (F.loggedAltStale < 20) { char l[96]; snprintf(l, sizeof l, "ALTSTALE %d judged=%d pressed=%d", at, F.altAt, F.lastPressAt); flog(l); F.loggedAltStale++; }
        F.nalt = 0;
      }
      if (!F.lineN && F.nalt) { F.lineMode = F.altMode; F.lineGuardAll = F.altGuardAll; F.lineTap = 0; F.lineKept = 0; F.lineN = F.nalt; F.lineAsked = F.altAsked; F.lineQAt = 0; for (int i = 0; i < F.nalt; i++) { F.line[i] = F.alt[i]; F.lineAt[i] = 0; } F.nalt = 0; F.haveLineOf = 0; }
      if (F.lineN) { if (F.nextAt < at) F.nextAt = at; if (follow()) { F.st.inHand++; continue; } }
      // (and nothing in hand to follow: the keys already planned -- the rest of the line in progress, every swap of it made keys -- are
      // pressed on as they are, never cleared for a hold nobody judged)
      { int planned = 0; for (int32_t t = at; t < at + F.window && !planned; t++) { Planned *p = planOf(t); planned = p && p->bits; }
        if (planned) { F.st.inHand++; continue; } }
    }
    if (!a.empty) { F.altMode = modeOn(a.at); F.altAt = a.at; F.altGuardAll = a.guardAll; F.altAsked = F.pPosted; F.nalt = a.nalt; for (int i = 0; i < a.nalt; i++) F.alt[i] = a.alt[i]; }
    int kind = a.kind == 1 ? MK_SWAP : a.kind == 2 ? MK_RAISE : MK_HOLD;
    // (A RAISE PUT OFF: nothing pressed until the frame the stack takes it, then the raise held for its rows -- the keys made here, as a
    // raise's are, on the board as it will be then. The questions go on meanwhile, from the frame after this answer's: the wait is the
    // board's, and what lands in it is the next decision's to see -- an answer before the raise is due takes its keys' place)
    if (a.kind == 2 && a.raiseWait > 0) {
      raiseKeys(&a, &k);
      clearBy = "raise"; planClearFrom(at);
      F.nextAt = at + 1;
      at += a.raiseWait;
      F.st.played++;
      for (int i = 0; i < k.n; i++) planSet(at + i, (Planned){ k.ins[i], k.hl[i], k.hs[i], 0, 0, F.pPosted });
      F.lastHold = a.holdLives; F.lastBrk = a.brk; F.lastUrgent = a.urgent; F.havePace = 1; F.lastLive = a.live;
      memcpy(F.knew, F.pKnew, sizeof(Arrival) * (unsigned long)F.pNknew); F.nknew = F.pNknew;
      lineEnds(END_RAISE); F.lineN = 0; F.haveLineOf = 0;
      continue;
    }
    // (A HOLD WALKS THE CURSOR TO THE NEXT WORK: where the best line that is no hold begins, with the window to spare -- AIM_RESERVE actions
    // kept -- and the cursor two cells or more from it; nothing swapped, the board the same)
    int aimed = 0;
    // (never ahead of a line handed on judged pressed later: its walk was judged from the cursor as the hold leaves it -- a step aimed
    // before it walks a cell short, and its swap is pressed frames before the judge pressed it; set 86 factory 1, a link pressed 3 early
    // and a 6 come down a 2)
    if (a.kind == 0 && a.aim && !a.empty && allowanceAt(at) >= AIM_RESERVE && !(a.nhand && a.handAt[0] > at) &&
        iabs(F.pBoard->curRow - CR(a.aim)) + iabs(F.pBoard->curCol - CC(a.aim)) >= 2 &&
        keysOf(F.pBoard, F.pHoldLeft, F.pHoldStarted, F.pArr, F.pNarr, MK_GO, CR(a.aim), CC(a.aim), &k) && k.n > 0) { aimed = 1; F.st.aimed++; }
    if (!aimed && !(a.kind == 2 ? raiseKeysOn(&a, F.pBoard, F.pHoldLeft, F.pHoldStarted, F.pArr, F.pNarr, &k)
                                : keysOf(F.pBoard, F.pHoldLeft, F.pHoldStarted, F.pArr, F.pNarr, kind, a.kind == 1 ? CR(a.move) : 0, a.kind == 1 ? CC(a.move) : 0, &k))) {
      F.st.refused++;
      if (F.loggedRefused < LOGGED_MAX) { char l[160]; snprintf(l, sizeof l, "REFUSED answer for %d taken at %d: no keys press %d,%d there within a reaction", a.at, F.now, CR(a.move), CC(a.move)); flog(l); F.loggedRefused++; }
      continue;
    }
    // (A LINE JUDGED PRESSED LATER: its hold lasts until the line's first swap is due, not a reaction -- the swap pressed on the frame it
    // was judged pressed from)
    if (a.kind == 0 && a.nhand && a.handAt[0] > at) k.n = imin(k.n, a.handAt[0] - at);
    F.st.played++;
    pressTap = a.tap;
    walkKeys(&k, at, F.pBoard);
    if (!keysFit(at, &k)) {
      F.st.guarded++;
      if (F.loggedRefused < LOGGED_MAX) { char l[160]; snprintf(l, sizeof l, "GUARDED answer for %d taken at %d: its %d keys do not fit the input allowance", a.at, F.now, k.n); flog(l); F.loggedRefused++; }
      continue;
    }
    F.st.heldWalks += k.held;
    if (a.kind == 1) F.st.swaps++;
    clearBy = "answer"; planClearFrom(at); F.keyQAt = a.at;
    if (a.kind == 1 && F.loggedKeys < LOGGED_KEYS) { char l[160]; snprintf(l, sizeof l, "GAMBITK %d judged=%d cur=%d,%d sw=%d,%d keys=%d press=%d q=%d taken=%d", at, at, F.pBoard->curRow, F.pBoard->curCol, CR(a.move), CC(a.move), k.n, at + k.n - 1, F.pPosted, F.now); flog(l); F.loggedKeys++; }
    for (int i = 0; i < k.n; i++) planSet(at + i, (Planned){ k.ins[i], k.hl[i], k.hs[i], a.kind == 1, a.wastes, F.pPosted, a.play >= 0 ? a.play + 1 : 0, a.kind == 1 ? a.id + 1 : 0, 0 });
    { LineRec *o = F.haveLineOf ? lineRec(F.lineOfId + 1) : 0;
      // (an answer whose swap is the one the line in progress would press next carries that line on, whatever it is called)
      lineEnds(a.kind == 1 && o && F.lineN > 0 && a.move == F.line[0] ? END_ON : a.ended);
      // (and an answer that holds now and hands its line on -- a line waiting for its board, carry_wait -- is that line's record too: its
      // swaps are keyed as the line's, from its second place (follow), and the line it carries on is linked to it -- without it the
      // guard finds no line going on and refuses the three the judge saw it pay)
      if (a.kind == 1 || a.nhand > 0) { LineRec *r = &lineRecs[a.id % LINE_RECS]; r->id = a.id + 1; r->q = a.at; r->total = a.nhand + 1; r->pressed = a.kind == 1 ? 0 : 1; r->why = 0; r->next = 0; r->dropped = 0;
        if (o && o->why == END_ON && o != r) { o->next = r->id; r->acts = r->inh = o->acts; } else r->acts = r->inh = 0; } }
    F.nextAt = at + k.n;
    if (a.kind == 1) { F.lastSwapEnd = F.nextAt; F.haveSwapEnd = 1; }
    F.lastHold = a.holdLives; F.lastBrk = a.brk; F.lastUrgent = a.urgent; F.havePace = 1; F.lastLive = a.live;
    memcpy(F.knew, F.pKnew, sizeof(Arrival) * (unsigned long)F.pNknew); F.nknew = F.pNknew;
    F.lineWastes = a.wastes; F.linePlay = a.play >= 0 ? a.play + 1 : 0;
    unseenOf(F.pBoard);
    F.noKeyTries = 0; F.noKeyClear = 0;
    F.lineN = a.nhand; F.lineAsked = F.pPosted; F.lineQAt = a.at; F.lineMode = modeOn(a.at); F.lineGuardAll = a.guardAll; F.lineTap = a.tap; F.lineKept = a.lineKept; for (int i = 0; i < a.nhand; i++) { F.line[i] = a.hand[i]; F.lineAt[i] = a.handAt[i]; }
    F.haveLineOf = 1; F.lineOfId = a.id; F.lineOfPressed = 0; F.lineOfSwap = a.kind == 1; F.lineOfMoved = 0;
    // (a line making a set-up three its own swaps pay off is committed to from the answer taken -- answers are taken ahead of the frames
    // they press from, so the next is in hand before the three is made: COMMIT_AHEAD frames to its last swap, COMMIT_FOR once the guard
    // lets the three through (wastedSwap))
    if (a.kind == 1 && a.wastes == 2 && a.nhand > 0 && !(F.commitUntil > F.now && sameLine(F.commitLine + 1, a.id + 1))) { F.commitLine = a.id; F.commitUntil = at + k.n + COMMIT_AHEAD; F.commitLet = 0; }
  }
}
// The frame the line's next swap is pressed from: where the plan ends, or later when it was judged pressed later.
static int32_t lineDue(void) { return imax(F.nextAt, F.lineAt[0]); }
// (the mode in force at frame `at`, the schedule read from the opener's end as every decision reads it: answer.c modeAt)
static int32_t modeOn(int32_t at) { return modeAt(at - F.modeFrom); }
// The line behind the move, its next swap played from the frame it is due, on the board predicted for then.
// (a line it cannot press on is dropped, and the run's log says why)
// (THE LINE THE BOARD DROPPED: a line whose next swap has no key left planned once a board not foreseen cleared the plan is marked,
// and if it then ends not played out it ends as END_DROPPED -- whatever the next answer says, the board took it, not the answer)
static int32_t swapsPlanned(const LineRec *r);
static void boardTookLine(void) {
  LineRec *r = F.haveLineOf ? lineRec(F.lineOfId + 1) : 0;
  if (!r || r->why || r->pressed >= r->total || swapsPlanned(r)) return;
  r->dropped = 1;
}
// (A LINE'S SWAPS STILL COMING: those whose keys are planned and not yet pressed -- an answer comes ahead of the frame it is for, and the
// line before it is ended while its last keys are still to press)
static int32_t swapsPlanned(const LineRec *r) {
  uint32_t seen = 0;
  for (int i = 0; i < PLANN; i++) if (F.planAt[i] != NUL && F.plan[i].swap && F.plan[i].lid == r->id && F.plan[i].idx < 32) seen |= 1u << F.plan[i].idx;
  int32_t n = 0; while (seen) { n += seen & 1; seen >>= 1; }
  return n;
}
static void lineEnds(int32_t why) {
  LineRec *r = F.haveLineOf ? lineRec(F.lineOfId + 1) : 0;
  if (r && !r->why) {
    r->why = why > 0 && why < NEND ? why : END_NOTCARRIED;
    int32_t done = r->pressed + swapsPlanned(r);
    if (r->why != END_ON && r->dropped && done < r->total) r->why = END_DROPPED;
    if (r->why != END_ON && done < r->total) F.st.actsLost[r->why] += r->acts;
    // (THE LINE NOT PLAYED OUT, one line each (GAMBITE): the frame, what ended it, its swaps pressed of its total, the actions charged
    // to it, those it took over from the line it carried on, and its kind -- the actions of its own are the walk spent on it alone. A
    // line whose swaps not pressed are all still planned is played out)
    if (r->why != END_ON && done < r->total) { char l[120]; snprintf(l, sizeof l, "GAMBITE %d %d %d/%d %d %d", F.now, r->why, r->pressed, r->total, r->acts, r->inh); flog(l); }
    // (and one owing a three, ended before its payoff: the commitment it was under and the swaps it had left -- GAMBITEO)
    if (r->why != END_ON && done < r->total) {
      int owes = 0; for (int i = 0; i < F.nw3 && !owes; i++) owes = sameLine(F.w3[i].lid, F.lineOfId + 1);
      if (owes) { char l[120]; snprintf(l, sizeof l, "GAMBITEO %d why=%d commit=%d/%d lineN=%d", F.now, r->why, F.commitLine + 1, F.commitUntil - F.now, F.lineN); flog(l); }
    }
  }
}
static int lineDropped(int32_t due, const char *why, int32_t code) {
  lineEnds(code);
  if (F.loggedRefused < LOGGED_MAX) { char l[160]; snprintf(l, sizeof l, "LINE dropped at %d (due %d, %d left): %s", F.now, due, F.lineN, why); flog(l); F.loggedRefused++; }
  F.lineN = 0; return 0;
}
// Whether either panel of the swap at (r, c) is in a clear: flashing, popping, or popped and not yet gone.
static int pairClearing(const Board *b, int r, int c) {
  if (!b || r < 0 || r >= b->nrows || c < 1 || c + 1 > W) return 0;
  for (int k = 0; k < 2; k++) { int32_t st = b->p[r][c + k].f[STATE]; if (st == MATCHED || st == POPPING || st == POPPED) return 1; }
  return 0;
}
// Whether keys press the swap mv from some frame of the `span` after `due`, each look waiting PRESS_WAIT frames for its pair as the judge
// does (core/nodes.h pressWalk) -- on the board the plan leaves then, and that board still alive a look past the one that presses it.
static int keysWithin(int32_t mv, int32_t due, int32_t span) {
  static Keys k2;
  for (int32_t d = PRESS_WAIT; d <= span + PRESS_WAIT; d += PRESS_WAIT) {
    int32_t hl, hs;
    if (!predict(F.expect, due + d, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, F.pr, &hl, &hs) || F.pr->gameOverClock > 0) return 0;
    keyWaitAny = 1;
    int ok = keysOf(F.pr, hl, hs, F.prPend, F.nprPend, MK_SWAP, CR(mv), CC(mv), &k2);
    keyWaitAny = 0;
    if (ok) return predict(F.expect, due + d + 2 * PRESS_WAIT, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, F.pr, &hl, &hs) && F.pr->gameOverClock <= 0;
  }
  return 0;
}
static int follow(void) {
  static Keys k;
  if (!F.lineN) return 0;
  int32_t due = imax(lineDue(), F.now + 1);
  // (a line already begun is finished across a switch of the mode -- the owner: a break begun is finished; r1393, 4078: a break put down
  // after one of its three swaps for the switch, the walk to it spent for nothing -- and so is a line the board's life hangs on, begun or
  // not: one that breaks garbage, lives, or outlives the hold by a break's time; breaking garbage and surviving are every mode's. 4538
  // combo_storm 3 and 4, a break due 13 and 18 frames on, and 4551 combo_storm 1, a chain the board lived on, each dropped at the switch
  // and the board lost. Any other line not begun is dropped, the new mode plans its own)
  if (modeOn(due) != F.lineMode) {
    const LineRec *r = F.haveLineOf ? lineRec(F.lineOfId + 1) : 0;
    if (!(r && r->pressed > 0) && !F.lineKept) return lineDropped(due, "another mode", END_MODE);
    F.lineMode = modeOn(due);
  }
  // (THE LINE AS JUDGED: a swap keyed later than the judge pressed it from is pressed on a board the judge never judged -- counted, and
  // the first few logged; plans/gambit-goal.md, the truth)
  if (F.lineAt[0] > 0 && due > F.lineAt[0]) {
    F.st.behind++; F.st.behindWorst = imax(F.st.behindWorst, due - F.lineAt[0]);
    if (F.loggedRefused < LOGGED_MAX) { char l[160]; snprintf(l, sizeof l, "LINE behind at %d: %d,%d keyed from %d, judged from %d", F.now, CR(F.line[0]), CC(F.line[0]), due, F.lineAt[0]); flog(l); F.loggedRefused++; }
  }
  int32_t mv = F.line[0], hl, hs;
  if (!predict(F.expect, due, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, F.pr, &hl, &hs)) return lineDropped(due, "no board predicted", END_NOBOARD);
  // (A LINE OWING ITS THREE WAITS FOR ITS NEXT SWAP: panels a moment from pressable -- landing, swapping -- are pressed a frame or a few
  // later rather than the line, and the three it was made for, dropped)
  // (and A LINE WAITING FOR ITS OWN THREE'S CLEAR, keyed as the judge presses it: walked to now and pressed the first frame its pair is
  // free -- core/nodes.h pressWalk -- never walked to only once the clear is done, a walk's frames after the panels above have fallen)
  int owes = 0; for (int i = 0; i < F.nw3 && !owes; i++) owes = F.haveLineOf && sameLine(F.w3[i].lid, F.lineOfId + 1);
  int clearing = owes && pairClearing(F.pr, CR(mv), CC(mv));
  // (and keyed a frame or a few behind it -- the swap before ran its keys past the judged frame -- within a reaction: the pair the judge
  // waited for is free on the same frame, and a line owing its three put down for want of a wait is that three wasted)
  keyWaitAny = (F.lineAt[0] > 0 && due <= F.lineAt[0] + F.reaction) || clearing;
  int keyed = keysOf(F.pr, hl, hs, F.prPend, F.nprPend, MK_SWAP, CR(mv), CC(mv), &k);
  keyWaitAny = 0;
  if (!keyed) {
    // (A SWAP NO WAIT PRESSES IN TIME: a pair in a clear the judge never saw -- the colours under the garbage it broke shown since -- that
    // no keys press at any frame of the wait below with the board alive a while after, is no line to wait on with every answer passed
    // over: dropped at once, and the answers taken. One that frees in time is waited for: its threes made are paid)
    if (clearing && !F.noKeyClear && !keysWithin(mv, due, CLEAR_WAIT)) { F.noKeyTries = 0; return lineDropped(due, "no keys press it while its pair clears", END_NOKEYS); }
    // (a pair in a clear -- the line's own three, flashing -- is pressable once it pops: waited for, CLEAR_WAIT at most)
    if (clearing && F.noKeyClear < CLEAR_WAIT) { F.noKeyClear++; F.st.clearWaits++; F.nextAt = due + 1; return 0; }
    if (owes && F.noKeyTries < NOKEY_TRIES) { F.noKeyTries++; F.nextAt = due + 1; return 0; }
    F.noKeyTries = 0; F.noKeyClear = 0;
    return lineDropped(due, "no keys press it", END_NOKEYS);
  }
  F.noKeyTries = 0; F.noKeyClear = 0;
  if (F.pending) abortTo(F.pId);
  F.pending = 0;
  pressTap = F.lineTap;
  walkKeys(&k, due, F.pr);
  int left = allowanceAt(due), need = actionsFor(F.pr->curRow, F.pr->curCol, CR(mv), CC(mv), left);
  F.st.winChecked++;
  if (!keysFit(due, &k)) { F.st.guarded++; F.st.winShort++; F.st.winShortWorst = imax(F.st.winShortWorst, need - left); return lineDropped(due, "its keys do not fit", END_NOFIT); }
  if (need > left) { F.st.winShort++; F.st.winShortWorst = imax(F.st.winShortWorst, need - left); return lineDropped(due, "its walk is over the allowance", END_OVERWALK); }
  F.st.heldWalks += k.held;
  // (EVERY SWAP KEYED, ONE LINE (GAMBITK): the frame its keys begin, the frame the judge pressed it from (0 none), the cursor then, the
  // swap, its keys -- its press the last of them -- and the decision whose line it is: a press later than the judge's is read off here)
  if (F.loggedKeys < LOGGED_KEYS) {
    // (and the keys already planned from now to its first, as bits a frame, and the cursor now: what moves the cursor before it)
    char ks[64]; int kn = 0; for (int32_t t = F.now; t < due && kn < 60; t++) { Planned *p = planOf(t); kn += snprintf(ks + kn, sizeof ks - kn, "%x", p ? p->bits & 0xf : 0); } ks[kn] = 0;
    char l[240]; snprintf(l, sizeof l, "GAMBITK %d judged=%d cur=%d,%d sw=%d,%d keys=%d press=%d q=%d now=%d curNow=%d,%d before=%s", due, F.lineAt[0], F.pr->curRow, F.pr->curCol, CR(mv), CC(mv), k.n, due + k.n - 1, F.lineAsked, F.now, F.truth ? F.truth->curRow : -1, F.truth ? F.truth->curCol : -1, ks); flog(l); F.loggedKeys++; }
  F.keyQAt = F.lineQAt;
  for (int i = 0; i < k.n; i++) planSet(due + i, (Planned){ k.ins[i], k.hl[i], k.hs[i], 1, F.lineWastes, F.lineAsked, F.linePlay, F.lineOfId + 1, F.lineOfPressed + 1 });
  F.nextAt = due + k.n;
  F.lastSwapEnd = F.nextAt; F.haveSwapEnd = 1;
  memmove(F.line, F.line + 1, sizeof(int32_t) * (unsigned long)(F.lineN - 1)); memmove(F.lineAt, F.lineAt + 1, sizeof(int32_t) * (unsigned long)(F.lineN - 1)); F.lineN--;
  F.lineOfPressed++;
  F.st.followed++;
  return 1;
}

// ---------------------------------------------------------------- the attacks made, counted off the board shown
// A match of 4 or more is a combo when it is a clear of its own; a chain is counted at its longest when it ends.
// (a panel out of garbage keeps the garbage's id: every id seen as garbage is kept)
#define WASG (1 << 20)
static uint8_t wasGarbage[WASG];
static int movesOn(const Board *b, const int32_t *fresh, int nfresh, int broke);
// A THREE THAT SETS UP (the owner: a three is no waste only where it truly sets something up; everything else is wasted): a swap's three
// that breaks nothing and is no link of a chain waits FOLLOW_FOR frames for its line's payoff -- a break by a swap of its own line (the line
// it was pressed in, or one that line was carried on as), a chain a three of its own line begins, or a chain or a combo of four or more
// its line's swap makes. It set that payoff up only where the payoff's clears -- a chain's with the clear that began it -- hold a panel the
// three dropped: one above its cells when it cleared, under no garbage (threeCells) -- through. A payoff of another line, or one that holds
// no panel the three dropped, leaves it unused, and a three no payoff comes for is wasted; both are wasted threes. A three that begins a chain is a link (open ones
// dropped). Which threes wait, and when they stop waiting, is the same whatever they are counted: the line owing its three is pressed as before
static int sameLine(int32_t from, int32_t lid) {
  const LineRec *r = lineRec(from);
  for (int hop = 0; r && hop < LINE_RECS; hop++) { if (r->id == lid) return 1; if (r->why != END_ON || !r->next) return 0; r = lineRec(r->next); }
  return 0;
}
// (THE LINE STILL TO COME: swaps of it not yet keyed, or keyed and not yet pressed)
static int lineToCome(void) {
  const LineRec *r = F.haveLineOf ? lineRec(F.lineOfId + 1) : 0;
  return F.lineN > 0 || (r && swapsPlanned(r) > 0);
}
// (A LINE OWING ITS THREE: committed to it, its swaps still to come, and the three made -- let through by the guard, or still waiting
// for its payoff: the owner, a three made is paid)
static int owedMade(int32_t now) {
  if (!(F.commitUntil > now && F.haveLineOf && lineToCome() && sameLine(F.commitLine + 1, F.lineOfId + 1))) return 0;
  int made = F.commitLet;
  for (int i = 0; i < F.nw3 && !made; i++) made = sameLine(F.w3[i].lid, F.commitLine + 1);
  return made;
}
static int usedBy(int i, const int32_t *pay, int npay) {
  for (int q = 0; q < npay; q++) for (int g = 0; g < F.w3[i].ngap; g++) if (pay[q] == F.w3[i].gap[g]) return 1;
  return 0;
}
static void gapAdd(int i, int32_t id) {
  if (id == NUL) return;
  for (int t = 0; t < 3; t++) if (F.w3[i].tid[t] == id) return;
  for (int g = 0; g < F.w3[i].ngap; g++) if (F.w3[i].gap[g] == id) return;
  if (F.w3[i].ngap < 48) F.w3[i].gap[F.w3[i].ngap++] = id;
}
static void threeOpen(int32_t lid, int32_t now, int32_t save) {
  if (!save && F.voidSaveLid && now <= F.voidSaveUntil && sameLine(lid, F.voidSaveLid)) save = 1;
  if (F.nw3 == 16) { if (F.w3[0].save) F.st.saved++; else F.st.wasted++; memmove(F.w3, F.w3 + 1, sizeof F.w3[0] * 15); F.nw3--; }
  F.w3[F.nw3].lid = lid; F.w3[F.nw3].until = now + FOLLOW_FOR; F.w3[F.nw3].open = 1; F.w3[F.nw3].save = !!save; F.w3[F.nw3].log[0] = 0; F.nw3++;
}
// (the three just opened: its panels, and the panels it drops -- above each of its cells up to the first garbage)
static void threeCells(const Board *b, const int32_t *ids) {
  int i = F.nw3 - 1;
  for (int t = 0; t < 3; t++) F.w3[i].tid[t] = ids[t];
  F.w3[i].ngap = 0;
  for (int r = 1; r < b->nrows; r++) for (int c = 1; c <= W; c++) for (int t = 0; t < 3; t++) if (b->p[r][c].f[ID] == ids[t])
    for (int u = r + 1; u < b->nrows; u++) {
      const int32_t *f = b->p[u][c].f;
      if (f[ISGARBAGE]) break;
      if (f[COLOR] > 0) gapAdd(i, f[ID]);
    }
}
static void threesOpenDrop(void) { int k = 0; for (int i = 0; i < F.nw3; i++) if (!F.w3[i].open) F.w3[k++] = F.w3[i]; F.nw3 = k; }
static int threesSettle(void) {
  int took = 0;
  for (int i = 0; i < F.nw3; i++) if (F.w3[i].open) { F.w3[i].open = 0; took = 1; }
  return took;
}
// (an unused three is logged as a wasted one is, its line ending " unused=<the payoff's frame>:<x a chain, b a break>:<the panels it
// dropped>" -- 0 dropped: no payoff could have used it)
static void threeThrough(int32_t lid, const int32_t *pay, int npay, char kind) {
  int k = 0;
  for (int i = 0; i < F.nw3; i++) {
    if (!sameLine(F.w3[i].lid, lid)) { F.w3[k++] = F.w3[i]; continue; }
    if (usedBy(i, pay, npay)) { F.st.through++; continue; }
    F.st.unused++;
    if (F.w3[i].log[0] && F.loggedWasted < 400) { char l[sizeof F.w3[0].log + 48]; snprintf(l, sizeof l, "%s unused=%d:%c:%d", F.w3[i].log, F.now, kind, F.w3[i].ngap); flog(l); F.loggedWasted++; }
  }
  F.nw3 = k;
  if (F.commitUntil && sameLine(F.commitLine + 1, lid)) F.commitUntil = 0;   // (paid off: the line is the decisions' again)
}
static void threesDue(int32_t now) {
  int k = 0;
  for (int i = 0; i < F.nw3; i++) {
    if (F.w3[i].open || now < F.w3[i].until) { F.w3[k++] = F.w3[i]; continue; }
    // (a three the board needed not to die, its line paying nothing after it: counted a save, apart from the others -- the summary counts
    // it a wasted three all the same (the owner: not even saves) -- and logged as they are)
    if (F.w3[i].save) { F.st.saved++; if (F.w3[i].log[0] && F.loggedWasted < 400) { flog(F.w3[i].log); F.loggedWasted++; } continue; }
    F.st.wasted++;
    if (F.w3[i].log[0] && F.loggedWasted < 400) { flog(F.w3[i].log); F.loggedWasted++; }
  }
  F.nw3 = k;
}
static void countAttacks(const Board *b) {
  static int32_t now[MAXROWS * W], freshIds[MAXROWS * W], gNow[MAXROWS * W];
  int nn = 0, fresh = 0, fromGarbage = 0, gm = 0, gFresh = 0;
  for (int r = 1; r < b->nrows; r++) for (int c = 1; c <= W; c++) {
    const int32_t *f = b->p[r][c].f;
    if (f[ISGARBAGE] && f[ID] != NUL) wasGarbage[f[ID] & (WASG - 1)] = 1;
    if (f[ISGARBAGE] && f[STATE] == MATCHED) {
      gm++;
      if (f[ID] != NUL) { int seen = 0; for (int i = 0; i < F.ngIds && !seen; i++) seen = F.gIds[i] == f[ID]; if (!seen) gFresh++; gNow[gm - 1] = f[ID]; } else gNow[gm - 1] = NUL;
    }
    if (f[STATE] == MATCHED && !f[ISGARBAGE] && f[COLOR] > 0) {
      now[nn++] = f[ID];
      int seen = 0;
      for (int i = 0; i < F.nmatched && !seen; i++) seen = F.matchedIds[i] == f[ID];
      if (!seen) { freshIds[fresh++] = f[ID]; if ((f[ID] != NUL && wasGarbage[f[ID] & (WASG - 1)]) || (f[FELL] != NUL && f[FELL] > 0)) fromGarbage++; }
    }
  }
  memcpy(F.matchedIds, now, sizeof(int32_t) * (unsigned long)nn); F.nmatched = nn;
  // (a break begun this frame: a garbage cell matched that was not last frame -- another break's cells still flashing hide no new one)
  int brokeNow = gFresh > 0 || gm > F.gMatched;
  memcpy(F.gIds, gNow, sizeof(int32_t) * (unsigned long)gm); F.ngIds = gm;
  int bySwap = movesOn(b, freshIds, fresh, brokeNow); F.gMatched = gm;
  int32_t cc = b->chainCounter;
  // (a clear of three with no garbage broken waits: a chain it starts makes it a link, and it was no waste)
  // (wasted: a swap's -- a panel a followed swap moved is in it; wastedAlone: the stack's own, panels out of garbage or fallen)
  // (counted once its clear and every panel falling from it have settled: a three's chain comes after it pops)
  // (and a chain a line's own three begins pays every three of that line still waiting, as its break does: the owner, a three that sets
  // up a chain is not wasted)
  if (cc >= 2) {
    F.pendThree = F.pendThreeAlone = F.pendSave = 0; F.pendLog[0] = 0;
    int32_t lids[16]; int nl = 0;
    // (the chain's clears: its link and the three that began it)
    static int32_t pay[MAXROWS * W + 48]; int np = 0;
    for (int q = 0; q < fresh; q++) pay[np++] = freshIds[q];
    for (int i = 0; i < F.nw3 && nl < 16; i++) if (F.w3[i].open) { lids[nl++] = F.w3[i].lid; for (int t = 0; t < 3; t++) pay[np++] = F.w3[i].tid[t]; }
    threesOpenDrop();
    for (int i = 0; i < nl; i++) threeThrough(lids[i], pay, np, 'x');
  }
  threesDue(b->clock);
  if (cc == 0 && (F.pendThree || F.pendThreeAlone || F.pendSave) && !hasActivePanels((Board *)b)) {
    // (a swap's three waiting for its line's break is logged when it is counted wasted, threesDue: one no record took has gone through)
    if (threesSettle() || F.pendLogWaits) F.pendLog[0] = 0;
    F.st.wastedAlone += F.pendThreeAlone; F.pendThree = F.pendThreeAlone = F.pendSave = 0;
    if (F.pendLog[0] && F.loggedWasted < 400) {
      flog(F.pendLog);
      // (the first few with the board their swap was pressed on: GAMBITX <frame pressed>)
      if (F.loggedWasted < 24) for (int i = 0; i < SWAPRING; i++) if (swapRing[i] && swapRingAt[i] == F.pendSwapAt) dumpBoard("GAMBITX", swapRingAt[i], swapRing[i], 0, 0, -1);
      F.loggedWasted++;
    }
    F.pendLog[0] = 0;
  }
  // (a chain or a combo of four or more made by a swap: every three waiting stops waiting -- set up by it only where it is its own line's and
  // clears a panel the three dropped)
  if (bySwap && (fresh >= 4 || cc >= 2) && fresh > 0) {
    for (int i = 0; i < F.nw3; i++) { if (sameLine(F.w3[i].lid, F.matchLid) && usedBy(i, freshIds, fresh)) F.st.through++; else F.st.unused++; }
    F.nw3 = 0; F.commitUntil = 0;
  }
  if (fresh == 3 && cc < 2 && brokeNow && bySwap) {
    F.st.threeBroke++;
    // (each logged, the first few hundred: GAMBIT3 <frame> <the frame its swap was pressed> -- the decision that pressed it is the last before)
    if (F.loggedThreeBroke < 400) { char l[64]; snprintf(l, sizeof l, "GAMBIT3 %d %d", b->clock, F.matchAt); flog(l); F.loggedThreeBroke++; }
  }
  if (fresh == 3 && cc < 2 && !brokeNow) {
    if (bySwap) { if (F.matchSave) F.pendSave++; F.pendThree++; threeOpen(F.matchLid, b->clock, F.matchSave); threeCells(b, freshIds); } else F.pendThreeAlone++;   // (a save waits for its line as any three: paid by it, counted through)
    // (each logged, the first few hundred: where, and the swap it came of -- to find what pressed it; a swap's three waiting for its
    // line keeps its own line, logged if it is counted wasted)
    if (F.loggedWasted < 400 && (!F.pendLog[0] || bySwap)) {
      static char l[sizeof F.pendLog]; int k = snprintf(l, sizeof l, "GAMBITW %d three", b->clock);
      for (int r = 1; r < b->nrows; r++) for (int c = 1; c <= W; c++) { const int32_t *f = b->p[r][c].f; for (int q = 0; q < fresh; q++) if (f[ID] == freshIds[q] && k < (int)sizeof l) k += snprintf(l + k, sizeof l - (unsigned long)k, " %d,%d", r, c); }
      // (touch: a garbage cell beside one of its cells -- a three beside garbage breaks it, whatever frame the garbage is matched on)
      int touch = 0;
      for (int r = 1; r < b->nrows; r++) for (int c = 1; c <= W; c++) {
        const int32_t *f = b->p[r][c].f; int mine = 0;
        for (int q = 0; q < fresh; q++) if (f[ID] == freshIds[q]) mine = 1;
        if (!mine) continue;
        static const int DR[4] = { 1, -1, 0, 0 }, DC[4] = { 0, 0, 1, -1 };
        for (int d = 0; d < 4; d++) { int rr = r + DR[d], cc2 = c + DC[d]; if (rr >= 1 && rr < b->nrows && cc2 >= 1 && cc2 <= W && b->p[rr][cc2].f[ISGARBAGE]) touch = 1; }
      }
      if (k < (int)sizeof l) snprintf(l + k, sizeof l - (unsigned long)k, " by=%s swapAt=%d after=%d touch=%d save=%d guard=%d", bySwap ? "swap" : "alone", bySwap ? F.matchAt : -1, bySwap ? F.matchAfter : -1, touch, bySwap && F.matchSave ? 1 : 0, bySwap ? F.matchGuard : -1);
      if (bySwap && F.nw3 > 0) snprintf(F.w3[F.nw3 - 1].log, sizeof F.w3[0].log, "%s", l);
      if (!F.pendLog[0]) { memcpy(F.pendLog, l, sizeof F.pendLog); F.pendSwapAt = bySwap ? F.matchAt : -1; F.pendLogWaits = bySwap; }
    }
  }
  if (fresh > 0 && nn > fresh && !(cc > F.chainMax)) F.st.together++;
  // (the combo a second link follows is counted as the chain alone -- its size kept for the chain's line: dropCombo, log only)
  if (cc >= 2 && F.npendCombo) { for (int i = 0; i < F.npendCombo; i++) F.dropCombo = imax(F.dropCombo, F.pendCombo[i]); F.npendCombo = 0; }
  // (EVERY COMBO OF FIVE OR MORE, ONE LINE (GAMBITC): the frame it is counted on and its size -- the mode it was made in is the one the
  // decision before it was asked in: gambit_eights.js. EVERY ATTACK, ONE LINE (GAMBITA <frame> c <size> | x <chain> [c <the combo the chain took over>]): the mode's aim
  // read in the mode it was made in, gambit_summary.js)
  if (cc == 0 && F.npendCombo) {
    for (int i = 0; i < F.npendCombo; i++) {
      F.st.combo[imin(F.pendCombo[i], 63)]++;
      { char la[48]; snprintf(la, sizeof la, "GAMBITA %d c %d", F.now, F.pendCombo[i]); flog(la); }
      if (F.pendCombo[i] >= 5) { char l[48]; snprintf(l, sizeof l, "GAMBITC %d %d", F.now, F.pendCombo[i]); flog(l); }
    }
    F.npendCombo = 0;
  }
  if (fresh >= 4 && cc < 2 && F.npendCombo < 16) F.pendCombo[F.npendCombo++] = fresh;
  if (cc > F.chainMax) {
    if (cc >= 3) F.st.linkBy[fromGarbage ? LINK_GARBAGE : F.swapSince ? LINK_SWAP : LINK_ALONE][imin(cc, 31)]++;
    F.chainMax = cc; F.swapSince = 0;
  }
  if (cc == 0 && F.chainMax >= 2) { F.st.chain[imin(F.chainMax, 31)]++; char la[64]; if (F.dropCombo) snprintf(la, sizeof la, "GAMBITA %d x %d c %d", F.now, F.chainMax, F.dropCombo); else snprintf(la, sizeof la, "GAMBITA %d x %d", F.now, F.chainMax); flog(la); }
  if (cc == 0) { F.chainMax = 0; F.dropCombo = 0; }
}

// ---------------------------------------------------------------- every move on the way: what each swap pressed came to
// A swap pressed is followed by the ids of the panels it moves -- the two swapped, and those above them that fall in the MOVE_FALL
// frames after it -- until one of them is matched or MOVE_FOR frames pass: matched before the next swap is pressed, the swap cleared;
// after it, the swap set the clear up; a clear that breaks garbage, a break; none matched, a swap that did nothing.
// EVERY SWAP, ONE LINE (GAMBITM): the frame it was pressed, where, the kind of line, what it came to (c a clear, s a set-up, b a break,
// n nothing), its place in its line, the actions pressed for it since the swap before, what ended its line (front.c lineEnds; 0
// not yet), the ids of the two cells it swapped (0 none: a swap of the same two ids twice running is a swap back), and q= the frame of
// the decision that played its line (its GAMBITD line: the line's reason)
static void moveLog(const MoveOpen *m, char outcome) {
  const LineRec *r = lineRec(m->lid);
  char l[200]; snprintf(l, sizeof l, "GAMBITM %d %d,%d %s %c %d/%d %d %d %d %d q=%d", m->at, m->row, m->col, m->play > 0 && m->play <= NPLAYS ? PLAY_NAME[m->play - 1] : "-",
                        outcome, m->idx + 1, r ? r->total : 0, m->acts, r ? r->why : -1, m->pa, m->pb, r ? r->q : -1);
  flog(l);
}
static void noneOf(const MoveOpen *m) {
  moveLog(m, 'n');
  F.st.moveNone++; if (m->play > 0 && m->play <= NPLAYS) F.st.noneBy[m->play - 1]++;
  const LineRec *r = lineRec(m->lid);
  // (a line carried on is the same line: what became of it is what became of the last answer it was carried on as)
  int on = 0;
  for (int hop = 0; r && r->why == END_ON && r->next && hop < LINE_RECS; hop++) { const LineRec *n = lineRec(r->next); if (!n) break; r = n; on = 1; }
  if (r) {
    if (on ? r->pressed >= r->total || !r->why : m->idx >= r->total - 1) F.st.noneLast++;
    else if (!on && r->pressed > m->idx + 1) F.st.noneOn++;
    else { F.st.noneDropped++; F.st.noneWhy[r->why > 0 && r->why < NEND ? r->why : 0]++; }
  }
}
static void moveBegin(const Board *b, int32_t save, int32_t guard, int32_t play, int32_t lid, int32_t idx) {
  F.lastPressAt = b->clock;
  { int i = swapRingN++ % SWAPRING; if (!swapRing[i]) swapRing[i] = nb_new(); if (swapRing[i]) { cloneBoard(swapRing[i], b); swapRingAt[i] = b->clock; } }
  for (int i = 0; i < F.nmoves; i++) F.moves[i].swapsAfter++;
  if (F.nmoves == MOVE_OPEN) { noneOf(&F.moves[0]); memmove(F.moves, F.moves + 1, sizeof(MoveOpen) * (MOVE_OPEN - 1)); F.nmoves--; }
  MoveOpen *m = &F.moves[F.nmoves++]; memset(m, 0, sizeof *m); m->at = b->clock; m->save = save; m->guard = guard; m->play = play; m->lid = lid; m->idx = idx;
  m->row = b->curRow; m->col = b->curCol; m->acts = F.st.actions + 1 - F.actsAtSwap; F.actsAtSwap = F.st.actions + 1;
  { LineRec *r = lineRec(lid); if (r && r->pressed < idx + 1) r->pressed = idx + 1; }
  if (F.haveLineOf && lid == F.lineOfId + 1 && idx == 0) F.lineOfMoved = 1;
  int r0 = b->curRow;
  if (r0 >= 0 && r0 < b->nrows && b->curCol >= 1 && b->curCol + 1 <= W) {
    int32_t a = b->p[r0][b->curCol].f[ID], z = b->p[r0][b->curCol + 1].f[ID];
    m->pa = a == NUL ? 0 : a; m->pb = z == NUL ? 0 : z;
  }
  for (int c = b->curCol; c <= b->curCol + 1 && c <= W; c++)
    for (int r = r0; r < b->nrows && m->n < MOVE_IDS; r++) {
      const int32_t *f = b->p[r][c].f;
      if (f[COLOR] <= 0 || f[ISGARBAGE] || f[ID] == NUL) continue;
      m->ids[m->n] = f[ID]; m->moved[m->n++] = r == r0;
    }
}
// (1 when a panel a followed swap moved is among the fresh matches: the clear is the swap's)
static int movesOn(const Board *b, const int32_t *fresh, int nfresh, int broke) {
  static int32_t ids[MAXROWS * W], states[MAXROWS * W];
  int nc = 0, k = 0, bySwap = 0;
  if (!F.nmoves) return 0;
  for (int r = 1; r < b->nrows; r++) for (int c = 1; c <= W; c++) {
    const int32_t *f = b->p[r][c].f;
    if (f[COLOR] > 0 && !f[ISGARBAGE] && f[ID] != NUL) { ids[nc] = f[ID]; states[nc++] = f[STATE]; }
  }
  for (int i = 0; i < F.nmoves; i++) {
    MoveOpen *m = &F.moves[i];
    int done = 0, alive = 0;
    for (int j = 0; j < m->n && !done; j++) {
      int st = -1;
      for (int q = 0; q < nc && st < 0; q++) if (ids[q] == m->ids[j]) st = states[q];
      if (st < 0) continue;
      alive = 1;
      if (!m->moved[j] && b->clock - m->at <= MOVE_FALL && (st == HOVERING || st == FALLING)) m->moved[j] = 1;
      if (m->moved[j]) for (int q = 0; q < nfresh && !done; q++) done = fresh[q] == m->ids[j];
    }
    if (done) { bySwap = 1; F.matchLid = m->lid; if (broke) threeThrough(m->lid, fresh, nfresh, 'b'); F.matchAt = m->at; F.matchAfter = m->swapsAfter; F.matchSave = m->save; F.matchGuard = m->guard; if (broke) F.st.moveBreak++; else if (!m->swapsAfter) F.st.moveClear++; else F.st.moveSetup++; moveLog(m, broke ? 'b' : !m->swapsAfter ? 'c' : 's'); continue; }
    if (!alive || b->clock - m->at > MOVE_FOR) { noneOf(m); continue; }
    if (k != i) F.moves[k] = *m;
    k++;
  }
  F.nmoves = k;
  return bySwap;
}

// ---------------------------------------------------------------- no wasted three, on the board itself
// THE PRESS GUARD (the owner: a wasted three is never played): a swap about to be pressed is played first on a copy of the board as it is
// -- beside the board with it not pressed, by the judge's own test (judge.c wastedThree) -- and refused when it makes a three for
// nothing. The judge saw the board predicted for its question's frame; this one is the board as it is, every colour shown since. 1: refuse it.
#define REFUSE_BLOCK DIAL(REFUSE_BLOCK)      // the frames a refused swap's pair is kept out of the next decisions' first swaps
static Board *guardBoard, *aloneBoard;
static int32_t planKeyAt(int32_t f) { Planned *q = planOf(F.now + f + 1); return q ? q->bits : 0; }
static Arrival guardPendG[MAXARRIVALS], guardPendA[MAXARRIVALS]; static int32_t guardNpG, guardNpA;
static void guardLand(Board *g, Board *a) { landOn(g, guardPendG, &guardNpG); landOn(a, guardPendA, &guardNpA); }
#define GUARD_DEFER DIAL(GUARD_DEFER)   // (the frames a line's last swap is held, its three beside garbage still falling or landing, for the garbage to rest: pressed then it breaks it)
#define GUARD_MS 2.5   // (the guard's time in a frame, all its tests: the frame's think budget holds the board's load and the frame loop besides)
static int wastedSwap(const Board *t, int32_t bits) {
  if (!guardBoard) guardBoard = nb_new();
  if (!aloneBoard) aloneBoard = nb_new();
  if (!guardBoard || !aloneBoard) return 0;
  copyBoard(guardBoard, t); copyBoard(aloneBoard, t);
  guardBoard->input = bits & ~IN_SWAP; guardBoard->pressSwap = 1;
  aloneBoard->input = bits & ~IN_SWAP; aloneBoard->pressSwap = 0;
  F.guardSpoil = 0;
  memcpy(guardPendG, F.arr, sizeof(Arrival) * (unsigned long)F.narr); memcpy(guardPendA, F.arr, sizeof(Arrival) * (unsigned long)F.narr);
  guardNpG = guardNpA = F.narr;
  if (wastedThree(guardBoard, aloneBoard, guardLand)) return 1;
  // (and a three the rise will make that the swap set up: the swap's panels settled -- a clear it began popped and fallen, RISE_LOOK_MAX
  // at most -- the column it leaves over the rising row matches it where the board left alone does not -- the owner: zero wasted threes)
  copyBoard(guardBoard, t); copyBoard(aloneBoard, t);
  guardBoard->input = bits & ~IN_SWAP; guardBoard->pressSwap = 1;
  aloneBoard->input = bits & ~IN_SWAP; aloneBoard->pressSwap = 0;
  for (int f = 0; f < RISE_LOOK_MAX && guardBoard->gameOverClock <= 0; f++) {
    if (f >= RISE_LOOK && !hasActivePanels(guardBoard) && guardBoard->swappingCount == 0 && !hasActivePanels(aloneBoard) && aloneBoard->swappingCount == 0) break;
    run(guardBoard); run(aloneBoard); guardBoard->input = aloneBoard->input = 0; guardBoard->pressSwap = aloneBoard->pressSwap = 0;
  }
  if (riseThree(guardBoard) && !riseThree(aloneBoard)) return 1;
  // (and the board's own chain spoiled by the swap, the board left alone after it -- as the judge asks it of every swap of a line; a
  // chain the mode asks, rules.c ownChainAsked)
  copyBoard(guardBoard, t); copyBoard(aloneBoard, t);
  guardBoard->input = bits & ~IN_SWAP; guardBoard->pressSwap = 1;
  aloneBoard->input = bits & ~IN_SWAP; aloneBoard->pressSwap = 0;
  memcpy(guardPendG, F.arr, sizeof(Arrival) * (unsigned long)F.narr); memcpy(guardPendA, F.arr, sizeof(Arrival) * (unsigned long)F.narr);
  guardNpG = guardNpA = F.narr;
  int open = 0; for (int i = 0; i < F.nw3; i++) if (F.w3[i].open) open = 1;
  int s = DIAL(PROTECT_CHAIN) ? spoilsChain(guardBoard, aloneBoard, 0, guardLand, open) : 0;
  F.guardSpoil = s;
  return s;
}
// THE THREE ITS LINE PAYS OFF, AS THE PLAN PRESSES IT (the owner: a three that breaks garbage or sets up a chain is not wasted): the swap
// pressed and the plan's keys after it pressed as they will be (planKeyAt), the garbage on its way landing, beside the board left alone,
// for PLAN_LOOK frames and on till both are still: a chain longer than the board left alone makes, garbage it leaves whole broken, or
// a clear of four or more -- the line's own later swaps are what make the chain the three begins, which the swap alone cannot show
// (A LINE STILL TO PAY ITS THREE: the swap's line is the line in progress with a swap still to press, or a swap of it is still planned
// after this frame -- a line an answer has ended since its keys were made pays off nothing, whatever it was judged to)
static int lineGoesOn(int32_t lid) {
  if (lid <= 0) return 0;
  if (F.haveLineOf && sameLine(lid, F.lineOfId + 1) && F.lineN > 0) return 1;
  for (int32_t f = 1; f < PLANN; f++) { Planned *q = planOf(F.now + f); if (q && q->swap && q->lid == lid && (q->bits & IN_SWAP)) return 1; }
  return 0;
}
// (THE LINE THAT PAYS A SWAP'S THREE: its own while it goes on; a swap of a line an answer has ended since its keys were made is the
// premise of the line in progress, judged on the board it makes -- that line's keys pay it, and the commitment holds to that line)
// (every three of ours still unsettled -- the chain the guard's spoil test holds a swap to -- of the line lid, or one it carries on)
static int spoilOwn(int32_t lid) { if (lid <= 0) return 0; for (int i = 0; i < F.nw3; i++) if (F.w3[i].open && !sameLine(F.w3[i].lid, lid)) return 0; return 1; }
static int32_t payerOf(int32_t lid) { return lid > 0 && !lineGoesOn(lid) && F.haveLineOf ? F.lineOfId + 1 : lid; }
// (AND THE LINE'S NEXT SWAP, AS THE FRAME LOOP WILL KEY IT: the line in progress keys one swap at a time (follow), so a three its next
// swap pays off is not in the plan when it is pressed -- past the keys planned, the line's next swap keyed on the board played so far,
// from the frame the judge began its walk, as follow keys it. One swap and no more: a three owed to a swap further on is a line the
// board may yet put down before it pays -- a three the board needs not to die is let through as its save (threeSaves))
#define LINE_LOOK 120   // (the frames of the line's next swap after the press the guard plays)
#define LINE_SWAPS DIAL(LINE_SWAPS)
static int planFollows(const Board *t, int32_t bits, int32_t lid) {
  copyBoard(guardBoard, t); copyBoard(aloneBoard, t);
  guardBoard->input = bits & ~IN_SWAP; guardBoard->pressSwap = 1;
  aloneBoard->input = bits & ~IN_SWAP; aloneBoard->pressSwap = 0;
  memcpy(guardPendG, F.arr, sizeof(Arrival) * (unsigned long)F.narr); memcpy(guardPendA, F.arr, sizeof(Arrival) * (unsigned long)F.narr);
  guardNpG = guardNpA = F.narr;
  static int32_t was[MAXROWS * W]; int nwas = 0, big = 0;
  int32_t gc = 0, ac = 0;
  int32_t lastPlan = -1; for (int32_t f = 0; f < PLAN_LOOK; f++) if (planKeyAt(f)) lastPlan = f;
  int32_t payer = payerOf(lid);
  int ownLine = payer > 0 && F.haveLineOf && F.lineN > 0 && sameLine(payer, F.lineOfId + 1);
  static Keys lk; int li = 0, lkAt = -1, keyEnd = lastPlan;
  for (int f = 0; f < LINE_LOOK + THREE_SETTLE && guardBoard->gameOverClock <= 0; f++) {
    if (guardOut(f)) return 0;
    run(guardBoard); if (aloneBoard->gameOverClock <= 0) run(aloneBoard);
    guardLand(guardBoard, aloneBoard);
    int32_t k = f < PLAN_LOOK ? planKeyAt(f) : 0;
    // (the plan's keys done and the line's next swap's walk due: keyed on the board as the guard has played it)
    if (ownLine && f > lastPlan && (lkAt < 0 || f >= lkAt + lk.n) && li < F.lineN && li < LINE_SWAPS && f < LINE_LOOK) {
      int32_t mv = F.line[li], judged = F.lineAt[li] > 0 ? F.lineAt[li] - F.now - 1 : 0;
      if (f >= judged) {
        if (!keysOf(guardBoard, 0, 0, guardPendG, guardNpG, MK_SWAP, CR(mv), CC(mv), &lk)) { ownLine = 0; }
        else { walkKeys(&lk, F.now + 1 + f, guardBoard); lkAt = f; li++; keyEnd = f + lk.n; }
      }
    }
    if (lkAt >= 0 && f >= lkAt && f < lkAt + lk.n) k = lk.ins[f - lkAt];
    guardBoard->input = k & ~(IN_SWAP | IN_RAISE); guardBoard->pressSwap = !!(k & IN_SWAP); aloneBoard->input = 0; aloneBoard->pressSwap = 0;
    gc = imax(gc, guardBoard->chainCounter); ac = imax(ac, aloneBoard->chainCounter);
    int fresh = 0; static int32_t now[MAXROWS * W]; int nn = 0;
    for (int r = 1; r < guardBoard->nrows; r++) for (int c = 1; c <= W; c++) {
      const int32_t *p = guardBoard->p[r][c].f;
      if (p[STATE] != MATCHED || p[ISGARBAGE] || p[COLOR] <= 0) continue;
      int old = 0; for (int q = 0; q < nwas && !old; q++) old = was[q] == p[ID];
      if (!old) fresh++;
      if (nn < MAXROWS * W) now[nn++] = p[ID];
    }
    memcpy(was, now, sizeof(int32_t) * (unsigned long)nn); nwas = nn;
    if (fresh >= 4 && guardBoard->chainCounter < 2) big = 1;
    int keysLeft = f < keyEnd || (ownLine && li < F.lineN && li < LINE_SWAPS && f < LINE_LOOK);
    if (f >= PLAN_LOOK && !keysLeft && guardBoard->chainCounter == 0 && !hasActivePanels(guardBoard) && aloneBoard->chainCounter == 0 && !hasActivePanels(aloneBoard)) break;
  }
  // (a line other than the three's own pays it only with a chain or a combo of four or more: the count pays a three by any line's
  // chain or four, by its own line's break alone)
  return (gc >= 2 && gc > ac) || big || (payer == lid && (guardBoard->unseenBreaks > aloneBoard->unseenBreaks || garbageCells(guardBoard) < garbageCells(aloneBoard)));
}
// THE SAVE: the board played on for GUARD_DIE frames, the garbage on its way landing as the game lands it -- with the swap not pressed
// and nothing after it (livesFor 0), or with it pressed and the plan's keys after it as they will be pressed (livesFor 1). A three the
// board is lost without within GUARD_DIE frames is its save where the decision kept its line as one (Planned.save 1) or the board lives
// longer with it pressed
#define GUARD_DIE DIAL(GUARD_DIE)
static Board *dieBoard;
// (the frames the board is played on before it is lost, GUARD_DIE when it is not)
static int32_t livesFor(const Board *t, int32_t bits, int press) {
  Board *g = dieBoard;
  copyBoard(g, t);
  static Arrival pend[MAXARRIVALS];
  int32_t np = F.narr;
  memcpy(pend, F.arr, sizeof(Arrival) * (unsigned long)np);
  if (receiverTimed) landOn(g, pend, &np);
  g->input = bits & ~(IN_SWAP | IN_RAISE); g->pressSwap = press;
  for (int f = 0; f < GUARD_DIE && g->gameOverClock <= 0; f++) {
    if (guardOut(f)) return GUARD_DIE;   // (out of the guard's time: no loss seen, so the three is not shown to be the save)
    run(g); landOn(g, pend, &np);
    Planned *q = press ? planOf(F.now + f + 1) : 0;
    g->input = q ? q->bits & ~(IN_SWAP | IN_RAISE) : 0; g->pressSwap = q && (q->bits & IN_SWAP);
  }
  return g->gameOverClock > 0 ? g->gameOverClock - t->clock : GUARD_DIE;
}
static int threeSaves(const Board *t, int32_t bits, int planned) {
  if (!dieBoard) dieBoard = nb_new();
  if (!dieBoard) return 0;
  int32_t without = livesFor(t, bits, 0);
  if (without >= GUARD_DIE) return 0;
  return planned == 1 || livesFor(t, bits, 1) > without;
}
// THE THREE MOVED ASIDE, AT THE PRESS (the owner: a swap the guard refuses, put one row up or down or one column over, lines up no three):
// the swaps the cursor reaches this frame -- where it is, or one cell on with a key the engine moves it on -- on a pair beside the refused
// one, each played on a copy as the engine plays it, the garbage on its way landing, REPAIR_LOOK frames or till the board is lost, beside
// the board with nothing pressed. Kept: one the board lives through as long, that leaves no garbage whole the board alone breaks. Of
// those, the one that keeps the board alive longest, then breaks the most, then makes the longest chain, then a row up or down -- the
// refused swap's own two columns -- over a column over, that the guard's own tests pass (wastedSwap) inside the guard's time is pressed:
// its bits, its pair's cell in repairRow and repairCol and the board with the cursor there in repairBoard. 0: none.
#define REPAIR_LOOK 120
#define DIRS (IN_UP | IN_DOWN | IN_LEFT | IN_RIGHT)
static Board *repairBoard;
static int32_t repairRow, repairCol;
typedef struct { int32_t dies, chain, breaks, cells; } RepairLook;
static int repairLook(const Board *t, int32_t in, RepairLook *o) {
  Board *b = guardBoard;
  copyBoard(b, t); b->input = in & ~IN_SWAP; b->pressSwap = !!(in & IN_SWAP);
  memcpy(guardPendG, F.arr, sizeof(Arrival) * (unsigned long)F.narr); guardNpG = F.narr;
  o->dies = REPAIR_LOOK + 1; o->chain = 0;
  for (int f = 0; f < REPAIR_LOOK; f++) {
    if ((f & 7) == 7 && fNow() >= guardUntil) return 0;
    run(b); landOn(b, guardPendG, &guardNpG);
    o->chain = imax(o->chain, b->chainCounter);
    if (b->gameOverClock > 0) { o->dies = f; break; }
  }
  o->breaks = b->unseenBreaks; o->cells = garbageCells(b);
  return 1;
}
static int32_t repairSwap(const Board *t, int32_t bits) {
  if (!guardBoard) guardBoard = nb_new();
  if (!aloneBoard) aloneBoard = nb_new();
  if (!repairBoard) repairBoard = nb_new();
  if (!guardBoard || !aloneBoard || !repairBoard || (F.prevBits & IN_SWAP)) return 0;
  // (the pair refused: the cursor where the frame's keys leave it)
  copyBoard(repairBoard, t); repairBoard->input = bits & ~IN_SWAP; repairBoard->pressSwap = 0; run(repairBoard);
  int32_t r0 = repairBoard->curRow, c0 = repairBoard->curCol;
  RepairLook a;
  if (!repairLook(t, bits & ~IN_SWAP, &a)) return 0;
  static const int32_t DK[5] = { 0, IN_UP, IN_DOWN, IN_LEFT, IN_RIGHT };
  int32_t in[5], at[5][2], rank[5][4]; int n = 0;
  int left = allowanceAt(F.now);
  for (int d = 0; d < 5; d++) {
    int32_t k = (bits & ~(IN_SWAP | DIRS)) | DK[d] | IN_SWAP, need = 0;
    for (int b = 1; b <= 16; b <<= 1) need += !!(k & COUNTED & ~F.prevBits & b);
    if (need > left) continue;   // (the game's allowance: a key over it is not pressed, and the board would not be the one predicted)
    copyBoard(repairBoard, t); repairBoard->input = k & ~IN_SWAP; repairBoard->pressSwap = 1; run(repairBoard);
    if (repairBoard->swapDenied || iabs(repairBoard->curRow - r0) + iabs(repairBoard->curCol - c0) != 1) continue;
    RepairLook g;
    if (!repairLook(t, k, &g)) break;
    if (g.dies < a.dies) continue;   // (lost sooner than with nothing pressed)
    int32_t lives = g.dies - a.dies, broke = g.breaks > a.breaks || (g.breaks == a.breaks && g.cells < a.cells), chain = g.chain >= 2 && g.chain > a.chain ? g.chain : 0;
    if (g.breaks < a.breaks && lives <= 0) continue;   // (garbage the board alone breaks left whole, for nothing)
    if (lives <= 0 && !broke && !chain) continue;   // (and a pair that does no good is no repair: nothing pressed, the next decision asked on the board as it is)
    int i = n++;
    in[i] = k; at[i][0] = repairBoard->curRow; at[i][1] = repairBoard->curCol; rank[i][0] = lives; rank[i][1] = broke ? a.cells - g.cells + 64 * (g.breaks - a.breaks) : 0; rank[i][2] = chain; rank[i][3] = repairBoard->curCol == c0;
  }
  while (n > 0 && fNow() < guardUntil) {
    int best = 0;
    for (int i = 1; i < n; i++) {
      int q = 0; while (q < 4 && rank[i][q] == rank[best][q]) q++;
      if (q < 4 && rank[i][q] > rank[best][q]) best = i;
    }
    int32_t k = in[best]; int r = at[best][0], c = at[best][1];
    int w = wastedSwap(t, k);
    if (!w && fNow() < guardUntil) {   // (and inside the time: a test the deadline stops answers "no three", judge.c guardOut)
      repairRow = r; repairCol = c;
      copyBoard(repairBoard, t); repairBoard->curRow = r; repairBoard->curCol = c;
      return k;
    }
    in[best] = in[n - 1]; at[best][0] = at[n - 1][0]; at[best][1] = at[n - 1][1]; for (int q = 0; q < 4; q++) rank[best][q] = rank[n - 1][q];
    n--;
  }
  return 0;
}
// ---------------------------------------------------------------- the countdown
// THE OPENING THOUGHT THROUGH THE COUNTDOWN: the board does not move while the countdown runs, so the board of the first frame in play
// is the one shown now, its clock and stop-watch those it will have then. The opening's question is asked of it once, `left` frames before
// play begins and for CD_SLACK frames after -- its lead, and with it the decision's time, the countdown's -- and answered as any question
// is: the first frame in play takes the answer, its keys from that frame.
#define CD_SLACK 4
#define CD_ASKS 2   // (the opening and the decision after it, on the board its swaps leave -- planned on the layers shown, neither offered a raise: no garbage is shown before play begins, and the raise is the first decision's in play to make on what it shows)
static void take(void);
static int frontCountdown(int32_t left) {
  if (left <= 0) return 0;
  Board *t = F.truth;
  int32_t now = t->clock, at = now + left + CD_SLACK;
  // (THE NEXT ONE ASKED TOO: the opening's answer taken, its keys laid from the first frame in play, and the board they leave at the frame
  // they end predicted from the first frame's -- asked now, in the countdown's time, as the frame loop would once they were pressed)
  if (F.countdownAsked && F.countdownAsked < CD_ASKS && F.cdBoard) {
    F.now = now;
    take();
    if (F.pending || F.nextAt <= F.cdBoard->clock) return 0;
    int32_t hl, hs, next = F.nextAt;
    if (!predict(F.cdBoard, next, 0, 0, 0, 0, F.pr, &hl, &hs) || F.pr->gameOverClock > 0) { F.countdownAsked = CD_ASKS; return 0; }
    F.now = now;
    F.askNoRaise = 1; ask(next, F.pr, hl, hs, F.prPend, F.nprPend); F.askNoRaise = 0;
    F.countdownAsked++;
    { char l[96]; snprintf(l, sizeof l, "COUNTDOWN clock %d: the next asked for %d, %d frames ahead", now, next, next - now); flog(l); }
    return 1;
  }
  // (and the last one's answer taken while the countdown runs, as it comes: its keys laid before play begins)
  if (F.countdownAsked >= CD_ASKS && F.pending) { F.now = now; take(); return 0; }
  if (F.pending || F.countdownAsked) return 0;
  if (!F.cdBoard) F.cdBoard = nb_new();
  if (!F.cdBoard) return 0;
  copyBoard(F.cdBoard, t);
  F.cdBoard->inCountdown = 0; F.cdBoard->stopWatchIsRunning = 1; F.cdBoard->riseLock = 0;
  F.cdBoard->clock = at; F.cdBoard->stopWatch = CD_SLACK - 1;
  F.now = now;
  F.askNoRaise = 1; ask(at, F.cdBoard, 0, 0, 0, 0); F.askNoRaise = 0;
  F.countdownAsked = 1;
  { char l[96]; snprintf(l, sizeof l, "COUNTDOWN clock %d: the opening asked for %d, %d frames ahead", now, at, at - now); flog(l); }
  return 1;
}
// ---------------------------------------------------------------- one frame
static int32_t idleWin = -1, idleWins, idleWinsKeyed, idleKeyed;   // (the half-seconds in play and those with a key: frontFrame)
static int frontFrame(void) {
  Board *t = F.truth;
  int32_t now = t->clock;
  char why[160];
  F.now = now;
  countAttacks(t);
  if (F.curWalked) F.st.cursorCells += iabs(t->curRow - F.curRowWas) + iabs(t->curCol - F.curColWas);
  F.curRowWas = t->curRow; F.curColWas = t->curCol;
  F.toppedNow = isToppedOut(t);
  F.st.frames++;
  double wall = fNow();
  if (F.wall) F.msPerFrame += ((wall - F.wall < 100 ? wall - F.wall : 100) - F.msPerFrame) / 60;
  F.wall = wall;
  int diverged = 0;
  if (F.haveExpect && differ(F.expect, t, why, sizeof why)) {
    // (GARBAGE COME UNFORESEEN, THE BOARD ITSELF AS PREDICTED: only the queue differs -- the panels the keys planned act on are the ones
    // they were judged on, and the garbage drops as the next frame's prediction from the board has it. The keys and the line in hand
    // are pressed on; the question out, asked without the garbage, is dropped and asked again on this board -- its answer takes the
    // line's place. Anything else that differs drops the plan.)
    char why2[160]; int queueOnly = !differQ(F.expect, t, why2, sizeof why2, 0);
    if (queueOnly) {
      if (F.pending) { abortTo(F.pId); F.pending = 0; }
      memcpy(F.knew, F.arr, sizeof(Arrival) * (unsigned long)F.narr); F.nknew = F.narr;
      F.st.queueOnly++;
    } else { dropWhy = "board"; dropAll(); }
    F.st.diverged++; diverged = !queueOnly;
    if (F.loggedDiffer < 40) {
      // (and the garbage on its way as the telegraph shows it now, and as the plan knew it: how many, and how many due by now)
      // (and the soonest the plan knew of, in frames from now: how late a forecast that did not come due was)
      int dueNow = 0, dueKnew = 0; int32_t soonest = 0x7fffffff;
      for (int i = 0; i < F.narr; i++) dueNow += F.arr[i].at <= t->stopWatch;
      for (int i = 0; i < F.nknew; i++) { dueKnew += F.knew[i].at <= t->stopWatch; if (F.knew[i].at < soonest) soonest = F.knew[i].at; }
      char l[320]; snprintf(l, sizeof l, "DIVERGED clock %d: %s (on its way %d, due %d; known %d, due %d, soonest in %d)", now, why, F.narr, dueNow, F.nknew, dueKnew,
                            F.nknew ? soonest - t->stopWatch : -1);
      flog(l); F.loggedDiffer++;
    }
  }
  // (colours shown where the board had them unseen -- a broken slab's, a cell at a time as it pops: the plan stands and so does the
  // question out -- a swap is where it is whatever the colour, and a board the colour does change is caught as one that differs. Asked
  // again on every colour shown, a slab popping would leave no question answered until it is done.)
  if (!diverged && F.haveExpect && revealed(F.expect, t)) { F.st.revealed++; F.lastReveal = now; }
  // (and a colour shown coming to a clear: the plan was made on a board without it -- dropped, the next question asked on this one)
  // (but not a line committed to the three it has made (COMMIT_FOR): dropped, its swaps in hand go, the commitment with them, and the next
  // answer puts the three down unpaid -- the owner, zero wasted threes. It is pressed on, each swap still the guard's to pass, on the
  // colours as shown)
  if (!diverged && F.nunseen && revealClears(t)) {
    if (F.loggedDiffer < 40) { char l[120]; snprintf(l, sizeof l, "REVEALCLEAR clock %d: a panel the plan was made without came to a clear", now); flog(l); F.loggedDiffer++; }
    if (owedMade(now)) unseenOf(t);
    else { dropWhy = "reveal"; dropAll(); F.st.revealCleared++; }
  }
  int32_t off = t->clock - t->stopWatch;
  // (GARBAGE UNFORESEEN: the keys planned before it lands are pressed as planned -- the board is the one they were judged on until then --
  // the rest dropped and asked again; garbage due at T is received once the frame before it has run)
  // (and a line committed to the three it has made is pressed on through it, as through a colour shown)
  if (F.nextAt > now) { int32_t u = unforeseenFirst(F.knew, F.nknew, F.arr, F.narr); if (u <= F.nextAt - off && !owedMade(now)) { dropWhy = "unforeseen"; dropFrom(u + off - 1); F.st.unforeseen++; } }
  if (F.pending && unforeseenBy(F.pKnew, F.pNknew, F.arr, F.narr, F.pAt - off)) { abortTo(F.pId); F.pending = 0; F.st.reasked++; }
  take();
  int32_t bits, save = 0, asked = 0, play = 0, lid = 0, idx = 0, repaired = 0, keyed = now, qat = 0;
  Planned *p = planOf(now);
  if (p) { bits = p->bits; save = p->save; asked = p->asked; play = p->play; lid = p->lid; idx = p->idx; keyed = p->keyed; qat = p->qat; F.holdLeft = p->holdLeft; F.holdStarted = p->holdStarted; planDrop(now); }
  else {
    bits = 0;
    if (F.holdLeft > 0) holdRaise(t, &F.holdLeft, &F.holdStarted, &bits);
    F.st.idle++;
  }
  // (A SWAP HELD FOR ITS GARBAGE TO REST: the line's last swap the guard held -- its three beside garbage not at rest yet, which a clear
  // does not break -- pressed again each frame the cursor is still on it and nothing else is planned, till GUARD_DEFER runs out)
  // (run out, or the cursor moved off it, the swap is refused after all: the line behind it dropped, as the guard drops it)
  if (F.deferUntil) {
    if (p && p->bits) F.deferUntil = 0;
    else if (now >= F.deferUntil || t->curRow != F.deferRow || t->curCol != F.deferCol) {
      int still = t->curRow == F.deferRow && t->curCol == F.deferCol;
      F.deferUntil = 0; dropWhy = "wasteDefer"; dropAll(); F.lineOfSwap = 0; F.st.wasteRefused++;
      // (run out with the cursor still on it: moved aside, as a swap the guard refuses is -- repairSwap)
      if (still && !bits && DIAL(REPAIR)) { guardUntil = fNow() + GUARD_MS; int32_t k = repairSwap(t, bits | IN_SWAP); guardUntil = 0; if (k) { bits = k; repaired = 1; } }
    }
    else if (!(F.prevBits & IN_SWAP) && !(bits & ~IN_RAISE)) { bits |= IN_SWAP; save = F.deferSave; play = F.deferPlay; lid = F.deferLid; idx = F.deferIdx; }
  }
  // (never raised while topped out: the raise is let go, and what was planned with it dropped)
  if ((bits & IN_RAISE) && (F.toppedNow || t->wasToppedOut)) {
    bits &= ~IN_RAISE; F.holdLeft = 0; F.holdStarted = 0;
    if (!(now < F.raiseCutUntil)) { dropWhy = "raiseCut"; dropAll(); F.st.raiseCut++; }
    F.raiseCutUntil = now + 30;
  }
  // (A SWAP STRAIGHT BACK ANOTHER ANSWER KEYED BLIND: the pair the swap before it swapped, at its cell, keyed by another answer whose
  // question was posted before that swap was keyed -- judged on a board without it, it puts the board back, two swaps for nothing (the
  // owner: no flip and back). Not pressed; the line's other keys go on, on the board with the swap made. A question posted once the swap
  // was keyed was predicted with it, and its swap back is the judge's own: one that breaks garbage, rules.c swapBack)
  // (and keyed by an answer whose board was predicted to a frame the swap was pressed on or after: keyed the frame its question was
  // posted on, or after, but pressed from the frame the answer was asked for on -- the question's board never had it)
  if ((bits & IN_SWAP & ~F.prevBits) && p && lid && lid != F.swapLid && (asked < F.swapKeyed || (qat > 0 && qat <= F.swapFrame)) && now - F.swapFrame <= SWAP_BACK &&
      t->curRow == F.swapRow && t->curCol == F.swapCol && t->curCol >= 1 && t->curCol + 1 <= W && t->curRow >= 0 && t->curRow < t->nrows &&
      t->p[t->curRow][t->curCol].f[ID] == F.swapB && t->p[t->curRow][t->curCol + 1].f[ID] == F.swapA) {
    bits &= ~IN_SWAP; F.st.staleBack++;
    if (F.loggedBack < 40) { char l[112]; snprintf(l, sizeof l, "GAMBITSX %d %d,%d after=%d line=%d asked=%d by=%d", now, t->curRow, t->curCol, now - F.swapFrame, lid, asked, F.swapLid); flog(l); F.loggedBack++; }
  }
  // (no wasted three pressed: the swap refused, the plan dropped, the next decision asked on the board as it is)
  // (let through only as the save: the board lost without it)
  // (only where colours were shown since the question the swap came of was asked: otherwise the board is the one the judge played the
  // line on -- the truth held -- and its test, the guard's own, said the same)
  int32_t guard = 0;
  int wasted = 0;
  // (every swap, in every mode, the board shown or not -- the owner: zero wasted threes, and the judge's chain from a three whose next
  // link is the line's later swaps is no link the game counts)
  if ((bits & IN_SWAP & ~F.prevBits) && !repaired) {
    guardUntil = fNow() + GUARD_MS;
    wasted = wastedSwap(t, bits);
    // (a three the judge saw its own line follow through -- the line's later step breaking garbage or making a chain (judge.c
    // threesThrough) -- or that the plan's own keys after it follow through as they are pressed (planFollows), is pressed, the line
    // committed to, and the count waits for the line as for any three -- a swap cutting the board's own chain short as well: the three
    // that began the chain is paid by the line's break, chain or combo after it, as the count pays it)
    int follows = 0;
    // (a swap cutting short a chain a three of another line began is never let through: that three's own line is no longer the one
    // pressed, and the count pays a three only by its own line's break -- spoilOwn)
    if (wasted && (!F.guardSpoil || spoilOwn(lid)) && ((save == 2 && lineGoesOn(lid)) || (follows = planFollows(t, bits, lid)))) { wasted = 0; guard = 2; F.st.guardLet++; int32_t pl = payerOf(lid); if (pl > 0) { F.commitLine = pl - 1; F.commitUntil = now + COMMIT_FOR; F.commitLet = 1; } }
    // (THE THREE THE BOARD NEEDS -- the owner: threes that save are let through: one of a line the decision kept as the board's save (save
    // 1: decide.c isSave, judged past the guard's look), or one the board is lost without within GUARD_DIE frames and lives longer with
    // (threeSaves). Pressed, it is counted a save where its line pays nothing after it)
    if (wasted && chanceOf(DIAL(SAVES_PCT), t, 1) && (save == 1 || threeSaves(t, bits, save))) { wasted = 0; guard = 4; save = 1;
      // (and a three of the line it is pressed in, or one whose chain it spoils: counted a save, as one whose line the board's save puts
      // down is (commitVoid 2) -- the line is the board's save now)
      for (int i = 0; i < F.nw3; i++) if (F.w3[i].open && (F.guardSpoil || sameLine(F.w3[i].lid, lid))) F.w3[i].save = 1; }
    // (THREES FOR NOTHING LET THROUGH -- the custom bot's pointless_pct: the decision's draw lets them into its lines, decide.c, and
    // the press's own draw, the same share of presses, lets one through)
    if (wasted && chanceOf(DIAL(POINTLESS_PCT), t, 2)) wasted = 0;
    // (the plan's keys played out on the board as it is and seen to pay the three off: the colours shown by now are the ones it stands
    // on -- a panel among them coming to a clear is no colour the plan was made without (revealClears), and its line is pressed on)
    if (guard == 2 && F.nunseen && (follows || planFollows(t, bits, lid))) unseenOf(t);
    guardUntil = 0;
    // (EVERY SWAP PRESSED, one short line each (GAMBITP): the frame, the answer's line it is of and its place there, the question it came
    // of, and whether the guard found a three in it -- set against the decision that judged it and the frame the board was lost)
    { char l[96]; snprintf(l, sizeof l, "GAMBITP %d %d %d %d %d", now, lid, idx, p ? p->asked : -1, wasted ? 1 : guard); flog(l); }
  }
  // (held, not refused, where the three is beside garbage still falling or landing: pressed once the garbage rests it breaks it -- the
  // judge's line, pressed a few frames later, its next swaps after it)
  // (and where nothing is beside it yet but garbage is still falling: pressed once that block has landed, it may be -- the guard asks again)
  // (and held where the judge saw no three in the swap (save 0): the board it is pressed on is not the frame the judge pressed it on, and
  // a few frames on the guard may see what the judge did -- refused once GUARD_DEFER runs out as any other)
  if (wasted && (wastedWhy == 2 || (wastedWhy == 3 && hasFallingGarbage((Board *)t)) || (save == 0 && lid > 0)) && !F.guardSpoil && (F.deferUntil ? now < F.deferUntil : 1)) {
    int later = 0; for (int32_t f = 0; f < GUARD_DEFER && !later; f++) later = planKeyAt(f) != 0;
    if (!later) {
      if (!F.deferUntil) { F.deferUntil = now + GUARD_DEFER; F.deferRow = t->curRow; F.deferCol = t->curCol; F.deferSave = save; F.deferPlay = play; F.deferLid = lid; F.deferIdx = idx; F.deferred++; }
      if (F.lineN && F.nextAt <= F.deferUntil) F.nextAt = F.deferUntil + 1;   // (the line's next swap waits for this one)
      bits &= ~IN_SWAP; wasted = 0;
    }
  } else if (!wasted && F.deferUntil && (bits & IN_SWAP & ~F.prevBits)) { F.deferUntil = 0; F.deferPressed++; if (F.lineN) F.nextAt = now + 1; }
  // (refused whatever the board's life -- the owner: no wasted threes, no excuses)
  if (wasted) {
    F.deferUntil = 0;
    int32_t refusedBits = bits;
    {
      // (the first few refused boards, the plan's keys after the swap and the garbage on its way, for replaying the guard and the judge
      // on them: GAMBITR board, GAMBITRK f:bits..., GAMBITRA at,w,h,chain,metal,capped...)
      if (F.loggedRefusedBoards < 12) {
        F.loggedRefusedBoards++;
        dumpBoard("GAMBITR", now, t, 0, 0, -1);
        static char l[8192]; int k = snprintf(l, sizeof l, "GAMBITRK %d spoil=%d why=%d save=%d lid=%d goes=%d lineN=%d play=%d bits=%d idx=%d lineOf=%d due=%d judgedAt=%d keys", now, F.guardSpoil, wastedWhy, save, lid, lineGoesOn(lid), F.lineN, play, bits, idx, F.haveLineOf ? F.lineOfId + 1 : -1, F.lineN ? lineDue() : -1, F.lineAt[0]);
        for (int32_t f = 0; f < 430 && k < (int)sizeof l - 24; f++) { int32_t b = planKeyAt(f); if (b) k += snprintf(l + k, sizeof l - (unsigned long)k, " %d:%d", f, b); }
        flog(l);
        k = snprintf(l, sizeof l, "GAMBITRA %d", now);
        for (int i = 0; i < F.narr && k < (int)sizeof l - 48; i++) k += snprintf(l + k, sizeof l - (unsigned long)k, " %d,%d,%d,%d,%d,%d", F.arr[i].at, F.arr[i].g.width, F.arr[i].g.height, F.arr[i].g.isChain, F.arr[i].g.isMetal, F.arr[i].capped);
        flog(l);
      }
      bits &= ~IN_SWAP; dropWhy = "wasteGuard"; dropAll(); F.st.wasteRefused++; F.st.refusedSpoil += F.guardSpoil; F.refWhy[F.guardSpoil ? 0 : wastedWhy >= 1 && wastedWhy <= 3 ? wastedWhy : 4]++;
      F.lineOfSwap = 0;   // (a swap the guard refused is not carried on)
      // (and its pair kept out of the next decisions' first swaps a while: a three the judge did not see is not planned again)
      if (t->curCol >= 1 && t->curCol + 1 <= W && t->curRow >= 0 && t->curRow < t->nrows) {
        F.refA = t->p[t->curRow][t->curCol].f[ID]; F.refB = t->p[t->curRow][t->curCol + 1].f[ID]; F.refUntil = now + REFUSE_BLOCK;
      }
      // (and moved aside: a pair beside it pressed in its place, where one makes no three and does some good -- repairSwap -- on its own,
      // the line it was of dropped as any refused swap's is, the next decision asked on the board it makes)
      guardUntil = fNow() + GUARD_MS; int32_t k = DIAL(REPAIR) ? repairSwap(t, refusedBits) : 0; guardUntil = 0;
      if (k) { bits = k; repaired = 1; }
    }
  }
  if (repaired) {
    save = play = lid = idx = 0; guard = 3; F.st.wasteRepaired++;
    char l[96]; snprintf(l, sizeof l, "GAMBITP %d 0 0 -1 3", now); flog(l);
  }
  // (NO KEY THE GAME REFUSES: a key whose actions the window cannot pay for is pressed by the game as no key at all -- the client's
  // press, InputBudget -- so none is pressed: the board is predicted as the game makes it, and the next decision is asked on it)
  { int32_t down = bits & COUNTED & ~F.prevBits, n = 0, used = 0;
    for (int b = 1; b <= 16; b <<= 1) n += !!(down & b);
    for (int i = 0; i < F.npress; i++) used += now - F.pressFrames[i] < F.window;
    if (n && used + n > F.limit) { bits = 0; repaired = 0; F.deferUntil = 0; dropWhy = "limit"; dropAll(); } }
  // (THE SWAP PRESSED NOW, every one the frame loop presses -- a line's later swaps and those timed after the decision too: the two panels
  // as they stand once it is pressed, for the next decision's no flip and back -- decide.c undoesLast)
  const Board *sb = repaired ? repairBoard : t;   // (the board with the cursor on the pair pressed: a repaired swap's is one cell on)
  if ((bits & IN_SWAP & ~F.prevBits) && sb->curCol >= 1 && sb->curCol + 1 <= W && sb->curRow >= 0 && sb->curRow < sb->nrows) {
    __atomic_store_n(&undoFresh, 0, __ATOMIC_RELEASE);
    __atomic_store_n(&undoIdL, sb->p[sb->curRow][sb->curCol + 1].f[ID], __ATOMIC_RELAXED); __atomic_store_n(&undoIdR, sb->p[sb->curRow][sb->curCol].f[ID], __ATOMIC_RELAXED);
    __atomic_store_n(&undoFresh, 1, __ATOMIC_RELEASE);
  }
  if (bits & IN_SWAP & ~F.prevBits) {
    moveBegin(sb, save == 1, guard, play, lid, idx);   // (save: the survival search's three, for the count -- it waits for its line as any)
    if (sb->curCol >= 1 && sb->curCol + 1 <= W && sb->curRow >= 0 && sb->curRow < sb->nrows) {
      int32_t a = sb->p[sb->curRow][sb->curCol].f[ID], z = sb->p[sb->curRow][sb->curCol + 1].f[ID];
      // (A SWAP STRAIGHT BACK: the pair the swap before it swapped, at its cell, frames after -- one the judge lets through where its line
      // clears or breaks on the board then (rules.c swapBack); any other puts the board back as it was, the swaps spent)
      if (a != NUL && z != NUL && sb->curRow == F.swapRow && sb->curCol == F.swapCol && now - F.swapFrame <= SWAP_BACK && a == F.swapB && z == F.swapA) {
        F.st.swapBack++;
        if (F.loggedBack < 40) { char l[96]; snprintf(l, sizeof l, "GAMBITSB %d %d,%d after=%d line=%d idx=%d", now, sb->curRow, sb->curCol, now - F.swapFrame, lid, idx); flog(l); F.loggedBack++; }
      }
      F.swapA = a; F.swapB = z; F.swapRow = sb->curRow; F.swapCol = sb->curCol; F.swapFrame = now; F.swapKeyed = keyed; F.swapLid = lid;
    }
  }
  F.curWalked = !!(bits & (IN_UP | IN_DOWN | IN_LEFT | IN_RIGHT));
  countActions(bits, now, play, lid);
  if (bits & IN_SWAP) F.swapSince = 1;
  { FTrace *r = &ftrace[ftraceN++ % FTRACE];
    *r = (FTrace){ now, bits, p != 0, F.pending ? F.pAt : -1, F.nextAt, F.lineN, F.lineN ? F.lineAt[0] : -1, ftraceDrops }; ftraceDrops = 0; }
  // (THE HALF-SECONDS PRESSED: of the game's half-seconds in play, those with any key pressed -- the goal's never idle, GAMBITI at the end)
  { int32_t w = now / 30; if (w != idleWin) { idleWin = w; idleWins++; idleKeyed = 0; } if (bits && !idleKeyed) { idleKeyed = 1; idleWinsKeyed++; } }
  return bits;
}
static void frontTraceOut(void) {
  if (idleWins) { char l[64]; snprintf(l, sizeof l, "GAMBITI %d %d", idleWins, idleWinsKeyed); flog(l); }
  idleWins = idleWinsKeyed = idleKeyed = 0; idleWin = -1;
  int n = ftraceN < FTRACE ? ftraceN : FTRACE;
  for (int i = 0; i < n; i++) {
    const FTrace *r = &ftrace[(ftraceN - n + i) % FTRACE];
    char l[160]; snprintf(l, sizeof l, "GAMBITF %d %d %d %d %d %d %d %d", r->clock, r->bits, r->planned, r->pend, r->nextAt, r->lineN, r->lineAt, r->drops);
    flog(l);
  }
  ftraceN = 0;
}
// After the frame: the board it makes, then the line followed on or the next question asked.
static void afterFrame(int32_t bits) {
  int32_t now = F.now;
  copyBoard(F.expect, F.truth);
  memcpy(F.nextPend, F.arr, sizeof(Arrival) * (unsigned long)F.narr); F.nnextPend = F.narr;
  if (receiverTimed) landOn(F.expect, F.nextPend, &F.nnextPend);   // (a transit due now lands before the frame runs)
  F.expect->input = bits & ~IN_SWAP;
  if (bits & IN_SWAP) F.expect->pressSwap = 1;
  run(F.expect);
  landOn(F.expect, F.nextPend, &F.nnextPend);
  F.haveExpect = 1;
  Board *next = F.expect;
  if (next->gameOverClock > 0) return;
  // (a swap handed on with the frame it was judged pressed from is pressed then, paced or not -- the line judged is the line played)
  if (F.pending && (!F.pPaced || (F.lineN && F.lineAt[0])) && !answerWaiting(F.pId)) { if (F.lineN) { if (lineDue() - now <= 1) follow(); } else if (F.nextAt - now == 1) F.st.noLine++; }
  if (F.pending) return;
  int gap = calmGap(next);
  while (gap < 0 && F.lineN && F.nextAt > now && lineDue() - now < soon() && follow()) {}
  // (and one due before an answer could be had is pressed then, the question asked after it)
  while (F.lineN && F.lineAt[0] && lineDue() - now < soon() && follow()) {}
  int lead = F.nextAt > now ? soon() : imax(soon(), imin(aheadOf(), popLeft(next) / 4));
  // (A BOARD ON ITS WAY OUT WITH NO BREAK FOUND: the last answer held a board that dies and its break search found none -- asked a
  // reaction ahead at least, so the decision has a reaction's time to find one where it had the few ms recent answers took (run 448: 4
  // of 5 breaks missed were not found again in the live search's own 3 to 27 ms); a board lost before then is asked for its last frame
  // alive, below)
  if (F.havePace && !F.lastHold && !F.lastBrk && F.nextAt <= now) lead = imax(lead, imin(aheadOf(), F.reaction + 1));
  // (A HOLD ON A BOARD THAT DIES, NO LINE LIVING FOUND -- whatever break was found, whatever walk it keys: held meanwhile, the next
  // answer's time costs no move -- asked two reactions ahead, the survival search given twice the time: on boards where a decision's
  // survival search finds no line that lives, one twice as long finds some)
  if (F.havePace && !F.lastHold && !F.lastLive && !F.lineN) lead = imax(lead, imin(aheadOf(), 2 * (F.reaction + 1)));
  int32_t at = imax(F.nextAt > now ? F.nextAt : 0, now + lead);
  // (A LONG WAIT IS ASKED ABOUT: keys planned no sooner than ASK_IDLE frames off -- a line in hand waiting for its chain, its walk
  // planned on the frame it was judged to begin -- leave the frames before them idle, and they are asked about as any are: the answer
  // carries the line on, its swaps pressed the frames they were judged pressed from (decide.c carriedCand), or takes its place)
  if (at - now > ASK_IDLE) {
    int32_t first = 0;
    for (int32_t t = now + 1; t <= now + ASK_IDLE && !first; t++) { Planned *p = planOf(t); if (p && p->bits) first = t; }
    if (!first) at = now + lead;
  }
  int paced = 0;
  if (gap >= 0 && F.lastSwapEnd + gap > at) { at = F.lastSwapEnd + gap; paced = 1; }
  // (A LINE IN HAND: asked no later than the frame its next swap is due -- a board predicted past it is one without the swap, and the
  // answer to it takes the line's place, so the swap is never pressed and the board the line was judged to leave never is)
  // (but only where an answer can be had by then (ANSWER_MIN): one asked sooner is cut before it begins and holds, and a line waiting
  // for its swap's panels -- CLEAR_WAIT, NOKEY_TRIES -- is asked again a frame later, every frame it waits, nothing judged. Its swap is
  // pressed as it comes due, the question out meanwhile asked with the time to answer)
  if (F.lineN && lineDue() > now && at > lineDue() && lineDue() - now >= ANSWER_MIN) { at = lineDue(); paced = 0; }
  if (at - now > aheadOf()) return;
  int32_t hl, hs;
  int ok = predict(next, at, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, F.pr, &hl, &hs);
  // (the board predicted lost by then: asked a reaction before the last frame it is still alive, or as soon as an answer can be had
  // when that is later -- never for the last frame itself, where no swap pressed comes down before the board is lost)
  // (each frame asked so once: the loss and the reaction before it stay where they are frame after frame, and a frame asked again is the
  // line in hand replanned from it -- the line put down halfway, and the next answer's time spent on a frame already answered. Asked, its
  // answer's keys still to press are pressed out, nothing asked meanwhile; with none, asked at once below)
  if (ok && F.pr->gameOverClock > 0) {
    int32_t alive = F.pr->gameOverClock - 1, want = imin(alive - 1, imax(now + soon(), alive - F.reaction));
    if (want <= F.soonerLast) {
      int planned = 0; for (int32_t t = now + 1; t <= F.soonerLast + F.reaction && !planned; t++) { Planned *p = planOf(t); planned = p && p->bits; }
      if (planned) return;
      want = 0;
    }
    ok = want > now + 1 && want < alive && predict(next, want, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, F.pr, &hl, &hs) && F.pr->gameOverClock <= 0;
    if (ok) { at = want; F.soonerLast = want; }
  }
  // (AND LOST BEFORE THE ANSWER CAN ACT: alive at the frame asked for, lost before a swap pressed then comes down -- a walk across the board
  // and its press, two reactions -- the answer is asked for that much before the loss, or as soon as one can be had: a line judged from a
  // frame its first swap cannot act in time from is a line on a board already lost)
  else if (ok && at > now + soon()) {
    static Board *look;
    if (!look) look = nb_new();
    int32_t lh, ls, act = 2 * F.reaction, want = at;
    if (look && predict(next, at + act, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, look, &lh, &ls) && look->gameOverClock > 0) {
      want = imax(now + soon(), look->gameOverClock - 1 - act);
      if (want <= F.soonerLast) want = at;   // (asked so once: the frame the answer was asked for stands)
    }
    // (the look ahead leaves what a prediction keeps beside its board -- the garbage still to land, the last swap pressed -- as of the
    // frame it looked to: the board asked on is predicted again whichever frame is asked for, so the question carries every block due
    // after its own frame, those landing within the look among them)
    if (want < at && want > now + 1 && predict(next, want, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, F.pr, &hl, &hs) && F.pr->gameOverClock <= 0) { at = want; F.soonerLast = want; F.st.askedSooner++; }
    else predict(next, at, F.holdLeft, F.holdStarted, F.nextPend, F.nnextPend, F.pr, &hl, &hs);
  }
  if (!ok || F.pr->gameOverClock > 0) {
    if (F.loggedAskNow < 40) {
      char l[200]; snprintf(l, sizeof l, "ASKNOW clock %d: the board for frame %d %s (engine error %d, queued %d)", now, at, !ok ? "could not be predicted" : "is lost by then", predictErr, next->ninc);
      flog(l); F.loggedAskNow++;
    }
    at = now + 1; copyBoard(F.pr, next); hl = F.holdLeft; hs = F.holdStarted;
    memcpy(F.prPend, F.nextPend, sizeof(Arrival) * (unsigned long)F.nnextPend); F.nprPend = F.nnextPend;
  }
  ask(at, F.pr, hl, hs, F.prPend, F.nprPend);
  if (paced && at > now + 1) { F.pPaced = 1; F.st.paced++; }
}

// THE MATCH'S STATS as one JSON line, as the reports read it ("match over: {...}")
static void statsLine(char *out, int cap) {
  int k = snprintf(out, (unsigned long)cap, "match over: {\"frames\":%d,\"decisions\":%d,\"played\":%d,\"late\":%d,\"diverged\":%d,\"refused\":%d,"
                   "\"guarded\":%d,\"unasked\":%d,\"idle\":%d,\"followed\":%d,\"noLine\":%d,\"unforeseen\":%d,\"reasked\":%d,\"revealed\":%d,"
                   "\"raiseCut\":%d,\"actions\":%d,\"maxWindow\":%d,\"overInput\":%d,\"heldWalks\":%d,\"paced\":%d,\"swaps\":%d,\"starved\":%d,\"inHand\":%d,\"aimed\":%d,\"behind\":%d,\"behindWorst\":%d,\"winChecked\":%d,\"winShort\":%d,\"winShortWorst\":%d,\"revealCleared\":%d,\"early\":%d,\"queueOnly\":%d,\"attacks\":{\"combo\":{",
                   F.st.frames, F.st.decisions, F.st.played, F.st.late, F.st.diverged, F.st.refused, F.st.guarded, F.st.unasked, F.st.idle,
                   F.st.followed, F.st.noLine, F.st.unforeseen, F.st.reasked, F.st.revealed, F.st.raiseCut, F.st.actions, F.st.maxWindow,
                   F.st.overInput, F.st.heldWalks, F.st.paced, F.st.swaps, F.st.starved, F.st.inHand, F.st.aimed, F.st.behind, F.st.behindWorst, F.st.winChecked, F.st.winShort, F.st.winShortWorst, F.st.revealCleared, F.st.early, F.st.queueOnly);
  int first = 1;
  for (int z = 0; z < 64 && k < cap; z++) if (F.st.combo[z]) { k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%d\":%d", first ? "" : ",", z, F.st.combo[z]); first = 0; }
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), "},\"chain\":{");
  first = 1;
  for (int z = 0; z < 32 && k < cap; z++) if (F.st.chain[z]) { k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%d\":%d", first ? "" : ",", z, F.st.chain[z]); first = 0; }
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), "}},\"linkBy\":{");
  static const char *CAUSE[3] = { "garbage", "swap", "alone" };
  for (int w = 0; w < 3 && k < cap; w++) {
    k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%s\":{", w ? "," : "", CAUSE[w]);
    first = 1;
    for (int z = 0; z < 32 && k < cap; z++) if (F.st.linkBy[w][z]) { k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%d\":%d", first ? "" : ",", z, F.st.linkBy[w][z]); first = 0; }
    if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), "}");
  }
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), "}");
  // (the swaps still followed when the match ends are counted by what they came to so far: nothing yet; a swap's three still waiting
  // for its line when the match ends, its FOLLOW_FOR not run out, is counted apart: wastedOpen)
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), ",\"moves\":{\"clear\":%d,\"setup\":%d,\"break\":%d,\"none\":%d,\"open\":%d,\"cells\":%d,\"together\":%d,\"wasted\":%d,\"wastedOpen\":%d,\"wastedAlone\":%d,\"refusedWaste\":%d,\"repaired\":%d,\"saved\":%d,\"guardLet\":%d,\"refusedSpoil\":%d,\"through\":%d,\"unused\":%d,\"threeBroke\":%d,\"swapBack\":%d,\"staleBack\":%d,\"committed\":%d,\"deferred\":%d,\"deferPressed\":%d,\"clearWaits\":%d,\"askedSooner\":%d,\"refusedWhy\":[%d,%d,%d,%d,%d]}",
                        F.st.moveClear, F.st.moveSetup, F.st.moveBreak, F.st.moveNone, F.nmoves, F.st.cursorCells, F.st.together, F.st.wasted, F.nw3, F.st.wastedAlone, F.st.wasteRefused, F.st.wasteRepaired, F.st.saved, F.st.guardLet, F.st.refusedSpoil, F.st.through, F.st.unused, F.st.threeBroke, F.st.swapBack, F.st.staleBack, F.committed, F.deferred, F.deferPressed, F.st.clearWaits, F.st.askedSooner, F.refWhy[0], F.refWhy[1], F.refWhy[2], F.refWhy[3], F.refWhy[4]);
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), ",\"noneBy\":{");
  first = 1;
  for (int z = 0; z < NPLAYS && k < cap; z++) if (F.st.noneBy[z]) { k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%s\":%d", first ? "" : ",", PLAY_NAME[z], F.st.noneBy[z]); first = 0; }
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), "},\"noneHow\":{\"dropped\":%d,\"on\":%d,\"last\":%d},\"noneWhy\":{", F.st.noneDropped, F.st.noneOn, F.st.noneLast);
  first = 1;
  for (int z = 0; z < NEND && k < cap; z++) if (F.st.noneWhy[z]) { k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%d\":%d", first ? "" : ",", z, F.st.noneWhy[z]); first = 0; }
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), "},\"actsBy\":{");
  first = 1;
  for (int z = 0; z <= NPLAYS && k < cap; z++) if (F.st.actsBy[z]) { k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%s\":%d", first ? "" : ",", z ? PLAY_NAME[z - 1] : "none", F.st.actsBy[z]); first = 0; }
  if (k < cap) k += snprintf(out + k, (unsigned long)(cap - k), "},\"actsLost\":{");
  first = 1;
  for (int z = 0; z < NEND && k < cap; z++) if (F.st.actsLost[z]) { k += snprintf(out + k, (unsigned long)(cap - k), "%s\"%d\":%d", first ? "" : ",", z, F.st.actsLost[z]); first = 0; }
  if (k < cap) snprintf(out + k, (unsigned long)(cap - k), "}}");
}

static void frontNew(int reaction, int ahead, int gap, int jitter) {
  if (F.pending) abortTo(F.pId);
  Board *keep[5] = { F.truth, F.expect, F.pr, F.pBoard, F.cdBoard };
  int32_t nextId = F.nextId;
  memset(&F, 0, sizeof F); memset(lineRecs, 0, sizeof lineRecs);
  F.truth = keep[0] ? keep[0] : nb_new(); F.expect = keep[1] ? keep[1] : nb_new(); F.pr = keep[2] ? keep[2] : nb_new(); F.pBoard = keep[3]; F.cdBoard = keep[4];
  for (int i = 0; i < PLANN; i++) F.planAt[i] = NUL;
  F.nextId = nextId ? nextId : 1;
  F.reaction = reaction; F.ahead = ahead; F.gap = gap; F.jitter = jitter;
  F.msPerFrame = 1000.0 / 60; F.limit = 76; F.window = 600;
  F.rnd = (uint32_t)fNow();
  memset(wasGarbage, 0, sizeof wasGarbage);
  swapRingN = 0; for (int i = 0; i < SWAPRING; i++) swapRingAt[i] = NUL;
}
