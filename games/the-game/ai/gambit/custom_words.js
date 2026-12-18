#!/usr/bin/env node
// A PLAYER'S SETTINGS AS GAMBIT'S PROFILE (the custom bot): custom/settings.json is every setting, its range and its default -- the
// value Ranmaru plays. A player's settings (a JSON object, key to value) are put on Ranmaru's profile and rules, and the profile is
// written as words.js writes it. A key not in the list is ignored; an int is rounded and clamped to its range, a choice not among its
// options and a bool not true or false keep the default. With no settings, or every one at its default, the words are Ranmaru's own,
// byte for byte (custom_words.test.js).
//
//   node custom_words.js SETTINGS.json > gambit.words
//
// GC_CUSTOM_BASE names the profile the settings go on (default: Ranmaru's, eval/survivor-profiles/gambit.json).
var fs = require('fs'), path = require('path');
var EVAL = path.join(__dirname, '..', 'eval');
var LIST = JSON.parse(fs.readFileSync(path.join(__dirname, 'custom', 'settings.json'), 'utf8')).settings;
var BASE = process.env.GC_CUSTOM_BASE || path.join(EVAL, 'survivor-profiles', 'gambit.json');
var STYLES = [{ key: 'finish', name: 'finish them' }, { key: 'fill', name: 'fill' }, { key: 'bigchain', name: 'big chain' },
              { key: 'pressure', name: 'pressure' }, { key: 'build', name: 'build' }];
var BANDS = 4, AIMS = 6;

// every setting the list has, the player's value checked against it
function settingsOf(raw) {
  var s = {}, ignored = [];
  raw = raw && typeof raw === 'object' ? raw : {};
  LIST.forEach(function (e) {
    var v = raw[e.key], d = e.default;
    if (e.type === 'int') { v = typeof v === 'number' && isFinite(v) ? Math.round(v) : typeof v === 'string' && /^-?\d+(\.\d+)?$/.test(v) ? Math.round(+v) : d; v = Math.min(e.max, Math.max(e.min, v)); }
    else if (e.type === 'bool') v = v === true || v === false ? v : d;
    else v = e.options.some(function (o) { return o.value === v; }) ? v : d;
    s[e.key] = v;
  });
  Object.keys(raw).forEach(function (k) { if (!LIST.some(function (e) { return e.key === k; })) ignored.push(k); });
  return { s: s, ignored: ignored };
}
var DEF = settingsOf({}).s;
function changed(s, keys) { return keys.some(function (k) { return s[k] !== DEF[k]; }); }
function aimOf(v) {
  if (v === 'fill') return { chain: 'fill' };
  var m = /^(chain|combo)(>=|==)(\d+)$/.exec(v);
  var a = {}; a[m[1]] = m[2] + m[3]; return a;
}
function styleKeys(st) { var k = [st.key + '_fire_by']; for (var n = 1; n <= AIMS; n++) k.push(st.key + '_aim_' + n); return k; }
function bandKeys() { var k = []; for (var b = 1; b <= BANDS; b++) k.push('band_' + b + '_style', 'band_' + b + '_from'); return k; }
function aimsOf(s, key) { var l = []; for (var n = 1; n <= AIMS; n++) if (s[key + '_aim_' + n] !== 'none') l.push(aimOf(s[key + '_aim_' + n])); return l; }

// The rules (the profile's rules file read), the settings on them. Each part is rewritten only where one of its settings is changed
// (force: every part, the test's).
function rulesOf(base, s, notes, force) {
  var r = JSON.parse(JSON.stringify(base));
  var attackKeys = bandKeys(); STYLES.forEach(function (st) { attackKeys = attackKeys.concat(styleKeys(st)); });
  if (force || changed(s, attackKeys)) {
    var byName = {}; (base.attack || []).forEach(function (x) { byName[x.name] = x; });
    var rule = function (st) {
      var aims = aimsOf(s, st.key);
      if (!aims.length) return null;
      var x = { name: st.name, aims: aims }, by = s[st.key + '_fire_by'];
      if (by > 0) x.by = by;
      return x;
    };
    // (the styles in height bands, the tallest first: the first whose height your stack reaches plays -- facts.c chooseRule; the
    // lowest plays from 0, and a style named twice plays at its first)
    var bands = [], seen = {};
    for (var b = 1; b <= BANDS; b++) {
      var name = s['band_' + b + '_style'];
      if (name === 'none' || seen[name]) continue;
      var st = STYLES.filter(function (q) { return q.name === name; })[0];
      if (!aimsOf(s, st.key).length) { notes.push('style ' + name + ' has no attack: left out of the bands'); continue; }
      seen[name] = 1; bands.push({ st: st, from: s['band_' + b + '_from'] });
    }
    bands.sort(function (a, c) { return c.from - a.from; });
    if (!bands.length) { notes.push('no style with an attack in any band: fill plays'); bands.push({ st: STYLES[1], from: 0 }); seen.fill = 1; }
    bands[bands.length - 1].from = 0;
    var attack = [];
    if (byName['time attack']) attack.push(byName['time attack']);
    bands.forEach(function (bd) { var x = rule(bd.st) || JSON.parse(JSON.stringify(byName[bd.st.name])); if (bd.from > 0) x.when = { 'enemy.height': '>=' + bd.from }; attack.push(x); });
    // (and every other style, never reached by height: played where the profile names it, mode)
    STYLES.forEach(function (st) { if (seen[st.name]) return; var x = rule(st); if (x) { x.when = { 'enemy.height': '<0' }; attack.push(x); } });
    // (survive only: a style with no attack at all -- no line is ever ranked for what it sends, every move is ranked for the board's life)
    // (its list holds no aim, only the end every list has under garbage: off the list, the board's own order -- gambit.js aimsOf)
    if (s.mode === 'survive') attack.push({ name: 'survive', aims: ['default'] });
    r.attack = attack;
  }
  var openKeys = ['opener_on', 'opener_fire_by']; for (var n = 1; n <= AIMS; n++) openKeys.push('opener_aim_' + n);
  if (force || changed(s, openKeys)) {
    var aims = aimsOf(s, 'opener');
    if (!s.opener_on || !aims.length) r.opener = [];
    else { var o = JSON.parse(JSON.stringify((base.opener || [])[0] || { name: 'opener' })); o.aims = aims; if (s.opener_fire_by > 0) o.by = s.opener_fire_by; else delete o.by; r.opener = [o]; }
  }
  if (changed(s, ['keep_panels'])) { if (s.keep_panels > 0) { r.keep = Object.assign({}, r.keep || {}, { material: '>=' + s.keep_panels }); } else if (r.keep) { delete r.keep.material; if (!Object.keys(r.keep).length) delete r.keep; } }
  if (changed(s, ['raise_to'])) r.raise = Object.assign({}, r.raise || {}, { to: s.raise_to });
  if (changed(s, ['under_garbage'])) r.underGarbage = s.under_garbage;
  return r;
}

// The profile: Ranmaru's (or GC_CUSTOM_BASE's), the settings on it. Returns { words, notes, ignored }.
function customWords(raw) {
  process.env.GC_SURVIVOR_PROFILE = BASE;
  var SH = require(path.join(EVAL, 'survivor_shared.js')), W = require('./words.js');
  var got = settingsOf(raw), s = got.s, notes = [];
  // (A SLOWER BOT KEEPS LESS BACK: below Ranmaru's actions, what it holds for the next break, that reserve's margin and the actions its
  // calm pause needs are capped to their share of its own actions -- 30, 5 and 60 of 76 -- so a slow bot still moves; the page caps the
  // reserve the same way)
  if (s.actions < DEF.actions) {
    var cap = function (k, of) { var c = Math.floor(s.actions * of / DEF.actions); if (s[k] > c) { s[k] = c; notes.push(k + ' capped at ' + c + ' for ' + s.actions + ' actions'); } };
    cap('break_reserve', 30); cap('reserve_margin', 5); cap('calm_needs_actions', 60);
  }
  var p = SH.profile(), gp = p.gambit = Object.assign({}, p.gambit || {});
  if (changed(s, ['reaction'])) p.reaction = s.reaction;
  if (changed(s, ['swap_gap'])) p.swapGap = s.swap_gap;
  if (changed(s, ['think_ahead'])) p.ahead = s.think_ahead;
  if (changed(s, ['calm_pause', 'calm_jitter'])) p.pace = s.calm_pause > 0 ? Object.assign({}, p.pace || {}, { gap: s.calm_pause, jitter: s.calm_jitter, slack: true }) : Object.assign({}, p.pace || {}, { slack: false });
  if (changed(s, ['search_depth'])) gp.depth = s.search_depth;
  if (changed(s, ['search_width'])) gp.width = s.search_width;
  if (changed(s, ['search_pool'])) gp.pool = s.search_pool;
  if (changed(s, ['break_share', 'break_share_under'])) gp.share = { under: s.break_share_under, otherwise: s.break_share };
  if (changed(s, ['mode'])) { if (s.mode === 'auto') delete gp.mode; else gp.mode = s.mode; }
  // (switching: in Auto only, the stretch between switches in frames)
  if (changed(s, ['switch_min', 'switch_max'])) {
    if (s.mode !== 'auto') notes.push('switching is for Auto: left off');
    else if (s.switch_max > 0) gp.switch = { min: s.switch_min * 60, max: Math.max(s.switch_min, s.switch_max) * 60 };
  }
  // (the rules: the profile's file read, the settings on it -- an object in the profile where any is changed)
  var rulesFile = path.isAbsolute(gp.rules) ? gp.rules : path.join(EVAL, gp.rules);
  var base = JSON.parse(fs.readFileSync(rulesFile, 'utf8')), r = rulesOf(base, s, notes, s.mode === 'survive');
  if (JSON.stringify(r) !== JSON.stringify(base)) gp.rules = r;
  if (gp.mode && typeof gp.rules === 'object' && !(gp.rules.attack || []).some(function (x) { return x.name === gp.mode; })) { notes.push('style ' + gp.mode + ' has no attack: Auto plays'); delete gp.mode; }
  // (the numbers Gambit decides by, core/dials.h: a `set` line each one changed -- a bool as 1 or 0)
  var sets = LIST.filter(function (e) { return e.set && s[e.key] !== DEF[e.key]; }).map(function (e) { return { key: e.key, value: e.type === 'bool' ? (s[e.key] ? 1 : 0) : s[e.key] }; });
  var words = W.profileWords(p, sets);
  // (the input budget: GambitNative.lua's own, the actions in its 600 frames)
  if (changed(s, ['actions'])) words += '\nbudget ' + s.actions + ' 600';
  return { words: words, notes: notes, ignored: got.ignored, settings: s };
}
module.exports = { customWords: customWords, settingsOf: settingsOf, rulesOf: rulesOf, LIST: LIST, STYLES: STYLES };
if (require.main === module) {
  try {
    var raw = process.argv[2] ? JSON.parse(fs.readFileSync(process.argv[2], 'utf8')) : {};
    var out = customWords(raw);
    console.log(out.words);
    console.error('custom: ' + LIST.length + ' settings' + (out.ignored.length ? ', ignored ' + out.ignored.join(' ') : '') + (out.notes.length ? '; ' + out.notes.join('; ') : ''));
  } catch (e) { console.error('custom_words.js: ' + (e && e.message || e)); process.exit(2); }
}
