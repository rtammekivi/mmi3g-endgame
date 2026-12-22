/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/log.h"
#include "qemu/bswap.h"
#include "qemu/timer.h"
#include "mmi3g_most.h"

#define FB_AMFM 0x40

#define FKT_NOTIFICATION 0x001

#define OP_SET 0x0
#define OP_SETGET 0x2
#define OP_STARTRESULTACK 0x6
#define OP_STATUS 0xc
#define OP_RESULTACK 0xd
#define OP_ERROR 0xf

#define ALLOCATE 0x101
#define DEALLOCATE 0x102
#define SOURCE_ACTIVITY 0x103

#define AT_WAVEBAND 0x200
#define AT_STATIONINFO 0x201
#define AT_SEEK 0x204
#define AT_PI 0x205
#define AT_FREQUENCY 0x206
#define TP_SWITCH 0x450
#define RDS_SWITCH 0x451
#define REG 0x452
#define TA_INFO 0x455
#define TA_MESSAGE 0x456
#define PTY31_MESSAGE 0x459
#define RADIOTEXT 0x45a
#define AT_STATIONSELECT 0xc01
#define AT_PRESETS_FREQ 0xc03
#define AT_REGIONCODE 0xc05
#define AT_REGIONCODEINFO 0xc06
#define DT_TPSELECTION 0xc08
#define TP_STATUS 0xc09
#define AT_STATIONS 0xc10
#define TMC_STATUS 0xc16
#define DT_STATIONS_FREQ 0xc17
#define AT_HDINFO 0xc31
#define PTY31_SWITCH 0xc35
#define AT_LASTSITUATION 0xc50
#define HD_SWITCH 0xca1
#define HD_SELECT 0xca2
#define DT_STATIONSTRIGGER 0xccc
#define AT_STATIONSTRIGGER 0xccd
#define FBLOCKNAME 0xf00
#define HD_STATIONINFO 0xf0c
#define HD_STATUS 0xf0d
#define HD_GENERALINFO 0xf0e
#define HD_PSD 0xf0f
#define HD_PROGRAMS 0xf1d
#define TUNER_OCCUPIED 0xfa0
#define HD_BLENDING 0xf22

#define WAVEBAND_FM 1
#define WAVEBAND_AM 2
#define SUB_MW 5

#define PTY_POP 10
#define PTY_NEWS 1
#define PTY_INFO 3
#define PTY_ROCK 11

#define FLAG_TP 0x01
#define FLAG_TA 0x02

#define ARRAY_MAX 10
#define SEEK_MS 1500
#define SCAN_MS 5000
#define TEL_MAX 240
#define PCM_MS 20
#define PCM_RATE 44100
#define PCM_FRAMES (PCM_RATE * PCM_MS / 1000)
#define TONE_BASE 200
#define TONE_STEP 10
#define TONE_STEPS 200
#define TONE_AMP 8000
#define RES_CH 8

typedef struct {
    uint32_t max, min, step;
} Band;

static const Band bands[] = {
    { 1602, 531, 9 },
    { 279, 153, 3 },
    { 6200, 5900, 5 },
    { 108000, 87500, 100 },
};

typedef struct {
    uint32_t khz;
    uint16_t pi;
    uint8_t pty;
    uint8_t flags;
    const char *ps;
    const char *rt;
} Station;

typedef struct {
    MMI3GMostRing *ring;
    MMI3GIOC *ioc;
    QEMUTimer *seek_timer;
    QEMUTimer *scan_timer;
    QEMUTimer *pcm_timer;
    bool allocated;
    uint8_t srcnr;
    uint8_t activity;
    uint64_t phase;
    int16_t *wav;
    unsigned wav_frames, wav_rate, wav_pos;
    uint32_t wav_khz;
    uint8_t ch[RES_CH];
    unsigned nch;
    unsigned cur;
    uint32_t khz;
    uint8_t waveband, sub_fm, sub_am;
    int seek_dir;
} Tuner;

static const Station fm[] = {
    { 87900, 0xd312, PTY_INFO, FLAG_TP, "BAYERN 2", "Bayern 2 - radioWelt" },
    { 89300, 0xd3c3, PTY_POP, FLAG_TP, "ANTENNE ", "ANTENNE BAYERN - Hits" },
    { 91400, 0xd313, PTY_POP, FLAG_TP, "BAYERN 3", "Bayern 3 - Die Show" },
    { 93300, 0xd311, PTY_POP, FLAG_TP, "BAYERN 1", "Bayern 1 - Musik" },
    { 95400, 0xd3a1, PTY_ROCK, 0, "ROCK FM ", "ROCK ANTENNE - Classic Rock" },
    { 97500, 0xd314, PTY_INFO, 0, "BR-KLASS", "BR-KLASSIK - Konzert" },
    { 100700, 0xd3b2, PTY_POP, FLAG_TP, "RADIO IN", "Radio IN - Ingolstadt" },
    { 104400, 0xd318, PTY_NEWS, FLAG_TP, "BR24    ", "BR24 - Nachrichten" },
};

static unsigned put_str(uint8_t *p, const char *s)
{
    unsigned n = strlen(s);

    p[0] = 0x01;
    memcpy(p + 1, s, n);
    p[1 + n] = 0;
    return n + 2;
}

static unsigned put_rec(uint8_t *p)
{
    p[0] = 0;
    p[1] = 0;
    return 2;
}

static unsigned put_u16(uint8_t *p, uint16_t v)
{
    stw_be_p(p, v);
    return 2;
}

static unsigned put_u32(uint8_t *p, uint32_t v)
{
    stl_be_p(p, v);
    return 4;
}

static const Station *tuner_station(Tuner *t)
{
    if (t->waveband != WAVEBAND_FM || t->cur >= ARRAY_SIZE(fm) ||
        fm[t->cur].khz != t->khz) {
        return NULL;
    }
    return &fm[t->cur];
}

static void tuner_set(Tuner *t, uint16_t fkt, const uint8_t *p, unsigned n)
{
    mmi3g_most_ring_update(t->ring, FB_AMFM, fkt, p, n);
}

static void tuner_set8(Tuner *t, uint16_t fkt, uint8_t v)
{
    tuner_set(t, fkt, &v, 1);
}

static void tuner_publish(Tuner *t)
{
    const Station *st = tuner_station(t);
    uint8_t d[TEL_MAX];
    unsigned n = 0;

    d[0] = 0;
    d[1] = 0;
    d[2] = t->waveband;
    d[3] = t->sub_fm;
    d[4] = t->sub_am;
    tuner_set(t, AT_WAVEBAND, d, 5);

    n = put_rec(d);
    n += put_str(d + n, st ? st->ps : "");
    d[n++] = t->waveband;
    n += put_u32(d + n, t->khz);
    d[n++] = st ? st->pty : 0;
    n += put_u16(d + n, st ? st->pi : 0);
    d[n++] = st ? st->flags : 0;
    d[n++] = st ? 0x0f : 0;
    tuner_set(t, AT_STATIONINFO, d, n);

    n = put_str(d, st ? st->rt : "");
    n += put_str(d + n, "");
    tuner_set(t, RADIOTEXT, d, n);

    tuner_set8(t, TP_STATUS, st && (st->flags & FLAG_TP) ? 1 : 0);

    n = put_u32(d, t->waveband);
    n += put_u32(d + n, t->waveband == WAVEBAND_FM ? t->khz : 87500);
    n += put_u32(d + n, t->waveband == WAVEBAND_AM ? t->khz : 531);
    n += put_u32(d + n, st ? st->pi : 0);
    tuner_set(t, AT_LASTSITUATION, d, n);
}

static unsigned tuner_list(uint8_t *d, bool dt)
{
    unsigned n = 2;

    d[0] = 0;
    d[1] = 0;
    for (unsigned i = 0; i < ARRAY_SIZE(fm) && i < ARRAY_MAX; i++) {
        d[n++] = 1;
        n += put_str(d + n, fm[i].ps);
        d[n++] = WAVEBAND_FM;
        n += put_u32(d + n, fm[i].khz);
        if (dt) {
            d[n++] = fm[i].pty;
            n += put_u16(d + n, fm[i].pi);
            d[n++] = fm[i].flags;
            d[n++] = 0;
        } else {
            n += put_u16(d + n, fm[i].pi);
        }
    }
    return n;
}

static void tuner_lists(Tuner *t)
{
    uint8_t d[TEL_MAX];

    tuner_set(t, AT_STATIONS, d, tuner_list(d, false));
    tuner_set(t, DT_STATIONS_FREQ, d, tuner_list(d, true));
}

static void tuner_tune(Tuner *t, uint32_t khz)
{
    t->khz = khz;
    t->waveband = khz >= bands[3].min ? WAVEBAND_FM : WAVEBAND_AM;
    for (unsigned i = 0; i < ARRAY_SIZE(fm); i++) {
        if (fm[i].khz == khz) {
            t->cur = i;
        }
    }
    qemu_log_mask(LOG_UNIMP, "tuner: %u kHz\n", khz);
    tuner_publish(t);
}

static void tuner_step(Tuner *t, int dir)
{
    unsigned i = t->cur;

    if (t->waveband != WAVEBAND_FM) {
        tuner_tune(t, t->khz + dir * 9);
        return;
    }
    if (tuner_station(t)) {
        i = (i + ARRAY_SIZE(fm) + dir) % ARRAY_SIZE(fm);
    } else {
        for (i = 0; i < ARRAY_SIZE(fm) - 1 && fm[i].khz < t->khz; i++) {
        }
    }
    t->cur = i;
    tuner_tune(t, fm[i].khz);
}

static void tuner_seek_done(void *opaque)
{
    Tuner *t = opaque;

    tuner_step(t, t->seek_dir);
    tuner_set8(t, AT_SEEK, 0);
}

static void tuner_scan(void *opaque)
{
    Tuner *t = opaque;

    tuner_set8(t, AT_STATIONSTRIGGER, 1);
    tuner_set8(t, DT_STATIONSTRIGGER, 1);
    tuner_lists(t);
    tuner_set8(t, AT_STATIONSTRIGGER, 0);
    tuner_set8(t, DT_STATIONSTRIGGER, 0);
}

static void tuner_ack(Tuner *t, const MMI3GMostTel *m, const uint8_t *p,
                      unsigned n)
{
    if (m->op == OP_STARTRESULTACK) {
        uint8_t d[TEL_MAX];

        memcpy(d, m->data, MIN(m->len, 2));
        memcpy(d + 2, p, MIN(n, TEL_MAX - 2));
        mmi3g_most_ring_reply(t->ring, m, OP_RESULTACK, d, 2 + n);
    } else if (m->op == OP_SETGET) {
        mmi3g_most_ring_reply(t->ring, m, OP_STATUS, p, n);
    }
}

static MMI3GMostSync *tuner_sync(Tuner *t)
{
    return mmi3g_ioc_most_sync(t->ioc);
}

static void tuner_wav_load(Tuner *t)
{
    const char *dir = tuner_sync(t) ? mmi3g_most_sync_dir(tuner_sync(t)) : NULL;
    g_autofree char *path = NULL;
    g_autofree uint8_t *d = NULL;
    unsigned voices = 0, bits = 0, rate = 0;
    gsize n;

    if (t->wav_khz == t->khz) {
        return;
    }
    g_free(t->wav);
    t->wav = NULL;
    t->wav_frames = 0;
    t->wav_pos = 0;
    t->wav_khz = t->khz;
    if (!dir) {
        return;
    }
    path = g_strdup_printf("%s/tuner-%u.wav", dir, t->khz);
    if (!g_file_get_contents(path, (char **)&d, &n, NULL) || n < 12 ||
        memcmp(d, "RIFF", 4) || memcmp(d + 8, "WAVE", 4)) {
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

            t->wav = g_new(int16_t, frames * 2);
            for (unsigned f = 0; f < frames; f++) {
                const uint8_t *q = d + o + 8 + 2 * f * voices;

                t->wav[2 * f] = lduw_le_p(q);
                t->wav[2 * f + 1] = lduw_le_p(q + 2 * (voices > 1));
            }
            t->wav_frames = frames;
            t->wav_rate = rate;
            qemu_log_mask(LOG_UNIMP, "tuner: %s, %u frames\n", path, frames);
            return;
        }
        o += 8 + len + (len & 1);
    }
}

static void tuner_pcm(void *opaque)
{
    Tuner *t = opaque;
    int16_t buf[PCM_FRAMES * 2];
    int16_t *in = buf;
    unsigned frames = PCM_FRAMES, rate = PCM_RATE;

    timer_mod(t->pcm_timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + PCM_MS);
    tuner_wav_load(t);
    if (t->wav && !timer_pending(t->seek_timer)) {
        frames = MIN((uint64_t)t->wav_rate * PCM_MS / 1000,
                     t->wav_frames - t->wav_pos);
        rate = t->wav_rate;
        in = t->wav + 2 * t->wav_pos;
        t->wav_pos = (t->wav_pos + frames) % t->wav_frames;
    } else {
        unsigned step = t->waveband == WAVEBAND_FM ? bands[3].step : 1;
        double hz = TONE_BASE + TONE_STEP * (t->khz / step % TONE_STEPS);

        for (unsigned f = 0; f < frames; f++) {
            int16_t v = 0;

            if (hz && !timer_pending(t->seek_timer)) {
                v = TONE_AMP * sin(2 * G_PI * hz * t->phase / PCM_RATE);
            }
            buf[2 * f] = buf[2 * f + 1] = v;
            t->phase = (t->phase + 1) % PCM_RATE;
        }
    }
    mmi3g_most_sync_ext_pcm(tuner_sync(t), FB_AMFM, in, frames, 2, rate);
}

static void tuner_source(Tuner *t, const MMI3GMostTel *m, const uint8_t *p,
                         unsigned n)
{
    uint8_t d[2 + 2 + RES_CH];
    unsigned len = 0;

    if (n < 1 || p[0] != 1) {
        mmi3g_most_ring_reply(t->ring, m, OP_ERROR, (uint8_t[]){ 0x07 }, 1);
        return;
    }
    d[len++] = p[0];
    switch (m->fkt) {
    case ALLOCATE:
        if (!t->allocated) {
            uint8_t ch[RES_CH];
            unsigned k = mmi3g_most_sync_ext_alloc(tuner_sync(t), FB_AMFM,
                                                   p[0], ch);

            if (!k) {
                mmi3g_most_ring_reply(t->ring, m, OP_ERROR,
                                      (uint8_t[]){ 0x41, 0x01 }, 2);
                return;
            }
            memcpy(t->ch, ch, k);
            t->nch = k;
            t->allocated = true;
            timer_mod(t->pcm_timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL));
        }
        d[len++] = 0;
        memcpy(d + len, t->ch, t->nch);
        len += t->nch;
        break;
    case DEALLOCATE:
        if (t->allocated) {
            mmi3g_most_sync_ext_free(tuner_sync(t), FB_AMFM, p[0]);
            t->allocated = false;
            timer_del(t->pcm_timer);
        }
        break;
    case SOURCE_ACTIVITY:
        if (n >= 2) {
            t->activity = p[1];
        }
        d[len++] = t->activity;
        break;
    }
    qemu_log_mask(LOG_UNIMP, "tuner: source %03x %u\n", m->fkt,
                  t->allocated);
    tuner_ack(t, m, d, len);
}

static bool tuner_telegram(void *opaque, const MMI3GMostTel *m)
{
    Tuner *t = opaque;
    const uint8_t *p = m->data;
    unsigned off = m->op == OP_STARTRESULTACK ? 2 : 0;

    if (m->fkt == FKT_NOTIFICATION) {
        if (m->op == OP_SET && !timer_pending(t->scan_timer)) {
            timer_mod(t->scan_timer,
                      qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + SCAN_MS);
        }
        return false;
    }
    if (m->op != OP_SET && m->op != OP_SETGET &&
        m->op != OP_STARTRESULTACK) {
        return false;
    }
    p += off;
    switch (m->fkt) {
    case ALLOCATE:
    case DEALLOCATE:
    case SOURCE_ACTIVITY:
        tuner_source(t, m, p, m->len - off);
        return true;
    case AT_WAVEBAND:
        if (m->len < off + 5 || p[0]) {
            return false;
        }
        t->waveband = p[2];
        t->sub_fm = p[3];
        t->sub_am = p[4];
        tuner_tune(t, t->waveband == WAVEBAND_FM ? fm[t->cur].khz : 531);
        tuner_ack(t, m, p, 5);
        return true;
    case AT_SEEK:
        if (m->len < off + 1) {
            return false;
        }
        tuner_set8(t, AT_SEEK, p[0]);
        if (p[0]) {
            t->seek_dir = p[0] & 1 ? 1 : -1;
            timer_mod(t->seek_timer,
                      qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + SEEK_MS);
        } else {
            timer_del(t->seek_timer);
        }
        tuner_ack(t, m, p, 1);
        return true;
    case AT_PI:
        if (m->len < off + 2) {
            return false;
        }
        for (unsigned i = 0; i < ARRAY_SIZE(fm); i++) {
            if (fm[i].pi == lduw_be_p(p)) {
                t->cur = i;
                tuner_set(t, AT_PI, p, 2);
                tuner_ack(t, m, p, 2);
                tuner_tune(t, fm[i].khz);
                return true;
            }
        }
        return false;
    case AT_FREQUENCY:
        if (m->len < off + 4) {
            return false;
        }
        tuner_set(t, AT_FREQUENCY, p, 4);
        tuner_ack(t, m, p, 4);
        tuner_tune(t, ldl_be_p(p));
        return true;
    case HD_SELECT:
        if (m->len < off + 5) {
            return false;
        }
        tuner_set(t, HD_SELECT, p, 5);
        tuner_ack(t, m, p, 5);
        tuner_tune(t, ldl_be_p(p));
        return true;
    case AT_STATIONSELECT:
        if (m->len < off + 6) {
            return false;
        }
        tuner_ack(t, m, NULL, 0);
        tuner_tune(t, ldl_be_p(p + 2));
        return true;
    case AT_STATIONSTRIGGER:
    case DT_STATIONSTRIGGER:
        if (m->len < off + 1) {
            return false;
        }
        if (p[0]) {
            tuner_scan(t);
        }
        tuner_ack(t, m, p, 1);
        return true;
    }
    return false;
}

static void tuner_reset(void *opaque)
{
    Tuner *t = opaque;
    uint8_t d[TEL_MAX];
    unsigned n;

    timer_del(t->seek_timer);
    timer_del(t->scan_timer);
    timer_del(t->pcm_timer);
    t->allocated = false;
    t->activity = 0;
    t->wav_khz = 0;
    t->waveband = WAVEBAND_FM;
    t->sub_fm = 0;
    t->sub_am = SUB_MW;
    t->cur = 1;
    t->khz = fm[t->cur].khz;
    tuner_publish(t);
    tuner_lists(t);
    tuner_set8(t, AT_SEEK, 0);
    tuner_set8(t, TP_SWITCH, 1);
    tuner_set8(t, RDS_SWITCH, 1);
    tuner_set8(t, REG, 1);
    tuner_set(t, TA_INFO, d, put_str(d, ""));
    tuner_set8(t, TA_MESSAGE, 0);
    tuner_set8(t, PTY31_MESSAGE, 0);
    tuner_set8(t, PTY31_SWITCH, 0);
    tuner_set8(t, AT_REGIONCODE, 0);
    n = put_rec(d);
    d[n++] = 0;
    for (unsigned i = 0; i < ARRAY_SIZE(bands); i++) {
        n += put_u32(d + n, bands[i].max);
        n += put_u32(d + n, bands[i].min);
        n += put_u32(d + n, bands[i].step);
    }
    tuner_set(t, AT_REGIONCODEINFO, d, n);
    tuner_set(t, DT_TPSELECTION, d, put_u16(d, 0));
    tuner_set8(t, TMC_STATUS, 0);
    tuner_set8(t, HD_SWITCH, 0);
    tuner_set8(t, AT_STATIONSTRIGGER, 0);
    tuner_set8(t, DT_STATIONSTRIGGER, 0);
    tuner_set(t, FBLOCKNAME, d, put_str(d, "AmFmTuner"));
    d[0] = 0;
    d[1] = 0;
    tuner_set(t, AT_PRESETS_FREQ, d, 2);
    d[2] = 0;
    tuner_set(t, HD_PROGRAMS, d, 3);
    tuner_set(t, TUNER_OCCUPIED, d, put_u16(d, 0));

    n = put_rec(d);
    for (int i = 0; i < 11; i++) {
        if (i == 1) {
            n += put_u32(d + n, 0);
        } else if (i == 7) {
            d[n++] = 0;
        } else {
            n += put_str(d + n, "");
        }
    }
    tuner_set(t, AT_HDINFO, d, n);

    n = put_rec(d);
    n += put_str(d + n, "");
    d[n++] = WAVEBAND_FM;
    n += put_u32(d + n, 0);
    memset(d + n, 0, 6);
    n += 6;
    memset(d + n, 0, 6);
    n += 6;
    for (int i = 0; i < 4; i++) {
        n += put_str(d + n, "");
    }
    tuner_set(t, HD_STATIONINFO, d, n);
    memset(d, 0, 10);
    tuner_set(t, HD_STATUS, d, 10);
    memset(d, 0, 30);
    tuner_set(t, HD_GENERALINFO, d, 30);
    tuner_set(t, HD_PSD, d, 8);
    tuner_set(t, HD_BLENDING, d, 5);
}

static const MMI3GMostHooks tuner_hooks = {
    .telegram = tuner_telegram,
    .reset = tuner_reset,
};

void mmi3g_tuner_new(MMI3GMostRing *r, MMI3GIOC *ioc)
{
    Tuner *t = g_new0(Tuner, 1);

    t->ring = r;
    t->ioc = ioc;
    t->pcm_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, tuner_pcm, t);
    t->seek_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, tuner_seek_done, t);
    t->scan_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, tuner_scan, t);
    mmi3g_most_ring_attach(r, "tuner", FB_AMFM, &tuner_hooks, t);
}
