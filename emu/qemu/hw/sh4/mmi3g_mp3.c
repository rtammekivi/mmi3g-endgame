/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/timer.h"
#include "hw/sh4/mmi3g_dm642.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-function"
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
#pragma GCC diagnostic pop

#define MP3_BUF 16384
#define MP3_LOOKAHEAD 4096

struct MMI3GMp3 {
    mp3dec_t dec;
    uint8_t buf[MP3_BUF];
    unsigned n;
};

MMI3GMp3 *mmi3g_mp3_new(void)
{
    MMI3GMp3 *d = g_new0(MMI3GMp3, 1);

    mp3dec_init(&d->dec);
    return d;
}

void mmi3g_mp3_reset(MMI3GMp3 *d)
{
    mp3dec_init(&d->dec);
    d->n = 0;
}

static uint64_t mp3_decode(MMI3GMp3 *d, bool final, DM642PcmSink sink,
                           void *opaque)
{
    int16_t pcm[MINIMP3_MAX_SAMPLES_PER_FRAME];
    int16_t st[MINIMP3_MAX_SAMPLES_PER_FRAME * 2];
    unsigned off = 0;
    uint64_t ns = 0;

    while (d->n - off >= (final ? 4 : MP3_LOOKAHEAD)) {
        mp3dec_frame_info_t info;
        int samples = mp3dec_decode_frame(&d->dec, d->buf + off, d->n - off,
                                          pcm, &info);

        if (!info.frame_bytes) {
            if (final) {
                off = d->n;
            }
            break;
        }
        off += info.frame_bytes;
        if (samples <= 0 || info.hz <= 0) {
            continue;
        }
        ns += muldiv64(samples, NANOSECONDS_PER_SECOND, info.hz);
        if (!sink) {
            continue;
        }
        if (info.channels == 1) {
            for (int i = 0; i < samples; i++) {
                st[2 * i] = st[2 * i + 1] = pcm[i];
            }
            sink(opaque, st, samples, info.hz);
        } else {
            sink(opaque, pcm, samples, info.hz);
        }
    }
    if (!off && d->n == MP3_BUF) {
        off = MP3_BUF / 2;
    }
    memmove(d->buf, d->buf + off, d->n - off);
    d->n -= off;
    return ns;
}

uint64_t mmi3g_mp3_feed(MMI3GMp3 *d, const uint8_t *p, unsigned n,
                        DM642PcmSink sink, void *opaque)
{
    uint64_t ns = 0;

    while (n) {
        unsigned k = MIN(n, MP3_BUF - d->n);

        memcpy(d->buf + d->n, p, k);
        d->n += k;
        p += k;
        n -= k;
        ns += mp3_decode(d, false, sink, opaque);
    }
    return ns;
}

uint64_t mmi3g_mp3_flush(MMI3GMp3 *d, DM642PcmSink sink, void *opaque)
{
    return mp3_decode(d, true, sink, opaque);
}
