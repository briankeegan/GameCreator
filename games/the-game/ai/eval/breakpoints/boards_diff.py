#!/usr/bin/env python3
"""boards_diff.py LOG MODE BUILD_A BUILD_B [--work N] [--keep DIR]

The game's own recorded boards, two builds, decision by decision.

A survivor.log keeps the last 128 boards its decisions were asked on (GAMBITL). A takeover replay (breakpoint.sh) is a different
game within one decision of its first frame, so it cannot say whether a build chooses differently on the board that lost the game.
This replays each recorded board in the test harness (gambit/test/main.c) on both builds and prints the decisions that differ:

  - a decision that carried a line in progress (play=carry, from=A:...) is replayed as the pair (board of A, the line as decided at
    A, the swaps pressed since; board of the decision) -- the harness's `putdown` mode, the line in hand;
  - a decision that put the line in hand down (it logs carryRest=, what was left of the line, and no from=) is replayed as the same
    pair, the line being the one the decision before it carried or began;
  - any other is replayed afresh -- the harness's `aim` mode.

The harness does not always hold the game's line: it hands on what its own fresh judging of the line keeps on the first board
(gb_replay_hand), and where that is no more than the swaps pressed it answers `ended 18` (decide.c, nothing left to judge) and ranks
the board without the line. Such a pair says what the board offers, not what the carry's judgment was; they are listed after the count.
(Run 28062 factory 4, 11631 -> 11675: 2 of the lineup's 4 swaps kept, 2 pressed. test/held.txt holds that carry directly.)

LOG is a game's survivor.log; MODE the harness's mode number (1 finish them, 2 fill; a decision logged in another mode, the opener's,
is skipped); BUILD_A and BUILD_B are commits of this repository. Each build's harness is compiled from `git archive` into a scratch
directory, its REPLAY_WORK set to --work (default 2,000,000: the search whole on most boards, as the sampled-board counts use).
The words are the live profile's (survivor-profiles/gambit.json through words.js of this checkout: words.js reads outside the archive).

Each differing decision prints both builds' answers: with a line in hand, what ended it (1: carried on; else the rank.c key or end
code), the play put first, and of the line put first its loss with the walk charged / the board's own loss / the list's entry met /
garbage cells broken / combo / walk / swaps (test/decide_check.c gb_putdown_last); afresh, the harness's `aim` record up to the move.

A fix is accepted on: it changes the decision at the frame the log names, and no other of the 128 for the worse.
`boards_diff.py --self-test` checks the log reading on a made-up log.
"""
import os, re, subprocess, sys, tempfile

MODES = {'time': 0, 'finish': 1, 'fill': 2, 'big': 3, 'pressure': 4, 'build': 5, 'opener': 6}


def field(line, key):
    m = re.search(r' ' + key + r'=([^ ]*)', line)
    return m.group(1) if m else None


def read_log(lines):
    """-> (boards by frame, first decision line by frame)"""
    boards, decs = {}, {}
    for l in lines:
        if l.startswith('GAMBITL '):
            boards[int(l.split()[1])] = l.rstrip('\n')
        elif l.startswith('GAMBITD '):
            decs.setdefault(int(l.split()[1]), l if l.endswith('\n') else l + '\n')
    return boards, decs


def plan(boards, decs, mode):
    """-> (pairs text, fresh text, counts): the putdown file and the aim log of the recorded boards decided in `mode`"""
    pairs, fresh, n = [], [], {'pairs': 0, 'fresh': 0, 'skipped': 0}
    for at in sorted(boards):
        d = decs.get(at)
        if not d:
            continue
        if MODES.get(d.split()[2], -1) != mode:
            n['skipped'] += 1
            continue
        play, frm, rest = field(d, 'play'), field(d, 'from'), field(d, 'seq')
        if not (play in ('carry', 'carry_wait') and frm) and field(d, 'carryRest'):
            # (the line in hand put down at this decision: it logs no from=, only what was left of the line -- carryRest=. The line is
            # the one the decision before it carried or began)
            prev = max((t for t in decs if t < at), default=None)
            dp = decs.get(prev) if prev is not None else None
            if dp and field(dp, 'seq'):
                frm = field(dp, 'from') or '%d:' % prev
                rest = field(d, 'carryRest')
        if frm and (play in ('carry', 'carry_wait') or field(d, 'carryRest')):
            a = int(frm.split(':')[0])
            da = decs.get(a)
            if a in boards and da and field(da, 'seq') and rest:
                sa, sb = field(da, 'seq').split(';'), rest.split(';')
                pressed = len(sa) - len(sb)
                if 0 <= pressed < len(sa) and sa[pressed:] == sb:
                    pairs.append('%d %s %d g GAMBITL %d %s\n%s\n' % (mode, ';'.join(sa), pressed, a, boards[a].split(' ', 2)[2], boards[at]))
                    n['pairs'] += 1
                    continue
        fresh.append('GAMBITQ %d %s\n' % (at, boards[at].split(' ', 2)[2]))
        n['fresh'] += 1
    fresh += [decs[at] for at in sorted(decs)]   # (aim reads each decision's enemy from the log's own lines)
    return ''.join(pairs), ''.join(fresh), n


def self_test():
    log = ['GAMBITL 100 C1:AAAA\n', 'GAMBITD 100 fill play=survive seq=5,4;3,5;1,4 enemy=1/0/0\n',
           'GAMBITL 113 C1:BBBB\n', 'GAMBITD 113 fill play=carry from=100:survive seq=3,5;1,4 enemy=1/0/0\n',
           'GAMBITD 113 fill play=hold enemy=1/0/0\n',
           'GAMBITL 130 C1:CCCC\n', 'GAMBITD 130 fill play=hold enemy=1/0/0\n',
           'GAMBITL 140 C1:DDDD\n', 'GAMBITD 140 opener play=hold enemy=1/0/0\n',
           'GAMBITL 150 C1:EEEE\n', 'GAMBITD 150 fill play=carry from=90:clear seq=1,1 enemy=1/0/0\n']
    boards, decs = read_log(log)
    pairs, fresh, n = plan(boards, decs, 2)
    assert n == {'pairs': 1, 'fresh': 3, 'skipped': 1}, n
    assert pairs == '2 5,4;3,5;1,4 1 g GAMBITL 100 C1:AAAA\nGAMBITL 113 C1:BBBB\n', pairs
    assert fresh.startswith('GAMBITQ 100 C1:AAAA\nGAMBITQ 130 C1:CCCC\nGAMBITQ 150 C1:EEEE\nGAMBITD 100 '), fresh
    assert 'play=hold enemy' not in fresh.split('GAMBITD 113')[1].split('\n')[0]   # (the first line of a frame is its decision)
    print('ok: boards_diff reads a log -- 1 pair with the line in hand, 3 afresh, 1 of another mode skipped')
    return 0


def build(root, commit, work, scratch, tag):
    src = os.path.join(scratch, tag)
    os.makedirs(src)
    ar = subprocess.Popen(['git', '-C', root, 'archive', commit, 'games/the-game/ai'], stdout=subprocess.PIPE)
    subprocess.check_call(['tar', '-x', '-C', src], stdin=ar.stdout)
    if ar.wait():
        sys.exit('boards_diff: no commit %s' % commit)
    gambit = os.path.join(src, 'games/the-game/ai/gambit')
    main = os.path.join(gambit, 'test/main.c')
    text = open(main).read()
    if not re.search(r'^#define REPLAY_WORK \d+', text, re.M):
        sys.exit('boards_diff: %s test/main.c has no REPLAY_WORK to set' % commit)
    open(main, 'w').write(re.sub(r'^#define REPLAY_WORK \d+', '#define REPLAY_WORK %d' % work, text, count=1, flags=re.M))
    binary = os.path.join(scratch, tag + '.bin')
    subprocess.check_call(['clang', '-O2', '-pthread', '-DPA_HEAP', '-DGB_TEST', '-w', 'native.c', 'host.c', 'test/main.c',
                           '-lm', '-lz', '-o', binary], cwd=gambit)
    return gambit, binary


def run(gambit, binary, words_dir, mode, pairs, fresh):
    put, aim = {}, {}
    if os.path.getsize(pairs):
        out = subprocess.run([binary, words_dir, 'putdown', pairs], cwd=gambit, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True).stdout
        for l in out.splitlines():
            m = re.search(r'^\s*g (\d+) (\d+) ended (\S+) ranked \S+ top (\S+) .* first (\S+)', l)
            if m:
                put[int(m.group(2))] = 'ended %s top %s first %s' % (m.group(3), m.group(4), m.group(5))
    out = subprocess.run([binary, words_dir, 'aim', str(mode), fresh], cwd=gambit, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True).stdout
    for l in out.splitlines():
        m = re.match(r'\S+ (\d+) (.*? \| move \S+ \S+ play \d+)', l)
        if m:
            aim[int(m.group(1))] = m.group(2)
    return put, aim


def main(argv):
    if '--self-test' in argv:
        return self_test()
    args, work, keep = [], 2000000, None
    it = iter(argv)
    for a in it:
        if a == '--work':
            work = int(next(it))
        elif a == '--keep':
            keep = os.path.abspath(next(it))
        else:
            args.append(a)
    if len(args) != 4:
        sys.exit(__doc__)
    log, mode, a, b = args[0], int(args[1]), args[2], args[3]
    root = subprocess.check_output(['git', '-C', os.path.dirname(os.path.abspath(__file__)), 'rev-parse', '--show-toplevel'], text=True).strip()
    scratch = keep or tempfile.mkdtemp(prefix='boards_diff.')
    os.makedirs(scratch, exist_ok=True)
    boards, decs = read_log(open(log, errors='replace'))
    ptxt, ftxt, n = plan(boards, decs, mode)
    pairs, fresh = os.path.join(scratch, 'pairs.txt'), os.path.join(scratch, 'fresh.log')
    open(pairs, 'w').write(ptxt)
    open(fresh, 'w').write(ftxt)
    ga, ba = build(root, a, work, scratch, 'a')
    gb, bb = build(root, b, work, scratch, 'b')
    words_dir = os.path.join(scratch, 'words')
    os.makedirs(words_dir, exist_ok=True)
    env = dict(os.environ, GC_SURVIVOR_PROFILE='../eval/survivor-profiles/gambit.json')
    with open(os.path.join(words_dir, 'rules.words'), 'w') as w:
        subprocess.check_call(['node', 'words.js'], cwd=os.path.join(root, 'games/the-game/ai/gambit'), env=env, stdout=w, stderr=subprocess.DEVNULL)
    pa, fa = run(ga, ba, words_dir, mode, pairs, fresh)
    pb, fb = run(gb, bb, words_dir, mode, pairs, fresh)
    differ = 0
    for at in sorted(set(pa) | set(fa)):
        x, y = (pa.get(at), pb.get(at)) if at in pa else (fa.get(at), fb.get(at))
        if x is not None and y is not None and x != y:
            differ += 1
            print('%d (%s):\n  %s  %s\n  %s  %s' % (at, 'line in hand' if at in pa else 'afresh', a[:8], x, b[:8], y))
    # (a pair both builds end 18 on is not the game's line in hand: the harness hands on what its own fresh judging of the line keeps
    # on the first board (gb_replay_hand), and where that is no more than the swaps pressed, nothing is left to carry)
    unheld = sorted(at for at in set(pa) & set(pb) if pa[at].startswith('ended 18 ') and pb[at].startswith('ended 18 '))
    print('boards_diff: %d boards with the line in hand, %d afresh, %d of another mode skipped; %d decisions differ (work %d)'
          % (len(set(pa) & set(pb)), len(set(fa) & set(fb)), n['skipped'], differ, work))
    if unheld:
        print('boards_diff: %d of the pairs the harness did not hold the line on (ended 18 on both builds) -- they say nothing of the '
              'carry: %s' % (len(unheld), ' '.join(str(at) for at in unheld)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
