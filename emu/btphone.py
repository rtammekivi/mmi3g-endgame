#!/usr/bin/env python3
"""The MMI's Bluetooth module and one phone in its range, for the emulator.

The 3G High's module is a CSR BlueCore4 on FPGA UART 1 (/dev/serfpga1), driven by PSSBSSProcess (libpal_bt.so) over
H4: HCI with CSR's BCCMD in vendor commands and events (channel 2). This is the module, its radio and a phone
(hands-free audio gateway with phonebook and call lists) that can be paired, connected and called, and that
plays music over A2DP (SBC, and AAC with ffmpeg on PATH) with an AVRCP target for track info and the car's play, pause and skip keys.

QEMU: -chardev socket,id=serfpga1,path=/tmp/bt.sock,server=on,wait=off
      [-chardev socket,id=btpcm,path=/tmp/btpcm.sock,server=on,wait=off]
Run:  btphone.py [-s /tmp/bt.sock] [-c /tmp/btctl.sock] [-v] [--keys FILE]
                 [--pcm /tmp/btpcm.sock --wav-dir DIR [--voice FILE.wav | --tone HZ]]

With --pcm the module's PCM port carries call audio while an audio link is up: what the car sends the phone
goes to DIR/phone-uplink-NNN.wav (8 kHz mono), and the phone sends --voice (8 kHz 16-bit mono WAV, looped) or a
--tone sine (default 1000 Hz). A2DP media is paced by the guest clock that the btpcm socket carries (QEMU sends
8 kHz silence on it outside calls); without --pcm by host time times --speed. Each track is a sine (440, 660, 880,
1320 Hz) unless --music gives a WAV. AAC is LATM from ffmpeg's encoder, preferred when the car's sink has it.
Then: btphone.py -c /tmp/btctl.sock COMMAND...   (or type commands on stdin)

Commands:
  state                      module, phone and call state
  visible on|off             phone discoverable for the car's device search
  pin 1234                   the PIN the user types on the phone (default: accept the car's)
  pair                       phone searches the car and pairs (the car shows its PIN dialog)
  connect | disconnect       phone opens / drops the link to the car
  signal N | battery N       0-5
  operator NAME | roam 0|1 | service 0|1
  ring NUMBER [NAME]         incoming call
  dial NUMBER                outgoing call started on the phone
  answer                     the far end answers an outgoing call
  hangup                     the far end ends the call
  play | pause | stop         the phone's player (AVRCP notifications; a pause suspends the stream after 3 s)
  next | prev | track N      change track
  seek MS                    the phone's player jumps to this position of the track
  a2dp [S] | avrcp           the phone opens AVDTP, discovers the car's sinks and leaves SET_CONFIGURATION to the
                             car's own connect; without one within S guest seconds (default 4) it configures the
                             stream itself (AAC when both have it) / the phone opens AVRCP
  a2dp off                   the phone closes A2DP
  wait S                     pause (in a command list)
"""
import argparse
import heapq
import math
import os
import select
import shutil
import socket
import struct
import subprocess
import sys
import threading
import time

CAR_PIN = None


def log(*a):
    print(time.strftime("%H:%M:%S"), *a, flush=True)


def hexs(b):
    return b.hex(" ")


def addr_str(a):
    return ":".join(f"{x:02X}" for x in reversed(a))


def addr_bytes(s):
    return bytes(reversed(bytes.fromhex(s.replace(":", ""))))


class Timers:
    def __init__(self):
        self.q = []
        self.n = 0

    def at(self, delay, fn, *args):
        self.n += 1
        heapq.heappush(self.q, (guest_now() + delay, self.n, fn, args))

    def timeout(self):
        if not self.q:
            return None
        left = max(0.0, self.q[0][0] - guest_now())
        return min(left, 0.05) if guest_live() else left / GUEST["speed"]

    def run(self):
        now = guest_now()
        while self.q and self.q[0][0] <= now:
            _, _, fn, args = heapq.heappop(self.q)
            fn(*args)


T = Timers()

# ---------------------------------------------------------------------------------------------------------------- SDP


class DE:
    def __init__(self, kind, value, size=None):
        self.kind, self.value, self.size = kind, value, size


def u8(v): return DE("u", v, 1)
def u16(v): return DE("u", v, 2)
def u32(v): return DE("u", v, 4)
def uuid16(v): return DE("uuid", v, 2)
def uuid128(v): return DE("uuid", v, 16)
def text(v): return DE("str", v)
def seq(*v): return DE("seq", list(v))
def boolean(v): return DE("bool", v)


def de_encode(d):
    if d.kind == "u":
        return bytes([0x08 + {1: 0, 2: 1, 4: 2}[d.size]]) + d.value.to_bytes(d.size, "big")
    if d.kind == "uuid":
        if d.size == 2:
            return b"\x19" + d.value.to_bytes(2, "big")
        return b"\x1c" + d.value
    if d.kind == "bool":
        return bytes([0x28, 1 if d.value else 0])
    if d.kind == "str":
        b = d.value.encode()
        return bytes([0x25, len(b)]) + b
    body = b"".join(de_encode(x) for x in d.value)
    if len(body) < 256:
        return bytes([0x35, len(body)]) + body
    return b"\x36" + len(body).to_bytes(2, "big") + body


def de_decode(b, i=0):
    h = b[i]
    t, s = h >> 3, h & 7
    i += 1
    if s < 5:
        n = [1, 2, 4, 8, 16][s]
        if t == 0:
            n = 0
    else:
        w = [1, 2, 4][s - 5]
        n = int.from_bytes(b[i:i + w], "big")
        i += w
    raw = b[i:i + n]
    i += n
    if t == 6:
        out, j = [], 0
        while j < len(raw):
            v, j = de_decode(raw, j)
            out.append(v)
        return ("seq", out), i
    if t == 3:
        if n == 2 or n == 4:
            return ("uuid", int.from_bytes(raw, "big")), i
        return ("uuid", raw), i
    if t in (1, 2):
        return ("u", int.from_bytes(raw, "big")), i
    return ("raw", raw), i


BASE_UUID = bytes.fromhex("0000000000001000800000805f9b34fb")


def uuid_full(u):
    if isinstance(u, int):
        return u.to_bytes(4, "big") + BASE_UUID[4:]
    return u


def record_uuids(rec):
    out = set()

    def walk(d):
        if d.kind == "uuid":
            out.add(uuid_full(d.value))
        elif d.kind == "seq":
            for x in d.value:
                walk(x)
    for v in rec.values():
        walk(v)
    return out


PBAP_TARGET = bytes.fromhex("796135f0f0c511d809660800200c9a66")


def phone_records():
    l2 = uuid16(0x0100)
    rfcomm = uuid16(0x0003)
    obex = uuid16(0x0008)

    def proto(ch, *extra):
        return seq(seq(l2), seq(rfcomm, u8(ch)), *[seq(e) for e in extra])
    return [
        {0x0000: u32(0x10000), 0x0001: seq(uuid16(0x111F), uuid16(0x1203)), 0x0004: proto(1),
         0x0005: seq(uuid16(0x1002)), 0x0009: seq(seq(uuid16(0x111E), u16(0x0105))),
         0x0100: text("Voice Gateway"), 0x0301: u8(1), 0x0311: u16(0x0027)},
        {0x0000: u32(0x10001), 0x0001: seq(uuid16(0x1112), uuid16(0x1203)), 0x0004: proto(2),
         0x0005: seq(uuid16(0x1002)), 0x0009: seq(seq(uuid16(0x1108), u16(0x0100))),
         0x0100: text("Voice Gateway")},
        {0x0000: u32(0x10002), 0x0001: seq(uuid16(0x112F)), 0x0004: proto(19, obex),
         0x0005: seq(uuid16(0x1002)), 0x0009: seq(seq(uuid16(0x1130), u16(0x0100))),
         0x0100: text("Phonebook"), 0x0314: u8(0x03)},
        {0x0000: u32(0x10004), 0x0001: seq(uuid16(0x110A)), 0x0004: seq(seq(l2, u16(PSM_AVDTP)),
                                                                        seq(uuid16(0x0019), u16(0x0102))),
         0x0005: seq(uuid16(0x1002)), 0x0009: seq(seq(uuid16(0x110D), u16(0x0103))),
         0x0100: text("Audio Source"), 0x0311: u16(0x0001)},
        {0x0000: u32(0x10005), 0x0001: seq(uuid16(0x110C)), 0x0004: seq(seq(l2, u16(PSM_AVCTP)),
                                                                        seq(uuid16(0x0017), u16(0x0103))),
         0x0005: seq(uuid16(0x1002)), 0x0009: seq(seq(uuid16(0x110E), u16(0x0104))),
         0x0100: text("AVRCP Target"), 0x0311: u16(0x0001)},
        {0x0000: u32(0x10006), 0x0001: seq(uuid16(0x110E), uuid16(0x110F)),
         0x0004: seq(seq(l2, u16(PSM_AVCTP)), seq(uuid16(0x0017), u16(0x0103))),
         0x0005: seq(uuid16(0x1002)), 0x0009: seq(seq(uuid16(0x110E), u16(0x0104))),
         0x0100: text("AVRCP Controller"), 0x0311: u16(0x0002)},
        {0x0000: u32(0x10003), 0x0001: seq(uuid16(0x1200)), 0x0005: seq(uuid16(0x1002)),
         0x0200: u16(0x0103), 0x0201: u16(0x0001), 0x0202: u16(0x1234), 0x0203: u16(0x0100),
         0x0204: boolean(True), 0x0205: u16(0x0001)},
    ]


def attr_list(rec, ranges):
    items = []
    for aid in sorted(rec):
        if any(lo <= aid <= hi for lo, hi in ranges):
            items += [u16(aid), rec[aid]]
    return seq(*items)


def parse_ranges(d):
    out = []
    for kind, v in d[1]:
        if v > 0xffff:
            out.append((v >> 16, v & 0xffff))
        else:
            out.append((v, v))
    return out


class SdpServer:
    def __init__(self, records):
        self.records = records

    def match(self, pattern):
        want = {uuid_full(v) for _, v in pattern[1]}
        return [r for r in self.records if want <= record_uuids(r)]

    def handle(self, pdu):
        op, tid, _ = struct.unpack(">BHH", pdu[:5])
        p = pdu[5:]
        if op == 0x02:
            pat, i = de_decode(p)
            maxn = struct.unpack(">H", p[i:i + 2])[0]
            recs = self.match(pat)[:maxn]
            body = struct.pack(">HH", len(recs), len(recs)) + b"".join(
                struct.pack(">I", r[0].value) for r in recs) + b"\0"
            return struct.pack(">BHH", 0x03, tid, len(body)) + body
        if op == 0x04:
            handle, maxb = struct.unpack(">IH", p[:6])
            ranges, i = de_decode(p, 6)
            rec = next((r for r in self.records if r[0].value == handle), None)
            if rec is None:
                body = b"\x00\x02"
                return struct.pack(">BHH", 0x01, tid, len(body)) + body
            data = de_encode(attr_list(rec, parse_ranges(ranges)))
            return self.chunk(0x05, tid, data, p[i:], maxb)
        if op == 0x06:
            pat, i = de_decode(p)
            maxb = struct.unpack(">H", p[i:i + 2])[0]
            ranges, j = de_decode(p, i + 2)
            lists = [attr_list(r, parse_ranges(ranges)) for r in self.match(pat)]
            data = de_encode(seq(*lists))
            return self.chunk(0x07, tid, data, p[j:], maxb)
        body = b"\x00\x03"
        return struct.pack(">BHH", 0x01, tid, len(body)) + body

    def chunk(self, op, tid, data, cont, maxb=300):
        start = int.from_bytes(cont[1:1 + cont[0]], "big") if cont and cont[0] else 0
        part = data[start:start + max(7, min(300, maxb))]
        nxt = start + len(part)
        c = b"\x02" + nxt.to_bytes(2, "big") if nxt < len(data) else b"\x00"
        body = struct.pack(">H", len(part)) + part + c
        return struct.pack(">BHH", op, tid, len(body)) + body

# ------------------------------------------------------------------------------------------------------------- RFCOMM


CRC_TABLE = []
for _i in range(256):
    _c = _i
    for _ in range(8):
        _c = (_c >> 1) ^ 0xE0 if _c & 1 else _c >> 1
    CRC_TABLE.append(_c)


def fcs(data):
    c = 0xff
    for b in data:
        c = CRC_TABLE[c ^ b]
    return 0xff - c


SABM, UA, DM, DISC, UIH = 0x2f, 0x63, 0x0f, 0x43, 0xef


class Rfcomm:
    def __init__(self, phone, send):
        self.phone = phone
        self.send = send
        self.initiator = 0
        self.dlcs = {}
        self.credits = {}
        self.cfc = False

    def frame(self, dlci, ctrl, data=b"", cr=None, pf=1, credit=None):
        if cr is None:
            cr = 1 if self.initiator else 0
            if ctrl == UIH:
                cr = self.initiator
        a = (dlci << 2) | (cr << 1) | 1
        c = ctrl | (pf << 4)
        ln = bytes([(len(data) << 1) | 1]) if len(data) < 128 else struct.pack("<H", len(data) << 1)
        head = bytes([a, c]) + ln
        f = fcs(head[:2] if ctrl == UIH else head)
        cr_b = bytes([credit]) if credit is not None else b""
        self.send(head + cr_b + data + bytes([f]))

    def mux(self, typ, data, cr=1):
        self.frame(0, UIH, bytes([(typ << 2) | (cr << 1) | 1, (len(data) << 1) | 1]) + data, pf=0)

    def recv(self, b):
        a, c = b[0], b[1]
        dlci = a >> 2
        cr = (a >> 1) & 1
        pf = (c >> 4) & 1
        ctrl = c & 0xef
        if b[2] & 1:
            n, i = b[2] >> 1, 3
        else:
            n, i = (b[2] | b[3] << 8) >> 1, 4
        if ctrl == SABM:
            if dlci == 0:
                self.initiator = 0
            self.dlcs[dlci] = True
            self.frame(dlci, UA, cr=cr)
            if dlci:
                self.mux(0x38, bytes([(dlci << 2) | 3, 0x8d]))
                self.phone.rfcomm_open(dlci >> 1)
            return
        if ctrl == DISC:
            self.dlcs.pop(dlci, None)
            self.frame(dlci, UA, cr=cr)
            if dlci:
                self.phone.rfcomm_close(dlci >> 1)
            return
        if ctrl != UIH:
            return
        if pf and dlci:
            self.credits[dlci] = self.credits.get(dlci, 0) + b[i]
            i += 1
        data = b[i:i + n]
        if dlci == 0:
            self.control(data)
        elif data:
            self.phone.rfcomm_data(dlci >> 1, data)
            if self.cfc:
                self.frame(dlci, UIH, b"", pf=1, credit=1)

    def control(self, d):
        typ = d[0] >> 2
        cr = (d[0] >> 1) & 1
        n = d[1] >> 1
        v = d[2:2 + n]
        if not cr:
            return
        if typ == 0x20:
            dlci = v[0] & 0x3f
            r = bytearray(v)
            if v[1] >> 4 == 0xf:
                self.cfc = True
                r[1] = 0xe0 | (v[1] & 0xf)
                r[7] = 7
                self.credits[dlci] = v[7]
            else:
                r[1] = v[1] & 0xf
            self.mux(0x20, bytes(r), cr=0)
        elif typ == 0x38:
            self.mux(0x38, v, cr=0)
        elif typ == 0x24:
            self.mux(0x24, v, cr=0)
        elif typ == 0x08:
            self.mux(0x08, v, cr=0)
        elif typ in (0x28, 0x18):
            self.mux(typ, v, cr=0)
        else:
            self.mux(0x04, bytes([d[0]]), cr=0)

    def write(self, ch, data):
        dlci = ch << 1
        if dlci not in self.dlcs:
            return
        while data:
            part, data = data[:120], data[120:]
            if self.cfc:
                self.frame(dlci, UIH, part, pf=1, credit=7)
            else:
                self.frame(dlci, UIH, part, pf=0)

# --------------------------------------------------------------------------------------------------------------- OBEX


def obex_headers(b):
    out, i = {}, 0
    while i < len(b):
        h = b[i]
        k = h >> 6
        if k in (0, 1):
            n = int.from_bytes(b[i + 1:i + 3], "big")
            out[h] = b[i + 3:i + n]
            i += n
        elif k == 2:
            out[h] = b[i + 1]
            i += 2
        else:
            out[h] = b[i + 1:i + 5]
            i += 5
    return out


def obex_hdr(h, v):
    k = h >> 6
    if k in (0, 1):
        return bytes([h]) + (len(v) + 3).to_bytes(2, "big") + v
    if k == 2:
        return bytes([h, v])
    return bytes([h]) + v


def utf16name(b):
    return b.decode("utf-16-be").rstrip("\0")


class Pbap:
    def __init__(self, phone, write):
        self.phone = phone
        self.write = write
        self.buf = b""
        self.pending = b""
        self.req = b""

    def data(self, d):
        self.buf += d
        while len(self.buf) >= 3:
            n = int.from_bytes(self.buf[1:3], "big")
            if len(self.buf) < n:
                return
            pkt, self.buf = self.buf[:n], self.buf[n:]
            self.packet(pkt)

    def reply(self, code, hdrs=b"", extra=b""):
        self.write(bytes([code]) + (3 + len(extra) + len(hdrs)).to_bytes(2, "big") + extra + hdrs)

    def packet(self, p):
        op = p[0]
        if op == 0x80:
            self.reply(0xa0, obex_hdr(0xcb, b"\0\0\0\1") + obex_hdr(0x4a, PBAP_TARGET), b"\x10\x00\x04\x00")
            return
        if op == 0x81:
            self.reply(0xa0)
            return
        if op in (0x03, 0x83):
            self.req += p[3:]
            if op == 0x03 and not self.pending:
                self.reply(0x90)
                return
            if not self.pending:
                h = obex_headers(self.req)
                self.req = b""
                name = utf16name(h.get(0x01, b""))
                typ = h.get(0x42, b"").rstrip(b"\0").decode()
                app = h.get(0x4c, b"")
                self.pending = self.phone.pbap_get(name, typ, app)
                self.pending_app = self.phone.pbap_app
            part, self.pending = self.pending[:900], self.pending[900:]
            app = obex_hdr(0x4c, self.pending_app) if self.pending_app else b""
            self.pending_app = b""
            if self.pending:
                self.reply(0x90, app + obex_hdr(0x48, part))
            else:
                self.reply(0xa0, app + obex_hdr(0x49, part))
            return
        if op in (0x85, 0x02, 0x82):
            self.reply(0xa0)
            return
        self.reply(0xd1)

# ---------------------------------------------------------------------------------------------------------------- SBC


SBC_PROTO = {
  8: [
    0.00000000e+00, 1.56575398e-04, 3.43256425e-04, 5.54620202e-04, 8.23919506e-04, 1.13992507e-03, 1.47640169e-03,
    1.78371725e-03, 2.01182542e-03, 2.10371989e-03, 1.99454554e-03, 1.61656283e-03, 9.02154502e-04, -1.78805361e-04,
    -1.64973098e-03, -3.49717454e-03, 5.65949473e-03, 8.02941163e-03, 1.04584443e-02, 1.27472335e-02, 1.46525263e-02,
    1.59045603e-02, 1.62208471e-02, 1.53184106e-02, 1.29371806e-02, 8.85757540e-03, 2.92408442e-03, -4.91578024e-03,
    -1.46404076e-02, -2.61098752e-02, -3.90751381e-02, -5.31873032e-02, 6.79989431e-02, 8.29847578e-02,
    9.75753918e-02, 1.11196689e-01, 1.23264548e-01, 1.33264415e-01, 1.40753505e-01, 1.45389847e-01, 1.46955068e-01,
    1.45389847e-01, 1.40753505e-01, 1.33264415e-01, 1.23264548e-01, 1.11196689e-01, 9.75753918e-02, 8.29847578e-02,
    -6.79989431e-02, -5.31873032e-02, -3.90751381e-02, -2.61098752e-02, -1.46404076e-02, -4.91578024e-03,
    2.92408442e-03, 8.85757540e-03, 1.29371806e-02, 1.53184106e-02, 1.62208471e-02, 1.59045603e-02, 1.46525263e-02,
    1.27472335e-02, 1.04584443e-02, 8.02941163e-03, -5.65949473e-03, -3.49717454e-03, -1.64973098e-03,
    -1.78805361e-04, 9.02154502e-04, 1.61656283e-03, 1.99454554e-03, 2.10371989e-03, 2.01182542e-03, 1.78371725e-03,
    1.47640169e-03, 1.13992507e-03, 8.23919506e-04, 5.54620202e-04, 3.43256425e-04, 1.56575398e-04,],
  4: [
    0.00000000e+00, 5.36548976e-04, 1.49188357e-03, 2.73370904e-03, 3.83720193e-03, 3.89205149e-03, 1.86581691e-03,
    -3.06012286e-03, 1.09137620e-02, 2.04385087e-02, 2.88757392e-02, 3.21939290e-02, 2.58767811e-02, 6.13245186e-03,
    -2.88217274e-02, -7.76463494e-02, 1.35593274e-01, 1.94987841e-01, 2.46636662e-01, 2.81828203e-01, 2.94315332e-01,
    2.81828203e-01, 2.46636662e-01, 1.94987841e-01, -1.35593274e-01, -7.76463494e-02, -2.88217274e-02,
    6.13245186e-03, 2.58767811e-02, 3.21939290e-02, 2.88757392e-02, 2.04385087e-02, -1.09137620e-02, -3.06012286e-03,
    1.86581691e-03, 3.89205149e-03, 3.83720193e-03, 2.73370904e-03, 1.49188357e-03, 5.36548976e-04,],
}

SBC_OFFSET = {4: [[-1, 0, 0, 0], [-2, 0, 0, 1], [-2, 0, 0, 1], [-2, 0, 0, 1]],
              8: [[-2, 0, 0, 0, 0, 0, 0, 1], [-3, 0, 0, 0, 0, 0, 1, 2], [-4, 0, 0, 0, 0, 0, 1, 2],
                  [-4, 0, 0, 0, 0, 0, 1, 2]]}
SBC_RATES = [16000, 32000, 44100, 48000]
MONO, DUAL, STEREO, JOINT = range(4)


def sbc_crc(bits):
    crc = 0x0f
    for b in bits:
        top = crc >> 7
        crc = (crc << 1) & 0xff
        if top ^ b:
            crc ^= 0x1d
    return crc


def sbc_alloc(cfg, sf):
    nsb, mode, nch = cfg["subbands"], cfg["mode"], cfg["nch"]
    groups = [[0], [1]][:nch] if mode in (MONO, DUAL) else [[0, 1]]
    bits = [[0] * nsb for _ in range(nch)]
    for chs in groups:
        need = {}
        for ch in chs:
            for sb in range(nsb):
                if cfg["snr"]:
                    n = sf[ch][sb]
                elif sf[ch][sb] == 0:
                    n = -5
                else:
                    loud = sf[ch][sb] - SBC_OFFSET[nsb][cfg["fs"]][sb]
                    n = loud // 2 if loud > 0 else loud
                need[ch, sb] = n
        bitpool = cfg["bitpool"]
        slice_ = max(0, max(need.values())) + 1
        bitcount = slicecount = 0
        while True:
            slice_ -= 1
            bitcount += slicecount
            slicecount = 0
            for n in need.values():
                if slice_ + 1 < n < slice_ + 16:
                    slicecount += 1
                elif n == slice_ + 1:
                    slicecount += 2
            if bitcount + slicecount >= bitpool:
                break
        if bitcount + slicecount == bitpool:
            bitcount += slicecount
            slice_ -= 1
        for (ch, sb), n in need.items():
            bits[ch][sb] = 0 if n < slice_ + 2 else min(n - slice_, 16)
        order = [(ch, sb) for sb in range(nsb) for ch in chs]
        for ch, sb in order:
            if bitcount >= bitpool:
                break
            if 2 <= bits[ch][sb] < 16:
                bits[ch][sb] += 1
                bitcount += 1
            elif need[ch, sb] == slice_ + 1 and bitpool > bitcount + 1:
                bits[ch][sb] = 2
                bitcount += 2
        for ch, sb in order:
            if bitcount >= bitpool:
                break
            if bits[ch][sb] < 16:
                bits[ch][sb] += 1
                bitcount += 1
    return bits


class SbcEncoder:
    def __init__(self, cfg):
        self.cfg = cfg
        n = cfg["subbands"]
        self.proto = SBC_PROTO[n]
        self.m = [[math.cos((i + 0.5) * (k - n / 2) * math.pi / n) for k in range(2 * n)] for i in range(n)]
        self.x = [[0.0] * (10 * n) for _ in range(2)]

    def analyse(self, ch, samples):
        n = self.cfg["subbands"]
        x = self.x[ch] = samples[::-1] + self.x[ch][:9 * n]
        z = [c * v for c, v in zip(self.proto, x)]
        y = [sum(z[i + 2 * n * j] for j in range(5)) for i in range(2 * n)]
        return [sum(a * b for a, b in zip(row, y)) for row in self.m]

    def frame(self, pcm):
        cfg = self.cfg
        n, blocks, nch, mode = cfg["subbands"], cfg["blocks"], cfg["nch"], cfg["mode"]
        sb = [[self.analyse(ch, [pcm[(b * n + i) * nch + ch] for i in range(n)]) for ch in range(nch)]
              for b in range(blocks)]
        sf = [[0] * n for _ in range(nch)]
        for ch in range(nch):
            for i in range(n):
                peak = max(abs(sb[b][ch][i]) for b in range(blocks))
                s = 0
                while s < 15 and (2 << s) <= peak:
                    s += 1
                sf[ch][i] = s
        bits = sbc_alloc(cfg, sf)
        out = []

        def put(v, k):
            out.extend((v >> (k - 1 - j)) & 1 for j in range(k))
        put(0x9c, 8)
        put(cfg["fs"], 2)
        put(blocks // 4 - 1, 2)
        put(mode, 2)
        put(cfg["snr"], 1)
        put(1 if n == 8 else 0, 1)
        put(cfg["bitpool"], 8)
        put(0, 8)
        if mode == JOINT:
            put(0, n)
        for ch in range(nch):
            for i in range(n):
                put(sf[ch][i], 4)
        crc = sbc_crc(out[8:16] + out[16:24] + out[32:])
        out[24:32] = [(crc >> (7 - j)) & 1 for j in range(8)]
        for b in range(blocks):
            for ch in range(nch):
                for i in range(n):
                    k = bits[ch][i]
                    if k:
                        levels = (1 << k) - 1
                        q = int((sb[b][ch][i] / (2 << sf[ch][i]) + 1) * levels / 2)
                        put(max(0, min(levels - 1, q)), k)
        out += [0] * (-len(out) % 8)
        return bytes(int("".join(map(str, out[i:i + 8])), 2) for i in range(0, len(out), 8))


def sbc_config(caps):
    fs = next(i for i, m in enumerate((0x80, 0x40, 0x20, 0x10)) if caps[0] & m)
    mode = next(i for i, m in enumerate((0x08, 0x04, 0x02, 0x01)) if caps[0] & m)
    blocks = next(b for b, m in ((4, 0x80), (8, 0x40), (12, 0x20), (16, 0x10)) if caps[1] & m)
    return {"fs": fs, "rate": SBC_RATES[fs], "mode": mode, "nch": 1 if mode == MONO else 2, "blocks": blocks,
            "subbands": 8 if caps[1] & 0x04 else 4, "snr": 1 if caps[1] & 0x02 else 0,
            "bitpool": caps[3]}


# ---------------------------------------------------------------------------------------------------------- A2DP/AVRCP


PSM_AVCTP, PSM_AVDTP = 0x17, 0x19
SBC_CAPS = bytes([0x3f, 0xff, 2, 53])
AAC_CAPS = bytes([0xc0, 0x01, 0x8c, 0x83, 0xe8, 0x00])
FFMPEG = shutil.which("ffmpeg")
ENDPOINTS = {1: (0, SBC_CAPS), 2: (2, AAC_CAPS)} if FFMPEG else {1: (0, SBC_CAPS)}


def codec_caps(codec, caps):
    return b"\x01\x00\x07" + bytes([2 + len(caps), 0x00, codec]) + caps


def aac_choose(car):
    br = (car[3] & 0x7f) << 16 | car[4] << 8 | car[5]
    br = min(br or 256000, 256000)
    rate = 0x01 if car[1] & 0x01 else 0
    return bytes([0x80 if car[0] & 0x80 else 0x40, rate, (0 if rate else 0x80) | (0x04 if car[2] & 0x04 else 0x08),
                  (car[3] & 0x80) | br >> 16, (br >> 8) & 0xff, br & 0xff])


def aac_config(caps):
    return {"codec": "aac", "rate": 44100 if caps[1] & 0x01 else 48000, "nch": 2 if caps[2] & 0x04 else 1,
            "bitrate": (caps[3] & 0x7f) << 16 | caps[4] << 8 | caps[5], "vbr": caps[3] >> 7}


def stream_config(codec, caps):
    return aac_config(caps) if codec == 2 else sbc_config(caps)


def loas_split(d):
    out = []
    i = 0
    while i + 3 <= len(d) and (d[i] << 3 | d[i + 1] >> 5) == 0x2b7:
        n = (d[i + 1] & 0x1f) << 8 | d[i + 2]
        out.append(d[i + 3:i + 3 + n])
        i += 3 + n
    return out
GUEST = {"pcm": None, "speed": 1.0, "t": 0.0, "samples": 0, "host": time.monotonic()}


def guest_live():
    p = GUEST["pcm"]
    return bool(p and p.sock)


def guest_now():
    p = GUEST["pcm"]
    host = time.monotonic()
    samples = p.samples if p else 0
    if guest_live():
        GUEST["t"] += (samples - GUEST["samples"]) / 8000.0
    else:
        GUEST["t"] += (host - GUEST["host"]) * GUEST["speed"]
    GUEST["samples"], GUEST["host"] = samples, host
    return GUEST["t"]


TRACKS = [("Virtual Track One", "Virtual Artist", "Emulator Sessions", 440.0),
          ("Second Song", "Another Artist", "Emulator Sessions", 660.0),
          ("Third Tune", "Virtual Artist", "Late Album", 880.0),
          ("Fourth Piece", "Band of Tones", "Late Album", 1320.0)]
TRACK_MS = 180000


class Player:
    def __init__(self, music=None):
        self.track = 0
        self.status = 0
        self.pos_ms = 0
        self.pos_at = None
        self.music = music
        self.music_path = None
        self.cache = {}
        self.listeners = []
        self.track_ms = TRACK_MS
        self.moves = 0
        self.tail_ms = 0
        self.gap_frames = 0
        self.step_s = 0

    def position(self):
        if self.status == 1 and self.pos_at is not None:
            return min(self.track_ms, self.pos_ms + int((guest_now() - self.pos_at) * 1000))
        return self.pos_ms

    def meta(self):
        t = TRACKS[self.track % len(TRACKS)]
        return {1: t[0], 2: t[1], 3: t[2], 4: str(self.track % len(TRACKS) + 1), 5: str(len(TRACKS)),
                6: "Test", 7: str(self.track_ms)}

    def frames(self, cfg, silent=False, track=None):
        track = self.track if track is None else track
        key = (None if silent else track % len(TRACKS), tuple(sorted(cfg.items())))
        if key not in self.cache:
            hz = 0 if silent else TRACKS[key[0]][3]
            enc = self.encode_aac(cfg, hz) if cfg.get("codec") == "aac" else self.encode(cfg, hz)
            self.cache.setdefault(key, enc)
        return self.cache[key]

    def warm(self, cfg):
        def run():
            self.frames(cfg, True)
            for t in range(len(TRACKS)):
                self.frames(cfg, track=self.track + t)
        threading.Thread(target=run, daemon=True).start()

    def what(self, hz):
        return f"track {[t[3] for t in TRACKS].index(hz) + 1}" if hz else "silence"

    def encode_aac(self, cfg, hz):
        t0 = time.monotonic()
        rate, nch = cfg["rate"], cfg["nch"]
        if not hz:
            src = ["-f", "lavfi", "-i", f"aevalsrc=0|0:s={rate}:d=1"]
        elif self.music_path:
            src = ["-i", self.music_path]
        else:
            step = f"*(1+0.125*floor(t/{self.step_s}))" if self.step_s else ""
            wave = f"0.3*sin(2*PI*{hz}{step}*t)"
            src = ["-f", "lavfi", "-i", f"aevalsrc={wave}|{wave}:s={rate}:d={self.track_ms / 1000}"]
        mode = ["-q:a", "2"] if cfg["vbr"] else ["-b:a", str(cfg["bitrate"])]
        r = subprocess.run([FFMPEG, "-hide_banner", "-loglevel", "error", *src, "-ac", str(nch), "-ar", str(rate),
                            "-c:a", "aac", *mode, "-f", "latm", "-"], capture_output=True, check=True)
        out = loas_split(r.stdout)
        log(f"a2dp: encoded {len(out)} AAC frames ({sum(map(len, out)) // max(1, len(out))} bytes average) for "
            f"{self.what(hz)} in {time.monotonic() - t0:.1f}s")
        return out

    def encode(self, cfg, hz):
        t0 = time.monotonic()
        enc = SbcEncoder(cfg)
        spf = cfg["blocks"] * cfg["subbands"]
        rate, nch = cfg["rate"], cfg["nch"]
        if not hz:
            n = (rate + spf - 1) // spf
            src = [0] * (2 * n * spf)
        elif self.music:
            src = self.music
            n = len(src) // 2 // spf
        else:
            n = (rate + spf - 1) // spf
            cycles = max(1, round(hz * n * spf / rate))
            w = 2 * math.pi * cycles / (n * spf)
            src = [int(10000 * math.sin(w * i)) for i in range(n * spf) for _ in (0, 1)]
        out = []
        for f in range(n):
            blk = src[2 * f * spf:2 * (f + 1) * spf]
            if nch == 1:
                blk = [(blk[2 * i] + blk[2 * i + 1]) // 2 for i in range(spf)]
            out.append(enc.frame(blk))
        log(f"a2dp: encoded {n} SBC frames ({len(out[0])} bytes) for {self.what(hz)} "
            f"in {time.monotonic() - t0:.1f}s")
        return out

    def set(self, status=None, track=None):
        pos = self.position()
        if track is not None:
            self.track = track % len(TRACKS)
            pos = 0
            self.moves += 1
        self.pos_ms = pos
        self.pos_at = guest_now()
        changed_status = status is not None and status != self.status
        if status is not None:
            self.status = status
        for fn in self.listeners:
            fn(track is not None, changed_status)


    def seek(self, ms):
        self.pos_ms = max(0, min(self.track_ms, ms))
        self.pos_at = guest_now()
        self.moves += 1
        for fn in self.listeners:
            fn(False, False)


class A2dp:
    def __init__(self, ctl, lk):
        self.ctl, self.lk = ctl, lk
        self.sig = None
        self.media = None
        self.state = "idle"
        self.cfg = None
        self.caps = None
        self.codec = 0
        self.int_seid = 0
        self.acp_seid = 1
        self.sinks = []
        self.found = {}
        self.label = 0
        self.pending = {}
        self.seq = 0
        self.ts = 0
        self.t0 = 0.0
        self.sent = 0
        self.idx = 0
        self.frames = None
        self.want = None
        self.moves = 0
        self.after = None
        self.tail_left = 0
        self.gap_left = 0
        self.suspend_at = None

    @property
    def player(self):
        return self.ctl.phone.player

    def send_sig(self, data):
        ch = self.lk.chans.get(self.sig)
        if ch:
            self.ctl.l2_send(self.lk, ch["dcid"], data)

    def reply(self, label, sig, data=b"", mtype=2):
        self.send_sig(bytes([label << 4 | mtype, sig]) + data)

    def command(self, sig, data=b""):
        self.label = (self.label + 1) % 16
        self.pending[self.label] = sig
        log(f"avdtp: phone > {AVDTP_NAMES.get(sig, sig)}")
        self.send_sig(bytes([self.label << 4, sig]) + data)

    def recv(self, d):
        if len(d) < 2:
            return
        label, ptype, mtype = d[0] >> 4, (d[0] >> 2) & 3, d[0] & 3
        sig = d[1] & 0x3f
        p = d[2:]
        if ptype:
            log(f"avdtp: fragmented packet {hexs(d[:8])} ignored")
            return
        if mtype:
            want = self.pending.pop(label, None)
            log(f"avdtp: car {'accepts' if mtype == 2 else 'rejects'} {AVDTP_NAMES.get(sig, sig)} {hexs(p)}")
            if mtype != 2 or want != sig:
                return
            if sig == 0x07:
                self.stream_start()
            elif sig == 0x09:
                self.state = "open"
            elif sig == 0x01:
                self.sinks = [p[i] >> 2 for i in range(0, len(p) - 1, 2)
                              if not p[i] & 2 and p[i + 1] >> 4 == 0 and p[i + 1] & 8]
                self.found = {}
                if not self.sinks:
                    return log("a2dp: the car has no free audio sink endpoint")
                return self.command(0x02, bytes([self.sinks[0] << 2]))
            elif sig == 0x02:
                seid = self.sinks.pop(0) if self.sinks else self.int_seid
                codec, car = self.parse_caps(p)
                if car is not None and any(c == codec for c, _ in ENDPOINTS.values()):
                    self.found.setdefault(codec, (seid, car))
                if self.sinks:
                    return self.command(0x02, bytes([self.sinks[0] << 2]))
                codec = 2 if 2 in self.found else 0
                if codec not in self.found:
                    return log("a2dp: the car's sinks have no codec the phone sends")
                self.int_seid, car = self.found[codec]
                self.codec, self.acp_seid = codec, next(k for k, (c, _) in ENDPOINTS.items() if c == codec)
                if codec == 2:
                    self.caps = aac_choose(car)
                else:
                    self.caps = bytes([pick(car[0] >> 4, (2, 1, 8, 4)) << 4 | pick(car[0] & 15, (1, 2, 8, 4)),
                                       pick(car[1] >> 4, (1, 2, 4, 8)) << 4 | pick((car[1] >> 2) & 3, (1, 2)) << 2 |
                                       pick(car[1] & 3, (1, 2)), max(2, car[2]), min(53, car[3])])
                self.cfg = stream_config(codec, self.caps)
                self.car_active = False
                T.at(self.ctl.phone.a2dp_wait, self.configure)
            elif sig == 0x03:
                self.state = "configured"
                log(f"a2dp: configured {self.cfg}")
                self.command(0x06, bytes([self.int_seid << 2]))
            elif sig == 0x06:
                self.state = "open"
                self.ctl.l2_connect(self.lk, PSM_AVDTP, self.media_open)
            return
        log(f"avdtp: car < {AVDTP_NAMES.get(sig, sig)} {hexs(p)}")
        self.car_active = True
        if sig == 0x01 and 0x03 in self.pending.values():
            self.pending = {k: v for k, v in self.pending.items() if v != 0x03}
            log("a2dp: the car connects while the phone's SET_CONFIGURATION waits: the phone aborts it")
            self.command(0x0a, bytes([self.int_seid << 2]))
            self.cfg = None
        if sig == 0x01:
            busy = self.state in ("configured", "open", "streaming")
            self.reply(label, sig, b"".join(bytes([k << 2 | (2 if busy and k == self.acp_seid else 0), 0x00])
                                            for k in ENDPOINTS))
        elif sig in (0x02, 0x0c):
            ep = ENDPOINTS.get(p[0] >> 2 if p else 1)
            if not ep:
                return self.reply(label, sig, b"\x12", 3)
            self.reply(label, sig, codec_caps(*ep))
        elif sig == 0x03:
            acp = p[0] >> 2
            codec, caps = self.parse_caps(p[2:])
            if caps is None or acp not in ENDPOINTS or ENDPOINTS[acp][0] != codec:
                self.reply(label, sig, b"\x07\x29", 3)
                return
            self.acp_seid, self.int_seid, self.codec, self.caps = acp, p[1] >> 2, codec, caps
            self.cfg = stream_config(codec, caps)
            self.state = "configured"
            log(f"a2dp: configured {self.cfg}")
            self.reply(label, sig)
        elif sig == 0x05:
            codec, caps = self.parse_caps(p[1:])
            if caps is not None and codec == self.codec:
                self.caps, self.cfg = caps, stream_config(codec, caps)
            self.reply(label, sig)
        elif sig == 0x04:
            self.reply(label, sig, codec_caps(self.codec, self.caps) if self.caps else codec_caps(0, SBC_CAPS))
        elif sig == 0x06:
            self.state = "open"
            self.reply(label, sig)
        elif sig == 0x07:
            self.reply(label, sig)
            self.stream_start()
        elif sig == 0x09:
            self.reply(label, sig)
            self.state = "open"
            log("a2dp: car suspended the stream")
        elif sig in (0x08, 0x0a):
            self.reply(label, sig)
            self.state = "idle" if sig == 0x0a else "closing"
        elif sig == 0x0d:
            self.reply(label, sig)
        else:
            self.send_sig(bytes([label << 4 | 1, sig]))

    def parse_caps(self, b):
        i = 0
        while i + 2 <= len(b):
            cat, n = b[i], b[i + 1]
            v = b[i + 2:i + 2 + n]
            if cat == 7 and len(v) >= 2 and v[0] >> 4 == 0:
                if v[1] == 0 and len(v) >= 6:
                    return 0, bytes(v[2:6])
                if v[1] == 2 and len(v) >= 8:
                    return 2, bytes(v[2:8])
                return v[1], None
            i += 2 + n
        return None, None

    def connect(self):
        if self.sig in self.lk.chans:
            if self.state == "open" and self.media:
                self.play()
            return
        self.ctl.l2_connect(self.lk, PSM_AVDTP, self.sig_open)

    def sig_open(self, cid):
        self.sig = cid
        self.car_active = False
        self.initiate()

    def close(self):
        for cid in (self.media, self.sig):
            ch = self.lk.chans.pop(cid, None) if cid else None
            if ch:
                self.lk.sig_id = (self.lk.sig_id % 200) + 1
                self.ctl.sig(self.lk, 0x06, self.lk.sig_id, struct.pack("<HH", ch["dcid"], cid))
        self.lk.a2dp = A2dp(self.ctl, self.lk)
        log("a2dp: the phone closed A2DP")

    def configure(self):
        if self.car_active or self.state != "idle" or self.sig not in self.lk.chans:
            log("a2dp: the car connects the stream itself")
            return
        log("a2dp: the car did not connect, the phone configures the stream")
        self.command(0x03, bytes([self.int_seid << 2, self.acp_seid << 2]) + codec_caps(self.codec, self.caps))

    def initiate(self):
        if self.sig in self.lk.chans and not self.car_active and self.state == "idle":
            self.command(0x01)

    def media_open(self, cid):
        self.media = cid
        log("a2dp: media channel open")
        if self.player.status == 1:
            self.command(0x07, bytes([self.int_seid << 2]))

    def stream_start(self):
        self.state = "streaming"
        self.t0 = guest_now()
        self.sent = 0
        log(f"a2dp: streaming track {self.player.track + 1} ({'playing' if self.player.status == 1 else 'paused'})")
        if self.player.status != 1:
            self.player.set(status=1)
        self.player.warm(dict(self.cfg))
        self.ctl.a2dp_tick()

    def play(self):
        self.suspend_at = None
        if self.state == "open" and self.media:
            self.command(0x07, bytes([self.int_seid << 2]))
        elif self.state == "streaming":
            self.t0 = guest_now()
            self.sent = 0

    def pause(self):
        if self.state == "streaming":
            self.suspend_at = guest_now() + 3.0

    def pump(self):
        if self.state != "streaming" or not self.media or not self.cfg:
            return
        if self.suspend_at is not None and guest_now() >= self.suspend_at:
            self.suspend_at = None
            self.command(0x09, bytes([self.int_seid << 2]))
            return
        silent = self.player.status != 1
        if silent and self.suspend_at is None:
            self.t0 = guest_now()
            self.sent = 0
            return
        ch = self.lk.chans.get(self.media)
        if not ch:
            return
        frames = self.player.frames(self.cfg, silent)
        rate = self.cfg["rate"]
        aac = self.cfg.get("codec") == "aac"
        spf = 1024 if aac else self.cfg["blocks"] * self.cfg["subbands"]
        if frames is not self.want or self.player.moves != self.moves:
            self.move(frames, silent, aac, rate, spf)
        due = (guest_now() - self.t0 + 0.15) * rate
        if due - self.sent > rate:
            self.sent = int(due - rate * 0.15)
        mtu = ch.get("mtu", 672)
        if aac:
            while self.sent < due:
                au = self.next_frame()
                for i in range(0, len(au), mtu - 12):
                    last = i + mtu - 12 >= len(au)
                    hdr = struct.pack(">BBHII", 0x80, 0x60 | (0x80 if last else 0), self.seq & 0xffff,
                                      self.ts & 0xffffffff, 1)
                    self.ctl.l2_send(self.lk, ch["dcid"], hdr + au[i:i + mtu - 12])
                    self.seq += 1
                self.ts += spf
                self.sent += spf
            return
        per = max(1, min(15, (mtu - 13) // len(frames[0])))
        while self.sent < due:
            body = b""
            for _ in range(per):
                body += self.next_frame()
            hdr = struct.pack(">BBHII", 0x80, 0x60, self.seq & 0xffff, self.ts & 0xffffffff, 1)
            self.ctl.l2_send(self.lk, ch["dcid"], hdr + bytes([per]) + body)
            self.seq += 1
            self.ts += per * spf
            self.sent += per * spf


    def move(self, frames, silent, aac, rate, spf):
        pl = self.player
        start = pl.position() * rate // 1000 // spf % len(frames) if aac and not silent else 0
        quiet = pl.frames(self.cfg, True)
        tail = pl.tail_ms * rate // 1000 // spf
        self.want, self.moves = frames, pl.moves
        if not tail or silent or self.frames is None or self.frames is quiet:
            self.frames, self.idx, self.after = frames, start, None
            self.tail_left = self.gap_left = 0
            return
        if self.after is None:
            self.tail_left, self.gap_left = tail, pl.gap_frames
        self.after = (frames, start)
        log(f"a2dp: {self.tail_left} more frames of the old audio, {self.gap_left} silent, then frame {start}")

    def next_frame(self):
        if self.tail_left:
            self.tail_left -= 1
        elif self.after:
            if self.gap_left:
                self.gap_left -= 1
                return self.player.frames(self.cfg, True)[0]
            (self.frames, self.idx), self.after = self.after, None
        au = self.frames[self.idx]
        self.idx = (self.idx + 1) % len(self.frames)
        return au


def pick(mask, order):
    return next((m for m in order if mask & m), 0)


AVDTP_NAMES = {1: "DISCOVER", 2: "GET_CAPABILITIES", 3: "SET_CONFIGURATION", 4: "GET_CONFIGURATION",
               5: "RECONFIGURE", 6: "OPEN", 7: "START", 8: "CLOSE", 9: "SUSPEND", 10: "ABORT",
               12: "GET_ALL_CAPABILITIES", 13: "DELAYREPORT"}
PASS_NAMES = {0x41: "VOLUME_UP", 0x42: "VOLUME_DOWN", 0x44: "PLAY", 0x45: "STOP", 0x46: "PAUSE",
              0x48: "REWIND", 0x49: "FAST_FORWARD", 0x4b: "FORWARD", 0x4c: "BACKWARD"}
AVC_STABLE, AVC_ACCEPTED, AVC_REJECTED, AVC_NOT_IMPL, AVC_CHANGED, AVC_INTERIM = 0x0c, 0x09, 0x0a, 0x08, 0x0d, 0x0f


class Avrcp:
    def __init__(self, ctl, lk):
        self.ctl, self.lk = ctl, lk
        self.cid = None
        self.reg = {}
        self.label = 0
        self.car_volume = None

    @property
    def player(self):
        return self.ctl.phone.player

    def send(self, label, cr, avc):
        ch = self.lk.chans.get(self.cid)
        if ch:
            self.ctl.l2_send(self.lk, ch["dcid"], bytes([label << 4 | cr << 1]) + b"\x11\x0e" + avc)

    def vendor(self, label, ctype, pdu, params=b"", cr=1):
        self.send(label, cr, bytes([ctype, 0x48, 0x00, 0x00, 0x19, 0x58, pdu, 0]) +
                  struct.pack(">H", len(params)) + params)

    def connect(self):
        self.ctl.l2_connect(self.lk, PSM_AVCTP, self.chan_open)

    def chan_open(self, cid):
        self.cid = cid
        self.opened()

    def opened(self):
        T.at(1.0, self.ask_car)

    def ask_car(self):
        if self.cid in self.lk.chans:
            self.label = (self.label + 1) % 16
            self.vendor(self.label, 0x01, 0x10, b"\x03", cr=0)

    def recv(self, d):
        if len(d) < 6:
            return
        label, cr = d[0] >> 4, (d[0] >> 1) & 1
        f = d[3:]
        ctype, opcode, ops = f[0] & 0x0f, f[2], f[3:]
        if cr:
            self.response(ctype, opcode, ops)
            return
        if opcode == 0x30:
            self.send(label, 1, bytes([AVC_STABLE, 0xff, 0x30, 0x07, 0x48, 0x00, 0x19, 0x58]))
        elif opcode == 0x31:
            self.send(label, 1, bytes([AVC_STABLE, 0xff, 0x31, 0x07, 0x48, 0xff, 0xff, 0xff]))
        elif opcode == 0x7c:
            self.send(label, 1, bytes([AVC_ACCEPTED, f[1], 0x7c]) + ops)
            op, rel = ops[0] & 0x7f, ops[0] & 0x80
            log(f"avrcp: car {'releases' if rel else 'presses'} {PASS_NAMES.get(op, hex(op))}")
            if not rel:
                self.ctl.phone.key(op)
        elif opcode == 0x00 and len(ops) >= 7:
            self.vendor_cmd(label, ops[3], ops[7:7 + struct.unpack(">H", ops[5:7])[0]])
        else:
            self.send(label, 1, bytes([AVC_NOT_IMPL]) + f[1:])

    def vendor_cmd(self, label, pdu, p):
        pl = self.player
        if pdu == 0x10:
            if p[:1] == b"\x02":
                return self.vendor(label, AVC_STABLE, pdu, b"\x02\x01\x00\x19\x58")
            ev = [1, 2, 3, 4, 5]
            return self.vendor(label, AVC_STABLE, pdu, bytes([3, len(ev)] + ev))
        if pdu in (0x11, 0x13, 0x15):
            return self.vendor(label, AVC_STABLE, pdu, b"\x00")
        if pdu in (0x12, 0x14, 0x16):
            return self.vendor(label, AVC_REJECTED, pdu, b"\x01")
        if pdu in (0x17, 0x18):
            return self.vendor(label, AVC_STABLE, pdu)
        if pdu == 0x20:
            n = p[8] if len(p) > 8 else 0
            ids = [struct.unpack(">I", p[9 + 4 * i:13 + 4 * i])[0] for i in range(n)] or list(range(1, 8))
            meta = pl.meta()
            out = b""
            cnt = 0
            for a in ids:
                if a in meta:
                    v = meta[a].encode()
                    out += struct.pack(">IHH", a, 0x6a, len(v)) + v
                    cnt += 1
            log(f"avrcp: car reads track info {ids}: {meta[1]!r} / {meta[2]!r}")
            return self.vendor(label, AVC_STABLE, pdu, bytes([cnt]) + out)
        if pdu == 0x30:
            return self.vendor(label, AVC_STABLE, pdu, struct.pack(">IIB", pl.track_ms, pl.position(), pl.status))
        if pdu == 0x31:
            ev = p[0]
            val = self.event_value(ev)
            if val is None:
                return self.vendor(label, AVC_REJECTED, pdu, b"\x01")
            self.reg[ev] = label
            log(f"avrcp: car registers event {ev}")
            return self.vendor(label, AVC_INTERIM, pdu, bytes([ev]) + val)
        if pdu == 0x50:
            v = p[0] & 0x7f
            log(f"avrcp: car sets absolute volume {v}")
            return self.vendor(label, AVC_ACCEPTED, pdu, bytes([v]))
        log(f"avrcp: car vendor pdu {pdu:02x} {hexs(p)} rejected")
        self.vendor(label, AVC_REJECTED, pdu, b"\x00")

    def event_value(self, ev):
        pl = self.player
        if ev == 1:
            return bytes([pl.status])
        if ev == 2:
            return struct.pack(">Q", 0)
        if ev in (3, 4):
            return b""
        if ev == 5:
            return struct.pack(">I", pl.position())
        return None

    def notify(self, ev):
        if ev in self.reg:
            label = self.reg.pop(ev)
            self.vendor(label, AVC_CHANGED, 0x31, bytes([ev]) + self.event_value(ev))

    def changed(self, track, status):
        if track:
            self.notify(2)
            self.notify(4)
        if status:
            self.notify(1)
        self.notify(5)

    def response(self, ctype, opcode, ops):
        if opcode != 0x00 or len(ops) < 7:
            log(f"avrcp: car answers opcode {opcode:02x} ctype {ctype:x}")
            return
        pdu, p = ops[3], ops[7:]
        if pdu == 0x10 and p[:1] == b"\x03":
            log(f"avrcp: car events {list(p[2:2 + p[1]])}")
            if 0x0d in p[2:2 + p[1]]:
                self.label = (self.label + 1) % 16
                self.vendor(self.label, 0x03, 0x31, b"\x0d\x00\x00\x00\x00", cr=0)
        elif pdu == 0x31 and p[:1] == b"\x0d":
            self.car_volume = p[1] & 0x7f
            log(f"avrcp: car volume {self.car_volume} ({'changed' if ctype == AVC_CHANGED else 'interim'})")
            if ctype == AVC_CHANGED:
                self.label = (self.label + 1) % 16
                self.vendor(self.label, 0x03, 0x31, b"\x0d\x00\x00\x00\x00", cr=0)
        else:
            log(f"avrcp: car answers pdu {pdu:02x} ctype {ctype:x} {hexs(p)}")

# -------------------------------------------------------------------------------------------------------------- phone


CIND = [("service", "(0,1)"), ("call", "(0,1)"), ("callsetup", "(0-3)"), ("callheld", "(0-2)"),
        ("signal", "(0-5)"), ("roam", "(0,1)"), ("battchg", "(0-5)")]

CONTACTS = [("Anna Example", "+4915112345678"), ("Bob Muster", "+49891234567"), ("Mailbox", "+4917133"),
            ("Carla Rossi", "+390612345678"), ("Daniel Smith", "+441632960123")]
CALLS = {"ich": [("+4915112345678", "20261219T181500")], "och": [("+49891234567", "20261219T120000")],
         "mch": [("+441632960123", "20261218T093000")]}


class Phone:
    def __init__(self, key_file=None):
        self.key_file = key_file
        self.addr = addr_bytes("00:1A:7D:DA:71:13")
        self.name = "Virtual Phone"
        self.cod = 0x5a020c
        self.visible = True
        self._link_key = None
        if key_file and os.path.exists(key_file):
            self._link_key = bytes.fromhex(open(key_file).read().strip()) or None
        self.pin = None
        self.vendor, self.model, self.revision = "Nokia", "6300", "V 07.21"
        self.service, self.signal, self.roam, self.battery = 1, 4, 0, 4
        self.operator = "Virtual Mobile"
        self.calls = []
        self.call_next = 1
        self.link = None
        self.ag = {}
        self.pbap_app = b""
        self.sdp = SdpServer(phone_records())
        self.ring_on = False
        self.player = Player()
        self.a2dp_wait = 4.0
        self.player.listeners.append(self.player_changed)

    def player_changed(self, track, status):
        if self.link:
            self.link.avrcp.changed(track, status)
            if track and self.link.a2dp.state == "streaming":
                self.link.a2dp.t0 = guest_now()
                self.link.a2dp.sent = 0
        log(f"player: track {self.player.track + 1} {self.player.meta()[1]!r} "
            f"{['stopped', 'playing', 'paused'][self.player.status]}")

    def check_end(self):
        pl = self.player
        if pl.status != 1 or pl.position() < pl.track_ms:
            return
        a2dp = self.link.a2dp if self.link else None
        if self.link:
            self.link.avrcp.notify(3)
        if pl.track + 1 < len(TRACKS):
            log(f"player: track {pl.track + 1} ended")
            keep = (a2dp.t0, a2dp.sent) if a2dp else None
            pl.set(track=pl.track + 1)
            if keep:
                a2dp.t0, a2dp.sent = keep
        else:
            log("player: the last track ended, the phone stops")
            pl.set(status=0)
            if a2dp:
                a2dp.pause()

    def key(self, op):
        pl = self.player
        a2dp = self.link.a2dp if self.link else None
        if op == 0x44:
            pl.set(status=1)
            if a2dp:
                a2dp.play()
        elif op in (0x46, 0x45):
            pl.set(status=2 if op == 0x46 else 0)
            if a2dp:
                a2dp.pause()
        elif op == 0x4b:
            pl.set(track=pl.track + 1)
        elif op == 0x4c:
            pl.set(track=pl.track - 1)

    @property
    def link_key(self):
        return self._link_key

    @link_key.setter
    def link_key(self, key):
        self._link_key = key
        if self.key_file:
            with open(self.key_file, "w") as f:
                f.write(key.hex() if key else "")

    def ind(self):
        call = 1 if any(c["stat"] in (0, 1) for c in self.calls) else 0
        setup = 0
        for c in self.calls:
            setup = {4: 1, 5: 1, 2: 2, 3: 3}.get(c["stat"], setup)
        held = 1 if any(c["stat"] == 1 for c in self.calls) else 0
        return [self.service, call, setup, held, self.signal, self.roam, self.battery]

    def at_ch(self):
        for ch in (1, 2):
            if self.link and ch in self.link.rf_open:
                return ch
        return None

    def at_send(self, s):
        ch = self.at_ch()
        if ch and self.link:
            log("phone >", s)
            self.link.rf.write(ch, ("\r\n" + s + "\r\n").encode())

    def update(self, before):
        after = self.ind()
        if self.link and self.ag.get("cmer"):
            for i, (a, b) in enumerate(zip(before, after)):
                if a != b:
                    self.at_send(f"+CIEV: {i + 1},{b}")

    def rfcomm_open(self, ch):
        log(f"phone: rfcomm channel {ch} open")
        self.link.rf_open.add(ch)
        if ch == 19:
            self.link.pbap = Pbap(self, lambda d: self.link.rf.write(19, d))

    def rfcomm_close(self, ch):
        log(f"phone: rfcomm channel {ch} closed")
        if self.link:
            self.link.rf_open.discard(ch)

    def rfcomm_data(self, ch, data):
        if ch == 19:
            self.link.pbap.data(data)
            return
        buf = self.link.at_buf.get(ch, b"") + data
        while b"\r" in buf:
            line, buf = buf.split(b"\r", 1)
            line = line.strip().decode(errors="replace")
            if line:
                self.at(line)
        self.link.at_buf[ch] = buf

    def ok(self, *lines):
        for s in lines:
            self.at_send(s)
        self.at_send("OK")

    def at(self, cmd):
        log("phone <", cmd)
        u = cmd.upper()
        if not u.startswith("AT"):
            return
        body = cmd[2:]
        ub = u[2:]
        before = self.ind()
        if ub.startswith("+BRSF="):
            self.ag["hf"] = int(body[6:] or 0)
            return self.ok("+BRSF: 871")
        if ub == "+CIND=?":
            return self.ok("+CIND: " + ",".join(f'("{n}",{r})' for n, r in CIND))
        if ub == "+CIND?":
            return self.ok("+CIND: " + ",".join(str(v) for v in self.ind()))
        if ub.startswith("+CMER="):
            self.ag["cmer"] = body.split(",")[-1].strip() == "1"
            return self.ok()
        if ub == "+CHLD=?":
            return self.ok("+CHLD: (0,1,1x,2,2x,3,4)")
        if ub.startswith("+CLIP=") or ub.startswith("+CCWA=") or ub.startswith("+CMEE=") or \
                ub.startswith("+NREC=") or ub.startswith("+VGS=") or ub.startswith("+VGM=") or \
                ub.startswith("+BIA=") or ub.startswith("+CSCS=") or ub == "E0" or ub.startswith("+CREG="):
            return self.ok()
        if ub == "+CSCS?":
            return self.ok('+CSCS: "UTF-8"')
        if ub == "+CSCS=?":
            return self.ok('+CSCS: ("GSM","UCS2","UTF-8")')
        if ub.startswith("+COPS="):
            return self.ok()
        if ub == "+COPS?":
            return self.ok(f'+COPS: 0,0,"{self.operator}"')
        if ub in ("+CGMI", "+GMI"):
            return self.ok(self.vendor)
        if ub in ("+CGMM", "+GMM"):
            return self.ok(self.model)
        if ub in ("+CGMR", "+GMR"):
            return self.ok(self.revision)
        if ub == "+CGSN":
            return self.ok("356938035643809")
        if ub == "+CIMI":
            return self.ok("262011234567890")
        if ub == "+CNUM":
            return self.ok('+CNUM: ,"+4917012345678",145,,4')
        if ub == "+CSQ":
            return self.ok(f"+CSQ: {self.signal * 6},99")
        if ub == "+CBC":
            return self.ok(f"+CBC: 0,{self.battery * 20}")
        if ub == "+CREG?":
            return self.ok(f"+CREG: 0,{1 if self.service else 0}")
        if ub == "+CPIN?":
            return self.ok("+CPIN: READY")
        if ub == "+CLCC":
            lines = []
            for c in self.calls:
                t = 145 if c["number"].startswith("+") else 129
                lines.append(f'+CLCC: {c["id"]},{c["dir"]},{c["stat"]},0,0,"{c["number"]}",{t}')
            return self.ok(*lines)
        if ub.startswith("D"):
            num = body[1:].rstrip(";")
            if num.startswith(">"):
                num = CONTACTS[0][1]
            self.ok()
            self.call_out(num, before)
            return
        if ub == "+BLDN":
            self.ok()
            self.call_out(CALLS["och"][0][0], before)
            return
        if ub == "A":
            c = self.find(4, 5)
            if not c:
                return self.at_send("ERROR")
            self.ok()
            c["stat"] = 0
            self.ring_on = False
            self.update(before)
            self.sco_open()
            return
        if ub == "+CHUP":
            self.ok()
            self.end_calls()
            return
        if ub.startswith("+CHLD="):
            self.ok()
            return
        if ub.startswith("+VTS="):
            return self.ok()
        if ub.startswith("+CPBS=?"):
            return self.ok('+CPBS: ("ME","SM","DC","RC","MC")')
        if ub.startswith("+CPBS?"):
            return self.ok(f'+CPBS: "{self.ag.get("cpbs", "ME")}",{len(self.book())},500')
        if ub.startswith("+CPBS="):
            self.ag["cpbs"] = body[6:].strip('"').upper()
            return self.ok()
        if ub == "+CPBR=?":
            return self.ok(f"+CPBR: (1-{max(1, len(self.book()))}),40,40")
        if ub.startswith("+CPBR="):
            args = body[6:].split(",")
            lo = int(args[0])
            hi = int(args[1]) if len(args) > 1 else lo
            lines = []
            for i, (name, num) in enumerate(self.book(), 1):
                if lo <= i <= hi:
                    t = 145 if num.startswith("+") else 129
                    lines.append(f'+CPBR: {i},"{num}",{t},"{name}"')
            return self.ok(*lines)
        if ub.startswith("+BTRH?"):
            return self.ok()
        return self.at_send("ERROR")

    def book(self):
        pb = self.ag.get("cpbs", "ME")
        if pb in ("DC", "RC", "MC"):
            key = {"DC": "och", "RC": "ich", "MC": "mch"}[pb]
            names = {n: c for c, n in CONTACTS}
            return [(names.get(n, ""), n) for n, _ in CALLS[key]]
        return CONTACTS

    def find(self, *stats):
        return next((c for c in self.calls if c["stat"] in stats), None)

    def new_call(self, number, direction, stat):
        c = {"id": self.call_next, "number": number, "dir": direction, "stat": stat}
        self.call_next += 1
        self.calls.append(c)
        return c

    def call_out(self, number, before=None):
        before = before or self.ind()
        log(f"phone: dialling {number}")
        c = self.new_call(number, 0, 2)
        self.update(before)
        self.sco_open()
        T.at(1.5, self.alerting, c)

    def alerting(self, c):
        if c in self.calls and c["stat"] == 2:
            before = self.ind()
            c["stat"] = 3
            self.update(before)

    def ring(self, number, name=None):
        before = self.ind()
        c = self.new_call(number, 1, 4)
        c["name"] = name
        self.update(before)
        self.ring_on = True
        self.ring_tick(c)

    def ring_tick(self, c):
        if not self.ring_on or c not in self.calls or c["stat"] != 4:
            return
        self.at_send("RING")
        t = 145 if c["number"].startswith("+") else 129
        if self.ag.get("clip", True):
            extra = f',,,"{c["name"]}"' if c.get("name") else ""
            self.at_send(f'+CLIP: "{c["number"]}",{t}{extra}')
        T.at(3.0, self.ring_tick, c)

    def answer_remote(self):
        c = self.find(2, 3)
        if c:
            before = self.ind()
            c["stat"] = 0
            self.update(before)

    def end_calls(self):
        before = self.ind()
        self.calls = []
        self.ring_on = False
        self.update(before)
        self.sco_close()

    def sco_open(self):
        if self.link:
            self.link.ctl.sco_request(self.link)

    def sco_close(self):
        if self.link:
            self.link.ctl.sco_drop(self.link)

    def pbap_get(self, name, typ, app):
        log(f"phone: pbap get {name!r} {typ!r} {app.hex()}")
        params = {}
        i = 0
        while i + 2 <= len(app):
            tag, n = app[i], app[i + 1]
            params[tag] = app[i + 2:i + 2 + n]
            i += 2 + n
        base = name.rsplit("/", 1)[-1].replace(".vcf", "")
        if base == "pb":
            entries = [(n, num, None) for n, num in CONTACTS]
            entries.insert(0, ("Virtual Phone Owner", "+4917012345678", None))
        else:
            names = {num: n for n, num in CONTACTS}
            entries = [(names.get(num, ""), num, ts) for num, ts in CALLS.get(base, [])]
        maxc = int.from_bytes(params.get(4, b"\xff\xff"), "big")
        off = int.from_bytes(params.get(5, b"\0\0"), "big")
        self.pbap_app = b""
        if maxc == 0:
            self.pbap_app = b"\x08\x02" + len(entries).to_bytes(2, "big")
            return b""
        out = []
        kind = {"ich": "RECEIVED", "och": "DIALED", "mch": "MISSED"}.get(base)
        for n, num, ts in entries[off:off + maxc]:
            v = ["BEGIN:VCARD", "VERSION:2.1", f"N:{';'.join(reversed(n.split(' ', 1)))}" if n else "N:",
                 f"FN:{n}", f"TEL;CELL:{num}"]
            if ts:
                v.append(f"X-IRMC-CALL-DATETIME;{kind}:{ts}")
            v.append("END:VCARD")
            out.append("\r\n".join(v) + "\r\n")
        return "".join(out).encode()

# ---------------------------------------------------------------------------------------------------------------- HCI


def ps_addr(v):
    lap = v[0] << 16 | v[2] | v[3] << 8
    return lap.to_bytes(3, "little") + bytes([v[4]]) + (v[6] | v[7] << 8).to_bytes(2, "little")


class Link:
    def __init__(self, ctl, handle, peer, incoming):
        self.ctl, self.handle, self.peer, self.incoming = ctl, handle, peer, incoming
        self.role = 1 if incoming else 0
        self.rx = b""
        self.rx_len = 0
        self.sig_id = 0
        self.chans = {}
        self.next_cid = 0x40
        self.rf = None
        self.rf_open = set()
        self.at_buf = {}
        self.pbap = None
        self.sco = None
        self.encrypted = False
        self.authenticated = False
        self.sco_req = False
        self.auth_by_car = True
        self.a2dp = A2dp(ctl, self)
        self.avrcp = Avrcp(ctl, self)
        self.opening = {}


class Controller:
    def __init__(self, phone, verbose):
        self.phone = phone
        self.verbose = verbose
        self.out = None
        self.rx = b""
        self.reset_state()
        self.ps = {}
        self.build = 2214
        self.applied_ps = {}
        self.pending_in = None
        self.pending_sco = None
        self.ticking = False

    def a2dp_tick(self):
        self.phone.check_end()
        lk = self.phone.link
        if lk and lk.a2dp.state == "streaming":
            lk.a2dp.pump()
            if not self.ticking:
                self.ticking = True
                T.at(0.01, self.a2dp_next)

    def a2dp_next(self):
        self.ticking = False
        self.a2dp_tick()

    def reset_state(self):
        self.local_name = b""
        self.cod = 0
        self.scan = 0
        self.auth = 0
        self.links = {}
        self.next_handle = 0x0001
        self.inquiry_mode = 0
        self.pending_pair = None
        self.event_filter = []

    @property
    def addr(self):
        v = self.applied_ps.get(0x0001)
        return ps_addr(v) if v else addr_bytes("00:02:5B:00:A5:A5")

    # transport
    def send(self, b):
        if self.out:
            self.out(b)

    def event(self, code, params):
        if self.verbose:
            log(f"hci > ev {code:02x} {hexs(params)}")
        self.send(bytes([4, code, len(params)]) + params)

    def cc(self, op, params=b"\0"):
        self.event(0x0e, bytes([1]) + struct.pack("<H", op) + params)

    def cs(self, op, status=0):
        self.event(0x0f, bytes([status, 1]) + struct.pack("<H", op))

    def feed(self, data):
        self.rx += data
        while self.rx:
            t = self.rx[0]
            if t == 1:
                if len(self.rx) < 4 or len(self.rx) < 4 + self.rx[3]:
                    return
                n = 4 + self.rx[3]
                pkt, self.rx = self.rx[1:n], self.rx[n:]
                self.command(pkt)
            elif t == 2:
                if len(self.rx) < 5:
                    return
                n = 5 + struct.unpack("<H", self.rx[3:5])[0]
                if len(self.rx) < n:
                    return
                pkt, self.rx = self.rx[1:n], self.rx[n:]
                self.acl_in(pkt)
            elif t == 3:
                if len(self.rx) < 4 or len(self.rx) < 4 + self.rx[3]:
                    return
                self.rx = self.rx[4 + self.rx[3]:]
            else:
                log(f"hci: bad H4 type {t:02x}, dropping {hexs(self.rx[:16])}")
                self.rx = b""

    # commands
    def command(self, pkt):
        op, n = struct.unpack("<HB", pkt[:3])
        p = pkt[3:3 + n]
        if self.verbose and op != 0xfc00:
            log(f"hci < cmd {op:04x} {hexs(p)}")
        fn = getattr(self, f"op_{op:04x}", None)
        if fn:
            fn(p)
            return
        ogf = op >> 10
        if ogf == 1 or (ogf == 2 and op not in (0x0809, 0x080c, 0x080e)):
            log(f"hci: command {op:04x} {hexs(p)} -> status only")
            self.cs(op)
            return
        log(f"hci: command {op:04x} {hexs(p)} -> complete")
        self.cc(op, READ_RESULTS.get(op, b"\0"))

    def op_0c03(self, p):
        self.reset_state()
        self.cc(0x0c03)

    def op_fc00(self, p):
        self.bccmd(p)

    def op_1001(self, p):
        self.cc(0x1001, struct.pack("<BBHBHH", 0, 3, self.build, 3, 10, self.build))

    def op_1002(self, p):
        cmds = bytearray(64)
        for i in range(0, 22):
            cmds[i] = 0xff
        self.cc(0x1002, b"\0" + bytes(cmds))

    def op_1003(self, p):
        self.cc(0x1003, b"\0" + self.features())

    def op_1004(self, p):
        self.cc(0x1004, b"\0" + bytes([p[0] if p else 0, 0]) + (self.features() if not p or p[0] == 0 else bytes(8)))

    def op_1005(self, p):
        self.cc(0x1005, struct.pack("<BHBHH", 0, 310, 64, 10, 8))

    def op_1009(self, p):
        self.cc(0x1009, b"\0" + self.addr)

    def op_0c14(self, p):
        self.cc(0x0c14, b"\0" + self.local_name.ljust(248, b"\0"))

    def op_0c13(self, p):
        self.local_name = p.split(b"\0")[0]
        log(f"module: local name {self.local_name.decode(errors='replace')!r}")
        self.cc(0x0c13)

    def op_0c24(self, p):
        self.cod = int.from_bytes(p[:3], "little")
        log(f"module: class of device {self.cod:06x}")
        self.cc(0x0c24)

    def op_0c23(self, p):
        self.cc(0x0c23, b"\0" + self.cod.to_bytes(3, "little"))

    def op_0c1a(self, p):
        self.scan = p[0]
        log(f"module: scan enable {self.scan} ({['off', 'inquiry', 'page', 'inquiry+page'][self.scan & 3]})")
        self.cc(0x0c1a)

    def op_0c19(self, p):
        self.cc(0x0c19, bytes([0, self.scan]))

    def op_0c20(self, p):
        self.auth = p[0]
        log(f"module: authentication enable {self.auth}")
        self.cc(0x0c20)

    def op_0c1f(self, p):
        self.cc(0x0c1f, bytes([0, self.auth]))

    def op_0c45(self, p):
        self.inquiry_mode = p[0]
        self.cc(0x0c45)

    def op_0c05(self, p):
        if p and p[0] == 0:
            self.event_filter = []
        else:
            self.event_filter.append(bytes(p))
        self.cc(0x0c05)

    def features(self):
        f = self.applied_ps.get(0x00ef)
        if f:
            return f[:8].ljust(8, b"\0")
        return bytes.fromhex("bffe8f7e98190000")

    # BCCMD
    def bccmd(self, p):
        if not p or p[0] != 0xc2:
            log(f"bccmd: channel {p[:1].hex()} ignored")
            self.cc(0xfc00)
            return
        typ, words, seqno, varid, status = struct.unpack("<HHHHH", p[1:11])
        payload = bytearray(p[11:])
        name = {0x2819: "buildid", 0x7003: "ps", 0x4002: "warm reset", 0x4829: "diag set", 0x3007: "diag get"}.get(
            varid, f"{varid:04x}")
        if varid == 0x4002:
            log("bccmd: warm reset")
            self.applied_ps = dict(self.ps)
            self.reset_state()
            T.at(0.2, self.event, 0x0f, b"\x00\x01\x00\x00")
            return
        if varid == 0x2819:
            payload[0:2] = struct.pack("<H", self.build)
        elif varid == 0x7003:
            key, length, stores = struct.unpack("<HHH", payload[:6])
            if typ == 2:
                self.ps[key] = bytes(payload[6:6 + length * 2])
                if key == 0x0001:
                    log(f"bccmd: ps bdaddr {addr_str(ps_addr(self.ps[key]))}")
            elif key in self.ps:
                v = self.ps[key]
                payload[6:6 + len(v)] = v
            name = f"ps {'set' if typ == 2 else 'get'} {key:04x}"
        if self.verbose:
            log(f"bccmd: {name}")
        resp = struct.pack("<HHHHH", 1, words, seqno, varid, 0) + bytes(payload)
        self.event(0xff, b"\xc2" + resp)

    # inquiry / names
    def op_0401(self, p):
        self.cs(0x0401)
        T.at(2.0, self.inquiry_result)
        T.at(p[3] * 1.28 if p[3] else 5.0, self.event, 0x01, b"\0")

    def inquiry_result(self):
        ph = self.phone
        if not ph.visible:
            return
        cod = ph.cod.to_bytes(3, "little")
        if self.inquiry_mode == 2:
            name = ph.name.encode()
            eir = bytes([len(name) + 1, 0x09]) + name
            self.event(0x2f, b"\x01" + ph.addr + b"\x01\x00" + cod + b"\x00\x00" + b"\xc4" + eir.ljust(240, b"\0"))
        elif self.inquiry_mode == 1:
            self.event(0x22, b"\x01" + ph.addr + b"\x01\x00" + cod + b"\x00\x00\xc4")
        else:
            self.event(0x02, b"\x01" + ph.addr + b"\x01\x00\x00" + cod + b"\x00\x00")

    def op_0402(self, p):
        self.cc(0x0402)

    def op_0419(self, p):
        self.cs(0x0419)
        a = p[:6]
        if a == self.phone.addr:
            T.at(0.3, self.event, 0x07, b"\0" + a + self.phone.name.encode().ljust(248, b"\0"))
        else:
            T.at(5.0, self.event, 0x07, b"\x04" + a + bytes(248))

    # connections
    def link_by_handle(self, h):
        return self.links.get(h & 0xfff)

    def new_link(self, incoming):
        h = self.next_handle
        self.next_handle += 1
        lk = Link(self, h, self.phone, incoming)
        lk.rf = Rfcomm(self.phone, lambda d, lk=lk: self.l2_send(lk, lk.rf_cid, d))
        lk.rf_cid = None
        self.links[h] = lk
        return lk

    def op_0405(self, p):
        a = p[:6]
        self.cs(0x0405)
        if a != self.phone.addr or not self.phone.visible and self.phone.link_key is None:
            T.at(5.0, self.event, 0x03, b"\x04" + bytes(2) + a + b"\x01\x00")
            return
        if self.phone.link:
            self.event(0x03, b"\x0b" + bytes(2) + a + b"\x01\x00")
            return
        lk = self.new_link(False)
        self.phone.link = lk
        T.at(0.5, self.event, 0x03, b"\0" + struct.pack("<H", lk.handle) + a + b"\x01\x00")
        log(f"radio: car connected to phone, handle {lk.handle}")

    def op_0406(self, p):
        h, reason = struct.unpack("<HB", p[:3])
        self.cs(0x0406)
        lk = self.links.get(h)
        if lk and lk is self.phone.link and lk.sco and lk.sco == h:
            return
        if h in self.sco_handles():
            owner = self.sco_handles()[h]
            owner.sco = None
            T.at(0.1, self.event, 0x05, b"\0" + struct.pack("<H", h) + b"\x16")
            return
        self.drop(h, 0x16)

    def sco_handles(self):
        return {lk.sco: lk for lk in self.links.values() if lk.sco}

    def drop(self, h, reason):
        lk = self.links.pop(h, None)
        if not lk:
            return
        if lk.sco:
            self.event(0x05, b"\0" + struct.pack("<H", lk.sco) + bytes([reason]))
        T.at(0.1, self.event, 0x05, b"\0" + struct.pack("<H", h) + bytes([reason]))
        if self.phone.link is lk:
            self.phone.link = None
            self.phone.ag = {}
        log(f"radio: link {h} down (reason {reason:02x})")

    def phone_connect(self):
        ph = self.phone
        if ph.link:
            log("phone: already connected")
            return
        if not self.scan & 2:
            log("phone: car not connectable (page scan off)")
            return
        lk = self.new_link(True)
        ph.link = lk
        self.links.pop(lk.handle)
        self.pending_in = lk
        log("phone: paging the car")
        self.event(0x04, ph.addr + ph.cod.to_bytes(3, "little") + b"\x01")

    def op_0409(self, p):
        a, role = p[:6], p[6]
        self.cs(0x0409)
        lk = getattr(self, "pending_in", None)
        if lk and lk.peer.addr == a:
            self.pending_in = None
            if lk.sco_req:
                return
        sc = getattr(self, "pending_sco", None)
        if sc and sc[0].peer.addr == a:
            self.sco_complete(sc[0], 0x03)
            return
        if not lk:
            return
        self.links[lk.handle] = lk
        if role == 0:
            lk.role = 0
            T.at(0.05, self.event, 0x12, b"\0" + a + b"\x00")
        T.at(0.1, self.incoming_complete, lk)

    def incoming_complete(self, lk):
        self.event(0x03, b"\0" + struct.pack("<H", lk.handle) + lk.peer.addr + b"\x01\x00")
        log(f"radio: phone connected to car, handle {lk.handle}")
        if self.pending_pair == "pair":
            T.at(0.3, self.phone_auth, lk)

    def op_040a(self, p):
        self.cs(0x040a)
        lk = getattr(self, "pending_in", None)
        self.pending_in = None
        sc = getattr(self, "pending_sco", None)
        if sc:
            self.pending_sco = None
            return
        if lk:
            self.phone.link = None
            self.event(0x03, bytes([p[6]]) + bytes(2) + lk.peer.addr + b"\x01\x00")

    def op_0429(self, p):
        self.cs(0x0429)
        sc = getattr(self, "pending_sco", None)
        if sc:
            self.sco_complete(sc[0], 0x2c)

    def op_042a(self, p):
        self.op_040a(p)

    def op_0428(self, p):
        h = struct.unpack("<H", p[:2])[0]
        lk = self.links.get(h)
        self.cs(0x0428)
        if lk:
            T.at(0.1, self.sco_up, lk, 0x2c, 2)

    def op_0407(self, p):
        h = struct.unpack("<H", p[:2])[0]
        lk = self.links.get(h)
        self.cs(0x0407)
        if lk:
            T.at(0.1, self.sco_up, lk, 0x03, 0)

    def sco_request(self, lk):
        if lk.sco or lk is not self.phone.link or lk.handle not in self.links:
            return
        lk.sco_req = True
        self.pending_sco = (lk,)
        self.event(0x04, lk.peer.addr + lk.peer.cod.to_bytes(3, "little") + b"\x00")

    def sco_complete(self, lk, ev):
        self.pending_sco = None
        lk.sco_req = False
        self.sco_up(lk, ev, 0 if ev == 0x03 else 2)

    def sco_up(self, lk, ev, ltype):
        h = self.next_handle
        self.next_handle += 1
        lk.sco = h
        if ev == 0x03:
            self.event(0x03, b"\0" + struct.pack("<H", h) + lk.peer.addr + b"\x00\x00")
        else:
            self.event(0x2c, b"\0" + struct.pack("<H", h) + lk.peer.addr + bytes([ltype, 0x0c, 0x06])
                       + struct.pack("<HHB", 60, 60, 2))
        log(f"radio: audio link {h} up")

    def sco_drop(self, lk):
        if lk.sco:
            h, lk.sco = lk.sco, None
            self.event(0x05, b"\0" + struct.pack("<H", h) + b"\x13")
            log(f"radio: audio link {h} down")

    def op_041b(self, p):
        h = struct.unpack("<H", p[:2])[0]
        self.cs(0x041b)
        T.at(0.05, self.event, 0x0b, b"\0" + struct.pack("<H", h) + bytes.fromhex("bffe8ffe9bf90080"))

    def op_041c(self, p):
        h, page = struct.unpack("<HB", p[:3])
        self.cs(0x041c)
        T.at(0.05, self.event, 0x23, b"\0" + struct.pack("<HBB", h, page, 1) + bytes(8))

    def op_041d(self, p):
        h = struct.unpack("<H", p[:2])[0]
        self.cs(0x041d)
        T.at(0.05, self.event, 0x0c, b"\0" + struct.pack("<HBHH", h, 4, 1, 0x1234))

    def op_041f(self, p):
        h = struct.unpack("<H", p[:2])[0]
        self.cs(0x041f)
        T.at(0.05, self.event, 0x1c, b"\0" + struct.pack("<HH", h, 0x7f02))

    def op_0809(self, p):
        h = struct.unpack("<H", p[:2])[0]
        lk = self.links.get(h)
        self.cc(0x0809, b"\0" + struct.pack("<H", h) + bytes([lk.role if lk else 0]))

    def op_080b(self, p):
        a, role = p[:6], p[6]
        self.cs(0x080b)
        for lk in self.links.values():
            if lk.peer.addr == a:
                lk.role = role
        T.at(0.05, self.event, 0x12, b"\0" + a + bytes([role]))

    def op_080c(self, p):
        h = struct.unpack("<H", p[:2])[0]
        self.cc(0x080c, b"\0" + struct.pack("<HH", h, 0x000f))

    def op_080d(self, p):
        self.cc(0x080d, b"\0" + p[:2])

    def op_0803(self, p):
        h = struct.unpack("<H", p[:2])[0]
        self.cs(0x0803)
        T.at(0.05, self.event, 0x14, b"\0" + struct.pack("<HBH", h, 2, struct.unpack("<H", p[2:4])[0]))

    def op_0804(self, p):
        h = struct.unpack("<H", p[:2])[0]
        self.cs(0x0804)
        T.at(0.05, self.event, 0x14, b"\0" + struct.pack("<HBH", h, 0, 0))

    def op_0807(self, p):
        h = struct.unpack("<H", p[:2])[0]
        self.cs(0x0807)
        T.at(0.05, self.event, 0x0d, b"\0" + struct.pack("<H", h) + p[2:])

    def op_0c37(self, p):
        self.cc(0x0c37, b"\0" + p[:2])

    def op_0c36(self, p):
        self.cc(0x0c36, b"\0" + p[:2] + b"\x80\x7d")

    def op_1405(self, p):
        self.cc(0x1405, b"\0" + p[:2] + b"\xc4")

    def op_1403(self, p):
        self.cc(0x1403, b"\0" + p[:2] + b"\xff")

    # security
    def op_0411(self, p):
        h = struct.unpack("<H", p[:2])[0]
        lk = self.links.get(h)
        self.cs(0x0411)
        if lk:
            lk.auth_by_car = True
            T.at(0.05, self.event, 0x17, lk.peer.addr)

    def phone_auth(self, lk):
        lk.auth_by_car = False
        self.event(0x17, lk.peer.addr)

    def op_040b(self, p):
        a, key = p[:6], p[6:22]
        self.cc(0x040b, b"\0" + a)
        lk = self.phone.link
        if not lk:
            return
        if self.phone.link_key == key:
            log("radio: link key accepted")
            T.at(0.05, self.auth_done, lk, 0)
        else:
            log("radio: phone has no matching link key")
            self.phone.link_key = None
            T.at(0.05, self.auth_done, lk, 0x06)

    def op_040c(self, p):
        a = p[:6]
        self.cc(0x040c, b"\0" + a)
        if self.phone.link:
            T.at(0.05, self.event, 0x16, a)

    def op_040d(self, p):
        a, n, pin = p[:6], p[6], p[7:7 + p[6]]
        self.cc(0x040d, b"\0" + a)
        lk = self.phone.link
        if not lk:
            return
        global CAR_PIN
        CAR_PIN = pin.decode(errors="replace")
        want = self.phone.pin
        log(f"radio: car sent PIN {CAR_PIN!r}" + (f", phone PIN {want!r}" if want else ", phone types it"))
        if want is not None and want != CAR_PIN:
            T.at(0.5, self.auth_done, lk, 0x05)
            return
        key = os.urandom(16)
        self.phone.link_key = key
        T.at(0.5, self.event, 0x18, a + key + b"\x00")
        T.at(0.6, self.auth_done, lk, 0)

    def op_040e(self, p):
        a = p[:6]
        self.cc(0x040e, b"\0" + a)
        lk = self.phone.link
        if lk:
            T.at(0.05, self.auth_done, lk, 0x18)

    def auth_done(self, lk, status):
        if lk.handle not in self.links:
            return
        lk.authenticated = status == 0
        if getattr(lk, "auth_by_car", True) or status:
            self.event(0x06, bytes([status]) + struct.pack("<H", lk.handle))
        log(f"radio: authentication {'ok' if status == 0 else f'failed {status:02x}'}")
        if status == 0 and self.pending_pair == "pair":
            self.pending_pair = None
            log("phone: paired")
        if status:
            T.at(0.5, self.drop, lk.handle, 0x05)

    def op_0413(self, p):
        h, on = struct.unpack("<HB", p[:3])
        self.cs(0x0413)
        lk = self.links.get(h)
        if lk:
            lk.encrypted = bool(on)
            T.at(0.05, self.event, 0x08, b"\0" + struct.pack("<HB", h, on))

    # ACL
    def acl_in(self, pkt):
        hf, n = struct.unpack("<HH", pkt[:4])
        h, pb = hf & 0xfff, (hf >> 12) & 3
        data = pkt[4:4 + n]
        self.event(0x13, b"\x01" + struct.pack("<HH", h, 1))
        lk = self.links.get(h)
        if not lk:
            return
        if pb == 1:
            lk.rx += data
        else:
            lk.rx = data
        if len(lk.rx) >= 4:
            ln, cid = struct.unpack("<HH", lk.rx[:4])
            if len(lk.rx) >= 4 + ln:
                frame, lk.rx = lk.rx[4:4 + ln], lk.rx[4 + ln:]
                self.l2_in(lk, cid, frame)

    def acl_out(self, lk, data):
        first = True
        while data:
            part, data = data[:300], data[300:]
            hf = lk.handle | ((2 if first else 1) << 12)
            first = False
            if self.verbose:
                log(f"acl > {hexs(part[:48])}")
            self.send(b"\x02" + struct.pack("<HH", hf, len(part)) + part)

    def l2_send(self, lk, cid, data):
        if lk.handle in self.links:
            self.acl_out(lk, struct.pack("<HH", len(data), cid) + data)

    def l2_connect(self, lk, psm, cb):
        cid = lk.next_cid
        lk.next_cid += 1
        lk.sig_id = (lk.sig_id % 200) + 1
        lk.opening[lk.sig_id] = (cid, psm, cb)
        log(f"l2cap: phone opens psm {psm} (cid {cid:04x})")
        self.sig(lk, 0x02, lk.sig_id, struct.pack("<HH", psm, cid))

    def sig(self, lk, code, ident, data):
        self.l2_send(lk, 1, struct.pack("<BBH", code, ident, len(data)) + data)

    def l2_in(self, lk, cid, f):
        if self.verbose:
            log(f"l2cap < cid {cid:04x} {hexs(f[:48])}")
        if cid == 1:
            i = 0
            while i + 4 <= len(f):
                code, ident, n = struct.unpack("<BBH", f[i:i + 4])
                self.signal(lk, code, ident, f[i + 4:i + 4 + n])
                i += 4 + n
            return
        ch = lk.chans.get(cid)
        if not ch:
            return
        if ch["psm"] == 1:
            r = self.phone.sdp.handle(f)
            self.l2_send(lk, ch["dcid"], r)
        elif ch["psm"] == 3:
            lk.rf.recv(f)
        elif ch["psm"] == PSM_AVDTP and cid == lk.a2dp.sig:
            lk.a2dp.recv(f)
        elif ch["psm"] == PSM_AVCTP:
            lk.avrcp.recv(f)

    def signal(self, lk, code, ident, d):
        if code not in (0x02, 0x04, 0x05) and not (code == 0x03 and ident not in lk.opening):
            log(f"l2cap: car signal {code:02x} id {ident} {hexs(d[:12])}")
        if code == 0x02:
            psm, scid = struct.unpack("<HH", d[:4])
            if psm not in (1, 3, PSM_AVCTP, PSM_AVDTP):
                log(f"l2cap: car connects psm {psm:04x}: refused")
                self.sig(lk, 0x03, ident, struct.pack("<HHHH", 0, scid, 2, 0))
                return
            cid = lk.next_cid
            lk.next_cid += 1
            lk.chans[cid] = {"psm": psm, "dcid": scid}
            if psm == 3:
                lk.rf_cid = scid
            elif psm == PSM_AVDTP and lk.a2dp.sig not in lk.chans:
                lk.a2dp.sig = cid
            elif psm == PSM_AVDTP:
                lk.a2dp.media = cid
                log("a2dp: media channel open")
            elif psm == PSM_AVCTP:
                lk.avrcp.cid = cid
                lk.avrcp.opened()
            log(f"l2cap: car opens psm {psm} (cid {cid:04x})")
            self.sig(lk, 0x03, ident, struct.pack("<HHHH", cid, scid, 0, 0))
            lk.sig_id = (lk.sig_id % 200) + 1
            self.sig(lk, 0x04, lk.sig_id + 50, struct.pack("<HH", scid, 0) + b"\x01\x02" + struct.pack("<H", 672))
        elif code == 0x04:
            dcid, flags = struct.unpack("<HH", d[:4])
            ch = lk.chans.get(dcid)
            i = 4
            while ch and i + 2 <= len(d):
                if d[i] & 0x7f == 1 and d[i + 1] == 2:
                    ch["mtu"] = struct.unpack("<H", d[i + 2:i + 4])[0]
                i += 2 + d[i + 1]
            self.sig(lk, 0x05, ident, struct.pack("<HHH", ch["dcid"] if ch else 0, 0, 0))
        elif code == 0x05:
            cid = struct.unpack("<H", d[:2])[0]
            ch = lk.chans.get(cid)
            if ch and ch.get("cb"):
                ch.pop("cb")(cid)
        elif code == 0x03 and ident in lk.opening:
            dcid, scid, result = struct.unpack("<HHH", d[:6])
            if result == 1:
                return
            cid, psm, cb = lk.opening.pop(ident)
            if result:
                log(f"l2cap: car refuses psm {psm} (result {result})")
                return
            lk.chans[cid] = {"psm": psm, "dcid": dcid, "cb": cb}
            lk.sig_id = (lk.sig_id % 200) + 1
            self.sig(lk, 0x04, lk.sig_id + 50, struct.pack("<HH", dcid, 0) + b"\x01\x02" + struct.pack("<H", 672))
        elif code == 0x06:
            dcid, scid = struct.unpack("<HH", d[:4])
            ch = lk.chans.pop(dcid, None)
            if ch and ch["psm"] == 3:
                lk.rf = Rfcomm(self.phone, lambda x, lk=lk: self.l2_send(lk, lk.rf_cid, x))
                lk.rf_open.clear()
            elif ch and ch["psm"] == PSM_AVDTP:
                if dcid == lk.a2dp.media:
                    lk.a2dp.media = None
                    lk.a2dp.state = "idle" if lk.a2dp.state == "closing" else lk.a2dp.state
                    log("a2dp: media channel closed")
                else:
                    lk.a2dp = A2dp(self, lk)
                    log("a2dp: signalling closed")
            elif ch and ch["psm"] == PSM_AVCTP:
                lk.avrcp = Avrcp(self, lk)
                log("avrcp: closed")
            self.sig(lk, 0x07, ident, d[:4])
        elif code == 0x08:
            self.sig(lk, 0x09, ident, d)
        elif code == 0x0a:
            typ = struct.unpack("<H", d[:2])[0]
            if typ == 2:
                self.sig(lk, 0x0b, ident, struct.pack("<HHI", 2, 0, 0))
            elif typ == 1:
                self.sig(lk, 0x0b, ident, struct.pack("<HHH", 1, 0, 48))
            else:
                self.sig(lk, 0x0b, ident, struct.pack("<HH", typ, 1))
        elif code in (0x03, 0x07, 0x09, 0x0b, 0x01):
            pass
        else:
            self.sig(lk, 0x01, ident, b"\0\0")


READ_RESULTS = {
    0x0c09: b"\0\x00\x20",
    0x0c0b: b"\0" + bytes(4),
    0x0c15: b"\0\x00\x20",
    0x0c17: b"\0\x00\x20",
    0x0c18: b"\0",
    0x0c1b: b"\0\x00\x08\x12\x00",
    0x0c1d: b"\0\x00\x08\x12\x00",
    0x0c25: b"\0\x60\x00",
    0x0c27: b"\0\x00",
    0x0c2d: b"\0" + bytes(3),
    0x0c38: b"\0\x01",
    0x0c39: b"\0\x01\x33\x8b\x9e",
    0x0c44: b"\0\x00",
    0x0c46: b"\0\x00",
    0x1002: b"\0" + bytes(64),
    0x1404: b"\0\x00\x00\x00",
    0x1407: b"\0\x00",
}


class Pcm:
    def __init__(self, args, ctl):
        self.path, self.dir, self.ctl = args.pcm, args.wav_dir or ".", ctl
        self.tone = args.tone
        self.sock = None
        self.wav = None
        self.bytes = 0
        self.seq = 0
        self.phase = 0
        self.voice = b""
        self.vpos = 0
        self.rest = b""
        self.samples = 0
        if args.voice:
            with open(args.voice, "rb") as f:
                d = f.read()
            if d[:4] == b"RIFF":
                i = 12
                while i + 8 <= len(d) and d[i:i + 4] != b"data":
                    i += 8 + struct.unpack("<I", d[i + 4:i + 8])[0]
                d = d[i + 8:]
            self.voice = d[:len(d) & ~1]

    def connect(self):
        try:
            s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            s.connect(self.path)
            self.sock = s
            log(f"pcm: on {self.path}")
        except OSError:
            T.at(1.0, self.connect)

    def header(self):
        self.wav.seek(0)
        self.wav.write(b"RIFF" + struct.pack("<I", 36 + self.bytes) + b"WAVEfmt " +
                       struct.pack("<IHHIIHH", 16, 1, 1, 8000, 16000, 2, 16) +
                       b"data" + struct.pack("<I", self.bytes))
        self.wav.seek(0, 2)

    def close(self):
        if self.wav:
            self.header()
            self.wav.close()
            log(f"pcm: uplink {self.bytes // 2} samples")
            self.wav = None

    def feed(self, d):
        d = self.rest + d
        self.rest = d[len(d) & ~1:]
        d = d[:len(d) & ~1]
        self.samples += len(d) // 2
        self.ctl.a2dp_tick()
        if not any(lk.sco for lk in self.ctl.links.values()):
            self.close()
            return
        if not self.wav:
            path = os.path.join(self.dir, f"phone-uplink-{self.seq:03d}.wav")
            self.seq += 1
            self.wav = open(path, "wb")
            self.bytes = 0
            self.header()
            log(f"pcm: uplink to {path}")
        self.wav.write(d)
        self.bytes += len(d)
        self.header()
        n = len(d) // 2
        if self.voice:
            out = bytearray()
            while len(out) < 2 * n:
                k = min(2 * n - len(out), len(self.voice) - self.vpos)
                out += self.voice[self.vpos:self.vpos + k]
                self.vpos = (self.vpos + k) % len(self.voice)
        else:
            out = b"".join(struct.pack("<h", int(8000 * math.sin(2 * math.pi * self.tone * (self.phase + i) / 8000)))
                           for i in range(n))
            self.phase = (self.phase + n) % 8000
        self.sock.sendall(bytes(out))


class Module:
    def __init__(self, args):
        self.args = args
        self.phone = Phone(args.keys)
        if args.pin:
            self.phone.pin = args.pin
        self.ctl = Controller(self.phone, args.verbose)
        self.sock = None
        self.ctl_srv = None
        self.ctl_clients = []
        self.pcm = Pcm(args, self.ctl) if args.pcm else None
        GUEST["pcm"] = self.pcm
        GUEST["speed"] = args.speed
        self.phone.player.track_ms = args.track_ms
        self.phone.player.tail_ms = args.tail_ms
        self.phone.player.gap_frames = args.gap_frames
        self.phone.player.step_s = args.step_s
        if args.music:
            self.phone.player.music = read_music(args.music)
            self.phone.player.music_path = args.music
        log(f"a2dp: endpoints {', '.join('AAC' if c == 2 else 'SBC' for c, _ in ENDPOINTS.values())}")

    def connect(self):
        while True:
            try:
                s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
                s.connect(self.args.socket)
                log(f"module: on {self.args.socket}")
                self.sock = s
                self.ctl.out = s.sendall
                return
            except OSError:
                time.sleep(0.5)

    def command(self, line):
        a = line.split()
        if not a:
            return ""
        c, ph, ctl = a[0].lower(), self.phone, self.ctl
        before = ph.ind()
        if c == "state":
            lk = ph.link
            calls = ", ".join(f"{x['id']}:{x['number']}:{x['stat']}" for x in ph.calls) or "none"
            return (f"module {addr_str(ctl.addr)} name {ctl.local_name.decode(errors='replace')!r} scan {ctl.scan}\n"
                    f"phone {addr_str(ph.addr)} paired {ph.link_key is not None} link "
                    f"{lk.handle if lk else None} channels {sorted(lk.rf_open) if lk else []} "
                    f"slc {bool(ph.ag.get('cmer'))} pin {CAR_PIN!r}\n"
                    f"service {ph.service} signal {ph.signal} battery {ph.battery} roam {ph.roam} "
                    f"operator {ph.operator!r} calls {calls}\n"
                    f"a2dp {lk.a2dp.state if lk else None} {lk.a2dp.cfg if lk else ''} avrcp "
                    f"{bool(lk and lk.avrcp.cid in lk.chans)} events {sorted(lk.avrcp.reg) if lk else []} "
                    f"player track {ph.player.track + 1} status {ph.player.status} pos {ph.player.position()}")
        if c == "visible":
            ph.visible = a[1] == "on"
        elif c == "pin":
            ph.pin = a[1]
        elif c == "pair":
            ph.link_key = None
            ctl.pending_pair = "pair"
            ctl.phone_connect()
        elif c == "connect":
            ctl.phone_connect()
        elif c == "disconnect":
            if ph.link:
                ctl.drop(ph.link.handle, 0x13)
        elif c == "verbose":
            ctl.verbose = a[1] == "on"
        elif c == "unpair":
            ph.link_key = None
        elif c == "signal":
            ph.signal = int(a[1])
        elif c == "battery":
            ph.battery = int(a[1])
        elif c == "roam":
            ph.roam = int(a[1])
        elif c == "service":
            ph.service = int(a[1])
        elif c == "operator":
            ph.operator = " ".join(a[1:])
        elif c == "ring":
            ph.ring(a[1], " ".join(a[2:]) or None)
        elif c == "dial":
            ph.call_out(a[1])
        elif c == "answer":
            ph.answer_remote()
        elif c == "hangup":
            ph.end_calls()
        elif c in ("play", "pause", "stop", "next", "prev"):
            ph.key({"play": 0x44, "pause": 0x46, "stop": 0x45, "next": 0x4b, "prev": 0x4c}[c])
        elif c == "a2dp" and a[1:] == ["off"]:
            if ph.link:
                ph.link.a2dp.close()
        elif c == "a2dp":
            ph.a2dp_wait = float(a[1]) if len(a) > 1 else 4.0
            if ph.link:
                ph.link.a2dp.connect()
        elif c == "avrcp":
            if ph.link and ph.link.avrcp.cid not in ph.link.chans:
                ph.link.avrcp.connect()
        elif c == "track":
            ph.player.set(track=int(a[1]) - 1)
        elif c == "seek":
            ph.player.seek(int(a[1]))
        else:
            return f"unknown command {c}"
        if c in ("signal", "battery", "roam", "service"):
            ph.update(before)
        return "ok"

    def run(self):
        if self.args.ctl:
            try:
                os.unlink(self.args.ctl)
            except FileNotFoundError:
                pass
            self.ctl_srv = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            self.ctl_srv.bind(self.args.ctl)
            self.ctl_srv.listen(4)
        self.connect()
        if self.pcm:
            self.pcm.connect()
        script = list(self.args.script or [])
        if script:
            self.script_next(script)
        while True:
            fds = [self.sock] + ([self.ctl_srv] if self.ctl_srv else []) + self.ctl_clients
            if self.pcm and self.pcm.sock:
                fds.append(self.pcm.sock)
            if not self.args.no_stdin:
                fds.append(sys.stdin)
            r, _, _ = select.select(fds, [], [], T.timeout())
            T.run()
            for f in r:
                if f is self.sock:
                    try:
                        d = self.sock.recv(4096)
                    except ConnectionResetError:
                        d = b""
                    if not d:
                        log("module: QEMU closed the socket")
                        self.ctl.links.clear()
                        self.phone.link = None
                        self.connect()
                        continue
                    self.ctl.feed(d)
                elif self.pcm and f is self.pcm.sock:
                    d = f.recv(8192)
                    if not d:
                        self.pcm.close()
                        self.pcm.sock = None
                        f.close()
                        T.at(1.0, self.pcm.connect)
                        continue
                    self.pcm.feed(d)
                elif f is self.ctl_srv:
                    c, _ = self.ctl_srv.accept()
                    self.ctl_clients.append(c)
                elif f is sys.stdin:
                    line = sys.stdin.readline()
                    if not line:
                        self.args.no_stdin = True
                        continue
                    print(self.command(line), flush=True)
                else:
                    d = f.recv(4096)
                    if not d:
                        self.ctl_clients.remove(f)
                        f.close()
                        continue
                    out = "\n".join(self.command(x) for x in d.decode().splitlines())
                    f.sendall((out + "\n").encode())

    def script_next(self, script):
        while script:
            cmd = script.pop(0)
            if cmd.startswith("wait "):
                T.at(float(cmd.split()[1]), self.script_next, script)
                return
            log(f"script: {cmd} -> {self.command(cmd)}")


def read_music(path):
    with open(path, "rb") as f:
        d = f.read()
    nch = 2
    if d[:4] == b"RIFF":
        nch = struct.unpack("<H", d[22:24])[0]
        i = 12
        while i + 8 <= len(d) and d[i:i + 4] != b"data":
            i += 8 + struct.unpack("<I", d[i + 4:i + 8])[0]
        d = d[i + 8:]
    s = list(struct.unpack(f"<{len(d) // 2}h", d[:len(d) // 2 * 2]))[:44100 * 2 * 30]
    if nch == 1:
        s = [v for x in s for v in (x, x)]
    return s


def client(path, cmds):
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    s.connect(path)
    for c in cmds:
        if c.startswith("wait "):
            time.sleep(float(c.split()[1]))
            continue
        s.sendall((c + "\n").encode())
        print(s.recv(65536).decode(), end="")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-s", "--socket", default="/tmp/bt.sock")
    ap.add_argument("-c", "--ctl", default="/tmp/btctl.sock")
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--pin")
    ap.add_argument("--keys", help="file that keeps the phone's link key across runs")
    ap.add_argument("--no-stdin", action="store_true")
    ap.add_argument("--pcm", help="QEMU's btpcm chardev socket (call audio)")
    ap.add_argument("--wav-dir", help="where phone-uplink-NNN.wav goes")
    ap.add_argument("--voice", help="8 kHz 16-bit mono WAV the phone sends in calls")
    ap.add_argument("--tone", type=float, default=1000.0, help="sine the phone sends without --voice")
    ap.add_argument("--music", help="16-bit stereo WAV at the stream's rate the phone plays over A2DP "
                    "(default: a sine per track, 440/660/880/1320 Hz)")
    ap.add_argument("--track-ms", type=int, default=TRACK_MS, help="length of each track; the phone plays the next "
                    "one at the end and stops after the last")
    ap.add_argument("--tail-ms", type=int, default=0, help="after a skip or seek the phone still sends this much "
                    "of the old audio (phones: about 150), then --gap-frames silent frames")
    ap.add_argument("--gap-frames", type=int, default=0)
    ap.add_argument("--step-s", type=int, default=0, help="a track's AAC tone rises by an eighth every this many "
                    "seconds, so a seek is audible")
    ap.add_argument("--speed", type=float, default=1.0,
                    help="guest seconds per host second for A2DP pacing without --pcm")
    ap.add_argument("-e", "--script", action="append", help="command to run, in order ('wait S' pauses)")
    ap.add_argument("command", nargs="*", help="send these commands to a running model's control socket")
    args = ap.parse_args()
    if args.command:
        client(args.ctl, [" ".join(args.command)] if not any(";" in c for c in args.command)
               else [x.strip() for x in " ".join(args.command).split(";")])
        return
    Module(args).run()


if __name__ == "__main__":
    main()
