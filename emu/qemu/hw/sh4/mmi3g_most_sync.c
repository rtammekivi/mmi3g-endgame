/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/cutils.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/bswap.h"
#include "mmi3g_most.h"
#include "hw/sh4/mmi3g_dm642.h"

#define NAL_SYNC_INIT 0x0b
#define NAL_SYNC_DEINIT 0x0c
#define NAL_ALLOC_TABLE 0x0f

#define EV_SYNC_INIT_DONE 0x11
#define EV_SYNC_DEINIT_DONE 0x12
#define EV_ALLOC_TABLE 0x15

#define SYNC_BYTES 60
#define RES_BYTES 4
#define RES_MAX 8
#define HANDLE_MAX 32

#define FB_AMP 0x22
#define FB_MME 0xc9
#define FB_BTDL 0x50
#define AMP_ALLOCATE 0x101
#define AMP_DEALLOCATE 0x102
#define AMP_SOURCE_ACTIVITY 0x103
#define AMP_CONNECT 0x111
#define AMP_DISCONNECT 0x112
#define AMP_MUTE 0x113
#define AMP_BASS 0x202
#define AMP_TREBLE 0x203
#define AMP_INPUT_GAIN 0x450
#define AMP_MIXER_LEVEL 0x467
#define AMP_VOLUME 0xd10
#define AMP_MIXER_START 0xd1d
#define LEVEL_KEEP -128
#define BALANCE_MAX 7
#define VOL_MAX 63
#define VOL_DEFAULT 16
#define OP_SET 0x0
#define OP_SETGET 0x2
#define OP_STARTRESULTACK 0x6
#define OP_STATUS 0xc
#define OP_RESULTACK 0xd
#define OP_ERROR 0xf
#define SINK_MAX 8
#define MOST_RATE 44100
#define CHUNK 1024

typedef struct {
    char handle[HANDLE_MAX];
    uint8_t label[2];
    uint8_t first;
    bool used;
} SyncRes;

typedef struct {
    bool on;
    uint8_t nr;
    uint8_t ch[SYNC_BYTES];
    unsigned nch;
    bool mute;
    FILE *wav;
    uint32_t bytes;
} AmpSink;

typedef struct {
    double vol, target, step;
    int8_t gain, level, balance, fader;
} AmpLevel;

struct MMI3GMostSync {
    MMI3GIOC *ioc;
    MMI3GMostRing *ring;
    uint8_t src_ch[RES_BYTES];
    unsigned src_nch;
    uint8_t src_activity;
    uint8_t owner[SYNC_BYTES];
    SyncRes res[RES_MAX];
    AmpSink sink[SINK_MAX];
    AmpLevel level[SINK_MAX + 1];
    int8_t bass, treble;
    char *dir;
    unsigned seq;
};

static void wav_header(AmpSink *k)
{
    uint8_t h[44];

    memcpy(h, "RIFF", 4);
    stl_le_p(h + 4, 36 + k->bytes);
    memcpy(h + 8, "WAVEfmt ", 8);
    stl_le_p(h + 16, 16);
    stw_le_p(h + 20, 1);
    stw_le_p(h + 22, 2);
    stl_le_p(h + 24, MOST_RATE);
    stl_le_p(h + 28, MOST_RATE * 4);
    stw_le_p(h + 32, 4);
    stw_le_p(h + 34, 16);
    memcpy(h + 36, "data", 4);
    stl_le_p(h + 40, k->bytes);
    fseek(k->wav, 0, SEEK_SET);
    fwrite(h, 1, sizeof(h), k->wav);
    fseek(k->wav, 0, SEEK_END);
}

static void sink_close(AmpSink *k)
{
    if (k->wav) {
        wav_header(k);
        fclose(k->wav);
        k->wav = NULL;
    }
    k->on = false;
}

static AmpSink *sink_find(MMI3GMostSync *s, uint8_t nr, bool add)
{
    AmpSink *free = NULL;

    for (unsigned i = 0; i < SINK_MAX; i++) {
        if (s->sink[i].on && s->sink[i].nr == nr) {
            return &s->sink[i];
        }
        if (!s->sink[i].on && !free) {
            free = &s->sink[i];
        }
    }
    return add ? free : NULL;
}

static void sink_connect(MMI3GMostSync *s, const uint8_t *p, unsigned n)
{
    g_autofree char *path = NULL;
    AmpSink *k;

    if (n < 3 || !(k = sink_find(s, p[0], true))) {
        return;
    }
    sink_close(k);
    k->on = true;
    k->mute = false;
    k->nr = p[0];
    k->nch = MIN(n - 2, SYNC_BYTES);
    memcpy(k->ch, p + 2, k->nch);
    k->bytes = 0;
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " amp sink %u connect %u bytes"
                  " from %u\n", qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), k->nr,
                  k->nch, k->ch[0]);
    if (!s->dir) {
        return;
    }
    path = g_strdup_printf("%s/amp-sink%u-%03u.wav", s->dir, k->nr, s->seq++);
    k->wav = fopen(path, "wb");
    if (k->wav) {
        wav_header(k);
    }
}

static void sink_disconnect(MMI3GMostSync *s, const uint8_t *p, unsigned n)
{
    AmpSink *k = n ? sink_find(s, p[0], false) : NULL;

    if (k) {
        qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " amp sink %u disconnect,"
                      " %u bytes\n", qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL),
                      k->nr, k->bytes);
        sink_close(k);
    }
}

static AmpLevel *amp_level(MMI3GMostSync *s, uint8_t sink)
{
    return sink && sink <= SINK_MAX ? &s->level[sink] : NULL;
}

static void amp_volume(MMI3GMostSync *s, uint8_t sink, uint8_t vol,
                       unsigned ms)
{
    AmpLevel *l = amp_level(s, sink);

    if (!l) {
        return;
    }
    l->target = MIN(vol, VOL_MAX);
    l->step = ms ? fabs(l->target - l->vol) * 1000 / ms / MOST_RATE : 0;
    if (!ms) {
        l->vol = l->target;
    }
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " amp sink %u volume %u"
                  " in %u ms\n", qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL),
                  sink, vol, ms);
}

void mmi3g_most_sync_telegram(MMI3GMostSync *s, const MMI3GMostTel *t)
{
    const uint8_t *p = t->data;
    unsigned n = t->len;
    AmpLevel *l;
    AmpSink *k;

    if (t->fblock != FB_AMP || (t->op != OP_SET && t->op != OP_SETGET &&
                                t->op != OP_STARTRESULTACK)) {
        return;
    }
    if (t->op == OP_STARTRESULTACK) {
        p += MIN(n, 2);
        n -= MIN(n, 2);
    }
    switch (t->fkt) {
    case AMP_CONNECT:
        sink_connect(s, p, n);
        break;
    case AMP_DISCONNECT:
        sink_disconnect(s, p, n);
        break;
    case AMP_MUTE:
        k = n >= 2 ? sink_find(s, p[0], false) : NULL;
        if (k) {
            k->mute = p[1] != 0;
        }
        break;
    case AMP_VOLUME:
        if (n >= 2) {
            amp_volume(s, p[0], p[1], 0);
        }
        break;
    case AMP_MIXER_START:
        for (unsigned i = 0; i + 5 <= n; i += 5) {
            amp_volume(s, p[i], p[i + 1], lduw_be_p(p + i + 3));
        }
        break;
    case AMP_MIXER_LEVEL:
        if (n >= 5 && (l = amp_level(s, p[0]))) {
            if ((int8_t)p[2] != LEVEL_KEEP) {
                l->level = p[2];
            }
            l->balance = CLAMP((int8_t)p[3], -BALANCE_MAX, BALANCE_MAX);
            l->fader = p[4];
            qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " amp sink %u level %d"
                          " balance %d fader %d\n",
                          qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), p[0],
                          l->level, l->balance, l->fader);
        }
        break;
    case AMP_INPUT_GAIN:
        if (n >= 3 && (l = amp_level(s, p[0]))) {
            l->gain = p[2];
        }
        break;
    case AMP_BASS:
        if (n >= 1) {
            s->bass = p[0];
        }
        break;
    case AMP_TREBLE:
        if (n >= 1) {
            s->treble = p[0];
        }
        break;
    }
}

static double amp_gain(MMI3GMostSync *s, AmpSink *k, double *bal)
{
    AmpLevel *l = amp_level(s, k->nr);

    bal[0] = bal[1] = 1;
    if (!l) {
        return 1;
    }
    bal[l->balance > 0] = 1 - (double)abs(l->balance) / BALANCE_MAX;
    if (l->vol != l->target) {
        l->vol = l->vol < l->target ? MIN(l->vol + l->step, l->target)
                                    : MAX(l->vol - l->step, l->target);
    }
    if (k->mute || l->vol <= 0) {
        return 0;
    }
    return pow(10, (l->vol - VOL_MAX + l->gain) / 20);
}

static bool sink_hears(AmpSink *k, unsigned first)
{
    return k->on && k->wav && memchr(k->ch, first, k->nch);
}

static void sync_out(MMI3GMostSync *s, uint8_t fblock, const int16_t *st,
                     unsigned frames)
{
    for (unsigned i = 0; i < RES_MAX; i++) {
        SyncRes *r = &s->res[i];

        if (!r->used || r->label[0] != fblock) {
            continue;
        }
        for (unsigned j = 0; j < SINK_MAX; j++) {
            AmpSink *k = &s->sink[j];
            uint8_t b[CHUNK * 4];

            if (!sink_hears(k, r->first)) {
                continue;
            }
            for (unsigned f = 0; f < frames; f++) {
                double bal[2];
                double g = amp_gain(s, k, bal);

                for (unsigned c = 0; c < 2; c++) {
                    stw_le_p(b + 4 * f + 2 * c,
                             lrint(CLAMP(st[2 * f + c] * g * bal[c],
                                         -32768, 32767)));
                }
            }
            fwrite(b, 1, frames * 4, k->wav);
            k->bytes += frames * 4;
            wav_header(k);
            fflush(k->wav);
        }
    }
}

static void sync_feed(MMI3GMostSync *s, uint8_t fblock, const int16_t *in,
                      unsigned count, unsigned voices, unsigned rate)
{
    int16_t st[CHUNK * 2];
    uint64_t total = (uint64_t)count * MOST_RATE / rate;
    unsigned n = 0;

    for (uint64_t o = 0; o < total; o++) {
        const int16_t *f = in + (o * rate / MOST_RATE) * voices;

        st[2 * n] = f[0];
        st[2 * n + 1] = f[voices > 1];
        if (++n == CHUNK) {
            sync_out(s, fblock, st, n);
            n = 0;
        }
    }
    if (n) {
        sync_out(s, fblock, st, n);
    }
}

static void sync_dm642(void *opaque, const int16_t *frames, unsigned count,
                       unsigned rate)
{
    sync_feed(opaque, FB_MME, frames, count, 2, rate);
}

void mmi3g_most_sync_tdm(void *opaque, const char *port, const uint8_t *pcm,
                         unsigned bytes, unsigned voices, unsigned rate)
{
    g_autofree int16_t *in = NULL;
    unsigned count = bytes / 2 / voices;

    if (!count) {
        return;
    }
    if (!strcmp(port, "BT-Tr") && voices > 1) {
        in = g_new(int16_t, count);
        for (unsigned i = 0; i < count; i++) {
            in[i] = lduw_le_p(pcm + 2 * (i * voices + 1));
        }
        sync_feed(opaque, FB_BTDL, in, count, 1, rate);
        return;
    }
    if (strcmp(port, "ent3")) {
        return;
    }
    in = g_new(int16_t, count * voices);
    for (unsigned i = 0; i < count * voices; i++) {
        in[i] = lduw_le_p(pcm + 2 * i);
    }
    sync_feed(opaque, FB_MME, in, count, voices, rate);
}

void mmi3g_most_sync_set_dir(MMI3GMostSync *s, const char *dir)
{
    g_free(s->dir);
    s->dir = g_strdup(dir);
}

static void sync_event(MMI3GMostSync *s, uint8_t id, const uint8_t *p,
                       unsigned n)
{
    uint8_t ev[3 + 2 * HANDLE_MAX + 2 + SYNC_BYTES] = { 0x01, 0x00, id };

    memcpy(ev + 3, p, n);
    mmi3g_ioc_most_event(s->ioc, ev, 3 + n);
}

static SyncRes *sync_find(MMI3GMostSync *s, const char *handle)
{
    for (unsigned i = 0; i < RES_MAX; i++) {
        if (s->res[i].used && !strcmp(s->res[i].handle, handle)) {
            return &s->res[i];
        }
    }
    return NULL;
}

static int sync_alloc(MMI3GMostSync *s, unsigned idx)
{
    for (unsigned c = 0; c + RES_BYTES <= SYNC_BYTES; c += RES_BYTES) {
        unsigned k;

        for (k = 0; k < RES_BYTES && !s->owner[c + k]; k++) {
        }
        if (k == RES_BYTES) {
            memset(s->owner + c, idx + 1, RES_BYTES);
            return c;
        }
    }
    return -1;
}

static void sync_free(MMI3GMostSync *s, SyncRes *r)
{
    for (unsigned c = 0; c < SYNC_BYTES; c++) {
        if (s->owner[c] == r - s->res + 1) {
            s->owner[c] = 0;
        }
    }
    r->used = false;
}

static unsigned sync_handles(uint8_t *d, const char *handle)
{
    unsigned hl = strlen(handle) + 1;

    memcpy(d, handle, hl);
    memcpy(d + hl, handle, hl);
    return 2 * hl;
}

static void sync_init(MMI3GMostSync *s, const uint8_t *p, unsigned n)
{
    uint8_t d[2 * HANDLE_MAX + 2 + RES_BYTES];
    const uint8_t *end = p + n;
    const uint8_t *h = p, *q;
    SyncRes *r;
    unsigned len, hl;
    int c = -1;

    q = memchr(p, 0, n);
    if (!q || q - h >= HANDLE_MAX || q + 2 > end || q + 2 + q[1] >= end) {
        return;
    }
    q += 2 + q[1];
    r = sync_find(s, (const char *)h);
    if (!r) {
        for (unsigned i = 0; i < RES_MAX && !r; i++) {
            if (!s->res[i].used) {
                r = &s->res[i];
            }
        }
        if (r) {
            c = sync_alloc(s, r - s->res);
        }
        if (c >= 0) {
            memset(r, 0, sizeof(*r));
            pstrcpy(r->handle, sizeof(r->handle), (const char *)h);
            memcpy(r->label, q + 1, MIN(q[0], 2));
            r->first = c;
            r->used = true;
        } else {
            r = NULL;
        }
    }
    len = hl = sync_handles(d, (const char *)h);
    if (r) {
        d[len++] = 0;
        for (unsigned k = 0; k < RES_BYTES; k++) {
            d[len++] = r->first + k;
        }
    } else {
        d[len++] = 1;
        d[len++] = 0;
    }
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " sync init %s label %02x%02x"
                  " -> %d\n", qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL),
                  (const char *)h, q[0] ? q[1] : 0, q[0] > 1 ? q[2] : 0,
                  r ? r->first : -1);
    sync_event(s, EV_SYNC_INIT_DONE, d, len);
}

static void sync_deinit(MMI3GMostSync *s, const uint8_t *p, unsigned n)
{
    uint8_t d[HANDLE_MAX + 1];
    SyncRes *r;
    unsigned hl;

    if (!memchr(p, 0, n) || strlen((const char *)p) >= HANDLE_MAX) {
        return;
    }
    r = sync_find(s, (const char *)p);
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " sync deinit %s -> %d\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), (const char *)p,
                  r ? r->first : -1);
    if (r) {
        sync_free(s, r);
    }
    hl = strlen((const char *)p) + 1;
    memcpy(d, p, hl);
    d[hl] = r ? 0 : 1;
    sync_event(s, EV_SYNC_DEINIT_DONE, d, hl + 1);
}

static void sync_alloc_table(MMI3GMostSync *s, const uint8_t *p, unsigned n)
{
    uint8_t d[2 + SYNC_BYTES];
    unsigned start, len;

    if (n < 2) {
        return;
    }
    start = MIN(p[0], SYNC_BYTES);
    len = MIN(p[1], SYNC_BYTES - start);
    d[0] = start;
    d[1] = len;
    for (unsigned i = 0; i < len; i++) {
        d[2 + i] = s->owner[start + i] ? 0x01 : 0x00;
    }
    sync_event(s, EV_ALLOC_TABLE, d, 2 + len);
}

unsigned mmi3g_most_sync_ext_alloc(MMI3GMostSync *s, uint8_t fblock,
                                   uint8_t srcnr, uint8_t *ch)
{
    g_autofree char *handle = g_strdup_printf("ext%02x.%u", fblock, srcnr);
    SyncRes *r = sync_find(s, handle);
    int c = -1;

    for (unsigned i = 0; i < RES_MAX && !r; i++) {
        if (!s->res[i].used && (c = sync_alloc(s, i)) >= 0) {
            r = &s->res[i];
            memset(r, 0, sizeof(*r));
            pstrcpy(r->handle, sizeof(r->handle), handle);
            r->label[0] = fblock;
            r->label[1] = srcnr;
            r->first = c;
            r->used = true;
        }
    }
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " ext alloc %s -> %d\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), handle,
                  r ? r->first : -1);
    if (!r) {
        return 0;
    }
    for (unsigned k = 0; k < RES_BYTES; k++) {
        ch[k] = r->first + k;
    }
    return RES_BYTES;
}

void mmi3g_most_sync_ext_free(MMI3GMostSync *s, uint8_t fblock, uint8_t srcnr)
{
    g_autofree char *handle = g_strdup_printf("ext%02x.%u", fblock, srcnr);
    SyncRes *r = sync_find(s, handle);

    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " ext free %s -> %d\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), handle,
                  r ? r->first : -1);
    if (r) {
        sync_free(s, r);
    }
}

void mmi3g_most_sync_ext_pcm(MMI3GMostSync *s, uint8_t fblock,
                             const int16_t *frames, unsigned count,
                             unsigned voices, unsigned rate)
{
    sync_feed(s, fblock, frames, count, voices, rate);
}

const char *mmi3g_most_sync_dir(MMI3GMostSync *s)
{
    return s->dir;
}

bool mmi3g_most_sync_nal(MMI3GMostSync *s, const uint8_t *p, unsigned n)
{
    if (n < 2 || p[0] != 0x01) {
        return false;
    }
    switch (p[1]) {
    case NAL_SYNC_INIT:
        sync_init(s, p + 2, n - 2);
        return true;
    case NAL_SYNC_DEINIT:
        sync_deinit(s, p + 2, n - 2);
        return true;
    case NAL_ALLOC_TABLE:
        sync_alloc_table(s, p + 2, n - 2);
        return true;
    }
    return false;
}

void mmi3g_most_sync_reset(MMI3GMostSync *s)
{
    for (unsigned i = 0; i < SINK_MAX; i++) {
        sink_close(&s->sink[i]);
    }
    memset(s->owner, 0, sizeof(s->owner));
    memset(s->res, 0, sizeof(s->res));
    s->src_nch = 0;
    s->src_activity = 0;
    for (unsigned i = 0; i <= SINK_MAX; i++) {
        s->level[i] = (AmpLevel){ .vol = VOL_DEFAULT, .target = VOL_DEFAULT };
    }
    s->bass = s->treble = 0;
}

static void amp_reply(MMI3GMostSync *s, const MMI3GMostTel *t,
                      const uint8_t *p, unsigned n)
{
    uint8_t d[2 + 2 + RES_BYTES];

    if (t->op == OP_STARTRESULTACK) {
        memcpy(d, t->data, MIN(t->len, 2));
        memcpy(d + 2, p, n);
        mmi3g_most_ring_reply(s->ring, t, OP_RESULTACK, d, 2 + n);
    } else if (t->op == OP_SETGET) {
        mmi3g_most_ring_reply(s->ring, t, OP_STATUS, p, n);
    }
}

static bool amp_source(void *opaque, const MMI3GMostTel *t)
{
    MMI3GMostSync *s = opaque;
    unsigned off = t->op == OP_STARTRESULTACK ? MIN(t->len, 2) : 0;
    const uint8_t *p = t->data + off;
    unsigned n = t->len - off;
    uint8_t d[2 + RES_BYTES];
    unsigned len = 0;

    if ((t->fkt != AMP_ALLOCATE && t->fkt != AMP_DEALLOCATE &&
         t->fkt != AMP_SOURCE_ACTIVITY) ||
        (t->op != OP_SET && t->op != OP_SETGET &&
         t->op != OP_STARTRESULTACK)) {
        return false;
    }
    if (n < 1 || p[0] != 1) {
        mmi3g_most_ring_reply(s->ring, t, OP_ERROR, (uint8_t[]){ 0x07 }, 1);
        return true;
    }
    d[len++] = p[0];
    switch (t->fkt) {
    case AMP_ALLOCATE:
        if (!s->src_nch) {
            s->src_nch = mmi3g_most_sync_ext_alloc(s, FB_AMP, p[0], s->src_ch);
        }
        if (!s->src_nch) {
            mmi3g_most_ring_reply(s->ring, t, OP_ERROR,
                                  (uint8_t[]){ 0x41, 0x01 }, 2);
            return true;
        }
        d[len++] = 0;
        memcpy(d + len, s->src_ch, s->src_nch);
        len += s->src_nch;
        break;
    case AMP_DEALLOCATE:
        if (s->src_nch) {
            mmi3g_most_sync_ext_free(s, FB_AMP, p[0]);
            s->src_nch = 0;
        }
        break;
    case AMP_SOURCE_ACTIVITY:
        if (n >= 2) {
            s->src_activity = p[1];
        }
        d[len++] = s->src_activity;
        break;
    }
    amp_reply(s, t, d, len);
    return true;
}

static void amp_source_reset(void *opaque)
{
    MMI3GMostSync *s = opaque;

    s->src_nch = 0;
    s->src_activity = 0;
}

static const MMI3GMostHooks amp_hooks = {
    .telegram = amp_source,
    .reset = amp_source_reset,
};

void mmi3g_most_sync_attach(MMI3GMostSync *s, MMI3GMostRing *r)
{
    s->ring = r;
    mmi3g_most_ring_attach(r, "amplifier", FB_AMP, &amp_hooks, s);
}

MMI3GMostSync *mmi3g_most_sync_new(MMI3GIOC *ioc)
{
    MMI3GMostSync *s = g_new0(MMI3GMostSync, 1);

    s->ioc = ioc;
    mmi3g_dm642_set_pcm_sink(sync_dm642, s);
    return s;
}
