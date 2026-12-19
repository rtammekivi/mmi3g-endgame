/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "hw/core/irq.h"
#include "chardev/char-fe.h"
#include "hw/sh4/mmi3g.h"

#define IPC_VERSION 0x10
#define INT_TX 0x80
#define INT_RX 0x20
#define FRAME_MAX 260
#define ALIVE_MS 200
#define CHANNELS 10
#define CH_ONOFF 2
#define CH_MOST 3

static const uint8_t ident[8] = { 'V', 0x02, 0x00, 0x00, 0x20, 0x08, 0x04, 0x18 };

static const uint8_t onoff_status[20] = {
    [0] = 0x22,
    [2] = 4,
    [0x11] = 0x10,
};

static const uint8_t most_net_ready[] = { 0x01, 0x00, 0x18 };
static const uint8_t most_net_on[] = { 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x0f };

typedef struct {
    uint8_t len;
    uint8_t data[FRAME_MAX];
} Frame;

struct MMI3GIOC {
    MemoryRegion mr;
    qemu_irq irq;
    CharFrontend *chr;
    QEMUTimer *tx_timer, *alive_timer;

    uint32_t idx, status, ien;
    uint8_t tx[FRAME_MAX];
    unsigned tx_len;
    GQueue rxq;
    Frame *cur;
    unsigned rd;
    uint8_t seq;
    bool pending_flow;
    uint8_t clients[CHANNELS];

    uint8_t in[FRAME_MAX + 2];
    unsigned in_len;
};

static void ioc_update(MMI3GIOC *s)
{
    qemu_set_irq(s->irq, (s->status & s->ien) != 0);
}

static void ioc_next(MMI3GIOC *s)
{
    if (!s->cur && !g_queue_is_empty(&s->rxq)) {
        s->cur = g_queue_pop_head(&s->rxq);
        s->rd = 0;
        s->status |= INT_RX;
    }
    ioc_update(s);
}

static void ioc_queue(MMI3GIOC *s, uint8_t ch, const uint8_t *p, unsigned n)
{
    Frame *f = g_new0(Frame, 1);

    if (ch >= 2) {
        s->seq ^= 0x80;
        ch |= s->seq;
    }
    f->len = n;
    f->data[0] = n;
    f->data[1] = ch;
    memcpy(f->data + 2, p, n);
    g_queue_push_tail(&s->rxq, f);
    ioc_next(s);
}

static void ioc_log(const char *dir, unsigned ch, const uint8_t *p, unsigned n)
{
    g_autoptr(GString) hex = g_string_new(NULL);

    for (unsigned i = 0; i < n; i++) {
        g_string_append_printf(hex, " %02x", p[i]);
    }
    qemu_log_mask(LOG_UNIMP, "ioc: %s ch%u len %u:%s\n", dir, ch, n, hex->str);
}

void mmi3g_ioc_send(MMI3GIOC *s, uint8_t ch, const uint8_t *p, unsigned n)
{
    ioc_log("rx", ch, p, n);
    ioc_queue(s, ch, p, n);
}

static void ioc_flow(MMI3GIOC *s)
{
    uint8_t f[2 + 4 * CHANNELS] = { IPC_VERSION, CHANNELS };

    for (int ch = 0; ch < CHANNELS; ch++) {
        f[2 + 4 * ch] = ch;
        f[3 + 4 * ch] = 1;
        f[4 + 4 * ch] = 1;
    }
    ioc_queue(s, 0, f, sizeof(f));
}

static void ioc_clients(MMI3GIOC *s, const uint8_t *p, unsigned n)
{
    for (unsigned i = 2; i + 2 < n && i < 2 + 4u * p[1]; i += 4) {
        unsigned ch = p[i];

        if (ch >= CHANNELS) {
            continue;
        }
        if (ch == CH_MOST && !s->clients[ch] && p[i + 1]) {
            ioc_queue(s, CH_MOST, most_net_ready, sizeof(most_net_ready));
            ioc_queue(s, CH_MOST, most_net_on, sizeof(most_net_on));
        }
        s->clients[ch] = p[i + 1];
    }
}

static void ioc_tx_done(void *opaque)
{
    MMI3GIOC *s = opaque;

    s->status |= INT_TX;
    if (s->pending_flow) {
        s->pending_flow = false;
        ioc_flow(s);
    }
    ioc_update(s);
}

static void ioc_alive(void *opaque)
{
    MMI3GIOC *s = opaque;
    static const uint8_t alive[] = { 0, 0 };

    ioc_queue(s, 1, alive, sizeof(alive));
    timer_mod(s->alive_timer,
              qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + ALIVE_MS);
}

static void ioc_transmit(MMI3GIOC *s)
{
    unsigned n = s->tx[0], ch = s->tx[1] & 0x3f;

    if (s->tx_len < n + 2) {
        qemu_log_mask(LOG_GUEST_ERROR, "ioc: short frame %u < %u\n",
                      s->tx_len, n + 2);
        n = s->tx_len >= 2 ? s->tx_len - 2 : 0;
    }
    ioc_log("tx", ch, s->tx + 2, n);
    if (ch == 0) {
        ioc_clients(s, s->tx + 2, n);
        s->pending_flow = true;
    } else if (ch == CH_ONOFF) {
        ioc_queue(s, CH_ONOFF, onoff_status, sizeof(onoff_status));
    }
    if (ch >= 2) {
        if (qemu_chr_fe_backend_connected(s->chr)) {
            uint8_t hdr[2] = { ch, n };

            qemu_chr_fe_write_all(s->chr, hdr, 2);
            qemu_chr_fe_write_all(s->chr, s->tx + 2, n);
        }
    }
    s->tx_len = 0;
    timer_mod(s->tx_timer, qemu_clock_get_us(QEMU_CLOCK_VIRTUAL) + 200);
}

static uint64_t ioc_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GIOC *s = opaque;
    uint32_t v = 0;

    switch (addr) {
    case 0x40:
        if (s->cur) {
            for (int i = 0; i < 4; i++, s->rd++) {
                if (s->rd < s->cur->len + 2u) {
                    v |= s->cur->data[s->rd] << (8 * i);
                }
            }
        }
        return v;
    case 0x48:
        return s->status;
    case 0x4c:
        return s->ien;
    case 0x50:
        return s->idx < sizeof(ident) ? ident[s->idx] : 0;
    case 0x34:
    case 0x38:
    case 0x3c:
        return 0;
    }
    qemu_log_mask(LOG_UNIMP, "ioc: read 0x%02" HWADDR_PRIx "\n", addr);
    return 0;
}

static void ioc_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GIOC *s = opaque;

    switch (addr) {
    case 0x40:
        for (int i = 0; i < 4 && s->tx_len < FRAME_MAX; i++) {
            s->tx[s->tx_len++] = val >> (8 * i);
        }
        return;
    case 0x44:
        if (val & INT_RX) {
            s->status &= ~INT_RX;
        }
        if (val & INT_TX) {
            s->status &= ~INT_TX;
        }
        if (val & 0x01 && s->cur) {
            s->rd = 0;
        }
        if (val & 0x02) {
            s->tx_len = 0;
        }
        if (val & 0x10) {
            ioc_transmit(s);
        }
        if (val & 0x40) {
            g_free(s->cur);
            s->cur = NULL;
            ioc_next(s);
        }
        ioc_update(s);
        return;
    case 0x4c:
        if ((val & INT_RX) && !(s->ien & INT_RX) &&
            !timer_pending(s->alive_timer)) {
            ioc_flow(s);
            ioc_alive(s);
        }
        s->ien = val;
        ioc_update(s);
        return;
    case 0x50:
        s->idx = val;
        return;
    }
    qemu_log_mask(LOG_UNIMP, "ioc: write 0x%02" HWADDR_PRIx " = 0x%" PRIx64
                  "\n", addr, val);
}

static const MemoryRegionOps ioc_ops = {
    .read = ioc_read,
    .write = ioc_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

static int ioc_can_receive(void *opaque)
{
    MMI3GIOC *s = opaque;

    return sizeof(s->in) - s->in_len;
}

static void ioc_receive(void *opaque, const uint8_t *buf, int size)
{
    MMI3GIOC *s = opaque;

    memcpy(s->in + s->in_len, buf, size);
    s->in_len += size;
    while (s->in_len >= 2 && s->in_len >= 2u + s->in[1]) {
        unsigned n = 2 + s->in[1];

        mmi3g_ioc_send(s, s->in[0], s->in + 2, s->in[1]);
        memmove(s->in, s->in + n, s->in_len - n);
        s->in_len -= n;
    }
}

void mmi3g_ioc_reset(MMI3GIOC *s)
{
    Frame *f;

    while ((f = g_queue_pop_head(&s->rxq))) {
        g_free(f);
    }
    g_free(s->cur);
    s->cur = NULL;
    s->status = s->ien = s->idx = 0;
    s->tx_len = s->in_len = 0;
    s->seq = 0;
    s->pending_flow = false;
    memset(s->clients, 0, sizeof(s->clients));
    timer_del(s->tx_timer);
    timer_del(s->alive_timer);
    ioc_update(s);
}

MMI3GIOC *mmi3g_ioc_init(Object *owner, MemoryRegion *bar, hwaddr base,
                         qemu_irq irq, CharFrontend *chr)
{
    MMI3GIOC *s = g_new0(MMI3GIOC, 1);

    s->irq = irq;
    s->chr = chr;
    g_queue_init(&s->rxq);
    s->tx_timer = timer_new_us(QEMU_CLOCK_VIRTUAL, ioc_tx_done, s);
    s->alive_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, ioc_alive, s);
    memory_region_init_io(&s->mr, owner, &ioc_ops, s, "fpga-ipc", 0x100);
    memory_region_add_subregion(bar, base, &s->mr);
    if (qemu_chr_fe_backend_connected(chr)) {
        qemu_chr_fe_set_handlers(chr, ioc_can_receive, ioc_receive, NULL,
                                 NULL, s, NULL, true);
    }
    return s;
}
