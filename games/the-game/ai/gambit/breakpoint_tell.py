# THE GAME TOLD TO GAMBIT AT A BREAKPOINT'S TAKEOVER -- patched into a build's source by breakpoint.sh, never into a build the games play:
#   python3 breakpoint_tell.py GAMBIT_DIR
# adds gn_tell(n, seq, opener, openerAt) to libgambit.so: the line the game had in progress at the takeover (its swaps still to press,
# row*8+col in the rows of the board as it stands, 0 of them: none), carried by the next decision as the game carried it (decide.c
# carryInto), and the opener's state (0 played out at openerAt, 1 on with its line in progress, 2 on with none). A build already patched
# is left as it is; one the patch does not fit says so and exits 1, and is built without it.
import os, sys

d = sys.argv[1]
dec, nat = os.path.join(d, 'decide.c'), os.path.join(d, 'native.c')
ds, ns = open(dec).read(), open(nat).read()
if 'toldInto' in ds and 'gn_tell' in ns:
    sys.exit(0)
RANKED = 'static int ranked(const Read *R, const Found *S) {'
CARRIED = '    if (R->guides.n && (ccPre = carriedCand(R, &ckPre, &cwaitPre)))'
if ds.count(RANKED) != 1 or ds.count(CARRIED) != 1 or 'static int carryInto(Carry *C' not in ds:
    print('breakpoint_tell: the patch does not fit %s' % d, file=sys.stderr)
    sys.exit(1)
ds = ds.replace(RANKED, 'static void toldInto(const Read *R);   // (breakpoint_tell.py)\n' + RANKED)
ds = ds.replace(CARRIED, '    toldInto(R);\n' + CARRIED)
ds += '''
// (breakpoint_tell.py: the line told at a replay's takeover, carried by the decision after it as the game carried it)
static int32_t toldN = -1, toldSeq[MAXLINE];
static void toldInto(const Read *R) {
  int n = toldN; toldN = -1;
  if (n <= 0 || !R->guides.n) return;
  Cand c; static Judge J;
  if (!candOf(&c, PLAY_CARRY, toldSeq, n, -1, 0) || !judgeCand(R, &c, &J)) return;
  memset(&theCarry, 0, sizeof theCarry);
  carryInto(&theCarry, R, &J, -1, 0);
}
'''
ns += '''
// (breakpoint_tell.py: the game told at a replay's takeover -- the line in progress, the opener's state)
void gn_tell(int n, const int32_t *seq, int opener, int openerAtClock) {
  toldN = n < 0 ? -1 : n > MAXLINE ? MAXLINE : n;
  for (int i = 0; i < toldN; i++) toldSeq[i] = seq[i];
  if (opener == 0) { openerOver = 1; openerAt = openerAtClock; }
  else if (opener == 1) opLineOn = 1;
}
'''
open(dec, 'w').write(ds)
open(nat, 'w').write(ns)
