#!/usr/bin/env python3
"""Layout spec for parked assembly, read back by tools/parkgen.py: parkspec.py <original> <name> <file.s> [<name> <file.s> ...].
Runs of raw `.short`, `.long` and `.byte` lines become `@half`/`@word`/`@byte` ranges of the original."""
import re,sys,struct
orig=open(sys.argv[1],'rb').read()
def conv(path):
    lines=open(path).read().split('\n')
    if lines and lines[-1]=='': lines=lines[:-1]
    items=[]
    for l in lines:
        m=re.fullmatch(r'\t\.short\s+0x([0-9a-f]{4})',l)
        if m: items.append(('H',l,struct.pack('<H',int(m[1],16)))); continue
        m=re.fullmatch(r'\t\.long\s+0x([0-9a-f]{8})',l)
        if m: items.append(('W',l,struct.pack('<I',int(m[1],16)))); continue
        m=re.fullmatch(r'\t\.long\s+(\S.*)',l)
        if m: items.append(('S',l,None)); continue
        m=re.fullmatch(r'\t\.byte ((0x[0-9a-f]{2},?)+)',l)
        if m: items.append(('B',l,bytes(int(x,16) for x in m[1].split(',')))); continue
        items.append(('O',l,None))
    blocks=[];cur=[]
    for it in items:
        if it[0]=='O' and re.match(r'\t\.(align|section|text|data)\b',it[1]):
            blocks.append(cur); cur=[]; blocks.append([it]); continue
        cur.append(it)
    blocks.append(cur)
    out=[]
    for blk in blocks:
        pat=[];
        for k,l,b in blk:
            if k in 'HWB': pat.append(b)
            elif k=='S': pat.append(None)
        if not pat or all(p is None for p in pat):
            out+= [l for k,l,b in blk]; continue
        size=sum(4 if p is None else len(p) for p in pat)
        off=0; first=None
        for p in pat:
            if p is not None and len(p)>=2: first=(off,p); break
            off+=4 if p is None else len(p)
        run=b''; o=off
        for p in pat[pat.index(first[1]) if first else 0:]:
            if p is None: break
            run+=p
        cands=[]; i=orig.find(run)
        while i>=0:
            base=i-first[0]; ok=True; o=base
            for p in pat:
                if p is not None and orig[o:o+len(p)]!=p: ok=False; break
                o+=4 if p is None else len(p)
            if ok: cands.append(base)
            i=orig.find(run,i+1)
        assert len(cands)==1,(path,len(cands))
        a=cands[0]; hs=None; bs=None
        def flush():
            nonlocal hs,bs
            if hs is not None: out.append('@half %x %x'%(hs,a)); hs=None
            if bs is not None: out.append('@byte %x %x'%(bs,a)); bs=None
        for k,l,b in blk:
            if k=='H':
                if bs is not None: flush()
                if hs is None: hs=a
                a+=2
            elif k=='B':
                if hs is not None: flush()
                if bs is None: bs=a
                a+=len(b)
            elif k=='W': flush(); out.append('@word %x'%a); a+=4
            elif k=='S': flush(); out.append(l); a+=4
            else: flush(); out.append(l)
        flush()
    return out
spec=[]
for name,path in zip(sys.argv[2::2],sys.argv[3::2]):
    spec.append('== '+name); spec+=conv(path)
print('\n'.join(spec))
