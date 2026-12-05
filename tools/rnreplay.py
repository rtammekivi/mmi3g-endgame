#!/usr/bin/env python3
# Replay regrename picks of a diagnostic-compiler .rnreg dump: rnreplay.py dump N [ban|force|add:BB:INSN:rX] [order:BB,...] [last:BB:INSN]
import re, sys
dump, fi = sys.argv[1], int(sys.argv[2])
ops = sys.argv[3:]
blocks = []
n = 0
cur = None
for l in open(dump):
    if l.startswith(';; Function'):
        n += 1
        continue
    if n != fi:
        continue
    m = re.match(r'Basic block (\d+):', l)
    if m:
        cur = (int(m.group(1)), [])
        blocks.append(cur)
        continue
    m = re.match(r'^((?: \{r\d+:\d+\})*)Register (r\d+) in insn (\d+), renamed as (r\d+)', l)
    if m and cur is not None:
        cands = {c: int(t) for c, t in re.findall(r'\{(r\d+):(\d+)\}', m.group(1))}
        cur[1].append((int(m.group(3)), m.group(2), cands, m.group(4)))
ban, force, add = set(), {}, set()
order = None
last = []
for o in ops:
    k, v = o.split(':', 1)
    if k == 'last':
        last.append(tuple(int(x) for x in v.split(':')))
        continue
    if k == 'order':
        order = [int(x) for x in v.split(',')]
    else:
        b, i, r = v.split(':')
        key = (int(b), int(i), r)
        if k == 'ban': ban.add(key)
        elif k == 'force': force[(int(b), int(i))] = r
        elif k == 'add': add.add(key)
bl = blocks
if order:
    d = {b: c for b, c in blocks}
    bl = [(b, d[b]) for b in order] + [(b, c) for b, c in blocks if b not in order]
for lb, li in last:
    for b, chains in bl:
        if b == lb:
            c = [x for x in chains if x[0] == li]
            chains[:] = [x for x in chains if x[0] != li] + c
tick = {}
this_tick = 0
for b, chains in bl:
    taken = {}
    for insn, old, cands, ours in chains:
        cs = set(cands) - {old}
        cs |= {r for (bb, ii, r) in add if bb == b and ii == insn}
        for o_ch, s_ch in taken.items():
            if o_ch != s_ch and o_ch not in cands:
                if s_ch in cs:
                    cs.discard(s_ch)
                cs.add(o_ch)
        cs -= {r for (bb, ii, r) in ban if bb == b and ii == insn}
        if (b, insn) in force:
            pick = force[(b, insn)]
        else:
            pick = min(cs, key=lambda r: (tick.get(r, 0), int(r[1:])))
        tick[pick] = this_tick
        this_tick += 1
        taken[ours] = pick
        mark = '' if pick == ours else '   <-- ours %s' % ours
        print('bb%-3d insn %-5d %-4s -> %-4s%s' % (b, insn, old, pick, mark))
