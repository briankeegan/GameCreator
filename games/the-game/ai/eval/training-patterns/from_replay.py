# from_replay.py REPLAY.json.gz NAME OUT.json [SIDE]: the garbage a live game (ranmaru-stats replay data) sent to our side, as a Panel Attack training attack file -- training.sh plays it as a pattern of its own
import gzip, json, re, sys, collections
src, name, out = sys.argv[1], sys.argv[2], sys.argv[3]
side = int(sys.argv[4]) if len(sys.argv) > 4 else 0
d = json.load(gzip.open(src)); Q = d['queues']; F = d['frames']
def parse(q):
    items = []
    for it in filter(None, q.split(';')):
        st, sz = it.split(':')
        m = re.match(r'(\d+)x(\d+)([a-z])', sz)
        items.append((st[0], int(m.group(1)), int(m.group(2)), m.group(3)))
    return items
pats = []; prevC = collections.Counter(); chain = None; prevq = None
for f in F:
    fr = f[0]; q = Q[f[1 + side * 9 + 7]]
    if q == prevq: continue
    prevq = q; items = parse(q)
    # chains: the staged one grows a link at a time; it ends when it leaves the telegraph
    staged = [it for it in items if it[0] == 's' and it[3] == 'c']
    if staged:
        h = max(it[2] for it in staged)
        if chain is None: chain = {'links': [fr] * h}
        elif h > len(chain['links']): chain['links'] += [fr] * (h - len(chain['links']))
    elif chain is not None:
        pats.append({'chain': chain['links'], 'chainEndTime': fr}); chain = None
    # combos and metal: a block more of a size than the frame before is one sent
    C = collections.Counter((w, h, k) for st, w, h, k in items if k != 'c')
    for key, c in C.items():
        for _ in range(c - prevC.get(key, 0)):
            pats.append({'width': key[0], 'height': key[1], 'startTime': fr, 'metal': key[2] == 'm'})
    prevC = C
if chain is not None: pats.append({'chain': chain['links'], 'chainEndTime': F[-1][0]})
pats.sort(key=lambda p: p.get('startTime', p.get('chain', [0])[0]))
json.dump({'name': name, 'delayBeforeStart': 0, 'delayBeforeRepeat': 100000, 'attackPatterns': pats}, open(out, 'w'), indent=1)
n = collections.Counter('chain' if 'chain' in p else ('metal' if p['metal'] else 'combo') for p in pats)
print(name, len(pats), dict(n), 'last at', max(p.get('startTime', p.get('chainEndTime', 0)) for p in pats))
