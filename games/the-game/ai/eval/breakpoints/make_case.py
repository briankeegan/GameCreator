# A LOST GAME AS A BREAKPOINT CASE.
#   python3 make_case.py ID T0 LIVE_BUILD [NOTE]                       a live game: its replay fetched from ranmaru-stats
#   python3 make_case.py --saved REPLAY ID T0 BUILD [NOTE]              a gambit-24 game: its replay-N.json.gz, the settings it played under
#                                                                       read from the replay-N.env beside it
#   python3 make_case.py --alive --saved ...                            the same, of a game stopped still playing (its rebuild ends alive)
# A live game's replay is kept here as <ID>.replay.json.gz and rebuilt from our recorded boards: our level, the frame we lost, the
# opponent's attacks on their frames (training-patterns/from_replay.py). A saved game is the engine's own record, rebuilt from our
# inputs. Either way <ID>.json names the build that lost it and the window: Gambit takes over at T0 (under 0: that many frames before
# the loss) and plays ten seconds, and a second past the loss at least. T0 is the frame just before the decision that lost the game: Gambit takes over with none of its own plans,
# so a takeover well before that decision plays a different game and the death does not come back. Then, from games/the-game/ai/gambit:
#   ./breakpoint.sh check ID             the rebuild matches the replay to the loss
#   ./breakpoint.sh ID LIVE_BUILD here   the build that lost it loses the window (the death replicated) and the fix survives it
import gzip, json, os, shutil, subprocess, sys
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(here, '..', 'training-patterns'))
from from_replay import attacks

# a ReplayV3 stack's inputs, one key a frame (common/data/InputCompression.lua decompressInputString2): a key and its count, or a run of
# keys in parentheses taken as they are
def inputs(s):
    out, i = [], 0
    while i < len(s):
        if s[i] == '(':
            j = s.index(')', i); out.append(s[i + 1:j]); i = j + 1
        else:
            j = i + 1
            while j < len(s) and s[j].isdigit(): j += 1
            out.append(s[i] * int(s[i + 1:j] or 1)); i = j
    return ''.join(out)

def window(t0, lost):
    if t0 < 0: t0 = lost + t0   # (a T0 under 0: that many frames before the loss)
    assert 0 < t0 < lost, 'T0 %d is not inside the game (lost at %d)' % (t0, lost)
    return {'t0': t0, 't1': max(t0 + 600, lost + 60), 'lost': lost}

args = sys.argv[1:]
alive = '--alive' in args   # (a saved game stopped still playing: its rebuild ends alive, breakpoint.lua)
if alive: args.remove('--alive')
if args and args[0] == '--saved':
    src, gid, t0, build = args[1], args[2], int(args[3]), args[4]
    note = args[5] if len(args) > 5 else ''
    rp = os.path.join(here, gid + '.replay.json.gz')
    # (kept without its displayHistory -- the replay viewer's frames, nine tenths of it, which the rebuild never reads and the rebuild's
    # JSON decoder spends seconds on)
    d = json.load(gzip.open(src))
    d.pop('displayHistory', None)
    with gzip.open(rp, 'wt') as f: json.dump(d, f, separators=(',', ':'))
    us = next(i for i, s in enumerate(d['stacks']) if s['stackType'] == 1)
    lost = len(inputs(d['stacks'][us]['inputs']))
    env, profile = {}, 'gambit.json'
    ef = src[:-len('.json.gz')] + '.env' if src.endswith('.json.gz') else None
    if ef and os.path.exists(ef):
        for line in open(ef):
            k, _, v = line.strip().partition('=')
            if k == 'PROFILE': profile = os.path.basename(v)
            elif k and v: env[k] = v
    # (switching's seed, as the game logged it -- GAMBITSEED in the survivor.log beside the replay: its modes played again)
    lg = os.path.join(os.path.dirname(src), 'survivor.log')
    if os.path.exists(lg):
        for line in open(lg, errors='replace'):
            if line.startswith('GAMBITSEED '): env['GC_GAMBIT_SWITCH_SEED'] = line.split()[1]; break
    # (THE GAME'S OWN LOG, for the takeover's telling (breakpoint.lua tell): each decision -- frame, the board it was judged on, mode
    # ("opener" while the opener is on, paused or not),
    # play, line, the ms it took, the frames after its own each swap's keys begin (ats=), the garbage cells its line breaks (broke=) --
    # and each swap pressed -- frame, row, column,
    # the decision whose line it was)
    log = {'d': [], 'm': []}
    if os.path.exists(lg):
        import re
        qs, seen = {}, set()
        for line in open(lg, errors='replace'):
            if line.startswith('GAMBITK '):
                m = re.match(r'GAMBITK (\d+) .* q=(\d+)', line)
                if m: qs.setdefault(int(m.group(1)), int(m.group(2)))
        for line in open(lg, errors='replace'):
            if line.startswith('GAMBITD '):
                m = re.match(r'GAMBITD (\d+) (.+?) play=(\S+)', line)
                if not m or int(m.group(1)) in seen: continue
                f = int(m.group(1)); seen.add(f); sq = re.search(r' seq=(\S+)', line); wm = re.search(r' wallMs=(\d+)', line)
                # (the opener on, paused under another mode's rules or not, wherever its chains are still counted: osum=)
                mode = 'opener' if ' osum=' in line else m.group(2)
                at = re.search(r' ats=(\S+)', line); bk = re.search(r' broke=(\d+)', line)
                log['d'].append([f, qs.get(f, f), mode, m.group(3), sq.group(1) if sq else '', int(wm.group(1)) if wm else 0, at.group(1) if at else '',
                                 int(bk.group(1)) if bk else 0])
            elif line.startswith('GAMBITM '):
                m = re.match(r'GAMBITM (\d+) (\d+),(\d+) .* q=(-?\d+)', line)
                if m: log['m'].append([int(m.group(1)), int(m.group(2)), int(m.group(3)), int(m.group(4))])
        log['d'].sort(); log['m'].sort()
    # (Gambit watches the ten seconds before the takeover, so it takes over with plans of its own: breakpoint.lua BP_SHADOW)
    case = dict({'game': gid, 'note': note or 'a gambit-24 game, lost at %d' % lost, 'replay': gid + '.replay.json.gz', 'live': build,
                 'profile': profile, 'env': env, 'shadow': -600, 'log': log}, **window(t0, lost))
else:
    gid, t0, build = args[0], int(args[1]), args[2]
    note = args[3] if len(args) > 3 else ''
    rp = os.path.join(here, gid + '.replay.json.gz')
    if not os.path.exists(rp):
        subprocess.run(['curl', '-sSfL', '-o', rp, 'https://ranmaru-stats-data.pages.dev/data/replay_%s.json.gz' % gid], check=True)
    d = json.load(gzip.open(rp))
    side = d.get('mine', 1) - 1
    case = dict({'game': gid, 'note': note or 'lost to %s %s, level %d, %d s' % (d['opp'], d['date'], d['lv'][side], d['secs']),
                 'replay': gid + '.replay.json.gz', 'live': build, 'level': d['lv'][side]}, **window(t0, d['end']))
    case['attacks'] = attacks(d, side)
if alive: case['alive'] = True
json.dump(case, open(os.path.join(here, gid + '.json'), 'w'), indent=1)
print('%s: lost at %d, window %d..%d, the build that lost it %s%s' % (gid, case['lost'], case['t0'], case['t1'], build,
      ', ' + ' '.join('%s=%s' % kv for kv in case.get('env', {}).items()) if case.get('env') else ''))
