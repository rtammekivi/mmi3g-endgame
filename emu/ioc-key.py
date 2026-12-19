#!/usr/bin/env python3
"""Press MMI control panel keys through the emulator's IOC chardev.

QEMU: -chardev socket,id=ioc,path=/tmp/ioc.sock,server=on,wait=off
Usage: ioc-key.py [-s /tmp/ioc.sock] [-t hold_s] ACTION...
  ACTION is a key name (pressed and released), turn:N (control knob, N<0
  counter-clockwise), volume:N (volume knob) or wait:S (seconds).
"""
import argparse
import socket
import sys
import time

CH_KEYPANEL = 8
FRAME = 26

KEYS = {
    "radio": (0, 0x01), "media": (0, 0x02), "name": (0, 0x04), "tel": (0, 0x08),
    "nav": (0, 0x10), "info": (0, 0x20), "car": (0, 0x40), "setup": (0, 0x80),
    "next": (1, 0x01), "sk-nw": (1, 0x02), "sk-sw": (1, 0x04), "prev": (1, 0x08),
    "sk-ne": (1, 0x10), "sk-se": (1, 0x20), "back": (1, 0x40), "push": (1, 0x80),
    "volume-push": (2, 0x01), "eject": (2, 0x02), "display": (2, 0x04),
}


def frame(keys=(), turn=0, volume=0):
    f = bytearray(FRAME)
    for name in keys:
        byte, mask = KEYS[name]
        f[byte] |= mask
    f[4 if volume > 0 else 5] = min(abs(volume), 255)
    f[6 if turn > 0 else 7] = min(abs(turn), 255)
    return bytes([CH_KEYPANEL, FRAME]) + bytes(f)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-s", "--socket", default="/tmp/ioc.sock")
    ap.add_argument("-t", "--hold", type=float, default=0.3)
    ap.add_argument("actions", nargs="+")
    args = ap.parse_args()
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    s.connect(args.socket)
    for a in args.actions:
        name, _, value = a.partition(":")
        if name == "wait":
            time.sleep(float(value))
        elif name in ("turn", "volume"):
            s.sendall(frame(**{name: int(value)}))
            s.sendall(frame())
        elif name in KEYS:
            s.sendall(frame([name]))
            time.sleep(args.hold)
            s.sendall(frame())
        else:
            sys.exit(f"unknown action {a!r}; keys: {' '.join(KEYS)}")
        time.sleep(0.1)
    s.close()


if __name__ == "__main__":
    main()
