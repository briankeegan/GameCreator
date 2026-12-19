#!/usr/bin/env node
// THE CUSTOM BOT'S SETTINGS (custom_words.js): Ranmaru unchanged unless a player changes it, and every setting reaching Gambit.
//  1. No settings, and every setting at its default, write Ranmaru's own words, byte for byte (words.js on its profile).
//  2. The list is whole: keys unique, types known, each default inside its range or among its options.
//  3. Every setting changed alone (with the one it needs: a band's height with a style in it, switching's most with its least)
//     changes the words.
//  4. A value outside its range is clamped, one of the wrong kind keeps the default, a key not in the list is ignored.
//  5. The styles rebuilt from their defaults are Ranmaru's: each style's attacks and deadline, the same styles reached in the same
//     order at the same heights.
//  6. Every preset names settings only, inside their ranges, and writes a whole profile.
var path = require('path'), assert = require('assert');
var BASE = path.join(__dirname, '..', 'eval', 'survivor-profiles', 'gambit.json');
process.env.GC_SURVIVOR_PROFILE = BASE;
var CW = require('./custom_words.js'), W = require('./words.js'), SH = require('../eval/survivor_shared.js');
var quiet = console.error; console.error = function () {};
var ranmaru = W.profileWords(SH.profile());
var fail = 0;
function check(what, ok) { if (!ok) { fail++; quiet('FAIL: ' + what); } }

// 1
check('no settings: Ranmaru\'s words', CW.customWords({}).words === ranmaru);
var defs = {}; CW.LIST.forEach(function (e) { defs[e.key] = e.default; });
check('every setting at its default: Ranmaru\'s words', CW.customWords(defs).words === ranmaru);

// 2
var keys = {};
CW.LIST.forEach(function (e) {
  check(e.key + ': one entry', !keys[e.key]); keys[e.key] = 1;
  check(e.key + ': label and help', typeof e.label === 'string' && e.label && typeof e.help === 'string' && e.help);
  check(e.key + ': a group', typeof e.group === 'string' && e.group);
  if (e.type === 'int') check(e.key + ': default in range', e.min <= e.default && e.default <= e.max && e.step > 0);
  else if (e.type === 'bool') check(e.key + ': bool default', e.default === true || e.default === false);
  else check(e.key + ': choice default among its options', e.type === 'choice' && e.options.some(function (o) { return o.value === e.default; }));
});

// 3
var NEEDS = { switch_min: { switch_max: 60 } };
for (var b = 1; b <= 4; b++) NEEDS['band_' + b + '_from'] = {}, NEEDS['band_' + b + '_from']['band_' + b + '_style'] = 'pressure';
function another(e) {
  if (e.type === 'int') return e.default + e.step <= e.max ? e.default + e.step : e.default - e.step;
  if (e.type === 'bool') return !e.default;
  var o = e.options.filter(function (x) { return x.value !== e.default && x.value !== 'none'; });
  return (o[0] || e.options.filter(function (x) { return x.value !== e.default; })[0]).value;
}
CW.LIST.forEach(function (e) {
  var s = {}; s[e.key] = another(e); Object.assign(s, NEEDS[e.key] || {});
  if (e.key === 'band_2_from') s.band_1_style = 'none';   // (the lowest band plays from 0 whatever its height: another band below it)
  check(e.key + ' changed reaches the words', CW.customWords(s).words !== ranmaru);
});

// (the numbers Gambit decides by: core/dials.h's list and custom/settings.json's `set` entries, the same keys, defaults and ranges --
// enemy_height_column is GambitNative.lua's own)
var dials = {}, re = /X\((\w+), "([a-z_0-9]+)", (-?\d+), (-?\d+), (-?\d+)\)/g, m, src = require('fs').readFileSync(path.join(__dirname, 'core', 'dials.h'), 'utf8');
while ((m = re.exec(src))) dials[m[2]] = { def: +m[3], lo: +m[4], hi: +m[5] };
var LUA_SETS = { enemy_height_column: 1 };
CW.LIST.filter(function (e) { return e.set; }).forEach(function (e) {
  if (LUA_SETS[e.key]) return;
  var vals = e.type === 'choice' ? e.options.map(function (o) { return o.value; }) : null;
  var d = dials[e.key], def = e.type === 'bool' ? (e.default ? 1 : 0) : e.default, lo = e.type === 'bool' ? 0 : vals ? Math.min.apply(null, vals) : e.min, hi = e.type === 'bool' ? 1 : vals ? Math.max.apply(null, vals) : e.max;
  check(e.key + ': in core/dials.h with the same default and range', d && d.def === def && d.lo === lo && d.hi === hi);
  var x = {}; x[e.key] = another(e); var w = CW.customWords(x).words, v = e.type === 'bool' ? (x[e.key] ? 1 : 0) : x[e.key];
  check(e.key + ': changed, handed to Gambit as a set line', w.split('\n').indexOf('set ' + e.key + ' ' + v) >= 0);
});
Object.keys(dials).forEach(function (k) { check(k + ' (core/dials.h): a setting', CW.LIST.some(function (e) { return e.key === k && e.set; })); });

// 4
var got = CW.settingsOf({ reaction: 999, swap_gap: -5, think_ahead: 'x', mode: 'sideways', opener_on: 'yes', bogus: 1, keep_panels: 41.6 });
check('an int over its range is clamped', got.s.reaction === 600);
check('an int under its range is clamped', got.s.swap_gap === 0);
check('an int that is no number keeps its default', got.s.think_ahead === 90);
check('a choice not among its options keeps its default', got.s.mode === 'auto');
check('a bool that is no bool keeps its default', got.s.opener_on === true);
check('an int is rounded', got.s.keep_panels === 42);
check('a key not in the list is ignored', got.ignored.length === 1 && got.ignored[0] === 'bogus' && !('bogus' in got.s));

// 5
var base = JSON.parse(require('fs').readFileSync(path.join(__dirname, '..', 'eval', 'survivor-profiles', 'gambit-rules.json'), 'utf8'));
var forced = CW.rulesOf(base, Object.assign({}, defs), [], true);
var byName = function (t) { var m = {}; (t.attack || []).forEach(function (x) { m[x.name] = x; }); return m; };
var A = byName(base), B = byName(forced);
CW.STYLES.forEach(function (st) {
  check(st.name + ': rebuilt with Ranmaru\'s attacks', JSON.stringify(A[st.name].aims) === JSON.stringify(B[st.name].aims));
  check(st.name + ': rebuilt with Ranmaru\'s deadline', A[st.name].by === B[st.name].by);
});
// (reached by height, as facts.c chooseRule: the first whose test holds -- Ranmaru's and the rebuilt, at every height)
function plays(t, h) {
  var list = t.attack || [];
  for (var i = 0; i < list.length; i++) {
    var w = list[i].when || {};
    if (w['enemy.none']) continue;
    var ok = Object.keys(w).every(function (k) { var m = /^(>=|<=|==|<|>)(-?\d+)$/.exec(w[k]), n = +m[2];
      return { '>=': h >= n, '<=': h <= n, '==': h === n, '<': h < n, '>': h > n }[m[1]]; });
    if (ok) return list[i].name;
  }
  return null;
}
for (var h = 0; h <= 12; h++) check('height ' + h + ': the rebuilt styles play as Ranmaru\'s', plays(base, h) === plays(forced, h));
check('the opener kept', JSON.stringify(forced.opener) === JSON.stringify(base.opener));

// (a slower bot keeps less back: at 10 actions the reserve, its margin and the calm pause's need are capped to their share of them)
var slow = CW.customWords({ actions: 10 }).words.split('\n');
check('10 actions: the reserve capped to 3', slow.indexOf('set break_reserve 3') >= 0);
check('10 actions: the margin capped to 0', slow.indexOf('set reserve_margin 0') >= 0);
check('10 actions: the calm pause needs at most 7', slow.indexOf('set calm_needs_actions 7') >= 0);
check('76 actions: nothing capped', CW.customWords({ actions: 76, break_reserve: 40 }).words.split('\n').indexOf('set break_reserve 40') >= 0);

// 6. the presets: every key a setting, every value inside its range (unchanged by the checks), each a profile that is written
var P = JSON.parse(require('fs').readFileSync(path.join(__dirname, 'custom', 'presets.json'), 'utf8')).presets;
check('the presets begin with Ranmaru\'s, no setting changed', P[0].key === 'ranmaru' && !Object.keys(P[0].settings).length);
P.forEach(function (pr) {
  var got = CW.settingsOf(pr.settings);
  check(pr.key + ': every key a setting', !got.ignored.length);
  Object.keys(pr.settings).forEach(function (k) { check(pr.key + ': ' + k + ' inside its range', got.s[k] === pr.settings[k]); });
  var out = CW.customWords(pr.settings);
  check(pr.key + ': a whole profile, every style it names reachable', /^setup /.test(out.words) && /\nrules /.test(out.words) && !out.notes.filter(function (x) { return !/ capped at /.test(x); }).length);
});

console.error = quiet;
console.log((fail ? 'FAIL' : 'ok') + ': the custom bot\'s settings -- ' + CW.LIST.length + ' settings, Ranmaru\'s words unchanged by none or every default, each one reaching the words' + (fail ? ' (' + fail + ' failed)' : ''));
process.exit(fail ? 1 : 0);
