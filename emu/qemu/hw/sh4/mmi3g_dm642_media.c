/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "hw/pci/pci_device.h"
#include "system/dma.h"
#include "hw/sh4/mmi3g_dm642.h"
#include "hw/sh4/mmi3g_sbc.h"
#include "hw/sh4/mmi3g_aac.h"
#include "hw/sh4/mmi3g_wma.h"
#include "hw/sh4/mmi3g_h264.h"

#define NR_SLOTS 18
#define FIRST_CTX 2
#define HEAP_BASE 0x80010000u
#define SLOT_BLOCK 0x1000u
#define CFG_SIZE 0x100u
#define PCM_CFG_SIZE 0x2cu
#define CLOCK_SIZE 0x40u
#define RING_SIZE 0x10000u
#define TICK_NS (10 * SCALE_MS)
#define CLOCK_HZ 90000
#define DECODE_AHEAD_NS (300 * SCALE_MS)
#define CHUNK 2048
#define NR_MARKS 16
#define PCM_RATE 44100
#define PCM_CFG_RATE 8
#define OTHER_BYTES_PER_S 16000

#define CMD_GROUP 0x3f00
#define CMD_SUB 0x00ff
#define GROUP_PCM 0x0100
#define GROUP_MP3 0x0400
#define GROUP_WMA 0x0900
#define GROUP_CLOCK 0x0b00
#define GROUP_H264 0x1000
#define GROUP_H264B 0x1100
#define H264_CFG_SIZE 0x14u
#define GROUP_AAC 0x1300
#define AAC_BUF 8192
#define AAC_CFG_SIZE 44u
#define AAC_CFG_RATE 8
#define GROUP_SBC 0x1500
#define GROUP_SBC2 0x1600
#define SBC_BUF 1024
#define GROUP_NVTS 0x3000
#define WMA_CFG_BITRATE 4
#define WMA_CFG_RATE 8
#define WMA_CFG_CHANNELS 0xc
#define WMA_CFG_BLOCK_ALIGN 0x18
#define WMA_CFG_FLAGS 0x1c
#define WMA_CFG_TAG 0x24
#define WMA_TAG_V1 0x160
#define RD_AT 0xf00u
#define WR_AT 0xf04u

enum {
    SUB_LOAD = 0,
    SUB_UNLOAD = 1,
    SUB_INIT = 2,
    SUB_START = 4,
    SUB_ABORT = 7,
    SUB_CONFIGURE = 8,
    SUB_END = 9,
    SUB_FIRST = 11,
    SUB_RECV = 22,
    SUB_ATTACH = 24,
    SUB_SPEED = 25,
    SUB_DETACH = 26,
    SUB_RING = 29,
};

enum {
    NVTS_RING_FROM_DSP = 0x1b,
    NVTS_RING_TO_DSP = 0x1c,
    NVTS_RING_CLOSE = 0x1e,
};

enum {
    TAG_DATA = 1,
    TAG_TIME = 2,
    TAG_SUM = 6,
    TAG_END = 9,
};

typedef struct {
    uint64_t at_ns;
    int64_t pts;
} Mark;

typedef struct {
    bool valid;
    uint64_t buf;
    uint32_t rd_at, wr_at, size;
    uint64_t logged_s;
} Ring;

typedef struct {
    bool used, clock;
    uint16_t type;
    uint32_t block;

    Ring ring;
    bool started, draining;
    int clock_of;
    bool end_pending, end_seen;
    uint32_t data_bytes, end_bytes;
    uint8_t end_msg[DM642_MSG_SIZE];

    uint8_t hdr[8];
    unsigned hdr_n;
    uint32_t tag, left;
    uint8_t meta[16];
    unsigned meta_n;
    MMI3GMp3 *mp3;
    uint64_t pcm_rem;
    uint32_t pcm_rate;
    MMI3GSbc *sbc;
    uint8_t sbc_buf[SBC_BUF];
    unsigned sbc_n;
    uint8_t sbc_mode;
    unsigned sbc_skipped;
    uint64_t sbc_frames;
    MMI3GAac *aac;
    uint8_t aac_buf[AAC_BUF];
    unsigned aac_n;
    uint64_t aac_frames;
    MMI3GWma *wma;
    uint32_t wma_rate;
    MMI3GH264 *h264;
    uint64_t decoded_ns, played_ns;
    Mark marks[NR_MARKS];
    unsigned nmarks;
    bool have_pts;
    int64_t pts_base;
    uint64_t pts_at;

    bool running;
    int32_t speed4;
    int64_t time;
    int64_t last_ns;
} Slot;

struct DM642Media {
    DM642MediaOps ops;
    Slot slot[NR_SLOTS];
    QEMUTimer *tick;
};

static DM642PcmSink pcm_sink;
static void *pcm_sink_opaque;

void mmi3g_dm642_set_pcm_sink(DM642PcmSink sink, void *opaque)
{
    pcm_sink = sink;
    pcm_sink_opaque = opaque;
}

static uint8_t *dsp(DM642Media *m, uint32_t addr, unsigned size)
{
    return m->ops.mem(m->ops.opaque, addr, size);
}

static uint32_t dsp_ld(DM642Media *m, uint32_t addr)
{
    uint8_t *p = dsp(m, addr, 4);

    return p ? ldl_le_p(p) : 0;
}

static void dsp_st(DM642Media *m, uint32_t addr, uint32_t v)
{
    uint8_t *p = dsp(m, addr, 4);

    if (p) {
        stl_le_p(p, v);
    }
}

static void mp3_feed(Slot *c, const uint8_t *p, uint32_t n)
{
    if (!c->mp3) {
        c->mp3 = mmi3g_mp3_new();
    }
    c->decoded_ns += mmi3g_mp3_feed(c->mp3, p, n, pcm_sink, pcm_sink_opaque);
}

static uint32_t pcm_rate(Slot *c)
{
    return c->pcm_rate ? c->pcm_rate : PCM_RATE;
}

static void pcm_out(Slot *c, const uint8_t *p, uint32_t n)
{
    int16_t frames[CHUNK / 2];
    uint32_t k = n & ~3u;

    for (uint32_t i = 0; i < k / 2; i++) {
        frames[i] = lduw_le_p(p + 2 * i);
    }
    if (pcm_sink && k) {
        pcm_sink(pcm_sink_opaque, frames, k / 4, pcm_rate(c));
    }
}

static void sbc_feed(Slot *c, const uint8_t *p, uint32_t n)
{
    int16_t pcm[MMI3G_SBC_MAX_FRAMES * 2];

    if (!c->sbc) {
        c->sbc = g_new0(MMI3GSbc, 1);
    }
    while (n) {
        uint32_t k = MIN(n, SBC_BUF - c->sbc_n);
        unsigned i = 0;

        memcpy(c->sbc_buf + c->sbc_n, p, k);
        c->sbc_n += k;
        p += k;
        n -= k;
        while (i < c->sbc_n) {
            int rate, frames, len;

            if (c->sbc_buf[i] == 0x9c && c->sbc_n - i < 4) {
                break;
            }
            len = c->sbc_buf[i] != 0x9c ||
                  (c->sbc_mode && c->sbc_buf[i + 1] != c->sbc_mode) ? -1 :
                  mmi3g_sbc_frame_len(c->sbc_buf + i, c->sbc_n - i);
            if (len > 0 && (unsigned)len > c->sbc_n - i) {
                break;
            }
            if (len < 0 || mmi3g_sbc_decode(c->sbc, c->sbc_buf + i, len, pcm,
                                            &rate, &frames) < 0) {
                if (!c->sbc_skipped++ && c->sbc_frames) {
                    qemu_log_mask(LOG_UNIMP, "dm642: sbc out of sync after"
                                  " %" PRIu64 " frames\n", c->sbc_frames);
                }
                i++;
                continue;
            }
            c->sbc_mode = c->sbc_buf[i + 1];
            if (c->sbc_skipped) {
                qemu_log_mask(LOG_UNIMP, "dm642: sbc in sync, %u bytes"
                              " skipped\n", c->sbc_skipped);
                c->sbc_skipped = 0;
            }
            if (pcm_sink) {
                pcm_sink(pcm_sink_opaque, pcm, frames, rate);
            }
            if (!c->sbc_frames++) {
                qemu_log_mask(LOG_UNIMP, "dm642: sbc %d Hz, %d bytes per"
                              " frame\n", rate, len);
            }
            c->decoded_ns += muldiv64(frames, NANOSECONDS_PER_SECOND, rate);
            i += len;
        }
        if (i < c->sbc_n && c->sbc_n - i >= SBC_BUF / 2) {
            i = c->sbc_n;
        }
        memmove(c->sbc_buf, c->sbc_buf + i, c->sbc_n - i);
        c->sbc_n -= i;
    }
}

static void aac_feed(Slot *c, const uint8_t *p, uint32_t n)
{
    if (c->aac_n + n > AAC_BUF) {
        c->aac_n = AAC_BUF;
        return;
    }
    memcpy(c->aac_buf + c->aac_n, p, n);
    c->aac_n += n;
}

static void aac_done(Slot *c)
{
    int16_t pcm[MMI3G_AAC_FRAME * 2];
    int rate = 0;
    int frames;

    if (!c->aac) {
        c->aac = mmi3g_aac_new();
    }
    frames = c->aac_n < AAC_BUF ?
             mmi3g_aac_decode(c->aac, c->aac_buf, c->aac_n, pcm, &rate) : -1;
    if (!c->aac_frames++ || frames < 0) {
        qemu_log_mask(LOG_UNIMP, "dm642: aac au %u bytes -> %d frames %d Hz,"
                      " %u errors\n", c->aac_n, frames, rate,
                      mmi3g_aac_errors(c->aac));
    }
    c->aac_n = 0;
    if (frames <= 0 || rate <= 0) {
        return;
    }
    if (pcm_sink) {
        pcm_sink(pcm_sink_opaque, pcm, frames, rate);
    }
    c->decoded_ns += muldiv64(frames, NANOSECONDS_PER_SECOND, rate);
}

static void wma_feed(Slot *c, const uint8_t *p, uint32_t n)
{
    int frames;

    if (!c->wma || !c->wma_rate) {
        return;
    }
    frames = mmi3g_wma_decode(c->wma, p, n, pcm_sink, pcm_sink_opaque);
    c->decoded_ns += muldiv64(frames, NANOSECONDS_PER_SECOND, c->wma_rate);
}

static void wma_configure(Slot *c, const uint8_t *cfg)
{
    uint32_t tag = ldl_le_p(cfg + WMA_CFG_TAG);
    int rate = ldl_le_p(cfg + WMA_CFG_RATE);
    int err;

    if (!c->wma) {
        c->wma = mmi3g_wma_new();
    }
    err = mmi3g_wma_init(c->wma, tag == WMA_TAG_V1 ? 1 : 2, rate,
                         lduw_le_p(cfg + WMA_CFG_CHANNELS),
                         ldl_le_p(cfg + WMA_CFG_BITRATE),
                         ldl_le_p(cfg + WMA_CFG_BLOCK_ALIGN),
                         ldl_le_p(cfg + WMA_CFG_FLAGS));
    c->wma_rate = err ? 0 : rate;
    qemu_log_mask(LOG_UNIMP, "dm642: wma tag %x %d Hz %u ch %u bit/s block %u"
                  " flags %x%s\n", tag, rate, lduw_le_p(cfg + WMA_CFG_CHANNELS),
                  ldl_le_p(cfg + WMA_CFG_BITRATE),
                  ldl_le_p(cfg + WMA_CFG_BLOCK_ALIGN),
                  ldl_le_p(cfg + WMA_CFG_FLAGS), err ? " unsupported" : "");
}

static void data_feed(Slot *c, const uint8_t *p, uint32_t n)
{
    switch (c->type) {
    case GROUP_WMA:
        wma_feed(c, p, n);
        break;
    case GROUP_AAC:
        aac_feed(c, p, n);
        break;
    case GROUP_MP3:
        mp3_feed(c, p, n);
        break;
    case GROUP_SBC:
    case GROUP_SBC2:
        sbc_feed(c, p, n);
        break;
    case GROUP_H264:
    case GROUP_H264B:
        if (!c->h264) {
            c->h264 = mmi3g_h264_new();
        }
        mmi3g_h264_feed(c->h264, p, n, &c->decoded_ns);
        break;
    case GROUP_PCM:
        pcm_out(c, p, n);
        c->pcm_rem += n;
        c->decoded_ns += muldiv64(c->pcm_rem, NANOSECONDS_PER_SECOND,
                                  pcm_rate(c) * 4);
        c->pcm_rem = 0;
        break;
    default:
        c->decoded_ns += muldiv64(n, NANOSECONDS_PER_SECOND,
                                  OTHER_BYTES_PER_S);
        break;
    }
}

static void stream_end(Slot *c)
{
    if (c->end_seen) {
        return;
    }
    if (c->mp3) {
        c->decoded_ns += mmi3g_mp3_flush(c->mp3, pcm_sink, pcm_sink_opaque);
    }
    if (c->wma && c->wma_rate) {
        c->decoded_ns += muldiv64(mmi3g_wma_flush(c->wma, pcm_sink,
                                                  pcm_sink_opaque),
                                  NANOSECONDS_PER_SECOND, c->wma_rate);
    }
    if (c->h264) {
        mmi3g_h264_flush(c->h264, &c->decoded_ns);
    }
    c->end_seen = true;
}

static void meta_done(Slot *c)
{
    if (c->tag == TAG_TIME && c->meta_n >= 4) {
        if (c->nmarks == NR_MARKS) {
            memmove(c->marks, c->marks + 1, sizeof(Mark) * (NR_MARKS - 1));
            c->nmarks--;
        }
        c->marks[c->nmarks++] = (Mark) {
            .at_ns = c->decoded_ns, .pts = (int32_t)ldl_le_p(c->meta),
        };
    } else if (c->tag == TAG_END) {
        stream_end(c);
    }
}

static void stream_feed(Slot *c, const uint8_t *p, uint32_t n)
{
    while (n) {
        if (c->left == 0 && c->hdr_n < 8) {
            uint32_t k = MIN(n, 8 - c->hdr_n);

            memcpy(c->hdr + c->hdr_n, p, k);
            c->hdr_n += k;
            p += k;
            n -= k;
            if (c->hdr_n == 8) {
                c->tag = ldl_le_p(c->hdr);
                c->left = ldl_le_p(c->hdr + 4);
                c->meta_n = 0;
                c->hdr_n = c->left ? 8 : 0;
            }
            continue;
        }
        uint32_t k = MIN(n, c->left);

        if (c->tag == TAG_DATA) {
            c->data_bytes += k;
            data_feed(c, p, k);
        } else {
            uint32_t room = sizeof(c->meta) - c->meta_n;

            memcpy(c->meta + c->meta_n, p, MIN(k, room));
            c->meta_n += MIN(k, room);
        }
        p += k;
        n -= k;
        c->left -= k;
        if (c->left == 0) {
            if (c->tag != TAG_DATA) {
                meta_done(c);
            } else if (c->type == GROUP_AAC) {
                aac_done(c);
            }
            c->hdr_n = 0;
        }
    }
}

static void stream_reset(Slot *c)
{
    c->hdr_n = 0;
    c->left = 0;
    c->tag = 0;
    if (c->mp3) {
        mmi3g_mp3_reset(c->mp3);
    }
    c->pcm_rem = 0;
    c->sbc_n = 0;
    c->sbc_skipped = 0;
    if (c->sbc) {
        mmi3g_sbc_reset(c->sbc);
    }
    c->aac_n = 0;
    if (c->aac) {
        mmi3g_aac_reset(c->aac);
    }
    if (c->wma) {
        mmi3g_wma_reset(c->wma);
    }
    if (c->h264) {
        mmi3g_h264_reset(c->h264);
    }
    c->decoded_ns = 0;
    c->played_ns = 0;
    c->nmarks = 0;
    c->end_seen = false;
    c->data_bytes = 0;
}

static bool ring_consume(DM642Media *m, Slot *c)
{
    Ring *r = &c->ring;
    uint32_t rd, wr, n;
    uint8_t buf[CHUNK];

    if (!r->valid || !r->size) {
        return false;
    }
    rd = dsp_ld(m, r->rd_at);
    wr = dsp_ld(m, r->wr_at);
    if (rd >= r->size || wr >= r->size || rd == wr) {
        return false;
    }
    n = wr > rd ? wr - rd : r->size - rd;
    n = MIN(n, CHUNK);
    if (pci_dma_read(m->ops.pci, r->buf + rd, buf, n) != MEMTX_OK) {
        qemu_log_mask(LOG_GUEST_ERROR, "dm642: ring read at 0x%" PRIx64
                      " failed\n", r->buf + rd);
        r->valid = false;
        return false;
    }
    stream_feed(c, buf, n);
    dsp_st(m, r->rd_at, (rd + n) % r->size);
    return true;
}

static bool ring_empty(DM642Media *m, Slot *c)
{
    Ring *r = &c->ring;

    return r->valid && dsp_ld(m, r->rd_at) == dsp_ld(m, r->wr_at);
}

static int64_t codec_pts(Slot *c)
{
    const Mark *mk = NULL;

    for (unsigned i = 0; i < c->nmarks; i++) {
        if (c->marks[i].at_ns <= c->played_ns) {
            mk = &c->marks[i];
        }
    }
    if (mk) {
        return mk->pts + (int64_t)muldiv64(c->played_ns - mk->at_ns, CLOCK_HZ,
                                           NANOSECONDS_PER_SECOND);
    }
    return muldiv64(c->played_ns, CLOCK_HZ, NANOSECONDS_PER_SECOND);
}

static void clock_store(DM642Media *m, Slot *c)
{
    uint8_t *p = dsp(m, c->block, 8);

    if (p) {
        stq_le_p(p, c->time);
    }
}

static Slot *clock_codec(DM642Media *m, Slot *k)
{
    for (int i = 1; i < NR_SLOTS; i++) {
        Slot *c = &m->slot[i];

        if (c->used && !c->clock && c->clock_of == k - m->slot) {
            return c;
        }
    }
    return NULL;
}

static void codec_run(DM642Media *m, Slot *c, int64_t dt)
{
    Slot *k = c->clock_of > 0 ? &m->slot[c->clock_of] : NULL;
    int32_t speed4 = k ? k->speed4 : 4;
    uint64_t play;
    uint64_t sec = c->played_ns / NANOSECONDS_PER_SECOND;

    if (sec != c->ring.logged_s) {
        c->ring.logged_s = sec;
        qemu_log_mask(LOG_UNIMP, "dm642: codec %d rd %x wr %x decoded %" PRIu64
                      " ms played %" PRIu64 " ms speed %d\n",
                      (int)(c - m->slot), dsp_ld(m, c->ring.rd_at),
                      dsp_ld(m, c->ring.wr_at), c->decoded_ns / SCALE_MS,
                      c->played_ns / SCALE_MS, speed4);
    }
    if (c->draining) {
        if (c->ring.valid) {
            dsp_st(m, c->ring.rd_at, dsp_ld(m, c->ring.wr_at));
        }
        c->played_ns = c->decoded_ns;
    } else if (!c->started) {
        return;
    }
    play = muldiv64(dt, ABS(speed4), 4);
    play = MIN(play, c->decoded_ns - c->played_ns);
    c->played_ns += play;
    if (c->h264) {
        mmi3g_h264_show(c->h264, c->played_ns);
    }
    while (c->decoded_ns - c->played_ns < DECODE_AHEAD_NS &&
           ring_consume(m, c)) {
    }
    if (c->end_pending && ((c->data_bytes >= c->end_bytes && !c->left) ||
                           ring_empty(m, c))) {
        stream_end(c);
    }
    if (c->end_pending && c->decoded_ns == c->played_ns &&
        (c->end_seen || !c->ring.valid)) {
        c->end_pending = false;
        stl_le_p(c->end_msg + DM642_MSG_A, 0);
        qemu_log_mask(LOG_UNIMP, "dm642: codec %d end of stream\n",
                      (int)(c - m->slot));
        m->ops.reply(m->ops.opaque, c->end_msg);
    }
}

static void media_tick(void *opaque)
{
    DM642Media *m = opaque;
    int64_t now = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
    bool busy = false;

    for (int i = 1; i < NR_SLOTS; i++) {
        Slot *c = &m->slot[i];
        int64_t dt = now - c->last_ns;

        if (!c->used) {
            continue;
        }
        c->last_ns = now;
        if (c->clock) {
            continue;
        }
        codec_run(m, c, dt);
        busy |= c->started || c->end_pending || c->draining;
    }
    for (int i = 1; i < NR_SLOTS; i++) {
        Slot *k = &m->slot[i];
        Slot *c;

        if (!k->used || !k->clock) {
            continue;
        }
        c = clock_codec(m, k);
        if (c) {
            k->time = codec_pts(c);
        }
        clock_store(m, k);
        busy |= k->running;
    }
    if (busy) {
        timer_mod(m->tick, now + TICK_NS);
    }
}

static void media_kick(DM642Media *m)
{
    if (!timer_pending(m->tick)) {
        timer_mod(m->tick, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + TICK_NS);
    }
}

static int slot_alloc(DM642Media *m, uint16_t type)
{
    for (int i = FIRST_CTX; i < NR_SLOTS; i++) {
        Slot *c = &m->slot[i];

        if (!c->used) {
            MMI3GMp3 *mp3 = c->mp3;

            memset(c, 0, sizeof(*c));
            c->mp3 = mp3;
            if (mp3) {
                mmi3g_mp3_reset(mp3);
            }
            c->used = true;
            c->type = type;
            c->clock = type == GROUP_CLOCK;
            c->block = HEAP_BASE + i * SLOT_BLOCK;
            c->clock_of = -1;
            c->speed4 = 4;
            c->last_ns = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
            memset(dsp(m, c->block, SLOT_BLOCK), 0, SLOT_BLOCK);
            return i;
        }
    }
    return -1;
}

static Slot *slot_get(DM642Media *m, uint32_t ctx, uint16_t type)
{
    if (ctx == 0 || ctx >= NR_SLOTS || !m->slot[ctx].used ||
        m->slot[ctx].type != type) {
        return NULL;
    }
    return &m->slot[ctx];
}

static uint32_t cfg_size(Slot *c)
{
    switch (c->type) {
    case GROUP_CLOCK:
        return CLOCK_SIZE;
    case GROUP_PCM:
        return PCM_CFG_SIZE;
    case GROUP_AAC:
    case GROUP_WMA:
        return AAC_CFG_SIZE;
    case GROUP_H264:
    case GROUP_H264B:
        return H264_CFG_SIZE;
    }
    return CFG_SIZE;
}

static bool is_media_group(uint16_t group)
{
    switch (group) {
    case 0x0100: case 0x0200: case 0x0400: case 0x0500: case 0x0600:
    case 0x0900: case 0x0a00: case 0x0b00: case 0x0e00: case 0x0f00:
    case 0x1000: case 0x1100: case 0x1200: case 0x1300: case 0x1500:
    case 0x1600:
        return true;
    }
    return false;
}

static DM642Disposition clock_command(DM642Media *m, Slot *k, uint8_t sub,
                                      uint8_t *msg)
{
    uint32_t a = ldl_le_p(msg + DM642_MSG_A);

    switch (sub) {
    case SUB_UNLOAD:
        k->used = false;
        break;
    case SUB_START:
        k->running = true;
        media_kick(m);
        break;
    case SUB_ABORT:
        k->running = false;
        for (int i = 1; i < NR_SLOTS; i++) {
            Slot *c = &m->slot[i];

            if (c->used && !c->clock && c->clock_of == k - m->slot) {
                c->draining = true;
            }
        }
        media_kick(m);
        break;
    case SUB_ATTACH:
        if (a > 0 && a < NR_SLOTS) {
            m->slot[a].clock_of = k - m->slot;
        }
        break;
    case SUB_DETACH:
        if (a > 0 && a < NR_SLOTS && m->slot[a].clock_of == k - m->slot) {
            m->slot[a].clock_of = -1;
        }
        break;
    case SUB_SPEED:
        k->speed4 = a;
        break;
    }
    return DM642_REPLY;
}

static DM642Disposition codec_command(DM642Media *m, Slot *c, uint8_t sub,
                                      uint8_t *msg)
{
    uint8_t *cfg;

    switch (sub) {
    case SUB_UNLOAD:
        c->used = false;
        g_free(c->sbc);
        c->sbc = NULL;
        mmi3g_aac_free(c->aac);
        c->aac = NULL;
        mmi3g_wma_free(c->wma);
        c->wma = NULL;
        mmi3g_h264_free(c->h264);
        c->h264 = NULL;
        break;
    case SUB_INIT:
        stl_le_p(msg + DM642_MSG_A, RING_SIZE);
        stl_le_p(msg + DM642_MSG_B, RING_SIZE);
        break;
    case SUB_RING:
        if (!c->ring.valid) {
            qemu_log_mask(LOG_GUEST_ERROR, "dm642: codec %d has no ring\n",
                          (int)(c - m->slot));
        }
        break;
    case SUB_START:
        c->started = true;
        c->draining = false;
        media_kick(m);
        break;
    case SUB_ABORT:
        c->draining = false;
        stream_reset(c);
        if (c->ring.valid) {
            dsp_st(m, c->ring.rd_at, dsp_ld(m, c->ring.wr_at));
        }
        break;
    case SUB_CONFIGURE:
        cfg = dsp(m, c->block, 64);
        qemu_log_mask(LOG_UNIMP, "dm642: codec %d cfg", (int)(c - m->slot));
        for (int i = 0; cfg && i < 64; i += 4) {
            qemu_log_mask(LOG_UNIMP, " %08x", ldl_le_p(cfg + i));
        }
        qemu_log_mask(LOG_UNIMP, "\n");
        if (cfg && c->type == GROUP_PCM) {
            c->pcm_rate = ldl_le_p(cfg + PCM_CFG_RATE);
        }
        if (cfg && c->type == GROUP_AAC) {
            if (!c->aac) {
                c->aac = mmi3g_aac_new();
            }
            mmi3g_aac_set_rate(c->aac, ldl_le_p(cfg + AAC_CFG_RATE));
        }
        if (cfg && c->type == GROUP_WMA) {
            wma_configure(c, cfg);
        }
        break;
    case SUB_END:
        c->end_pending = true;
        c->end_bytes = ldl_le_p(msg + DM642_MSG_A);
        memcpy(c->end_msg, msg, DM642_MSG_SIZE);
        media_kick(m);
        return DM642_DEFER;
    }
    return DM642_REPLY;
}

static DM642Disposition nvts_command(DM642Media *m, uint8_t sub, uint8_t *msg)
{
    uint32_t ch = ldl_le_p(msg + DM642_MSG_CTX) & 0x7fffffff;
    uint32_t index = ldl_le_p(msg + 0x18);
    Slot *c = ch && ch < NR_SLOTS && m->slot[ch].used && !m->slot[ch].clock ?
              &m->slot[ch] : NULL;

    if (sub != NVTS_RING_FROM_DSP && sub != NVTS_RING_TO_DSP &&
        sub != NVTS_RING_CLOSE) {
        return DM642_NOT_MEDIA;
    }
    qemu_log_mask(LOG_UNIMP, "dm642: nvts ring %02x ch %u index %u buf %08x"
                  " %08x %08x\n", sub, ch, index,
                  ldl_le_p(msg + 0xc), ldl_le_p(msg + 0x10),
                  ldl_le_p(msg + 0x14));
    if (!c) {
        qemu_log_mask(LOG_GUEST_ERROR, "dm642: nvts ring for unknown ch %u\n",
                      ch);
        return DM642_REPLY;
    }
    if (sub == NVTS_RING_CLOSE) {
        c->ring.valid = false;
        return DM642_REPLY;
    }
    c->ring = (Ring) {
        .valid = true, .buf = ldl_le_p(msg + 0xc), .size = RING_SIZE,
        .logged_s = UINT64_MAX,
        .rd_at = c->block + RD_AT, .wr_at = c->block + WR_AT,
    };
    dsp_st(m, c->ring.rd_at, 0);
    dsp_st(m, c->ring.wr_at, 0);
    stl_le_p(msg + DM642_MSG_CTX, index);
    stl_le_p(msg + DM642_MSG_A, c->ring.wr_at);
    stl_le_p(msg + DM642_MSG_B, c->ring.rd_at);
    return DM642_REPLY;
}

DM642Disposition dm642_media_command(DM642Media *m, uint8_t *msg)
{
    uint16_t id = lduw_le_p(msg + DM642_MSG_ID);
    uint16_t group = id & CMD_GROUP;
    uint8_t sub = id & CMD_SUB;
    uint32_t ctx = ldl_le_p(msg + DM642_MSG_CTX);
    Slot *c;
    int n;

    if (group == GROUP_NVTS) {
        return nvts_command(m, sub, msg);
    }
    if (!is_media_group(group)) {
        return DM642_NOT_MEDIA;
    }
    if (sub == SUB_LOAD) {
        n = slot_alloc(m, group);
        if (n < 0) {
            qemu_log_mask(LOG_GUEST_ERROR, "dm642: out of codec slots\n");
            return DM642_REPLY;
        }
        c = &m->slot[n];
        stl_le_p(msg + DM642_MSG_CTX, n);
        stl_le_p(msg + DM642_MSG_A, c->block);
        stl_le_p(msg + DM642_MSG_B, cfg_size(c));
        qemu_log_mask(LOG_UNIMP, "dm642: load %04x -> ctx %d block %08x\n",
                      group, n, c->block);
        return DM642_REPLY;
    }
    c = slot_get(m, ctx, group);
    if (!c) {
        qemu_log_mask(LOG_GUEST_ERROR, "dm642: %04x for unknown ctx %u\n",
                      id, ctx);
        return DM642_REPLY;
    }
    if (c->clock) {
        return clock_command(m, c, sub, msg);
    }
    return codec_command(m, c, sub, msg);
}

void dm642_media_reset(DM642Media *m)
{
    timer_del(m->tick);
    for (int i = 0; i < NR_SLOTS; i++) {
        g_free(m->slot[i].sbc);
        mmi3g_aac_free(m->slot[i].aac);
        mmi3g_wma_free(m->slot[i].wma);
        mmi3g_h264_free(m->slot[i].h264);
        g_free(m->slot[i].mp3);
    }
    memset(m->slot, 0, sizeof(m->slot));
}

DM642Media *dm642_media_new(const DM642MediaOps *ops)
{
    DM642Media *m = g_new0(DM642Media, 1);

    m->ops = *ops;
    m->tick = timer_new_ns(QEMU_CLOCK_VIRTUAL, media_tick, m);
    return m;
}
