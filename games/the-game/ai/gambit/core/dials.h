#ifndef GAMBIT_DIALS_H
#define GAMBIT_DIALS_H
// THE SETTINGS GAMBIT READS AS NUMBERS (the custom bot: custom/settings.json's entries with "set", custom_words.js's `set` lines,
// native.c gn_set). Each is a number Gambit decides by, its default the one Ranmaru plays; the comment where it is used says what it
// decides. Set only before Gambit's threads begin (gn_set refuses after), so every thread reads them as the constants they replace.
// A key not here is ignored; a value outside its range is clamped. custom_words.test.js holds this list and custom/settings.json to
// the same keys, defaults and ranges.
//   X(name, key, default, least, most)
#define DIALS(X) \
  X(PACE_WINDOW, "calm_needs_actions", 60, 0, 150) \
  X(REACH_STEPS, "max_cursor_jump", 6, 1, 16) \
  X(WALK_FRAMES, "walk_cost", 8, 0, 60) \
  X(WALK_EARN, "far_walk_extra", 6, 0, 40) \
  X(HORIZON_F, "safe_if_alive", 240, 60, 1200) \
  X(REST_F, "safe_after_swap", 120, 0, 600) \
  X(LOSSES_ALIKE, "losses_equal_beyond", 3, 0, 10) \
  X(DANGER_BREAKS, "danger_breaks", 2, 0, 8) \
  X(NEAR_GAIN, "endgame_grab", 30, 0, 300) \
  X(NEAR_LOSS, "endgame_window", 3, 0, 10) \
  X(SETUP_DEADLINE, "setup_deadline", 300, 0, 600) \
  X(COMMIT_FOR, "commit_setup", 330, 0, 900) \
  X(GUARD_DIE, "save_look", 120, 0, 600) \
  X(GUARD_DEFER, "garbage_wait", 24, 0, 120) \
  X(REFUSE_BLOCK, "refused_block", 60, 0, 300) \
  X(PAIR_BLOCK, "repeat_block", 60, 0, 600) \
  X(LINE_SWAPS, "payoff_swaps", 1, 0, 5) \
  X(LOW_ROWS, "raise_low", 6, 0, 11) \
  X(OPEN_TOP, "opening_raise", 6, 0, 11) \
  X(OPENING_RAISE, "opening_raise_until", 600, 0, 1800) \
  X(TOWER_ROWS, "tower", 4, 1, 11) \
  X(TOWER_HIGH, "tower_limit", 6, 2, 12) \
  X(PERCH_HIGH, "perch", 5, 1, 12) \
  X(EDGE_MID, "edge", 2, 0, 8) \
  X(HOLLOW_HIGH, "hollow", 15, 0, 72) \
  X(FLAT_ROWS, "flat", 2, 0, 8) \
  X(BREAK_WALK, "break_reserve", 20, 0, 76) \
  X(OVER_MARGIN, "reserve_margin", 5, 0, 30) \
  X(GARBAGE_AWAY, "dig_away", 4, 0, 6) \
  X(CHAIN_UNDER, "chain_under_garbage", 5, 2, 13) \
  X(MODE_DEBOUNCE, "mode_delay", 60, 0, 900) \
  X(OPENER_SUM, "opener_ends_sum", 8, 2, 13) \
  X(OPENER_LEAST, "opener_min_chain", 3, 2, 13) \
  X(OPENER_LOST_F, "opener_pause", 90, 0, 600) \
  X(OPEN_FIRE_BY, "opener_trigger_by", 338, 100, 1200) \
  X(OP_KEEP_PANELS, "opener_keep_panels", 36, 0, 72) \
  X(FINISH_ROWS, "finish_raise", 8, 0, 11) \
  X(FINISH_8_LIFE, "eight_first", 2, 0, 10) \
  X(COMBO_WAIT_MAX, "combo_hold", 120, 0, 600) \
  X(FINISH_SAFE_ON, "finish_safe", 0, 0, 1) \
  X(FILL_FREE, "fill_free_rows", 1, 0, 6) \
  X(FILL_LEAST, "fill_min_chain", 3, 2, 13) \
  X(BREAK_FIRST, "break_first", 1, 0, 1) \
  X(ATTACK_MARGIN, "attack_first_margin", 100, 0, 1000) \
  X(CARRY_MARGIN, "switch_plan_margin", 50, 0, 1000) \
  X(SAVE_BUYS, "save_buys", 100, 0, 1000) \
  X(SAVES_PCT, "saves_pct", 100, 0, 100) \
  X(POINTLESS_PCT, "pointless_pct", 0, 0, 100) \
  X(ABANDON_PCT, "abandon_pct", 0, 0, 100) \
  X(IDLE_PCT, "idle_pct", 100, 0, 100) \
  X(IDLE_SEARCHED, "idle_search_pct", 100, 0, 100) \
  X(IDLE_EIGHT, "idle_eight_pct", 100, 0, 100) \
  X(IDLE_ZIP_PCT, "idle_zip_pct", 100, 0, 100) \
  X(IDLE_ZIPS, "idle_zips", 10, 1, 10) \
  X(IDLE_FLAT, "idle_flatten_pct", 100, 0, 100) \
  X(IDLE_REASON, "idle_needs_reason", 1, 0, 1) \
  X(IDLE_THREES, "idle_no_wasted_three", 1, 0, 1) \
  X(IDLE_RESERVE, "idle_keeps_reserve", 1, 0, 1) \
  X(IDLE_REACH, "idle_keeps_reach", 1, 0, 1) \
  X(IDLE_SAFE, "idle_no_sooner_loss", 1, 0, 1) \
  X(IDLE_IN_WAIT, "idle_in_waits", 0, 0, 1) \
  X(IDLE_CLOCK, "idle_after_think", 0, 0, 1) \
  X(REPAIR, "repair", 1, 0, 1) \
  X(PROTECT_CHAIN, "protect_own_chain", 1, 0, 1) \
  X(FLIP_BACK, "flip_back", 0, 0, 1) \
  X(NO_TWO, "no_two_chains", 1, 0, 1) \
  X(NEEDS_REASON, "needs_reason", 1, 0, 1) \
  X(ATTACK_OVER_LIFE, "attack_over_living", 0, 0, 1800) \
  X(ATTACK_OVER_HOLD, "attack_over_holding", 0, 0, 1) \
  X(RULE_STALL, "def_no_stall_under", 1, 0, 1) \
  X(RULE_AHEAD, "def_keep_next_break", 1, 0, 1) \
  X(RULE_SPEND, "def_keep_window", 1, 0, 1) \
  X(RULE_WINDOW, "def_keep_window_under", 1, 0, 1) \
  X(RULE_STOCK, "def_keep_panels_under", 1, 0, 1) \
  X(RULE_LANDING, "def_keep_landing_window", 1, 0, 1) \
  X(RULE_TOWER, "def_no_tower", 1, 0, 1) \
  X(RULE_PERCH, "def_no_perch", 1, 0, 1) \
  X(RULE_DEAR, "def_no_dear_break", 1, 0, 1) \
  X(RULE_TOP, "def_window_before_top", 1, 0, 1) \
  X(RULE_PUTOFF, "def_wait_for_landing", 1, 0, 1) \
  X(CLEAR_LEAST, "def_smallest_clear", 0, 0, 2) \
  X(SURVIVE_LINE, "survival_line", 1, 0, 1) \
  X(SAVING_BELOW, "saving_below", 24, 0, 72) \
  X(SAVING_UNTIL, "saving_until", 48, 0, 72) \
  X(FULL_ON, "full_board", 1, 0, 1)
#define DIAL_ENUM(n, k, d, lo, hi) D_##n,
enum { DIALS(DIAL_ENUM) NDIALS };
#define DIAL_DEF(n, k, d, lo, hi) d,
#define DIAL_KEY(n, k, d, lo, hi) k,
#define DIAL_LO(n, k, d, lo, hi) lo,
#define DIAL_HI(n, k, d, lo, hi) hi,
static int32_t dialV[NDIALS] = { DIALS(DIAL_DEF) };
static const char *const dialKey[NDIALS] = { DIALS(DIAL_KEY) };
static const int32_t dialLo[NDIALS] = { DIALS(DIAL_LO) }, dialHi[NDIALS] = { DIALS(DIAL_HI) };
#define DIAL(n) (dialV[D_##n])
// (a setting by its key, clamped to its range: 1 set, 0 no such key)
static int dialSet(const char *key, int32_t v) {
  for (int i = 0; i < NDIALS; i++) {
    const char *a = dialKey[i], *b = key;
    while (*a && *a == *b) { a++; b++; }
    if (*a || *b) continue;
    dialV[i] = v < dialLo[i] ? dialLo[i] : v > dialHi[i] ? dialHi[i] : v;
    return 1;
  }
  return 0;
}
// (A PERCENTAGE SETTING'S DRAW, of the board a decision or a press is made on -- its clock and its colours -- so a game replayed draws
// the same, and no thread shares a generator: never drawn at 0 or 100, where the setting is a rule as before)
static int chanceOf(int32_t pct, const Board *b, uint32_t salt) {
  if (pct <= 0) return 0;
  if (pct >= 100) return 1;
  uint32_t h = (2166136261u ^ salt) * 16777619u;
  h = (h ^ (uint32_t)b->clock) * 16777619u;
  for (int r = 1; r < b->nrows && r < 14; r++) for (int c = 1; c <= W; c++) h = (h ^ (uint32_t)b->p[r][c].f[COLOR]) * 16777619u;
  return (int32_t)(h % 100u) < pct;
}
#endif
