-- A GAME AT ITS BREAKPOINT: a lost game rebuilt in the engine up to the case's t0, then Gambit (GambitNative.lua beside the libgambit.so
-- in GC_GAMBIT_DIR) plays the stack to t1 at the game's pace, with the input window our recorded keys left it. Two kinds of replay:
--   a live game's page (ranmaru-stats): its starting board and the rows it rose, the opponent's attacks as a simulated sender on their
--     frames, our recorded cursor and swaps -- each frame's board held to the replay's up to t0;
--   a game the client saved (ReplayV3, a gambit-24 game's replay-N.json.gz): the engine's own record, our inputs cut at t0 -- the same
--     game by construction.
-- Exits 0 survived, 1 lost, 2 the rebuild differs from the replay. BP_REBUILD=1 only rebuilds, to the loss (breakpoint.sh check).
-- THE GAME TOLD: where the case carries the game's own log (make_case.py: each decision's frame, board, mode, play, line and ms), Gambit
-- is told at the takeover the line the game had in progress -- read off the swaps the game made, recorded as the rebuild plays them:
-- the newest decision whose line they are the start of, less those made, in the rows of the board as it stands, each with the frame its
-- keys were judged to begin (the decision's ats=; 0 past or unknown) -- and the opener's
-- state (gn_tell, patched into the builds breakpoint.sh plays: breakpoint_tell.py). Whatever Gambit had planned or asked is dropped
-- there: the decision it makes is made on the plans the game had.
-- BP_SHADOW=F (or the case's shadow; under 0, that many frames before t0): Gambit watches the game from frame F to t0 -- asked every
-- frame, on the boards the game made, while the recorded keys are pressed -- so it takes over with what its searches had grown (the
-- breaks kept, the frontier, the readiness found) as the game's had.
--
--   (in a panel-game checkout with its LUA_PATH; GC_GAMBIT_WORDS from words.js, GC_GAMBIT_LUA the Lua beside the build)
--   luajit <GameCreator>/games/the-game/ai/gambit/lua/breakpoint.lua <case.json>   (eval/breakpoints/: replay, t0, t1, and for a live
--   game level and attacks)
require("bot.headlessBoot")
do local l = require("common.lib.logger"); l.setLogLevel(l.levels.ERROR) end
local json = require("common.lib.dkjson")
local Match = require("common.engine.Match")
require("common.engine.checkMatches")
local GameModes = require("common.data.GameModes")
local LevelPresets = require("common.data.LevelPresets")
local GeneratorSource = require("common.engine.GeneratorSource")
local K = require("common.data.KeyDataEncoding")

local function readJson(p) local f = assert(io.open(p)); local s = f:read("*a"); f:close(); return json.decode(s) end
local CASE = readJson(assert(arg[1], "breakpoint: no case"))
local caseDir = arg[1]:match("^(.*)/[^/]*$") or "."
local R
local Rtext
do local f = assert(io.popen("gunzip -c '" .. caseDir .. "/" .. CASE.replay .. "'")); Rtext = f:read("*a"); R = json.decode(Rtext); f:close() end
-- (A LIVE GAME'S DECISIONS, as a saved game's log is made (make_case.py): the replay's own -- each decision's GAMBITD line, its frame
-- (the frame asked on unlogged: its own), mode (the opener while osum= is logged), play, line, ms, ats and the garbage cells its line
-- breaks -- the first of each frame)
if not CASE.log and type(R.dec) == "table" then
  local d, seen = {}, {}
  for _, x in ipairs(R.dec) do
    local line = type(x) == "table" and x[#x] or nil
    local fr, mode, play
    if type(line) == "string" then fr, mode, play = line:match("^GAMBITD (%d+) (.-) play=(%S+)") end
    fr = tonumber(fr)
    if fr and not seen[fr] then
      seen[fr] = true
      if line:find(" osum=", 1, true) then mode = "opener" end
      d[#d + 1] = { fr, fr, mode, play, line:match(" seq=(%S+)") or "", tonumber(line:match(" wallMs=(%d+)") or "0"), line:match(" ats=(%S+)") or "",
        tonumber(line:match(" broke=(%d+)") or "0") }
    end
  end
  table.sort(d, function(x, y) return x[1] < y[1] end)
  if #d > 0 then CASE.log = { d = d, m = {} } end
end
local REBUILD = os.getenv("BP_REBUILD") == "1"
local UPTO = REBUILD and (CASE.lost or R["end"]) or tonumber(os.getenv("BP_T0") or "") or CASE.t0

-- each rebuild gives our stack, its match, the keys pressed before t0 on the stack's clock ({ key, clock }), the opponent's view a
-- frame (nil: none, a training game), and the first difference from the replay (nil: none)
local a, match, pressedBefore, viewAt, first
-- (BP_SAVE: the game played, a saved game's replay with our keys the ones pressed -- a case of its own (make_case.py --saved), so a loss
-- played here is taken over and found as a gambit-24 game's is. Written at the end and every thirty seconds
-- of play, so a game stopped still playing keeps its record)
local function saveGame()
  local out = os.getenv("BP_SAVE")
  if not out or out == "" or not R.replayVersion or not a then return end
  local IC = require("common.data.InputCompression")
  local S = json.decode(Rtext)
  for _, s in ipairs(S.stacks) do if s.stackType == 1 then s.inputs = IC.compressInputTable(a.confirmedInput); break end end
  local f = assert(io.popen("gzip -c > '" .. out .. "'", "w")); f:write(json.encode(S)); f:close()
end
-- (a live case: the rows our garbage has on its way to the enemy, read off the replay's queue of the enemy's -- our stack's own garbage has
-- no enemy here to land on, so it would pile up on its way for ever; nil: a saved game's, its stack's own)
local onWayAt

-- THE BOT, made at the takeover or, with BP_SHADOW, where it starts watching: its window the recorded keys until t0
local SHADOW = not REBUILD and (tonumber(os.getenv("BP_SHADOW") or "") or CASE.shadow) or nil
-- (under 0: that many frames before the takeover)
if SHADOW == 0 then SHADOW = nil end   -- (0: none)
if SHADOW and SHADOW < 0 then SHADOW = math.max(1, (tonumber(os.getenv("BP_T0") or "") or CASE.t0) + SHADOW) end
local socket = require("socket")
-- (Gambit thinking on work, not time -- GC_GAMBIT_FIXED, breakpoint_tell.py: no frame is paced to the wall, the game waits on each answer)
local FIXED = (tonumber((os.getenv("GC_GAMBIT_FIXED") or ""):match("^[%d%.]+") or "") or 0) > 0   -- (RATE or RATE:SHARE)
-- (BP_IDLE=FRAME: from the takeover to that frame no key is pressed, Gambit asked all the while -- what holding there would have done)
local IDLE = tonumber(os.getenv("BP_IDLE") or "")
-- (BP_TRACE=CLOCK: from that clock on, each frame's health, stop and pre-stop after it is played, on stderr)
local TRACE = tonumber(os.getenv("BP_TRACE") or "")
local function pace(due) if not FIXED then while socket.gettime() < due do socket.sleep(0.001) end end end
local bot, watchFr, watchAt
-- (the bot asked a frame's input, the garbage on its way to the enemy as the live game had it -- GambitNative rowsOnItsWay reads it)
local function ask(fr)
  local real = a.outgoingGarbage
  if onWayAt then a.outgoingGarbage = { stagedGarbage = { { height = onWayAt(fr) } } } end
  local ok, ch = pcall(bot.input, bot, a, match.garbageSources[a], viewAt and viewAt(fr, a.clock))
  a.outgoingGarbage = real
  if not ok then error(ch) end
  return ch
end
-- (the stack's clock at each row it rose: a logged line names rows of the board it was decided on; and each swap the game made, its
-- clock, row and column -- what the line in progress at the takeover is read off)
local risenAt, swapsAt = {}, {}
local function countRises()
  local ps = a.panelSource
  local make = ps.createNewRow
  ps.createNewRow = function(self, st, row) if st == a then risenAt[#risenAt + 1] = a.clock end; return make(self, st, row) end
  local swap = a.swap
  a.swap = function(self, row, col) swapsAt[#swapsAt + 1] = { self.clock, row, col }; return swap(self, row, col) end
end
local function risesBy(clock) local n = 0 for _, c in ipairs(risenAt) do if c <= clock then n = n + 1 end end return n end
-- THE LINE IN PROGRESS AT T0: the newest decision before it whose line the swaps the game made since are the start of -- its swaps not
-- yet made, in the rows of the board at T0 (none for a hold). One whose answer had not come by T0 (asked at q, the ms it took) or
-- whose line the swaps since are not is still being thought on: the line pressed is an older one. And the opener's state and the frame
-- it was played out on, from the case's log (nil: no log)
local botLib   -- (the library instance the bot plays on: newBot)
-- (THE PLAY A CARRIED LINE WAS BEGUN AS: of a line carried (carry, carry_wait), the newest decision before it that played a line of its own
-- whose last swaps are the carried line's, in the rows of its board -- the rows risen between put on; the carried play itself where none is)
local function begunAs(ds, k, play, line, frame)
  if play ~= "carry" and play ~= "carry_wait" then return play end
  for j = k - 1, 1, -1 do
    local o = ds[j]
    local op = o[4]
    if op ~= "carry" and op ~= "carry_wait" and op ~= "hold" then
      local ol = {}
      for r, c in (o[5] or ""):gmatch("(%d+),(%d+)") do ol[#ol + 1] = { tonumber(r), tonumber(c) } end
      local up, off = risesBy(frame) - risesBy(o[1]), #ol - #line
      local tail = off >= 0
      for i = 1, #line do if not tail then break end; tail = ol[off + i][1] + up == line[i][1] and ol[off + i][2] == line[i][2] end
      return tail and op or play
    end
  end
  return play
end
local FRAME_MS = 1000 / 60
local function toldAt(t0)
  local L = CASE.log
  if not L or not L.d then return nil end
  local ds, openerAt, sawOpener = {}, 0, false
  for _, x in ipairs(L.d) do
    if x[1] > t0 then break end
    ds[#ds + 1] = x
    if x[3] == "opener" then sawOpener = true elseif sawOpener and openerAt == 0 then openerAt = x[1] end
  end
  if #ds == 0 then return nil end
  for k = #ds, 1, -1 do
    local d = ds[k]
    local frame, q, mode, play, seq, ms, ats, broke = d[1], d[2], d[3], d[4], d[5] or "", d[6] or 0, d[7] or "", d[8]
    local line = {}
    for r, c in seq:gmatch("(%d+),(%d+)") do line[#line + 1] = { tonumber(r), tonumber(c) } end
    -- (its answer come by t0: asked at q, ms in thinking -- or, the frame asked on not logged (q its own frame), by the frame it is for:
    -- an answer later than that is never pressed)
    local made, fits = {}, (q and q < frame and q + ms / FRAME_MS or frame) <= t0
    q = q or frame
    for _, w in ipairs(swapsAt) do
      if w[1] > frame and w[1] <= t0 then made[#made + 1] = { w[2] - (risesBy(w[1]) - risesBy(frame)), w[3] } end
    end
    -- (and A SWAP QUEUED AT THE TAKEOVER: its key pressed, the engine to make it the frame after (Stack.queuedSwapRow) -- made: the board
    -- the bot takes over has it coming, and told still to press it, the bot presses it again, a swap straight back on its first move)
    if a and (a.queuedSwapRow or 0) ~= 0 and (a.queuedSwapColumn or 0) ~= 0 and a.clock == t0 then
      made[#made + 1] = { a.queuedSwapRow - (risesBy(t0) - risesBy(frame)), a.queuedSwapColumn }
    end
    if play == "hold" then fits = fits and #made == 0 else
      fits = fits and #made <= #line
      for i = 1, #made do if not fits then break end; fits = made[i][1] == line[i][1] and made[i][2] == line[i][2] end
    end
    if fits then
      local rest, restAt, up, at = {}, {}, risesBy(t0) - risesBy(frame), {}
      for v in ats:gmatch("(%d+)") do at[#at + 1] = frame + tonumber(v) end
      if play ~= "hold" then for i = #made + 1, #line do rest[#rest + 1] = (line[i][1] + up) * 8 + line[i][2]; restAt[#restAt + 1] = at[i] and at[i] > t0 and at[i] or 0 end end
      local opener = mode ~= "opener" and 0 or (#rest > 0 and 1 or 2)
      return rest, opener, openerAt, frame, play, #made, restAt, begunAs(ds, k, play, line, frame), broke
    end
  end
  -- (no decision whose line fits the swaps made: no line told -- only the opener's state, the newest decision's)
  local d = ds[#ds]
  return {}, d[3] ~= "opener" and 0 or 2, openerAt, d[1], "none", 0, {}
end
-- (ONLY: the opener's state alone, no line -- told where Gambit begins watching, so the frames it watches are thought in the game's mode,
-- never a fresh game's opener whose state it would take over with)
local function tell(t0, only)
  local rest, opener, openerAt, frame, play, made, restAt, begun, broke = toldAt(t0)
  if not rest then return end
  if only then rest, restAt = {}, {} end
  local ffi = require("ffi")
  pcall(ffi.cdef, "void gn_tell(int n, const int32_t *seq, const int32_t *at, int opener, int openerAtClock, int askAt, int breaks);")
  -- (told the instance that plays: GambitNative loads a copy of the library of its own, newBot)
  local lib = botLib
  if not lib or not pcall(function() return lib.gn_tell end) then io.stderr:write("breakpoint: this build cannot be told the game (no gn_tell)\n"); return end
  local arr, arrAt = ffi.new("int32_t[?]", math.max(1, #rest)), ffi.new("int32_t[?]", math.max(1, #rest))
  for i, v in ipairs(rest) do arr[i - 1] = v; arrAt[i - 1] = restAt[i] or 0 end
  -- (and the frame the game's next decision was for: the first question is asked for it, with the time the game's had)
  local askAt = 0
  if not only and CASE.log and CASE.log.d then for _, x in ipairs(CASE.log.d) do if x[1] > t0 then askAt = x[1]; break end end end
  -- (and whether the game played it for a break -- the garbage its line breaks as the game judged it, or, where the log does not say,
  -- the play it was begun as: carried as a break begun, its walks waiting for the window as the game's did)
  local breaks = (not only and ((broke or 0) > 0 or (begun and (tostring(begun):find("break") or begun == "ready")))) and 1 or 0
  lib.gn_tell(#rest, arr, arrAt, opener, openerAt, askAt, breaks)
  if only then return end
  io.stderr:write(string.format("breakpoint: told at %d the line of %d (%s%s), %d swaps made, %d to press, the opener %s\n", t0, frame, play,
    (begun ~= play and (", begun as " .. tostring(begun)) or "") .. ((broke or 0) > 0 and (", breaking " .. broke) or ""), made, #rest,
    opener == 0 and ("played out at " .. openerAt) or opener == 1 and "on with its line" or "on"))
end
-- (THE INSTANCE THAT PLAYS, botLib: GambitNative loads a copy of libgambit.so of its own when it is loaded, so the library the takeover
-- tells the game to is the last one loaded while the bot is made)
local function newBot()
  local here = debug.getinfo(1, "S").source:match("^@(.*)/[^/]*$") or "."
  local ffi = require("ffi")
  local load0 = ffi.load
  ffi.load = function(path, global) local l = load0(path, global); botLib = l; return l end
  local ok, err = pcall(function()
    local G = dofile((os.getenv("GC_GAMBIT_LUA") or here) .. "/GambitNative.lua")
    bot = G.new({}); bot:startMatch(a, match)
  end)
  ffi.load = load0
  if not ok then error(err) end
end
-- (before frame fr's recorded key is pressed: from BP_SHADOW on, Gambit asked on the board as it stands, its answer not pressed --
-- the recorded key goes into its window instead)
local function watch(fr, key)
  if not SHADOW or a.clock < SHADOW then return end
  if not bot then
    newBot(); bot.ownInputs = false; tell(a.clock, true)
    for i = 1, #pressedBefore - 1 do bot.inputs:press(pressedBefore[i][1], pressedBefore[i][2]) end
    watchFr, watchAt = fr, socket.gettime()
  end
  pace(watchAt + (fr - watchFr) / 60)
  ask(fr)
  bot.inputs:press(key, a.clock)
end

local function rebuildSaved()
  local ReplayV3 = require("common.data.ReplayV3")
  local IC = require("common.data.InputCompression")
  local us
  for i, s in ipairs(R.stacks) do if s.stackType == 1 then us = us or i end end
  local all = IC.decompressInputString2(R.stacks[us].inputs)
  local upto = REBUILD and #all or UPTO
  -- (A SWAP UNDER WAY AT THE TAKEOVER: the game's walk begun at it or in the frames just after, its keys a cursor step apart, to a swap
  -- within SWAP_WAY frames -- the recorded keys are played on through that swap and Gambit takes over after it. Told the line with the
  -- swap still to press, the frame loop keys it from the first board it sees, two frames after the game pressed it, and the board after
  -- is one the game never had)
  if not REBUILD then
    local dec = {}; for n = 1, 64 do dec[K.base64encode[n]] = n - 1 end
    local function bits(i) return dec[all:sub(i, i)] or 0 end
    local SWAP_WAY, STEP = 16, 4
    local i, last = upto + 1, nil
    while i <= math.min(#all, upto + SWAP_WAY) do
      local b = bits(i)
      if b ~= 0 then
        if not last and i > upto + STEP then break end
        if last and i - last > STEP then break end
        last = i
        if math.floor(b / 16) % 2 == 1 then io.stderr:write(string.format("breakpoint: a swap under way at %d, pressed at %d: the takeover after it\n", upto, i)); upto = i; break end
      elseif last and i - last > STEP then break end
      i = i + 1
    end
    UPTO = upto
  end
  -- (our keys given a frame at a time, as the client gives them: a stack handed them all at once runs ahead of its attacker)
  R.stacks[us].inputs = ""
  viewAt = function() return nil end
  match = Match.createFromReplay(ReplayV3.createFromTable(R, false))
  a = match.stacks[us]
  a.is_local = true
  countRises()
  for _, s in ipairs(match.stacks) do s:setMaxRunsPerFrame(1) end
  match:start()
  pressedBefore = {}
  for i = 1, upto do
    if a:game_ended() then break end
    local key = all:sub(i, i)
    pressedBefore[i] = { key, a.clock }
    watch(i, key)
    a:receiveConfirmedInput(key)
    match:run()
    if TRACE and a.clock >= TRACE then io.stderr:write(string.format("BPTRACE clock %d health %s stop %s pre %s\n", a.clock, tostring(a.health),
      tostring(a.stop_time), tostring(a.pre_stop_time))) end
  end
  -- (a saved game stopped still playing -- "alive" in its case -- rebuilds to its end alive; any other, to its loss on its last frame)
  if REBUILD and not (a:game_ended() == not CASE.alive and a.clock == #all) then
    first = { a.clock, string.format("our stack %s at clock %d of the replay's %d", a:game_ended() and "lost" or "alive", a.clock, #all) }
  end
end

local function rebuildLive()
  local P, LEVEL = CASE.attacks, CASE.level or 10
  -- a frame's fields, side by side, nine a side after the frame number: ours the replay's `mine`, the opponent the other
  local US, THEM = ((R.mine or 1) - 1) * 9, (2 - (R.mine or 1)) * 9
  local ROW, COL, GRID, STOP = US + 6, US + 7, US + 8, THEM + 4

  -- the replay's grid: rows top first, '|' between; a cell '.' or colour+state+4
  local function cellsOf(g)
    local rows = {}
    for r in (g .. "|"):gmatch("([^|]*)|") do rows[#rows + 1] = r end
    local out, n = {}, #rows
    for i, row in ipairs(rows) do
      local rr, j, c = n - i, 1, 1
      out[rr] = {}
      while j <= #row do
        local ch = row:sub(j, j)
        if ch == "." then out[rr][c] = "."; j = j + 1 else out[rr][c] = row:sub(j, j + 5); j = j + 6 end
        c = c + 1
      end
    end
    return out, n
  end
  local byFrame = {}
  for _, f in ipairs(R.frames) do byFrame[f[1]] = f end
  local function gridAt(fr) return cellsOf(R.grids[byFrame[fr][GRID] + 1]) end

  -- THE ROWS: the starting board top row first, then each row the replay shows rising into row 0
  local g1 = gridAt(1)
  local buf = {}
  for r = 7, 0, -1 do for c = 1, 6 do local v = g1[r] and g1[r][c] or "."; buf[#buf + 1] = v == "." and "0" or v:sub(1, 1) end end
  local last = table.concat(buf, "", #buf - 5)
  for _, f in ipairs(R.frames) do
    local g = gridAt(f[1]); local s = {}
    for c = 1, 6 do local v = g[0][c]; s[#s + 1] = v == "." and "0" or v:sub(1, 1) end
    s = table.concat(s)
    if s ~= last then for k = 1, 6 do buf[#buf + 1] = s:sub(k, k) end; last = s end
  end
  local startRows = table.concat(buf, "", 1, 42)   -- rows 7..1
  local risen = table.concat(buf, "", 43)          -- row 0 at the start, then each risen row
  -- THE GARBAGE'S COLOURS: each row of garbage matched turns into the colours the replay shows it with (a matched garbage cell's sixth
  -- character), a row of the source's garbage buffer for each row converted, in the order the engine takes them (checkMatches
  -- convertGarbagePanels: by frame, then rows upward); the columns no garbage was in are never read
  local gbuf = {}
  do
    local prevM = {}
    for _, f in ipairs(R.frames) do
      local rows = {}
      for r in (R.grids[f[GRID] + 1] .. "|"):gmatch("([^|]*)|") do rows[#rows + 1] = r end
      local n, nowM, byRow = #rows, {}, {}
      for i, row in ipairs(rows) do
        local rr, j, c = n - i, 1, 1
        while j <= #row do
          local ch = row:sub(j, j)
          if ch == "." then j = j + 1 else
            if (ch == "g" or ch == "G") and row:sub(j + 1, j + 1) == "m" then
              local key, col = rr * 8 + c, row:sub(j + 5, j + 5)
              nowM[key] = true
              if not prevM[key] and col:match("[1-8]") then byRow[rr] = byRow[rr] or {}; byRow[rr][c] = col end
            end
            j = j + 6
          end
          c = c + 1
        end
      end
      local rs = {}
      for r in pairs(byRow) do rs[#rs + 1] = r end
      table.sort(rs)
      for _, r in ipairs(rs) do local t = {}; for c = 1, 6 do t[c] = byRow[r][c] or "1" end; gbuf[#gbuf + 1] = table.concat(t) end
      prevM = nowM
    end
  end
  local src = GeneratorSource(1, false)
  local clone0 = src.clone
  src.clone = function(self, stack)
    local s = clone0(self, stack)
    s.panelBuffer = startRows .. risen
    s.garbagePanelBuffer = table.concat(gbuf) .. s.garbagePanelBuffer
    return s
  end

  local mode = GameModes.getPreset(GameModes.IDs.ONE_PLAYER_TRAINING)
  match = Match(src, mode.matchRules)
  a = match:createStackWithSettings(LevelPresets.getModern(LEVEL), true, "controller")
  countRises()
  a:setMaxRunsPerFrame(1)
  local foe = match:createSimulatedStackWithSettings(P)
  foe:setMaxRunsPerFrame(1)
  match:addTarget(foe, a)
  match:start()

  -- our inputs: the cursor's move into each frame's position, the swaps on their frames
  -- (a swap: cells at the cursor's row and its two columns turning to the swapping state on a frame, the press the frame before -- the
  -- replay's own swap list holds only the swaps its decisions logged)
  local swaps = {}
  do
    local prev
    for fr = 1, #R.frames do
      local f = byFrame[fr]
      if f then
        local g = gridAt(fr)
        local p = byFrame[fr - 2]
        if prev and p then
          local r, c = p[ROW], p[COL]
          local function sw(gg, cc) local v = gg[r] and gg[r][cc]; return v and v ~= "." and v:sub(2, 2) == "s" end
          local function cell(gg, cc) return gg[r] and gg[r][cc] or "." end
          local new = (sw(g, c) and not sw(prev, c)) or (sw(g, c + 1) and not sw(prev, c + 1))
          local moved = cell(g, c):sub(1, 1) == cell(prev, c + 1):sub(1, 1) and cell(g, c + 1):sub(1, 1) == cell(prev, c):sub(1, 1) and cell(prev, c):sub(1, 2) ~= cell(prev, c + 1):sub(1, 2)
          -- (or the cell swapping says which way it came -- its sixth character, R from the right, L from the left: a cell left empty
          -- that a falling panel fills the next frame shows no colours traded)
          local came = (sw(g, c) and cell(g, c):sub(6, 6) == "R") or (sw(g, c + 1) and cell(g, c + 1):sub(6, 6) == "L")
          if new and (moved or came) then swaps[fr - 1] = true end
        end
        prev = g
      end
    end
  end
  -- our manual raises: a raise pressed on a frame acts on that frame -- the stop time put
  -- to 0 from more than 1, or the displacement falling two frames running (the passive rise falls at most one each
  -- SPEED_TO_RISE_TIME / 16, 2.9 frames or more) -- pressed where ours is not raising already
  local DISP, STOPU = US + 10, US + 4
  local function fell(fr)
    local f, p = byFrame[fr], byFrame[fr - 1]
    if not f or not p then return false end
    return f[DISP] == p[DISP] - 1 or (p[DISP] <= 1 and f[DISP] == 16)
  end
  local function raisedOn(fr)
    local f, p = byFrame[fr], byFrame[fr - 1]
    if not f or not p then return false end
    return (p[STOPU] > 1 and f[STOPU] == 0) or (fell(fr) and fell(fr + 1))
  end
  local function keyFor(fr)
    local f, p = byFrame[fr], byFrame[fr - 1]
    if not f or not p then return K.idle end
    local v = 0
    if f[ROW] > p[ROW] then v = v + 8 elseif f[ROW] < p[ROW] then v = v + 4 end   -- up / down
    if f[COL] > p[COL] then v = v + 1 elseif f[COL] < p[COL] then v = v + 2 end   -- right / left
    if swaps[fr] then v = v + 16 end
    if raisedOn(fr) and not fell(fr - 1) then v = v + 32 end   -- (a raise begun)
    return K.base64encode[v + 1]
  end
  local function ours(stack)
    local out = {}
    for r = 0, 13 do
      out[r] = {}
      for c = 1, 6 do
        local p = stack.panels[r] and stack.panels[r][c]
        local ST = { normal = "n", swapping = "s", matched = "m", popping = "p", popped = "x", landing = "l", hovering = "h", falling = "f", dimmed = "d", dead = "e" }
        if not p or (p.color == 0 and not p.isGarbage) then out[r][c] = "."
        else out[r][c] = (p.isGarbage and "g" or tostring(p.color)) .. (ST[p.state] or "?") end
      end
    end
    return out
  end
  -- THE OPPONENT AS GAMBIT SAW IT: the replay's other board each frame (the last one past its end) -- its height, the row four of its six
  -- columns reach, topped out, its stop -- as the view a live game ships (GambitNative opponentOf), so the modes change as the game's did
  local lastFoe
  onWayAt = function(fr)
    local f = byFrame[fr] or lastFoe
    local q = f and R.queues[f[THEM + 9] + 1] or ""
    local n = 0
    for kind, h in q:gmatch("([st]%d*):%d+x(%d+)") do n = n + tonumber(h) end
    return n
  end
  viewAt = function(fr, clock)
    local f = byFrame[fr] or lastFoe
    if not f then return nil end
    lastFoe = f
    -- (measured as the live client measures it, GambitNative opponentOf: a column's height the cells it holds that count -- a panel, or
    -- garbage not falling -- the board's the fourth tallest; topped out a counting cell in the top row, Stack:isToppedOut)
    local g = cellsOf(R.grids[f[THEM + 8] + 1])
    local hs, topped = {}, false
    for c = 1, 6 do
      local h = 0
      for r = 1, 12 do
        local v = g[r] and g[r][c]
        if v and v ~= "." and not ((v:sub(1, 1) == "g" or v:sub(1, 1) == "G") and v:sub(2, 2) == "f") then h = h + 1; if r == 12 then topped = true end end
      end
      hs[c] = h
    end
    table.sort(hs, function(x, y) return x > y end)
    local top4 = topped and 12 or hs[4]
    return { seen = clock, out = topped, top = top4, top4 = top4, stop = f[STOP] }
  end
  -- (each frame's keys as the live game pressed them, on the stack's clock: Gambit takes over with the window they left it -- where the
  -- replay lists our presses (an: the frames a swap key and a direction key went down), those, each one action as the input budget
  -- counts it (a direction key, up and down in turn, so two on frames running are two); else the keys read off the cursor and swaps,
  -- which miss a press that moved nothing)
  local liveKey
  do
    local A = type(R.an) == "table" and R.an[(R.mine or 1)] or nil
    if type(A) == "table" and type(A.sw) == "table" and type(A.mv) == "table" then
      local sw, mv, turn = {}, {}, 0
      for _, e in ipairs(A.sw) do sw[e] = true end
      for _, e in ipairs(A.mv) do mv[e] = (mv[e] or 0) + 1 end
      liveKey = function(fr)
        local v = sw[fr] and 16 or 0
        if mv[fr] then turn = 1 - turn; v = v + (turn == 1 and 8 or 4) end
        return K.base64encode[v + 1]
      end
    end
  end
  pressedBefore = {}
  for fr = 1, UPTO do
    local f = byFrame[fr - 1]
    if f and fr > 2 then a.cur_row, a.cur_col = f[ROW], f[COL] end
    local key = liveKey and liveKey(fr - 1) or keyFor(fr - 1)
    pressedBefore[#pressedBefore + 1] = { key, a.clock }
    watch(fr, key)
    a:receiveConfirmedInput(K.base64encode[(swaps[fr] and 16 or 0) + ((raisedOn(fr) and not a.manual_raise) and 32 or 0) + 1])
    match:run()
    local g = gridAt(fr); local o = ours(a)
    for r = 0, 13 do for c = 1, 6 do
      local rv = g[r] and g[r][c] or "."; local ov = o[r][c]
      local rc = rv == "." and "." or rv:sub(1, 1)
      if rc ~= ov:sub(1, 1) and not first then first = { fr, string.format("row %d col %d: replay %s ours %s", r, c, rc, ov) } end
    end end
    if first then break end
  end
end
if R.replayVersion then rebuildSaved() else rebuildLive() end
-- THE BREAKPOINT: from BP_T0 on Gambit plays the stack (GambitNative.lua, libgambit.so in GC_GAMBIT_DIR) to BP_T1 at the game's own
-- pace, sixty frames a second, the opponent's attacks still coming on their frames
local T0, T1 = UPTO, tonumber(os.getenv("BP_T1") or "") or CASE.t1
if T0 and T1 and not first and not REBUILD then
  if bot then bot.ownInputs = true
  else newBot(); for _, k in ipairs(pressedBefore) do bot.inputs:press(k[1], k[2]) end end
  tell(T0)
  local fr, t0, pressed = T0, socket.gettime(), 0
  while fr < T1 and not a:game_ended() do
    fr = fr + 1
    pace(t0 + (fr - T0) / 60)
    local ch = ask(fr)
    if IDLE and fr <= IDLE then ch = K.idle end
    if ch ~= K.idle then pressed = pressed + 1 end
    a:receiveConfirmedInput(ch)
    match:run()
    if fr % 1800 == 0 then saveGame() end
    if TRACE and a.clock >= TRACE then io.stderr:write(string.format("BPTRACE clock %d fr %d health %s stop %s pre %s ended %s\n", a.clock, fr,
      tostring(a.health), tostring(a.stop_time), tostring(a.pre_stop_time), tostring(a:game_ended()))) end
  end
  bot:endMatch()
  saveGame()
  print(string.format("breakpoint %d..%d: %s at frame %d, %d frames with keys", T0, T1, a:game_ended() and "LOST" or "survived", fr, pressed))
  os.exit(a:game_ended() and 1 or 0)
end
if first then print(string.format("breakpoint: the rebuild differs at frame %d, %s", first[1], first[2])); os.exit(2) end
print("breakpoint: the rebuild matches the replay to frame " .. a.clock)
