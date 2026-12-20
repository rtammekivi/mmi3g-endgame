/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "hw/core/irq.h"
#include "chardev/char-fe.h"
#include "hw/sh4/mmi3g.h"

#define NR_MODS 4
#define MOD_WORDS 0x100
#define MSG_MAX (MOD_WORDS * 4)
#define TAG_END 0x10000
#define TAG_START 0x40000
#define HOST_RESET 0xff

static const uint8_t ident[8] = { 0x57, 0x01, 0x00, 0x00 };

static const struct {
    uint8_t type;
    uint16_t channel;
} mods[NR_MODS] = {
    { 0x01, 0x0002 },
    { 0x10, 0x0004 },
    { 0x02, 0x0006 },
    { 0x20, 0x0008 },
};

typedef struct {
    unsigned len;
    uint8_t data[MSG_MAX];
} Msg;

typedef struct {
    uint32_t channel, debug1, debug2, src, ien;
    uint8_t buf[MSG_MAX];
    unsigned len, pos;
    uint8_t msg[MSG_MAX];
    unsigned msg_len;
    GQueue rxq;
} Module;

struct MMI3GMLB {
    MemoryRegion mr;
    qemu_irq irq;
    CharFrontend *chr;
    MMI3GInic *inic;
    uint32_t ctrl, idx;
    Module mod[NR_MODS];
    uint8_t in[MSG_MAX + 3];
    unsigned in_len;
};

static bool is_tx(unsigned m)
{
    return mods[m].type & 0xf0;
}

static void mlb_update(MMI3GMLB *s)
{
    bool level = false;

    for (unsigned m = 0; m < NR_MODS; m++) {
        Module *md = &s->mod[m];

        if (!is_tx(m) && !g_queue_is_empty(&md->rxq)) {
            md->src |= 1;
        }
        level |= md->src & md->ien & 1;
    }
    qemu_set_irq(s->irq, level);
}

static void host_write(MMI3GMLB *s, uint8_t m, const uint8_t *p, unsigned n)
{
    uint8_t hdr[3] = { m, n & 0xff, n >> 8 };

    if (qemu_chr_fe_backend_connected(s->chr)) {
        qemu_chr_fe_write_all(s->chr, hdr, 3);
        qemu_chr_fe_write_all(s->chr, p, n);
    }
}

static void tx_tag(MMI3GMLB *s, unsigned m, uint32_t tag)
{
    Module *md = &s->mod[m];
    unsigned n = MIN((tag & 0xffff) * 4, md->len);

    if (tag & TAG_START) {
        md->msg_len = 0;
    }
    n = MIN(n, MSG_MAX - md->msg_len);
    memcpy(md->msg + md->msg_len, md->buf, n);
    md->msg_len += n;
    md->len = 0;
    if (tag & TAG_END) {
        qemu_log_mask(LOG_UNIMP, "mlb: tx mod%u len %u\n", m, md->msg_len);
        host_write(s, m, md->msg, md->msg_len);
        if (s->inic) {
            mmi3g_inic_mlb_tx(s->inic, m, md->msg, md->msg_len);
        }
        md->msg_len = 0;
    }
    md->src |= 1;
}

static uint32_t rx_tag(Module *md)
{
    Msg *msg = g_queue_pop_head(&md->rxq);
    unsigned words;

    if (!msg) {
        return 0;
    }
    words = DIV_ROUND_UP(msg->len, 4);
    memset(md->buf, 0, words * 4);
    memcpy(md->buf, msg->data, msg->len);
    md->len = words * 4;
    md->pos = 0;
    g_free(msg);
    return TAG_START | 0x20000 | TAG_END | words;
}

static uint64_t mod_read(MMI3GMLB *s, unsigned m, hwaddr reg)
{
    Module *md = &s->mod[m];
    uint32_t v;

    switch (reg) {
    case 0x00:
        if (md->pos + 4 > md->len) {
            return 0;
        }
        v = ldl_be_p(md->buf + md->pos);
        md->pos += 4;
        return v;
    case 0x04:
        v = rx_tag(md);
        mlb_update(s);
        return v;
    case 0x08:
        return md->channel;
    case 0x0c:
        return (uint32_t)mods[m].type << 24 | 2 << 16 | MOD_WORDS;
    case 0x10:
        return md->debug1;
    case 0x14:
        return md->debug2;
    case 0x18:
        return md->src & md->ien;
    case 0x1c:
        return md->ien;
    }
    return 0;
}

static void mod_write(MMI3GMLB *s, unsigned m, hwaddr reg, uint32_t val)
{
    Module *md = &s->mod[m];

    switch (reg) {
    case 0x00:
        if (md->len + 4 <= MSG_MAX) {
            stl_be_p(md->buf + md->len, val);
            md->len += 4;
        }
        break;
    case 0x04:
        if (is_tx(m)) {
            tx_tag(s, m, val);
        }
        break;
    case 0x08:
        md->channel = val;
        break;
    case 0x10:
        md->debug1 = val;
        break;
    case 0x14:
        md->debug2 = val;
        break;
    case 0x18:
        md->src &= ~val;
        break;
    case 0x1c:
        md->ien = val;
        break;
    }
    mlb_update(s);
}

static uint64_t mlb_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GMLB *s = opaque;

    if (addr >= 0x20) {
        unsigned m = addr / 0x20 - 1;

        return m < NR_MODS ? mod_read(s, m, addr & 0x1f) : 0;
    }
    switch (addr) {
    case 0x00:
        return s->ctrl;
    case 0x1c:
        return s->idx < sizeof(ident) ? ident[s->idx] : 0;
    }
    qemu_log_mask(LOG_UNIMP, "mlb: read 0x%02" HWADDR_PRIx "\n", addr);
    return 0;
}

static void mlb_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GMLB *s = opaque;

    if (addr >= 0x20) {
        unsigned m = addr / 0x20 - 1;

        if (m < NR_MODS) {
            mod_write(s, m, addr & 0x1f, val);
        }
        return;
    }
    switch (addr) {
    case 0x00:
        if ((s->ctrl & 1) && !(val & 1)) {
            host_write(s, HOST_RESET, NULL, 0);
        }
        s->ctrl = val;
        return;
    case 0x1c:
        s->idx = val;
        return;
    }
    qemu_log_mask(LOG_UNIMP, "mlb: write 0x%02" HWADDR_PRIx " = 0x%" PRIx64
                  "\n", addr, val);
}

static const MemoryRegionOps mlb_ops = {
    .read = mlb_read,
    .write = mlb_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

void mmi3g_mlb_send(MMI3GMLB *s, uint8_t m, const uint8_t *p, unsigned n)
{
    Msg *msg;

    if (m >= NR_MODS || is_tx(m) || n > MSG_MAX) {
        return;
    }
    qemu_log_mask(LOG_UNIMP, "mlb: rx mod%u len %u\n", m, n);
    msg = g_new0(Msg, 1);
    msg->len = n;
    memcpy(msg->data, p, n);
    g_queue_push_tail(&s->mod[m].rxq, msg);
    mlb_update(s);
}

static int mlb_can_receive(void *opaque)
{
    MMI3GMLB *s = opaque;

    return sizeof(s->in) - s->in_len;
}

static void mlb_receive(void *opaque, const uint8_t *buf, int size)
{
    MMI3GMLB *s = opaque;

    memcpy(s->in + s->in_len, buf, size);
    s->in_len += size;
    while (s->in_len >= 3) {
        unsigned len = s->in[1] | s->in[2] << 8;
        unsigned n = 3 + len;

        if (len > MSG_MAX) {
            s->in_len = 0;
            return;
        }
        if (s->in_len < n) {
            return;
        }
        mmi3g_mlb_send(s, s->in[0], s->in + 3, len);
        memmove(s->in, s->in + n, s->in_len - n);
        s->in_len -= n;
    }
}

void mmi3g_mlb_set_inic(MMI3GMLB *s, MMI3GInic *inic)
{
    s->inic = inic;
}

void mmi3g_mlb_reset(MMI3GMLB *s)
{
    for (unsigned m = 0; m < NR_MODS; m++) {
        Module *md = &s->mod[m];
        Msg *msg;

        while ((msg = g_queue_pop_head(&md->rxq))) {
            g_free(msg);
        }
        md->channel = mods[m].channel;
        md->debug1 = md->debug2 = md->src = md->ien = 0;
        md->len = md->pos = md->msg_len = 0;
    }
    s->ctrl = s->idx = 0;
    s->in_len = 0;
    mlb_update(s);
}

MMI3GMLB *mmi3g_mlb_init(Object *owner, MemoryRegion *bar, hwaddr base,
                         qemu_irq irq, CharFrontend *chr)
{
    MMI3GMLB *s = g_new0(MMI3GMLB, 1);

    s->irq = irq;
    s->chr = chr;
    for (unsigned m = 0; m < NR_MODS; m++) {
        g_queue_init(&s->mod[m].rxq);
    }
    memory_region_init_io(&s->mr, owner, &mlb_ops, s, "fpga-mlb", 0x100);
    memory_region_add_subregion(bar, base, &s->mr);
    if (qemu_chr_fe_backend_connected(chr)) {
        qemu_chr_fe_set_handlers(chr, mlb_can_receive, mlb_receive, NULL,
                                 NULL, s, NULL, true);
    }
    mmi3g_mlb_reset(s);
    return s;
}
