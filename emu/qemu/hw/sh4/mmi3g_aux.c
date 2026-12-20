/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/bswap.h"
#include "mmi3g_most.h"
#include "hw/sh4/mmi3g_dm642.h"

#define PCM_MS 20
#define AUX_RATE 44100
#define TONE_HZ 440
#define TONE_AMP 8192
#define FB_MME 0xc9
#define DSP_IN_ADC 3
#define TOP_ENABLES (0x08 / 4)
#define INIC_TDM_EN (1u << 8)
#define DSP0_TDM_EN (1u << 9)
#define AMI_AUX 2
#define AMI_AUX_AV 10

struct MMI3GAux {
    MMI3GIOC *ioc;
    const uint32_t *top;
    char *path;
    QEMUTimer *timer;
    int16_t *wav;
    unsigned wav_frames, wav_rate, pos;
    bool loaded, routed, feeding;
};

static void aux_load(MMI3GAux *a)
{
    g_autofree uint8_t *d = NULL;
    unsigned voices = 0, bits = 0, rate = 0;
    gsize n;

    if (a->loaded) {
        return;
    }
    a->loaded = true;
    if (!a->path || !g_file_get_contents(a->path, (char **)&d, &n, NULL)) {
        return;
    }
    if (n < 12 || memcmp(d, "RIFF", 4) || memcmp(d + 8, "WAVE", 4)) {
        a->wav_frames = n / 4;
        a->wav_rate = AUX_RATE;
        a->wav = g_new(int16_t, a->wav_frames * 2);
        for (unsigned i = 0; i < a->wav_frames * 2; i++) {
            a->wav[i] = lduw_le_p(d + 2 * i);
        }
        return;
    }
    for (gsize o = 12; o + 8 <= n;) {
        uint32_t len = ldl_le_p(d + o + 4);

        if (!memcmp(d + o, "fmt ", 4) && len >= 16 && o + 24 <= n) {
            voices = lduw_le_p(d + o + 10);
            rate = ldl_le_p(d + o + 12);
            bits = lduw_le_p(d + o + 22);
        } else if (!memcmp(d + o, "data", 4) && bits == 16 && voices &&
                   rate) {
            unsigned frames = MIN(len, n - o - 8) / 2 / voices;

            a->wav = g_new(int16_t, frames * 2);
            for (unsigned f = 0; f < frames; f++) {
                const uint8_t *q = d + o + 8 + 2 * f * voices;

                a->wav[2 * f] = lduw_le_p(q);
                a->wav[2 * f + 1] = lduw_le_p(q + 2 * (voices > 1));
            }
            a->wav_frames = frames;
            a->wav_rate = rate;
            return;
        }
        o += 8 + len + (len & 1);
    }
}

static bool aux_active(MMI3GAux *a)
{
    uint8_t cable = mmi3g_ioc_ami(a->ioc);

    return a->routed && (cable == AMI_AUX || cable == AMI_AUX_AV) &&
           (a->top[TOP_ENABLES] & (INIC_TDM_EN | DSP0_TDM_EN)) ==
           (INIC_TDM_EN | DSP0_TDM_EN);
}

static void aux_tick(void *opaque)
{
    MMI3GAux *a = opaque;
    int16_t buf[AUX_RATE * PCM_MS / 1000 * 2];
    const int16_t *in = buf;
    unsigned frames, rate;

    timer_mod(a->timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + PCM_MS);
    if (!aux_active(a)) {
        a->feeding = false;
        return;
    }
    aux_load(a);
    if (a->wav_frames) {
        rate = a->wav_rate;
        frames = MIN((uint64_t)rate * PCM_MS / 1000, a->wav_frames - a->pos);
        in = a->wav + 2 * a->pos;
        a->pos = (a->pos + frames) % a->wav_frames;
    } else {
        rate = AUX_RATE;
        frames = AUX_RATE * PCM_MS / 1000;
        for (unsigned f = 0; f < frames; f++, a->pos++) {
            buf[2 * f] = buf[2 * f + 1] =
                lrint(TONE_AMP * sin(2 * M_PI * TONE_HZ * a->pos / AUX_RATE));
        }
        a->pos %= AUX_RATE;
    }
    if (!a->feeding) {
        a->feeding = true;
        qemu_log_mask(LOG_UNIMP, "aux: %" PRId64 " ADC to DSP input %u, %s\n",
                      qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), DSP_IN_ADC,
                      a->wav_frames ? a->path : "440 Hz tone");
    }
    mmi3g_most_sync_ext_pcm(mmi3g_ioc_most_sync(a->ioc), FB_MME, in, frames,
                            2, rate);
}

static void aux_routes(void *opaque, const uint32_t (*r)[3], unsigned n)
{
    MMI3GAux *a = opaque;
    bool routed = false;

    for (unsigned i = 0; i < n; i++) {
        routed |= r[i][1] && r[i][2] == DSP_IN_ADC;
    }
    if (routed != a->routed) {
        qemu_log_mask(LOG_UNIMP, "aux: %" PRId64 " DSP route from input %u "
                      "%s\n", qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL),
                      DSP_IN_ADC, routed ? "on" : "off");
    }
    a->routed = routed;
}

MMI3GAux *mmi3g_aux_new(MMI3GIOC *ioc, const uint32_t *top, const char *in)
{
    MMI3GAux *a = g_new0(MMI3GAux, 1);

    a->ioc = ioc;
    a->top = top;
    a->path = g_strdup(in);
    a->timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, aux_tick, a);
    mmi3g_dm642_set_route_hook(aux_routes, a);
    mmi3g_aux_reset(a);
    return a;
}

void mmi3g_aux_reset(MMI3GAux *a)
{
    a->routed = false;
    a->feeding = false;
    a->pos = 0;
    timer_mod(a->timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + PCM_MS);
}
