/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/units.h"
#include "hw/pci/pci_device.h"
#include "hw/sh4/mmi3g.h"
#include "hw/sh4/mmi3g_dm642.h"
#include "qemu/module.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(MMI3GDM642, MMI3G_DM642)

#define WINDOW_SIZE (4 * MiB)
#define REGS_SIZE (8 * MiB)
#define REGS_BASE 0x01800000u
#define L2_SIZE (256 * KiB)
#define SDRAM_BASE 0x80000000u
#define SDRAM_SIZE (32 * MiB)

#define HOST_REGS 0x41fff0
#define HSR 0x0
#define HDCR 0x4
#define DSPP 0x8
#define HSR_INTSRC 1
#define HSR_INTAM 4
#define HDCR_WARMRESET 1
#define HDCR_DSPINT 2

#define BOOT_BLOCK SDRAM_BASE
#define BOOT_MAGIC 0xc0c0
#define BOOT_READY 0xbab0
#define BOOT_NQUEUES 0x0c
#define BOOT_QUEUES 0x10
#define BOOT_STATUS 0x78
#define QUEUE_BASE (SDRAM_BASE + 0x2000)
#define QUEUE_LEN 32
#define MSG_SIZE 0x30
#define NR_QUEUES 4
#define STATUS_BLOCK (SDRAM_BASE + 0x4000)
#define STATUS_SIZE 0x48c
#define STATUS_ALIVE 0x464
#define STATUS_WATCHED 0x468
#define MIXER_BLOCK (SDRAM_BASE + 0x5000)
#define MIXER_SIZE 0x1000
#define MIXER_HANDLE 1
#define TO_DSP 0
#define TO_HOST 1
#define Q_REPLY 2
#define Q_EVENT 3

#define MSG_WANTS_REPLY 0x4000
#define MSG_ID 0x3fff
#define MSG_GROUP 0x3f00
#define MSG_REPLY 0x80
#define MSG_DATA 8
#define GROUP_TSRM 0x3000
#define CMD_API_VERSION 0x0026
#define CMD_WATCH_STOP 0x00fd
#define CMD_MIXER_OPEN 0x0800
#define CMD_MIXER_INFO 0x0802
#define CMD_MIXER_ROUTE 0x0814
#define MIXER_ROUTES 5
#define CMD_WATCH_START 0x1700
#define DSP_API_REV 1005

#define DSP_LATENCY_NS (100 * SCALE_US)

static uint32_t routes[MIXER_ROUTES][3];

typedef struct {
    uint8_t dir, prio;
    uint32_t msgs, wr, rd;
} Queue;

struct MMI3GDM642 {
    PCIDevice parent_obj;

    MemoryRegion window, regs, io;
    uint8_t *l2, *sdram, *regstore;
    uint32_t hsr, hdcr, dspp;
    bool running;
    Queue q[NR_QUEUES];
    QEMUTimer *timer, *alive;
    uint32_t alive_ns;
    DM642Media *media;
};

static uint8_t *dsp_mem(MMI3GDM642 *s, uint32_t addr, unsigned size)
{
    if (addr + size <= L2_SIZE) {
        return s->l2 + addr;
    }
    if (addr >= SDRAM_BASE && addr - SDRAM_BASE + size <= SDRAM_SIZE) {
        return s->sdram + addr - SDRAM_BASE;
    }
    if (addr >= REGS_BASE && addr - REGS_BASE + size <= REGS_SIZE) {
        return s->regstore + addr - REGS_BASE;
    }
    return NULL;
}

static uint32_t dsp_rd(MMI3GDM642 *s, uint32_t addr)
{
    uint8_t *p = dsp_mem(s, addr, 4);

    return p ? ldl_le_p(p) : 0;
}

static void dsp_wr(MMI3GDM642 *s, uint32_t addr, uint32_t val)
{
    uint8_t *p = dsp_mem(s, addr, 4);

    if (p) {
        stl_le_p(p, val);
    }
}

static void dm642_update_irq(MMI3GDM642 *s)
{
    pci_set_irq(PCI_DEVICE(s), (s->hsr & HSR_INTSRC) && !(s->hsr & HSR_INTAM));
}

static void dm642_boot(MMI3GDM642 *s)
{
    static const uint8_t layout[NR_QUEUES][2] = {
        { TO_DSP, 0 }, { TO_DSP, 1 }, { TO_HOST, 0 }, { TO_HOST, 1 },
    };
    uint32_t base = QUEUE_BASE;

    for (int i = 0; i < NR_QUEUES; i++) {
        Queue *q = &s->q[i];
        uint32_t e = BOOT_BLOCK + BOOT_QUEUES + i * 16;

        q->dir = layout[i][0];
        q->prio = layout[i][1];
        q->wr = base;
        q->rd = base + 4;
        q->msgs = base + 8;
        base += 8 + QUEUE_LEN * MSG_SIZE;
        dsp_wr(s, q->wr, 0);
        dsp_wr(s, q->rd, 0);
        dsp_wr(s, e, q->dir | q->prio << 8 | QUEUE_LEN << 16);
        dsp_wr(s, e + 4, q->msgs);
        dsp_wr(s, e + 8, q->wr);
        dsp_wr(s, e + 12, q->rd);
    }
    memset(dsp_mem(s, STATUS_BLOCK, STATUS_SIZE), 0, STATUS_SIZE);
    memset(dsp_mem(s, MIXER_BLOCK, MIXER_SIZE), 0, MIXER_SIZE);
    memset(routes, 0, sizeof(routes));
    dsp_wr(s, BOOT_BLOCK + BOOT_STATUS, STATUS_BLOCK);
    dsp_wr(s, BOOT_BLOCK + BOOT_NQUEUES, NR_QUEUES);
    dsp_wr(s, BOOT_BLOCK + 4, BOOT_READY);
    qemu_log_mask(LOG_UNIMP, "dm642: booted\n");
}

static bool queue_put(MMI3GDM642 *s, Queue *q, const uint8_t *msg)
{
    uint32_t wr = dsp_rd(s, q->wr), rd = dsp_rd(s, q->rd);
    uint8_t *p;

    if (wr >= QUEUE_LEN || (rd + QUEUE_LEN - wr) % QUEUE_LEN == 1) {
        qemu_log_mask(LOG_GUEST_ERROR, "dm642: queue %u/%u full\n",
                      q->dir, q->prio);
        return false;
    }
    p = dsp_mem(s, q->msgs + wr * MSG_SIZE, MSG_SIZE);
    memcpy(p, msg, MSG_SIZE);
    dsp_wr(s, q->wr, (wr + 1) % QUEUE_LEN);
    return true;
}

static void log_msg(const char *what, unsigned prio, const uint8_t *m)
{
    qemu_log_mask(LOG_UNIMP, "dm642: %s%u", what, prio);
    for (int i = 0; i < MSG_SIZE; i += 4) {
        qemu_log_mask(LOG_UNIMP, " %08x", ldl_le_p(m + i));
    }
    qemu_log_mask(LOG_UNIMP, "\n");
}

static void dm642_alive(void *opaque)
{
    MMI3GDM642 *s = opaque;

    dsp_wr(s, STATUS_BLOCK + STATUS_ALIVE,
           dsp_rd(s, STATUS_BLOCK + STATUS_ALIVE) + 1);
    timer_mod(s->alive, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + s->alive_ns);
}

static bool dm642_reply(MMI3GDM642 *s, uint8_t *m)
{
    uint16_t id = lduw_le_p(m);

    if (!(id & MSG_WANTS_REPLY)) {
        return false;
    }
    stw_le_p(m, (id & MSG_ID) | MSG_REPLY);
    log_msg("reply", 0, m);
    return queue_put(s, &s->q[(id & MSG_GROUP) == GROUP_TSRM ? Q_EVENT
                                                              : Q_REPLY], m);
}

static void dm642_raise(MMI3GDM642 *s)
{
    s->hsr |= HSR_INTSRC;
    dm642_update_irq(s);
}

static void media_reply(void *opaque, uint8_t *m)
{
    MMI3GDM642 *s = opaque;

    if (dm642_reply(s, m)) {
        dm642_raise(s);
    }
}

static void media_post(void *opaque, const uint8_t *m)
{
    MMI3GDM642 *s = opaque;

    log_msg("post", 0, m);
    if (queue_put(s, &s->q[Q_REPLY], m)) {
        dm642_raise(s);
    }
}

static uint8_t *media_mem(void *opaque, uint32_t addr, unsigned size)
{
    return dsp_mem(opaque, addr, size);
}

static DM642RouteHook route_hook;
static void *route_opaque;

bool mmi3g_dm642_routed(unsigned input)
{
    for (unsigned i = 0; i < MIXER_ROUTES; i++) {
        if (routes[i][1] && routes[i][2] == input) {
            return true;
        }
    }
    return false;
}

void mmi3g_dm642_set_route_hook(DM642RouteHook hook, void *opaque)
{
    route_hook = hook;
    route_opaque = opaque;
}

static void dm642_routes(MMI3GDM642 *s)
{
    uint32_t r[MIXER_ROUTES][3];

    for (unsigned i = 0; i < MIXER_ROUTES; i++) {
        for (unsigned k = 0; k < 3; k++) {
            r[i][k] = dsp_rd(s, MIXER_BLOCK + (i * 3 + k) * 4);
        }
    }
    qemu_log_mask(LOG_UNIMP, "dm642: %" PRId64 " routes",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL));
    for (unsigned i = 0; i < MIXER_ROUTES; i++) {
        qemu_log_mask(LOG_UNIMP, " %u:%u:%x", r[i][0], r[i][1], r[i][2]);
    }
    qemu_log_mask(LOG_UNIMP, "\n");
    memcpy(routes, r, sizeof(routes));
    if (route_hook) {
        route_hook(route_opaque, r, MIXER_ROUTES);
    }
}

static bool dm642_command(MMI3GDM642 *s, unsigned prio, uint8_t *m)
{
    uint16_t id = lduw_le_p(m);

    log_msg("cmd", prio, m);
    switch (dm642_media_command(s->media, m)) {
    case DM642_DEFER:
        return false;
    case DM642_REPLY:
        return dm642_reply(s, m);
    case DM642_NOT_MEDIA:
        break;
    }
    switch (id & MSG_ID) {
    case CMD_API_VERSION:
        stl_le_p(m + MSG_DATA, DSP_API_REV);
        break;
    case CMD_WATCH_START:
        s->alive_ns = (int64_t)MAX(ldl_le_p(m + MSG_DATA), 4) * SCALE_MS / 4;
        dsp_wr(s, STATUS_BLOCK + STATUS_WATCHED, 1);
        dm642_alive(s);
        break;
    case CMD_WATCH_STOP:
        dsp_wr(s, STATUS_BLOCK + STATUS_WATCHED, 0);
        timer_del(s->alive);
        break;
    case CMD_MIXER_OPEN:
        stl_le_p(m + 4, MIXER_HANDLE);
        break;
    case CMD_MIXER_INFO:
        stl_le_p(m + MSG_DATA, MIXER_BLOCK);
        stw_le_p(m + MSG_DATA + 4, MIXER_SIZE);
        break;
    case CMD_MIXER_ROUTE:
        dm642_routes(s);
        break;
    }
    return dm642_reply(s, m);
}

static void dm642_run(void *opaque)
{
    MMI3GDM642 *s = opaque;
    bool sent = false;

    if (!s->running) {
        s->running = true;
        if ((dsp_rd(s, BOOT_BLOCK) & 0xffff) == BOOT_MAGIC) {
            dm642_boot(s);
        }
        return;
    }
    for (int i = 0; i < NR_QUEUES; i++) {
        Queue *q = &s->q[i];
        uint8_t m[MSG_SIZE];
        uint32_t rd;

        if (!q->msgs || q->dir != TO_DSP) {
            continue;
        }
        while ((rd = dsp_rd(s, q->rd)) != dsp_rd(s, q->wr) &&
               rd < QUEUE_LEN) {
            memcpy(m, dsp_mem(s, q->msgs + rd * MSG_SIZE, MSG_SIZE), MSG_SIZE);
            dsp_wr(s, q->rd, (rd + 1) % QUEUE_LEN);
            sent |= dm642_command(s, q->prio, m);
        }
    }
    if (sent) {
        dm642_raise(s);
    }
}

static uint64_t host_reg_read(MMI3GDM642 *s, hwaddr reg)
{
    switch (reg) {
    case HSR:
        return s->hsr;
    case HDCR:
        return s->hdcr;
    case DSPP:
        return s->dspp;
    }
    return 0;
}

static void host_reg_write(MMI3GDM642 *s, hwaddr reg, uint32_t val)
{
    switch (reg) {
    case HSR:
        s->hsr = (s->hsr & ~(HSR_INTAM | (val & HSR_INTSRC))) |
                 (val & HSR_INTAM);
        dm642_update_irq(s);
        return;
    case HDCR:
        s->hdcr = val & HDCR_WARMRESET;
        if (val & HDCR_WARMRESET) {
            timer_del(s->timer);
            timer_del(s->alive);
            s->running = false;
            memset(s->q, 0, sizeof(s->q));
            dm642_media_reset(s->media);
            s->hsr &= ~HSR_INTSRC;
            dm642_update_irq(s);
            qemu_log_mask(LOG_UNIMP, "dm642: warm reset\n");
        } else if (val & HDCR_DSPINT) {
            timer_mod(s->timer, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) +
                      DSP_LATENCY_NS);
        }
        return;
    case DSPP:
        s->dspp = val & 0x3ff;
        return;
    }
}

static uint64_t window_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GDM642 *s = opaque;
    uint8_t *p = dsp_mem(s, s->dspp << 22 | addr, size);

    return p ? ldn_le_p(p, size) : 0;
}

static void window_write(void *opaque, hwaddr addr, uint64_t val,
                         unsigned size)
{
    MMI3GDM642 *s = opaque;
    uint32_t dsp = s->dspp << 22 | addr;
    uint8_t *p = dsp_mem(s, dsp, size);

    if (p) {
        stn_le_p(p, size, val);
    } else {
        qemu_log_mask(LOG_GUEST_ERROR, "dm642: write to unmapped 0x%08x\n",
                      dsp);
    }
}

static uint64_t regs_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GDM642 *s = opaque;
    uint64_t v;

    if (addr >= HOST_REGS && addr < HOST_REGS + 12) {
        return host_reg_read(s, addr - HOST_REGS);
    }
    v = ldn_le_p(s->regstore + addr, size);
    qemu_log_mask(LOG_UNIMP, "dm642: read 0x%08" HWADDR_PRIx "/%u -> 0x%"
                  PRIx64 "\n", REGS_BASE + addr, size, v);
    return v;
}

static void regs_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GDM642 *s = opaque;

    if (addr >= HOST_REGS && addr < HOST_REGS + 12) {
        host_reg_write(s, addr - HOST_REGS, val);
        return;
    }
    qemu_log_mask(LOG_UNIMP, "dm642: write 0x%08" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", REGS_BASE + addr, size, val);
    stn_le_p(s->regstore + addr, size, val);
}

static uint64_t io_read(void *opaque, hwaddr addr, unsigned size)
{
    return host_reg_read(opaque, addr);
}

static void io_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    host_reg_write(opaque, addr, val);
}

static const MemoryRegionOps window_ops = {
    .read = window_read,
    .write = window_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static const MemoryRegionOps regs_ops = {
    .read = regs_read,
    .write = regs_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static const MemoryRegionOps io_ops = {
    .read = io_read,
    .write = io_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 4,
    .valid.max_access_size = 4,
};

static void dm642_realize(PCIDevice *d, Error **errp)
{
    MMI3GDM642 *s = MMI3G_DM642(d);

    pci_set_byte(d->config + PCI_INTERRUPT_PIN, 1);
    s->l2 = g_malloc0(L2_SIZE);
    s->sdram = g_malloc0(SDRAM_SIZE);
    s->regstore = g_malloc0(REGS_SIZE);
    s->timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, dm642_run, s);
    s->alive = timer_new_ns(QEMU_CLOCK_VIRTUAL, dm642_alive, s);
    s->media = dm642_media_new(&(DM642MediaOps) {
        .mem = media_mem, .reply = media_reply, .post = media_post,
        .opaque = s, .pci = d,
    });
    memory_region_init_io(&s->window, OBJECT(s), &window_ops, s,
                          "dm642-window", WINDOW_SIZE);
    memory_region_init_io(&s->regs, OBJECT(s), &regs_ops, s, "dm642-regs",
                          REGS_SIZE);
    memory_region_init_io(&s->io, OBJECT(s), &io_ops, s, "dm642-io", 16);
    pci_register_bar(d, 0, PCI_BASE_ADDRESS_SPACE_MEMORY |
                     PCI_BASE_ADDRESS_MEM_PREFETCH, &s->window);
    pci_register_bar(d, 1, PCI_BASE_ADDRESS_SPACE_MEMORY, &s->regs);
    pci_register_bar(d, 2, PCI_BASE_ADDRESS_SPACE_IO, &s->io);
}

static void dm642_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);

    k->realize = dm642_realize;
    k->vendor_id = 0x104c;
    k->device_id = 0x9065;
    k->class_id = 0xff00;
}

static const TypeInfo dm642_types[] = {
    {
        .name           = TYPE_MMI3G_DM642,
        .parent         = TYPE_PCI_DEVICE,
        .instance_size  = sizeof(MMI3GDM642),
        .class_init     = dm642_class_init,
        .interfaces = (const InterfaceInfo[]) {
            { INTERFACE_CONVENTIONAL_PCI_DEVICE },
            { },
        },
    },
};

DEFINE_TYPES(dm642_types)
