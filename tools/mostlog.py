#!/usr/bin/env python3
"""Summarise /tmp/mostlog.log from MMI3GApplication's MOST hook: the devices seen with the function IDs the MMI
knows, then per FBlock every status whose payload changed, in time order. IDs the MMI has no object for are
marked with '!'."""
import argparse
import re

DEV = re.compile(r"^(\S+) dev (\S+) vt=(\S+) fblock=(\S+) inst=(\S+) funcs=(\d+):(.*)$")
RX = re.compile(r"^(\S+) rx fblock=(\S+) inst=(\S+) fid=(\S+) op=(\S+) kind=\S+ hdr=(\S+) len=(\d+) data=(\S*)$")
TX = re.compile(r"^(\S+) tx (.*)$")
MARK = re.compile(r"^mark (.*)$")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("-f", "--fblock", action="append", help="only these FBlock IDs (hex)")
    ap.add_argument("-a", "--all", action="store_true", help="every message, not only changes")
    ap.add_argument("-p", "--probe", action="store_true",
                    help="print /tmp/mostlog.req lines: FktIDs Get for FBlocks not listed yet, then Get for each "
                         "listed function ID never received")
    args = ap.parse_args()
    only = {int(f, 16) for f in args.fblock or []}

    known = {}
    last = {}
    counts = {}
    events = []
    t = "-"
    for line in open(args.log, errors="replace"):
        line = line.rstrip("\n")
        m = MARK.match(line)
        if m:
            events.append((t, "==== " + m.group(1)))
            continue
        t = line.split(" ", 1)[0]
        m = DEV.match(line)
        if m:
            fb = int(m.group(4), 16)
            ids = {int(x, 16) for x in m.group(7).split()}
            known.setdefault(fb, set()).update(ids)
            events.append((m.group(1), "dev fblock=%02x inst=%s vt=%s funcs=%s" %
                           (fb, m.group(5), m.group(3), " ".join("%03x" % i for i in sorted(ids)))))
            continue
        m = TX.match(line)
        if m:
            events.append((m.group(1), "tx " + m.group(2)))
            continue
        m = RX.match(line)
        if not m:
            continue
        t, fb, inst, fid, op, _, ln, data = m.groups()
        fb, fid, op = int(fb, 16), int(fid, 16), int(op, 16)
        if only and fb not in only:
            continue
        key = (fb, fid, op)
        counts[key] = counts.get(key, 0) + 1
        if not args.all and last.get(key) == data:
            continue
        old = last.get(key)
        last[key] = data
        mark = "" if fid in known.get(fb, ()) else "!"
        diff = ""
        if old is not None and len(old) == len(data):
            diff = " changed bytes " + ",".join(str(i // 2) for i in range(0, len(data), 2) if old[i:i + 2] != data[i:i + 2])
        events.append((t, "%02x.%s %03x%s op=%x len=%s %s%s" % (fb, inst, fid, mark, op, ln, data, diff)))

    if args.probe:
        probe(known, last, only)
        return

    for t, text in events:
        print(t, text)
    print()
    print("messages per FBlock/function/op ('!' = no object in the MMI):")
    for (fb, fid, op), n in sorted(counts.items()):
        print("  %02x %03x%s op=%x  %d" % (fb, fid, "" if fid in known.get(fb, ()) else "!", op, n))


def fktids(data):
    nibbles = data[:len(data) // 3 * 3]
    return {int(nibbles[i:i + 3], 16) for i in range(0, len(nibbles), 3)} - {0}


def probe(known, last, only):
    received = {}
    lists = {}
    for (fb, fid, op), data in last.items():
        received.setdefault(fb, set()).add(fid)
        if fid == 0 and op == 0xc:
            lists[fb] = fktids(data)
    for fb in sorted(set(known) | set(lists)):
        if only and fb not in only:
            continue
        if fb not in lists:
            print("%02x 000 1" % fb)
            continue
        for fid in sorted(lists[fb] - received.get(fb, set())):
            print("%02x %03x 1" % (fb, fid))


if __name__ == "__main__":
    main()
