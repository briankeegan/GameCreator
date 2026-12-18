// GAMBIT'S SURVIVAL SEARCH: lines of swaps played one after another, a beam of the boards lost latest left alone, of
// those held longest -- the frame the garbage queued could next drop (the line's frames, then the later of stop + pre-stop and the
// shake) -- then the least garbage, the most panels kept, the most room over the stack; each step's clears held to the list. The first line whose
// board, left alone, is still alive at `to` (frames from now) and `rest` past its own end, and passes the shared line check, is the
// answer; else the line whose board is lost latest. And THE FRAMES UNTIL THE BOARD IS LOST IF NOTHING IS DONE (diesIn).

#define OUT_SEQ 16
#define OUT_DEPTH 16   // (the swaps deep the survival beam may grow: its clock stops it first on a busy decision -- a level is begun only
                       // while the time it takes is left -- and a board with time to spare is searched further: OUT_SEQ holds the line)
#define OUT_WIDTH 60   // (the survival beam's width at its first pass, doubled while no line lives and time is left: outliveSave)
typedef struct { int32_t n, nseq, seq[OUT_SEQ], room, h, g, p, lost, acts, three; } OItem;   // acts: the cursor's actions for its swaps, from the root's cursor; three: the frame (plus one) of a three of the line no later step has paid off yet, 0 none
#define OUT_ALTS 2
#define OUT_POOL 8
// (alt: the next answers, each begun by a swap of its own -- the decision judges them in turn where the judge takes the first out, decide.c)
typedef struct { int32_t set, nseq, seq[OUT_SEQ], lostAt, acts, panels, nalt, altN[OUT_ALTS], alt[OUT_ALTS][OUT_SEQ], altLost[OUT_ALTS]; } Outlived;
static LOCAL int outFree;   // (the save pass: steps not held to the list -- outliveSave)
static int stepOut(Ctx *x, int n) { return !outFree && !stepFitsAt(x, n); }
static LOCAL int32_t outListCut;   // (the steps and lines the list took out of this pass: none, and the save pass searches the same tree -- outliveSaveAt)
// (A THREE THE LINE PAYS OFF -- the owner: a three that breaks garbage or sets up a chain is not wasted: a step's clear of three that breaks
// nothing and is no link (judge.c threesOf) is carried as owed until a later step of the line breaks garbage standing still would not have
// broken by its frame (search/break.c stillAt), makes a chain or a combo of four or more longer or bigger than the board's own clears under
// way make; owed or paid past THREE_TIMELINE frames of the root the line is no line -- the judge's payoff, judge.c -- and a line ending
// owed is no answer)
static int32_t owedAfter(Ctx *x, BS *still, int out, int32_t owed, int32_t baseCombo, int32_t baseChain) {
  Stats st; if (!statsOf(x, out, &st)) return owed;
  int big = 0; for (int q = 0; q < st.n; q++) if (st.size[q] >= 4 && st.size[q] > baseCombo) big = 1;
  // (a step pays what was owed before it, never its own three: the judge credits a three's follow-through from a later step, judge.c)
  if ((st.broke > 0 && NODE(x, out)->brk > stillAt(still, NODE(x, out)->t)) || big || (st.cleared > 0 && chainOfStats(&st) >= 2 && chainOfStats(&st) > baseChain)) owed = 0;
  if (threesOf(&st) > 0 && !owed) owed = NODE(x, out)->t + 1;
  return owed;
}
static LOCAL Ctx *outCtx;   // (each thread its own: the survival search runs on a worker beside the decision -- answer.c)
static int32_t heldOf(Ctx *x, int n) { Node *e = NODE(x, n); return e->t + imax(e->stopTime + e->preStopTime, e->shakeTime); }
// (THE RESERVE: with an input allowance said, the line kept is the latest lost of those that leave OUT_RESERVE actions of it -- unless one
// that spends them is lost OUT_LATER frames later still: what a line spends comes back only a window later, and the board's next break is
// pressed out of what is left)
#define OUT_RESERVE 20
#define OUT_LATER 120
// (THE SAVE NEAREST THE CURSOR: of two lines lost at frames finite, the later loss less what its actions cost -- an action comes back a
// window later, OUT_ACT frames each (76 in 600) -- so a save across the board must buy that much more time than one at hand; one that
// lasts beats one that does not)
#define OUT_ACT 8
// (and THE PANELS KEPT: each panel a line leaves on the board is worth the frames the rise takes to bring one back at the board's speed
// (SPEED_TO_RISE_TIME a row of W) -- the next break is made of panels, so a line that buys room by clearing them buys nothing the rise
// would not give back, and one that converts garbage into panels gains them; of two that last, the one keeping more)
static LOCAL double outPerPanel;
static int outBetter(int32_t l, int32_t a, int32_t p, int32_t ol, int32_t oa, int32_t op) {
  if ((l == FOREVER) != (ol == FOREVER)) return l == FOREVER;
  double v = (l == FOREVER ? 0 : l) - (double)OUT_ACT * a + outPerPanel * p, ov = (ol == FOREVER ? 0 : ol) - (double)OUT_ACT * oa + outPerPanel * op;
  return v > ov || (v == ov && a < oa);
}
// (THE ANSWERS BESIDE IT: every line the beam would answer with, the best OUT_POOL of them kept, one to a first swap)
typedef struct { int32_t nseq, seq[OUT_SEQ], lost, acts, p; } OAlt;
static void altKeep(OAlt *pool, int *np, const OItem *it) {
  int same = -1, worst = -1;
  for (int a = 0; a < *np; a++) { if (pool[a].seq[0] == it->seq[0]) same = a; if (worst < 0 || outBetter(pool[worst].lost, pool[worst].acts, pool[worst].p, pool[a].lost, pool[a].acts, pool[a].p)) worst = a; }
  int at = same >= 0 ? (outBetter(it->lost, it->acts, it->p, pool[same].lost, pool[same].acts, pool[same].p) ? same : -1) : *np < OUT_POOL ? (*np)++ : (outBetter(it->lost, it->acts, it->p, pool[worst].lost, pool[worst].acts, pool[worst].p) ? worst : -1);
  if (at < 0) return;
  pool[at].nseq = it->nseq; pool[at].lost = it->lost; pool[at].acts = it->acts; pool[at].p = it->p;
  for (int q = 0; q < it->nseq; q++) pool[at].seq[q] = it->seq[q];
}
static void altsOn(Outlived *o, OAlt *pool, int np) {
  o->nalt = 0;
  if (!o->set || !o->nseq) return;
  int used[OUT_POOL] = { 0 };
  while (o->nalt < OUT_ALTS) {
    int b = -1;
    for (int a = 0; a < np; a++) if (!used[a] && pool[a].seq[0] != o->seq[0] && (b < 0 || outBetter(pool[a].lost, pool[a].acts, pool[a].p, pool[b].lost, pool[b].acts, pool[b].p))) b = a;
    if (b < 0) break;
    used[b] = 1;
    o->altN[o->nalt] = pool[b].nseq; o->altLost[o->nalt] = pool[b].lost;
    for (int q = 0; q < pool[b].nseq; q++) o->alt[o->nalt][q] = pool[b].seq[q];
    o->nalt++;
  }
}
// (A LATER SWAP THAT LEAVES THE RISE A THREE: the judge tests each swap of a line after its first, in the rows the rise reaches, as the
// press guard tests every press (judge.c riseLater) -- a line with one is dropped there, so it is never the answer here)
static int riseLaterOf(Ctx *x, int root, const int32_t *seq, int nseq) {
  int n = root;
  for (int i = 0; i < nseq; i++) {
    if (i >= 1 && CR(seq[i]) <= RISE_ROWS && firstRise(x, n, CR(seq[i]), CC(seq[i]))) return 1;
    int out = step(x, n, MK_SWAP, CR(seq[i]), CC(seq[i]), 0);
    if (!liveNode(x, out)) return 0;
    n = out;
  }
  return 0;
}
// (A SAVE THE DECISION WOULD DROP AS A THREE WASTED IS NO SAVE: the line judged as the decision judges the survival line -- pressed
// straight through, its walks waiting for the window under garbage, re-judged settled where a swap is not there while the board moves
// (rank.c judgeCand) -- and dropped where a three of it has no payoff of its own after it, or is left for the rise. A three its own
// payoff follows without using what it dropped is wasted all the same (judge.c threesThrough), but the line is the board's save where
// it outlives every clean line by a break's time, and the decision keeps it so (decide.c isSave): the search returns it. Dropped here,
// the beam searches on for a line that wastes none. A line the judge cannot play out, or not in the time, is
// left to the decision)
static int outWastes(const Question *q, const int32_t *seq, int nseq) {
  JudgeOpts jo = { 0, q->tight, NOT_ASKED, 0, 0, -1, 0, 0 };
  jo.winWait = decF.under;
  Judged j;
  judge(q, seq, nseq, &jo, &j);
  if (!j.dead && !j.late && j.cut >= 0 && j.cutWhy == 2) { jo.settled = 1; judge(q, seq, nseq, &jo, &j); }
  if (j.dead || j.late || j.cut >= 0) return 0;
  return j.threes > j.threesFollowed || j.riseMade;
}
// THE LINE PLAYED FROM THE ROOT as the beam steps it -- each swap one the board has there, its walk one the window pays for, its step
// held to the list, the first never the swap back: the node it ends on and the actions it walks (*acts), or -1.
static int outPlayed(Ctx *x, int root, BS *still, const int32_t *seq, int nseq, int32_t *acts, int32_t baseCombo, int32_t baseChain) {
  int32_t ms1[MAXROWS * W], owed = 0;
  int n = root; *acts = 0;
  for (int i = 0; i < nseq; i++) {
    const Board *pb = ensureBoard(x, n);
    int nm = swapsOfNode(x, n, ms1), has = 0;
    for (int j = 0; j < nm && !has; j++) has = ms1[j] == seq[i];
    if (!pb || !has) return -1;
    int32_t left = pressAllowance >= 0 ? allowLeftAt(NODE(x, n)->t - NODE(x, root)->t, *acts) : HOLDTIGHT + 1;
    int a = actionsFor(pb->curRow, pb->curCol, CR(seq[i]), CC(seq[i]), left);
    if (pressAllowance >= 0 && a > left) return -1;
    int out = step(x, n, MK_SWAP, CR(seq[i]), CC(seq[i]), 0);
    if (!liveNode(x, out) || stepOut(x, out)) return -1;
    if (i == 0) { Stats st; statsOf(x, out, &st); if (!firstOk(CR(seq[0]), CC(seq[0]), NODE(x, out)->brk > stillAt(still, NODE(x, out)->t) ? 2 : st.cleared > 0)) return -1; }
    if (i == 0 && firstRise(x, root, CR(seq[0]), CC(seq[0]))) return -1;
    if (i >= 1 && CR(seq[i]) <= RISE_ROWS && firstRise(x, n, CR(seq[i]), CC(seq[i]))) return -1;
    { int32_t was = owed; owed = owedAfter(x, still, out, owed, baseCombo, baseChain); if ((owed || was) && NODE(x, out)->t - NODE(x, root)->t > THREE_TIMELINE) return -1; }
    *acts += a; n = out;
  }
  // (held to its threes as the beam holds a line: none owed at its settle -- outliveIn)
  { int sn = settleOf(x, n);
    int32_t fin = sn >= 0 && liveNode(x, sn) ? owedAfter(x, still, sn, owed, baseCombo, baseChain) : owed;
    if (fin || (owed && sn >= 0 && NODE(x, sn)->t - NODE(x, root)->t > THREE_TIMELINE)) return -1; }
  return n;
}
// NO SWAP THE BOARD LIVES AS LONG WITHOUT (the owner: no walk far away that does nothing): the answer's swaps left out one at a time,
// the one whose leaving saves the cursor the most actions first -- the line played again without it, and kept so where its board, left
// alone, is lost no sooner and it walks fewer actions; each swap asked once, while the search's time lasts.
static void outLean(const Question *q, Ctx *x, int root, BS *still, Outlived *o, int32_t to, int32_t rest, double until, int32_t baseCombo, int32_t baseChain) {
  int32_t asked[OUT_SEQ] = { 0 };
  const Board *rb = ensureBoard(x, root);
  while (rb && o->set && o->nseq > 1 && nowMs() < until) {
    int32_t cut[OUT_SEQ], best = -1, bestActs = 0, n = 0;
    for (int i = 0; i < o->nseq; i++) {
      if (asked[i]) continue;
      int32_t r = rb->curRow, c = rb->curCol, acts = 0;
      for (int k = 0; k < o->nseq; k++) if (k != i) { acts += actionsFor(r, c, CR(o->seq[k]), CC(o->seq[k]), HOLDTIGHT + 1); r = CR(o->seq[k]); c = CC(o->seq[k]); }
      if (best < 0 || acts < bestActs) { best = i; bestActs = acts; }
    }
    if (best < 0) break;
    asked[best] = 1;
    for (int k = 0; k < o->nseq; k++) if (k != best) cut[n++] = o->seq[k];
    int32_t acts, end = outPlayed(x, root, still, cut, n, &acts, baseCombo, baseChain);
    if (end < 0 || acts >= o->acts) continue;
    int32_t lost = lostAlone(x, end, imax(to, NODE(x, end)->t + rest));
    if (lost == NOT_ASKED || (lost != FOREVER && (o->lostAt == FOREVER || lost < o->lostAt))) continue;
    if (lost == FOREVER && !outFree && !lineFits(cut, n, 0)) continue;
    if (outWastes(q, cut, n)) continue;
    for (int k = best; k < n; k++) { o->seq[k] = cut[k]; asked[k] = asked[k + 1]; }
    o->nseq = n; o->acts = acts; o->lostAt = lost; { const Board *eb = ensureBoard(x, end); if (eb) o->panels = panelsOn(eb); }
  }
}
typedef struct { OItem level[PLAN_POOL], kids[PLAN_KIDS], top[PLAN_POOL]; int32_t idx[PLAN_KIDS], tmpI[PLAN_KIDS], kh[PLAN_KIDS], kr[PLAN_KIDS],
  kg[PLAN_KIDS], kl[PLAN_KIDS], ka[PLAN_KIDS], kp[PLAN_KIDS], ms1[MAXROWS * W], bPar[PLAN_KIDS], bMv[PLAN_KIDS], bAt[PLAN_KIDS + 1]; } OBeam;
static LOCAL OBeam *outBeam;
static Outlived outliveIn(const Question *q, int32_t to, int32_t rest, double ms, int depth, int width) {
  Outlived best, over; memset(&best, 0, sizeof best); memset(&over, 0, sizeof over);
  static LOCAL OAlt pool[OUT_POOL]; int npool = 0;
  double t0 = nowMs(), perStep = 0;
  Ctx *x = outCtx = ctxOf(outCtx);
  outListCut = 0;
  outPerPanel = q->b && q->b->speed >= 1 && q->b->speed <= 99 ? SPEED_TO_RISE_TIME[q->b->speed - 1] / (double)W : 0;
  int root = rootOf(x, q);
  if (root < 0) return best;
  BS still; memset(&still, 0, sizeof still); still.x = x; still.root = root;
  // (the board's own: the chain and the biggest combo its clears under way make settled -- a three is paid by the line's own, judge.c)
  int32_t baseCombo = 0, baseChain = 0;
  { int sb = settleOf(x, root); Stats bs; if (liveNode(x, sb) && statsOf(x, sb, &bs) && bs.cleared > 0) { baseChain = chainOfStats(&bs); baseCombo = biggestOf(&bs); } }
  // (the beam, each thread its own -- the worker's survival job and the decision's own run at once on a doomed question, answer.c svMain:
  // taken from the heap once, on the thread's first search)
  if (!outBeam) outBeam = (OBeam *)grab(sizeof(OBeam));
  if (!outBeam) return best;
  OItem *level = outBeam->level, *kids = outBeam->kids, *top = outBeam->top;
  int32_t *idx = outBeam->idx, *tmpI = outBeam->tmpI, *kh = outBeam->kh, *kr = outBeam->kr, *kg = outBeam->kg, *kl = outBeam->kl, *ka = outBeam->ka,
          *kp = outBeam->kp, *ms1 = outBeam->ms1, *bPar = outBeam->bPar, *bMv = outBeam->bMv, *bAt = outBeam->bAt;
  int nlev = 1;
  memset(&level[0], 0, sizeof level[0]); level[0].n = root;
  int keep = pressAllowance >= 0 ? allowLeftAt(0, 0) - OUT_RESERVE : 1 << 20;
  for (int d = 1; d <= depth && nlev; d++) {
    double tl = nowMs();
    int nsteps = 0;
    for (int i = 0; i < nlev; i++) nsteps += swapsOfNode(x, level[i].n, ms1);
    // (a level is begun only while what the last took a step, over this one's steps, is left)
    if (nowMs() - t0 + perStep * nsteps > ms) break;
    int nk = 0;
    // (the level's swaps stepped on every thread first, then taken in this order: core/nodes.h stepBatch)
    int nb = 0;
    for (int i = 0; i < nlev; i++) {
      bAt[i] = nb;
      int nm = swapsOfNode(x, level[i].n, ms1);
      // (THE WINDOW HOLDS THE LINE: a swap whose walk is over what the input window leaves at its frame is not there to press -- the judge
      // cuts the line at it and a line cut is dropped whole, so the search never steps one: every swap of the line it keeps is one the
      // window pays for, by the judge's own count (core/nodes.h allowLeftAt, actionsFor))
      const Board *pb = pressAllowance >= 0 ? ensureBoard(x, level[i].n) : 0;
      int32_t left = pb ? allowLeftAt(NODE(x, level[i].n)->t - NODE(x, root)->t, level[i].acts) : -1;
      for (int j = 0; j < nm && nb < PLAN_KIDS; j++) {
        if (pb && actionsFor(pb->curRow, pb->curCol, CR(ms1[j]), CC(ms1[j]), left) > left) continue;
        bPar[nb] = level[i].n; bMv[nb++] = ms1[j];
      }
    }
    bAt[nlev] = nb;
    stepBatch(x, bPar, bMv, MK_SWAP, nb);
    for (int i = 0; i < nlev; i++) {
      for (int b = bAt[i], j = 0; b < bAt[i + 1] && nk < PLAN_KIDS; b++, j++) {
        ms1[j] = bMv[b];
        int out = stepTake(x, b, level[i].n, MK_SWAP, bMv[b]);
        if (!liveNode(x, out)) continue;
        if (stepOut(x, out)) { outListCut++; continue; }
        if (d == 1) { Stats st; statsOf(x, out, &st); if (!firstOk(CR(ms1[j]), CC(ms1[j]), NODE(x, out)->brk > stillAt(&still, NODE(x, out)->t) ? 2 : st.cleared > 0)) continue; }
        // (a first swap that leaves a three for the rise to make is a three the judge counts the line's: judge.c firstRise, riseMade)
        if (d == 1 && firstRise(x, root, CR(ms1[j]), CC(ms1[j]))) continue;
        int32_t owed = owedAfter(x, &still, out, level[i].three, baseCombo, baseChain);
        if ((owed || level[i].three) && NODE(x, out)->t - NODE(x, root)->t > THREE_TIMELINE) continue;
        Node *on = NODE(x, out);
        int dup = 0;
        for (int q2 = 0; q2 < nk && !dup; q2++) { Node *kn = NODE(x, kids[q2].n); dup = kn->hash == on->hash && kn->keyn == on->keyn && !memcmp(kn->key, on->key, sizeof(int32_t) * on->keyn); }
        if (dup) continue;
        OItem *k = &kids[nk++]; memset(k, 0, sizeof *k);
        k->n = out; k->nseq = imin(level[i].nseq + 1, OUT_SEQ); k->three = owed;
        for (int s2 = 0; s2 < level[i].nseq && s2 < OUT_SEQ; s2++) k->seq[s2] = level[i].seq[s2];
        if (level[i].nseq < OUT_SEQ) k->seq[level[i].nseq] = ms1[j];
        k->room = ensureBoard(x, out)->height - on->top; k->h = heldOf(x, out); k->g = on->garb; k->p = panelsOn(ensureBoard(x, out));
        { const Board *pb = ensureBoard(x, level[i].n); k->acts = level[i].acts + (pb ? actionsFor(pb->curRow, pb->curCol, CR(ms1[j]), CC(ms1[j]), pressAllowance >= 0 ? allowLeftAt(NODE(x, level[i].n)->t - NODE(x, root)->t, level[i].acts) : HOLDTIGHT + 1) : 0); }
      }
    }
    batchDone();
    // the boards held longest, then the least garbage, then the most panels kept (the owner: keep enough to break the garbage -- of two
    // that hold as long, the one that spent fewer threes to do it; room over the stack is bought by clearing panels, so it comes after),
    // then the fewest actions walked (the game allows 76 in 600 frames: run 4228 factory 5, 335, a survive line walked rows 9, 2, 7, 10,
    // 5 and 8 and took the window 64 to 33, held at 2 from 753 to its loss at 847), then the most room; each run on alone to the frame
    // it is lost
    for (int i = 0; i < nk; i++) { idx[i] = i; kh[i] = kids[i].h; kr[i] = kids[i].room; kg[i] = -kids[i].g; kp[i] = kids[i].p; ka[i] = -kids[i].acts; }
    sortByKeyDesc(idx, nk, kr, tmpI); sortByKeyDesc(idx, nk, ka, tmpI); sortByKeyDesc(idx, nk, kp, tmpI); sortByKeyDesc(idx, nk, kg, tmpI); sortByKeyDesc(idx, nk, kh, tmpI);
    int nkeep = imin(nk, 2 * width);
    for (int i = 0; i < nkeep; i++) top[i] = kids[idx[i]];
    for (int i = 0; i < nkeep; i++) {
      // (once a line within the reserve lives, only one that walks fewer actions is asked: of the lines that live, the one that walks least)
      if (best.set && best.lostAt == FOREVER && top[i].acts >= best.acts && top[i].p <= best.panels) continue;
      top[i].lost = lostAlone(x, top[i].n, imax(to, NODE(x, top[i].n)->t + rest));
      if (top[i].lost == FOREVER && !outFree && !lineFits(top[i].seq, top[i].nseq, 0)) { top[i].lost = -1; outListCut++; continue; }
      // (owing a three: carried in the beam for the step that pays it, never the answer -- the line's to its settle: the clears its last swaps
      // leave falling are its own, so a three among them unpaid is owed, and a chain or combo of its own there pays one, within
      // THREE_TIMELINE of the root -- as the judge counts a line, judge.c)
      { int sn = settleOf(x, top[i].n);
        int32_t fin = sn >= 0 && liveNode(x, sn) ? owedAfter(x, &still, sn, top[i].three, baseCombo, baseChain) : top[i].three;
        if (!fin && top[i].three && sn >= 0 && NODE(x, sn)->t - NODE(x, root)->t > THREE_TIMELINE) fin = 1;
        if (fin) continue; }
      if (riseLaterOf(x, root, top[i].seq, top[i].nseq)) continue;
      Outlived *o = top[i].acts <= keep ? &best : &over;
      int better = !o->set || outBetter(top[i].lost, top[i].acts, top[i].p, o->lostAt, o->acts, o->panels);
      if (better && outWastes(q, top[i].seq, top[i].nseq)) continue;
      altKeep(pool, &npool, &top[i]);
      if (better) { o->set = 1; o->acts = top[i].acts; o->panels = top[i].p; o->nseq = top[i].nseq; for (int s2 = 0; s2 < top[i].nseq; s2++) o->seq[s2] = top[i].seq[s2]; o->lostAt = top[i].lost; }
    }
    if (best.set && best.lostAt == FOREVER) { outLean(q, x, root, &still, &best, to, rest, t0 + ms, baseCombo, baseChain); altsOn(&best, pool, npool); return best; }
    for (int i = 0; i < nkeep; i++) { idx[i] = i; kl[i] = top[i].lost; }
    sortByKeyDesc(idx, nkeep, kl, tmpI);
    nlev = imin(nkeep, width);
    for (int i = 0; i < nlev; i++) level[i] = top[idx[i]];
    perStep = nsteps ? (nowMs() - tl) / nsteps : 0;
  }
  if (over.set && (!best.set || (over.lostAt == FOREVER ? best.lostAt != FOREVER : best.lostAt != FOREVER && over.lostAt > best.lostAt + OUT_LATER))) best = over;
  outLean(q, x, root, &still, &best, to, rest, t0 + ms, baseCombo, baseChain);
  altsOn(&best, pool, npool);
  return best;
}
// (its boards let go once it has answered: every thread that searches has a context of its own, and a tree held is thousands of boards)
static Outlived outlive(const Question *q, int32_t to, int32_t rest, double ms, int depth, int width) { Outlived r = outliveIn(q, to, rest, ms, depth, width); outCtx = ctxLetGo(outCtx); return r; }
// THE SAVE (the owner: death is never an option): where no line held to the list lives, the search again in the time left with its steps
// free of the list -- a combo the mode does not ask, a three its line pays off. Its line is offered only; the decision plays a combo
// outside the mode only where every line within it is lost and the combo outlasts them (decide.c)
static Outlived outliveSaveAt(const Question *q, int32_t to, int32_t rest, double ms, int depth, int width) {
  double t0 = nowMs();
  Outlived best = outlive(q, to, rest, ms, depth, width);
  if (best.set && best.lostAt == FOREVER) return best;
  // (a pass the list took nothing out of has searched the tree the save pass would: asked again, it finds the same lines in less time)
  if (!outListCut) return best;
  double left = ms - (nowMs() - t0);
  if (left < 1) return best;
  outFree = 1;
  Outlived f = outlive(q, to, rest, left, depth, width);
  outFree = 0;
  if (f.set && f.nseq && (!best.set || (f.lostAt == FOREVER ? best.lostAt != FOREVER : best.lostAt != FOREVER && f.lostAt > best.lostAt))) return f;
  return best;
}
// (WIDER WHILE TIME IS LEFT: where no line lives, the search again at twice the width, then four times, in the time the narrower left --
// a narrow beam reaches deep fast and saturates, and the escapes it misses are found wider: a line lost at least as late is kept)
#define OUT_WIDEN 4
static Outlived outliveSave(const Question *q, int32_t to, int32_t rest, double ms, int depth, int width) {
  double t0 = nowMs();
  Outlived best = outliveSaveAt(q, to, rest, ms, depth, width);
  for (int w = width * 2; w <= width * OUT_WIDEN && !(best.set && best.lostAt == FOREVER); w *= 2) {
    double left = ms - (nowMs() - t0);
    if (left < 5) break;
    Outlived b = outliveSaveAt(q, to, rest, left, depth, w);
    if (b.set && b.nseq && (!best.set || (b.lostAt == FOREVER ? best.lostAt != FOREVER : best.lostAt != FOREVER && b.lostAt > best.lostAt))) best = b;
  }
  return best;
}
static int32_t diesInOn(const Question *q, double horizon) {
  Ctx *x = outCtx = ctxOf(outCtx);
  int root = rootOf(x, q);
  if (root < 0) return 0;
  int32_t h = (int32_t)horizon; if (h < horizon) h++;
  return lostAlone(x, root, imax(1, h));
}
// (its boards let go once it has answered: every thread that searches has a context of its own, and a tree held is thousands of boards)
static int32_t diesIn(const Question *q, double horizon) { int32_t r = diesInOn(q, horizon); outCtx = ctxLetGo(outCtx); return r; }
