#!/usr/bin/env python3
"""Print objcopy --redefine-sym arguments that give the names in an order file (one per line, `=name` for a name that
must stay) strictly ascending ld 2.16 hash buckets, so GOT slots come out in that order."""
import sys


def bucket(name, size=4051):
    h = 0
    for c in name.encode():
        h = (h + c + (c << 17)) & 0xFFFFFFFF
        h ^= h >> 2
    n = len(name)
    h = (h + n + (n << 17)) & 0xFFFFFFFF
    h ^= h >> 2
    return h % size


def main():
    last = -1
    for line in open(sys.argv[1]):
        name = line.strip()
        if not name:
            continue
        if name.startswith("="):
            b = bucket(name[1:])
            if b <= last:
                sys.exit("%s: bucket %d not above %d" % (name[1:], b, last))
            last = b
            continue
        b, new = min((bucket("%s_%d" % (name, k)), "%s_%d" % (name, k)) for k in range(4000)
                     if bucket("%s_%d" % (name, k)) > last)
        print("--redefine-sym=%s=%s" % (name, new))
        last = b


if __name__ == "__main__":
    main()
