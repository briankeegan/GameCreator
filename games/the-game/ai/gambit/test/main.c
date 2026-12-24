// GAMBIT'S C CHECKS (./build.sh test), on Gambit's own games:
//   - the board as bits held to the cells it replaced, on boards of games and the boards one and two swaps from them (test/boards.txt);
//     every perched block the reader finds, its line played on the engine, counted by whether its block came down;
//     the line that lets the garbage down off its tallest column, played on the engine, counted by whether the garbage is nearer coming down;
//   - the decision replayed (test/decisions.txt.gz: questions from runs on the fair board, a mode each): each answered twice, the same
//     answer both times, and against test/decisions.golden -- every question whose answer moved printed, with what decided it;
//   - the answers: every mode answered, and when any candidate lives, what is played lives (or is the raise);
//   - the raise: each mode's boards cut to a low stack with nothing on it or on its way are raised, and the raise held down.
//   the rules every decision is replayed on: test/rules.words (words.js, the finish profile; its mode set a question at a time).
//   test DIR [golden|speed]: "golden" writes test/decisions.golden from this build; "speed" is the wall-clock check (speed()).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <zlib.h>
int32_t *gb_io(void);
int gb_question_bytes(int nbytes, int narr);
int gb_bits_agree(void);
int gb_bits_boards(void);
int gb_perch_counts(int which);
int gb_let_counts(int which);
int gb_four_counts(int which);
double gb_bits_ms(int cells);
int gb_replay(int nbytes, int narr, int mode, int64_t work, char *out, int cap);
void gb_replay_doomed(int on);
void gb_replay_last(int32_t *v);
void gb_replay_low(int keep);
void gb_replay_raise(int on);
int gb_front_raise(int32_t *out);
int gb_carry_short(const int32_t *rest, int n);
int gb_carry_held(const int32_t *rest, int n);
void gb_replay_allow(int allow);
int gb_wait_last(int which);
void gb_replay_enemy(int top, int out, int stop);
void gb_replay_ages(const int32_t *ages, int n);
int gb_spend_first(const int32_t *keep, int nkeep, int keepAt, const int32_t *spend, int nspend);
int gb_replay_on(int nbytes, int narr, int mode, int64_t work);
int gb_line_agree(int *n);
int gb_held_off(int *held, int *offCell);
const char *gb_line_shown(void);
int gb_front_sim(int frames, int msPerFrame, int mode, int32_t *out);
int gb_front_told(int frames, int msPerFrame, int mode, int32_t *out);
int gb_frames(int mr, int mc, int frames, int32_t *out);
int gb_clock_work(void);
int gb_switch_check(int games, int frames, int min, int max, int32_t *counts, int *nrules);
int gb_opening_check(int nbytes, int ms, int32_t *out); void gb_opening_lower(int on);
int gb_design_check(int n, int rows, int colours, int ms, unsigned seed, int32_t *out);
int gb_design_engine(int nbytes, int rows, int colours, int ms, unsigned seed, int32_t *out);
void gb_design_skill(int on, int ms);
int gb_puzzle_engine(int nbytes, const char *rows, int ms, int32_t *out);
void gb_puzzle_opts(int width, int depth);
void paThreadId(int id);
int gn_setup(int reaction, int swapGap, int cursor, int ahead, int gap, int jitter, int planHealth, const char *logPath);
int32_t *gn_io(void);
int gn_rules(int n);
void gn_rule_name(int i, const char *name);
void gn_profile(int mode, int ms, int extendMs, int width, int depth, int pool, int extendDepth, int extendOff);
#define REPLAY_WORK 20000   // a decision's work in the replay: engine frames, as step() charges them
#define WAIT_WORK 4   // the decisions' work the wait's boards are answered with: the lines that walk the window out are found from two
static int b64v(int ch) { return ch >= 'A' && ch <= 'Z' ? ch - 'A' : ch >= 'a' && ch <= 'z' ? ch - 'a' + 26 : ch >= '0' && ch <= '9' ? ch - '0' + 52 : ch == '+' ? 62 : ch == '/' ? 63 : -1; }
// a GAMBITB line's board into the io, its arrivals after it: the bytes, *narr
static int loadLine(const char *line, int *narr) {
  const char *p = strchr(line, ':');
  if (!p) return -1;
  unsigned char *out = (unsigned char *)gb_io();
  int n = 0, v = 0, bits = 0;
  for (p++; *p && *p != ' ' && *p != '\n'; p++) { int d = b64v(*p); if (d < 0) continue; v = v << 6 | d; bits += 6; if (bits >= 8) { bits -= 8; out[n++] = (unsigned char)(v >> bits & 255); } }
  int32_t *a = gb_io() + (n + 3) / 4;
  *narr = 0;
  const char *q = strstr(p, "[[");
  if (q) for (q++; *q == '['; ) { int at, w, h; if (sscanf(q, "[%d,%d,%d]", &at, &w, &h) != 3) break; a[3 * *narr] = at; a[3 * *narr + 1] = w; a[3 * *narr + 2] = h; (*narr)++; q = strchr(q, ']'); if (!q) break; q++; if (*q == ',') q++; }
  return n;
}
static int loadWords(const char *path) {
  FILE *f = fopen(path, "r");
  if (!f) return 0;
  static char line[1 << 20];
  int setup[8] = { 0 }, profile[9] = { 0 }, nrules = -1, have = 0;
  while (fgets(line, sizeof line, f)) {
    char *rest = strchr(line, ' ');
    if (!rest) continue;
    *rest++ = 0;
    if (!strcmp(line, "setup")) { sscanf(rest, "%d %d %d %d %d %d %d", &setup[0], &setup[1], &setup[2], &setup[3], &setup[4], &setup[5], &setup[6]); have |= 1; }
    else if (!strcmp(line, "profile")) { sscanf(rest, "%d %d %d %d %d %d %d %d", &profile[0], &profile[1], &profile[2], &profile[3], &profile[4], &profile[5], &profile[6], &profile[7]); have |= 2; }
    else if (!strcmp(line, "name")) { int i; char nm[64]; if (sscanf(rest, "%d %63[^\n]", &i, nm) == 2) gn_rule_name(i, nm); }
    else if (!strcmp(line, "rules")) {
      char *s = rest; int len;
      nrules = (int)strtol(s, &s, 10); len = (int)strtol(s, &s, 10);
      int32_t *io = gn_io();
      for (int i = 0; i < len; i++) io[i] = (int32_t)strtol(s, &s, 10);
      have |= 4;
    }
  }
  fclose(f);
  if (have != 7) return 0;
  gn_setup(setup[0], setup[1], setup[2], setup[3], setup[4], setup[5], setup[6], "");
  if (gn_rules(nrules) != nrules) return 0;
  paThreadId(0);   // (the checks answer on this thread, as Gambit's own does: the engine's thread 0 -- gn_setup made it the game's)
  gn_profile(profile[0], profile[1], profile[2], profile[3], profile[4], profile[5], profile[6], profile[7]);
  return 1;
}
// THE SPEED (test DIR speed): the first SPEEDQ questions answered each in the wall clock's REPLAY_MS, as a game gives it -- the engine's
// work done a decision (frames stepped), on the threads the host started (GC_GAMBIT_WORKERS)
#define SPEEDQ 60
static int speed(const char *dir) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/rules.words", dir);
  if (!loadWords(path)) return 1;
  snprintf(path, sizeof path, "%s/decisions.txt.gz", dir);
  gzFile z = gzopen(path, "r");
  if (!z) return 2;
  long long work = 0; int nq = 0;
  while (nq < SPEEDQ && gzgets(z, line, sizeof line)) {
    int mode = atoi(line);
    const char *b = strstr(line, "GAMBITQ ");
    if (!b) b = strstr(line, "GAMBITB ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    if (n < 0 || gb_replay(n, narr, mode, 0, rec, sizeof rec) < 0) continue;
    work += gb_clock_work(); nq++;
  }
  gzclose(z);
  printf("speed: %d decisions in the wall clock's time, %lld frames stepped a decision\n", nq, nq ? work / nq : 0);
  return 0;
}
// THE OPENING PLANNED (test DIR opening, its own process: no other thread has run on the boards' pools): the first boards of the
// games, each grown 300 ms -- a plan found on every one, on every thread there is
static int opening(const char *dir) {
  char path[4096]; static char line[1 << 17]; int fail = 0;
  snprintf(path, sizeof path, "%s/rules.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  { snprintf(path, sizeof path, "%s/boards.txt", dir); FILE *o = fopen(path, "r"); int tried = 0, found = 0, lv = 0, most = 0;
    while (o && tried < 6 && fgets(line, sizeof line, o)) {
      if (strncmp(line, "GAMBITB ", 8) && strncmp(line, "GAMBITO ", 8)) continue;
      int narr, n = loadLine(line, &narr); int32_t r[6];
      if (n < 0 || gb_opening_check(n, 300, r) != 0) continue;
      printf("  opening: plan of %d set-ups, scored %d cells; played back %d cells; judged chain %d combo %d\n", r[1], r[2], r[3], r[4], r[5]);
      if (getenv("GC_OPENING_WHOLE")) {
        int32_t w[6];
        gb_opening_lower(0);
        n = loadLine(line, &narr);
        if (n >= 0 && gb_opening_check(n, 300, w) == 0)
          printf("  opening, the board whole: plan of %d set-ups, scored %d cells; played back %d cells; judged chain %d combo %d\n", w[1], w[2], w[3], w[4], w[5]);
        gb_opening_lower(1);
      }
      tried++; found += r[1] >= 0; lv += r[0]; if (r[2] > most) most = r[2];
    }
    if (o) fclose(o);
    printf("%s: the opening planned -- %d of %d boards with a plan, %d levels grown in all, the best sending %d cells\n", tried && found ? "ok" : "FAIL", found, tried, lv, most);
    fail |= !tried || !found; }
  return fail;
}
// THE LOSS REPLAYED (test DIR replay LOG MODE): each of a game's last boards (GAMBITL) answered at half, once, twice and four times a
// decision's work -- whether the answer, and the break it plays, waits on the time the decision had
static int replayLoss(const char *dir, const char *log, int mode) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/rules.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  FILE *f = fopen(log, "r");
  if (!f) return 2;
  static const int mult[4] = { 1, 2, 4, 8 };
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int at = atoi(b + 8);
    for (int m = 0; m < 4; m++) {
      int narr, n = loadLine(b, &narr);
      if (n < 0 || gb_replay(n, narr, mode, (int64_t)REPLAY_WORK * mult[m] / 2, rec, sizeof rec) < 0) { printf("%d x%.1f: does not load\n", at, mult[m] / 2.0); break; }
      { int gb_order_key(void); printf("%d x%.1f: key %d | %s\n", at, mult[m] / 2.0, gb_order_key(), rec); }
    }
  }
  fclose(f);
  return 0;
}
// THE LATER LOSS BOUGHT (test DIR spend, its own process: the game's own profile, wait.words): boards of games on which a line that
// clears panels and breaks nothing was played for its later loss (spend.txt: the mode, the enemy's top row / topped out / stop time
// -- a top under 0: none --, what is kept, the line that spends, the frames ago each key inside the input window went down, the board). Kept is `-`, the hold, on a board in the wait whose
// window the spend walks out; or a break the break search finds on the board, with the frames on it fires after `@`, which leaves the
// board a break's time. A live game's boards are built from its replay page's frames, the others are the games' own dumps. Each board is answered as its game asked it and the two lines judged on it: the spend is never put first --
// rank.c waitSpent, boughtWithPanels
static int seqOf(const char *s, int32_t *out, int cap) {
  int n = 0;
  while (s && *s && *s != '@' && n < cap) { int r = atoi(s); const char *c = strchr(s, ','); if (!c) return 0; out[n++] = r * 8 + atoi(c + 1); s = strchr(s, ';'); if (s) s++; }
  return n;
}
static int spendKeptOn(const char *dir, const char *file, const char *what) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/wait.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/%s", dir, file);
  FILE *f = fopen(path, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
  int boards = 0, first = 0, unjudged = 0;
  while (fgets(line, sizeof line, f)) {
    int mode, top, out, stop; char keep[256], spend[256]; static char aged[2048];
    const char *b = strstr(line, "GAMBITL ");
    if (!b || sscanf(line, "%d %d/%d/%d %255s %255s %2047s", &mode, &top, &out, &stop, keep, spend, aged) != 7) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1); gb_replay_enemy(top, out, stop);
    { int32_t ages[512]; int na = 0; for (const char *q = aged; *q && na < 512; ) { ages[na++] = atoi(q); q = strchr(q, ','); if (!q) break; q++; } gb_replay_ages(ages, na); }
    if (n < 0 || gb_replay(n, narr, mode, (int64_t)REPLAY_WORK * WAIT_WORK, rec, sizeof rec) < 0) continue;
    int32_t ks[64], ss[64]; int nk = keep[0] == '-' ? 0 : seqOf(keep, ks, 64), ns = seqOf(spend, ss, 64);
    const char *at = strchr(keep, '@');
    int r = gb_spend_first(ks, nk, at ? atoi(at + 1) : -1, ss, ns);
    boards++;
    if (r < 0) { unjudged++; printf("  a line that does not judge (board %d)\n", atoi(b + 8)); }
    if (r > 0) { first++; printf("  the spend put first (board %d, mode %d): %s over %s\n", atoi(b + 8), mode, spend, keep[0] == '-' ? "the hold" : keep); }
  }
  fclose(f);
  gb_replay_enemy(-1, 0, 0);
  printf("%s: %s -- %d boards, the spend put first on %d\n", first || unjudged || !boards ? "FAIL" : "ok", what, boards, first);
  return first || unjudged || !boards;
}
static int spendKept(const char *dir) { return spendKeptOn(dir, "spend.txt", "the later loss bought"); }
// THE CHAIN THAT BUYS NO LIFE (test DIR chain, the game's own profile, wait.words): boards of games under garbage on which fill's
// chain line, breaking a block and lost on the hold's own frame, was played over the hold and left the window under a break's walk at
// the next landing (chain.txt: the mode, the enemy's top row / topped out / stop time as the decision logged it, the game, the board). Each is answered as its game asked it: the hold is played -- rank.c
// fillChainOverPlain
#define CHAIN_WORK 2000000   // (the work the game's own decision had, near enough: at a replay's 20,000 the chain's line is not found)
static int chainKeptOn(const char *dir, const char *name, int row) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/wait.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/%s", dir, name);
  FILE *f = fopen(path, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
  int boards = 0, held = 0;
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int mode = 0, top = -1, out = 0, stop = 0, narr, n;
    if (sscanf(line, "%d %d/%d/%d", &mode, &top, &out, &stop) != 4) continue;
    n = loadLine(b, &narr);
    gb_replay_enemy(top, out, stop);   // (the enemy as the game had it: without it the board is not the decision's -- run 28644 combo_storm 8, 4069, answers the game's play on the bare board and another line with the enemy, on every build: no row of this file)
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1);
    if (n < 0 || gb_replay(n, narr, mode, CHAIN_WORK, rec, sizeof rec) < 0) continue;
    boards++;
    if (!strncmp(rec, "move 0 ", 7)) held++; else if (!row) printf("  a line played over the hold (board %d): %.60s\n", atoi(b + 8), rec);
  }
  fclose(f);
  gb_replay_allow(-1); gb_replay_enemy(-1, 0, 0);
  if (row) { printf("%s: a row broken on the hold's own frame stays over the hold -- %d boards, the hold played on %d\n", boards && !held ? "ok" : "FAIL", boards, held); return !(boards && !held); }
  printf("%s: the chain that buys no life is not played over the hold -- %d boards, the hold played on %d\n", boards && held == boards ? "ok" : "FAIL", boards, held);
  return !(boards && held == boards);
}
// (and chainrow.txt: the same boards' kind where the line breaks a row or more -- spared, played over the hold)
static int chainKept(const char *dir) { int a = chainKeptOn(dir, "chain.txt", 0), b = chainKeptOn(dir, "chainrow.txt", 1); return a || b; }
// THE WINDOW THAT LEAVES NO BREAK (test DIR windead, its own process, as spend: windead.txt): boards of games lost with the window
// spent, each with a line that leaves the next break its walk within its own life (keep) and a later loss whose walk leaves no break's
// walk in the window before its board is lost (spend) -- the spend, lost sooner with its walk charged, is never put first: rank.c
// windowDead, walkTurns
static int windowKept(const char *dir) { return spendKeptOn(dir, "windead.txt", "the window that leaves no break"); }
// THE BREAK BEGUN, KEPT (test DIR begun, its own process, as spend: begun.txt): boards of games lost with the window spent, each with
// the line in progress -- a break that leaves the next break its walk (keep, judged as the line in progress) -- and a fresh line lost a
// break's time later that breaks no more and whose walk leaves the window no break's walk before its board is lost (spend): the line in
// progress is not put down for it -- rank.c carriedKept
void gb_spend_begun(int on);
static int begunKept(const char *dir) { gb_spend_begun(1); int r = spendKeptOn(dir, "begun.txt", "the break begun, kept"); gb_spend_begun(0); return r; }
// THE WALK FOR NOTHING (test DIR toward, its own process, as spend: toward.txt): boards under garbage where a set-up that breaks none of
// it, lost on the hold's frame, was put first for the mode's goal (the spend judged as the toward it was) -- the hold is kept: rank.c
// goalKeyUnder. And no such toward, digging for a break with the hold standing a break's time, is let spend the next break's reserve:
// rank.c digPaid
void gb_spend_toward(int on);
int gb_dig_free(void);
static int towardKept(const char *dir) {
  gb_dig_free(); gb_spend_toward(1); int r = spendKeptOn(dir, "toward.txt", "the walk for nothing"); gb_spend_toward(0);
  int freed = gb_dig_free();
  printf("%s: the dig that keeps no reserve -- %d digs let spend the next break's window with the hold standing a break's time\n", freed ? "FAIL" : "ok", freed);
  return r || freed;
}
int gb_cells(void);
// THE BOARD DRAWN (test DIR board LOG FRAME): the logged board (GAMBITL, GAMBITQ...) of that frame, top row first -- a colour's digit,
// garbage G, empty '.', a dimmed (rising) row in lower case; then the garbage on its way
static int drawBoard(const char *log, int frame) {
  FILE *f = fopen(log, "r");
  if (!f) return 2;
  static char line[1 << 17];
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL "); if (!b) b = strstr(line, "GAMBITQ "); if (!b) continue;
    if (atoi(b + 8) != frame) continue;
    int narr, n = loadLine(b, &narr);
    if (n < 0 || gb_question_bytes(n, narr) != 0) continue;
    int k = gb_cells(); int32_t *v = gb_io();
    int rows = v[0];
    printf("frame %d: %d rows, stop %d, shake %d\n", frame, rows, v[1], v[2]);
    for (int r = rows - 1; r >= 0; r--) {
      printf("%2d ", r);
      for (int c = 1; c <= 6; c++) { int o = 3 + (r * 6 + c - 1) * 3, col = v[o], g = v[o + 1]; printf("%c", g ? 'G' : col == 0 ? '.' : col >= 1 && col <= 9 ? '0' + col : '?'); }
      printf("\n");
    }
    const char *a = strstr(b, " ["); if (a) printf("on its way: %.200s", a);
    (void)k; fclose(f); return 0;
  }
  fclose(f); printf("no board at %d\n", frame); return 1;
}
// THE WAIT'S WINDOW (test DIR wait, its own process: the game's own profile, wait.words -- a combo of six is finish them's there):
// boards of games in the wait -- a slab popping, no break offered -- answered with the allowance the game gave and WAIT_WORK
// decisions' work, the lines that walk the window out found: none is played that breaks nothing, leaves the window under a break's
// walk at rest and, its walk charged, is lost sooner than the hold -- rank.c walkTurns
static int waitWindow(const char *dir) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/wait.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/wait.txt", dir);
  FILE *f = fopen(path, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
  int waits = 0, spent = 0;
  while (fgets(line, sizeof line, f)) {
    int mode = atoi(line);
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1);
    if (n < 0 || gb_replay(n, narr, mode, (int64_t)REPLAY_WORK * WAIT_WORK, rec, sizeof rec) < 0) continue;
    if (!gb_wait_last(0)) continue;
    waits++;
    if (gb_wait_last(1)) { spent++; printf("  the window walked out in the wait (mode %d): %s\n", mode, rec); }
  }
  fclose(f);
  printf("%s: the wait's window -- %d boards in the wait, %d walked the window out for no break\n", spent || !waits ? "FAIL" : "ok", waits, spent);
  return spent || !waits;
}
// THE FLIPS KEYED AS JUDGED (test DIR flips, its own process: the game's own profile, wait.words): boards where the line put first
// swaps a pair and straight back, and the swaps left without the flips could not be keyed as judged (flips.txt: the mode, the enemy
// TOP/OUT/STOP, the ages of the presses in the window, then the board with the allowance the game gave). Each is answered with
// WAIT_WORK decisions' work, then its first line is put first with a swap and its swap back before it and the swaps left due past the
// board's life: the line is played as judged, never the hold in its place -- decide.c playOf (gb_flips_late)
int gb_flips_late(void);
static int flipsKeyed(const char *dir) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/wait.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/flips.txt", dir);
  FILE *f = fopen(path, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
  int boards = 0, held = 0;
  while (fgets(line, sizeof line, f)) {
    int mode, top, out, stop; static char aged[4096];
    const char *b = strstr(line, "GAMBITL ");
    if (!b || sscanf(line, "%d %d/%d/%d %4095s", &mode, &top, &out, &stop, aged) != 5) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1); gb_replay_enemy(top, out, stop);
    { int32_t ages[512]; int na = 0; for (const char *q = aged; *q && na < 512; ) { ages[na++] = atoi(q); q = strchr(q, ','); if (!q) break; q++; } gb_replay_ages(ages, na); }
    int r = n < 0 ? -1 : gb_replay(n, narr, mode, (int64_t)REPLAY_WORK * WAIT_WORK, rec, sizeof rec);
    gb_replay_enemy(-1, 0, 0);
    if (r < 0) continue;
    boards++;
    int k = gb_flips_late();
    if (k < 0) { boards--; continue; }
    if (k == 0) { held++; printf("  the hold played for a line whose swaps left could not be keyed as judged (board %d)\n", atoi(b + 8)); }
  }
  fclose(f);
  printf("%s: the flips keyed as judged -- %d boards, %d held\n", held || !boards ? "FAIL" : "ok", boards, held);
  return held || !boards;
}
// THE LINE THAT OUTLIVES THE HOLD (test DIR reason, its own process: the game's own profile, wait.words): boards where the line put
// first had no named reason and nothing after it had one, and the hold played in its place was lost first (reason.txt: the mode, the
// enemy TOP/OUT/STOP, the ages of the presses in the window, then the board with the allowance the game gave). Each is answered with
// WAIT_WORK decisions' work, then its first line made lost REASON_SPAN frames past the hold, its walk charged: that line is kept, and
// one lost on the hold's frame gives way to it -- answer.c outlivesHold (gb_reason_keeps)
int gb_reason_keeps(int span);
#define REASON_SPAN 435   // (frames the line outlived the hold by on the board it was lost on: factory 8, fill, 3331 -- 540 against 105)
static int reasonKept(const char *dir) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/wait.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/reason.txt", dir);
  FILE *f = fopen(path, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
  int boards = 0, held = 0;
  while (fgets(line, sizeof line, f)) {
    int mode, top, out, stop; static char aged[4096];
    const char *b = strstr(line, "GAMBITL ");
    if (!b || sscanf(line, "%d %d/%d/%d %4095s", &mode, &top, &out, &stop, aged) != 5) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1); gb_replay_enemy(top, out, stop);
    { int32_t ages[512]; int na = 0; for (const char *q = aged; *q && na < 512; ) { ages[na++] = atoi(q); q = strchr(q, ','); if (!q) break; q++; } gb_replay_ages(ages, na); }
    int r = n < 0 ? -1 : gb_replay(n, narr, mode, (int64_t)REPLAY_WORK * WAIT_WORK, rec, sizeof rec);
    gb_replay_enemy(-1, 0, 0);
    if (r < 0) continue;
    boards++;
    int k = gb_reason_keeps(REASON_SPAN);
    if (k < 0) { boards--; continue; }
    if (!k) { held++; printf("  the hold played for a line that outlives it (board %d)\n", atoi(b + 8)); }
  }
  fclose(f);
  printf("%s: the line that outlives the hold -- %d boards, %d held\n", held || !boards ? "FAIL" : "ok", boards, held);
  return held || !boards;
}
int gb_reach_last(void);
int gb_over_last(void);
int gb_no_das(void);
int gb_undo_cut(void);
// THE LINE IN PROGRESS, THE CLOCK OUT (test DIR carry, its own process: the game's own profile, wait.words): pairs of boards a decision
// apart, of games whose line in progress was let go with the decision's clock out (carry.txt: the mode, then the board; two lines a
// pair). The first is answered with CARRY_WORK decisions' work, the second as the same game going on with the line played in hand, at
// each share of a decision's work in CARRY_SHARES: where the clock goes out with lines judged in time, the line in hand is judged all
// the same, never let go unread
#define CARRY_WORK 4
static int carryClock(const char *dir) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/wait.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/carry.txt", dir);
  static const int CARRY_SHARES[] = { 8, 4, 2, 1 };   // (the second decision's work: a decision's, divided by each)
  int outs = 0, unread = 0, pairs = 0;
  for (unsigned s = 0; s < sizeof CARRY_SHARES / sizeof *CARRY_SHARES; s++) {
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
    int second = 0, ok = 0;
    while (fgets(line, sizeof line, f)) {
      int mode = atoi(line);
      const char *b = strstr(line, "GAMBITL ");
      if (!b) continue;
      int narr, n = loadLine(b, &narr);
      const char *al = strstr(b, "] a");
      gb_replay_allow(al ? atoi(al + 3) : -1);
      if (!second) { ok = n >= 0 && gb_replay(n, narr, mode, (int64_t)REPLAY_WORK * CARRY_WORK, rec, sizeof rec) >= 0; second = 1; continue; }
      second = 0;
      if (!ok || n < 0) continue;
      int r = gb_replay_on(n, narr, mode, REPLAY_WORK / CARRY_SHARES[s]);
      if (r < 0 || !(r & 1)) continue;
      if (!s) pairs++;
      if (r & 2) outs++;
      if (r & 4) { unread++; printf("  the line in hand let go unread, the clock out (board %d, a decision's work / %d)\n", atoi(b + 8), CARRY_SHARES[s]); }
    }
    fclose(f);
  }
  // (THE WINDOW SHORT AT A LATER SWAP: short.txt -- the mode, a line in hand, then the board with the allowance the game gave -- each
  // answered, then asked for the line in progress with that line in hand: its swaps before the walk the window does not hold are
  // offered, never the line let go whole)
  snprintf(path, sizeof path, "%s/short.txt", dir);
  int shorts = 0, whole = 0;
  { FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
    while (fgets(line, sizeof line, f)) {
      int mode = atoi(line); char hand[256];
      const char *b = strstr(line, "GAMBITL ");
      if (!b || sscanf(line, "%*d %255s", hand) != 1) continue;
      int narr, n = loadLine(b, &narr);
      const char *al = strstr(b, "] a");
      gb_replay_allow(al ? atoi(al + 3) : -1);
      if (n < 0 || gb_replay(n, narr, mode, REPLAY_WORK, rec, sizeof rec) < 0) continue;
      int32_t sq[64]; int ns = seqOf(hand, sq, 64), got = gb_carry_short(sq, ns);
      if (got < 0 || got >= ns) continue;
      shorts++;
      if (!got) { whole++; printf("  the line in hand let go whole, its next swap within the window (board %d)\n", atoi(b + 8)); }
    }
    fclose(f); }
  printf("%s: the line in progress, the window short -- %d lines in hand cut at a later swap, %d let go whole\n", whole || !shorts ? "FAIL" : "ok", shorts, whole);
  // (HELD BY ITS OWN SWAPS: held.txt, as short.txt -- a line in hand whose later swap's pair its own first swap holds (the pair in that
  // swap's clear). carriedCand lets the board settle before the held swap and keeps the line whole; judgeCand judges the candidate it
  // made with the same wait, never cutting the swap carriedCand kept. Run 28062 fill factory 4, 11675)
  snprintf(path, sizeof path, "%s/held.txt", dir);
  int helds = 0, heldCut = 0;
  { FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
    while (fgets(line, sizeof line, f)) {
      int mode = atoi(line); char hand[256];
      const char *b = strstr(line, "GAMBITL ");
      if (!b || sscanf(line, "%*d %255s", hand) != 1) continue;
      int narr, n = loadLine(b, &narr);
      const char *al = strstr(b, "] a");
      gb_replay_allow(al ? atoi(al + 3) : -1);
      if (n < 0 || gb_replay(n, narr, mode, REPLAY_WORK, rec, sizeof rec) < 0) continue;
      int32_t sq[64]; int ns = seqOf(hand, sq, 64), got = gb_carry_held(sq, ns);
      if (got < 2) continue;
      helds++;
      if (got == 2) { heldCut++; printf("  the line in hand kept by its wait and cut in its judging (board %d)\n", atoi(b + 8)); }
    }
    fclose(f); }
  printf("%s: the line in progress held by its own swaps -- %d lines in hand kept by the wait, %d cut in their judging\n", heldCut || !helds ? "FAIL" : "ok", helds, heldCut);
  printf("%s: the line in progress past the clock -- %d pairs with a line in hand, the clock out with lines judged %d times, the line in hand let go unread %d\n", unread || !outs ? "FAIL" : "ok", pairs, outs, unread);
  return unread || !outs || whole || !shorts || heldCut || !helds;
}
// THE RAISE PRESSED AS ANSWERED (test DIR raise, its own process: the game's own profile, wait.words): boards of games lost to a
// raise, the row partway in when the raise was answered (raise.txt: the mode, then the board). Each is answered, the raise offered, and
// the raise keyed as the frame loop keys it and played: the rows the answer asked come in, none is begun after them, the board stands.
// Answered with RAISE_WORK decisions' work
#define RAISE_WORK 8   // (decisions' work: the least of 2, 4 and 8 at which the replay's clock leaves raise.txt's raise its rows judged)
static int raisePressed(const char *dir) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/wait.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/raise.txt", dir);
  FILE *f = fopen(path, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
  int raises = 0, over = 0;
  gb_replay_raise(1);
  while (fgets(line, sizeof line, f)) {
    int mode = atoi(line), narr; const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int n = loadLine(b, &narr);
    if (n < 0 || gb_replay(n, narr, mode, (int64_t)REPLAY_WORK * RAISE_WORK, rec, sizeof rec) < 0) continue;
    int32_t v[10], o[4]; gb_replay_last(v);
    if (v[0] != 2 || !gb_front_raise(o)) { printf("  no raise keyed (board %d): %s\n", atoi(b + 8), rec); continue; }
    raises++;
    if (o[2] || o[0] > o[1] || o[3]) { over++; printf("  a raise pressed past its rows (board %d): %d rows in of %d asked, a row begun after them %d, lost %d\n", atoi(b + 8), o[0], o[1], o[2], o[3]); }
  }
  fclose(f);
  printf("%s: the raise pressed as answered -- %d raises keyed, %d pressed past the rows they asked\n", over || !raises ? "FAIL" : "ok", raises, over);
  return over || !raises;
}
int gb_engine_bench(int frames, int32_t *out);
double clock_ms(void);
// THE ENGINE BENCH (test DIR enginebench LOG FRAMES): every GAMBITL board in LOG run FRAMES frames on a fixed pattern of keys, the hash
// of every board after every frame and the time -- a faster engine prints the same hash in less
static int engineBench(const char *log, int frames) {
  static char line[1 << 17];
  FILE *f = fopen(log, "r");
  if (!f) return 2;
  uint64_t h = 0; long total = 0; int boards = 0;
  double t0 = clock_ms();
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    if (n < 0 || gb_question_bytes(n, narr) != 0) continue;
    int32_t out[3]; gb_engine_bench(frames, out);
    h = h * 1099511628211ull ^ ((uint64_t)(uint32_t)out[1] << 32 | (uint32_t)out[2]);
    total += out[0]; boards++;
  }
  fclose(f);
  printf("enginebench: %d boards, %ld frames, hash %016llx, %.0f ms\n", boards, total, (unsigned long long)h, clock_ms() - t0);
  return boards ? 0 : 1;
}
// THE AIM ON A GAME'S BOARDS (test DIR aim MODE LOG...): each board a game sampled (GAMBITQ, one decision in 32), answered as the game
// asked it -- its allowance, the enemy its decision logged (enemy=top/out/stop), past the opener where its decision was -- and what the line put first sends: a chain of three
// or more, a 2x, a combo of four or more and no chain, a combo inside a chain, nothing; the hold apart. The same boards on two builds: the
// decision's part of a change to the aim, in a minute
static int aimOn(const char *dir, int mode, int nlog, char **logs) {
  char path[4096]; static char line[1 << 17], rec[4096];
  snprintf(path, sizeof path, "%s/rules.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  int32_t gb_replay_top(int32_t *v); void gb_replay_opener(int over);
  long n = 0, x3 = 0, x2 = 0, c4 = 0, cIn = 0, none = 0, hold = 0, met = 0, brk = 0;
  for (int li = 0; li < nlog; li++) {
    FILE *f = fopen(logs[li], "r");
    if (!f) continue;
    // (each decision's enemy, by its frame)
    static int32_t eAt[1 << 16], eTop[1 << 16], eOut[1 << 16], eStop[1 << 16], ePast[1 << 16]; int ne = 0;
    while (fgets(line, sizeof line, f)) {
      if (strncmp(line, "GAMBITD ", 8)) continue;
      const char *e = strstr(line, " enemy=");
      if (!e || ne >= (1 << 16)) continue;
      int t, o, s; if (sscanf(e + 7, "%d/%d/%d", &t, &o, &s) != 3) continue;
      { const char *m = strchr(line + 8, ' '); ePast[ne] = m && strncmp(m + 1, "opener ", 7) != 0; }   // (the decision's own mode: past the opener or in it)
      eAt[ne] = atoi(line + 8); eTop[ne] = t; eOut[ne] = o; eStop[ne] = s; ne++;
    }
    rewind(f);
    while (fgets(line, sizeof line, f)) {
      const char *b = strstr(line, "GAMBITQ ");
      if (!b) continue;
      int at = atoi(b + 8), k = -1;
      for (int i = 0; i < ne; i++) if (eAt[i] == at) { k = i; break; }
      if (k >= 0) gb_replay_enemy(eTop[k], eOut[k], eStop[k]); else gb_replay_enemy(-1, 0, 0);
      gb_replay_opener(k >= 0 && ePast[k]);
      const char *al = strstr(b, "] a");
      gb_replay_allow(al ? atoi(al + 3) : -1);
      int narr, nb = loadLine(b, &narr);
      int32_t v[8];
      if (nb < 0 || gb_replay(nb, narr, mode, (int64_t)REPLAY_WORK, rec, sizeof rec) < 0 || gb_replay_top(v) < 0) continue;
      n++;
      int chain = v[2] > v[1] ? v[2] : v[1];
      const char *kind = v[5] ? "hold" : chain >= 3 ? "x3+" : chain == 2 ? "x2" : v[0] >= 4 ? "c4+" : "none";
      if (v[5]) hold++; else if (chain >= 3) x3++; else if (chain == 2) x2++; else if (v[0] >= 4) c4++; else none++;
      if (!v[5] && chain >= 2 && v[0] >= 4) cIn++;
      if (v[4] >= 0) met++;
      if (v[3] > 0) brk++;
      printf("%s %d %s combo %d chain %d/%d broke %d met %d lives %d | %s\n", logs[li], at, kind, v[0], v[1], v[2], v[3], v[4], v[7], rec);
    }
    fclose(f);
  }
  gb_replay_enemy(-1, 0, 0); gb_replay_allow(-1); gb_replay_opener(0);
  printf("aim: %ld boards -- the line first sends a chain of 3+ on %ld, a 2x on %ld, a combo of 4+ alone on %ld, nothing on %ld, the hold %ld;"
         " a combo inside a chain %ld; meets the list %ld; breaks %ld\n", n, x3, x2, c4, none, hold, cIn, met, brk);
  return n ? 0 : 1;
}
// THE LINES IN HAND PUT DOWN (test DIR putdown FILE): pairs of a game's boards a decision apart with the line the game had in hand
// between them (FILE: the mode, the line's swaps, how many of them were down by the second board, the game, then the first board; the
// second board on the next line) -- the first answered, the game's line handed on, the second answered with it in hand at
// GC_PUTDOWN_WORK decisions' work (1) -- and what became of the line: carried on, or put down, by which key of the order or end code,
// for a line lost how much later. The same pairs on two builds: a change to what puts a line down
static int putDownsOn(const char *words, const char *file, int mult, int quiet, long *down) {
  static char line[1 << 17], rec[4096];
  if (!loadWords(words)) { fprintf(stderr, "test: %s is not a whole profile\n", words); return -1; }
  void gb_putdown_last(int32_t *v); void gb_replay_opener(int over); int gb_replay_hand(const int32_t *seq, int n, int pressed);
  long pairs = 0, ranked = 0, on = 0;
  FILE *f = fopen(file, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", file); return -1; }
  gb_replay_opener(1);
  int have = 0, mode = 0; char tag[128] = "";
  *down = 0;
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1);
    if (b != line) {
      char hand[256], game[64]; int pressed; int32_t sq[64];
      have = 0;
      if (sscanf(line, "%d %255s %d %63s", &mode, hand, &pressed, game) != 4) continue;
      int ns = seqOf(hand, sq, 64);
      if (n < 0 || ns < 1 || gb_replay(n, narr, mode, (int64_t)REPLAY_WORK, rec, sizeof rec) < 0) continue;
      have = gb_replay_hand(sq, ns, pressed) == 1;
      snprintf(tag, sizeof tag, "%s %d", game, atoi(b + 8));
      continue;
    }
    if (!have || n < 0) { have = 0; continue; }
    have = 0;
    int r = gb_replay_on(n, narr, mode, (int64_t)REPLAY_WORK * mult); int32_t v[28];
    if (r < 0 || !(r & 1)) continue;
    gb_putdown_last(v); pairs++; ranked += v[0]; if (v[1] == 1) on++; else (*down)++;
    if (!quiet || v[1] != 1)
      printf("%s%s %d ended %d ranked %d top %d allow %d under %d hand %d/%d/%d/%d/%d/%d/%d first %d/%d/%d/%d/%d/%d/%d save %d hand+ %d/%d/%d/%d first+ %d/%d/%d/%d\n", quiet ? "  " : "", tag, atoi(b + 8), v[1], v[0], v[2], v[3], v[18],
             v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11], v[12], v[13], v[14], v[15], v[16], v[17], v[19], v[20], v[21], v[22], v[23], v[24], v[25], v[26], v[27]);
  }
  fclose(f);
  gb_replay_allow(-1); gb_replay_opener(0);
  if (!quiet) printf("putdown: %ld pairs with the line in hand, ranked on %ld -- carried on %ld, put down %ld\n", pairs, ranked, on, *down);
  return (int)pairs;
}
static int putDowns(const char *dir, const char *file) {
  char path[4096]; long down;
  snprintf(path, sizeof path, "%s/rules.words", dir);
  return putDownsOn(path, file, getenv("GC_PUTDOWN_WORK") ? atoi(getenv("GC_PUTDOWN_WORK")) : 1, 0, &down) > 0 ? 0 : 1;
}
// THE COMBO IN PROGRESS KEPT (test DIR combo, its own process: the game's own profile, wait.words): pairs of finish them's boards with
// a combo of the list in hand between them (combo.txt, as putdown's FILE), each put down there for another combo of the list under
// eight that breaks no more garbage and is lost less than a break's time later -- every one is carried on (rank.c attackBegun)
#define BEGUN_WORK 4
static int comboKept(const char *dir) {
  char words[4096], file[4096]; long down;
  snprintf(words, sizeof words, "%s/wait.words", dir); snprintf(file, sizeof file, "%s/combo.txt", dir);
  int pairs = putDownsOn(words, file, BEGUN_WORK, 1, &down);
  printf("%s: the combo in progress kept -- %d pairs with a combo of the list in hand, put down on %ld\n", pairs > 0 && !down ? "ok" : "FAIL", pairs, down);
  return !(pairs > 0 && !down);
}
// THE BREAK A ROW MORE ENDS THE COMMITMENT (test DIR void, its own process, as paid: void.txt, as putdown's FILE): a game's board with
// its line in hand -- one that breaks some garbage, no three of it made -- where the decision's first line breaks a row more and its board
// is lost no sooner: the answer ends the frame loop's commitment to the line in hand where no three is made (commitVoid 1), so the break
// is what is keyed. Run 28170 fill combo_storm 1, 3933: a break of 24 passed over for the survive in hand breaking 4 (GAMBITCP 3928
// at=3933 cv=0 made=0), no break on the board from 4092, lost at 4299 -- that board does not answer so here (the line handed on is
// judged breaking none), so the pairs are run 28062's: combo_storm 8 19518 (16 in hand, 24 first) and factory 5 21469
// (12, 18), each lost later, none a break's time later (the board's save does not end it)
#define VOID_WORK 2000000   // (the work the game's own decision had, near enough: at a replay's 20,000 the break is not found and the line in hand is first)
static int voidKept(const char *dir) {
  static char line[1 << 17], rec[4096]; char words[4096], file[4096];
  void gb_putdown_last(int32_t *v); void gb_replay_opener(int over); int gb_replay_hand(const int32_t *seq, int n, int pressed); int gb_commit_void(void);
  snprintf(words, sizeof words, "%s/rules.words", dir); snprintf(file, sizeof file, "%s/void.txt", dir);
  if (!loadWords(words)) { fprintf(stderr, "test: %s is not a whole profile\n", words); return 1; }
  FILE *f = fopen(file, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", file); return 1; }
  gb_replay_opener(1);
  int have = 0, mode = 0, pairs = 0, ended = 0, more = 0;
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1);
    if (b != line) {
      char hand[256], game[64]; int pressed; int32_t sq[64];
      have = 0;
      if (sscanf(line, "%d %255s %d %63s", &mode, hand, &pressed, game) != 4) continue;
      int ns = seqOf(hand, sq, 64);
      if (n < 0 || ns < 1 || gb_replay(n, narr, mode, (int64_t)VOID_WORK, rec, sizeof rec) < 0) continue;
      have = gb_replay_hand(sq, ns, pressed) == 1;
      continue;
    }
    if (!have || n < 0) { have = 0; continue; }
    have = 0;
    int r = gb_replay_on(n, narr, mode, (int64_t)VOID_WORK); int32_t v[28];
    if (r < 0 || !(r & 1)) continue;
    gb_putdown_last(v); pairs++;
    // (the line in hand ranked and breaking some, the first line another and breaking a row more, its board lost no sooner)
    int row = v[0] && v[7] > 0 && v[14] >= v[7] + 6 && v[11] >= v[4];
    more += row; if (row && gb_commit_void() >= 1) ended++;
    printf("  %d: the line in hand breaks %d (lost %d), the first line %d (lost %d) -- commitVoid %d\n", atoi(b + 8), v[7], v[4], v[14], v[11], gb_commit_void());
  }
  fclose(f);
  printf("%s: the break a row more ends the commitment -- %d pairs with a line in hand, the first line a break a row more on %d, the commitment ended on %d\n", more > 0 && ended == more ? "ok" : "FAIL", pairs, more, ended);
  return !(more > 0 && ended == more);
}
// THE BREAK A ROW MORE, A BREAK'S TIME LATER (answer.c): the same pairs' read as voidKept, on test/row.txt -- the line in progress's
// three made, the break first a row more and lost a break's time later: the commitment ended (2). Run 28484 fill combo_storm 1, 20324
static int rowKept(const char *dir) {
  static char line[1 << 17], rec[4096]; char words[4096], file[4096];
  void gb_putdown_last(int32_t *v); void gb_replay_opener(int over); int gb_replay_hand(const int32_t *seq, int n, int pressed); int gb_commit_void(void);
  snprintf(words, sizeof words, "%s/rules.words", dir); snprintf(file, sizeof file, "%s/row.txt", dir);
  if (!loadWords(words)) { fprintf(stderr, "test: %s is not a whole profile\n", words); return 1; }
  FILE *f = fopen(file, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", file); return 1; }
  gb_replay_opener(1);
  int have = 0, mode = 0, pairs = 0, ended = 0, more = 0;
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1);
    if (b != line) {
      char hand[256], game[64]; int pressed; int32_t sq[64];
      have = 0;
      if (sscanf(line, "%d %255s %d %63s", &mode, hand, &pressed, game) != 4) continue;
      int ns = seqOf(hand, sq, 64);
      if (n < 0 || ns < 1 || gb_replay(n, narr, mode, (int64_t)VOID_WORK, rec, sizeof rec) < 0) continue;
      have = gb_replay_hand(sq, ns, pressed) == 1;
      continue;
    }
    if (!have || n < 0) { have = 0; continue; }
    have = 0;
    int r = gb_replay_on(n, narr, mode, (int64_t)VOID_WORK); int32_t v[28];
    if (r < 0 || !(r & 1)) continue;
    gb_putdown_last(v); pairs++;
    // (the line in hand ranked and breaking some, the first line another and breaking a row more, its board lost no sooner)
    int row = v[0] && v[7] > 0 && v[14] >= v[7] + 6 && v[11] >= v[4];
    more += row; if (row && gb_commit_void() == 2) ended++;
    printf("  %d: the line in hand breaks %d (lost %d), the first line %d (lost %d) -- commitVoid %d\n", atoi(b + 8), v[7], v[4], v[14], v[11], gb_commit_void());
  }
  fclose(f);
  printf("%s: the break a row more, a break's time later, ends the commitment made or not (2) -- %d pairs with a line in hand, the first line a break a row more on %d, the commitment ended on %d\n", more > 0 && ended == more ? "ok" : "FAIL", pairs, more, ended);
  return !(more > 0 && ended == more);
}
static int landKept(const char *dir) {
  static char line[1 << 17], rec[4096]; char words[4096], file[4096];
  void gb_putdown_last(int32_t *v); void gb_replay_opener(int over); int gb_replay_hand(const int32_t *seq, int n, int pressed); int gb_commit_void(void);
  snprintf(words, sizeof words, "%s/rules.words", dir); snprintf(file, sizeof file, "%s/land.txt", dir);
  if (!loadWords(words)) { fprintf(stderr, "test: %s is not a whole profile\n", words); return 1; }
  FILE *f = fopen(file, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", file); return 1; }
  gb_replay_opener(1);
  int have = 0, mode = 0, pairs = 0, ended = 0, more = 0;
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1);
    if (b != line) {
      char hand[256], game[64]; int pressed; int32_t sq[64];
      have = 0;
      if (sscanf(line, "%d %255s %d %63s", &mode, hand, &pressed, game) != 4) continue;
      int ns = seqOf(hand, sq, 64);
      if (n < 0 || ns < 1 || gb_replay(n, narr, mode, (int64_t)VOID_WORK, rec, sizeof rec) < 0) continue;
      have = gb_replay_hand(sq, ns, pressed) == 1;
      continue;
    }
    if (!have || n < 0) { have = 0; continue; }
    have = 0;
    int r = gb_replay_on(n, narr, mode, (int64_t)VOID_WORK); int32_t v[28];
    if (r < 0 || !(r & 1)) continue;
    gb_putdown_last(v); pairs++;
    // (the first line outlives the line in hand's board by a break's time on its own board: the hold's guess did not take it out)
    more++; if (v[12] >= v[5] + 97) ended++;
    printf("  %d: the line in hand lost at %d, the first line (play %d) at %d\n", atoi(b + 8), v[5], v[2], v[12]);
  }
  fclose(f);
  printf("%s: the hold's guess keeps nothing at the landing -- %d pairs with a line in hand, the first line a break's time longer on %d of %d\n", more > 0 && ended == more ? "ok" : "FAIL", pairs, ended, more);
  return !(more > 0 && ended == more);
}
static int deadKept(const char *dir) {
  static char line[1 << 17], rec[4096]; char words[4096], file[4096];
  void gb_putdown_last(int32_t *v); void gb_replay_opener(int over); int gb_replay_hand(const int32_t *seq, int n, int pressed); int gb_commit_void(void);
  snprintf(words, sizeof words, "%s/rules.words", dir); snprintf(file, sizeof file, "%s/dead.txt", dir);
  if (!loadWords(words)) { fprintf(stderr, "test: %s is not a whole profile\n", words); return 1; }
  FILE *f = fopen(file, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", file); return 1; }
  gb_replay_opener(1);
  int have = 0, mode = 0, pairs = 0, ended = 0, more = 0;
  while (fgets(line, sizeof line, f)) {
    const char *b = strstr(line, "GAMBITL ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    const char *al = strstr(b, "] a");
    gb_replay_allow(al ? atoi(al + 3) : -1);
    if (b != line) {
      char hand[256], game[64]; int pressed; int32_t sq[64];
      have = 0;
      if (sscanf(line, "%d %255s %d %63s", &mode, hand, &pressed, game) != 4) continue;
      int ns = seqOf(hand, sq, 64);
      if (n < 0 || ns < 1 || gb_replay(n, narr, mode, (int64_t)VOID_WORK, rec, sizeof rec) < 0) continue;
      have = gb_replay_hand(sq, ns, pressed) == 1;
      continue;
    }
    if (!have || n < 0) { have = 0; continue; }
    have = 0;
    int r = gb_replay_on(n, narr, mode, (int64_t)VOID_WORK); int32_t v[28];
    if (r < 0 || !(r & 1)) continue;
    gb_putdown_last(v); pairs++;
    // (the line in hand ranked and breaking none now, the first line another)
    int row = v[0] && v[7] <= 0;
    more += row; if (row && gb_commit_void() == 2) ended++;
    printf("  %d: the line in hand breaks %d (lost %d), the first line %d (lost %d) -- commitVoid %d\n", atoi(b + 8), v[7], v[4], v[14], v[11], gb_commit_void());
  }
  fclose(f);
  printf("%s: a break in hand that breaks no more ends the commitment -- %d pairs with a line in hand, the line breaking none on %d, the commitment ended on %d\n", more > 0 && ended == more ? "ok" : "FAIL", pairs, more, ended);
  return !(more > 0 && ended == more);
}
// THE LINE IN PROGRESS PAID BEFORE ITS LOSS, KEPT (test DIR paid, its own process, as combo: paid.txt, as putdown's FILE): pairs of boards
// lost whatever is played, the line in hand owing a three its own break or combo pays before the frame its board is lost -- a break's
// time or more after the hold's: every one is carried on, never taken out as a three unpaid for the hold (rank.c paysInTime)
static int paidKept(const char *dir) {
  char words[4096], file[4096]; long down;
  snprintf(words, sizeof words, "%s/wait.words", dir); snprintf(file, sizeof file, "%s/paid.txt", dir);
  int pairs = putDownsOn(words, file, BEGUN_WORK, 1, &down);
  printf("%s: the line in progress paid before its loss, kept -- %d pairs with a line in hand paid before its board is lost, put down on %ld\n", pairs > 0 && !down ? "ok" : "FAIL", pairs, down);
  return !(pairs > 0 && !down);
}
// THE BREAKS ON LOST GAMES' BOARDS (test DIR breaks WORDS [-v] [-w MULT] [-a ALLOW] LOG...): every board a lost game dumped (GAMBITL, its last decisions) whose own
// decision was under garbage, answered as a new game asks it -- no frontier carried on, the game's profile (WORDS: words.js's output),
// the mode, the allowance and the enemy its decision logged, a decision's work (MULT halves of it; ALLOW: an allowance in place of the game's, -1 none) -- and what the break search found:
// the boards with a break, the mean swaps of its line and garbage cells it breaks, beside what the game's own decision logged (br=).
// The same boards on two builds: a change to the break search, in minutes
static int breaksOn(const char *words, int nlog, char **logs) {
  static char line[1 << 17], rec[4096];
  void gb_replay_break(int32_t *v);
  int verbose = 0, mult = 2, allow = -2;
  while (nlog > 0 && logs[0][0] == '-') { if (!strcmp(logs[0], "-v")) verbose = 1; else if (!strcmp(logs[0], "-a") && nlog > 1) { allow = atoi(logs[1]); logs++; nlog--; } else if (!strcmp(logs[0], "-w") && nlog > 1) { mult = atoi(logs[1]); logs++; nlog--; } logs++; nlog--; }
  if (!loadWords(words)) { fprintf(stderr, "test: %s is not a whole profile\n", words); return 1; }
  // (the modes' names, from the profile)
  static char names[16][64]; int nnames = 0;
  { FILE *w = fopen(words, "r"); while (w && fgets(line, sizeof line, w)) { int i; char nm[64]; if (sscanf(line, "name %d %63[^\n]", &i, nm) == 2 && i >= 0 && i < 16) { strcpy(names[i], nm); if (i >= nnames) nnames = i + 1; } } if (w) fclose(w); }
  long n = 0, ran = 0, found = 0, swaps = 0, cells = 0, cut = 0, wide = 0, built = 0, lineup = 0, liveFound = 0, both = 0, onlyLive = 0, ms = 0;
  for (int li = 0; li < nlog; li++) {
    FILE *f = fopen(logs[li], "r");
    if (!f) continue;
    static int32_t dAt[1 << 16], dMode[1 << 16], dTop[1 << 16], dOut[1 << 16], dStop[1 << 16], dBr[1 << 16]; int nd = 0;
    long ln = 0, lfound = 0, llive = 0;
    while (fgets(line, sizeof line, f)) {
      if (strncmp(line, "GAMBITD ", 8) || nd >= (1 << 16)) continue;
      char mode[64]; int at;
      if (sscanf(line + 8, "%d %63s", &at, mode) != 2 || !strstr(line, " under=1 ")) continue;
      dMode[nd] = -1;
      for (int i = 0; i < nnames; i++) if (!strncmp(names[i], mode, strlen(mode))) { dMode[nd] = i; break; }
      const char *e = strstr(line, " enemy="), *br = strstr(line, " br=");
      int t = -1, o = 0, s = 0; if (e) sscanf(e + 7, "%d/%d/%d", &t, &o, &s);
      dAt[nd] = at; dTop[nd] = t; dOut[nd] = o; dStop[nd] = s; dBr[nd] = br ? atoi(br + 4) : -1; nd++;
    }
    rewind(f);
    while (fgets(line, sizeof line, f)) {
      const char *b = strstr(line, "GAMBITL ");
      if (!b) continue;
      int at = atoi(b + 8), k = -1;
      for (int i = nd - 1; i >= 0; i--) if (dAt[i] == at) { k = i; break; }
      if (k < 0 || dMode[k] < 0) continue;
      gb_replay_enemy(dTop[k], dOut[k], dStop[k]);
      const char *al = strstr(b, "] a");
      gb_replay_allow(allow > -2 ? allow : al ? atoi(al + 3) : -1);
      int narr, nb = loadLine(b, &narr);
      if (nb < 0 || gb_replay(nb, narr, dMode[k], (int64_t)REPLAY_WORK * mult / 2, rec, sizeof rec) < 0) continue;
      int32_t v[9], last[10]; gb_replay_break(v); gb_replay_last(last);
      if (!last[3]) continue;
      n++; ln++; ran += v[0]; cut += v[6]; ms += v[8];
      int lf = dBr[k] > 0;
      liveFound += lf; llive += lf;
      if (v[1]) { found++; lfound++; swaps += v[2]; cells += v[3]; wide += v[4] > 0; built += v[5]; lineup += v[7] > 0; both += lf; } else onlyLive += lf;
      if (verbose) printf("%s %d %s live %d | ran %d found %d swaps %d cells %d wide %d built %d cut %d lineup %d ms %d\n", logs[li], at, names[dMode[k]], dBr[k], v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8]);
    }
    fclose(f);
    printf("%s: %ld boards, a break on %ld (the game's own decision: %ld)\n", logs[li], ln, lfound, llive);
  }
  gb_replay_enemy(-1, 0, 0); gb_replay_allow(-1);
  printf("breaks: %ld boards under garbage -- searched %ld, a break on %ld (%.1f%%), its line %.2f swaps and %.2f cells broken on average; the wider beam's %ld, built %ld, a line-up %ld;"
         " cut by its share %ld, %.1f ms a search; the game's own decision found one on %ld (both %ld, the game's alone %ld)\n",
         n, ran, found, n ? 100.0 * found / n : 0, found ? (double)swaps / found : 0, found ? (double)cells / found : 0, wide, built, lineup, cut, n ? (double)ms / n : 0, liveFound, both, onlyLive);
  return n ? 0 : 1;
}
int gn_set(const char *key, int value);
int main(int argc, char **argv) {
  const char *dir = argc > 1 ? argv[1] : "test";
  // (GC_GAMBIT_SET="key=value,key=value": the custom bot's settings, set before Gambit begins -- every check then runs on them)
  { const char *e = getenv("GC_GAMBIT_SET"); char kv[64];
    while (e && *e) { int n = (int)strcspn(e, ","); if (n > 0 && n < (int)sizeof kv) { memcpy(kv, e, (size_t)n); kv[n] = 0; char *eq = strchr(kv, '=');
        if (eq) { *eq = 0; if (gn_set(kv, atoi(eq + 1)) != 1) { fprintf(stderr, "GC_GAMBIT_SET: %s refused\n", kv); return 2; } } }
      e += n; if (*e == ',') e++; } }
  if (argc > 4 && !strcmp(argv[2], "board")) return drawBoard(argv[3], atoi(argv[4]));
  if (argc > 4 && !strcmp(argv[2], "replay")) return replayLoss(dir, argv[3], atoi(argv[4]));
  if (argc > 4 && !strcmp(argv[2], "breaks")) return breaksOn(argv[3], argc - 4, argv + 4);
  if (argc > 4 && !strcmp(argv[2], "aim")) return aimOn(dir, atoi(argv[3]), argc - 4, argv + 4);
  if (argc > 3 && !strcmp(argv[2], "putdown")) return putDowns(dir, argv[3]);
  if (argc > 6 && !strcmp(argv[2], "chaintrace")) {   // test DIR chaintrace LOG FRAME SEQ ATS [FRAMES]: the chains the engine sends for a line
    int gb_chain_trace(int, int, const int32_t *, const int32_t *, int, int, int32_t *, int);
    FILE *f = fopen(argv[3], "r"); static char line[1 << 17]; int want = atoi(argv[4]), got = 0;
    while (f && fgets(line, sizeof line, f)) { const char *b = strstr(line, "GAMBITL "); if (b && atoi(b + 8) == want) { got = 1; break; } }
    if (f) fclose(f);
    if (!got) { printf("no board %d\n", want); return 1; }
    int32_t seq[64], ats[64], n = 0; const char *s = argv[5], *a = argv[6];
    while (*s && n < 64) { int r = atoi(s); const char *c = strchr(s, ','); if (!c) break; seq[n] = r * 8 + atoi(c + 1); ats[n] = atoi(a); n++; s = strchr(c, ';'); a = strchr(a, '/'); if (!s || !a) break; s++; a++; }
    int narr, nb = loadLine(strstr(line, "GAMBITL "), &narr); int32_t out[64];
    int k = gb_chain_trace(nb, narr, seq, ats, n, argc > 7 ? atoi(argv[7]) : 600, out, 64);
    int gb_trace_end(int *); int clk, e = gb_trace_end(&clk);
    printf("board clock %d; %d swaps; chains sent: %d; %s %d\n", clk, n, k, e >= 0 ? "lost at" : "alive past", e >= 0 ? e : (argc > 7 ? atoi(argv[7]) : 600)); for (int i = 0; i < k; i++) printf("  at +%d: x%d\n", out[2 * i], out[2 * i + 1]);
    return 0;
  }
  if (argc > 4 && !strcmp(argv[2], "enginebench")) return engineBench(argv[3], atoi(argv[4]));
  if (argc > 2 && !strcmp(argv[2], "speed")) return speed(dir);
  if (argc > 2 && !strcmp(argv[2], "opening")) return opening(dir);
  if (argc > 2 && !strcmp(argv[2], "wait")) return waitWindow(dir);
  if (argc > 2 && !strcmp(argv[2], "reason")) return reasonKept(dir);
  if (argc > 2 && !strcmp(argv[2], "flips")) return flipsKeyed(dir);
  if (argc > 2 && !strcmp(argv[2], "windead")) return windowKept(dir);
  if (argc > 2 && !strcmp(argv[2], "begun")) return begunKept(dir);
  if (argc > 2 && !strcmp(argv[2], "toward")) return towardKept(dir);
  if (argc > 2 && !strcmp(argv[2], "carry")) return carryClock(dir);
  if (argc > 2 && !strcmp(argv[2], "raise")) return raisePressed(dir);
  if (argc > 2 && !strcmp(argv[2], "spend")) return spendKept(dir);
  if (argc > 2 && !strcmp(argv[2], "combo")) return comboKept(dir);
  if (argc > 2 && !strcmp(argv[2], "paid")) return paidKept(dir);
  if (argc > 2 && !strcmp(argv[2], "void")) return voidKept(dir);
  if (argc > 2 && !strcmp(argv[2], "chain")) return chainKept(dir);
  if (argc > 2 && !strcmp(argv[2], "row")) return rowKept(dir);
  if (argc > 2 && !strcmp(argv[2], "land")) return landKept(dir);
  if (argc > 2 && !strcmp(argv[2], "dead")) return deadKept(dir);
  if (argc > 2 && !strcmp(argv[2], "design")) {
    int n = argc > 3 ? atoi(argv[3]) : 6, rows = argc > 4 ? atoi(argv[4]) : 10, cols = argc > 5 ? atoi(argv[5]) : 6, ms = argc > 6 ? atoi(argv[6]) : 2000;
    char path[4096]; snprintf(path, sizeof path, "%s/rules.words", dir); if (!loadWords(path)) return 1;   // (the setup: the workers)
    static int32_t out[4 * 64]; gb_design_check(n, rows, cols, ms, 7, out);
    for (int i = 0; i < n; i++) printf("board %d: chain %d, %d swaps, worth %d, order %d\n", i, out[4 * i], out[4 * i + 1], out[4 * i + 2], out[4 * i + 3]);
    return 0;
  }
  if (argc > 3 && !strcmp(argv[2], "puzzle")) {
    char path[4096]; static char line[1 << 17], pz[4096];
    snprintf(path, sizeof path, "%s/rules.words", dir); if (!loadWords(path)) return 1;
    snprintf(path, sizeof path, "%s/boards.txt", dir); FILE *o = fopen(path, "r"); int nb = -1;
    while (o && fgets(line, sizeof line, o)) { if (!strncmp(line, "GAMBITB ", 8)) { int narr; nb = loadLine(line, &narr); break; } }
    if (o) fclose(o);
    FILE *f = fopen(argv[3], "r"); int ms = argc > 4 ? atoi(argv[4]) : 60;
    gb_puzzle_opts(argc > 5 ? atoi(argv[5]) : 40, argc > 6 ? atoi(argv[6]) : 6);
    static unsigned char saved[1 << 17]; extern int32_t *gb_io(void); memcpy(saved, gb_io(), (size_t)(nb > 0 ? nb : 0));
    while (f && fgets(pz, sizeof pz, f)) {
      char name[256], rows[512]; if (sscanf(pz, "%255s %511s", name, rows) != 2) continue;
      memcpy(gb_io(), saved, (size_t)nb);
      int32_t r[5] = { 0 }; int k = gb_puzzle_engine(nb, rows, ms, r);
      printf("%s: %s alone chain %d, %d panels left; continued chain %d, %d panels left, %d swaps\n", name, k ? "FAIL" : "", r[0], r[1], r[2], r[3], r[4]);
    }
    if (f) fclose(f);
    return 0;
  }
  if (argc > 2 && !strcmp(argv[2], "engine")) {
    int n = argc > 3 ? atoi(argv[3]) : 4, rows = argc > 4 ? atoi(argv[4]) : 10, cols = argc > 5 ? atoi(argv[5]) : 6, ms = argc > 6 ? atoi(argv[6]) : 1000;
    char path[4096]; static char line[1 << 17];
    snprintf(path, sizeof path, "%s/rules.words", dir); if (!loadWords(path)) return 1;
    snprintf(path, sizeof path, "%s/boards.txt", dir); FILE *o = fopen(path, "r"); int done = 0;
    while (o && done < n && fgets(line, sizeof line, o)) {
      if (strncmp(line, "GAMBITB ", 8)) continue;
      int narr, nb = loadLine(line, &narr); int32_t r[8] = { 0 };
      gb_design_skill(argc > 7 ? atoi(argv[7]) : 0, argc > 8 ? atoi(argv[8]) : 60);
      int k = gb_design_engine(nb, rows, cols, ms, 11 + done, r);
      if (k < 0) continue;
      printf("board %d: designed %d links in %d swaps; the engine made a chain of %d, %d panels cleared; stopped at swap %d of %d; continued: chain %d, %d swaps pressed\n", done, r[0], r[1], r[2], r[3], r[4], k, r[5], r[6]);
      done++;
    }
    if (o) fclose(o);
    return 0;
  }
  int golden = argc > 2 && !strcmp(argv[2], "golden"), fail = 0;
  char path[4096];
  static char line[1 << 17];
  // ---- the bits
  snprintf(path, sizeof path, "%s/boards.txt", dir);
  FILE *f = fopen(path, "r");
  if (!f) { fprintf(stderr, "test: no %s\n", path); return 2; }
  int boards = 0, wrong = 0;
  while (fgets(line, sizeof line, f)) {
    if (strncmp(line, "GAMBITB ", 8)) continue;
    int narr, n = loadLine(line, &narr);
    if (n < 0 || gb_question_bytes(n, 0) != 0) { fprintf(stderr, "test: a board that does not load\n"); return 1; }
    wrong = gb_bits_agree(); boards++;
  }
  fclose(f);
  printf("the nearest break, 50 times a board: %.1f ms on the bits, %.1f ms on the cells\n", gb_bits_ms(0), gb_bits_ms(1));
  printf("%s: bits against cells -- %d boards of games, %d boards in all, %d disagreements\n", wrong ? "FAIL" : "ok", boards, gb_bits_boards(), wrong);
  int offered = gb_perch_counts(0), dropped = gb_perch_counts(1);
  printf("%s: perched blocks -- %d lines offered, %d let their block down\n", offered && !dropped ? "FAIL" : "ok", offered, dropped);
  int letOff = gb_let_counts(0), letDown = gb_let_counts(1);
  printf("%s: the garbage let down -- %d lines offered, %d left it nearer coming down a row at rest\n", letOff && !letDown ? "FAIL" : "ok", letOff, letDown);
  int fourOff = gb_four_counts(0), fourMade = gb_four_counts(1), fourEarly = gb_four_counts(2);
  printf("%s: the nearest four -- %d lines offered, %d made four or more on their last swap, %d cleared before it\n", !fourOff || fourEarly * 4 > fourOff ? "FAIL" : "ok", fourOff, fourMade, fourEarly);
  fail |= wrong || !boards || (offered && !dropped) || (letOff && !letDown) || !fourOff || fourEarly * 4 > fourOff;
  // ---- the decisions
  snprintf(path, sizeof path, "%s/rules.words", dir);
  if (!loadWords(path)) { fprintf(stderr, "test: %s is not a whole profile\n", path); return 1; }
  snprintf(path, sizeof path, "%s/decisions.txt.gz", dir);
  gzFile z = gzopen(path, "r");
  if (!z) { fprintf(stderr, "test: no %s\n", path); return 2; }
  snprintf(path, sizeof path, "%s/decisions.golden", dir);
  FILE *g = fopen(path, golden ? "w" : "r");
  if (!g) { fprintf(stderr, "test: no %s (test DIR golden writes it)\n", path); return 2; }
  static char rec[4096], rec2[4096], want[4096];
  int doomedN = 0, doomedBad = 0;
  int nq = 0, unsteady = 0, moved = 0, changed = 0, liveDied = 0, sooner = 0, far = 0, over = 0, undoTried = 0, undoKept = 0, lows = 0, lowRaised = 0, riseFirst = 0, raises = 0, raiseHeld = 0, modes[64] = { 0 };
  while (gzgets(z, line, sizeof line)) {
    int mode = atoi(line);
    const char *b = strstr(line, "GAMBITQ ");
    if (!b) b = strstr(line, "GAMBITB ");
    if (!b) continue;
    int narr, n = loadLine(b, &narr);
    if (n < 0 || gb_replay(n, narr, mode, REPLAY_WORK, rec, sizeof rec) < 0) { fprintf(stderr, "test: question %d does not load\n", nq); return 1; }
    // (the answer: when anything lives, what is played lives -- or is the raise; a low stack with nothing on it or on its way is raised;
    // a raise is held down through its row)
    { int32_t v[10]; gb_replay_last(v);
      if (v[2] > 0 && v[0] != 2 && v[1] != 1) { liveDied++; if (liveDied <= 3) printf("  lives but died %d (mode %d): %s\n", nq, mode, rec); }
      if (v[8] && v[0] != 2) { sooner++; if (sooner <= 3) printf("  lost sooner %d (mode %d): %s\n", nq, mode, rec); }
      { int u = gb_undo_cut(); if (u >= 0) { undoTried++; undoKept += !u; } }
      { int k = gb_reach_last(); far += k; if (k && far <= 3) printf("  past the reach %d (mode %d): %s\n", nq, mode, rec); }
      { int o = gb_over_last(); over += o; if (o && over <= 3) printf("  the next block's reserve spent %d (mode %d): %s\n", nq, mode, rec); }
        if (mode >= 0 && mode < 64) modes[mode]++; }
    n = loadLine(b, &narr);
    gb_replay(n, narr, mode, REPLAY_WORK, rec2, sizeof rec2);
    if (strcmp(rec, rec2)) { unsteady++; if (unsteady <= 3) printf("  unsteady %d: %s\n               %s\n", nq, rec, rec2); }
    // (every fourth asked again as doomed: the decision's own survival search, the workers' jobs beside it)
    if (nq % 4 == 0) { n = loadLine(b, &narr); gb_replay_doomed(1); int r = gb_replay(n, narr, mode, REPLAY_WORK, rec2, sizeof rec2); gb_replay_doomed(0); if (r < 0) doomedBad++; else doomedN++; }
    if (golden) fprintf(g, "%s\n", rec);
    else if (fgets(want, sizeof want, g)) {
      want[strcspn(want, "\n")] = 0;
      if (strcmp(rec, want)) {
        changed++;
        int mv = strncmp(rec, want, (size_t)(strchr(rec, '|') - rec)) != 0;
        if (mv) { moved++; if (moved <= 12) printf("  moved %d (mode %d): was %s\n              now %s\n", nq, mode, want, rec); }
      }
    }
    nq++;
  }
  gzclose(z);
  fclose(g);
  // (the raise: each mode's question boards cut to a low stack with nothing on it or on its way, in a game garbage has reached -- each
  // raised, and held down)
  snprintf(path, sizeof path, "%s/decisions.txt.gz", dir);
  if ((z = gzopen(path, "r"))) {
    gb_replay_low(3);
    int perMode[64] = { 0 };
    while (gzgets(z, line, sizeof line)) {
      int mode = atoi(line);
      if (mode < 0 || mode >= 64 || perMode[mode] >= 4) continue;
      const char *b = strstr(line, "GAMBITQ ");
      if (!b) b = strstr(line, "GAMBITB ");
      if (!b) continue;
      int narr, n = loadLine(b, &narr);
      if (n < 0 || gb_replay(n, narr, mode, REPLAY_WORK, rec, sizeof rec) < 0) continue;
      int32_t v[10]; gb_replay_last(v);
      // (or the rise's three broken up first, the raise at the next decision: decide.c riseRaiseHeld)
      perMode[mode]++; lows++; lowRaised += v[0] == 2 || v[9]; riseFirst += v[9]; raises += v[0] == 2; raiseHeld += v[0] == 2 && v[7] > 0;
      if (v[0] != 2 && !v[9] && lows - lowRaised <= 3) printf("  low stack not raised (mode %d): %s\n", mode, rec);
    }
    gb_replay_low(0); gzclose(z);
  }
  // (THE LINE PRESSED AS JUDGED: each question answered again with the input budget tight -- walks held from two cells -- and the line
  // the answer hands on keyed as the frame loop keys it: every swap's keys begin on the frame the judge pressed it from, never later. A
  // swap pressed later is a board the judge never judged: front.c follow, core/nodes.h pressDelay)
  snprintf(path, sizeof path, "%s/decisions.txt.gz", dir);
  if ((z = gzopen(path, "r"))) {
    int compared = 0, late = 0, lines = 0, qi = -1;
    while (gzgets(z, line, sizeof line)) {
      int mode = atoi(line);
      const char *b = strstr(line, "GAMBITQ ");
      if (!b) b = strstr(line, "GAMBITB ");
      if (!b) continue;
      qi++;
      for (int t = 0; t < 3; t++) {
        int narr, n = loadLine(b, &narr), c;
        gb_replay_allow(t == 2 ? 76 : t ? 12 : 30);
        if (n < 0 || gb_replay(n, narr, mode, REPLAY_WORK, rec, sizeof rec) < 0) continue;
        int l = gb_line_agree(&c);
        compared += c; late += l; lines += c > 0;
        if (l && late - l < 3) printf("  pressed later than judged (question %d, allowance %d, mode %d): %s\n    the line (swap@judged/keyed): %s\n", qi, t == 2 ? 76 : t ? 12 : 30, mode, rec, gb_line_shown());
      }
    }
    gb_replay_allow(-1); gzclose(z);
    printf("%s: the line pressed as judged -- %d swaps of %d lines keyed, %d begun later than the judge pressed them\n", late || !compared ? "FAIL" : "ok", compared, lines, late);
    fail |= late || !compared;
    // (A HELD KEY ENDS AT THE WALL: of those keys, every direction held let go with the cursor at the wall it walks toward)
    // (and every swap of them pressed with the cursor on the cell it was keyed for -- a slide and the taps back included)
    // (with no DAS -- core/nodes.h NO_DAS, the owner -- no key is held at all)
    int held, offCell, off = gb_held_off(&held, &offCell), noDas = gb_no_das(), badHeld = noDas ? held > 0 : !held;
    printf("%s: held keys end at the wall -- %d held of the lines keyed%s, %d let go off the wall, %d swaps pressed off their cell\n", off || offCell || badHeld ? "FAIL" : "ok", held, noDas ? " (no DAS: none may be)" : "", off, offCell);
    fail |= off || offCell || badHeld;
  }
  // (A BOARD ON ITS WAY OUT, played by the frame loop and Gambit's thread as a game plays it, the engine the game, a frame each 16 ms:
  // each lives past the frame it is lost on left alone -- its question asked while a swap answered still comes down in time (front.c
  // afterFrame). Not under the thread sanitizer, whose clock is not the game's)
  snprintf(path, sizeof path, "%s/front.txt", dir);
  FILE *fb = getenv("TSAN_OPTIONS") ? 0 : fopen(path, "r");
  if (fb) {
    int boards = 0, outlived = 0;
    static int32_t fo[2 * 4000];
    while (fgets(line, sizeof line, fb)) {
      int mode = atoi(line), narr;
      const char *b = strstr(line, "GAMBIT");
      if (!b) continue;
      int n = loadLine(b, &narr);
      if (n < 0 || gb_question_bytes(n, 0) != 0) continue;
      int alone = gb_frames(0, 0, 2000, fo);
      if (gb_question_bytes(n, 0) != 0) continue;
      int k = gb_front_sim(alone + 120, 16, mode, fo);
      boards++; outlived += k > alone + 1;
      if (k <= alone + 1) printf("  lost on its way out (mode %d): %d frames left alone, %d played\n", mode, alone, k);
    }
    fclose(fb);
    printf("%s: a board on its way out -- %d of %d outlived the frame they are lost on left alone\n", outlived < boards || !boards ? "FAIL" : "ok", outlived, boards);
    fail |= outlived < boards || !boards;
  }
  // (GARBAGE DUE SOON AFTER THE FRAME ASKED FOR, asked.txt -- the mode, then a board with blocks on their way: played by the frame loop
  // as a game plays it, the telegraph read every frame, until they have landed -- every question asked carries each block due after its
  // own frame (front.c ask). Not under the thread sanitizer, whose clock is not the game's)
  snprintf(path, sizeof path, "%s/asked.txt", dir);
  FILE *fk = getenv("TSAN_OPTIONS") ? 0 : fopen(path, "r");
  if (fk) {
    int boards = 0, asked = 0, shortOf = 0;
    while (fgets(line, sizeof line, fk)) {
      int mode = atoi(line), narr, last = 0;
      const char *b = strstr(line, "GAMBIT");
      if (!b) continue;
      int n = loadLine(b, &narr);
      if (n < 0 || !narr) continue;
      { const int32_t *a = gb_io() + (n + 3) / 4; for (int i = 0; i < narr; i++) if (a[3 * i] > last) last = a[3 * i]; }
      if (gb_question_bytes(n, narr) != 0) continue;
      int32_t o[2];
      gb_front_told(last + 2, 16, mode, o);
      boards++; asked += o[0]; shortOf += o[1];
      if (o[1]) printf("  a question without the garbage due after its frame (board %d, mode %d): %d of %d asked\n", atoi(strchr(b, ' ') + 1), mode, o[1], o[0]);
    }
    fclose(fk);
    printf("%s: the garbage on its way asked with -- %d boards, %d questions, %d short of a block the telegraph showed\n", shortOf || !asked ? "FAIL" : "ok", boards, asked, shortOf);
    fail |= shortOf || !asked;
  }
  // ---- switching: every direction between the modes, over a run's games (gambit-switch.json's stretch)
  { int32_t counts[64 * 64]; int nr = 0, missing = gb_switch_check(24, 21600, 300, 1800, counts, &nr), lo = 1 << 30, hi = 0;
    for (int a = 0; a < nr; a++) for (int b = 0; b < nr; b++) if (a != b) { if (counts[a * nr + b] < lo) lo = counts[a * nr + b]; if (counts[a * nr + b] > hi) hi = counts[a * nr + b]; }
    printf("%s: switching -- %d modes, %d directions, each switched %d to %d times over 24 games, %d never\n", missing || nr < 2 ? "FAIL" : "ok", nr, nr * (nr - 1), lo, hi, missing);
    fail |= missing || nr < 2; }
  // (with workers, a break they find reaches the decision whenever it is found: an answer the same twice is asked only of one thread)
  int workers = getenv("GC_GAMBIT_WORKERS") && atoi(getenv("GC_GAMBIT_WORKERS")) > 0;
  printf("%s: questions doomed -- %d answered, %d not (answer.c svMain: the survival search on the decision's thread beside the worker's)\n", doomedBad || !doomedN ? "FAIL" : "ok", doomedN, doomedBad);
  fail |= doomedBad || !doomedN;
  printf("%s: decisions replayed -- %d questions, %d answered differently on a second asking%s\n", unsteady && !workers ? "FAIL" : "ok", nq, unsteady,
         workers ? " (workers: not held)" : "");
  { int nm = 0; for (int i = 0; i < 64; i++) nm += modes[i] > 0;
    printf("%s: the answers -- %d questions over %d modes, %d played a line that dies while one lived, %d one lost a break's time sooner than one offered, %d lines past the reach kept (decide.c, the owner's reach), %d of %d flips back kept (decide.c undoesLast), %d lines kept that spend the next block's reserve (decide.c overspends)\n",
           liveDied || sooner || far || undoKept || !undoTried || nm < 4 || over ? "FAIL" : "ok", nq, nm, liveDied, sooner, far, undoKept, undoTried, over);
    printf("%s: the raise -- %d of %d low stacks with no garbage on them (a garbage game) raised (%d of them after the rise's three broken up), %d of %d raises held down\n", lowRaised < lows || raiseHeld < raises || !raises ? "FAIL" : "ok", lowRaised, lows, riseFirst, raiseHeld, raises);
    fail |= liveDied || sooner || far || undoKept || !undoTried || nm < 4 || over || !lows || lowRaised < lows || raiseHeld < raises; }
  if (golden) printf("wrote %s/decisions.golden\n", dir);
  else printf("%s: against the golden -- %d moves changed, %d records changed\n", moved ? "CHANGED" : "ok", moved, changed);
  fail |= (unsteady && !workers) || !nq;
  return fail ? 1 : 0;
}
