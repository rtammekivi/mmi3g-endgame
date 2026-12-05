#!/usr/bin/env python3
# Print one line per insn (uid, block, flattened pattern) of function N in an RTL dump: rtlinsns.py dump N [from_uid to_uid]
import re, sys
dump, fi = sys.argv[1], int(sys.argv[2])
lo, hi = (int(sys.argv[3]), int(sys.argv[4])) if len(sys.argv) > 4 else (0, 1 << 30)
n = 0
cur = []
bb = '?'


def flush():
    if not cur:
        return
    t = ' '.join(x.strip() for x in cur)
    m = re.match(r'\((insn|jump_insn|call_insn)\S* (\d+) ', t)
    if m and lo <= int(m.group(2)) <= hi:
        t = re.sub(r'\(expr_list:REG_\w+ .*$', '', t)
        t = re.sub(r'\[\d+ [^\]]*\]', '', t)
        t = re.sub(r'\s+', ' ', t)
        print('bb%-3s %5s %s' % (bb, m.group(2), t[:220]))
    cur.clear()


for l in open(dump):
    if l.startswith(';; Function'):
        flush()
        n += 1
        continue
    if n != fi:
        continue
    m = re.match(r';; Start of basic block (\d+)', l)
    if m:
        flush()
        bb = m.group(1)
        continue
    if l.startswith('(') or l.startswith(';;') or not l.strip():
        flush()
        if l.startswith('(insn') or l.startswith('(jump_insn') or l.startswith('(call_insn'):
            cur.append(l)
        continue
    if cur:
        cur.append(l)
flush()
