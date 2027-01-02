# SPDX-License-Identifier: GPL-2.0-or-later
"""Data the audio task may not decode early or throw away: a live source that stays late after a delay, short pieces of PCM, a
short AAC file, other speeds, and a false SBC frame before the first real one."""
import array
import math
import os
import struct
from concurrent.futures import ProcessPoolExecutor

from machine import Machine, MS, AUDIO_HZ
from test_audio import Mixer, SLOTS
from test_play import Track, AAC, ASK, CLOCK, CLOCK_SPEED
from test_skip import SBC, OLD, NEW, blocks, tone, configure, level
from test_stall import PCM, CODECS, Live

RATES = {2.0: 8, 0.5: 2}


def start(build, elf):
    m = Machine(build, elf)
    m.boot()
    mixer = Mixer(m)
    m.run(100 * MS)
    return m, mixer


def left(m):
    return array.array("h", m.audio_out())[0::SLOTS]


def jumps(x, most=900):
    return sum(1 for a, b in zip(x, x[1:]) if abs(a - b) > most)


def pieces(codec, rate, hz, size):
    data = b"".join(blocks(codec, rate, tone(rate, hz, 3)))
    if codec == "SBC":
        size *= data.index(data[:3], 3)
    return [data[i:i + size] for i in range(0, len(data) - size + 1, size)]


def late(build, elf, codec, rate, size):
    """A delay, then the data at the speed it plays, still late: one pause at most, then clean sound."""
    live = Live(build, elf, codec, rate)
    m = live.m
    if codec == "AAC":
        data, step = blocks(codec, rate, tone(rate, OLD, 3)), 1024 * 1000 * MS // rate
    else:
        data = pieces(codec, rate, OLD, size)
        step = (size * 128 if codec == "SBC" else size // 4) * 1000 * MS // rate
    second = 1000 * MS // step
    found = {}
    for delay in range(60, 170, 10):
        for chunk in data[2:2 + second]:
            live.track.data(chunk)
            m.run(step)
        m.run(delay * MS)
        left(m)
        for chunk in data[2 + second:2 + second * 2]:
            live.track.data(chunk)
            m.run(step)
        x = left(m)[AUDIO_HZ * 4 // 10:]
        clicks = jumps(x)
        if clicks or math.sqrt(sum(v * v for v in x) / len(x)) < 5800:
            found[delay] = clicks
        m.run(500 * MS)
    return not found, "%s %d Hz, pieces of %d, 60-160 ms behind: clicks or holes afterwards %s" % (codec, rate, size, found or "none")


def samples(bits, seconds):
    x = [int(9000 * math.sin(2 * math.pi * OLD * i / 44100)) for i in range(int(44100 * seconds))]
    if bits == 8:
        return bytes(v for s in x for v in ((s >> 8) + 128,) * 2)
    if bits == 16:
        return array.array("h", (s for s in x for _ in (0, 1))).tobytes()
    out = b""
    for a, b in zip(x[::2], x[1::2]):
        out += struct.pack(">4h", a, a, b, b) + bytes(4)
    return out


def pcm(build, elf, bits, first):
    """A piece that is no whole block, a wait, the rest."""
    m, mixer = start(build, elf)
    track = Track(m, mixer, PCM, lambda size: struct.pack("<IIIHHHH", 0, 0, 44100, 2, bits, 0, 0).ljust(size, b"\0"))
    data = samples(bits, 1.5)
    left(m)
    track.data(data[:first])
    m.run(200 * MS)
    for i in range(first, len(data), 8192):
        track.data(data[i:i + 8192])
    track.finish(4000)
    m.run(200 * MS)
    x = left(m)
    heard = [v for v in x if v]
    tone_level = level(x[AUDIO_HZ // 2:AUDIO_HZ], OLD)
    good = tone_level > 8000 and len(heard) > 1.45 * AUDIO_HZ and jumps(x[AUDIO_HZ // 4:AUDIO_HZ]) == 0
    return good, "PCM of %d bits, %d bytes first: tone at %d of 9000, %d ms heard of 1500" % (
        bits, first, tone_level, len(heard) * 1000 // AUDIO_HZ)


def odd(build, elf):
    """Pieces of an odd number of frames, 10 ms each."""
    live = Live(build, elf, "PCM", 44100)
    m = live.m
    data = pieces("PCM", 44100, OLD, 1764)
    for chunk in data[:12]:
        live.track.data(chunk)
    for chunk in data[12:200]:
        live.track.data(chunk)
        m.run(10 * MS)
    clicks = jumps(left(m)[AUDIO_HZ // 4:AUDIO_HZ * 19 // 10], 600)
    return not clicks, "PCM in pieces of 441 frames: %d clicks" % clicks


def ends(build, elf, count):
    """An AAC file of a few frames."""
    m, mixer = start(build, elf)
    track = Track(m, mixer, AAC, configure("AAC", 44100))
    left(m)
    for chunk in blocks("AAC", 44100, tone(44100, OLD, 2))[3:3 + count]:
        track.data(chunk)
    track.finish(3000)
    m.run(300 * MS)
    heard = sum(1 for v in left(m) if abs(v) > 50) * 1000 // AUDIO_HZ
    want = (count - 2) * 1024 * 1000 // 44100
    return heard >= want * 9 // 10, "AAC file of %d frames: %d ms heard, %d expected" % (count, heard, want)


def speed(build, elf, rate):
    m, mixer = start(build, elf)
    track = Track(m, mixer, AAC, configure("AAC", 44100))
    m.ask(ASK | CLOCK | CLOCK_SPEED, track.clock, (RATES[rate],))
    left(m)
    for chunk in blocks("AAC", 44100, tone(44100, OLD, 2))[3:43]:
        track.data(chunk)
    m.run(2500 * MS)
    x = left(m)
    w = AUDIO_HZ // 100
    names = "".join("A" if max(map(abs, x[i:i + w])) > 200 else "-" for i in range(0, len(x) - w, w)).strip("-")
    return bool(names) and "-" not in names, "AAC at speed %g: %d ms, %d ms of holes" % (rate, len(names) * 10, names.count("-") * 10)


def false_frame(build, elf):
    """44 bytes that start like a mono frame, then stereo."""
    m, mixer = start(build, elf)
    track = Track(m, mixer, SBC)
    left(m)
    data = b"".join(blocks("SBC", 44100, tone(44100, NEW, 2)))
    size = data.index(data[:3], 3)
    junk = bytes([0x9c, 0xb0, 20, 0]) + bytes(range(1, 43))
    junk += bytes([0x9c, 0xb0])
    data = junk + data
    for i in range(0, size * 300, size * 5):
        track.data(data[i:i + size * 5])
    m.run(1500 * MS)
    x = left(m)[AUDIO_HZ // 4:AUDIO_HZ * 3 // 4]
    right, half = level(x, NEW), level(x, NEW / 2)
    return right > 7000 and half < 500, "SBC after a false mono frame: %d at the right pitch, %d at half of it" % (right, half)


CASES = [(late, "PCM", 48000, 2048), (late, "PCM", 48000, 3840), (late, "PCM", 44100, 2048), (late, "SBC", 48000, 5),
         (late, "SBC", 44100, 3), (late, "SBC", 44100, 5), (late, "AAC", 44100, 1), (late, "AAC", 48000, 1),
         (pcm, 8, 2048), (pcm, 16, 2050 * 4), (pcm, 24, 6001), (odd,), (ends, 5), (ends, 20), (ends, 60), (speed, 2.0), (speed, 0.5),
         (false_frame,)]


def case(job):
    build, elf, test, *args = job
    good, text = test(build, elf, *args)
    return not good, "  %s %s" % ("ok  " if good else "FAIL", text)


def run(build, elf):
    failed = 0
    with ProcessPoolExecutor(min(len(CASES), max(1, (os.cpu_count() or 2) // 2))) as pool:
        for bad, line in pool.map(case, [(build, elf, *c) for c in CASES]):
            failed += bad
            print(line)
    print("feed: %d cases, %d fail" % (len(CASES), failed))
    return int(failed > 0)
