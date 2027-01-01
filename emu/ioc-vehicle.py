#!/usr/bin/env python3
"""Drive the emulator's IOC vehicle model, or decode an IOC chardev capture.

QEMU: -chardev socket,id=ioc,path=/tmp/ioc.sock,server=on,wait=off
Usage: ioc-vehicle.py [-s /tmp/ioc.sock] [--log FILE] SETTING... | --decode FILE
  SETTING is name=value: speed (km/h), reverse (0/1), ignition (0/1),
  key (0/1, 0 S-contact off),
  temp (gyro temperature, degrees C), yaw (degrees/s),
  voltage (battery, V), rpm (engine), light (headlights 0/1),
  fuel (low fuel warning 0/1), ami (AMI cable code),
  opsfront/opsrear (parking sensor sectors L,ML,MR,R, sent while reversing;
  0 none, rear outer 1-4 and inner 1-11, front outer 1-6 and inner 1-8),
  or wait:S (seconds).
  --log writes what the SH4 sends meanwhile (same format as the capture);
  --decode prints a capture made with -chardev file,id=ioc,path=FILE.
"""
import argparse
import socket
import sys
import threading
import time

CH_VEHICLE = 0xF5
NAMES = ("speed", "reverse", "ignition", "key", "temp", "yaw", "voltage", "rpm", "light", "fuel", "ami", "opsfront", "opsrear")
OPS = {0: "Set", 1: "Get", 2: "SetGet", 3: "Inc", 4: "Dec", 5: "GetInterface", 0xC: "Status", 0xF: "Error"}


def setting(name, value):
    text = f"{name}={value}".encode()
    return bytes([CH_VEHICLE, len(text)]) + text


def most(p):
    out = []
    i = 2
    for _ in range(p[1] & 0x7F if len(p) > 1 else 0):
        if i >= len(p):
            break
        n = p[i]
        m = p[i + 1:i + 1 + n]
        if len(m) < 9:
            break
        fkt = m[4] << 8 | m[5]
        op = OPS.get(m[6], f"op{m[6]:x}")
        out.append(f"{m[0]:02x}{m[1]:02x} FB {m[2]:02x}.{m[3]:02x} {fkt:03x}.{op} {m[9:].hex(' ')}")
        i += n + 3
    return "; ".join(out)


def decode(path):
    d = open(path, "rb").read()
    i = 0
    while i + 2 <= len(d):
        ch, n = d[i], d[i + 1]
        p = d[i + 2:i + 2 + n]
        i += 2 + n
        text = most(p) if ch == 4 else p.hex(" ")
        print(f"ch{ch} {text}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-s", "--socket", default="/tmp/ioc.sock")
    ap.add_argument("--decode")
    ap.add_argument("--log")
    ap.add_argument("settings", nargs="*")
    args = ap.parse_args()
    if args.decode:
        decode(args.decode)
        return
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    s.connect(args.socket)
    if args.log:
        out = open(args.log, "wb", buffering=0)
        threading.Thread(target=lambda: [out.write(b) for b in iter(lambda: s.recv(4096), b"")],
                         daemon=True).start()
    for a in args.settings:
        if a.startswith("wait:"):
            time.sleep(float(a[5:]))
            continue
        name, _, value = a.partition("=")
        if name not in NAMES or not value:
            sys.exit(f"unknown setting {a!r}; names: {' '.join(NAMES)}")
        s.sendall(setting(name, value))
        time.sleep(0.05)
    s.close()


if __name__ == "__main__":
    main()
