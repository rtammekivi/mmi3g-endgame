/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/bswap.h"
#include "hw/core/irq.h"
#include "system/memory.h"
#include "chardev/char-fe.h"
#include "qapi/error.h"
#include "hw/sh4/mmi3g.h"

#define WINDOW 0x10000
#define HALF 0x8000
#define FAB_PAGE 1024
#define FACB_PAGE_CODE 9
#define FIFO_PAGES 2
#define NATIVE_RATE 44100

#define FAB_CTRL_RESET 0x04
#define FAB_DATA_REQUEST 0x01
#define FAB_UNDERRUN 0x20
#define FAB_CFG_RESIZE 0x08
#define FACB_CTRL_RUN 0x02
#define FACB_DATA 0x02
#define FACB_OVERRUN 0x04

#define BT_RATE 8000
#define BT_VOICE 1
#define BT_FIFO 8192
#define BT_IDLE_NS (20 * SCALE_MS)

static const uint8_t fab_rev[8] = { 0x42, 0, 0x03, 0, 0x07, 0x33, 0, 0 };
static const uint8_t facb_rev[8] = { 0x0a, 0, 0x01, 0, 0x07, 0x07, 0, 0 };

static const struct {
    const char *name;
    hwaddr base;
    uint8_t cfg;
} fab_ports[] = {
    { "ent3", 0x240000, 0x80 },
    { "navi", 0x180000, 0x40 },
    { "SDS", 0x160000, 0x40 },
    { "BT-Tr", 0x140000, 0x84 },
    { "NAD", 0x300000, 0x84 },
    { "tones1", 0x2a0000, 0x40 },
};

#define FACB_BASE 0x0e0000
#define FACB_CFG (0x80 | 0x700 | FACB_PAGE_CODE)

typedef struct MMI3GAudio MMI3GAudio;

typedef struct {
    MMI3GAudio *a;
    MemoryRegion mr;
    QEMUTimer *timer;
    const char *name;
    bool capture;
    hwaddr regs;
    uint16_t cfg, ctrl, ie, status, reg10, words;
    uint8_t rev_idx;
    unsigned page, rate, voices;
    uint8_t fifo[FIFO_PAGES * 4096];
    unsigned head, fill;
    bool running;
    FILE *wav;
    uint32_t wav_bytes;
    unsigned seq;
} AudioPort;

struct MMI3GAudio {
    AudioPort fab[ARRAY_SIZE(fab_ports)];
    AudioPort facb;
    qemu_irq fab_irq, facb_irq;
    char *dir;
    FILE *in;
    long in_data;
    void (*tdm)(void *, const char *, const uint8_t *, unsigned, unsigned,
                unsigned);
    void *tdm_opaque;
    CharFrontend bt;
    int16_t bt_up[BT_FIFO], bt_down[BT_FIFO];
    unsigned up_head, up_fill, down_head, down_fill;
    uint64_t bt_acc;
    QEMUTimer *bt_idle;
    int64_t bt_last;
};

static void bt_push(int16_t *q, unsigned *head, unsigned *fill, int16_t v)
{
    if (*fill == BT_FIFO) {
        *head = (*head + 1) % BT_FIFO;
        (*fill)--;
    }
    q[(*head + (*fill)++) % BT_FIFO] = v;
}

static int16_t bt_pop(int16_t *q, unsigned *head, unsigned *fill)
{
    int16_t v;

    if (!*fill) {
        return 0;
    }
    v = q[*head];
    *head = (*head + 1) % BT_FIFO;
    (*fill)--;
    return v;
}

static int bt_can_receive(void *opaque)
{
    return 2 * BT_FIFO;
}

static void bt_receive(void *opaque, const uint8_t *buf, int size)
{
    MMI3GAudio *a = opaque;

    for (int i = 0; i + 1 < size; i += 2) {
        bt_push(a->bt_down, &a->down_head, &a->down_fill, lduw_le_p(buf + i));
    }
}

static void bt_uplink(MMI3GAudio *a, const uint8_t *page, unsigned bytes,
                      unsigned voices)
{
    for (unsigned i = 0; i + 2 * voices <= bytes; i += 2 * voices) {
        bt_push(a->bt_up, &a->up_head, &a->up_fill, lduw_le_p(page + i));
    }
}

static void bt_clock(MMI3GAudio *a, uint8_t *page, unsigned frames,
                     unsigned voices, unsigned rate)
{
    g_autofree int16_t *in = g_new(int16_t, frames);
    g_autofree uint8_t *out = NULL;
    unsigned n;

    if (!qemu_chr_fe_backend_connected(&a->bt) || !frames ||
        voices <= BT_VOICE) {
        return;
    }
    a->bt_acc += (uint64_t)frames * BT_RATE;
    n = a->bt_acc / rate;
    a->bt_acc %= rate;
    for (unsigned f = 0; f < frames; f++) {
        in[f] = bt_pop(a->bt_up, &a->up_head, &a->up_fill);
    }
    if (n) {
        g_autofree int16_t *down = g_new(int16_t, n);

        out = g_malloc(2 * n);
        for (unsigned i = 0; i < n; i++) {
            stw_le_p(out + 2 * i, in[(uint64_t)i * frames / n]);
            down[i] = bt_pop(a->bt_down, &a->down_head, &a->down_fill);
        }
        qemu_chr_fe_write(&a->bt, out, 2 * n);
        a->bt_last = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
        for (unsigned f = 0; f < frames; f++) {
            stw_le_p(page + 2 * (f * voices + BT_VOICE),
                     down[(uint64_t)f * n / frames]);
        }
    }
}

static void bt_idle(void *opaque)
{
    MMI3GAudio *a = opaque;
    int64_t now = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
    uint8_t zero[2 * BT_RATE / (NANOSECONDS_PER_SECOND / BT_IDLE_NS)] = { 0 };

    if (now - a->bt_last > 2 * BT_IDLE_NS &&
        qemu_chr_fe_backend_connected(&a->bt)) {
        qemu_chr_fe_write(&a->bt, zero, sizeof(zero));
        a->down_fill = 0;
    }
    timer_mod(a->bt_idle, now + BT_IDLE_NS);
}

static void audio_update(MMI3GAudio *a)
{
    bool fab = false;

    for (int i = 0; i < ARRAY_SIZE(a->fab); i++) {
        fab |= (a->fab[i].status & a->fab[i].ie) != 0;
    }
    qemu_set_irq(a->fab_irq, fab);
    qemu_set_irq(a->facb_irq, (a->facb.status & a->facb.ie &
                               (FACB_DATA | FACB_OVERRUN)) != 0);
}

static unsigned port_rate(AudioPort *p)
{
    static const unsigned div[4] = { 1, 2, 3, 4 };

    return p->capture ? p->rate : p->rate / div[p->ctrl & 3];
}

static int64_t page_ns(AudioPort *p)
{
    return muldiv64(p->page, NANOSECONDS_PER_SECOND,
                    (uint64_t)port_rate(p) * p->voices * 2);
}

static void wav_header(AudioPort *p)
{
    uint8_t h[44];
    unsigned rate = port_rate(p);

    memcpy(h, "RIFF", 4);
    stl_le_p(h + 4, 36 + p->wav_bytes);
    memcpy(h + 8, "WAVEfmt ", 8);
    stl_le_p(h + 16, 16);
    stw_le_p(h + 20, 1);
    stw_le_p(h + 22, p->voices);
    stl_le_p(h + 24, rate);
    stl_le_p(h + 28, rate * p->voices * 2);
    stw_le_p(h + 32, p->voices * 2);
    stw_le_p(h + 34, 16);
    memcpy(h + 36, "data", 4);
    stl_le_p(h + 40, p->wav_bytes);
    fseek(p->wav, 0, SEEK_SET);
    fwrite(h, 1, sizeof(h), p->wav);
    fseek(p->wav, 0, SEEK_END);
}

static void wav_close(AudioPort *p)
{
    if (p->wav) {
        fclose(p->wav);
        p->wav = NULL;
    }
}

static void wav_open(AudioPort *p)
{
    g_autofree char *path = NULL;

    wav_close(p);
    if (!p->a->dir) {
        return;
    }
    path = g_strdup_printf("%s/%s-%03u.wav", p->a->dir, p->name, p->seq++);
    p->wav = fopen(path, "wb");
    if (!p->wav) {
        qemu_log_mask(LOG_UNIMP, "audio: cannot create %s\n", path);
        return;
    }
    p->wav_bytes = 0;
    wav_header(p);
}

static void wav_write(AudioPort *p, const uint8_t *b, unsigned n)
{
    if (p->wav) {
        fwrite(b, 1, n, p->wav);
        p->wav_bytes += n;
        wav_header(p);
        fflush(p->wav);
    }
}

static void fifo_push(AudioPort *p, const uint8_t *b, unsigned n)
{
    unsigned size = FIFO_PAGES * p->page;

    for (unsigned i = 0; i < n && p->fill < size; i++) {
        p->fifo[(p->head + p->fill++) % size] = b[i];
    }
}

static void fifo_pop(AudioPort *p, uint8_t *b, unsigned n)
{
    unsigned size = FIFO_PAGES * p->page;

    for (unsigned i = 0; i < n; i++) {
        if (p->fill) {
            b[i] = p->fifo[p->head];
            p->head = (p->head + 1) % size;
            p->fill--;
        } else {
            b[i] = 0;
        }
    }
}

static void port_stop(AudioPort *p)
{
    if (p->running) {
        qemu_log_mask(LOG_UNIMP, "audio: %s stopped, %u bytes\n", p->name,
                      p->wav_bytes);
    }
    p->running = false;
    p->head = p->fill = 0;
    timer_del(p->timer);
    wav_close(p);
}

static void fab_period(AudioPort *p)
{
    uint8_t page[4096];

    if (p->fill < p->page) {
        p->status |= FAB_UNDERRUN;
        qemu_log_mask(LOG_UNIMP, "audio: %s underrun\n", p->name);
        p->running = false;
        audio_update(p->a);
        return;
    }
    fifo_pop(p, page, p->page);
    if (!strcmp(p->name, "BT-Tr")) {
        bt_uplink(p->a, page, p->page, p->voices);
    }
    wav_write(p, page, p->page);
    if (p->a->tdm) {
        p->a->tdm(p->a->tdm_opaque, p->name, page, p->page, p->voices,
                  port_rate(p));
    }
    p->status |= FAB_DATA_REQUEST;
    timer_mod(p->timer, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + page_ns(p));
    audio_update(p->a);
}

static void facb_period(AudioPort *p)
{
    uint8_t page[4096] = { 0 };
    MMI3GAudio *a = p->a;

    if (a->in) {
        size_t got = 0;

        for (int i = 0; got < p->page && i < 2; i++) {
            got += fread(page + got, 1, p->page - got, a->in);
            if (got < p->page) {
                fseek(a->in, a->in_data, SEEK_SET);
            }
        }
    }
    bt_clock(a, page, p->page / 2 / p->voices, p->voices, port_rate(p));
    if (p->fill + p->page > FIFO_PAGES * p->page) {
        p->status |= FACB_OVERRUN;
    } else {
        fifo_push(p, page, p->page);
        wav_write(p, page, p->page);
        p->status |= FACB_DATA;
    }
    timer_mod(p->timer, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + page_ns(p));
    audio_update(a);
}

static void port_timer(void *opaque)
{
    AudioPort *p = opaque;

    if (p->capture) {
        facb_period(p);
    } else {
        fab_period(p);
    }
}

static void port_start(AudioPort *p)
{
    p->running = true;
    wav_open(p);
    qemu_log_mask(LOG_UNIMP, "audio: %s started, %u Hz, %u ch, %" PRId64
                  " ns per %u-byte page\n", p->name, port_rate(p), p->voices,
                  page_ns(p), p->page);
    if (p->capture) {
        timer_mod(p->timer, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) +
                  page_ns(p));
    } else {
        fab_period(p);
    }
}

static unsigned port_reg(AudioPort *p, hwaddr addr)
{
    switch (addr) {
    case 0x00:
        return p->ctrl;
    case 0x08:
        return p->cfg;
    case 0x0c:
        return p->capture ? 0 : FAB_PAGE / 64;
    case 0x10:
        return p->capture ? p->ie : p->reg10;
    case 0x14:
        return p->capture ? p->status : 0;
    case 0x18:
        return p->capture ? 0 : p->status;
    case 0x1c:
        return p->capture ? 0 : p->ie;
    case 0x20:
        return (p->capture ? facb_rev : fab_rev)[p->rev_idx & 7];
    case 0x24:
        return p->words;
    }
    qemu_log_mask(LOG_UNIMP, "audio: %s read reg 0x%02" HWADDR_PRIx "\n",
                  p->name, addr);
    return 0;
}

static void fab_reg_write(AudioPort *p, hwaddr addr, unsigned val)
{
    switch (addr) {
    case 0x00:
        p->ctrl = val;
        if (val & FAB_CTRL_RESET) {
            port_stop(p);
        }
        break;
    case 0x10:
        p->reg10 = val;
        break;
    case 0x18:
        p->status &= ~val;
        break;
    case 0x1c:
        p->ie = val;
        break;
    case 0x20:
        p->rev_idx = val;
        break;
    case 0x24:
        p->words = val;
        if ((p->cfg & FAB_CFG_RESIZE) && val && val <= 1024) {
            p->page = val * 4;
        }
        break;
    default:
        qemu_log_mask(LOG_UNIMP, "audio: %s write reg 0x%02" HWADDR_PRIx
                      " = 0x%x\n", p->name, addr, val);
    }
    audio_update(p->a);
}

static void facb_reg_write(AudioPort *p, hwaddr addr, unsigned val)
{
    switch (addr) {
    case 0x00:
        p->ctrl = val;
        if ((val & FACB_CTRL_RUN) && !p->running) {
            port_start(p);
        } else if (!(val & FACB_CTRL_RUN) && p->running) {
            port_stop(p);
        }
        break;
    case 0x10:
        p->ie = val;
        break;
    case 0x14:
        p->status &= ~val;
        break;
    case 0x20:
        p->rev_idx = val;
        break;
    default:
        qemu_log_mask(LOG_UNIMP, "audio: %s write reg 0x%02" HWADDR_PRIx
                      " = 0x%x\n", p->name, addr, val);
    }
    audio_update(p->a);
}

static uint64_t port_read(void *opaque, hwaddr addr, unsigned size)
{
    AudioPort *p = opaque;
    uint8_t b[8];

    if ((addr & HALF) == p->regs) {
        return port_reg(p, addr & (HALF - 1));
    }
    if (!p->capture) {
        return 0;
    }
    fifo_pop(p, b, size);
    if (!p->fill) {
        p->status &= ~FACB_DATA;
        audio_update(p->a);
    } else if (p->fill % p->page == 0) {
        p->status |= FACB_DATA;
        audio_update(p->a);
    }
    return ldn_le_p(b, size);
}

static void port_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    AudioPort *p = opaque;
    uint8_t b[8];

    if ((addr & HALF) == p->regs) {
        if (p->capture) {
            facb_reg_write(p, addr & (HALF - 1), val);
        } else {
            fab_reg_write(p, addr & (HALF - 1), val);
        }
        return;
    }
    if (p->capture) {
        return;
    }
    stn_le_p(b, size, val);
    fifo_push(p, b, size);
    if (!p->running && p->fill >= p->page) {
        port_start(p);
    }
}

static const MemoryRegionOps port_ops = {
    .read = port_read,
    .write = port_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static void port_init(MMI3GAudio *a, AudioPort *p, Object *owner,
                      MemoryRegion *bar, hwaddr base)
{
    unsigned code = p->capture ? (p->cfg >> 6) & 3 : (p->cfg >> 1) & 3;

    p->a = a;
    p->timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, port_timer, p);
    p->regs = p->capture ? 0 : HALF;
    p->voices = p->capture ? ((p->cfg >> 8) & 7) + 1 : p->cfg & 0x80 ? 2 : 1;
    p->rate = NATIVE_RATE >> code;
    memory_region_init_io(&p->mr, owner, &port_ops, p, "fpga-audio", WINDOW);
    memory_region_add_subregion(bar, base, &p->mr);
}

MMI3GAudio *mmi3g_audio_init(Object *owner, MemoryRegion *bar,
                             qemu_irq fab_irq, qemu_irq facb_irq,
                             const char *dir, const char *in)
{
    MMI3GAudio *a = g_new0(MMI3GAudio, 1);
    uint8_t h[12];

    a->fab_irq = fab_irq;
    a->facb_irq = facb_irq;
    a->dir = g_strdup(dir);
    for (int i = 0; i < ARRAY_SIZE(fab_ports); i++) {
        AudioPort *p = &a->fab[i];

        p->name = fab_ports[i].name;
        p->cfg = fab_ports[i].cfg | FAB_CFG_RESIZE;
        p->page = FAB_PAGE;
        port_init(a, p, owner, bar, fab_ports[i].base);
    }
    a->facb.name = "MicINRefBTNad";
    a->facb.capture = true;
    a->facb.cfg = FACB_CFG;
    a->facb.page = 1u << (FACB_PAGE_CODE + 1);
    port_init(a, &a->facb, owner, bar, FACB_BASE);
    if (in) {
        a->in = fopen(in, "rb");
        if (a->in && fread(h, 1, sizeof(h), a->in) == sizeof(h) &&
            !memcmp(h, "RIFF", 4)) {
            a->in_data = 44;
        }
        if (a->in) {
            fseek(a->in, a->in_data, SEEK_SET);
        }
    }
    if (qemu_chr_find("btpcm")) {
        qemu_chr_fe_init(&a->bt, qemu_chr_find("btpcm"), &error_fatal);
        qemu_chr_fe_set_handlers(&a->bt, bt_can_receive, bt_receive, NULL,
                                 NULL, a, NULL, true);
        a->bt_idle = timer_new_ns(QEMU_CLOCK_VIRTUAL, bt_idle, a);
        timer_mod(a->bt_idle, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) +
                  BT_IDLE_NS);
    }
    return a;
}

void mmi3g_audio_set_tdm(MMI3GAudio *a,
                         void (*fn)(void *, const char *, const uint8_t *,
                                    unsigned, unsigned, unsigned),
                         void *opaque)
{
    a->tdm = fn;
    a->tdm_opaque = opaque;
}

void mmi3g_audio_reset(MMI3GAudio *a)
{
    for (int i = 0; i <= ARRAY_SIZE(a->fab); i++) {
        AudioPort *p = i < ARRAY_SIZE(a->fab) ? &a->fab[i] : &a->facb;

        port_stop(p);
        p->ctrl = p->ie = p->status = 0;
    }
    audio_update(a);
}
