-- breakpoint.lua's saved-replay rebuild, checked both ways: a training match played to its loss on random keys (no bot: the keys are
-- only something to rebuild) is saved as the client saves a game (Match:createNewReplay, ReplayV3.finalizeReplay), and the rebuild must
-- end lost on the replay's own last frame; the same replay with raise held for 300 frames (a game that tops out sooner) must be reported
-- as differing -- a saved replay keeps no boards, so the frame it was lost on is what a rebuild is held to.
--   (in a panel-game checkout with its LUA_PATH)  luajit <GameCreator>/games/the-game/ai/gambit/lua/breakpoint.test.lua
require("bot.headlessBoot")
do local l = require("common.lib.logger"); l.setLogLevel(l.levels.ERROR) end
local json = require("common.lib.dkjson")
local Match = require("common.engine.Match")
require("common.engine.checkMatches")
local GameModes = require("common.data.GameModes")
local LevelPresets = require("common.data.LevelPresets")
local GeneratorSource = require("common.engine.GeneratorSource")
local ReplayV3 = require("common.data.ReplayV3")
local IC = require("common.data.InputCompression")
local K = require("common.data.KeyDataEncoding")

local here = debug.getinfo(1, "S").source:match("^@(.*)/[^/]*$")
local dir = here .. "/../../eval/breakpoints/out/test"
os.execute("mkdir -p '" .. dir .. "'")

-- (round.lua's factory: upstream's training attacker, 6x2 blocks)
local patterns = {}
for i = 1, 50 do patterns[i] = { width = 6, height = 2, startTime = i, metal = false, chain = false, endsChain = false } end
local mode = GameModes.getPreset(GameModes.IDs.ONE_PLAYER_TRAINING)
local match = Match(GeneratorSource(4242, true), mode.matchRules)
local stack = match:createStackWithSettings(LevelPresets.getModern(10), true, "controller")
local attacker = match:createSimulatedStackWithSettings({ delayBeforeStart = 150, delayBeforeRepeat = 900, attackPatterns = patterns }, nil)
table.insert(match.garbageTargets[#match.stacks], stack)
table.insert(match.garbageSources[stack], attacker)
for _, s in ipairs(match.stacks) do s:setMaxRunsPerFrame(1) end
match:start()
math.randomseed(7)
local KEYS = { 1, 2, 3, 5, 9, 17 }   -- idle, right, left, down, up, swap (KeyDataEncoding bits + 1)
while not stack:game_ended() and stack.clock < 30000 do
  stack:receiveConfirmedInput(K.base64encode[KEYS[math.random(#KEYS)]])
  match:run()
end
assert(stack:game_ended(), "breakpoint.test: random keys did not lose in 30000 frames")
local lost = stack.clock

local function save(replay, name)
  local f = assert(io.popen("gzip -c > '" .. dir .. "/" .. name .. ".replay.json.gz'", "w"))
  f:write(json.encode(replay, ReplayV3.keyOrder)); f:close()
  local c = assert(io.open(dir .. "/" .. name .. ".json", "w"))
  c:write(json.encode({ game = name, replay = name .. ".replay.json.gz", t0 = math.max(1, lost - 300), t1 = lost + 60, lost = lost })); c:close()
  return dir .. "/" .. name .. ".json"
end
local replay = match:createNewReplay()
ReplayV3.finalizeReplay(match, replay)
local good = save(replay, "saved")
-- (raise held from frame 100 to 400)
local all = IC.decompressInputString2(replay.stacks[1].inputs)
local RAISE = K.base64encode[33]
local at = 100
replay.stacks[1].inputs = IC.compressInputString(all:sub(1, at - 1) .. string.rep(RAISE, 300) .. all:sub(at + 300))
local bad = save(replay, "saved_changed")

local function rebuild(case)
  local p = assert(io.popen("BP_REBUILD=1 luajit '" .. here .. "/breakpoint.lua' '" .. case .. "' 2>&1"))
  local out = p:read("*a"); p:close()
  return out
end
local ok, fails = rebuild(good), 0
if not ok:find("matches the replay to frame " .. lost, 1, true) then print("FAIL the saved replay: " .. ok); fails = fails + 1 end
local no = rebuild(bad)
if not no:find("differs", 1, true) then print("FAIL the changed replay was not caught: " .. no); fails = fails + 1 end
print(string.format("breakpoint.test: %s (a game lost at %d rebuilt to its loss; raise held from %d caught)", fails == 0 and "ok" or "FAILED", lost, at))
os.exit(fails == 0 and 0 or 1)
