# SPDX-License-Identifier: GPL-2.0-or-later
"""A live source that stops sending between two tracks: tone A to its end, no data, tone B at the speed it plays, without a
flush. All of tone A must sound before the gap, except what waits for more sound by design: one decoder block (AAC's
overlap) and a mixer buffer that is not full yet. Tone B must play without holes."""
import array
import math
import os
from concurrent.futures import ProcessPoolExecutor

from machine import Machine, MS, AUDIO_HZ
from test_audio import Mixer, SLOTS
from test_play import Track, AAC
from test_skip import SBC, OLD, NEW, blocks, tone, configure, level

CASES = [("AAC", 44100), ("AAC", 48000), ("SBC", 44100)]
GAPS = [150, 300, 700]
HELD_MS = 2 * 1024 * 1000 // 48000


def case(job):
    build, elf, codec, rate = job
    m = Machine(build, elf)
    m.boot()
    mixer = Mixer(m)
    m.run(100 * MS)
    a = blocks(codec, rate, tone(rate, OLD, 1))
    b = blocks(codec, rate, tone(rate, NEW, 1))
    track = Track(m, mixer, {"AAC": AAC, "SBC": SBC}[codec], configure(codec, rate))
    bad, lines = 0, []
    for gap in GAPS:
        for chunk in a:
            track.data(chunk)
        m.run((1000 + gap) * MS)
        for chunk in b:
            track.data(chunk)
            m.run(1000 * MS // len(b))
        m.run(700 * MS)
        x = array.array("h", m.audio_out())[0::SLOTS]
        w = AUDIO_HZ // 100
        names = ""
        for i in range(0, len(x) - w, w):
            s = x[i:i + w]
            quiet = math.sqrt(sum(v * v for v in s) / w) < 20
            names += "-" if quiet else "A" if level(s, OLD) > level(s, NEW) else "B"
        first = names.find("A")
        gone = names.find("---", first) if first >= 0 else -1
        late = names[gone:].count("A") if gone >= 0 else -1
        new = names.count("B")
        holes = names[names.find("B", gone):names.rfind("B") + 1].count("-")
        good = 0 <= late * 10 <= HELD_MS and new > 80 and not holes
        bad += not good
        lines.append("  %s %s %d Hz, no data for %d ms: %d ms of the old track after the gap, %d ms of the new one, %d ms of holes" % (
            "ok  " if good else "FAIL", codec, rate, gap, late * 10, new * 10, holes * 10))
    return bad, lines


def run(build, elf):
    failed = 0
    with ProcessPoolExecutor(min(len(CASES), max(1, (os.cpu_count() or 2) // 2))) as pool:
        for bad, lines in pool.map(case, [(build, elf, *c) for c in CASES]):
            failed += bad
            print("\n".join(lines))
    print("stall: %d gaps, %d fail" % (len(CASES) * len(GAPS), failed))
    return int(failed > 0)
