# from_replay.py REPLAY.json.gz NAME OUT.json [SIDE (0 or 1; default the replay's own, mine - 1)]: the garbage a live game (ranmaru-stats replay data) sent to our side, as a Panel Attack training attack file -- training.sh plays it as a pattern of its own
import gzip, json, re, sys, collections
def parse(q):
    items = []
    for it in filter(None, q.split(';')):
        st, sz = it.split(':')
        m = re.match(r'(\d+)x(\d+)([a-z])', sz)
        items.append((st[0], int(m.group(1)), int(m.group(2)), m.group(3)))
    return items

# The attacks on their sender's frames: a block shows in our queue the frame after it is sent, so every time is one before the frame
# it first shows -- a combo when one more of its size shows, a chain's link when its staged block grows a row, the chain's end when its
# block leaves staging for the telegraph. Rebuilt this way the game matches the replay frame for frame (breakpoints/, breakpoint.lua).
def attacks(d, side):
    Q, F = d['queues'], d['frames']
    pats = []; prevC = collections.Counter(); chain = None; prevq = None
    for f in F:
        fr = f[0]; q = Q[f[1 + side * 9 + 7]]
        if q == prevq: continue
        prevq = q; items = parse(q)
        staged = [it for it in items if it[0] == 's' and it[3] == 'c']
        if staged:
            h = max(it[2] for it in staged)
            if chain is None: chain = {'links': [fr - 1] * h}
            elif h > len(chain['links']): chain['links'] += [fr - 1] * (h - len(chain['links']))
        elif chain is not None:
            pats.append({'chain': chain['links'], 'chainEndTime': fr - 1}); chain = None
        C = collections.Counter((w, h, k) for st, w, h, k in items if k != 'c')
        for key, c in C.items():
            for _ in range(c - prevC.get(key, 0)):
                pats.append({'width': key[0], 'height': key[1], 'startTime': fr - 1, 'metal': key[2] == 'm'})
        prevC = C
    if chain is not None: pats.append({'chain': chain['links'], 'chainEndTime': F[-1][0]})
    pats.sort(key=lambda p: p.get('startTime', p.get('chain', [0])[0]))
    return {'delayBeforeStart': 0, 'delayBeforeRepeat': 100000, 'attackPatterns': pats}

if __name__ == '__main__':
    src, name, out = sys.argv[1], sys.argv[2], sys.argv[3]
    d = json.load(gzip.open(src))
    side = int(sys.argv[4]) if len(sys.argv) > 4 else d.get('mine', 1) - 1
    pat = dict({'name': name}, **attacks(d, side)); pats = pat['attackPatterns']
    json.dump(pat, open(out, 'w'), indent=1)
    n = collections.Counter('chain' if 'chain' in p else ('metal' if p['metal'] else 'combo') for p in pats)
    print(name, len(pats), dict(n), 'last at', max(p.get('startTime', p.get('chainEndTime', 0)) for p in pats))
