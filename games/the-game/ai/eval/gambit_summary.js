#!/usr/bin/env node
// THE RUN, SUMMED: every game of a 28-game run (gambit-24.yml: 24 garbage games and 4 endless), read from each game's own results.txt and survivor.log -- per mode, how
// many survived and the frames the rest were lost at; the combos and chains made; the budgets (frames over the think budget, the
// slowest frame, keys dropped, late moves); and each mode's aim -- of the attacks a game played in one mode fired (combos of four or more,
// chains of two or more, as the game counts them), the share that met one of the mode's aims (gambit-rules.json). One directory per
// game (DIR/<name>/results.txt, survivor.log).
//
//   node gambit_summary.js DIR
var fs = require('fs'), path = require('path');
var DIR = process.argv[2];
if (!DIR) { console.error('usage: node gambit_summary.js DIR'); process.exit(2); }
var RULESFILE = JSON.parse(fs.readFileSync(path.join(__dirname, 'survivor-profiles/gambit-rules.json'), 'utf8'));
var RULES = (RULESFILE.attack || []).concat(RULESFILE.opener || []);   // (the opener's too: its attacks are read against its aims)
// (and the fill rule's, gambit-rules-fill.json, for a run played on it: decide.c fillList)
(JSON.parse(fs.readFileSync(path.join(__dirname, 'survivor-profiles/gambit-rules-fill.json'), 'utf8')).attack || []).forEach(function (r) { if (!RULES.some(function (q) { return q.name === r.name; })) RULES.push(r); });
var aims = {};   // by the mode a game played throughout: { met, all }
var carrySkip = { n: 0, by: {}, c16n: 0, c16: {} };   // (the lines of two swaps or more played, and why each was not handed on to the next decision: answer.c cof=)
var sentIn = {};    // (THE GARBAGE SENT: each mode's attacks by kind and size -- chain n as 2x..13x, combo n -- their count, the rows each sends and whether the mode asked it)
var switchAim = {};   // (THE SWITCH'S AIM: each mode's attacks in the 300 frames after a switch into it and after them -- n and met -- and the frames from each switch to the mode's first attack on aim)
var wrongIn = {};   // (THE WRONG ATTACKS: each mode's attacks that met none of its aims, by what they were and what made them -- the swap pressed within 120 frames before, or the board alone)
var collapse = { followed: 0, n: 0, nearLoss: 0, losses: 0, lossesWith: 0, low: 0, lowN: 0 };   // (PLANS THAT COLLAPSE: a line played whose predicted loss frame, at the next decision within 60 frames that plays a line too, falls more than COLLAPSE_BY sooner)
var heapMost = { mb: -1, game: '', over: 0 };   // (GAMBITD heapMB=: the most memory a game's instance held; GAMBITHEAP: an instance stopped at the cap)
var purp = { lines: 0, swaps: 0, none: 0, firstNone: 0, asked: 0 };   // (GAMBITD purpose=: each swap of the line played judged without it -- n where nothing is lost; the first swap is the one pressed now)
var aimsIn = {}, goalMiss = { n: 0, dec: 0, keys: {} }, outMiss = { n: 0, keys: {} }, brkOver = { n: 0, keys: {} }, dips = { n: 0, none: 0, up: 0, upNone: 0 };   var overG = { n: 0, none: 0, all: 0, acts: 0, useful: 0 };   var lostOwn = { lines: 0, acts: 0, own: 0, never: 0, neverOwn: 0, by: {} };   var idleM = { wins: 0, keyed: 0, games: 0 };   // (GAMBITI: the half-seconds in play and those with a key pressed -- the goal's never idle)
   // (EACH BLOCK BROKEN, HOW SOON: from each block of garbage landing -- the landing the decision before expected came, and the next one,
   // if any, is later -- to the next swap that broke garbage, the frames and the actions pressed; and THE ACTIONS A BREAK COSTS: every
   // action pressed from one swap that broke garbage to the next, the set-ups and walks between included -- what the input window pays
   // for each break)
   var readyM = { landed: 0, broke: 0, frames: [], acts: 0, soon: 0 }, costM = { breaks: 0, acts: 0, cheap: 0 };
   var stackM = { n: 0, bump: 0, even: 0, zip: 0, under: 0, bumpU: 0, zipU: 0, calm: 0, bumpC: 0, zipC: 0 };   // (GAMBITD stack=: the stack's bumpiness, tallest less shortest and zip, every decision; under garbage apart)   // (GAMBITE: the lines not played out, the actions charged, those of their own -- not taken over from the line they carried on -- and those never pressed a swap)   // (swaps over unbroken garbage, GAMBITM's last field: their share and what they came to; the actions a swap that came to something)   // (dips: a swap GAMBITM 4+ rows under the swaps either side of it, within 4 s -- the walk down and back)   // (each attack in the mode it was made in, front.c GAMBITA; the decisions that passed the mode over, answer.c goalMiss)
// (why a line in progress was not carried on, by decide.c's carryDrop code)
var frontS = {};   // (the frontiers carried on, search/frontier.c: per frontier, the lines kept and carried in, the decisions it was let go whole)
var svSeed = [0, 0], rdyBeam = [0, 0], frontId = [0, 0, 0, 0];
var landedN = [0, 0, 0, 0, 0, 0], landedD = [], landedR = 0, landedI = 0;   // (the break on the board to come: found, no root, lost before it lands, no garbage then, none found)
var beamDepth = { best: [], deep: [], resIn: 0, resPlayed: 0, held: 0, gid: 0, anchor: 0, why: [0, 0, 0, 0] };   // (under garbage, no break found: the touch beam's best line and its deepest carried on)
var putDown = { same: 0, told: 0, sameBy: {}, alike: 0, moved: 0, by: [] };   // (lines in progress put down: with nothing new told, or after something was)
var carryByKey = {}, carryByPlay = {};   // (the line in progress put down: by the order's key that did it, and by what was played over it)
var carryWhy = {}, CARRY_WHY = { 1: 'its anchor panel gone', 2: 'a step no longer there', 3: 'it no longer breaks', 5: 'no longer what it was begun for (offered all the same)',
  6: 'played as a wait that is no carry', 7: 'its tier past the last, nothing broken', 8: 'no bottom-row panel to find it by', 9: 'the hold played' };
var allow = { n: 0, at: [0, 0, 0, 0], drop2: 0, drop2cut0: 0, why: { a: 0, n: 0, w: 0 }, cut: [0, 0, 0], cutBr: [0, 0, 0] };   // (the input allowance each decision was made under: 0-5, 6-20, 21-40, over 40 left; the lines in progress cut at their next swap)
var walk = { n: 0, cells: 0, far: 0 };   // the cells from one swap the decisions played to the next (want=r,c), and the jumps of 6 or more
var PA = require(path.join(__dirname, '..', '..', 'pa-engine.js'));
// AGGRESSION: the blocks of garbage thrown a minute (a combo's pieces of combo garbage, a chain's slab for every link past the first),
// with the attacks that threw them and their cells, over the frames played
var aggr = { blocks: 0, attacks: 0, cells: 0, frames: 0 }, rule = {};
// (blocks left on the table: decisions where an option that lives throws more blocks than the one played -- the log's opts, first the
// one played, each :L when it lives and :bN for the blocks it throws)
var forgone = { decisions: 0, missed: 0, blocks: 0 };
var think = { wall: [], br: [], brUnder: [] };   // each decision's wall ms (wallMs=) and the break search's (brMs=), under garbage apart
// decisions where the board was making a chain of its own (own=A/B), and those that cut it short -- while a line that lives kept it
// (ownKept=N, the hold among them: the plan's 0), while lines lived and every one cut it, or while none lived (the line played was lost
// latest)
var cutShort = { boards: 0, cut: 0, cutKept: 0, cutAll: 0, cutNone: 0 };
// EVERY MOVE ON THE WAY: the swaps pressed by what they came to, and the cells the cursor walked (front.c moveOn)
var noneBy = {}, noneHow = {}, noneWhy = {}, actsBy = {}, actsLost = {}, actsAll = 0;
var balance = { lost: { converted: 0, spent: 0, landed: 0, frames: 0, games: 0 }, survived: { converted: 0, spent: 0, landed: 0, frames: 0, games: 0 } };   // (the board's material: front.c converted, spent)   // (the swaps that came to nothing, by the kind of line that pressed them)
var unusedLog = { n: 0, x: 0, b: 0, none: 0 };   // (the unused threes logged, front.c threeThrough: after a chain, after a break, and those that dropped no panel)
var moves = { clear: 0, setup: 0, break: 0, none: 0, open: 0, cells: 0, together: 0, wasted: 0, wastedOpen: 0, wastedAlone: 0, refusedWaste: 0, repaired: 0, saved: 0, guardLet: 0, refusedSpoil: 0, through: 0, unused: 0, threeBroke: 0, swapBack: 0 };   // (wasted: clears of three that broke nothing and were no chain's link)
// SEVERAL IDEAS AT ONCE: the lines firing two ideas offered and played (pair=N/played), the blocks the lines played threw (thrown=), and
// the ideas left ready on the board a line played leaves, where the rank asked (ideas=)
var several = { pairOff: 0, pairPlayed: 0, thrownLines: 0, thrown: 0, thrown2: 0, ideasN: 0, ideas: 0, ideas2: 0 };
var modes = {}, links = {}, turns = {}, nturns = 0, lostIn = {}, budget = { lateDecisions: 0, lateLines: 0, lateBreaks: 0, over: 0, worst: 0, dropped: 0, late: 0, lateWorst: 0, pastFrame: 0, games: 0, decisions: 0, out: 0, diverged: 0, divergedGames: 0, behind: 0, behindGames: 0, behindWorst: 0, starved: 0, inHand: 0, guarded: 0, refused: 0 };
var kept = { n: 0, held: 0 };
// (the next break held at each landing, by pattern and outcome: the floor is every landing -- HELD_NEAR the frames off a landing is read
// at, HELD_NEW how much later the next block must come for the last to have landed)
var held = {}, HELD_NEAR = 20, HELD_NEW = 30, TOWER_ROWS = 4, EDGE_ROWS = 2;   // (EDGE_ROWS: an edge column that many rows of panels over the column beside it)
// (TOWER_ROWS: rank.c's -- a tallest column of panels that many rows over the lowest)
// LOSSES BY THE PIECE THAT FAILED: a lost game read from its last line that broke garbage to its end (the dead phase) by the judge's
// categories (cat=, plans/gambit-next.md): order -- a category better than the line played's passed over; window; search -- no
// line better than buys time offered (reach where the break search was cut by the clock, else board); press -- something better was
// offered and played, and still the board died. Without categories logged, the first that holds its tag -- order: a line that breaks garbage, lost no sooner than the line played, passed over in 3 decisions or a quarter of them (the order's key that put another first); window: no break found,
// the input window at 5 or fewer through most of it; reach: no break found, the break search cut by the clock in most of it -- a
// break may be there, past where it got; board: no break found, the search done -- none within its depth on the boards the lines left -- and the run-up, the 600 frames before that last break: what was played, the panels and the window then
var causes = { by: {}, list: [] };
function causeOf(game, pattern, at, lines) {
  var ds = [], lastT = -1;
  lines.forEach(function (l) {
    if (l.indexOf('GAMBITD ') !== 0) return;
    var t = +l.split(' ')[1];
    if (t <= lastT || t > at) return;   // (a decision asked again for a frame already asked, or one past: the first is the one played)
    lastT = t; ds.push({ t: t, l: l });
  });
  if (!ds.length) return;
  var num = function (l, k) { var m = new RegExp(' ' + k + '=(-?\\d+)').exec(l); return m ? +m[1] : null; };
  var str = function (l, k) { var m = new RegExp(' ' + k + '=(\\S+)').exec(l); return m ? m[1] : ''; };
  var lb = -1;
  ds.forEach(function (d, i) { if ((num(d.l, 'broke') || 0) > 0) lb = i; });
  var dead = ds.slice(lb + 1), t0 = lb >= 0 ? ds[lb].t : 0;
  var found = 0, unplayed = 0, keys = {}, low = 0, drops = 0, ready = 0, minAllow = 99, cutN = 0, deep = 0;
  var CATS = ['lives', 'plan', 'breaks', 'ready', 'buys', 'dies'], passedCat = 0, noneBetter = 0, catN = 0, catKeys = {};
  dead.forEach(function (d) {
    var a = num(d.l, 'allow'); if (a !== null && a >= 0) { if (a < minAllow) minAllow = a; if (a <= 5) low++; }
    // (a break passed over: a line offered that breaks garbage and is lost no sooner than the line played -- opts= play:lost:broke)
    var lostP = str(d.l, 'lost'), lp = lostP === 'inf' ? 1e9 : +lostP;
    if (/ br=1\//.test(d.l)) found++;
    var passed = str(d.l, 'opts').split(',').some(function (o) { var f = o.split(':'); if (f.length < 3 || !(+f[2] > 0)) return false;
      var lo = f[1] === 'L' || f[1] === 'inf' ? 1e9 : +f[1]; return lo >= lp; });
    if (passed && !((num(d.l, 'broke') || 0) > 0)) { unplayed++; var k = str(d.l, 'sooner').split(':k')[1] || str(d.l, 'carryBy').split(':k')[1] || str(d.l, 'play'); keys[k] = (keys[k] || 0) + 1; }
    // (the categories the judge gave (cat=, the order's own order -- the first the line played): one better than the played line's
    // passed over, or none better than buys time offered at all)
    var cs = str(d.l, 'cat').split(',').filter(Boolean).map(function (c) { return CATS.indexOf(c); });
    if (cs.length) { catN++; var best = Math.min.apply(null, cs);
      if (best < cs[0]) { passedCat++; var kc = str(d.l, 'sooner').split(':k')[1] || CATS[cs[0]] + '<' + CATS[best]; catKeys[kc] = (catKeys[kc] || 0) + 1; }
      if (best >= 4) noneBetter++; }
    if (/ drop=1/.test(d.l)) drops++;
    if (/ br=\S*\/cut/.test(d.l)) cutN++;
    var dp = num(d.l, 'brDeep'); if (dp !== null && dp > deep) deep = dp;
    var r = /rdy=(\d+)\//.exec(d.l); if (r && +r[1] > 0) ready++;
  });
  // (with the judge's categories logged: order, a better category passed over; window; search, no line better than buys time offered
  // in most of it -- the search cut by the clock in most of it is reach, else board)
  // (SOLVENCY, the ledger every line leaves (answer.c sol=paid/due:short@frame, the line played first): the last decision whose line
  // played was solvent, and what the next one did -- order: a solvent line offered, an insolvent one played; demand: a block shown
  // made every line short at once (the rows due rose); window: the window at 5 or fewer then; search: no solvent line offered)
  var solv = null;
  (function () {
    var L = ds.map(function (d) { var v = str(d.l, 'sol'); if (!v) return null;
      return v.split(',').map(function (e) { var m = /^(\d+)\/(\d+):(-?\d+)@/.exec(e); return m ? { paid: +m[1], due: +m[2], short: +m[3] } : null; }); });
    var last = -1; for (var i = 0; i < L.length; i++) if (L[i] && L[i][0] && L[i][0].short <= 0) last = i;
    if (!L.some(Boolean)) return;
    var n = last + 1 < L.length ? last + 1 : last;
    if (n < 0 || !L[n]) return;
    var anySolvent = L[n].some(function (e) { return e && e.short <= 0; }), dueRose = last >= 0 && L[last] && L[n][0] && L[n][0].due > L[last][0].due;
    var a = num(ds[n].l, 'allow');
    var why = anySolvent ? 'order' : dueRose ? 'demand' : (a !== null && a >= 0 && a <= 5) ? 'window' : 'search';
    solv = { at: last >= 0 ? ds[last].t : 0, before: at - (last >= 0 ? ds[last].t : 0), why: why, short: L[n][0] ? L[n][0].short : 0 };
  })();
  var tag = catN ? (passedCat >= 3 || passedCat / catN >= 0.25 ? 'order' : low / catN > 0.5 ? 'window' :
                    noneBetter / catN > 0.5 ? (cutN / dead.length > 0.5 ? 'reach' : 'board') : 'press')
                 : unplayed >= 3 || (dead.length && unplayed / dead.length >= 0.25) ? 'order' : dead.length && low / dead.length > 0.5 ? 'window' :
                   dead.length && cutN / dead.length > 0.5 ? 'reach' : 'board';
  var pre = ds.filter(function (d) { return d.t >= t0 - 600 && d.t <= t0; }), plays = {};
  pre.forEach(function (d) { var p = str(d.l, 'play'); plays[p] = (plays[p] || 0) + 1; });
  var top = Object.keys(plays).sort(function (x, y) { return plays[y] - plays[x]; }).slice(0, 4).map(function (p) { return p + ' ' + plays[p]; }).join(', ');
  var end = function (arr, k) { return arr.length ? num(arr[arr.length - 1].l, k) : null; }, beg = function (arr, k) { return arr.length ? num(arr[0].l, k) : null; };
  // (the loss's last 1200 frames: the decisions topped -- noRaise= logged below the floor, its first bit the board topped -- and the
  // fewest panels under the lowest garbage (mat=))
  var lastN = ds.filter(function (d) { return d.t >= at - 1200 && / under=1/.test(d.l); }), toppedN = 0, leastMat = null;
  lastN.forEach(function (d) { var nr = num(d.l, 'noRaise'), mt = num(d.l, 'mat'); if (nr !== null && (nr & 1)) toppedN++; if (mt !== null && (leastMat === null || mt < leastMat)) leastMat = mt; });
  if (solv) { tag = 'solvency-' + solv.why; }
  causes.by[tag] = (causes.by[tag] || 0) + 1;
  causes.list.push({ game: game, at: at, tag: tag, why: 'last break ' + t0 + ', then ' + dead.length + ' decisions' +
    (unplayed ? ', a break lost no sooner passed over ' + unplayed + ' (' + Object.keys(keys).map(function (k) { return k + ' x' + keys[k]; }).join(', ') + ')' : ', no break found') +
    (solv ? ', solvent last at ' + solv.at + ' (' + solv.before + ' frames before the loss), then ' + solv.short + ' rows short' : '') +
    (catN ? ', a better category passed over ' + passedCat + (passedCat ? ' (' + Object.keys(catKeys).map(function (k) { return k + ' x' + catKeys[k]; }).join(', ') + ')' : '') + ', none better than buys time ' + noneBetter : '') +
    ', the search cut by the clock ' + cutN + ' (its lines ' + deep + ' deep)' +
    ', window min ' + minAllow + ' (at 5 or fewer ' + low + '), ready at the landing ' + ready + ', drops played ' + drops +
    ', panels ' + beg(dead, 'pan') + ' to ' + end(dead, 'pan') +
    (lastN.length ? ', topped in ' + toppedN + ' of the ' + lastN.length + ' decisions of its last 1200 frames, the panels under the garbage ' + leastMat + ' at least' : '') +
    '; the run-up: ' + (top || '-') + ', panels ' + beg(pre, 'pan') + ' to ' + end(pre, 'pan') + ', window ' + beg(pre, 'allow') + ' to ' + end(pre, 'allow') });
}
var carried = { resumed: 0, lost: 0, ideas: 0 };   // (decisions started from the answer played, and ones whose state was lost: answer.c carriedResume)
var beaten = { n: 0, by: {} };
// (THE GATES, plans/gambit-next.md: lessProven= a proven line passed over; proofLost=none the proof vanished with nothing new shown and
// nothing cut (readiness wrong); proofLost=new/cut counted beside; heldFor= the hold played for an unproven first line; and every margin
// share (mgs=) must take more than one value over the run)
var gates = { lessProven: 0, proofNone: 0, proofNew: 0, proofCut: 0, heldFor: 0, shares: [{}, {}, {}, {}] };
var veto = { asked: 0, boards: 0, played: 0, cut: 0 };
var brNone = { n: 0, cut: 0 };   // (decisions whose break search found none, and those the clock cut)   // (the reserve veto, decide.c: decisions that asked it, boards searched, lines played below the top for a break in reach)
var winHeld = { checked: 0, short: 0, worst: 0 };   // (THE WINDOW HELD, front.c: lines reached as judged, those the window held fewer actions for)
var putBack = 0, putBackAt = [], putBackShown = 0, putBackShownAt = [], reaskShown = 0, idleQ = { lost: { frames: 0, idle: 0 }, survived: { frames: 0, idle: 0 } };   // (pairs put back for nothing refused at the press; frames idle with garbage queued, by outcome)
var catd = { n: 0, missing: 0 };   // (decisions that offered lines, and those whose lines carry no category)   // (decisions whose line played was beaten head to head by a line ranked under it, by the key)
var whyNot = { life: {}, brk: {}, lateLife: {}, lateBrk: {}, unsettled: 0, dec: 0 };   // (answer.c opts :kKEY -- every line offered and passed over, by the key)
var sooner = { n: 0, dec: 0, by: {} };   // (decisions that played a line lost sooner than one offered, by the key that put it first)   // (a life kept: lines that lived, nothing new told, and the next decision's)
// (THE RUNNERS: each game's machine, its cpu.txt -- a slower model searches less in a decision's time, and loses more: of the games of runs
// 4820-4848, the EPYC 7763, EPYC 9V74 and Xeon Platinum 8573C lost 55 against 39.7 their runs' own rates gave them, the rest 50 against 65.3)
var runners = {};
// (THE FIRST MINUTE: the games lost before FIRST_MINUTE frames; the input window (GAMBITD allow=) at each garbage game's last decision of
// frames 700 to 799 -- nothing pressed since the start has left it yet, the leanest it is all game; and THE FIRST BREAK, BEGUN AHEAD: the
// first line that breaks garbage, begun AHEAD_LEAD frames or more before the first blocks land with none on the board and no line
// living, the hold's own board with a break in reach once they land (opts hold:...:n) -- the actions pressed from its decision to the
// first decision that is not its carry, over a break's walk (BREAK_WALK, rank.c) or within it, and the games of each lost in the first
// minute; and the lines the decision took out as such a break (GAMBITD aheadDear=, decide.c breaksAheadDear))
// THE PANELS UNDER THE GARBAGE, AND THE LOSS (a garbage game's decisions under garbage: GAMBITD mat=, the panels under the lowest garbage,
// held to the next decision): by rows' worth, the frames spent with that many and the ones within NEAR_LOSS frames of the game's loss.
// And the raise there: the decisions below the floor (noRaise= logged), the ones topped among them -- a topped board takes no raise --
// and the floor's raise asked (refill=) and taken (a row count ready or lived through)
var NEAR_LOSS = 600, MAT_BANDS = [12, 18, 24, 30, 40];
var matLoss = { frames: [0, 0, 0, 0, 0, 0], near: [0, 0, 0, 0, 0, 0], below: 0, topped: 0, asked: 0, taken: 0 };
function materialOf(lostAt, lines) {
  var prev = null, seen = {};
  lines.forEach(function (l) {
    var m = /^GAMBITD (\d+) .* under=(\d) mat=(\d+)/.exec(l);
    if (!m || seen[m[1]]) return;
    seen[m[1]] = 1;
    var t = +m[1];
    if (prev && prev.under && t > prev.t) {
      var b = 0; while (b < MAT_BANDS.length && prev.mat >= MAT_BANDS[b]) b++;
      matLoss.frames[b] += t - prev.t;
      if (lostAt !== null && lostAt - prev.t <= NEAR_LOSS) matLoss.near[b] += t - prev.t;
    }
    prev = { t: t, under: m[2] === '1', mat: +m[3] };
    if (m[2] !== '1') return;
    var nr = / noRaise=(\d+)/.exec(l), rf = / refill=(-?\d+)\/(\d+)\/(\d+)/.exec(l);
    if (nr) { matLoss.below++; if (+nr[1] & 1) matLoss.topped++; }
    if (rf) { matLoss.asked++; if (+rf[1] > 0 && (+rf[2] > 0 || +rf[3] > 0)) matLoss.taken++; }
  });
}
var FIRST_MINUTE = 3600, AHEAD_LEAD = 60, BREAK_WALK = 20;
var firstMin = { games: 0, lost: 0, win: 0, winN: 0, low: 0, dear: 0, dearLost: 0, cheap: 0, cheapLost: 0, cuts: 0, cutGames: 0 };
function firstMinuteOf(lostAt, lines) {
  var num = function (l, k) { var m = new RegExp(' ' + k + '=(-?\\d+)').exec(l); return m ? +m[1] : null; }, str = function (l, k) { var m = new RegExp(' ' + k + '=(\\S+)').exec(l); return m ? m[1] : ''; };
  var ds = [], seen = {}, early = lostAt !== null && lostAt < FIRST_MINUTE;
  lines.forEach(function (l) { var m = /^GAMBITD (\d+) /.exec(l); if (!m || +m[1] >= 800 || seen[m[1]] || num(l, 'lost') === -1) return; seen[m[1]] = 1; ds.push({ t: +m[1], l: l }); });
  ds.sort(function (x, y) { return x.t - y.t; });
  firstMin.games++; if (early) firstMin.lost++;
  var last = ds.filter(function (d) { return d.t >= 700; }).pop();
  if (last && num(last.l, 'allow') !== null) { firstMin.winN++; firstMin.win += num(last.l, 'allow'); if (num(last.l, 'allow') <= 5) firstMin.low++; }
  var cuts = ds.filter(function (d) { return num(d.l, 'aheadDear') > 0; }).length;
  if (cuts) { firstMin.cuts += cuts; firstMin.cutGames++; }
  for (var i = 0; i < ds.length; i++) {
    var l = ds[i].l, play = str(l, 'play');
    if (play === 'hold' || play === 'carry' || play === 'carry_wait' || !(num(l, 'broke') > 0) || num(l, 'land') === null) continue;
    var ready = str(l, 'opts').split(',').some(function (o) { return /^hold:/.test(o) && /:n(:|$)/.test(o); });
    if (num(l, 'under') === 1 || num(l, 'land') < AHEAD_LEAD || / v=lives /.test(l) || !ready) return;
    var j = i + 1; while (j < ds.length && /^carry/.test(str(ds[j].l, 'play')) && str(ds[j].l, 'from').indexOf(ds[i].t + ':') === 0) j++;
    if (j >= ds.length) return;
    if (num(l, 'allow') - num(ds[j].l, 'allow') > BREAK_WALK) { firstMin.dear++; if (early) firstMin.dearLost++; } else { firstMin.cheap++; if (early) firstMin.cheapLost++; }
    return;
  }
}
fs.readdirSync(DIR).sort().forEach(function (g) {
  var rf = path.join(DIR, g, 'results.txt'), lf = path.join(DIR, g, 'survivor.log');
  if (!fs.existsSync(rf)) return;
  var res = fs.readFileSync(rf, 'utf8'), m = /(\w+) training (lost|survived|hung) frames=(\d+)/.exec(res);
  if (!m) return;
  var t = modes[m[1]] || (modes[m[1]] = { survived: 0, games: 0, lost: [], combo: {}, chain: {}, dec: 0, under: 0, mat: 0, pan: 0 });
  t.games++;
  { var cf = path.join(DIR, g, 'cpu.txt'), cm = fs.existsSync(cf) ? /runner cpu: ([^,]*)/.exec(fs.readFileSync(cf, 'utf8')) : null, model = cm ? cm[1].trim() : '?';
    var r = runners[model] || (runners[model] = { games: 0, lost: 0 }); r.games++; if (m[2] === 'lost') r.lost++; }
  // (a game stopped still playing, the headless run's BP_HANG: counted a game, never survived, and named apart from the lost)
  if (m[2] === 'survived') t.survived++; else if (m[2] === 'hung') (t.hung || (t.hung = [])).push(+m[3]); else t.lost.push(+m[3]);
  if (m[2] === 'lost' && fs.existsSync(lf)) causeOf(g, m[1], +m[3], fs.readFileSync(lf, 'utf8').split('\n'));
  if (m[1] !== 'endless' && fs.existsSync(lf)) firstMinuteOf(m[2] === 'survived' ? null : +m[3], fs.readFileSync(lf, 'utf8').split('\n'));
  if (m[1] !== 'endless' && fs.existsSync(lf)) materialOf(m[2] === 'survived' ? null : +m[3], fs.readFileSync(lf, 'utf8').split('\n'));
  if (m[2] === 'hung') m[2] = 'lost';   // (its play from here on summed with the games not survived)
  var over = /thinkOver=(\d+)/.exec(res), worst = /thinkWorstMs=([\d.]+)/.exec(res), drop = /inputDropped=(\d+)/.exec(res);
  budget.games++;
  if (over) budget.over += +over[1];
  if (worst) budget.worst = Math.max(budget.worst, +worst[1]);
  if (drop) budget.dropped += +drop[1];
  if (fs.existsSync(lf)) {
    var lines = fs.readFileSync(lf, 'utf8').split('\n');
    // (WHY NOT: each line offered beside the line played, with the key that put the line played first -- one that would have lived later
    // (a cursor step's walk or more) or broken more garbage, counted by that key; and in a lost game's last 600 frames, apart)
    { var lossAt = m[2] === 'lost' ? +m[3] : null, seenAt = {};
      lines.forEach(function (l) {
        if (l.indexOf('GAMBITD ') !== 0) return;
        var at = +l.split(' ')[1], op = / opts=(\S+)/.exec(l); if (!op || seenAt[at]) return; seenAt[at] = 1; whyNot.dec++;
        var es = op[1].split(','), top = es[0].split(':'), tl = top[1], tb = +top[2] || 0, late = lossAt !== null && at >= lossAt - 600 && at <= lossAt;
        for (var i = 1; i < es.length; i++) {
          var e = es[i].split(':'), k = (e.filter(function (x) { return /^k/.test(x); })[0] || '');
          if (k === 'k?') { whyNot.unsettled++; continue; }
          if (!k) continue;
          var key = k + ':' + (top[0].replace(/[*~]/g, '')) + '>' + e[0].replace(/[*~]/g, '');
          var life = (e[1] === 'L' && tl !== 'L') || (e[1] !== 'L' && tl !== 'L' && e[1] !== 'inf' && tl !== 'inf' && +e[1] - +tl >= 8);
          var brk = (+e[2] || 0) > tb;
          if (life) { whyNot.life[key] = (whyNot.life[key] || 0) + 1; if (late) whyNot.lateLife[key] = (whyNot.lateLife[key] || 0) + 1; }
          if (brk) { whyNot.brk[key] = (whyNot.brk[key] || 0) + 1; if (late) whyNot.lateBrk[key] = (whyNot.lateBrk[key] || 0) + 1; }
        }
      }); }
    // (PLANS THAT COLLAPSE: each decision playing a line beside the next within 60 frames -- its opts' first entry the line played, its
    // loss frame from now -- counted where the next one's loss frame is more than COLLAPSE_BY (a break's time) sooner; and in a lost
    // game's last 300 frames, apart. The window then (allow= at or under 10) apart too)
    { var COLLAPSE_BY = 150, cl = [], cseen = {}, lossAt2 = m[2] === 'lost' ? +m[3] : null, nearOne = false;
      lines.forEach(function (l) { if (l.indexOf('GAMBITD ') !== 0) return; var at = +l.split(' ')[1]; if (cseen[at]) return; cseen[at] = 1;
        var op = / opts=(\S+)/.exec(l), pl = / play=(\S+)/.exec(l), al = / allow=(-?\d+)/.exec(l); if (!op || !pl) return;
        cl.push({ t: at, play: pl[1], lost: op[1].split(',')[0].split(':')[1], allow: al ? +al[1] : -1 }); });
      cl.sort(function (x, y) { return x.t - y.t; });
      for (var ci = 1; ci < cl.length; ci++) {
        var a0 = cl[ci - 1], a1 = cl[ci];
        if (a0.play === 'hold' || !/^\d+$/.test(a0.lost) || a1.t - a0.t > 60) continue;
        collapse.followed++; if (a0.allow >= 0 && a0.allow <= 10) collapse.lowN++;
        if (!/^-?\d+$/.test(a1.lost)) continue;
        if (a0.t + +a0.lost - (a1.t + +a1.lost) > COLLAPSE_BY) { collapse.n++; if (a0.allow >= 0 && a0.allow <= 10) collapse.low++;
          if (lossAt2 !== null && lossAt2 - a1.t >= 0 && lossAt2 - a1.t <= 300) { collapse.nearLoss++; nearOne = true; } } }
      if (lossAt2 !== null) { collapse.losses++; if (nearOne) collapse.lossesWith++; } }
    // (the decisions the clock cut: what a faster or slower machine would have played differently)
    lines.forEach(function (l) { if (l.indexOf('GAMBITD ') !== 0) return; var c = / out=(\d+)/.exec(l); if (!c) return; budget.decisions++; if (+c[1]) budget.out++; });
    lines.forEach(function (l) { if (l.indexOf('GAMBITD ') !== 0) return; var c = / lateDead=(\d+)\/(\d+)/.exec(l); if (!c) return; budget.lateDecisions++; budget.lateLines += +c[1]; budget.lateBreaks += +c[2]; });
    // (the memory Gambit's instance held, heapMB=: the most in any game, and the game)
    var seenU = {}; lines.forEach(function (l) { var u = / unused=(\d+):([xb]):(\d+)/.exec(l); if (l.indexOf('GAMBITW ') !== 0 || !u || seenU[l]) return; seenU[l] = 1; unusedLog.n++; unusedLog[u[2]]++; if (+u[3] === 0) unusedLog.none++; });
    lines.forEach(function (l) { if (l.indexOf('GAMBITHEAP') === 0) heapMost.over++; if (l.indexOf('GAMBITD ') !== 0) return; var h = / heapMB=(\d+)/.exec(l); if (h && +h[1] > heapMost.mb) { heapMost.mb = +h[1]; heapMost.game = lf; } });
    // (A LIFE KEPT: a line played under garbage that lives, then nothing new told -- the next block lands on the same frame, as many
    // queued -- and whether the next decision has a line that lives: the engine predicts every frame, so it should)
    var ds = lines.filter(function (l) { return l.indexOf('GAMBITD ') === 0; }), num = function (l, k) { var m = new RegExp(' ' + k + '=(-?\\d+)').exec(l); return m ? +m[1] : null; };
    for (var di = 0; di + 1 < ds.length; di++) {
      var da = ds[di], db = ds[di + 1];
      if (da.indexOf(' v=lives') < 0 || da.indexOf(' under=1') < 0 || num(da, 'land') === null || num(db, 'land') === null) continue;
      if (+da.split(' ')[1] + num(da, 'land') !== +db.split(' ')[1] + num(db, 'land') || num(da, 'qk') !== num(db, 'qk')) continue;
      kept.n++; if (num(db, 'live') > 0) kept.held++;
    }
    // (THE NEXT BREAK HELD: each landing -- a decision with the next block HELD_NEAR frames off or less, the next decision's block more
    // than HELD_NEW frames later than it, so the block came down -- and whether that decision held a break (br=1...) or a line that lives)
    (function () {
      var seenH = {}, rows = [];
      ds.forEach(function (l) { var f = +l.split(' ')[1]; if (seenH[f]) return; seenH[f] = 1; rows.push({ f: f, land: num(l, 'land'), br: (/ br=(\S+)/.exec(l) || [0, ''])[1], lives: l.indexOf(' v=lives') >= 0, tw: num(l, 'tw'), ew: num(l, 'ew') }); });
      rows.sort(function (a, b) { return a.f - b.f; });
      var pat = held[m[1]] || (held[m[1]] = { survived: { n: 0, held: 0 }, lost: { n: 0, held: 0 }, rn: [0, 0, 0], rnDec: 0 }), side = pat[m[2]];
      ds.forEach(function (l) { var r = / rn=(\d+)\/(\d+)\/(\d+)/.exec(l); if (!r || l.indexOf(' under=1') < 0) return; pat.rnDec++; for (var q = 0; q < 3; q++) pat.rn[q] += +r[q + 1]; });
      ds.forEach(function (l) { var w = / tw=(-?\d+)/.exec(l); if (!w || l.indexOf(' under=1') < 0) return; var o = pat.tw || (pat.tw = { survived: [0, 0], lost: [0, 0] }); o[m[2]][0]++; if (+w[1] >= TOWER_ROWS) o[m[2]][1]++; });
      for (var hi = 0; hi + 1 < rows.length; hi++) {
        var a = rows[hi], b = rows[hi + 1];
        if (a.land === null || a.land > HELD_NEAR || (b.land !== null && b.land <= a.land + HELD_NEW)) continue;
        side.n++; if (a.br.charAt(0) === '1' || a.lives) side.held++;
        if (a.tw !== null) { side.twN = (side.twN || 0) + 1; if (a.tw >= TOWER_ROWS) side.tw = (side.tw || 0) + 1; }
        if (a.ew !== null) { side.ewN = (side.ewN || 0) + 1; if (a.ew >= EDGE_ROWS) side.ew = (side.ew || 0) + 1; }
      }
    })();
    // (THE LINE PUT DOWN WITH NOTHING NEW TOLD: a decision that put the line in progress down for another (carryBy), its garbage the
    // same as the decision before's -- the next block landing on the same frame, as many queued -- so the engine's prediction was all
    // either had: the one trajectory judged two ways)
    for (var dj = 0; dj + 1 < ds.length; dj++) {
      var pa = ds[dj], pb = ds[dj + 1], cb = / (?:carryBy|putDown)=(\S+?):(k\d+|f)/.exec(pb);
      if (!cb || num(pa, 'land') === null || num(pb, 'land') === null) continue;
      var same = +pa.split(' ')[1] + num(pa, 'land') === +pb.split(' ')[1] + num(pb, 'land') && num(pa, 'qk') === num(pb, 'qk');
      putDown[same ? 'same' : 'told']++; if (same) putDown.sameBy[cb[2]] = (putDown.sameBy[cb[2]] || 0) + 1;
      // (and the carried line's loss as this decision judged it, against the loss the decision that played it judged: the same frame,
      // a better line found; another, the one line judged two ways -- opts' carry*, lost= the played line's, each from its own frame)
      var co = / opts=\S*?carry\*~?:(\d+|L|inf):/.exec(pb), lp = / lost=(\d+|inf)/.exec(pa);
      if (same && co && lp && co[1] !== 'L' && co[1] !== 'inf' && lp[1] !== 'inf') {
        var then = +pa.split(' ')[1] + +lp[1], now = +pb.split(' ')[1] + +co[1];
        if (now === then) putDown.alike++; else { putDown.moved++; putDown.by.push(now - then); }
      }
    }
    // (THE MODE'S AIM, IN THE MODE IT WAS MADE IN: each attack (GAMBITA) read against the aims of the mode of the decision before it --
    // a game switched at the top-out is read for each mode it played; and the decisions that passed the mode over)
    var inMode = null, lastSwapAt = -1, lastSwapPlay = '', lastPopAt = -1e9;
    // (THE SWAP BEFORE AN ATTACK, BY FRAME: the GAMBITM lines are not written in frame order -- a swap's line waits for what it came to --
    // so the last one in the file is not the last one pressed: run 28792 finish, 784 of 1298 wrong attacks read "alone" in file order,
    // 100 by frame)
    var swapsByAt = lines.map(function (l) { var m = /^GAMBITM (\d+) \d+,\d+ (.*?) [csbn] \d+\/\d+/.exec(l); return m && { at: +m[1], play: m[2] }; }).filter(Boolean).sort(function (x, y) { return x.at - y.at; });
    var swapBefore = function (t) { var lo = 0, hi = swapsByAt.length; while (lo < hi) { var mid = (lo + hi) >> 1; if (swapsByAt[mid].at <= t) lo = mid + 1; else hi = mid; } return lo ? swapsByAt[lo - 1] : null; };
    var modeSince = null, sinceFor = null, firstDue = false;   // (the frame the mode in force began, after a switch from another mode; its first attack on aim still owed)
    var comboOpen = null;   // (a wrong combo whose cascade is still falling: the chain it sets off, if one is sent before the stack is still, notes it apart)
    // (THE WALK DOWN AND BACK: a swap 4 or more rows under the swaps pressed either side of it, all three within 240 frames, and what it came to)
    var mv = lines.map(function (l) { var m = /^GAMBITM (\d+) (\d+),\d+ .*? ([csbn]) \d+\/\d+/.exec(l); return m && { at: +m[1], r: +m[2], o: m[3] }; }).filter(Boolean).sort(function (a, b) { return a.at - b.at; });
    lines.forEach(function (l) { var m = /^GAMBITI (\d+) (\d+)$/.exec(l); if (m) { idleM.games++; idleM.wins += +m[1]; idleM.keyed += +m[2]; } });
    lines.forEach(function (l) { var m = /^GAMBITD .* stack=(\d+)\/(-?\d+)\/(-?\d+)/.exec(l); if (!m) return; var u = / under=1/.test(l);
      stackM.n++; stackM.bump += +m[1]; stackM.even += +m[2]; stackM.zip += +m[3]; if (u) { stackM.under++; stackM.bumpU += +m[1]; stackM.zipU += +m[3]; }
      // (calm: no garbage on the board or on its way, nothing falling or popping -- the stack the bot leaves, not one still settling)
      if (!u && / casc=0/.test(l) && / pop=0/.test(l) && !/ land=\d/.test(l)) { stackM.calm++; stackM.bumpC += +m[1]; stackM.zipC += +m[3]; } });
    (function () {
      var sw = [];
      lines.forEach(function (l) { var m = /^GAMBITM (\d+) \d+,\d+ \S+ ([csbn]) \d+\/\d+ (\d+) /.exec(l); if (m) sw.push({ t: +m[1], o: m[2], a: +m[3] }); });
      sw.sort(function (x, y) { return x.t - y.t; });
      var acts = 0, begun = false;
      sw.forEach(function (m) { acts += m.a; if (m.o !== 'b') return; if (begun) { costM.breaks++; costM.acts += acts; if (acts <= 10) costM.cheap++; } begun = true; acts = 0; });
      var ds = [], seen = {};
      lines.forEach(function (l) { var m = /^GAMBITD (\d+) /.exec(l); if (!m || seen[m[1]]) return; seen[m[1]] = 1; ds.push({ t: +m[1], l: l }); });
      ds.sort(function (x, y) { return x.t - y.t; });
      for (var k = 1; k < ds.length; k++) {
        var pl = / land=(\d+)/.exec(ds[k - 1].l), cl = / land=(\d+)/.exec(ds[k].l);
        if (!pl || +pl[1] > ds[k].t - ds[k - 1].t || (cl && +cl[1] <= +pl[1])) continue;
        readyM.landed++;
        var T = ds[k - 1].t + +pl[1], a2 = 0, hit = null;
        for (var q = 0; q < sw.length; q++) { if (sw[q].t < T) continue; a2 += sw[q].a; if (sw[q].o === 'b') { hit = sw[q]; break; } }
        if (hit) { readyM.broke++; readyM.frames.push(hit.t - T); readyM.acts += a2; if (hit.t - T <= 60) readyM.soon++; }
      }
    })();
    lines.forEach(function (l) { var e = /^GAMBITE \d+ (-?\d+) (\d+)\/(\d+) (\d+) (\d+)$/.exec(l); if (!e) return; var own = +e[4] - +e[5];
      lostOwn.lines++; lostOwn.acts += +e[4]; lostOwn.own += own; lostOwn.by[e[1]] = (lostOwn.by[e[1]] || 0) + own; if (e[2] === '0') { lostOwn.never++; lostOwn.neverOwn += own; } });
    lines.forEach(function (l) { var m = /^GAMBITM \d+ \d+,\d+ .*? ([csbn]) \d+\/\d+ (\d+) -?\d+ \d+ \d+(?: (\d))?$/.exec(l); if (!m) return;
      overG.all++; overG.acts += +m[2]; if (m[1] !== 'n') overG.useful++; if (m[3] === '1') { overG.n++; if (m[1] === 'n') overG.none++; } });
    for (var mi = 1; mi + 1 < mv.length; mi++) {
      if (mv[mi + 1].at - mv[mi - 1].at >= 240) continue;
      var down = mv[mi - 1].r - mv[mi].r >= 4 && mv[mi + 1].r - mv[mi].r >= 4, up = mv[mi].r - mv[mi - 1].r >= 4 && mv[mi].r - mv[mi + 1].r >= 4;
      if (down) { dips.n++; if (mv[mi].o === 'n') dips.none++; }
      if (up) { dips.up++; if (mv[mi].o === 'n') dips.upNone++; }
    }
    lines.forEach(function (l) {
      var d = /^GAMBITD \d+ (.*?) play=/.exec(l);
      if (d) { var pu = / purpose=(\S+)/.exec(l); if (pu) { var pv = pu[1].split(','); purp.lines++; pv.forEach(function (v, i) { if (v === '?') return; purp.swaps++; if (v === 'n') { purp.none++; if (!i) purp.firstNone++; } if (!i) purp.asked++; }); }
        var dAt = /^GAMBITD (\d+)/.exec(l); if (dAt && inMode && inMode !== 'opener' && d[1] !== 'opener' && d[1] !== inMode) { modeSince = +dAt[1]; sinceFor = d[1]; firstDue = true; }
        else if (d[1] !== inMode) { modeSince = null; firstDue = false; }
        inMode = d[1]; goalMiss.dec++; var flm = / fill=(\d+)/.exec(l); lastFill = flm ? +flm[1] : null; var pp = / pop=(\d+)/.exec(l), pf = /^GAMBITD (\d+)/.exec(l); if (pp && +pp[1] > 0 && pf) lastPopAt = +pf[1]; var gm = / goalMiss=(k\d+:[a-z_]+)/.exec(l); if (gm) { goalMiss.n++; goalMiss.keys[gm[1]] = (goalMiss.keys[gm[1]] || 0) + 1; }
        var om = / outMiss=(k\d+:[a-z_]+:[a-z_]+)/.exec(l); if (om) { outMiss.n++; outMiss.keys[om[1]] = (outMiss.keys[om[1]] || 0) + 1; }
        var bo = / brkOver=(k\d+:[a-z_]+:[a-z_]+)/.exec(l); if (bo) { brkOver.n++; brkOver.keys[bo[1]] = (brkOver.keys[bo[1]] || 0) + 1; }
        var cf = / cof=(-?\d+)/.exec(l), sw = / swaps=(\d+)/.exec(l);
        if (cf && +cf[1] >= 0 && sw && +sw[1] >= 2) { carrySkip.n++; carrySkip.by[cf[1]] = (carrySkip.by[cf[1]] || 0) + 1; }
        var c16 = / c16=(\d+)/.exec(l); if (c16) { carrySkip.c16n++; carrySkip.c16[c16[1]] = (carrySkip.c16[c16[1]] || 0) + 1; }
        if (comboOpen && pf && +pf[1] > comboOpen.at + 5 && !/ casc=1/.test(l)) comboOpen = null;
        return; }
      if (l.indexOf('GAMBITM ') === 0) return;   // (the swaps are read by frame, swapBefore: their lines are not written in frame order)
      var a = /^GAMBITA (\d+) ([cx]) (\d+)/.exec(l); if (!a || !inMode) return;
      if (comboOpen) { if (a[2] === 'x') comboOpen.w.chainStart = (comboOpen.w.chainStart || 0) + 1; comboOpen = null; }
      var o = { combo: {}, chain: {} }; o[a[2] === 'c' ? 'combo' : 'chain'][a[3]] = 1;
      var before = (aimsIn[inMode] || { met: 0 }).met;
      aimOf(inMode, o, aimsIn);
      var asked = !(aimsIn[inMode] && aimsIn[inMode].met === before), sk = a[2] === 'c' ? 'combo ' + a[3] : a[3] + 'x';
      if (modeSince !== null && sinceFor === inMode) { var sa = switchAim[inMode] || (switchAim[inMode] = { early: 0, earlyMet: 0, late: 0, lateMet: 0, first: [], never: 0 });
        if (+a[1] - modeSince < 300) { sa.early++; if (asked) sa.earlyMet++; } else { sa.late++; if (asked) sa.lateMet++; }
        if (asked && firstDue) { sa.first.push(+a[1] - modeSince); firstDue = false; } }
      var sm = sentIn[inMode] || (sentIn[inMode] = { n: 0, rows: 0, k: {} }), se = sm.k[sk] || (sm.k[sk] = { n: 0, asked: 0, rows: 0 });
      // (rows sent: a chain of n is one block n - 1 rows high; a combo of 8 to 10 two pieces, 11 and 12 two, 13 three, else one -- checkMatches.lua COMBO_GARBAGE)
      var rowsOf = a[2] === 'c' ? (+a[3] >= 13 ? 3 : +a[3] >= 8 ? 2 : 1) : +a[3] - 1;
      sm.n++; sm.rows += rowsOf; se.n++; se.rows += rowsOf; if (asked) se.asked++;
      if (aimsIn[inMode] && aimsIn[inMode].met === before) {
        var w = wrongIn[inMode] || (wrongIn[inMode] = { n: 0, what: {}, by: {} }), what = (a[2] === 'c' ? 'combo ' : 'chain ') + (+a[3] >= 6 ? '6+' : a[3]);
        var lsw = swapBefore(+a[1]); lastSwapAt = lsw ? lsw.at : -1; lastSwapPlay = lsw ? lsw.play : '';
        var by = lastSwapAt >= 0 && +a[1] - lastSwapAt <= 120 ? lastSwapPlay.replace(/ /g, '_') : 'alone';
        w.n++; w.what[what] = (w.what[what] || 0) + 1; w.by[by] = (w.by[by] || 0) + 1;
        // (noted apart, still counted -- the owner: a chain the garbage makes falling on its own, no swap of ours in the 120 frames before
        // it and garbage popping within 600, is one a swap may not have been able to stop)
        if (by === 'alone' && +a[1] - lastPopAt <= 600) w.garbage = (w.garbage || 0) + 1;
        // (noted apart, still counted: a combo that is the first clear of a chain -- the chain sent after it, the stack falling the whole way)
        if (a[2] === 'c') comboOpen = { w: w, at: +a[1] };
      }
    });
    // (SWITCHING: each switch by its direction -- the mode before it to the mode after -- and the mode a lost game was lost in)
    var was = null, one = null, switched = false, last = null;
    lines.forEach(function (l) {
      if (l.indexOf('GAMBITD ') !== 0) return;
      var cw2 = / cutWhy=(\d+)\/(\d+)\/(\d+):(\d+)\/(\d+)\/(\d+)/.exec(l);
      if (cw2) for (var q = 0; q < 3; q++) { allow.cut[q] += +cw2[1 + q]; allow.cutBr[q] += +cw2[4 + q]; }
      var al = / allow=(-?\d+)/.exec(l);
      if (al && +al[1] >= 0) { var av = +al[1]; allow.n++; allow.at[av <= 5 ? 0 : av <= 20 ? 1 : av <= 40 ? 2 : 3]++; }
      // (the touch beam's depth under garbage with no break found: its best line's length, t, and the deepest it carries on, brDeep)
      var fr = / front=(\S+)/.exec(l); if (fr) fr[1].split(',').forEach(function (e) { var m = /^(\w+):(\d+)\/(\d+)([gak]?)$/.exec(e); if (!m) return; var o = frontS[m[1]] || (frontS[m[1]] = { held: 0, in: 0, g: 0, a: 0, k: 0 }); o.held += +m[2]; o.in += +m[3]; if (m[4]) o[m[4]]++; });
      var ss = / svSeed=(\d+)\/(\d+)/.exec(l); if (ss) { svSeed[0] += +ss[1]; svSeed[1] += +ss[2]; }
      var rb = / rdyBeam=(\d+)\/(\d+)/.exec(l); if (rb) { rdyBeam[0] += +rb[1]; rdyBeam[1] += +rb[2]; }
      var fi = / frontId=([\d,]+)/.exec(l); if (fi) fi[1].split(',').forEach(function (v, k) { frontId[k] += +v; });
      var ld = / landed=(\d)(\/d(\d+)\/r(\d+)\/(\d+))?/.exec(l); if (ld) { landedN[+ld[1]]++; if (ld[2]) { landedD.push(+ld[3]); landedR += +ld[4]; landedI += +ld[5]; } }
      var bt = / br=0\/t(\d+)/.exec(l), bd = / brDeep=(\d+)/.exec(l), brr = / brRes=(\d+)\/(\d+)/.exec(l); if (bt && bd && / under=1 /.test(l)) { beamDepth.best.push(+bt[1]); beamDepth.deep.push(+bd[1]); if (brr) { beamDepth.resIn += +brr[2]; beamDepth.resPlayed += +brr[1]; }
        var bh = / brRes=\d+\/\d+\/(\d+)(?:\/\d+)?(\/(gid|anchor))?/.exec(l); if (bh) { beamDepth.held += +bh[1]; if (bh[3]) beamDepth[bh[3]]++; }
        var bw = / brResWhy=(\d+)\/(\d+)\/(\d+)\/(\d+)/.exec(l); if (bw) for (var q = 0; q < 4; q++) beamDepth.why[q] += +bw[q + 1]; }
      var cd = / carryDrop=(\d+)/.exec(l); if (cd) carryWhy[cd[1]] = (carryWhy[cd[1]] || 0) + 1;
      var cb = / (?:carryBy|putDown)=(\S+?):(k\d+|f)/.exec(l); if (cb) { carryByKey[cb[2]] = (carryByKey[cb[2]] || 0) + 1; carryByPlay[cb[1]] = (carryByPlay[cb[1]] || 0) + 1; }
      if (/ carryDrop=2/.test(l)) { allow.drop2++; if (/ carryDrop=2:d-1:c0/.test(l)) { allow.drop2cut0++; var cw = / carryDrop=2:d-1:c0([anw])/.exec(l); if (cw) allow.why[cw[1]]++; } }
      var w = / want=(\d+),(\d+)/.exec(l);
      if (w) { var r = +w[1], c = +w[2]; if (last) { var d = Math.abs(r - last[0]) + Math.abs(c - last[1]); walk.n++; walk.cells += d; if (d >= 6) walk.far++; } last = [r, c]; }
      else last = null;
      var wm = / wallMs=([\d.]+)/.exec(l), bm = / brMs=([\d.]+)/.exec(l);
      // (the board's state: decisions under garbage, and the material and panels there)
      var um = / under=(\d)/.exec(l), mm = / mat=([\d.]+)/.exec(l), pm = / pan=(\d+)/.exec(l);
      var kp = / kept=(\d+)(\/played)?/.exec(l), rt = / route=(\d+)(\/played)?/.exec(l), wy = / way=(\d+)(\/played)?/.exec(l);
      if (kp) { rule.keptOff = (rule.keptOff || 0) + +kp[1]; if (kp[2]) rule.keptPlayed = (rule.keptPlayed || 0) + 1; }
      if (rt) { rule.routeOff = (rule.routeOff || 0) + +rt[1]; if (rt[2]) rule.routePlayed = (rule.routePlayed || 0) + 1; }
      if (wy) { rule.wayOff = (rule.wayOff || 0) + +wy[1]; if (wy[2]) rule.wayPlayed = (rule.wayPlayed || 0) + 1; }
      var rd = / rdy=(\d+)\/(\d+)/.exec(l);
      var pr = / pre=(\d+)\/(\d+)/.exec(l);
      if (pr) { rule.preHit = (rule.preHit || 0) + +pr[1]; rule.preKept = (rule.preKept || 0) + +pr[2]; }
      if (rd) { rule.rdyHit = (rule.rdyHit || 0) + +rd[1]; rule.rdyAsked = (rule.rdyAsked || 0) + +rd[2]; }
      var ru = / rule=([etl])/.exec(l);
      if (ru) { rule[ru[1]] = (rule[ru[1]] || 0) + 1; rule.n = (rule.n || 0) + 1; }
      // (THE MODE'S LIST, of the lines begun -- not the line in progress carried on: answer.c mode=entry/fallback/lost/other/save. A fallback
      // is unforced where no chain is going (a chain going is carried on: /c) and a line offered that is no fallback leaves the next decision
      // a break's time, rankSave, or lives, and is lost no sooner than the fallback)
      var md = / mode=(\d+)\/([01])\/(\w+|-)\/(\w+|-)\/(\d+)((?:\/k\d+)?)(\/c)?/.exec(l), pl = / play=(\S+)/.exec(l);
      // (THE PLANNER AND THE FIRST ENTRY: p0=found/near -- the decisions it found a line that meets it, and of those that began a line, the
      // ones that began that entry; near, the first entry's percent the nearest line came)
      var p0 = / p0=([01])\/(-?\d+)/.exec(l);
      if (p0) { rule.p0n = (rule.p0n || 0) + 1; if (p0[1] === '1') { rule.p0f = (rule.p0f || 0) + 1; if (md && !(pl && /^carry/.test(pl[1]))) { rule.p0b = (rule.p0b || 0) + 1; if (+md[1] === 0) rule.p0p = (rule.p0p || 0) + 1; } }
        var nb = Math.max(0, Math.min(100, Math.floor(+p0[2] / 10) * 10)); (rule.p0near = rule.p0near || {})[nb] = (rule.p0near[nb] || 0) + 1; }
      if (md && !(pl && /^carry/.test(pl[1]))) {
        rule.mLines = (rule.mLines || 0) + 1;
        if (+md[1] === 0) rule.mFirst = (rule.mFirst || 0) + 1;
        if (md[2] === '1') { rule.mFall = (rule.mFall || 0) + 1;
          var oth = md[4], save = +md[5], own = md[3] === 'L' || md[3] === 'inf' ? Infinity : +md[3];
          var othLost = oth === 'L' || oth === 'inf' ? Infinity : (oth === '-' ? -1 : +oth);
          if (!md[7] && othLost >= save && othLost >= own) rule.mFree = (rule.mFree || 0) + 1; }
      }
      if (um) { t.dec++; if (+um[1] && mm) { t.under++; t.mat += +mm[1]; t.pan += pm ? +pm[1] : 0; } }
      // (THE BREAK THE LINEUP MAKES: of the lines played under garbage that break it, the ones that make a chain on the way)
      var bk = / broke=(\d+)/.exec(l), ch = / chain=(\d+)/.exec(l);
      if (um && +um[1] && bk && +bk[1] > 0) { t.breaks = (t.breaks || 0) + 1; if (ch && +ch[1] >= 2) t.chainBreaks = (t.chainBreaks || 0) + 1; }
      // (THE GARBAGE A PANEL BUYS: of the lines begun under garbage that break it -- a line carried on is counted where it began -- the
      // garbage cells broken for the panels cleared, clr=)
      var cl = / clr=(\d+)/.exec(l);
      if (um && +um[1] && bk && +bk[1] > 0 && cl && +cl[1] > 0 && !(pl && /^carry/.test(pl[1]))) { t.gbCells = (t.gbCells || 0) + +bk[1]; t.gbPanels = (t.gbPanels || 0) + +cl[1]; }
      // (A SLAB POPPING: the decisions made while one pops, the lineups the extension offered there (cands= lineup:N), and the plays --
      // a lineup, and a full row broken beyond the board left alone)
      var po = / pop=(\d+)/.exec(l);
      if (po && +po[1] > 0) {
        t.pop = (t.pop || 0) + 1;
        var lc = / cands=\S*?(?:^|,|=)lineup:(\d+)/.exec(l); if (lc) t.popLineups = (t.popLineups || 0) + +lc[1];
        if (/ play=lineup /.test(l)) t.popLineupPlayed = (t.popLineupPlayed || 0) + 1;
        if (bk && +bk[1] >= 6) t.popFull = (t.popFull || 0) + 1;
      }
      if (wm) think.wall.push(+wm[1]);
      // (THE LINE PLAYED OVER ONE LOST LATER: answer.c sooner=, by the order's key that decided it, rank.c cmpKey)
      var so = / sooner=(\w+):(L|-?\d+):k(\d+(?:\.\w+)?)/.exec(l);
      if (so) { sooner.n++; sooner.by[so[3]] = (sooner.by[so[3]] || 0) + 1; }
      // (THE ORDER NOT ONE ORDER: answer.c beaten=, the line played beaten head to head by one ranked under it)
      var bt = / beaten=\w+:k(\d+(?:\.\w+)?)/.exec(l);
      var vetoedHere = / veto=[1-9]/.test(l);
      if (bt && !vetoedHere) { beaten.n++; beaten.by[bt[1]] = (beaten.by[bt[1]] || 0) + 1; }
      if (/ lessProven=1/.test(l) && !vetoedHere) gates.lessProven++;
      var pl = / proofLost=(\w+)/.exec(l);
      if (pl) { if (pl[1] === 'none') gates.proofNone++; else if (pl[1] === 'new') gates.proofNew++; else gates.proofCut++; }
      if (/ heldFor=1/.test(l)) gates.heldFor++;
      { var vm = / veto=(\d+)\/(\d+)\/(\d+)/.exec(l); if (vm) { veto.asked++; veto.boards += +vm[2]; veto.cut += +vm[3]; if (+vm[1] > 0) veto.played++; } }
      // (the live break search's own answer: no break found, and whether the clock cut that search -- a cut none is not none)
      { var bm = / br=(\d+)\/(0|t\d+)(\/[a-z0-9\/]*)?/.exec(l); if (bm) { brNone.n++; if (bm[3] && bm[3].indexOf('/cut') >= 0) brNone.cut++; } }
      var lo1 = / landedOne=(-?\d+)/.exec(l);
      if (lo1) { gates.landedOne = (gates.landedOne || 0) + 1; if (+lo1[1] <= 0) gates.landedOneNone = (gates.landedOneNone || 0) + 1; }
      var mg = / mgs=(\S+)/.exec(l);
      if (mg) mg[1].split(',').forEach(function (s) { s.split('.').forEach(function (v, i) { if (i < 4) gates.shares[i][v] = 1; }); });
      // (EVERY LINE CATEGORISED: a decision that offered lines logs a category for each (answer.c cat=, rank.c catOf))
      if (/ opts=/.test(l)) { catd.n++; if (!/ cat=\w/.test(l) || !/ sol=\d/.test(l)) catd.missing++; }
      // (THE STATE CARRIED: answer.c resumed=ID/IDEAS, a decision started from the answer the frame loop played, not the last decision's,
      // and the lines the answers not played chose kept as ideas; stateLost=, the ring no longer held it)
      var rs = / resumed=\d+\/(\d+)/.exec(l);
      if (rs) { carried.resumed++; carried.ideas += +rs[1]; }
      if (/ stateLost=\d+/.test(l)) carried.lost++;
      if (um) sooner.dec++;
      if (bm) (/ under=1/.test(l) ? think.brUnder : think.br).push(+bm[1]);
      var op = / opts=(\S+)/.exec(l);
      if (op) {
        var os = op[1].split(','), bl = function (s) { var m = /:b(\d+)/.exec(s); return m ? +m[1] : 0; }, played = bl(os[0]), best = 0;
        os.forEach(function (s) { if (/:L(:|$)/.test(s)) best = Math.max(best, bl(s)); });
        forgone.decisions++;
        if (best > played) { forgone.missed++; forgone.blocks += best - played; }
      }
      var pa = / pair=(\d+)(\/played)?/.exec(l), th = / thrown=(\d+)/.exec(l), id = / ideas=(\d+)/.exec(l);
      if (pa) { several.pairOff += +pa[1]; if (pa[2]) several.pairPlayed++; }
      if (th && +th[1] > 0) { several.thrownLines++; several.thrown += +th[1]; if (+th[1] >= 2) several.thrown2++; }
      if (id) { several.ideasN++; several.ideas += +id[1]; if (+id[1] >= 2) several.ideas2++; }
      var rf = / refill=(-?\d+)\/(\d+)\/(\d+)(\/w(\d+))?/.exec(l);
      if (rf) {
        var ra = +rf[1]; rule.refill = (rule.refill || 0) + 1;
        if (rf[4]) { rule.refillTimed = (rule.refillTimed || 0) + 1; rule.refillWait = (rule.refillWait || 0) + +rf[5]; }
        var sh = / refill=\S*\/s(\d+)/.exec(l);
        if (sh) { rule.shut = rule.shut || {}; ['prevented', 'held', 'topped', 'garbage falling', 'rise locked', 'panels moving', 'shake'].forEach(function (nm, b) { if (+sh[1] & (1 << b)) rule.shut[nm] = (rule.shut[nm] || 0) + 1; }); }
        if (ra === -1) rule.refillCasc = (rule.refillCasc || 0) + 1; else if (ra === -2) rule.refillLocked = (rule.refillLocked || 0) + 1; else if (+rf[2] > 0) rule.refillReady = (rule.refillReady || 0) + 1; else if (+rf[3] > 0) rule.refillShort = (rule.refillShort || 0) + 1; else rule.refillNone = (rule.refillNone || 0) + 1;
      }
      var o = / own=(\d+)\/(\d+)/.exec(l);
      if (o) {
        cutShort.boards++;
        if (+o[2] < +o[1]) {
          var lv = / live=(\d+)\//.exec(l), nl = lv ? +lv[1] : 0, kp = / ownKept=(\d+)/.exec(l);
          cutShort.cut++;
          if (kp ? +kp[1] > 0 : nl >= 2) cutShort.cutKept++; else if (nl > 0) cutShort.cutAll++; else cutShort.cutNone++;
        }
      }
    });
    lines.forEach(function (l) {
      var d = /^GAMBITD \d+ (.*?) play=/.exec(l);
      if (!d) return;
      if (/ switched=1/.test(l) && was && was !== d[1]) { var k = was + ' -> ' + d[1]; turns[k] = (turns[k] || 0) + 1; nturns++; }
      if (one === null) one = d[1]; else if (one !== d[1]) switched = true;
      was = d[1];
    });
    if (m[2] === 'lost' && was) lostIn[was] = (lostIn[was] || 0) + 1;
    var over2 = lines.filter(function (l) { return l.indexOf('match over: ') >= 0; }).pop();
    if (over2) {
      var o = JSON.parse(over2.slice(over2.indexOf('match over: ') + 12));
      budget.late += o.late || 0; budget.lateWorst = Math.max(budget.lateWorst, o.late || 0); budget.pastFrame += o.pastFrame || 0;
      budget.diverged += o.diverged || 0; if (o.diverged) budget.divergedGames++;
      budget.behind += o.behind || 0; if (o.behind) budget.behindGames++; budget.behindWorst = Math.max(budget.behindWorst, o.behindWorst || 0);
      budget.starved += o.starved || 0; budget.inHand += o.inHand || 0; budget.guarded += o.guarded || 0; budget.refused += o.refused || 0;
      winHeld.checked += o.winChecked || 0; winHeld.short += o.winShort || 0; winHeld.worst = Math.max(winHeld.worst, o.winShortWorst || 0);
      putBack += o.putBack || 0; if (o.putBack) lines.forEach(function (l) { if (l.indexOf('PUTBACK ') === 0) putBackAt.push(g + ' ' + l.slice(8, 8 + 140)); }); putBackShown += o.putBackShown || 0; reaskShown += o.reaskShown || 0; if (o.putBackShown) lines.forEach(function (l) { if (l.indexOf('PUTBACKSHOWN ') === 0) putBackShownAt.push(g + ' ' + l.slice(13, 13 + 60)); }); idleQ[m[2]].frames += o.frames || 0; idleQ[m[2]].idle += o.idleQueued || 0;
      var a = o.attacks || {};
      ['combo', 'chain'].forEach(function (k) { Object.keys(a[k] || {}).forEach(function (z) { t[k][z] = (t[k][z] || 0) + a[k][z]; }); });
      if (one && !switched) aimOf(one, a);
      aggr.frames += o.frames || 0;
      Object.keys(moves).forEach(function (k) { moves[k] += (o.moves || {})[k] || 0; });
      Object.keys(o.noneHow || {}).forEach(function (k) { noneHow[k] = (noneHow[k] || 0) + o.noneHow[k]; });
      Object.keys(o.noneWhy || {}).forEach(function (k) { noneWhy[k] = (noneWhy[k] || 0) + o.noneWhy[k]; });
      if (o.material) { var mb = balance[m[2]]; mb.converted += o.material.converted || 0; mb.spent += o.material.spent || 0; mb.landed += o.material.landed || 0; mb.frames += o.frames || 0; mb.games++; }
      Object.keys(o.noneBy || {}).forEach(function (k) { noneBy[k] = (noneBy[k] || 0) + o.noneBy[k]; });
      // (THE WINDOW SPENT: the actions keyed, by the kind of line, in games survived and lost apart -- a minute's worth each)
      Object.keys(o.actsLost || {}).forEach(function (k) { actsLost[k] = (actsLost[k] || 0) + o.actsLost[k]; }); actsAll += o.actions || 0;
      if (o.actsBy) { var ab = actsBy[m[2]] || (actsBy[m[2]] = { frames: 0, by: {} }); ab.frames += o.frames || 0; Object.keys(o.actsBy).forEach(function (k) { ab.by[k] = (ab.by[k] || 0) + o.actsBy[k]; }); }
      Object.keys(a.combo || {}).forEach(function (z) { var g = PA.comboGarbage(+z); aggr.attacks += a.combo[z]; aggr.blocks += a.combo[z] * g.length; aggr.cells += a.combo[z] * g.reduce(function (s, w) { return s + w; }, 0); });
      Object.keys(a.chain || {}).forEach(function (z) { aggr.attacks += a.chain[z]; aggr.blocks += a.chain[z] * (+z - 1); aggr.cells += a.chain[z] * 6 * (+z - 1); });
      // (every chain link past two, by its cause: garbage's colours, a swap since the link before, or the stack alone)
      Object.keys(o.linkBy || {}).forEach(function (w) { Object.keys(o.linkBy[w]).forEach(function (z) { var m = links[w] || (links[w] = {}); m[z] = (m[z] || 0) + o.linkBy[w][z]; }); });
    }
  }
});
// (a test from the rules file: ">=8", "==5", "<=3")
function test(v, s) { var m = /^(>=|<=|==|>|<)(\d+)$/.exec(s); if (!m) return false; var n = +m[2];
  return m[1] === '>=' ? v >= n : m[1] === '<=' ? v <= n : m[1] === '==' ? v === n : m[1] === '>' ? v > n : v < n; }
// (an attack against an aim, as rules.c meets reads it: an aim naming a combo and no chain is one clear of that size)
function meetsAim(aim, combo, chain) {
  if (aim.combo && !aim.chain && chain > 1) return false;
  if (aim.combo && !test(combo, aim.combo)) return false;
  if (aim.chain && !test(chain, aim.chain)) return false;
  return !!(aim.combo || aim.chain);
}
// (A LIST'S FILL, as the decision before the attack read it -- decide.c fillList: the chains of three or more the enemy's room took, the
// longest logged as fill=N, down to three; fill=0, none took: a three-chain all the same, as decide.c aims; not logged: the list's other aims.
// Where the room takes three at most, any chain of three or more, as rank.c fillChain counts it -- the owner: the enemy full, fill
// extends its chains)
var lastFill = null;
function aimsNow(rule) {
  var l = rule.aims || [];
  // (a list that asks combos and no chain reads as the decision reads it -- decide.c read: its exact eight asks eight or more, its exact
  // four four or more, so a 7 or an 11 meets it)
  if (!l.some(function (x) { return x && x.chain; }))
    return l.map(function (x) { return x && (x.combo === '==8' || x.combo === '==4') ? Object.assign({}, x, { combo: '>=' + x.combo.slice(2) }) : x; });
  if (!l.some(function (x) { return x && x.chain === 'fill'; })) return l;
  if (lastFill !== null && lastFill <= 3) return [{ chain: '>=3' }];
  if (lastFill !== null) { var o = []; for (var n = Math.max(3, lastFill); n >= 3; n--) o.push({ chain: '==' + n }); return o; }
  return l.filter(function (x) { return !(x && x.chain === 'fill'); });
}
function aimOf(mode, a, into) {
  var rule = RULES.filter(function (r) { return r.name === mode; })[0];
  if (!rule) return;
  var list = aimsNow(rule);
  into = into || aims;
  var t = into[mode] || (into[mode] = { met: 0, all: 0, first: 0, head: JSON.stringify((rule.aims || [])[0] || {}) });
  var count = function (n, combo, chain) {
    t.all += n;
    if (list.some(function (x) { return typeof x === 'object' && meetsAim(x, combo, chain); })) t.met += n;
    if (list[0] && typeof list[0] === 'object' && meetsAim(list[0], combo, chain)) t.first += n;
  };
  Object.keys(a.combo || {}).forEach(function (z) { count(a.combo[z], +z, 1); });
  Object.keys(a.chain || {}).forEach(function (z) { count(a.chain[z], 0, +z); });
}
var all = 0, games = 0, fmt = function (o) { return Object.keys(o).sort(function (a, b) { return a - b; }).map(function (z) { return z + 'x' + o[z]; }).join(', ') || '-'; };
Object.keys(modes).sort().forEach(function (k) {
  var t = modes[k];
  all += t.survived; games += t.games;
  console.log(k + ': survived ' + t.survived + '/' + t.games + '; lost at ' + (t.lost.sort(function (a, b) { return a - b; }).join(', ') || '-') +
              (t.hung ? '; HUNG at ' + t.hung.join(', ') : '') + '; combos ' + fmt(t.combo) + '; chains ' + fmt(t.chain) +
              (t.dec ? '; under garbage ' + Math.round(100 * t.under / t.dec) + '% of decisions, material there ' + (t.under ? (t.mat / t.under).toFixed(1) : '-') : '') +
              (t.breaks ? '; breaks by a chain ' + (t.chainBreaks || 0) + ' of ' + t.breaks + ' (' + Math.round(100 * (t.chainBreaks || 0) / t.breaks) + '%)' : '') +
              (t.gbPanels ? '; garbage a panel cleared breaks ' + (t.gbCells / t.gbPanels).toFixed(2) + ' (' + t.gbCells + ' cells for ' + t.gbPanels + ' panels)' : '') +
              (t.pop ? '; while a slab pops ' + t.pop + ' decisions, lineups offered ' + ((t.popLineups || 0) / t.pop).toFixed(2) + ' a decision, a lineup played ' +
                Math.round(100 * (t.popLineupPlayed || 0) / t.pop) + '%, a full row broken ' + Math.round(100 * (t.popFull || 0) / t.pop) + '%' : ''));
});
var hungAll = Object.keys(modes).reduce(function (n, k) { return n + (modes[k].hung || []).length; }, 0);
console.log('SURVIVED ' + all + '/' + games + (hungAll ? ' (' + hungAll + ' HUNG, stopped still playing)' : ''));
console.log('runners: ' + Object.keys(runners).sort(function (a, b) { return runners[b].games - runners[a].games; }).map(function (k) { return k + ' ' + runners[k].games + ' games, ' + runners[k].lost + ' lost'; }).join('; '));
// THE MEASURE (the owner: every run, whether it meets the mode's goal and the moves it wastes): the attacks in each mode that met its
// aims and its first, the decisions that passed the mode over, the swaps that came to nothing, the wasted threes a minute
Object.keys(aimsIn).sort().forEach(function (k) { var t = aimsIn[k];
  console.log('the measure, ' + k + ': ' + t.met + ' of ' + t.all + ' attacks met its aims' + (t.all ? ' (' + Math.round(100 * t.met / t.all) + '%)' : '') + ', its first ' + t.head + ' ' + t.first + (t.all ? ' (' + Math.round(100 * t.first / t.all) + '%)' : '')); });
Object.keys(sentIn).sort().forEach(function (k) { var m = sentIn[k];
  var ks = Object.keys(m.k).sort(function (a, b) { return m.k[b].n - m.k[a].n; });
  console.log('the garbage sent, ' + k + ': ' + m.n + ' attacks, ' + m.rows + ' rows -- ' + ks.map(function (z) { var e = m.k[z];
    return z + ' x' + e.n + ' (' + Math.round(100 * e.n / m.n) + '%, ' + e.rows + ' rows, ' + (e.asked === e.n ? 'asked' : e.asked ? e.asked + ' asked' : 'extra') + ')'; }).join(', ')); });
Object.keys(switchAim).sort().forEach(function (k) { var w = switchAim[k], f = w.first.slice().sort(function (a, b) { return a - b; }), pc = function (m, n) { return n ? Math.round(100 * m / n) + '%' : '-'; };
  console.log('the switch, ' + k + ': its aim met by ' + pc(w.earlyMet, w.early) + ' of the ' + w.early + ' attacks in the 300 frames after a switch into it, ' + pc(w.lateMet, w.late) + ' of the ' + w.late + ' after; its first attack on aim ' +
    (f.length ? f[f.length >> 1] + ' frames after the switch (median of ' + f.length + ')' : 'none') ); });
Object.keys(wrongIn).sort().forEach(function (k) { var w = wrongIn[k], t = aimsIn[k] || { all: 0 }, top = function (o) { return Object.keys(o).sort(function (a, b) { return o[b] - o[a]; }).map(function (z) { return z + ' x' + o[z]; }).join(', '); };
  console.log('the wrong attacks, ' + k + ': ' + w.n + ' of ' + t.all + (t.all ? ' (' + Math.round(100 * w.n / t.all) + '%)' : '') + ' -- ' + top(w.what) + '; made by ' + top(w.by));
  console.log('the extra, ' + k + ': ' + w.n + ' of ' + t.all + (t.all ? ' (' + Math.round(100 * w.n / t.all) + '%)' : '') + ' (target 0%) -- of them ' + (w.garbage || 0) + ' the garbage made falling on its own, ' + (w.chainStart || 0) + ' a combo that set off a chain sent after it'); });
{ var nmv0 = moves.clear + moves.setup + moves.break + moves.none + moves.open;
  console.log('the measure, waste: the mode passed over in ' + goalMiss.n + ' of ' + goalMiss.dec + ' decisions; ' + (nmv0 ? Math.round(100 * moves.none / nmv0) : '-') + '% of ' + nmv0 +
              ' swaps came to nothing; ' + (moves.wasted + moves.saved + moves.unused) + ' wasted threes' + (aggr.frames ? ' (' + ((moves.wasted + moves.saved + moves.unused) * 3600 / aggr.frames).toFixed(2) + ' a minute)' : '') + (moves.saved ? ', ' + moves.saved + ' of them the board\'s save' : '') + (moves.unused ? ', ' + moves.unused + ' a payoff came after that did not use' : '') + (moves.wastedOpen ? ' and ' + moves.wastedOpen + ' still waiting for their line when the game ended' : '') + '; ' + moves.threeBroke + ' threes that broke garbage' + (aggr.frames ? ' (' + (moves.threeBroke * 3600 / aggr.frames).toFixed(2) + ' a minute)' : '') +
              '; ' + dips.n + ' walks down and back for one swap (' + dips.none + ' of them for nothing), ' + dips.up + ' up and back (' + dips.upNone + ' for nothing)');
  if (purp.lines) console.log('the measure, swaps that do nothing: ' + purp.none + ' of ' + purp.swaps + ' swaps of ' + purp.lines + ' lines played (' + (100 * purp.none / purp.swaps).toFixed(1) + '%, target 0) -- each judged without it, nothing lost; the swap pressed now ' + purp.firstNone + ' of ' + purp.asked);
  if (lostOwn.lines) console.log('the measure, input spent for nothing: ' + lostOwn.own + ' of ' + actsAll + ' actions (' + (actsAll ? (100 * lostOwn.own / actsAll).toFixed(1) : '-') + '%, target under 10%) on ' + lostOwn.lines + ' lines not played out, their own -- ' + (lostOwn.acts - lostOwn.own) + ' more taken over from the lines they carried on; ' + lostOwn.neverOwn + ' on ' + lostOwn.never + ' lines no swap of which was pressed; by what ended them: ' +
              Object.keys(lostOwn.by).sort(function (a, b) { return lostOwn.by[b] - lostOwn.by[a]; }).slice(0, 6).map(function (k) { return k + ' ' + lostOwn.by[k]; }).join(', '));
  if (idleM.wins) console.log('the measure, never idle: ' + (100 * (idleM.wins - idleM.keyed) / idleM.wins).toFixed(1) + '% of ' + idleM.wins + ' half-seconds in play with no key pressed (target 5%), over ' + idleM.games + ' games');
  if (readyM.landed) { var fr = readyM.frames.slice().sort(function (x, y) { return x - y; });
    console.log('the measure, each block broken, how soon: of ' + readyM.landed + ' blocks landed, the next swap that broke garbage came after a median ' + (fr.length ? fr[fr.length >> 1] : '-') + ' frames (90% within ' + (fr.length ? fr[Math.floor(fr.length * 0.9)] : '-') + '), ' + Math.round(100 * readyM.soon / readyM.landed) + '% within 60, ' + (readyM.broke ? (readyM.acts / readyM.broke).toFixed(1) : '-') + ' actions pressed on the way'); }
  if (costM.breaks) console.log('the measure, the actions a break costs: ' + costM.breaks + ' breaks, ' + (costM.acts / costM.breaks).toFixed(1) + ' actions pressed from one to the next, ' + Math.round(100 * costM.cheap / costM.breaks) + '% in 10 or fewer (the window: 76 in 600 frames)');
  if (stackM.n) console.log('the measure, the stack: bumpiness ' + (stackM.bump / stackM.n).toFixed(2) + ', tallest less shortest ' + (stackM.even / stackM.n).toFixed(2) + ', zip ' + (stackM.zip / stackM.n).toFixed(2) + ' (a swap apart less touching) a decision over ' + stackM.n + '; under garbage (' + stackM.under + ') bumpiness ' + (stackM.under ? (stackM.bumpU / stackM.under).toFixed(2) : '-') + ', zip ' + (stackM.under ? (stackM.zipU / stackM.under).toFixed(2) : '-') + ', with none ' + (stackM.n - stackM.under ? ((stackM.bump - stackM.bumpU) / (stackM.n - stackM.under)).toFixed(2) : '-') + ', zip ' + (stackM.n - stackM.under ? ((stackM.zip - stackM.zipU) / (stackM.n - stackM.under)).toFixed(2) : '-') + '; calm -- nothing falling, no garbage on it or on its way -- (' + stackM.calm + ') bumpiness ' + (stackM.calm ? (stackM.bumpC / stackM.calm).toFixed(2) : '-') + ', zip ' + (stackM.calm ? (stackM.zipC / stackM.calm).toFixed(2) : '-'));
  if (overG.all) console.log('the measure, organised: ' + overG.n + ' of ' + overG.all + ' swaps over unbroken garbage (' + Math.round(100 * overG.n / overG.all) + '%), ' + overG.none + ' of them came to nothing (' + (overG.n ? Math.round(100 * overG.none / overG.n) : 0) + '%); ' +
              (overG.useful ? (overG.acts / overG.useful).toFixed(1) : '-') + ' actions pressed a swap that came to something');
  var top = function (o) { return Object.keys(o).sort(function (a, b) { return o[b] - o[a]; }).slice(0, 8).map(function (k) { return k + ' x' + o[k]; }).join(', '); };
  // (the mode passed over, by the order's key that did it: answer.c goalMiss -- the first entry; outMiss -- a break the mode asks, an
  // attack it does not ask played over it)
  console.log('the mode passed over, by key: the first entry ' + goalMiss.n + (goalMiss.n ? ' (' + top(goalMiss.keys) + ')' : '') + '; a break the mode asks under an attack it does not ' + outMiss.n + (outMiss.n ? ' (' + top(outMiss.keys) + ')' : ''));
  // (answer.c brkOver: under garbage, a line breaking nothing played over a break lost no sooner, by the key that did it)
  var top10 = function (o) { var ks = Object.keys(o), n = 0; ks.forEach(function (k) { n += o[k]; }); return n + (n ? ' (' + ks.sort(function (a, b) { return o[b] - o[a]; }).slice(0, 10).map(function (k) { return k + ' x' + o[k]; }).join(', ') + ')' : ''); };
  console.log('why not, of ' + whyNot.dec + ' decisions (answer.c opts :k, key:played>passed over): a line living later passed over ' + top10(whyNot.life) + '; breaking more ' + top10(whyNot.brk) +
              '; in the last 600 frames of the games lost, living later ' + top10(whyNot.lateLife) + '; breaking more ' + top10(whyNot.lateBrk) + '; ' + whyNot.unsettled + ' pairs the order does not settle (k?)');
  console.log('a break passed over, by key: ' + brkOver.n + (brkOver.n ? ' (' + top(brkOver.keys) + ')' : '')); }
if (carrySkip.n) { var CS = { 0: 'handed on', 2: 'it waits', 3: 'nothing of it left', 4: 'a tier past the set-ups breaking nothing', 5: 'no panel to anchor it' };
  console.log('lines of two swaps or more played: ' + carrySkip.n + ', ' + Object.keys(carrySkip.by).sort().map(function (k) { return (CS[k] || k) + ' ' + carrySkip.by[k]; }).join(', '));
  var C16 = { 1: 'the decision before held', 2: 'it played a line that waits', 3: 'it played one swap', 4: 'it played a line past the set-ups breaking nothing', 5: 'its line had no panel to anchor it', 6: "a hold's break in reach not anchored", 7: 'the mode changed' };
  if (carrySkip.c16n) console.log('decisions that found no line in progress where one was being pressed: ' + carrySkip.c16n + ', let go because ' + Object.keys(carrySkip.c16).sort().map(function (k) { return (C16[k] || k) + ' ' + carrySkip.c16[k]; }).join(', ')); }
// (HELD UNJUDGED: a decision whose lines the clock stopped the judge on, every one -- cands= `-jN` -- and the hold played for want of
// a look at them; decide.c judges them again to the move's frame, rescued=1)
(function () {
  var n = 0, held = 0, rescued = 0;
  fs.readdirSync(DIR).forEach(function (g) {
    var lf = path.join(DIR, g, 'survivor.log'); if (!fs.existsSync(lf)) return;
    fs.readFileSync(lf, 'utf8').split('\n').forEach(function (l) {
      if (l.indexOf('GAMBITD ') !== 0) return; n++;
      if (/ rescued=1/.test(l)) rescued++;
      if (/ opts=hold:[^, ]*( |$)/.test(l) && /-j\d/.test(l)) held++;
    });
  });
  if (n) console.log('held unjudged: ' + held + ' of ' + n + ' decisions played the hold with every line unjudged in time; ' + rescued + ' judged again to the move\'s frame');
})();
// (THE OPENER'S HANDOVER, a run with `then` -- gambit-24.yml: each game from its start to the top-out, where the opener gives way to the
// mode the run named; the garbage there broken -- the first decision after with none on the board -- then HANDOVER_HOLD frames more in
// that mode. Passed: alive at the end of that; a loss after it is the new mode's, not the opener's. Never switched: the game ran out first)
var HANDOVER_HOLD = 900;
// (the handover is a 90 s game, the measure's own: a board whose garbage is never all gone -- large_garbage's -- is the mode's past it)
var HANDOVER_CAP = 5400;
(function () {
  var by = {}, n = 0, passed = 0, fails = [];
  fs.readdirSync(DIR).sort().forEach(function (g) {
    var rf = path.join(DIR, g, 'results.txt'), lf = path.join(DIR, g, 'survivor.log');
    if (!fs.existsSync(rf) || !fs.existsSync(lf)) return;
    var r = /(\w+) training (lost|survived) frames=(\d+)/.exec(fs.readFileSync(rf, 'utf8')); if (!r) return;
    var ds = fs.readFileSync(lf, 'utf8').split('\n').filter(function (l) { return l.indexOf('GAMBITD ') === 0; }).map(function (l) {
      var f = /^GAMBITD (\d+) (.*?) play=/.exec(l) || [0, 0, '']; return { at: +f[1], mode: f[2], under: / under=1 /.test(l) }; });
    if (!ds.length || ds[0].mode !== 'opener') return;
    var hi = -1; for (var i = 0; i < ds.length && hi < 0; i++) if (ds[i].mode !== 'opener') hi = i;
    var lostAt = r[2] === 'lost' ? +r[3] : null, to = hi >= 0 ? ds[hi].mode : 'never switched', o = by[to] || (by[to] = { n: 0, passed: 0, lost: [] });
    var bi = -1; for (var j = Math.max(hi, 0); hi >= 0 && j < ds.length && bi < 0; j++) if (!ds[j].under) bi = j;
    var end = bi >= 0 ? ds[bi].at + HANDOVER_HOLD : null, ok;
    if (hi < 0) ok = lostAt === null;
    else ok = lostAt === null || (end !== null && lostAt >= end) || lostAt >= HANDOVER_CAP;
    n++; o.n++; if (ok) { passed++; o.passed++; } else {
      var why = hi < 0 ? 'lost in the opener' : bi < 0 ? 'lost before the garbage was broken' : 'lost within ' + HANDOVER_HOLD + ' of the break';
      o.lost.push(lostAt); fails.push(g + ' at ' + lostAt + ': ' + why + (hi >= 0 ? ' (switched at ' + ds[hi].at + (bi >= 0 ? ', broken at ' + ds[bi].at : '') + ')' : ''));
    }
  });
  if (!n || Object.keys(by).every(function (k) { return k === 'never switched'; }) && !process.env.GC_HANDOVER) return;
  console.log('HANDOVER ' + passed + '/' + n + ' (the opener to the top-out, its garbage broken, then ' + HANDOVER_HOLD + ' frames in the mode after)');
  Object.keys(by).sort().forEach(function (k) { var o = by[k]; console.log('  to ' + k + ': ' + o.passed + '/' + o.n + (o.lost.length ? '; lost at ' + o.lost.join(', ') : '')); });
  fails.forEach(function (f) { console.log('  failed ' + f); });
})();
// (WHY EACH GAME WAS LOST: causeOf, a tag a loss, the first that holds; the losses counted by tag, then each loss with its numbers)
{ var tags = Object.keys(causes.by).sort(function (a, b) { return causes.by[b] - causes.by[a]; });
  console.log('losses by the piece that failed: ' + (tags.map(function (k) { return k + ' x' + causes.by[k]; }).join(', ') || '-') +
              ' (with ledgers logged, solvency-WHY: the last decision whose line played was solvent, and what came next -- order: a solvent line passed over; demand: a block shown made every line short; window; search: none solvent offered. Without: from the last line that broke garbage to the end, by the judge categories -- order: a better category passed over, 3 times or a quarter of the decisions; press: a line better than buys time offered, not the cause above; window: no break found, the input ' +
              'window at 5 or fewer through most of it; reach: no break found, the search cut by the clock in most of it; board: no break found, ' +
              'the search done, none within its depth on the boards the lines left)');
  causes.list.forEach(function (c) { console.log('  lost ' + c.game + ' at ' + c.at + ': ' + c.tag + ' -- ' + c.why); }); }
Object.keys(aims).sort().forEach(function (k) { var t = aims[k]; console.log('aim, ' + k + ': ' + t.met + ' of ' + t.all + ' attacks met it' + (t.all ? ' (' + Math.round(100 * t.met / t.all) + '%)' : '') +
  '; its first aim ' + t.head + ': ' + t.first + (t.all ? ' (' + (100 * t.first / t.all).toFixed(1) + '%)' : '')); });
if (nturns) {
  console.log('switches: ' + nturns + ' in all, ' + Object.keys(turns).length + ' directions -- ' + Object.keys(turns).sort().map(function (k) { return k + ' x' + turns[k]; }).join(', '));
  console.log('lost while playing: ' + (Object.keys(lostIn).sort().map(function (k) { return k + ' x' + lostIn[k]; }).join(', ') || '-'));
}
if (rule.mLines) console.log("the mode's list: of " + rule.mLines + ' lines begun that meet it, ' + (rule.mFirst || 0) + ' its first entry, ' + (rule.mFall || 0) +
  ' a fallback -- ' + (rule.mFree || 0) + ' of them unforced: no chain going, and a line offered with no fallback left the next decision a break\'s time and was lost no sooner');
if (rule.p0n) console.log("the planner and the first entry: of " + rule.p0n + ' decisions planned, ' + (rule.p0f || 0) + ' found a line that meets it; of those that began a line, ' +
  (rule.p0p || 0) + ' of ' + (rule.p0b || 0) + ' began it; the nearest line, by the first entry\'s percent: ' + JSON.stringify(rule.p0near || {}));
if (rule.n) console.log('the one rule: of ' + rule.n + ' lines played that met a part of it, ' + Math.round(100 * (rule.e || 0) / rule.n) + '% an entry of the list, ' + Math.round(100 * (rule.t || 0) / rule.n) + '% a three that breaks, ' + Math.round(100 * (rule.l || 0) / rule.n) + '% a last resort');
if (rule.preKept) console.log('boards searched once: ' + rule.preHit + ' readiness checks answered by a board this decision had searched already (or a worker), of ' + rule.preKept + ' boards kept');
if (sooner.dec) console.log('the order not one order: ' + beaten.n + ' of ' + sooner.dec + ' decisions played a line beaten head to head by one ranked under it (answer.c beaten=) -- ' + (Object.keys(beaten.by).sort(function (a, b) { return beaten.by[b] - beaten.by[a]; }).map(function (k) { return 'rule ' + k + ' x' + beaten.by[k]; }).join(', ') || '-'));
if (sooner.dec) console.log('played a line lost sooner than one offered: ' + sooner.n + ' of ' + sooner.dec + ' decisions, by the rule of the order that put it first (rank.c compareJudged) -- ' + (Object.keys(sooner.by).sort(function (a, b) { return sooner.by[b] - sooner.by[a]; }).map(function (k) { return 'rule ' + k + ' x' + sooner.by[k]; }).join(', ') || '-'));
if (matLoss.frames.some(Boolean)) { var mlAll = matLoss.frames.reduce(function (x, y) { return x + y; }, 0);
  console.log('the panels under the garbage, and the loss: of the frames under garbage, ' + matLoss.frames.map(function (f, b) {
    return (b ? MAT_BANDS[b - 1] : 0) + (b < MAT_BANDS.length ? '-' + (MAT_BANDS[b] - 1) : '+') + ' panels ' + Math.round(100 * f / mlAll) + '% (' +
           (f ? (100 * matLoss.near[b] / f).toFixed(2) : '-') + '% of them within ' + NEAR_LOSS + ' frames of the loss)'; }).join(', ') +
    '; below the floor in ' + matLoss.below + ' decisions, topped in ' + matLoss.topped + (matLoss.below ? ' (' + Math.round(100 * matLoss.topped / matLoss.below) + '%)' : '') +
    ' -- a topped board takes no raise; the floor\'s raise asked ' + matLoss.asked + ', taken ' + matLoss.taken); }
if (firstMin.games) console.log('the first minute: ' + firstMin.lost + ' of ' + firstMin.games + ' garbage games lost before ' + FIRST_MINUTE + '; the input window at frames 700-799 ' +
  (firstMin.winN ? (firstMin.win / firstMin.winN).toFixed(1) + ' actions (at 5 or fewer in ' + firstMin.low + ' of ' + firstMin.winN + ' games)' : '-') +
  '; the first break begun ' + AHEAD_LEAD + ' frames or more ahead of the landing beside a hold ready for it: over a break\'s walk in ' + firstMin.dear + ' games (' + firstMin.dearLost +
  ' lost in the first minute), within it in ' + firstMin.cheap + ' (' + firstMin.cheapLost + ' lost); taken out as a break pressed ahead (aheadDear=): ' + firstMin.cuts + ' lines in ' + firstMin.cutGames + ' games');
Object.keys(held).sort().forEach(function (k) { var h = held[k], all = h.survived.n + h.lost.n, got = h.survived.held + h.lost.held; if (!all) return;
  console.log('the next break held, ' + k + ': ' + got + ' of ' + all + ' landings (' + Math.round(100 * got / all) + '%); games survived ' + h.survived.held + ' of ' + h.survived.n + ', lost ' + h.lost.held + ' of ' + h.lost.n +
    (h.rnDec ? '; ready for the next block, asked of each line where none lives (' + h.rnDec + ' decisions under garbage): ' + h.rn[0] + ' a break, ' + h.rn[1] + ' none, ' + h.rn[2] + ' not answered' : ''));
  var pc = function (a, b) { return b ? Math.round(100 * a / b) + '%' : '-'; };
  if (h.tw) console.log('towered (the tallest column of panels ' + TOWER_ROWS + ' rows or more over the lowest), ' + k + ': decisions under garbage -- games survived ' + pc(h.tw.survived[1], h.tw.survived[0]) + ' of ' + h.tw.survived[0] + ', lost ' + pc(h.tw.lost[1], h.tw.lost[0]) + ' of ' + h.tw.lost[0] +
    '; landings -- games survived ' + pc(h.survived.tw || 0, h.survived.twN || 0) + ' of ' + (h.survived.twN || 0) + ', lost ' + pc(h.lost.tw || 0, h.lost.twN || 0) + ' of ' + (h.lost.twN || 0));
  if (h.survived.ewN || h.lost.ewN) console.log('an edge ' + EDGE_ROWS + ' rows or more over the column beside it, ' + k + ', at landings -- games survived ' + pc(h.survived.ew || 0, h.survived.ewN || 0) + ' of ' + (h.survived.ewN || 0) + ', lost ' + pc(h.lost.ew || 0, h.lost.ewN || 0) + ' of ' + (h.lost.ewN || 0)); });
if (kept.n) console.log('a life kept: ' + kept.held + ' of ' + kept.n + ' lines that lived, nothing new told, lived on at the next decision (' + Math.round(100 * kept.held / kept.n) + '%)');
if (rule.rdyAsked) console.log('kept plan: ' + rule.rdyHit + ' of ' + rule.rdyAsked + ' readiness checks answered by a break already found (' + Math.round(100 * rule.rdyHit / rule.rdyAsked) + '%)');
if (rule.keptOff || rule.routeOff || rule.wayOff) console.log('intentions: ' + (rule.keptOff || 0) + ' kept lines offered again, ' + (rule.keptPlayed || 0) + ' played; routes: ' + (rule.routeOff || 0) + ' judged, ' + (rule.routePlayed || 0) + ' played; on the way: ' + (rule.wayOff || 0) + ' offered, ' + (rule.wayPlayed || 0) + ' played');
if (rule.refill) console.log('the floor\'s raise: asked in ' + rule.refill + ' decisions -- ' + (rule.refillReady || 0) + ' raised to a break ready once everything lands, ' + (rule.refillShort || 0) + ' raised on a board too short to break, ' + (rule.refillNone || 0) + ' with no row the board lives through, ' + (rule.refillCasc || 0) + ' where the stack took no raise within 120 frames, ' + (rule.refillLocked || 0) + ' with nothing to raise once it did; ' + (rule.refillTimed || 0) + ' put off to the frame the stack took it (' + (rule.refillTimed ? (rule.refillWait / rule.refillTimed).toFixed(0) : '-') + ' frames on average)' + (rule.shut ? '; shut every frame by: ' + Object.keys(rule.shut).map(function (k) { return k + ' ' + rule.shut[k]; }).join(', ') : ''));
if (aggr.frames) console.log('aggression: ' + (aggr.blocks * 3600 / aggr.frames).toFixed(1) + ' blocks thrown a minute (' + (aggr.attacks * 3600 / aggr.frames).toFixed(1) + ' attacks, ' + Math.round(aggr.cells * 3600 / aggr.frames) + ' garbage cells a minute; ' + Math.round(aggr.frames / 3600) + ' minutes)');
if (forgone.decisions) console.log('blocks left on the table: ' + forgone.missed + ' of ' + forgone.decisions + ' decisions offered a line that lives and throws more than the one played (' + forgone.blocks + ' blocks)');
var most = function (o) { return Object.keys(o).sort(function (a, b) { return o[b] - o[a]; }).map(function (k) { return k + ' ' + o[k]; }).join(', '); };
['survived', 'lost'].forEach(function (k) { var b = balance[k]; if (b.frames) console.log('the board\'s material, games ' + k + ' (' + b.games + '): ' + (b.landed * 3600 / b.frames).toFixed(0) + ' garbage cells landed a minute, ' + (b.converted * 3600 / b.frames).toFixed(0) + ' turned to panels, ' + (b.spent * 3600 / b.frames).toFixed(0) + ' panels cleared, ' + ((b.converted - b.spent) * 3600 / b.frames).toFixed(0) + ' net'); });
var mid = function (a) { a = a.slice().sort(function (x, y) { return x - y; }); return a.length ? a[Math.floor(a.length / 2)] + ' (90% under ' + a[Math.min(a.length - 1, Math.floor(0.9 * a.length))] + ')' : '-'; };
if (Object.keys(frontS).length) console.log('the frontiers carried on (search/frontier.c): ' + Object.keys(frontS).map(function (k) { var o = frontS[k]; return k + ' ' + o.in + ' of ' + o.held + ' lines carried in (carried through: ' + o.g + ' the garbage changed, ' + o.a + ' the anchor gone; let go whole: ' + o.k + ' its key)'; }).join('; ') + '; the survival search played ' + svSeed[0] + ' of ' + svSeed[1] + ' carried lines again; carried by their panels where their cells would have been let go: break ' + frontId[0] + ', plan ' + frontId[1] + ', survive ' + frontId[3] + '; readiness checks out of time ' + rdyBeam[1] + ' kept their frontier, ' + rdyBeam[0] + ' grew one on');
if (landedN.some(function (v) { return v; })) console.log('the break on the board to come (search/ready.c landedBreak): asked ' + landedN.reduce(function (a, b) { return a + b; }, 0) + ' times -- ' + landedN[0] + ' found, ' + landedN[2] + ' the board lost before it lands, ' + landedN[3] + ' no garbage on it then, ' + landedN[4] + ' none found in its time, ' + landedN[5] + ' below the stack as it is now' + (landedD.length ? '; its beam ' + mid(landedD) + ' deep, ' + landedR + ' of ' + landedI + ' carried lines played again' : ''));
if (beamDepth.best.length) console.log('the touch beam under garbage with no break found (' + beamDepth.best.length + ' decisions): its best line ' + mid(beamDepth.best) + ' swaps, the deepest it carries on ' + mid(beamDepth.deep) + '; of ' + beamDepth.resIn + ' lines carried on to them, ' + beamDepth.resPlayed + ' played again whole' +
  ' -- of ' + beamDepth.held + ' the decisions before kept: ' + beamDepth.gid + ' decisions dropped them all for the garbage dug at changed, ' + beamDepth.anchor + ' for the anchor panel gone; not played again whole: ' +
  beamDepth.why[0] + ' a swap not there, ' + beamDepth.why[1] + ' a pair put back, ' + beamDepth.why[2] + ' the board lost, ' + beamDepth.why[3] + ' outside the rules');
if (putDown.same + putDown.told) console.log('lines in progress put down with nothing new told: ' + putDown.same + ' of ' + (putDown.same + putDown.told) + ' (the garbage the same as the decision before\'s), by the order\'s key ' + most(putDown.sameBy) + '; the carried line judged lost on the frame it was judged when played ' + putDown.alike + ', on another ' + putDown.moved + (putDown.by.length ? ' (by ' + mid(putDown.by) + ' frames)' : ''));
if (Object.keys(carryByKey).length) console.log('lines in progress put down for another: by the order\'s key (k1 survival, k2 own chain, k3 the list, k4 within an entry, k5 thrown, k6 later loss, k7 fewer actions, k8 kind, k9 nearer; f the order\'s filter) ' + most(carryByKey) + '; by what was played over it ' + most(carryByPlay));
if (Object.keys(carryWhy).length) console.log('lines in progress not carried on: ' + Object.keys(carryWhy).map(function (k) { return carryWhy[k] + ' ' + (CARRY_WHY[k] || 'code ' + k); }).join(', '));
if (allow.n) console.log('the input allowance: of ' + allow.n + ' decisions, ' + allow.at.map(function (v) { return Math.round(100 * v / allow.n) + '%'; }).join(' / ') +
  ' made with 0-5 / 6-20 / 21-40 / over 40 actions left of the limit; lines in progress dropped at a step no longer there ' + allow.drop2 + ', ' + allow.drop2cut0 + ' at its next swap (' + allow.why.a + ' its walk over the allowance, ' + allow.why.n + ' no swap there, ' + allow.why.w + ' its walk not begun within a reaction)');
if (allow.cut[0] + allow.cut[1] + allow.cut[2]) console.log('lines the judge cut: ' + allow.cut[0] + ' a first walk over the allowance, ' + allow.cut[1] + ' no swap there, ' + allow.cut[2] +
  ' a walk not begun within a reaction; of the break search\'s own: ' + allow.cutBr.join(' / '));
if (walk.n) console.log('walk: ' + (walk.cells / walk.n).toFixed(1) + ' cells from one swap to the next, ' + Math.round(100 * walk.far / walk.n) + '% of ' + walk.n + ' jumps 6 or more');
var pct = function (a, q) { if (!a.length) return '-'; var s = a.slice().sort(function (x, y) { return x - y; }); return String(Math.round(s[Math.min(s.length - 1, Math.floor(q * s.length))])); };
if (think.wall.length) console.log('think: a decision ' + pct(think.wall, 0.5) + ' ms (90% under ' + pct(think.wall, 0.9) + '); the break search ' + pct(think.brUnder, 0.5) + ' ms under garbage (90% under ' + pct(think.brUnder, 0.9) + '), ' + pct(think.br, 0.5) + ' otherwise');
console.log('the board\'s own chain: ' + cutShort.boards + ' decisions while it made one, ' + cutShort.cut + ' cut it short -- ' + cutShort.cutKept +
            ' while a line that lives kept it (the plan\'s 0), ' + cutShort.cutAll + ' while every line that lives cut it, ' + cutShort.cutNone + ' while none lived (lost latest)');
var nmv = moves.clear + moves.setup + moves.break + moves.none + moves.open, share = function (v) { return nmv ? Math.round(100 * v / nmv) + '%' : '-'; };
if (nmv) console.log('every move on the way: the cursor walked ' + (aggr.frames ? (moves.cells * 3600 / aggr.frames).toFixed(0) : '-') + ' cells a minute; of ' + nmv +
                     ' swaps pressed ' + share(moves.clear) + ' cleared, ' + share(moves.setup) + ' set a clear up, ' + share(moves.break) + ' broke garbage, ' +
                     share(moves.none) + ' came to nothing (' + share(moves.open) + ' still open when the game ended)');
Object.keys(actsBy).sort().forEach(function (w) { var ab = actsBy[w], min = ab.frames / 3600; if (!min) return; var tot = 0; Object.keys(ab.by).forEach(function (k) { tot += ab.by[k]; });
  console.log('the window spent, games ' + w + ': ' + Math.round(tot / min) + ' actions a minute -- ' + Object.keys(ab.by).sort(function (a, b) { return ab.by[b] - ab.by[a]; }).map(function (k) { return k + ' ' + Math.round(ab.by[k] / min); }).join(', ')); });
if (moves.none) console.log('moves wasted: ' + moves.none + ' swaps that came to nothing, by the line that pressed them: ' + Object.keys(noneBy).sort(function (a, b) { return noneBy[b] - noneBy[a]; }).map(function (k) { return k + ' ' + noneBy[k]; }).join(', ') +
                             '; by what became of their line: ' + (noneHow.dropped || 0) + ' of a line put down or dropped before its end, ' + (noneHow.on || 0) + ' its later swaps pressed, ' + (noneHow.last || 0) + ' of a line played out (carried on to its end, or its last swap)');
// (THE DROPPED, BY WHAT ENDED THEIR LINE: front.c lineEnds -- a number of 10 or more past the frame loop's own is the line of the order's
// key that put the line down, rank.c compareJudged)
var END_NAME = { 0: 'unknown', 1: 'carried on', 2: 'held over it', 3: 'not carried', 4: 'carry: anchor gone', 5: 'carry: step not there', 6: 'carry: no longer breaks',
  7: 'a raise', 16: 'none carried by the last answer', 17: 'carried another line', 18: 'carried: all pressed', 19: 'carried: no judgement', 200: 'carried: judged out, a swap back', 201: 'carried: judged out, off the list', 202: 'carried: judged out, late', 203: 'carried: judged out, the floor', 204: 'carried: judged out, readiness', 205: 'carried: judged out, breaks no more', 206: 'carried: judged out, cuts its chain', 207: 'carried: judged out, a wasted three', 208: 'carried: judged out, not judged', 209: 'carried: judged out, a 2x', 20: 'carried: a wasted three', 24: 'carried: a 2x not taken to three', 21: 'no list', 23: 'carried: begun in another mode', 25: 'carried: the window cut', 26: 'carried: banned amid a chain', 27: 'carried: spends the panels', 28: 'carried: past the reach', 29: 'carried: swaps the last back', 30: 'carried: a stall under garbage', 31: 'carried: overspends', 36: 'carried: drains the window', 37: 'carried: the landing\'s reserve', 38: 'carried: breaks no more, offered as any line', 10: 'loop: another mode', 11: 'loop: no board predicted', 12: 'loop: no keys', 13: 'loop: keys do not fit', 14: 'loop: walk over the allowance', 15: 'loop: a board not foreseen cleared its keys' };
if (Object.keys(actsLost).length) { var lostN = 0; Object.keys(actsLost).forEach(function (k) { lostN += actsLost[k]; });
  console.log('the window spent on lines not played out: ' + lostN + ' of ' + actsAll + ' actions (' + (actsAll ? (100 * lostN / actsAll).toFixed(1) : '-') + '%), by what ended them: ' +
    Object.keys(actsLost).sort(function (a, b) { return actsLost[b] - actsLost[a]; }).map(function (k) { return (END_NAME[k] || 'put down by rank.c:' + k) + ' ' + actsLost[k]; }).join(', ')); }
if (Object.keys(noneWhy).length) console.log('moves wasted, the dropped by what ended their line: ' + Object.keys(noneWhy).sort(function (a, b) { return noneWhy[b] - noneWhy[a]; })
  .map(function (k) { return (END_NAME[k] || 'put down by rank.c:' + k) + ' ' + noneWhy[k]; }).join(', '));
console.log('plans that collapse: ' + collapse.n + ' of ' + collapse.followed + ' lines played whose predicted loss fell more than a break\'s time (150 frames) by the next decision (' + (collapse.followed ? (100 * collapse.n / collapse.followed).toFixed(1) : '0') + '%; ' + collapse.low + ' of ' + collapse.lowN + ' with the window at 10 or under); ' + collapse.nearLoss + ' in a lost game\'s last 300 frames, ' + collapse.lossesWith + ' of ' + collapse.losses + ' losses with one');
console.log('swaps straight back: ' + moves.swapBack + ' swaps of the same two panels at the same cell as the swap before, within 60 frames (front.c SWAP_BACK) -- the judge lets one through where its line clears or breaks on the board as it is then (rules.c swapBack); any other is the board put back, its swaps spent');
// (A WASTED THREE -- the owner: a three is no waste only where it truly sets something up. A clear of three that breaks no garbage and is no
// link of a chain is wasted unless its own line's payoff came after clearing a panel it dropped (front.c threeCells): a save,
// one followed by another line's payoff or by one that did not use it, and one followed by nothing are all wasted threes)
console.log('wasted threes: ' + (moves.wasted + moves.saved + moves.unused) + ' clears of three that broke no garbage, were no link of a chain and set nothing up, made by a swap' + (aggr.frames ? ' (' + ((moves.wasted + moves.saved + moves.unused) * 3600 / aggr.frames).toFixed(2) + ' a minute)' : '') + ' -- ' + moves.saved + ' of them the board\'s save, ' + moves.unused + ' followed by a break, chain or combo of four or more that was another line\'s or cleared no panel the three dropped (' + unusedLog.n + ' of them logged: ' + unusedLog.x + ' before a chain, ' + unusedLog.b + ' before a break; ' + unusedLog.none + ' dropped no panel), ' + moves.wasted + ' followed by nothing (front.c FOLLOW_FOR); ' + moves.through + ' set-ups, their own line\'s payoff cleared panels they dropped' + '; ' + moves.wastedOpen + ' more still waiting for their line when the game ended; ' + moves.wastedAlone + ' more the stack made alone; ' + moves.refusedWaste + ' swaps refused at the press for one (' + moves.refusedSpoil + ' of them spoiling the board\'s own chain; ' + moves.repaired + ' moved aside to a pair beside it that made none, front.c repairSwap); ' +  + moves.guardLet + ' let through at the press as a three its own line pays off -- its later swaps break garbage or make a chain (front.c planFollows)');
console.log('several ideas at once: ' + moves.together + ' clears begun while another was still clearing; lines firing two ideas ' + several.pairOff +
            ' offered, ' + several.pairPlayed + ' played; of ' + several.thrownLines + ' lines played that threw, ' + several.thrown2 + ' threw two blocks or more (' +
            several.thrown + ' blocks); the board a line left held ' + (several.ideasN ? (several.ideas / several.ideasN).toFixed(2) : '-') + ' ideas ready on average, two or more ' +
            several.ideas2 + ' of ' + several.ideasN + ' times');
if (Object.keys(links).length) console.log('chain links past two, by cause: ' + ['garbage', 'swap', 'alone'].map(function (w) { return w + ' ' + fmt(links[w] || {}); }).join('; '));
console.log('budgets: ' + budget.over + ' frames over the think budget, slowest frame ' + budget.worst + ' ms, ' + budget.dropped + ' keys dropped, ' +
            budget.late + ' late moves (at most ' + budget.lateWorst + ' in a game), ' + budget.pastFrame + ' answers taken past their frame (the work clock behind the wall: the game no longer its seed\'s alone), ' + budget.guarded + ' answers whose keys the input allowance refused, ' + budget.refused + ' with no keys to press them within a reaction, over ' + budget.games + ' games');
if (budget.decisions) console.log('decisions the clock cut: ' + budget.out + ' of ' + budget.decisions + ' (' + (100 * budget.out / budget.decisions).toFixed(1) + '%)');
// (lines the clock stopped the judge on, ranked lost on the frame it was judged alive to -- rank.c judgeCand, the log's lateDead=)
if (budget.decisions) console.log('lines judged late: ' + budget.lateLines + ' in ' + budget.lateDecisions + ' of ' + budget.decisions + ' decisions, ' + budget.lateBreaks + ' of them breaks by the search\'s word -- ranked lost where the clock stopped their judge');
// THE TRUTH: every board the frame loop predicted is the one the game made; one that is not is a plan made on a board that never was
// THE STATE CARRIED: every decision starts from the state the answer the frame loop last played left; a lost one started from another's
console.log('state: ' + carried.lost + ' decisions started from a state no answer played left (lost), ' + carried.resumed + ' resumed from the answer played, ' + carried.ideas + ' lines not pressed kept as ideas');
console.log('one order: ' + beaten.n + ' of ' + sooner.dec + ' decisions played a line beaten head to head by one ranked under it');
console.log('proven first: ' + gates.lessProven + ' decisions played a line less proven than one offered, or dead at once while one offered was not');
console.log('readiness: ' + gates.proofNone + ' decisions lost the proof with nothing new shown and nothing cut (the end board was marked ready and no extension found); ' + gates.proofNew + ' lost it on a block shown, ' + gates.proofCut + ' to the clock');
console.log('landed one-swap: ' + (gates.landedOneNone || 0) + ' of ' + (gates.landedOne || 0) + ' one-swap breaks on the board to come broke nothing when the judge pressed them at the landing (search/ready.c landedOne)');
console.log('held for the proof: ' + gates.heldFor + ' of ' + sooner.dec + ' decisions played the hold for an unproven first line');
var constShares = ['room', 'material', 'window', 'contact'].filter(function (nm, i) { return Object.keys(gates.shares[i]).length < 2; });
console.log('shares: ' + constShares.length + ' margin shares constant over the run' + (constShares.length ? ' (' + constShares.join(', ') + ')' : ''));
// NO PAIR PUT BACK (the owner: never -- a pair swapped back and forth holds garbage off the board and is no play): the press guard's
// refusals, each a line the judge let through with its first swap putting the last pair pressed back for nothing (rules.c putBackFor)
console.log('reserve veto: ' + veto.played + ' decisions played a line below the top for a break in reach on the board it leaves, of ' + veto.asked + ' that asked (' + veto.boards + ' boards searched, ' + veto.cut + ' answers the clock cut, taken as unknown)');
console.log('no break found: ' + brNone.n + ' decisions, the clock cut ' + brNone.cut + ' of those searches (a cut none is not none)');
console.log('the window held: ' + winHeld.short + ' of ' + winHeld.checked + ' lines reached as judged found the window holding fewer actions than the judge read (' + winHeld.worst + ' fewer at most)');
console.log('put back: ' + putBack + ' swaps refused at the press for putting the last pair pressed back for nothing' + (putBackAt.length ? ' -- ' + putBackAt.join('; ') : ''));
// (and those refused after a colour the line was judged without was shown -- a broken slab's: the board's news, not the judge's error)
console.log('asked again for a colour shown: ' + reaskShown + ' holds with no break found asked again at once when a broken slab showed a colour (front.c take)');
console.log('put back after a colour shown: ' + putBackShown + ' swaps refused at the press, the line judged before a colour it could not know was shown' + (putBackShownAt.length ? ' -- ' + putBackShownAt.join('; ') : ''));
// THE IDLE FRAME: garbage lands only on a frame the board is idle (test/stall_check.c) -- how many a minute, games lost against survived
function idleRate(k) { return idleQ[k].frames ? (idleQ[k].idle * 3600 / idleQ[k].frames).toFixed(0) : '-'; }
console.log('idle with garbage queued: ' + idleRate('lost') + ' frames a minute in games lost, ' + idleRate('survived') + ' in games survived (each one a block landing)');
console.log('categorised: ' + catd.missing + ' of ' + catd.n + ' decisions offered lines with no category or no ledger');
if (heapMost.mb >= 0) console.log('memory: the most a game held ' + heapMost.mb + ' MB (' + heapMost.game.replace(/.*\/([^/]+)\/[^/]+$/, '$1') + ')' + (heapMost.over ? ', ' + heapMost.over + ' stopped at the cap' : ''));
console.log('truth: ' + budget.diverged + ' boards predicted otherwise than the game made them, in ' + budget.divergedGames + ' of ' + budget.games + ' games');
// THE LINE AS JUDGED: every swap of a line handed on is keyed from the frame the judge pressed it from; one keyed later is pressed on a board
// the judge never judged
console.log('as judged: ' + budget.behind + ' swaps keyed later than the judge pressed them, in ' + budget.behindGames + ' of ' + budget.games + ' games (at most ' + budget.behindWorst + ' frames)');
console.log('decisions left no time to judge anything: ' + budget.starved + ' (the move in hand played for ' + budget.inHand + ')');
