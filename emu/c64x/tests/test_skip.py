# SPDX-License-Identifier: GPL-2.0-or-later
"""A track change as io-media's live reader makes it: tone A, the flush (clock stop, codec abort, speed 4), a pause
while the reader discards, then silence and tone B. Once the sound has gone quiet, nothing of tone A may follow."""
import array
import math
import os
import struct
from concurrent.futures import ProcessPoolExecutor

import media
from machine import Machine, MS, AUDIO_HZ
from test_audio import Mixer, SLOTS
from test_play import Track, AAC, CLOCK, ASK, TELL, ABORT, FEED, CLOCK_SPEED, CODEC_INPUT

PCM, SBC = 0x100, 0x1600
OLD, NEW = 440, 1320
SKIPS = 4
CASES = [("AAC", 44100), ("AAC", 48000), ("SBC", 44100), ("PCM", 44100), ("PCM", 48000)]


def tone(rate, hz, seconds):
    n = int(rate * seconds)
    return array.array("h", (int(9000 * math.sin(2 * math.pi * hz * i / rate)) for i in range(n) for _ in (0, 1))).tobytes()


def blocks(codec, rate, pcm):
    raw = ("-f", "s16le", "-ar", str(rate), "-ac", "2", "-i", "-")
    if codec == "AAC":
        data = media.ffmpeg(*raw, "-c:a", "aac", "-b:a", "192k", "-f", "adts", "-", stdin=pcm)
        out = []
        while len(data) > 7:
            n = (data[3] & 3) << 11 | data[4] << 3 | data[5] >> 5
            out.append(data[7:n])
            data = data[n:]
        return out
    if codec == "SBC":
        data = media.ffmpeg(*raw, "-c:a", "sbc", "-b:a", "328k", "-f", "sbc", "-", stdin=pcm)
        size = data.index(data[:3], 3)
        size *= 8192 // size // 4
        return [data[i:i + size] for i in range(0, len(data) - size + 1, size)]
    return [pcm[i:i + 8192] for i in range(0, len(pcm) - 8191, 8192)]


def configure(codec, rate):
    if codec == "SBC":
        return None
    if codec == "PCM":
        return lambda size: struct.pack("<IIIHHHH", 0, 0, rate, 2, 16, 0, 0).ljust(size, b"\0")
    return lambda size: struct.pack("<IIIHH", 0, 0, rate, 2, 16).ljust(size, b"\0")


def level(x, hz):
    a = sum(v * math.cos(2 * math.pi * hz * i / AUDIO_HZ) for i, v in enumerate(x))
    b = sum(v * math.sin(2 * math.pi * hz * i / AUDIO_HZ) for i, v in enumerate(x))
    return 2 * math.hypot(a, b) / len(x)



def case(job):
    build, elf, codec, rate = job
    m = Machine(build, elf)
    m.boot()
    mixer = Mixer(m)
    m.run(100 * MS)
    a = blocks(codec, rate, tone(rate, OLD, 2))
    quiet = blocks(codec, rate, bytes(rate * 4))[2:]
    b = blocks(codec, rate, tone(rate, NEW, 2))
    track = Track(m, mixer, {"AAC": AAC, "SBC": SBC, "PCM": PCM}[codec], configure(codec, rate))
    second = len(a) // 2
    gap = second * 180 // 1000
    bad, lines = 0, []
    for skip in range(SKIPS):
        for chunk in a[:second + skip]:
            track.data(chunk)
        m.run((500 + 7 * skip) * MS)
        before = array.array("h", m.audio_out())
        m.ask(ASK | CLOCK | ABORT, track.clock)
        m.ask(ASK | track.codec | ABORT, track.stream)
        m.ask(ASK | CLOCK | CLOCK_SPEED, track.clock, (4,))
        m.send(TELL | track.codec | FEED, track.stream)
        track.written = 0
        m.run(300 * MS)
        for chunk in quiet[:gap]:
            track.data(chunk)
        for chunk in b[:second]:
            track.data(chunk)
        m.run(700 * MS)
        sent = array.array("h", m.audio_out())
        x = sent[0::SLOTS]
        w = AUDIO_HZ // 100
        rms = [math.sqrt(sum(v * v for v in x[i:i + w]) / w) for i in range(0, len(x) - w, w)]
        silent = next((i for i, v in enumerate(rms) if v < 4), None)
        start = next((i for i in range(silent or 0, len(rms)) if level(x[i * w:i * w + w], NEW) > 500), None)
        stale = [i for i in range(silent, start - 1) if rms[i] >= 20 and level(x[i * w:i * w + w], OLD) > level(x[i * w:i * w + w], NEW)] \
            if silent is not None and start is not None else None
        good = stale == [] and max(before, default=0) > 1000
        bad += not good
        lines.append("  %s %s %d Hz, skip %d: %s" % ("ok  " if good else "FAIL", codec, rate, skip + 1,
                     "no sound of the new track" if stale is None else "quiet after %d ms, new track at %d ms, %d ms of the old one between%s" % (
                         silent * 10, start * 10, len(stale) * 10,
                         ", from %d ms, rms %d" % (stale[0] * 10, max(rms[i] for i in stale)) if stale else "")))
        m.ask(ASK | CLOCK | ABORT, track.clock)
        m.ask(ASK | track.codec | ABORT, track.stream)
        m.ask(ASK | CLOCK | CLOCK_SPEED, track.clock, (4,))
        m.run(200 * MS)
        m.audio_out()
    return bad, lines


def run(build, elf):
    failed = 0
    with ProcessPoolExecutor(min(len(CASES), max(1, (os.cpu_count() or 2) // 2))) as pool:
        for bad, lines in pool.map(case, [(build, elf, *c) for c in CASES]):
            failed += bad
            print("\n".join(lines))
    print("skip: %d changes, %d fail" % (len(CASES) * SKIPS, failed))
    return int(failed > 0)
