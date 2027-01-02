# SPDX-License-Identifier: GPL-2.0-or-later
"""A live source that pauses its data: tone A to its end, no data or silence, tone B, both at the speed they play and
without a flush. All of tone A must sound before the gap, nothing of it after, and tone B whole and without holes. Also data
that comes late by less than what is buffered, a few frames alone in a gap, and a record whose header comes in two parts."""
import array
import math
import os
from concurrent.futures import ProcessPoolExecutor

from machine import Machine, MS, AUDIO_HZ
from test_audio import Mixer, SLOTS
from test_play import Track, AAC
from test_skip import SBC, OLD, NEW, blocks, tone, configure, level

PCM = 0x100
CODECS = {"AAC": AAC, "SBC": SBC, "PCM": PCM}
STREAMS = [("AAC", 44100), ("AAC", 48000), ("SBC", 44100), ("SBC", 48000), ("PCM", 44100), ("PCM", 48000)]
PACE = {"SBC": 595, "PCM": 2048}
GAPS = [150, 300, 700]
LATE = [40, 70]
WINDOW = AUDIO_HZ // 100


class Live:
    def __init__(self, build, elf, codec, rate):
        m = self.m = Machine(build, elf)
        m.boot()
        mixer = Mixer(m)
        m.run(100 * MS)
        self.codec, self.rate = codec, rate
        self.track = Track(m, mixer, CODECS[codec], configure(codec, rate))

    def chunks(self, hz):
        data = blocks(self.codec, self.rate, tone(self.rate, hz, 1.2) if hz else bytes(self.rate * 5))
        if self.codec == "AAC":
            self.step = 1024 * 1000 * MS // self.rate
            return data[:1000 * MS // self.step + 1]
        data = b"".join(data)
        size = PACE[self.codec]
        if self.codec == "SBC":
            frame = data.index(data[:3], 3)
            size = size // frame * frame
        self.step = (size // frame * 128 if self.codec == "SBC" else size // 4) * 1000 * MS // self.rate
        return [data[i * size:(i + 1) * size] for i in range(1000 * MS // self.step + 1)]

    def send(self, chunks, late=0):
        step = self.step
        half = len(chunks) // 2
        for i, chunk in enumerate(chunks):
            owed = half <= i < half + late * MS // step + 1 and late
            if i == half and late:
                self.m.run(late * MS)
            self.track.data(chunk)
            if not owed:
                self.m.run(step)

    def names(self):
        """'-' silence, A the old tone, B the new one, ? neither clearly, for each 10 ms."""
        x = array.array("h", self.m.audio_out())[0::SLOTS]
        out = ""
        for i in range(0, len(x) - WINDOW, WINDOW):
            s = x[i:i + WINDOW]
            old, new = level(s, OLD), level(s, NEW)
            out += "-" if math.sqrt(sum(v * v for v in s) / WINDOW) < 20 else "A" if old > new else "B" if new > 3 * old else "?"
        return out


def judge(names):
    first = names.find("A")
    gone = names.find("---", first)
    start = names.find("B", gone)
    if min(first, gone, start) < 0:
        return False, "no old tone, gap or new tone"
    before, late = names[first:gone].count("A") * 10, names[gone:start].count("A") * 10
    doubt = names[gone:start].count("?")
    end = names.rfind("B")
    new, holes = names[start:end + 1].count("B") * 10, names[start:end].count("-") * 10
    good = before >= 960 and not late and doubt <= 1 and new >= 940 and not holes
    return good, "%d ms of the old track before the gap, %d ms after it, %d ms of the new one, %d ms of holes" % (
        before, late, new, holes)


def case(job):
    build, elf, codec, rate = job
    live = Live(build, elf, codec, rate)
    m = live.m
    a, b, quiet = live.chunks(OLD), live.chunks(NEW), live.chunks(0)
    lines, bad = [], 0

    def report(good, title, text):
        nonlocal bad
        bad += not good
        lines.append("  %s %s %d Hz, %s: %s" % ("ok  " if good else "FAIL", codec, rate, title, text))

    for gap in GAPS:
        live.send(a)
        m.run((gap + 250) * MS)
        live.send(b)
        m.run(500 * MS)
        report(*(lambda r: (r[0], "no data for %d ms" % gap, r[1]))(judge(live.names())))
    live.send(a)
    step = live.step
    for chunk in quiet[2:2 + len(quiet) * 4 // 10]:
        live.track.data(chunk)
        m.run(step)
    live.send(b)
    m.run(500 * MS)
    report(*(lambda r: (r[0], "400 ms of silence", r[1]))(judge(live.names())))
    for late in LATE:
        live.send(b, late)
        m.run(500 * MS)
        names = live.names()
        holes = names[names.find("B"):names.rfind("B")].count("-") * 10
        report(not holes and names.count("B") >= 94, "data %d ms late" % late, "%d ms heard, %d ms of holes" % (
            names.count("B") * 10, holes))
    short = a[5] if codec != "SBC" else a[5][:len(a[5]) // 5]
    live.track.data(short)
    m.run(600 * MS)
    live.send(b)
    m.run(500 * MS)
    names = live.names()
    start = names.find("BBB")
    gap = names[:start].rfind("---")
    old = names[gap:start].count("A") * 10 if gap >= 0 else -1
    report(old == 0, "one frame alone 600 ms before", "%d ms of it at the new track" % old)
    record = live.track.records(a[6])
    idle = m.insns()
    m.run(100 * MS)
    idle = m.insns() - idle
    live.track.put(record[:3])
    busy = m.insns()
    m.run(100 * MS)
    busy = m.insns() - busy
    live.track.put(record[3:])
    m.run(300 * MS)
    report(busy < 3 * idle, "a header in two parts", "%.1f million instructions in 100 ms, %.1f idle" % (busy / 1e6, idle / 1e6))
    return bad, lines


def run(build, elf):
    failed = 0
    with ProcessPoolExecutor(min(len(STREAMS), max(1, (os.cpu_count() or 2) // 2))) as pool:
        for bad, lines in pool.map(case, [(build, elf, *c) for c in STREAMS]):
            failed += bad
            print("\n".join(lines))
    print("stall: %d streams, %d checks fail" % (len(STREAMS), failed))
    return int(failed > 0)
