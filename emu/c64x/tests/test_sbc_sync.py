# SPDX-License-Identifier: GPL-2.0-or-later
"""SBC as Bluetooth audio brings it: blocks of 8192 bytes that do not end with a frame. A stream that starts inside a
frame, and one that goes on inside a frame after a flush, must be heard, at the pitch and
the level it was made with. Not in run.py's
list: the stock image drops its whole buffer when it does not start with a frame, and plays 48000 Hz too slowly."""
import array
import math
import os
from concurrent.futures import ProcessPoolExecutor

import media
from machine import Machine, MS, AUDIO_HZ
from test_audio import Mixer, SLOTS
from test_play import Track, ASK, TELL, CLOCK, ABORT, FEED, CLOCK_SPEED, CHUNK

SBC = 0x1600
HZ = 1320
LEVEL = 9000
CASES = [(44100, 0), (44100, 1), (44100, 50), (44100, 300), (48000, 0), (48000, 77)]


def stream_of(rate, seconds):
    pcm = array.array("h", (int(LEVEL * math.sin(2 * math.pi * HZ * i / rate)) for i in range(rate * seconds) for _ in (0, 1)))
    return media.ffmpeg("-f", "s16le", "-ar", str(rate), "-ac", "2", "-i", "-", "-c:a", "sbc", "-b:a", "328k", "-f", "sbc", "-",
                        stdin=pcm.tobytes())


def heard(m, track, data):
    """How many tenths of a second from 300 ms on are loud, of how many, and the pitch and the peak in them."""
    for at in range(0, len(data) - CHUNK + 1, CHUNK):
        track.data(data[at:at + CHUNK])
    m.run(1500 * MS)
    sound = array.array("h", m.audio_out())[0::SLOTS][AUDIO_HZ * 3 // 10:]
    step = AUDIO_HZ // 10
    parts = [sound[i:i + step] for i in range(0, AUDIO_HZ, step)]
    loud = [p for p in parts if len(p) == step and max(p) > 1000]
    rises = sum(1 for p in loud for i in range(1, step) if p[i - 1] < 0 <= p[i])
    return len(loud), len(parts), rises * 10 / max(len(loud), 1), max(map(max, loud), default=0)


def case(job):
    build, elf, rate, offset = job
    m = Machine(build, elf)
    m.boot()
    mixer = Mixer(m)
    m.run(100 * MS)
    data = stream_of(rate, 3)[offset:]
    track = Track(m, mixer, SBC)
    m.audio_out()
    lines, bad = [], 0
    for title in ("from its start", "after a flush"):
        loud, parts, pitch, peak = heard(m, track, data)
        good = loud == parts and abs(pitch - HZ) <= 20 and abs(peak - LEVEL) < LEVEL // 20
        bad += not good
        lines.append("  %s %d Hz, %d bytes into a frame, %s: %d of %d parts heard, %.0f Hz of %d, peak %d of %d" % (
            "ok  " if good else "FAIL", rate, offset, title, loud, parts, pitch, HZ, peak, LEVEL))
        m.ask(ASK | CLOCK | ABORT, track.clock)
        m.ask(ASK | SBC | ABORT, track.stream)
        m.ask(ASK | CLOCK | CLOCK_SPEED, track.clock, (4,))
        m.send(TELL | SBC | FEED, track.stream)
        m.run(200 * MS)
        m.audio_out()
    return bad, lines


def run(build, elf):
    failed = 0
    with ProcessPoolExecutor(min(len(CASES), max(1, (os.cpu_count() or 2) // 2))) as pool:
        for bad, lines in pool.map(case, [(build, elf, *c) for c in CASES]):
            failed += bad
            print("\n".join(lines))
    print("sbc_sync: %d streams, %d fail" % (len(CASES) * 2, failed))
    return int(failed > 0)
