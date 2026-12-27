/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/bswap.h"
#include "qemu/timer.h"
#include "hw/core/irq.h"
#include "chardev/char-fe.h"
#include "hw/sh4/mmi3g.h"
#include "mmi3g_most.h"

#define IPC_VERSION 0x10
#define INT_TX 0x80
#define INT_RX 0x20
#define FRAME_MAX 260
#define ALIVE_MS 200
#define CHANNELS 10
#define CH_ONOFF 2
#define CH_MOST 3
#define CH_MOSTMSG 4
#define CH_PRESCTRL 9
#define PRES_REQ 22
#define PRES_DOMAIN_MI 2
#define MI_NO_BASE 0x14
#define CH_SENSORS 5
#define CH_VEHICLE 0xf5
#define CH_SWDL_CONTROL 0xf6
#define CH_CLOCK 0xf0
#define MOST_NODE 0x0100
#define MOST_TEL_MAX 0xf0
#define FB_IOC 0xfb
#define FKT_RPC 0xd08
#define FKT_TX_STATUS 0xffff
#define OP_SET 0x0
#define OP_GET 0x1
#define OP_STATUS 0xc
#define TX_OK 0x10
#define RPC_WRITE 0x100
#define RPC_DATASET 0x31
#define RPC_IDS 0x80
#define DATASETS 0x40
#define VALUE_MAX 0x80

static const uint8_t ident[8] = { 'V', 0x02, 0x00, 0x00, 0x20, 0x08, 0x04, 0x18 };

static const uint8_t onoff_status[20] = {
    [0] = 0x22,
    [2] = 4,
    [0x0d] = 0xd1,
    [0x11] = 0x10,
};

static const uint8_t most_net_ready[] = { 0x01, 0x00, 0x18 };
static const uint8_t most_ioc_fblocks[] = { 0x00, 0x00, FB_IOC, 0x01 };

static const uint8_t rpc_default_len[RPC_IDS] = {
    [0x21] = 2,
    [0x30] = 4,
    [0x3b] = 2,
};

static const uint8_t rpc_default_val[RPC_IDS] = {
    [0x2f] = 1,
};

typedef struct {
    uint8_t len;
    uint8_t data[FRAME_MAX];
} Frame;

typedef struct {
    bool valid;
    uint8_t len;
    uint8_t data[VALUE_MAX];
} Value;

typedef MMI3GMostTel Telegram;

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

    uint8_t most_cnt;
    MMI3GMostRing *ring;
    MMI3GMostSync *sync;
    Value rpc[RPC_IDS];
    Value dataset[DATASETS];
    MMI3GIOCVehicle *vehicle;
    MMI3GIOCSwdl *swdl;
    uint16_t variant;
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

void mmi3g_ioc_queue(MMI3GIOC *s, uint8_t ch, const uint8_t *p, unsigned n)
{
    ioc_queue(s, ch, p, n);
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

static void most_send(MMI3GIOC *s, const Telegram *t)
{
    uint8_t f[FRAME_MAX];
    unsigned n = 9 + t->len;

    if (t->len > MOST_TEL_MAX) {
        qemu_log_mask(LOG_UNIMP, "ioc: MOST telegram of %u bytes\n", t->len);
        return;
    }
    f[0] = s->most_cnt++;
    f[1] = 1;
    f[2] = n;
    f[3] = t->addr >> 8;
    f[4] = t->addr;
    f[5] = t->fblock;
    f[6] = t->inst;
    f[7] = t->fkt >> 8;
    f[8] = t->fkt;
    f[9] = t->op;
    f[10] = t->len >> 8;
    f[11] = t->len;
    memcpy(f + 12, t->data, t->len);
    f[3 + n] = 0xfa;
    f[4 + n] = 0xde;
    ioc_queue(s, CH_MOSTMSG, f, n + 5);
}

void mmi3g_ioc_most_send(MMI3GIOC *s, const MMI3GMostTel *t)
{
    most_send(s, t);
}

void mmi3g_ioc_most_event(MMI3GIOC *s, const uint8_t *p, unsigned n)
{
    ioc_queue(s, CH_MOST, p, n);
}

static void most_status(MMI3GIOC *s, const Telegram *req, const uint8_t *data,
                        unsigned len)
{
    Telegram t = *req;

    t.addr = MOST_NODE;
    t.op = OP_STATUS;
    t.data = data;
    t.len = len;
    most_send(s, &t);
}

static uint16_t most_crc(const uint8_t *p, unsigned n)
{
    uint16_t crc = 0xffff;

    while (n--) {
        crc ^= *p++ << 8;
        for (int i = 0; i < 8; i++) {
            crc = crc & 0x8000 ? crc << 1 ^ 0x1021 : crc << 1;
        }
    }
    return crc;
}

static void value_set(Value *v, const uint8_t *p, unsigned n)
{
    v->valid = true;
    v->len = MIN(n, VALUE_MAX);
    memcpy(v->data, p, v->len);
}

static void rpc_read_dataset(MMI3GIOC *s, const Telegram *t, uint8_t *r,
                             unsigned *n)
{
    const uint8_t *q = t->data + 2;
    unsigned len, data;
    Value *v;

    if (t->len < 7 || q[0] >= DATASETS || q[4] < 2) {
        return;
    }
    len = MIN(q[4], VALUE_MAX - 8);
    data = len - 2;
    v = &s->dataset[q[0]];
    memcpy(r + *n, q, 5);
    *n += 5;
    memset(r + *n, 0, data);
    if (v->valid) {
        memcpy(r + *n, v->data, MIN(v->len, data));
    } else {
        mmi3g_car_dataset(q[0], r + *n, data);
    }
    stw_be_p(r + *n + data, most_crc(r + *n, data));
    *n += len;
}

static void rpc_read(MMI3GIOC *s, const Telegram *t, unsigned id, uint8_t *r,
                     unsigned *n)
{
    Value *v = &s->rpc[id];
    unsigned len;

    if (id == RPC_DATASET) {
        rpc_read_dataset(s, t, r, n);
    } else if (v->valid) {
        memcpy(r + *n, v->data, v->len);
        *n += v->len;
    } else if ((len = mmi3g_car_coding(id, r + *n))) {
        *n += len;
    } else {
        len = rpc_default_len[id] ? rpc_default_len[id] : 1;
        memset(r + *n, 0, len);
        r[*n] = rpc_default_val[id];
        *n += len;
    }
}

static void rpc_write(MMI3GIOC *s, const Telegram *t, unsigned id, uint8_t *r,
                      unsigned *n)
{
    const uint8_t *q = t->data + 2;
    unsigned len = t->len - 2;

    if (id == RPC_DATASET) {
        if (len >= 7 && q[0] < DATASETS) {
            value_set(&s->dataset[q[0]], q + 5, len - 7);
        }
    } else {
        value_set(&s->rpc[id], q, len);
    }
    memcpy(r + *n, q, len);
    *n += len;
}

static void most_rpc(MMI3GIOC *s, const Telegram *t)
{
    uint8_t r[VALUE_MAX + 2];
    unsigned word, id, n = 2;

    if (t->len < 2 || t->len > VALUE_MAX) {
        return;
    }
    word = lduw_be_p(t->data);
    id = word & 0xff;
    if (id >= RPC_IDS) {
        return;
    }
    stw_be_p(r, word);
    if (t->op == OP_GET && !(word & RPC_WRITE)) {
        rpc_read(s, t, id, r, &n);
    } else if (t->op == OP_SET && (word & RPC_WRITE)) {
        rpc_write(s, t, id, r, &n);
    } else {
        return;
    }
    most_status(s, t, r, n);
}

static void most_telegram(MMI3GIOC *s, const Telegram *t)
{
    uint8_t st[4] = { TX_OK, (t->fkt >> 8) & 0x0f, t->fkt, t->op };
    Telegram ack = *t;

    ack.fkt = FKT_TX_STATUS;
    ack.op = OP_STATUS;
    ack.data = st;
    ack.len = sizeof(st);
    if (t->fblock != FB_IOC) {
        most_send(s, &ack);
    }
    mmi3g_most_sync_telegram(s->sync, t);
    mmi3g_most_ring_telegram(s->ring, t);
    if (t->fblock == FB_IOC && t->fkt == FKT_RPC) {
        most_rpc(s, t);
    } else if (t->fblock == FB_IOC) {
        uint8_t r[VALUE_MAX];
        Telegram reply = *t;
        unsigned n;

        if (mmi3g_ioc_swdl_fblock(s->swdl, t->fkt, t->op, r, &n) ||
            mmi3g_ioc_vehicle_fblock(s->vehicle, &reply.fkt, t->op, t->data,
                                     t->len, r, &n)) {
            most_status(s, &reply, r, n);
        }
    }
}

static void most_messages(MMI3GIOC *s, const uint8_t *p, unsigned n)
{
    unsigned count, i = 2;

    if (n < 2) {
        return;
    }
    count = p[1] & 0x7f;
    while (count-- && i + 1 < n) {
        unsigned len = p[i];
        const uint8_t *m = p + i + 1;
        Telegram t;

        if (len < 9 || i + 3 + len > n) {
            break;
        }
        t.addr = lduw_be_p(m);
        t.fblock = m[2];
        t.inst = m[3];
        t.fkt = lduw_be_p(m + 4);
        t.op = m[6];
        t.len = MIN(lduw_be_p(m + 7), len - 9);
        t.data = m + 9;
        most_telegram(s, &t);
        i += len + 3;
    }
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
            mmi3g_most_ring_net_on(s->ring);
            ioc_queue(s, CH_MOST, most_ioc_fblocks, sizeof(most_ioc_fblocks));
        }
        if (ch == CH_SENSORS) {
            mmi3g_ioc_vehicle_open(s->vehicle, p[i + 1] != 0);
        }
        mmi3g_ioc_swdl_open(s->swdl, ch, p[i + 1]);
        s->clients[ch] = p[i + 1];
    }
}

static void ioc_presctrl(MMI3GIOC *s, const uint8_t *p, unsigned n)
{
    uint8_t r[8] = { p[0], 0, p[2], p[3] };

    if (n < PRES_REQ) {
        return;
    }
    if (p[0] == PRES_DOMAIN_MI) {
        r[4] = MI_NO_BASE;
    } else if (!mmi3g_ioc_swdl_presctrl(s->swdl, p, r)) {
        memcpy(r + 4, p + 4, 4);
    }
    ioc_queue(s, CH_PRESCTRL, r, sizeof(r));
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
        uint8_t st[sizeof(onoff_status)];

        memcpy(st, onoff_status, sizeof(st));
        st[0x0e] = s->variant % 10;
        st[2] = mmi3g_ioc_vehicle_terminal(s->vehicle);
        mmi3g_ioc_swdl_onoff(s->swdl, s->tx + 2, n, st);
        ioc_queue(s, CH_ONOFF, st, sizeof(st));
    } else if (ch == CH_MOST) {
        mmi3g_most_sync_nal(s->sync, s->tx + 2, n);
    } else if (ch == CH_MOSTMSG) {
        most_messages(s, s->tx + 2, n);
    } else if (ch == CH_PRESCTRL) {
        ioc_presctrl(s, s->tx + 2, n);
    } else {
        mmi3g_ioc_swdl_rx(s->swdl, ch, s->tx + 2, n);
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

        if (s->in[0] == CH_VEHICLE) {
            mmi3g_ioc_vehicle_control(s->vehicle, s->in + 2, s->in[1]);
        } else if (s->in[0] == CH_SWDL_CONTROL) {
            mmi3g_ioc_swdl_control(s->swdl, s->in + 2, s->in[1]);
        } else if (s->in[0] == CH_CLOCK) {
            uint8_t r[10] = { CH_CLOCK, 8 };

            stq_le_p(r + 2, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL));
            qemu_chr_fe_write_all(s->chr, r, sizeof(r));
        } else if (s->in[0] < CHANNELS && s->clients[s->in[0]]) {
            mmi3g_ioc_send(s, s->in[0], s->in + 2, s->in[1]);
        }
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
    s->most_cnt = 0;
    mmi3g_most_ring_reset(s->ring);
    mmi3g_most_sync_reset(s->sync);
    timer_del(s->tx_timer);
    timer_del(s->alive_timer);
    mmi3g_ioc_vehicle_reset(s->vehicle);
    mmi3g_ioc_swdl_reset(s->swdl);
    ioc_update(s);
}

MMI3GMostSync *mmi3g_ioc_most_sync(MMI3GIOC *s)
{
    return s->sync;
}

MMI3GMostRing *mmi3g_ioc_most_ring(MMI3GIOC *s)
{
    return s->ring;
}

void mmi3g_ioc_set_ami(MMI3GIOC *s, uint8_t code)
{
    mmi3g_ioc_vehicle_set_ami(s->vehicle, code);
}

uint8_t mmi3g_ioc_ami(MMI3GIOC *s)
{
    return mmi3g_ioc_vehicle_ami(s->vehicle);
}

uint16_t mmi3g_ioc_variant(MMI3GIOC *s)
{
    return s->variant;
}

MMI3GIOC *mmi3g_ioc_init(Object *owner, MemoryRegion *bar, hwaddr base,
                         qemu_irq irq, CharFrontend *chr, uint16_t variant)
{
    MMI3GIOC *s = g_new0(MMI3GIOC, 1);

    s->irq = irq;
    s->variant = variant;
    s->chr = chr;
    g_queue_init(&s->rxq);
    s->vehicle = mmi3g_ioc_vehicle_new(s);
    s->swdl = mmi3g_ioc_swdl_new(s);
    s->ring = mmi3g_most_ring_new(s);
    s->sync = mmi3g_most_sync_new(s);
    mmi3g_most_sync_attach(s->sync, s->ring);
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
