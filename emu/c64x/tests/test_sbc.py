# SPDX-License-Identifier: GPL-2.0-or-later
"""The image's SBC encoder through its XDAIS interface, without the DSP's operating system. Its frames must be
those the encoder's C gives on the host, ffmpeg must decode every one, and the sound must be as close to the
input as ffmpeg's own encoder gets at the same settings. The image's decoder then decodes the same frames and
is compared with ffmpeg's decoder.

Two things the firmware does, in the image and in its C alike, shape what is checked. With joint stereo the
encoder measures the joint scale factors on the wrong samples, takes 0 for them and clips the sound away, so
that stream is only compared with the C. The stock decoder's samples are ffmpeg's divided by the number of
subbands, and it gives a subband without bits a constant instead of 0, so it follows ffmpeg's only roughly. The
improved image's are ffmpeg's divided by 4, and must be them but for the rounding."""
import array
import ctypes
import math
import os
import struct
import tempfile

import host
import media
from dsp import Dsp, DspError

FAILURES = []
MONO, STEREO, JOINT = 0, 2, 3
CASES = [
    # title, rate, channel mode, subbands, blocks, bitpool, allocation
    ("44100 Hz joint stereo, bitpool 53", 44100, JOINT, 8, 16, 53, 0),
    ("48000 Hz stereo, bitpool 31", 48000, STEREO, 8, 16, 31, 0),
    ("44100 Hz stereo, 4 subbands, bitpool 18 (the codec's defaults)", 44100, STEREO, 4, 16, 18, 0),
    ("32000 Hz mono, SNR allocation, bitpool 24", 32000, MONO, 8, 12, 24, 1),
]
SECONDS = 2
RATES = {16000: 0, 32000: 1, 44100: 2, 48000: 3}


def frame_length(channels, mode, subbands, blocks, bitpool):
    bits = blocks * bitpool if mode in (STEREO, JOINT) else blocks * channels * bitpool
    return 4 + (4 * subbands * channels) // 8 + (bits + (subbands if mode == JOINT else 0) + 7) // 8


def encode(dsp, pcm, rate, mode, subbands, blocks, bitpool, allocation, speed):
    params = dsp.alloc(56)
    dsp.call("sbcenc_default_params", params)
    values = list(struct.unpack("<14i", dsp.read(params, 56)))
    values[6:12] = [subbands, blocks, bitpool, allocation, mode, rate]
    dsp.write(params, struct.pack("<14i", *values))
    codec = media.Algorithm(dsp, "sbcenc_alg_alloc", "sbcenc_alg_init", params)
    data = pcm.tobytes()
    source, sink = dsp.alloc(len(data) + 4096, data), dsp.alloc(len(data))
    out_args = dsp.alloc(24)
    with speed:
        status = dsp.call32("sbcenc_codec_process", codec.handle, codec.buffers([(source, len(data))]),
                            codec.buffers([(sink, len(data))]), dsp.alloc(8), out_args)
    _size, _extended, generated, consumed, _unknown, error = struct.unpack("<6i", dsp.read(out_args, 24))
    if status or error:
        raise DspError("sbcenc_codec_process returned %d, error %d" % (status, error))
    return dsp.read(sink, generated), consumed


class HostSbc(ctypes.Structure):
    _fields_ = [(name, ctypes.c_int) for name in "rate channels mode allocation subbands blocks bitpool".split()] + [
        ("data", ctypes.c_void_p), ("size", ctypes.c_int), ("len", ctypes.c_int), ("bits", ctypes.c_short),
        ("reserve", ctypes.c_short), ("priv", ctypes.c_void_p)]


def encode_on_host(ref, pcm, rate, mode, subbands, blocks, bitpool, allocation):
    channels = 1 if mode == MONO else 2
    private, out = ctypes.create_string_buffer(16384), ctypes.create_string_buffer(4096)
    sbc = HostSbc(rate, channels, mode, allocation, subbands, blocks, bitpool, ctypes.cast(out, ctypes.c_void_p), 4096, 0,
                  16, 64, ctypes.cast(private, ctypes.c_void_p))
    ref.sbcenc_open(ctypes.byref(sbc))
    data, size, used, stream = pcm.tobytes(), subbands * blocks * channels * 2, ctypes.c_int(), b""
    for at in range(0, len(data) - size + 1, size):
        ctypes.memset(out, 0, 4096)
        if ref.sbcenc_encode_frame(ctypes.byref(sbc), ctypes.create_string_buffer(data[at:at + size], size), size,
                                   ctypes.byref(used)):
            raise ValueError("the C encoder fails on the host")
        stream += out.raw[:sbc.len]
    return stream


def follows(ours, theirs, gain):
    n = min(len(ours), len(theirs))
    signal = sum(theirs[i] ** 2 for i in range(n))
    noise = sum((gain * ours[i] - theirs[i]) ** 2 for i in range(n))
    return 10 * math.log10(signal / max(noise, 1))


def rms_difference(ours, theirs, gain):
    n = min(len(ours), len(theirs))
    return math.sqrt(sum((gain * ours[i] - theirs[i]) ** 2 for i in range(n)) / n)


def decode(dsp, stream, speed):
    frame, state, pcm = dsp.alloc(4096), dsp.alloc(4096), dsp.alloc(1024)
    at_dsp = dsp.alloc(len(stream), stream)
    out = bytearray()
    at = frames = 0
    while at + 4 <= len(stream):
        with speed:
            used = dsp.call32("sbc_unpack_frame", at_dsp + at, frame, len(stream) - at)
            if used >> 31 or not used:
                raise DspError("the image's decoder rejects frame %d (%d)" % (frames, used - (1 << 32)))
            if not frames:
                dsp.call("sbc_decoder_init", state, frame)
            count = dsp.call32("sbc_synthesize_audio", state, frame, pcm)
        channels = dsp.read(frame + 16, 1)[0]
        out += dsp.read(pcm, 2 * count * channels)
        at += used
        frames += 1
    return media.samples(bytes(out)), frames


def loud(dsp, speed):
    """Square waves at full scale, whose overshoot both decoders must clip and not wrap around."""
    for rate, options in ((44100, ("-b:a", "328k")), (44100, ("-b:a", "200k", "-sbc_delay", "0.003"))):
        pcm = array.array("h", (32767 if i * 2 * hz // rate % 2 else -32768 for i in range(rate) for hz in (300, 1100)))
        stream = media.ffmpeg("-f", "s16le", "-ar", str(rate), "-ac", "2", "-i", "-", "-c:a", "sbc", *options, "-f", "sbc", "-",
                              stdin=pcm.tobytes())
        theirs = media.samples(media.ffmpeg("-f", "sbc", "-i", "-", "-f", "s16le", "-", stdin=stream))
        ours, _frames = decode(dsp, stream, speed)
        clipped = sum(1 for v in theirs if v in (32767, -32768))
        most = max(abs(a - b) for a, b in zip(ours, theirs))
        good = len(ours) == len(theirs) and clipped and most < 16
        print("  %s full scale, %s: %d samples clipped, at most %d from ffmpeg's" % (
            "ok  " if good else "FAIL", " ".join(options), clipped, most))
        if not good:
            FAILURES.append("full scale %s" % " ".join(options))


def run(build, elf):
    dsp = Dsp(build, elf)
    ref = host.library(build, "sbcenc", ["sbcenc/sbcenc.c", "sbcenc/sbcenc_codec.c"] + [
        "sbc/sbc_%s.c" % name for name in ("proto_4", "proto_8", "cos_matrix_4", "cos_matrix_8", "offset4", "offset8")], ["sbcenc"])
    encoder, decoder = media.Speed(dsp), media.Speed(dsp)
    audio = 0.0
    improved = False
    with tempfile.TemporaryDirectory() as work:
        for title, rate, mode, subbands, blocks, bitpool, allocation in CASES:
            channels = 1 if mode == MONO else 2
            pcm = media.music(rate, channels, SECONDS)
            try:
                stream, consumed = encode(dsp, pcm, rate, mode, subbands, blocks, bitpool, allocation, encoder)
                path = os.path.join(work, "t.sbc")
                open(path, "wb").write(stream)
                theirs = media.samples(media.ffmpeg("-f", "sbc", "-i", path, "-f", "s16le", "-"))
                ours, frames = decode(dsp, stream, decoder)
            except (DspError, ValueError) as e:
                FAILURES.append("%s: %s" % (title, e))
                continue
            audio += len(pcm) / channels / rate
            length = frame_length(channels, mode, subbands, blocks, bitpool)
            header = 0x9c, RATES[rate] << 6 | (blocks // 4 - 1) << 4 | mode << 2 | allocation << 1 | (subbands == 8), bitpool
            problems = []
            if len(stream) != frames * length or any(tuple(stream[i:i + 3]) != header for i in range(0, len(stream), length)):
                problems.append("frames are not %d bytes with header %s" % (length, bytes(header).hex()))
            if len(theirs) != frames * blocks * subbands * channels:
                problems.append("ffmpeg decodes %d samples of %d frames" % (len(theirs), frames))
            on_host = encode_on_host(ref, pcm, rate, mode, subbands, blocks, bitpool, allocation)
            if len(on_host) < len(stream) - length or stream[:len(on_host)] != on_host:
                problems.append("the frames are not those of the C on the host")
            quality, delay = media.snr(pcm, theirs, channels)
            # ffmpeg's encoder at the same settings, as the measure of what SBC can do with this input.
            options = ["-b:a", "%d" % (8 * length * rate // (blocks * subbands))]
            reference = media.ffmpeg("-f", "s16le", "-ar", str(rate), "-ac", str(channels), "-i", "-", "-c:a", "sbc",
                                     *options, "-f", "sbc", os.path.join(work, "r.sbc"), stdin=pcm.tobytes())
            reference = media.samples(media.ffmpeg("-f", "sbc", "-i", os.path.join(work, "r.sbc"), "-f", "s16le", "-"))
            expected, _ = media.snr(pcm, reference, channels)
            if mode != JOINT and quality < expected - 3:
                problems.append("too far from the input")
            gain = min((subbands, 1), key=lambda g: -follows(ours, theirs, g))
            likeness = follows(ours, theirs, gain)
            improved = improved or gain != subbands
            close = rms_difference(ours, theirs, gain) < 2 if improved else mode == JOINT or likeness >= 12
            if len(ours) != len(theirs) or not close:
                problems.append("the image's decoder does not follow ffmpeg's")
            print("  %s: %d frames of %d bytes from %d bytes, the same as the C on the host; decoded by ffmpeg %.1f dB from "
                  "the input after %d samples (ffmpeg's encoder: %.1f dB); the image's decoder times %d is %.1f dB from "
                  "ffmpeg's%s" % (title, frames, length, consumed, quality, delay, expected, gain, likeness,
                                  "".join("; FAIL " + p for p in problems)))
            FAILURES.extend("%s: %s" % (title, p) for p in problems)
    if improved:
        loud(dsp, decoder)
    for name, speed in (("encoder", encoder), ("decoder", decoder)):
        print("  %s: %.0f million cycles for %.1f s of sound = %.1f MHz of DSP, emulated at %.0f million cycles/s "
              "(%.1f instructions per cycle), %.0f times real time" % (
                  name, speed.cycles / 1e6, audio, speed.cycles / audio / 1e6, speed.rate() / 1e6,
                  speed.insns / max(speed.cycles, 1), audio / max(speed.seconds, 1e-9)))
    print("sbc: %d streams, %d fail" % (len(CASES), len(FAILURES)))
    for failure in FAILURES:
        print("  FAIL " + failure)
    return len(FAILURES)
