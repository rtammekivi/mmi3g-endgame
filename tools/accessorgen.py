#!/usr/bin/env python3
"""Match small -Os functions of the SSSProcess asm tree against accessor templates (constant returns, field getters and
setters, null-checked variants) and write each run of adjacent matches to one source named after its topic and first
function: accessorgen.py [--max N] [--topic ADDR=NAME]... <dir> [addr...]. Run in nix develop. Without addresses it
tries every asm function of at most N instructions. A function's topic is the --topic name or the prefix of the
layout/SSSProcess.cobjects source nearest at or below it. Prints the cobjects lines."""
import argparse
import bisect
import glob
import itertools
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import funcheck

ASM = os.environ.get('GEN_ASM', 'out/build-hnav/SSSProcess/asm/seg0/')
FLAGS = '-gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer'
HEAD = '/* cflags: %s */\n#define F(p, o, t) (*(t *)((char *)(p) + (o)))\n' % FLAGS
SIZES = {'int': 4, 'unsigned short': 2, 'short': 2}


def parse(a):
    t = open(ASM + 'FUN_%s.S' % a).read()
    ins = [m.group(1).strip() for m in re.finditer(r'\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)', t)]
    offs, ks = [], []
    prev = None
    for i in ins:
        m = re.search(r'@\((\d+),r\d+\)', i)
        if m:
            offs.append(int(m.group(1)))
        elif re.search(r'@r\d+(?!\+)', i) and 'r15' not in i and not i.startswith(('jsr', 'jmp')):
            offs.append(0)
        if '@(r0,' in i and prev is not None:
            offs.append(prev)
        m = re.match(r'mov #(-?\d+),(r\d+)$', i)
        prev = int(m.group(1)) if m and m.group(2) == 'r0' else None
        if m:
            ks.append(int(m.group(1)))
    uniq = lambda l: list(dict.fromkeys(l))
    return ins, uniq(offs), uniq(ks), re.findall(r'\.u?a?long (FUN_[0-9a-f]{8})', t)


def width_types(ins):
    ts = []
    if any(re.match(r'mov\.b', i) for i in ins):
        ts += ['unsigned char', 'signed char']
    if any(re.match(r'mov\.w', i) and '0x' not in i for i in ins):
        ts += ['unsigned short', 'short']
    if any(re.match(r'mov\.l', i) for i in ins) or not ts:
        ts = ['int'] + ts
    return ts


def templates(ins, O, K, P):
    out = []
    if len(ins) == 8 and ins[6].startswith('jmp') and len(P) == 1:
        out.append('int NAME(int a, int b, int c, int d) { return %s(a, b, c, d); }' % P[0])
        out.append('void NAME(int a, int b, int c, int d) { %s(a, b, c, d); }' % P[0])
    Ks = K + [k for k in (0, 1) if k not in K]
    T = width_types(ins)
    nofs = O or [0]
    if not any(i.startswith(('jsr', 'jmp', 'bsr')) for i in ins):
        for k in Ks:
            out.append('int NAME(void) { return %d; }' % k)
        out.append('void NAME(void) { }')
        for o in nofs:
            for t in T:
                out.append('%s NAME(void *p) { return F(p, %d, %s); }' % (t, o, t))
                out.append('void NAME(void *p, %s v) { F(p, %d, %s) = v; }' % (t, o, t))
                out.append('void NAME(void *p, int v) { F(p, %d, %s) = v; }' % (o, t))
                for k in Ks:
                    out.append('int NAME(void *p) { int r = %d; if (p != 0) r = F(p, %d, %s); return r; }' % (k, o, t))
                    out.append('int NAME(void *p) { int r; if (p == 0) r = %d; else r = F(p, %d, %s); return r; }' % (k, o, t))
                for k0, k1 in itertools.permutations(Ks, 2):
                    for body in (
                        'int NAME(void *p, %(t)s v) { int r = %(k0)d; if (p != 0) { F(p, %(o)d, %(t)s) = v; r = %(k1)d; } return r; }',
                        'int NAME(void *p, %(t)s v) { int r = %(k1)d; if (p == 0) r = %(k0)d; else F(p, %(o)d, %(t)s) = v; return r; }',
                        'int NAME(void *p, %(t)s *v) { int r = %(k0)d; if (p != 0 && v != 0) { *v = F(p, %(o)d, %(t)s); r = %(k1)d; } return r; }',
                        'int NAME(void *p, %(t)s *v) { int r = %(k1)d; if (p == 0 || v == 0) r = %(k0)d; else *v = F(p, %(o)d, %(t)s); return r; }',
                        'int NAME(void *p, %(t)s *v) { int r = %(k0)d; if (p != 0) { *v = F(p, %(o)d, %(t)s); r = %(k1)d; } return r; }',
                        'int NAME(void *p, %(t)s *v) { int r = %(k1)d; if (p == 0) r = %(k0)d; else *v = F(p, %(o)d, %(t)s); return r; }',
                        'int NAME(void *p, %(t)s *v) { int r; if (p == 0 || v == 0) r = %(k0)d; else { *v = F(p, %(o)d, %(t)s); r = %(k1)d; } return r; }',
                        'int NAME(void *p, %(t)s *v) { int r; if (p == 0) r = %(k0)d; else { *v = F(p, %(o)d, %(t)s); r = %(k1)d; } return r; }',
                        'int NAME(void *p, %(t)s v) { int r; if (p == 0) r = %(k0)d; else { F(p, %(o)d, %(t)s) = v; r = %(k1)d; } return r; }',
                        'int NAME(void *p, %(t)s v) { int r = %(k1)d; if (p == 0) r = %(k0)d; else { F(p, %(o)d, %(t)s) = v; } return r; }',
                        'int NAME(int x, void *p, %(t)s v) { int r = %(k1)d; if (p == 0 || x == 0) r = %(k0)d; else F(p, %(o)d, %(t)s) = v; return r; }',
                        'int NAME(void *p, %(t)s v) { int r = %(k1)d; if (p == 0 || v == 0) r = %(k0)d; else F(p, %(o)d, %(t)s) = v; return r; }',
                        'int NAME(void *p, %(t)s v) { int r = %(k0)d; if (p != 0 && v != 0) { F(p, %(o)d, %(t)s) = v; r = %(k1)d; } return r; }',
                    ):
                        out.append(body % dict(t=t, o=o, k0=k0, k1=k1))
    return out


def search(addrs, work):
    found = {}
    chunk = []
    srcs = {}

    def flush():
        if not chunk:
            return
        path = '%s/accessorgen_%d.c' % (work, os.getpid())
        with open(path, 'w') as f:
            f.write(HEAD)
            for c in sorted(set(x for _, body in chunk for x in re.findall(r'\b(FUN_[0-9a-f]{8})\(', body))):
                f.write('int %s();\n' % c)
            for name, body in chunk:
                f.write(body.split('{')[0].replace('NAME', 'f_' + name) + ' __asm__("%s");\n' % name)
                f.write(body.replace('NAME', 'f_' + name) + '\n')
        for name, (diff, size, want, okl) in (funcheck.check(path, quiet=True) or {}).items():
            if diff == 0 and okl and name[4:12] not in found:
                found[name[4:12]] = srcs[name]
        chunk.clear()

    for a in addrs:
        ins, O, K, P = parse(a)
        for i, body in enumerate(templates(ins, O, K, P)):
            name = 'FUN_%s__%d' % (a, i)
            srcs[name] = body
            chunk.append((name, body))
            if len(chunk) >= 3000:
                flush()
    flush()
    return found


def split_stmts(s):
    out, depth, cur = [], 0, ''
    i = 0
    while i < len(s):
        c = s[i]
        cur += c
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        elif c == '{' and depth == 0:
            j, d = i + 1, 1
            while d:
                d += {'{': 1, '}': -1}.get(s[j], 0)
                j += 1
            cur += s[i + 1:j]
            i = j - 1
            if not re.match(r'\s*else\b', s[j:]):
                out.append(cur.strip())
                cur = ''
        elif c == ';' and depth == 0:
            if not re.match(r'\s*else\b', s[i + 1:]):
                out.append(cur.strip())
                cur = ''
        i += 1
    if cur.strip():
        out.append(cur.strip())
    return out


def fmt_block(body, ind):
    lines = []
    stmts = split_stmts(body.strip())
    for k, st in enumerate(stmts):
        lines += fmt_stmt(st, ind)
        if k == 0 and re.match(r'(int|unsigned|short|char|signed)\b', st) and len(stmts) > 1 and not re.match(
                r'(int|unsigned|short|char|signed)\b', stmts[1]):
            lines.append('')
    return lines


def cond_end(st):
    d = 0
    for i, c in enumerate(st):
        if c == '(':
            d += 1
        elif c == ')':
            d -= 1
            if d == 0:
                return i + 1


def fmt_stmt(st, ind):
    p = ' ' * ind
    m = re.match(r'if \(', st)
    if not m:
        return [p + st]
    e = cond_end(st)
    head = p + st[:e]
    rest = st[e:].strip()
    out = []
    em = None
    if rest.startswith('{'):
        d, j = 0, 0
        for j, c in enumerate(rest):
            d += {'{': 1, '}': -1}.get(c, 0)
            if d == 0:
                break
        then, tail = rest[1:j], rest[j + 1:].strip()
        inner = fmt_block(then, ind + 4)
        if len(inner) == 1 and not tail:
            out = [head] + inner
        else:
            out = [head + ' {'] + inner + [p + '}']
        if tail.startswith('else'):
            el = tail[4:].strip()
            if el.startswith('{'):
                inner2 = fmt_block(el[1:-1], ind + 4)
                out[-1:] = [p + '} else {'] if out[-1] == p + '}' else [out[-1]]
                if out[-1] != p + '} else {':
                    out.append(p + 'else {')
                out += inner2 + [p + '}']
            else:
                if out[-1] == p + '}':
                    out[-1] = p + '} else'
                    out += fmt_stmt(el, ind + 4)
                else:
                    out += [p + 'else'] + fmt_stmt(el, ind + 4)
        return out
    m2 = re.search(r';\s*else\s+', rest)
    if m2:
        a, b = rest[:m2.start() + 1], rest[m2.end():].strip()
        if b.startswith('{'):
            return [head + ' {'] + fmt_stmt(a, ind + 4) + [p + '} else {'] + fmt_block(b[1:-1], ind + 4) + [p + '}']
        return [head] + fmt_stmt(a, ind + 4) + [p + 'else'] + fmt_stmt(b, ind + 4)
    return [head] + fmt_stmt(rest, ind + 4)


def pretty(fn):
    i = fn.index('{')
    return fn[:i].strip() + '\n{\n' + '\n'.join(fmt_block(fn[i + 1:fn.rindex('}')], 4)) + '\n}\n'


def callee_names():
    names = {}
    for l in open('layout/SSSProcess.link'):
        p = l.split()
        if len(p) == 3 and p[0] == 'import':
            names['FUN_' + p[2]] = p[1]
    for f in glob.glob('src/SSSProcess/*.c') + glob.glob('src/SSSProcess/*/*.c'):
        for n, a in re.findall(r'\b(\w+)\([^;]*\) __asm__\("(FUN_[0-9a-f]{8})"\)', open(f).read()):
            names.setdefault(a, n)
    return names


CALLEES = {}


def fname(t, body):
    m = re.search(r'return (FUN_[0-9a-f]{8})\(|\{ (FUN_[0-9a-f]{8})\(', body)
    if m:
        if not CALLEES:
            CALLEES.update(callee_names())
        c = m.group(1) or m.group(2)
        return t + '_' + re.sub(r'^(intern)?StarRec_PAL_', '', CALLEES.get(c, 'Wrap'))
    if body.startswith('int NAME(void) { return'):
        return t + '_Return' + re.search(r'return (-?\d+)', body).group(1).replace('-', 'M')
    if body.startswith('void NAME(void) {'):
        return t + '_Nop'
    o = re.search(r'F\(p, (\d+), ([^)]+)\)', body).group(1)
    if re.search(r'\*v = F', body):
        return t + '_ReadF%s' % o
    if '= v;' in body:
        return t + '_SetF%s' % o
    return t + '_GetF%s' % o


def write(found, topic, outdir):
    starts = funcheck.binary('SSSProcess').starts
    idx = {a: i for i, a in enumerate(starts)}
    runs, cur = [], []
    for a in sorted(found):
        if cur and idx[int(cur[-1], 16)] == idx[int(a, 16)] - 1:
            cur.append(a)
        else:
            if cur:
                runs.append(cur)
            cur = [a]
    if cur:
        runs.append(cur)
    used = set(os.path.basename(f)[:-2] for f in glob.glob('src/*/*.c') + glob.glob('src/*/*/*.c'))
    lines = []
    for run in runs:
        t = topic(int(run[0], 16))
        fields = {}
        fns = []
        for a in run:
            b = found[a]
            n = base = fname(t, b)
            k = 2
            while n in used:
                n = '%s%s%d' % (base, '_' if base[-1].isdigit() else '', k)
                k += 1
            used.add(n)
            for o, ty in re.findall(r'F\(p, (\d+), ([^)]+)\)', b):
                fields.setdefault(int(o), ty)
            fns.append((a, n, b))
        st = t + 'Data'
        out = '/* asmtree-cflags: %s */\n' % FLAGS
        calls = sorted(set(c for _, _, b in fns for c in re.findall(r'\b(FUN_[0-9a-f]{8})\(', b)))
        if calls:
            out += '\n' + ''.join('int %s();\n' % c for c in calls)
        if fields:
            out += '\nstruct %s {\n' % st
            pos = 0
            for o in sorted(fields):
                ty = fields[o]
                if o > pos:
                    out += '    char pad%d[%d];\n' % (pos, o - pos)
                out += '    %s f%d;\n' % (ty, o)
                pos = o + SIZES.get(ty, 1)
            out += '};\n'
        for a, n, b in fns:
            b = b.replace('void *p', 'struct %s *p' % st)
            b = re.sub(r'F\(p, (\d+), [^)]+\)', r'p->f\1', b)
            b = re.sub(r'\bp\b', 'd', b)
            proto = b[:b.index('{')].strip().replace('NAME', n)
            out += '\n%s __asm__("FUN_%s");\n\n' % (proto, a) + pretty(b.replace('NAME', n))
        path = os.path.join(outdir, fns[0][1] + '.c')
        open(path, 'w').write(out)
        lines.append('%s %s' % (run[0], path))
    return lines


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max', type=int, default=16)
    ap.add_argument('--topic', action='append', default=[])
    ap.add_argument('--work', default='out/accessorgen')
    ap.add_argument('dir')
    ap.add_argument('addr', nargs='*')
    a = ap.parse_args()
    os.makedirs(a.work, exist_ok=True)
    addrs = a.addr
    if not addrs:
        for f in sorted(glob.glob(ASM + 'FUN_*.S')):
            t = open(f).read()
            if '@function' in t and len(re.findall(r'\.short 0x[0-9a-f]+\t!', t)) <= a.max:
                addrs.append(re.search(r'FUN_([0-9a-f]{8})', f).group(1))
    tops = sorted((int(x.split('=')[0], 16), x.split('=')[1]) for x in a.topic)
    cobj = sorted((int(l.split()[0], 16), os.path.basename(l.split()[1]).split('_')[0])
                  for l in open('layout/SSSProcess.cobjects') if l.strip() and not l.startswith('#'))

    near = sorted([(x, 0, n) for x, n in cobj] + [(x, 1, n) for x, n in tops])

    def topic(x):
        return near[bisect.bisect_right(near, (x, 2)) - 1][2]

    found = search(addrs, a.work)
    print('\n'.join(write(found, topic, a.dir)))
    print('%d of %d' % (len(found), len(addrs)), file=sys.stderr)


if __name__ == '__main__':
    main()
