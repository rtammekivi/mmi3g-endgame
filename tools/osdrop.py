#!/usr/bin/env python3
"""Remove functions from hmioslift.py outputs: osdrop.py [--calls] <list> <file>...  The list holds FUN_ names or
addresses; without --calls the functions at those addresses go, with --calls every function whose body names one of
them. Declarations no remaining body uses are dropped too."""
import re
import sys


def main():
    calls = '--calls' in sys.argv
    args = [a for a in sys.argv[1:] if a != '--calls']
    names = {'FUN_' + w[-8:] for w in open(args[0]).read().split() if re.fullmatch(r'(FUN_)?[0-9a-f]{8}', w)}
    total = 0
    for path in args[1:]:
        t = open(path).read()
        head, _, rest = t.partition('\n\n')
        blocks = [b.strip('\n') for b in rest.split('\n\n') if b.strip()]
        keep = []
        for b in blocks:
            m = re.search(r'__asm__\("(FUN_[0-9a-f]{8})"\);', b.split('\n', 1)[0])
            body = b.split('\n', 1)[1] if '\n' in b else ''
            if calls:
                gone = any(re.search(r'\b%s(_v)?\b' % n, body) for n in names)
            else:
                gone = m is not None and m.group(1) in names
            if gone:
                total += 1
            else:
                keep.append(b)
        used = '\n'.join(keep)
        hl = head.split('\n')
        out = hl[:2]
        for d in hl[2:]:
            ids = re.findall(r'\b((?:FUN|d|s)_[0-9a-f]{8}(?:_v)?)\b', d.split('__asm__')[0])
            if not ids or any(re.search(r'\b%s\b' % i, used) for i in ids):
                out.append(d)
        open(path, 'w').write('\n'.join(out) + '\n\n' + '\n\n'.join(keep) + '\n')
    print('dropped %d' % total, file=sys.stderr)


if __name__ == '__main__':
    main()
