#!/usr/bin/env python3
"""Drive the MMI control panel through the emulator's IOC chardev.

QEMU: -chardev socket,id=ioc,path=/tmp/ioc.sock,server=on,wait=off
      [-monitor unix:/tmp/mon.sock,server,nowait]

Usage: ioc-key.py [-s SOCK] [-m MONITOR] [-v] [ACTION...]
  Without actions it reads actions from stdin, one or more per line (a REPL
  on a terminal). ACTION is
    KEY            press and release (KEY+KEY... presses them together)
    KEY:S          hold for S seconds (long press)
    turn:N         control knob N steps (N>0 right turn: list cursor up)
    volume:N       volume knob N steps
    joy:DIR        push the joystick n, ne, e, se, s, sw, w or nw
    fan-up         increase Climatronic fan speed and show AC popup
    fan-down       decrease Climatronic fan speed and show AC popup
    temp-up        increase Climatronic temperature (+0.5 C) and show AC popup
    temp-down      decrease Climatronic temperature (-0.5 C) and show AC popup
    wait:S         sleep S seconds
    shot:FILE      screendump to FILE (.png or .ppm) through -m
    keys           list the key names
  -v prints what the SH4 sends on the IOC channels 2+ (ch 8: key lights).
  Hold and wait times are guest seconds, read from the emulator's virtual
  clock (IOC channel 0xf0); without it they fall back to host seconds.
"""
import argparse
import os
import queue
import struct
import socket
import sys
import threading
import time

CH_KEYPANEL = 8
CH_CLOCK = 0xF0
CH_VEHICLE = 0xF5
CLIMATE_ACTIONS = ("fan-up", "fan-down", "temp-up", "temp-down")
FRAME = 26
JOYSTICK_BYTE = 8
SOURCE = 9

KEYS = {
    "radio": (0, 0x01), "media": (0, 0x02), "name": (0, 0x04), "tel": (0, 0x08),
    "nav": (0, 0x10), "info": (0, 0x20), "car": (0, 0x40), "setup": (0, 0x80),
    "next": (1, 0x01), "sk-nw": (1, 0x02), "sk-sw": (1, 0x04), "prev": (1, 0x08),
    "sk-ne": (1, 0x10), "sk-se": (1, 0x20), "back": (1, 0x40), "push": (1, 0x80),
    "volume-push": (2, 0x01), "eject": (2, 0x02), "display": (2, 0x04),
    "mfl-left": (0x14, 0x10), "mfl-mode": (0x14, 0x01), "mfl-right": (0x15, 0x10),
    "mfl-ptt": (0x15, 0x01), "mfl-info": (0x17, 0x10),
}
ALIASES = {"tun": "radio", "med": "media", "mail": "name", "traffic": "info", "set": "setup",
           "menu": "push", "enter": "push", "ok": "push", "power": "volume-push"}

JOYSTICK = (None, "n", "ne", "e", "se", "s", "sw", "w", "nw")


def frame(keys=(), turn=0, volume=0, source=0, joystick=None):
    f = bytearray(FRAME)
    for name in keys:
        byte, mask = KEYS[name]
        f[byte] |= mask
    f[4 if volume > 0 else 5] = min(abs(volume), 255)
    f[6 if turn > 0 else 7] = min(abs(turn), 255)
    f[JOYSTICK_BYTE] = JOYSTICK.index(joystick)
    f[SOURCE] = source
    return bytes([CH_KEYPANEL, FRAME]) + bytes(f)


def describe(ch, p):
    if ch == CH_KEYPANEL and len(p) >= 4 and p[0] == 0x22:
        lit = [k for k, (byte, mask) in KEYS.items() if byte < 2 and p[2 + byte] & mask]
        return f"  (light {' '.join(lit)} {'on' if p[1] else 'off'})"
    return ""


class Panel:
    def __init__(self, path, monitor, hold, source, verbose):
        self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.s.connect(path)
        self.monitor, self.hold, self.source, self.verbose = monitor, hold, source, verbose
        self.clock = queue.Queue()
        self.guest = True
        threading.Thread(target=self.reader, daemon=True).start()

    def reader(self):
        buf = b""
        while True:
            d = self.s.recv(4096)
            if not d:
                return
            buf += d
            while len(buf) >= 2 and len(buf) >= 2 + buf[1]:
                ch, n = buf[0], buf[1]
                if ch == CH_CLOCK and n == 8:
                    self.clock.put(struct.unpack("<Q", buf[2:10])[0])
                elif self.verbose:
                    print(f"< ch{ch} {buf[2:2 + n].hex(' ')}{describe(ch, buf[2:2 + n])}", flush=True)
                buf = buf[2 + n:]

    def now(self):
        if not self.guest:
            return None
        self.s.sendall(bytes([CH_CLOCK, 0]))
        try:
            return self.clock.get(timeout=1.0)
        except queue.Empty:
            self.guest = False
            print("no guest clock, using host time", file=sys.stderr)
            return None

    def sleep(self, secs):
        start = self.now()
        if start is None:
            time.sleep(secs)
            return
        end = start + secs * 1000
        while True:
            left = end - start
            if left <= 0:
                return
            time.sleep(min(max(left / 2000, 0.01), 0.05))
            start = self.now()
            if start is None:
                return

    def send(self, **kw):
        self.s.sendall(frame(source=self.source, **kw))

    def shot(self, path):
        if not self.monitor:
            raise ValueError("shot needs -m MONITOR")
        fmt = " -f png" if path.endswith(".png") else ""
        m = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        m.connect(self.monitor)
        m.sendall(f"screendump {os.path.abspath(path)}{fmt}\n".encode())
        time.sleep(0.5)
        m.close()

    def action(self, a):
        name, _, value = a.partition(":")
        name = name.lower()
        if name == "wait":
            self.sleep(float(value))
        elif name == "shot":
            self.shot(value)
        elif name == "keys":
            print(" ".join(KEYS), "| climate:", " ".join(CLIMATE_ACTIONS), "| aliases:", " ".join(f"{k}={v}" for k, v in ALIASES.items()))
        elif name in CLIMATE_ACTIONS:
            text = f"climate={name}".encode()
            self.s.sendall(bytes([CH_VEHICLE, len(text)]) + text)
        elif name in ("turn", "volume"):
            self.send(**{name: int(value)})
            self.send()
        elif name == "joy":
            self.send(joystick=value.lower())
            self.sleep(self.hold)
            self.send()
        else:
            keys = [ALIASES.get(k, k) for k in name.split("+")]
            bad = [k for k in keys if k not in KEYS]
            if bad:
                raise ValueError(f"unknown key {bad[0]!r}; try 'keys'")
            self.send(keys=keys)
            self.sleep(float(value) if value else self.hold)
            self.send()
        self.sleep(0.1)

    def run(self, actions):
        for a in actions:
            self.action(a)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-s", "--socket", default="/tmp/ioc.sock")
    ap.add_argument("-m", "--monitor", help="QEMU monitor socket for shot:")
    ap.add_argument("-t", "--hold", type=float, default=0.2, help="guest seconds a key is held")
    ap.add_argument("--source", type=int, default=0, help="key source byte (0 front panel)")
    ap.add_argument("-v", "--verbose", action="store_true", help="print frames the SH4 sends")
    ap.add_argument("actions", nargs="*")
    args = ap.parse_args()
    p = Panel(args.socket, args.monitor, args.hold, args.source, args.verbose)
    if args.actions:
        p.run(args.actions)
        return
    tty = sys.stdin.isatty()
    while True:
        try:
            line = input("ioc> " if tty else "")
        except EOFError:
            break
        try:
            p.run(line.split("#")[0].split())
        except (ValueError, OSError) as e:
            print(e, file=sys.stderr)


if __name__ == "__main__":
    main()
