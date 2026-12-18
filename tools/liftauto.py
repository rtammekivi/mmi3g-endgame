#!/usr/bin/env python3
"""Lift branch-free asm functions like liftstraight.py with the HMI flag set (-fno-rerun-cse-after-loop) and more
source variants: callee arguments trimmed to the registers actually set, repeated `a + K` offsets as locals, and
pointer-typed copies (vtable stores). Only the names in the names file are tried; matches go to
<outdir>/calls.cc and calls_nosib.cc."""
import argparse
import os
import re
import subprocess
import sys
import tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liftstraight as ls

ap = argparse.ArgumentParser(description=__doc__)
ap.add_argument('asm')
ap.add_argument('outdir')
ap.add_argument('names', help='file of FUN_ names to lift')
ap.add_argument('--nodelay', action='store_true', help='functions built with -fno-delayed-branch')
ap.add_argument('--gcc33', action='store_true', help='compile with GCC 3.3.5')
args = ap.parse_args()
if args.nodelay:
    ls.use_nodelay()
ASM = args.asm
GCC = os.environ['GCC_3_3_5' if args.gcc33 else 'GCC_3_4_4'] + '/gcc'
GCCV = '3.3' if args.gcc33 else '3.4'
only = set(open(args.names).read().split())
outdir = args.outdir
EXTRA = ['-fno-rerun-cse-after-loop']


def localize(text, m):
    body = text
    offs = {}
    for mm in re.finditer(r'\((?:a \+ (\d+)|(\d+) \+ a)\)', body):
        k = int(mm.group(1) or mm.group(2))
        offs[k] = offs.get(k, 0) + 1
    rep = [k for k, n in offs.items() if n >= m]
    if not rep:
        return None
    for k in rep:
        body = re.sub(r'\((?:a \+ %d|%d \+ a)\)' % (k, k), 'p%d' % k, body)
    decl = ' '.join('int p%d = a + %d;' % (k, k) for k in sorted(rep))
    i = body.index('{', body.index('FUN_'))
    return body[:i + 1] + ' ' + decl + body[i + 1:]


def ptrify(t):
    t = re.sub(r'int (a|b|c|d)\b', r'char *\1', t)
    t = re.sub(r'(?<![\w])(?:int|void)( F\d_| V\d_)', lambda m: m.group(0), t)
    t = re.sub(r'\b(F\d_FUN_\w+)\(([^)]*)\)', lambda m: m.group(0), t)
    t = re.sub(r'int (F\d_FUN_\w+)\(([^)]*)\)', lambda m: 'char * %s(%s)' % (m.group(1), re.sub(r'\bint\b', 'char *', m.group(2))), t)
    t = re.sub(r'void (V\d_FUN_\w+)\(([^)]*)\)', lambda m: 'void %s(%s)' % (m.group(1), re.sub(r'\bint\b', 'char *', m.group(2))), t)
    t = re.sub(r'int (t\d+) = (F\d_)', r'char * \1 = \2', t)
    t = re.sub(r'int (t\d+) = \*\(int \*\)', r'char * \1 = *(char **)', t)
    t = re.sub(r'\*\(int \*\)(\([^=]*?\)|\w+) = (\(?)\(int\)(R_d_)', r'*(char **)\1 = \2\3', t)
    t = re.sub(r'\*\(int \*\)(\([^=]*?\)|\w+) = (\(\()(R_d_)', r'*(char **)\1 = \2\3', t)
    t = re.sub(r'\bint (FUN_\w+\(char)', r'char * \1', t)
    t = re.sub(r'\(\(int\)(R_d_\w+) \+', r'((\1) +', t)
    t = re.sub(r'\(int\)(R_[ds]_\w+)', r'\1', t)
    t = re.sub(r'int (p\d+) = a', r'char * \1 = a', t)
    t = re.sub(r'\(int\)(R_d_\w+)', r'\1', t)
    t = re.sub(r'char \*(t\d+) = \*\(char \*\*\)\(\(([^)]*)\)', r'char *\1 = *(char **)((\2)', t)
    return t


cands = {}
for seg in sorted(os.listdir(ASM)):
    d = os.path.join(ASM, seg)
    if not os.path.isdir(d):
        continue
    for f in sorted(os.listdir(d)):
        if not (f.startswith('FUN_') and 'FUN_' + f[4:12] in only):
            continue
        for name, base, ins, data, pool in ls.functions(os.path.join(d, f)):
            if name not in only:
                continue
            try:
                lf = ls.Lifter(ins, base, data, pool)
                r0 = lf.run()
            except ls.Bail:
                continue
            variants = []
            for trim in (False, True):
                if trim:
                    saved = dict(lf.callinfo)
                    for k, (sym, target, cargs) in saved.items():
                        cargs = list(cargs)
                        while 1 < len(cargs) <= 4 and cargs[-1] == 'abcd'[len(cargs) - 1]:
                            cargs.pop()
                        lf.callinfo[k] = (sym, target, cargs)
                for ret in ([r0] if r0 is not None else []) + [None]:
                    t = lf.source(name, ret)
                    variants.append(t)
                    for m in (2, 1):
                        u = localize(t, m)
                        if u:
                            variants.append(u)
                            variants.append(ptrify(u))
                    variants.append(ptrify(t))
            cands[name] = (data, variants)

FL = {'': '-Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing',
      '_nosib': '-Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls',
      '_fp': '-Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer',
      '_nosib_fp': '-Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-omit-frame-pointer'}
if args.nodelay:
    FL = {k: v.replace('-fdelayed-branch', '-fno-delayed-branch') for k, v in FL.items()}
found = {}
with tempfile.TemporaryDirectory() as tmp:
    for suffix in FL:
        nv = max(len(v[1]) for v in cands.values())
        for v in range(nv):
            todo = [(n, c) for n, c in cands.items() if n not in found and len(c[1]) > v]
            if not todo:
                continue
            src = os.path.join(tmp, 'v%s%d.cc' % (suffix, v))
            with open(src, 'w') as f:
                f.write('extern "C" {\n' + '\n'.join(c[1][v] for _, c in todo) + '\n}\n')
            s, o = src[:-3] + '.s', src[:-3] + '.o'
            r = subprocess.run([GCC + '/xgcc', '-B' + GCC + '/', '-m4', '-ml', '-fno-leading-underscore'] + FL[suffix].split() + EXTRA + ['-ffunction-sections', '-S', '-o', s, src], capture_output=True, text=True)
            if r.returncode:
                groups = [[x] for x in todo]
            else:
                groups = [todo]
            for gi, grp in enumerate(groups):
                if len(groups) > 1:
                    src = os.path.join(tmp, 'g%s%d_%d.cc' % (suffix, v, gi))
                    with open(src, 'w') as f:
                        f.write('extern "C" {\n' + '\n'.join(c[1][v] for _, c in grp) + '\n}\n')
                    s, o = src[:-3] + '.s', src[:-3] + '.o'
                    r = subprocess.run([GCC + '/xgcc', '-B' + GCC + '/', '-m4', '-ml', '-fno-leading-underscore'] + FL[suffix].split() + EXTRA + ['-ffunction-sections', '-S', '-o', s, src], capture_output=True, text=True)
                    if r.returncode:
                        continue
                subprocess.run(['sh4-unknown-linux-gnu-as', '-little', '--isa=sh4', '-o', o, s], check=True)
                got = ls.sections(o, 'sh4-unknown-linux-gnu-objdump')
                for n, c in grp:
                    if got.get(n) is not None and (ls.same(got.get(n), c[0]) or c[0].startswith(got.get(n))):
                        found[n] = (suffix, c[1][v])
byk = {}
for n, (suffix, src) in found.items():
    src = re.sub(r'\b([FV]\d_FUN_[0-9a-f]{8})\b', lambda m: '%s_%s' % (m.group(1), n[4:]), src)
    byk.setdefault(suffix, []).append((n, src))
os.makedirs(outdir, exist_ok=True)
for suffix, lst in byk.items():
    path = os.path.join(outdir, 'calls%s.cc' % suffix)
    with open(path, 'w') as f:
        f.write('/* asmtree-cflags: -gcc=%s %s %s */\n' % (GCCV, FL[suffix], ' '.join(EXTRA)) + 'extern "C" {\n' + '\n'.join(s for _, s in sorted(lst)) + '\n}\n')
    print(path, len(lst))
print(len(cands), 'cands', len(found), 'found')
