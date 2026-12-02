-- A LIVE GAME AT ITS BREAKPOINT: the game rebuilt in the server's engine from its replay page (ranmaru-stats) -- its starting board and
-- the rows it rose, the opponent's attacks as a simulated sender on their frames, our own recorded cursor and swaps -- each frame's
-- board held to the replay's up to the case's t0; from t0 Gambit (GambitNative.lua beside the libgambit.so in GC_GAMBIT_DIR) plays
-- the stack to t1 at the game's pace, with the input window our recorded keys left it. Exits 0 survived, 1 lost, 2 the rebuild differs
-- from the replay before t0. BP_REBUILD=1 only rebuilds, to the case's loss (breakpoint.sh check).
--
--   (in a panel-game checkout with its LUA_PATH; GC_GAMBIT_WORDS from words.js, GC_GAMBIT_LUA the Lua beside the build)
--   luajit <GameCreator>/games/the-game/ai/gambit/lua/breakpoint.lua <case.json>   (eval/breakpoints/: replay, level, t0, t1, attacks)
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
do local f = assert(io.popen("gunzip -c '" .. caseDir .. "/" .. CASE.replay .. "'")); R = json.decode(f:read("*a")); f:close() end
local REBUILD = os.getenv("BP_REBUILD") == "1"
local P, LEVEL = CASE.attacks, CASE.level or 10
local UPTO = REBUILD and (CASE.lost or R["end"]) or tonumber(os.getenv("BP_T0") or "") or CASE.t0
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
      if ch == "." then out[rr][c] = "."; j = j + 1 else out[rr][c] = row:sub(j, j + 1); j = j + 6 end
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
local src = GeneratorSource(1, false)
local clone0 = src.clone
src.clone = function(self, stack)
  local s = clone0(self, stack)
  s.panelBuffer = startRows .. risen
  return s
end

local mode = GameModes.getPreset(GameModes.IDs.ONE_PLAYER_TRAINING)
local match = Match(src, mode.matchRules)
local a = match:createStackWithSettings(LevelPresets.getModern(LEVEL), true, "controller")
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
        local moved = cell(g, c):sub(1, 1) == cell(prev, c + 1):sub(1, 1) and cell(g, c + 1):sub(1, 1) == cell(prev, c):sub(1, 1) and cell(prev, c) ~= cell(prev, c + 1)
        if new and moved then swaps[fr - 1] = true end
      end
      prev = g
    end
  end
end
local function keyFor(fr)
  local f, p = byFrame[fr], byFrame[fr - 1]
  if not f or not p then return K.idle end
  local v = 0
  if f[ROW] > p[ROW] then v = v + 8 elseif f[ROW] < p[ROW] then v = v + 4 end   -- up / down
  if f[COL] > p[COL] then v = v + 1 elseif f[COL] < p[COL] then v = v + 2 end   -- right / left
  if swaps[fr] then v = v + 16 end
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
local first
-- (each frame's keys as the live game pressed them, on the stack's clock: Gambit takes over with the window they left it)
local pressedBefore = {}
for fr = 1, UPTO do
  local f = byFrame[fr - 1]
  if f and fr > 2 then a.cur_row, a.cur_col = f[ROW], f[COL] end
  pressedBefore[#pressedBefore + 1] = { keyFor(fr - 1), a.clock }
  a:receiveConfirmedInput(swaps[fr] and K.swap or K.idle)
  match:run()
  local g = gridAt(fr); local o = ours(a)
  for r = 0, 13 do for c = 1, 6 do
    local rv = g[r] and g[r][c] or "."; local ov = o[r][c]
    local rc = rv == "." and "." or rv:sub(1, 1)
    if rc ~= ov:sub(1, 1) and not first then first = { fr, r, c, rc, ov } end
  end end
  if first then break end
end
-- THE OPPONENT AS GAMBIT SAW IT: the replay's other board each frame (the last one past its end) -- its height, the row four of its six
-- columns reach, topped out, its stop -- as the view a live game ships (GambitNative opponentOf), so the modes change as the game's did
local lastFoe
local function viewAt(fr, clock)
  local f = byFrame[fr] or lastFoe
  if not f then return nil end
  lastFoe = f
  local g = cellsOf(R.grids[f[THEM + 8] + 1])
  local h = {}
  for c = 1, 6 do local top = 0 for r = 1, 13 do local v = g[r] and g[r][c]; if v and v ~= "." then top = r end end; h[c] = top end
  local sorted = { unpack(h) }; table.sort(sorted, function(x, y) return x > y end)
  local top = sorted[1]
  return { seen = clock, out = top >= 12, top = top, top4 = sorted[4], stop = f[STOP] }
end
-- THE BREAKPOINT: from BP_T0 on Gambit plays the stack (GambitNative.lua, libgambit.so in GC_GAMBIT_DIR) to BP_T1 at the game's own
-- pace, sixty frames a second, the opponent's attacks still coming on their frames
local T0, T1 = tonumber(os.getenv("BP_T0") or "") or CASE.t0, tonumber(os.getenv("BP_T1") or "") or CASE.t1
if T0 and T1 and not first and not REBUILD then
  local here = debug.getinfo(1, "S").source:match("^@(.*)/[^/]*$") or "."
  local G = dofile((os.getenv("GC_GAMBIT_LUA") or here) .. "/GambitNative.lua")
  local bot = G.new({})
  bot:startMatch(a, match)
  for _, k in ipairs(pressedBefore) do bot.inputs:press(k[1], k[2]) end
  local socket = require("socket")
  local fr, t0, pressed = T0, socket.gettime(), 0
  while fr < T1 and not a:game_ended() do
    fr = fr + 1
    local due = t0 + (fr - T0) / 60
    while socket.gettime() < due do socket.sleep(0.001) end
    local ch = bot:input(a, match.garbageSources[a], viewAt(fr, a.clock))
    if ch ~= K.idle then pressed = pressed + 1 end
    a:receiveConfirmedInput(ch)
    match:run()
  end
  bot:endMatch()
  print(string.format("breakpoint %d..%d: %s at frame %d, %d frames with keys", T0, T1, a:game_ended() and "LOST" or "survived", fr, pressed))
  os.exit(a:game_ended() and 1 or 0)
end
if first then print(string.format("breakpoint: the rebuild differs at frame %d row %d col %d: replay %s ours %s", first[1], first[2], first[3], first[4], first[5])); os.exit(2) end
print("breakpoint: the rebuild matches the replay to frame " .. UPTO)
