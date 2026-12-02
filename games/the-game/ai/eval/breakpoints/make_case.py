# A LIVE DEATH AS A BREAKPOINT CASE.
#   python3 make_case.py ID T0 LIVE_BUILD [NOTE]
# fetches the game's replay from ranmaru-stats (replay_<ID>.json.gz, kept here as <ID>.replay.json.gz) and writes <ID>.json: our level,
# the frame we lost, the opponent's attacks on their frames (training-patterns/from_replay.py), the build that played it live, and the
# window -- Gambit takes over at T0 and plays ten seconds, and a second past the loss at least. T0 is the frame just before the decision that lost it:
# Gambit takes over with none of its own plans, so a takeover well before that decision plays a different game and the death does not
# come back. Then, from games/the-game/ai/gambit:
#   ./breakpoint.sh check ID                  the rebuild matches the replay frame for frame to the loss
#   ./breakpoint.sh ID LIVE_BUILD here        the live build loses the window (the death replicated) and the fix survives it
import gzip, json, os, subprocess, sys
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(here, '..', 'training-patterns'))
from from_replay import attacks

gid, t0, live = sys.argv[1], int(sys.argv[2]), sys.argv[3]
note = sys.argv[4] if len(sys.argv) > 4 else ''
rp = os.path.join(here, gid + '.replay.json.gz')
if not os.path.exists(rp):
    subprocess.run(['curl', '-sSfL', '-o', rp, 'https://ranmaru-stats-data.pages.dev/data/replay_%s.json.gz' % gid], check=True)
d = json.load(gzip.open(rp))
side = d.get('mine', 1) - 1
lost = d['end']
assert 0 < t0 < lost, 'T0 %d is not inside the game (lost at %d)' % (t0, lost)
case = {
    'game': gid,
    'note': note or 'lost to %s %s, level %d, %d s' % (d['opp'], d['date'], d['lv'][side], d['secs']),
    'replay': gid + '.replay.json.gz',
    'live': live,
    'level': d['lv'][side],
    't0': t0,
    't1': max(t0 + 600, lost + 60),
    'lost': lost,
    'attacks': attacks(d, side),
}
json.dump(case, open(os.path.join(here, gid + '.json'), 'w'), indent=1)
print('%s: level %d, lost at %d, %d attacks, window %d..%d, live build %s' % (gid, case['level'], lost, len(case['attacks']['attackPatterns']), t0, case['t1'], live))
