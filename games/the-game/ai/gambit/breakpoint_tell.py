# A BUILD MADE FOR A BREAKPOINT'S REPLAY -- patched into a build's source by breakpoint.sh, never into a build the games play:
#   python3 breakpoint_tell.py GAMBIT_DIR
# THE GAME TOLD: gn_tell(n, seq, at, opener, openerAt, askAt, breaks) -- whatever the frame loop had planned or asked dropped, the line the game had in
# progress at the takeover (its swaps still to press, row*8+col in the rows of the board as it stands, 0 of them: none) carried by the
# next decision as the game carried it (decide.c carryInto), and the opener's state (0 played out at openerAt, 1 on with its line in
# progress, 2 on with none).
# THINKING ON WORK, NOT TIME (GC_GAMBIT_FIXED=R units of work a millisecond): every thread's clock is the work it has done over R, from
# where it began -- the game's frame, Gambit's decision, a job handed out, a slice of the search between decisions. The game and Gambit's
# decisions take turns: a decision runs until it reaches the next frame's start, the game plays that frame (and drops, replaces or cuts the
# question as it would), the decision goes on; its answer is the frame loop's on the frame its work ends on. A decision's jobs are waited
# for whole where they are handed out (a job's clock its own, so on a worker beside the decision or ahead of it is the same job), and the
# decision's clock is moved on to their end where it would have waited for them. The same build makes the same moves on the same board,
# on any machine, every time.
# A build already patched is left as it is; one a patch does not fit says so and exits 1, and is built without it.
import os, sys

d = sys.argv[1]
paths = {k: os.path.join(d, f) for k, f in (('dec', 'decide.c'), ('nat', 'native.c'), ('clk', 'core/clock.h'), ('hst', 'host.c'), ('ans', 'answer.c'), ('frt', 'front.c'),
                                            ('srch', '../eval/native/search.h'))}
src = {k: open(p).read() for k, p in paths.items()}
frontSrc = open(os.path.join(d, 'front.c')).read()   # (an older build's frame loop has fewer of the line's fields: only those it has are told)
if 'toldInto' in src['dec'] and 'fixedEnd' in src['nat'] and 'fixedJobIn' in src['srch'] and 'breakpoint_tell.py' in src['frt']:
    sys.exit(0)


def put(k, old, new, what):
    if src[k].count(old) != 1:
        print('breakpoint_tell: the patch does not fit %s (%s)' % (d, what), file=sys.stderr)
        sys.exit(1)
    src[k] = src[k].replace(old, new)


# THE GAME TOLD
RANKED = 'static int ranked(const Read *R, const Found *S) {'
CARRIED = '    if (R->guides.n && (ccPre = carriedCand(R, &ckPre, &cwaitPre)))'
if 'static int carryInto(Carry *C' not in src['dec']:
    print('breakpoint_tell: the patch does not fit %s (carryInto)' % d, file=sys.stderr)
    sys.exit(1)
put('dec', RANKED, 'static void toldInto(const Read *R);   // (breakpoint_tell.py)\n' + RANKED, 'ranked')
# (a question asked with no line in progress names none as -2, so -1 is the told line's alone: toldInto)
put('frt', 'q.lineFrom = F.haveLineOf ? F.lineOfId : -1;', 'q.lineFrom = F.haveLineOf ? F.lineOfId : -2;   // (breakpoint_tell.py)', 'lineFrom')
# (THE GAME'S NEXT QUESTION: the frame loop asks first for the frame the game's next decision was for, given the time the game's had -- asked
# for the frame its line in hand next presses, it is answered unjudged and the hold put in the line's place)
put('frt', 'static void afterFrame(int32_t bits) {', 'static int32_t toldAskAt;   // (breakpoint_tell.py)\nstatic void afterFrame(int32_t bits) {', 'toldAskAt')
put('frt', '  if (at - now > aheadOf()) return;\n', '  if (toldAskAt > now + 1) at = toldAskAt;   // (breakpoint_tell.py)\n  toldAskAt = 0;\n  if (at - now > aheadOf()) return;\n', 'toldAskAt ask')
put('dec', CARRIED, '    toldInto(R);\n' + CARRIED, 'carriedCand')
READ = 'static int readBoard_(Read *R) {\n'
put('dec', READ, 'static void toldState(void);   // (breakpoint_tell.py)\n' + READ + '  toldState();\n', 'readBoard_')
src['dec'] += '''
// (breakpoint_tell.py: the line told at a replay's takeover, carried by the decision after it as the game carried it; and the opener's
// state, put in force by the first decision begun after the telling -- one already thinking when it was told ends as it would have)
static int32_t toldN = -1, toldSeq[MAXLINE], toldAt[MAXLINE], toldPend, toldOpener, toldOpenerAt, toldBreaks;
// (what the told line came to at this decision, the log's told=: 0 none told; 1 the question on another line (its id after the colon), 2 the
// list asks nothing, 3 every swap pressed, 4 its anchor not found, 5 not a line, 6 judged not there, 7 not carried, 8 carried)
static int32_t toldWhy, toldWhyFrom;
static void toldState(void) {
  if (!__atomic_exchange_n(&toldPend, 0, __ATOMIC_SEQ_CST)) return;
  // (the opener played out: the mode after it in force, as the opener's end puts it; on with its line: that line the opener's)
  if (toldOpener == 0) { openerOver = 1; openerAt = toldOpenerAt;
    if (nswitch && modeRule < 0) modeRule = modeAt(0);
    int ni = modeRule >= 0 && thenRule >= 0 ? namedRule(modeRule) : -1;
    if (thenRule >= 0 && ((ni >= 0 && theTables.r[ni].table == 2) || modeRule < 0)) modeRule = thenRule; }
  else if (toldOpener == 1) opLineOn = 1;
}
int32_t toldWhyOf(int32_t *from) { *from = toldWhyFrom; int32_t w = toldWhy; toldWhy = 0; return w; }
static int32_t toldAnchorId = -1, toldAnchorRow, toldAnchorCol;
static void toldInto(const Read *R) {
  int n = __atomic_load_n(&toldN, __ATOMIC_SEQ_CST);
  toldWhy = 0; toldWhyFrom = carryFrom;
  if (n < 0) return;
  // (no line told -- the game held: the line Gambit carried while it watched is none of the game's)
  if (!n) { memset(&theCarry, 0, sizeof theCarry); __atomic_store_n(&toldN, -1, __ATOMIC_SEQ_CST); return; }
  // (every question asked on the told line carries it -- the first may be dropped for the next swap keyed, and its answer is never
  // pressed; one asked on another -- an answer's, taken since, or none in progress, -2 -- or before the telling is left as it is)
  if (carryFrom != -1) { toldWhy = 1; return; }
  memset(&theCarry, 0, sizeof theCarry);
  if (!R->guides.n) { toldWhy = 2; return; }
  // (the swaps keyed of it by the question's frame are on its board already: what is left is judged, those kept at the carry's head for
  // carriedCand to skip, as a line in progress's are)
  int done = carryPressed < 0 ? 0 : carryPressed < n ? carryPressed : n;
  if (done >= n) { toldWhy = 3; return; }
  // (named in the rows of the board at the takeover: the rows risen since put on, by a bottom-row panel no swap moves)
  int dr = 0;
  if (toldAnchorId >= 0) { dr = NOT_ASKED; for (int r = 0; r < decQ.b->nrows && dr == NOT_ASKED; r++) if (decQ.b->p[r][toldAnchorCol].f[ID] == toldAnchorId) dr = r - toldAnchorRow; if (dr == NOT_ASKED) { toldWhy = 4; return; } }
  int32_t seq[MAXLINE];
  for (int i = 0; i < n; i++) seq[i] = (CR(toldSeq[i]) + dr) * 8 + CC(toldSeq[i]);
  Cand c; static Judge J;
  if (!candOf(&c, PLAY_CARRY, seq + done, n - done, -1, 0)) { toldWhy = 5; return; }
  // (pressed straight through, as the line in progress's own candidate is (decide.c carriedCand's k2): a carry read as settled waits for the
  // board, and on a board still moving the game's line is judged dead where the game pressed it)
  c.settled = 0;
  // (a break the window cuts, judged as a new line, is carried as the game had it -- its walks then wait for the window, as a break
  // begun's do (decide.c carriedCand))
  if (!judgeCand(R, &c, &J)) { if (!toldBreaks) { toldWhy = 6; return; } memset(&J, 0, sizeof J); J.k = c; J.aim = -1; J.apBroke = 1; J.settled = c.settled; }
  if (!carryInto(&theCarry, R, &J, -1, 0)) { memset(&theCarry, 0, sizeof theCarry); toldWhy = 7; return; }
  toldWhy = 8;
  // (a line the game played for a break is carried as a break begun: its walks wait for the window, as the game's did -- judged here
  // as a new line, the window cuts it where its walk is over the window, and it breaks nothing)
  if (toldBreaks) theCarry.broke = 1;
  for (int i = theCarry.nrest - 1; i >= 0; i--) { theCarry.rest[i + done] = theCarry.rest[i]; theCarry.risen[i + done] = theCarry.risen[i]; theCarry.at[i + done] = theCarry.at[i]; }
  for (int i = 0; i < done; i++) { theCarry.rest[i] = seq[i]; theCarry.risen[i] = 0; theCarry.at[i] = 0; }
  // (each swap's walk begun no sooner than the game judged it to begin, as the game's line in progress was: judged afresh here, the next
  // swap comes due as soon as it can, its pair perhaps still held, and the line waits for the board where the game's did not)
  for (int i = done; i < n && i < MAXLINE; i++) if (toldAt[i] > theCarry.at[i]) theCarry.at[i] = toldAt[i];
  theCarry.nrest += done;
  if (toldOpener == 1) for (int i = 0; i < theTables.n; i++) if (theTables.r[i].table == 2) { theCarry.rule = i; break; }
}
'''
src['nat'] += '''
// (breakpoint_tell.py: the game told at a replay's takeover -- the line in progress, the opener's state)
void gn_tell(int n, const int32_t *seq, const int32_t *at, int opener, int openerAtClock, int askAt, int breaks) {
  toldBreaks = breaks;
  dropAll();   // (whatever was planned or asked before: the line carried is the game's)
  // (and no board expected next: the one predicted came from Gambit's own plan while it watched, and the game's last keys -- a walk
  // under way at the takeover -- are not in it; held to it, the first frame after the takeover differs and drops the line told)
  F.haveExpect = 0;
  toldAskAt = askAt;
  // (and the answers' times the game's frame loop paces its questions by: while Gambit watched, each question was cut by the next frame's,
  // its time a few ms, and the questions after the takeover were asked a few frames ahead, every candidate unjudged -- the game's own took
  // up to a reaction each, the most one counts for: front.c take)
  F.nthinking = 0; while (F.nthinking < FTHINK) F.thinking[F.nthinking++] = (F.reaction + 1) * F.msPerFrame;
  int tn = n < 0 ? -1 : n > MAXLINE ? MAXLINE : n;
  for (int i = 0; i < tn; i++) { toldSeq[i] = seq[i]; toldAt[i] = at ? at[i] : 0; }
  // (the bottom-row panel the told line is found again by, as the board stands at the takeover: one no swap of it moves)
  toldAnchorId = -1;
  if (F.truth) for (int c = 1; c <= W && toldAnchorId < 0; c++) {
    const int32_t *f = F.truth->p[1][c].f; int touched = 0;
    for (int i = 0; i < tn; i++) if (CR(seq[i]) == 1 && (CC(seq[i]) == c || CC(seq[i]) + 1 == c)) touched = 1;
    if (!touched && f[ID] != NUL && f[COLOR] > 0 && !f[ISGARBAGE]) { toldAnchorId = f[ID]; toldAnchorRow = 1; toldAnchorCol = c; } }
  __atomic_store_n(&toldN, tn, __ATOMIC_SEQ_CST);
  toldOpener = opener; toldOpenerAt = openerAtClock;
  // (and the line handed to the frame loop as the game's had it, each swap keyed from the frame it was judged from, pressed on while the
  // next decision thinks; that decision carries what is left of it, the swaps pressed by its frame skipped -- the line in progress:
  // lineFrom -1, the told carry's id)
  if (tn > 0) {
    F.lineN = tn; for (int i = 0; i < tn; i++) { F.line[i] = toldSeq[i]; F.lineAt[i] = at ? at[i] : 0; }
    F.haveLineOf = 1; F.lineOfId = -1; F.lineOfPressed = 0; F.lineOfSwap = 0; F.lineOfMoved = 0;
    F.lineMode = modeAt(F.truth ? F.truth->clock + 1 : 0);%s F.lineAsked = F.now;
    F.lineWastes = 0; F.linePlay = PLAY_CARRY + 1;
  }
  __atomic_store_n(&toldPend, 1, __ATOMIC_SEQ_CST);
}
''' % ''.join(' F.%s = %s;' % (f, v) for f, v in (('lineGuardAll', 0), ('lineTap', 0), ('lineKept', 1)) if f in frontSrc)

if src['ans'].count('  if (carryStale) { L_s(" cstale=");') == 1:   # (the told= log, where the build has the place for it)
  put('ans', '  if (carryStale) { L_s(" cstale=");',
      '  { extern int32_t toldWhyOf(int32_t *); int32_t tf; int32_t tw = toldWhyOf(&tf); if (tw) { L_s(" told="); L_i(tw); L_s(":"); L_i(tf); } }   // (breakpoint_tell.py)\n'
      '  if (carryStale) { L_s(" cstale=");', 'told log')

# THINKING ON WORK, NOT TIME
put('clk', 'static void clockCharge(int64_t units) { clockWork += units > 0 ? units : 1; }',
    "// (breakpoint_tell.py: this thread's work, the clock a replay runs on; every thread's, what a decision did on the real clock)\n"
    "static LOCAL int64_t fixedMyWork; static LOCAL int32_t fixedIn; static int64_t *fixedAll[64]; static int32_t fixedAllN;\n"
    "static void clockCharge(int64_t units) {\n"
    "  clockWork += units > 0 ? units : 1; fixedMyWork += units > 0 ? units : 1;\n"
    "  if (!fixedIn) { fixedIn = 1; int k = __atomic_fetch_add(&fixedAllN, 1, __ATOMIC_SEQ_CST); if (k < 64) __atomic_store_n(&fixedAll[k], &fixedMyWork, __ATOMIC_SEQ_CST); }\n"
    "}\n"
    "static int64_t fixedAllWork(void) {\n"
    "  int64_t s = 0; int n = __atomic_load_n(&fixedAllN, __ATOMIC_SEQ_CST); if (n > 64) n = 64;\n"
    "  for (int i = 0; i < n; i++) { int64_t *w = __atomic_load_n(&fixedAll[i], __ATOMIC_SEQ_CST); if (w) s += __atomic_load_n(w, __ATOMIC_RELAXED); }\n"
    "  return s;\n"
    "}",
    'clockCharge')
# (the pool's jobs: each on the clock of the thread that handed it out, from then; handed out, waited for whole; the hand back at the
# jobs' end, unless they were told to stop)
put('srch', 'static void runTask(int32_t i) {',
    'static void fixedJobIn(void), fixedJobOut(void), fixedHandOut(void), fixedJobsWait(int32_t n), fixedCatchUp(void);   // (breakpoint_tell.py)\n'
    'static void runTask(int32_t i) {', 'runTask')
put('srch', '  if (mv == JOB_TASK) { pool.job(t[0]); PUT(t[3], 0); return; }',
    '  if (mv == JOB_TASK) { fixedJobIn(); pool.job(t[0]); fixedJobOut(); PUT(t[3], 0); return; }', 'runTask job')
put('srch', '  pool.job = job;\n  __atomic_store_n(&side.open, 1, __ATOMIC_RELEASE);', '  fixedHandOut();\n  pool.job = job;\n  __atomic_store_n(&side.open, 1, __ATOMIC_RELEASE);', 'startJobs hand')
put('srch', '  __atomic_store_n(&poolBusy, 1, __ATOMIC_RELEASE);\n  return 1;\n}', '  __atomic_store_n(&poolBusy, 1, __ATOMIC_RELEASE);\n  fixedJobsWait(n);\n  return 1;\n}', 'startJobs wait')
put('srch', '  if (x->n > x->cap) x->n = x->cap;\n}\nstatic int runPhase', '  if (x->n > x->cap) x->n = x->cap;\n  fixedCatchUp();\n}\nstatic int runPhase', 'finishPhase')
# (the search between decisions: a slice a frame, on the frame's clock, the frame waiting for it)
put('ans', '        clockWork = 0; clockAborted = 0; clockPoll = 0; clockShare = nowMs() + ON_SLICE_MS;',
    '        { void fixedSliceIn(void); fixedSliceIn(); }   // (breakpoint_tell.py)\n'
    '        clockWork = 0; clockAborted = 0; clockPoll = 0; clockShare = nowMs() + ON_SLICE_MS;', 'slice')
put('nat', '  onGrant(0);', '  onGrant(fixedOn());', 'onGrant')
# (on work the game waits for Gambit: the frames played back to back up to the takeover -- the rebuild, the watching -- are no burst a
# decision allows for; counted, every decision for the input window after the takeover was cut THINK_FRAMES after it began, its searches
# given nothing and its lines left unjudged)
put('nat', '  __atomic_store_n(&gameBurst, worst, __ATOMIC_SEQ_CST);', '  __atomic_store_n(&gameBurst, fixedOn() ? 0 : worst, __ATOMIC_SEQ_CST);   // (breakpoint_tell.py)', 'gameBurst')
# (the readiness handed out beside a decision searched to the decision's deadline: on the clock the next decision takes it back
# (readyStop) about then; on work, waited for where it is handed out, with no deadline it would be searched whole)
put('dec', '  readyJobWork = clockWork; readyJobEnd = 0;', '  readyJobWork = clockWork; readyJobEnd = 0;\n  { int fixedOnD(void); if (fixedOnD()) readyJobEnd = clockDue; }   // (breakpoint_tell.py)', 'readyJobEnd')
src['nat'] += '\nint fixedOnD(void) { return fixedOn(); }   // (breakpoint_tell.py: decide.c asks)\n'
put('nat', 'double clock_ms(void) { return hostNowMs(); }', """double hostFixedRate(void), hostFixedJobShare(void);
// (breakpoint_tell.py: the clock on work -- each thread's own: the game's, its frame's start and its work since; Gambit's, its decision's
// start and its work since (and the jobs it waited on); a job's, when it was handed out and its work since; a slice of the search between
// decisions, its frame's start and its work since. Gambit's thread, deciding, waits where it reaches the next frame's start while the game
// plays that frame)
#define FIXED_FRAME (1000.0 / 60)
static double fixedJobShare = -1, fixedRate = -1, fixedFrameMs, fixedNextMs, fixedStart, fixedBusyUntil, fixedPostedMs, fixedHand;
static int64_t fixedFrameWork0, fixedJobsEndUs; static int32_t fixedDeciding, fixedTurn, fixedGo, fixedStop0, fixedJobsOn, gambitDoing;
static LOCAL int32_t fixedRole, fixedTook, fixedSRole; static LOCAL double fixedBase, fixedCatch, fixedSBase; static LOCAL int64_t fixedWork0, fixedSWork0;
enum { FX_OTHER, FX_GAMBIT, FX_JOB, FX_SLICE, FX_GAME };
int sched_yield(void);
static void fixedYield(void) { sched_yield(); }   // (a thread waiting its turn gives its core to the ones working)
static int fixedOn(void) { if (fixedRate < 0) fixedRate = hostFixedRate(); return fixedRate > 0; }
static double fixedNow(void) {
  switch (fixedRole) {
    case FX_GAMBIT: return fixedStart + fixedCatch + (double)(fixedMyWork - fixedWork0) / fixedRate;
    case FX_JOB: if (fixedJobShare < 0) fixedJobShare = hostFixedJobShare(); return fixedBase + (double)(fixedMyWork - fixedWork0) / (fixedRate * fixedJobShare);
    case FX_SLICE: return fixedBase + (double)(fixedMyWork - fixedWork0) / fixedRate;
    case FX_GAME: return fixedFrameMs + (double)(fixedMyWork - fixedFrameWork0) / fixedRate;
    default: return fixedFrameMs;
  }
}
double clock_ms(void) {
  if (!fixedOn()) return hostNowMs();
  double v = fixedNow();
  while (fixedRole == FX_GAMBIT && __atomic_load_n(&gambitDoing, __ATOMIC_SEQ_CST) == 2 && __atomic_load_n(&fixedDeciding, __ATOMIC_SEQ_CST) && v >= fixedNextMs) {
    __atomic_store_n(&fixedTurn, 0, __ATOMIC_SEQ_CST);
    while (!__atomic_load_n(&fixedTurn, __ATOMIC_SEQ_CST)) fixedYield();
  }
  return v;
}
static void fixedJobIn(void) {
  if (!fixedOn()) return;
  fixedSRole = fixedRole; fixedSBase = fixedBase; fixedSWork0 = fixedWork0;
  fixedRole = FX_JOB; fixedBase = fixedHand; fixedWork0 = fixedMyWork;
}
static void fixedJobOut(void) {
  if (!fixedOn()) return;
  int64_t e = (int64_t)(fixedNow() * 1000), o = __atomic_load_n(&fixedJobsEndUs, __ATOMIC_SEQ_CST);
  while (e > o && !__atomic_compare_exchange_n(&fixedJobsEndUs, &o, e, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {}
  fixedRole = fixedSRole; fixedBase = fixedSBase; fixedWork0 = fixedSWork0;
}
static void fixedHandOut(void) {
  if (!fixedOn()) return;
  fixedHand = clock_ms(); __atomic_store_n(&fixedJobsEndUs, (int64_t)(fixedHand * 1000), __ATOMIC_SEQ_CST);
  fixedStop0 = __atomic_load_n(&jobStop, __ATOMIC_SEQ_CST); fixedJobsOn = 1;
}
static void fixedJobsWait(int32_t n) {
  if (!fixedOn()) return;
  for (int32_t i = 0; i < n; i++) while (__atomic_load_n(&jobRes.a[i], __ATOMIC_SEQ_CST) == PENDING) fixedYield();
}
static void fixedCatchUp(void) {
  if (!fixedOn() || !fixedJobsOn) return;
  fixedJobsOn = 0;
  if (fixedRole != FX_GAMBIT || __atomic_load_n(&jobStop, __ATOMIC_SEQ_CST) != fixedStop0) return;
  double e = (double)__atomic_load_n(&fixedJobsEndUs, __ATOMIC_SEQ_CST) / 1000, v = fixedNow();
  if (e > v) fixedCatch += e - v;
}
void fixedSliceIn(void) { if (fixedOn()) { fixedRole = FX_SLICE; fixedBase = fixedFrameMs; fixedWork0 = fixedMyWork; } }""", 'clock_ms')
put('nat', 'static void postQuestion(FQuestion *q) {', """// (breakpoint_tell.py: answers held until the frame their work ends on)
#define FIXEDN 8
static FAnswer fixedHeld[FIXEDN]; static int32_t fixedHeldAt[FIXEDN], fixedHeldN;
static void fixedRelease(int32_t clock) {
  int k = 0;
  for (int i = 0; i < fixedHeldN; i++) {
    if (fixedHeldAt[i] <= clock) { if (ansN == ANSN) { ansHead = (ansHead + 1) % ANSN; ansN--; } answers[(ansHead + ansN) % ANSN] = fixedHeld[i]; ansN++; }
    else { fixedHeld[k] = fixedHeld[i]; fixedHeldAt[k] = fixedHeldAt[i]; k++; }
  }
  fixedHeldN = k;
}
// (the end of a frame: Gambit's thread has its turn up to the next frame's start -- the decision going on, and once it ends the question
// waiting, begun no sooner than it was posted or the last ended)
static void fixedEnd(int32_t clock) {
  fixedNextMs = (clock + 1) * FIXED_FRAME;
  for (int guard = 0; guard < 64; guard++) {
    if (!__atomic_load_n(&fixedDeciding, __ATOMIC_SEQ_CST)) {
      hostLock(); int has = qHas; hostUnlock();
      if (!has) return;
      double start = fixedPostedMs > fixedBusyUntil ? fixedPostedMs : fixedBusyUntil;
      if (start >= fixedNextMs) return;
      fixedStart = start;
      __atomic_store_n(&fixedTurn, 1, __ATOMIC_SEQ_CST);
      __atomic_store_n(&fixedDeciding, 1, __ATOMIC_SEQ_CST);
      hostLock(); fixedGo = 1; hostSignal(); hostUnlock();
    } else __atomic_store_n(&fixedTurn, 1, __ATOMIC_SEQ_CST);
    while (__atomic_load_n(&fixedTurn, __ATOMIC_SEQ_CST)) fixedYield();
    if (__atomic_load_n(&fixedDeciding, __ATOMIC_SEQ_CST)) return;   // (paused at the next frame's start)
  }
}
static void postQuestion(FQuestion *q) {""", 'postQuestion head')
put('nat', """  qSlot = *q; copyBoard(qSlotBoard, q->b); qSlot.b = qSlotBoard;
  qHas = 1;
  hostSignal();
  hostUnlock();
}""", """  qSlot = *q; copyBoard(qSlotBoard, q->b); qSlot.b = qSlotBoard;
  qHas = 1;
  if (fixedOn()) { fixedPostedMs = fixedNow(); hostUnlock(); return; }
  hostSignal();
  hostUnlock();
}""", 'postQuestion body')
# (Gambit's thread at the top of its loop: a decision it took has ended -- answered, dropped or cut -- and the game's turn is back)
put('nat', '    doing(0);\n    hostLock();\n    while (!qHas && !qReset && !gnQuit) hostWait();',
    '    if (fixedOn()) fixedRole = FX_GAMBIT;\n'
    '    if (fixedOn() && fixedTook) { fixedTook = 0; fixedBusyUntil = fixedNow(); __atomic_store_n(&fixedDeciding, 0, __ATOMIC_SEQ_CST); __atomic_store_n(&fixedTurn, 0, __ATOMIC_SEQ_CST); }\n'
    '    doing(0);\n    hostLock();\n'
    '    while ((!qHas || (fixedOn() && !fixedGo)) && !qReset && !gnQuit) hostWait();', 'worker wait')
put('nat', '    q = qSlot; copyBoard(b, qSlotBoard); q.b = b; qHas = 0;',
    '    q = qSlot; copyBoard(b, qSlotBoard); q.b = b; qHas = 0; fixedGo = 0; fixedWork0 = fixedMyWork; fixedCatch = 0; fixedTook = 1;', 'worker take')
put('nat', '      answers[(ansHead + ansN) % ANSN] = a; ansN++;',
    '      if (fixedOn()) { if (fixedHeldN < FIXEDN) { fixedHeld[fixedHeldN] = a; fixedHeldAt[fixedHeldN] = (int32_t)(fixedNow() / FIXED_FRAME) + 1; fixedHeldN++; } }\n'
    '      else { answers[(ansHead + ansN) % ANSN] = a; ansN++; }', 'answer push')
put('nat', 'static void framePublish(int32_t clock) {', """static void fixedFrame(int32_t clock) { fixedRole = FX_GAME; fixedFrameMs = clock * FIXED_FRAME; fixedFrameWork0 = fixedMyWork; hostLock(); fixedRelease(clock); hostUnlock(); }
static void framePublish(int32_t clock) {
  if (fixedOn()) fixedFrame(clock);""", 'framePublish')
put('nat', '  gapMark();\n  return bits;\n}', '  gapMark();\n  if (fixedOn()) fixedEnd(clock);\n  return bits;\n}', 'gn_frame end')
put('nat', '  if (!workerOn) return 0;\n  return frontCountdown(left);\n}',
    '  if (!workerOn) return 0;\n  { int r = frontCountdown(left); if (fixedOn()) fixedEnd(clock); return r; }\n}', 'gn_countdown end')
put('nat', '  double t0 = clock_ms();\n  doing(2);', '  double t0 = clock_ms();\n  int64_t qWork0 = fixedMyWork, qAll0 = fixedAllWork();\n  doing(2);', 'answerOne start')
put('nat', '"%s wallMs=%d out=%d heapMB=%d rssMB=%d wait=%d given=%d fl=%d", s, (int)(clock_ms() - t0),',
    '"%s work=%lld all=%lld wallMs=%d out=%d heapMB=%d rssMB=%d wait=%d given=%d fl=%d", s, (long long)(fixedMyWork - qWork0), (long long)(fixedAllWork() - qAll0), (int)(clock_ms() - t0),', 'decision log')
# (WHY A DECISION FIRST RAN OUT, on its log line: oy=CAUSE@MS -- 1 its question aborted, 2 the frame loop's hard stop, 3 a share, 4 its due --
# and ab=COUNT:FRAME:ID/QID, the aborts the frame loop made, the frame and id of the last, and the question's id)
put('clk', '\n  if (abort_poll() == 1) { clockAborted = 1; return 1; }', '\n  if (abort_poll() == 1) { clockAborted = 1; if (!fxOutWhy) { fxOutWhy = 1; fxOutAt = nowMs(); } return 1; }', 'oy abort')
put('clk', '  if (clockFrameOut && clockFrameOut()) { if (!clockWentOut) clockWentOut = nowMs(); return 1; }',
    '  if (clockFrameOut && clockFrameOut()) { if (!clockWentOut) clockWentOut = nowMs(); if (!fxOutWhy) { fxOutWhy = 2; fxOutAt = nowMs(); } return 1; }', 'oy frame')
put('clk', '  return (clockShare && t >= clockShare) || (clockDue && t >= clockDue);\n}',
    '  { int sh = clockShare && t >= clockShare, du = clockDue && t >= clockDue; if ((sh || du) && !fxOutWhy) { fxOutWhy = sh ? 3 : 4; fxOutAt = t; } return sh || du; }\n}', 'oy share')
put('clk', 'static void clockStart(double due) { clockDue = due;', 'static LOCAL int32_t fxOutWhy; static LOCAL double fxOutAt;   // (breakpoint_tell.py)\nstatic void clockStart(double due) { fxOutWhy = 0; clockDue = due;', 'oy reset')
put('nat', 'static void abortTo(int32_t id) {\n', 'static int32_t fxAbN, fxAbFrame, fxAbId;   // (breakpoint_tell.py)\nstatic void abortTo(int32_t id) {\n  __atomic_add_fetch(&fxAbN, 1, __ATOMIC_SEQ_CST); __atomic_store_n(&fxAbFrame, F.now, __ATOMIC_SEQ_CST); __atomic_store_n(&fxAbId, id, __ATOMIC_SEQ_CST);\n', 'ab')
put('nat', '"%s work=%lld all=%lld wallMs=', '"%s oy=%d@%d ab=%d:%d:%d/%d work=%lld all=%lld wallMs=', 'oy log fmt')
put('nat', ', s, (long long)(fixedMyWork - qWork0),', ', s, fxOutWhy, (int)(fxOutAt - t0), __atomic_load_n(&fxAbN, __ATOMIC_SEQ_CST), __atomic_load_n(&fxAbFrame, __ATOMIC_SEQ_CST), __atomic_load_n(&fxAbId, __ATOMIC_SEQ_CST), q->id, (long long)(fixedMyWork - qWork0),', 'oy log args')
src['hst'] += """
// (breakpoint_tell.py: GC_GAMBIT_FIXED, the units of work a millisecond each thread's clock runs at in place of the host's; 0 or unset: the host's)
double hostFixedRate(void) { const char *e = getenv("GC_GAMBIT_FIXED"); return e && *e ? atof(e) : 0; }
// (and RATE:SHARE: the workers' jobs think at SHARE of that rate -- on a runner they run at the idle class, on what the game, its
// X server and Gambit's own thread leave of four threads that are two cores' worth; none: the same rate)
double hostFixedJobShare(void) { const char *e = getenv("GC_GAMBIT_FIXED"), *s = e ? strchr(e, ':') : 0; double v = s ? atof(s + 1) : 1; return v > 0 && v <= 1 ? v : 1; }
"""
for k, p in paths.items():
    open(p, 'w').write(src[k])
