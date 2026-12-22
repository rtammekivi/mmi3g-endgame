/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qapi/error.h"
#include "hw/core/irq.h"
#include "hw/core/qdev.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-properties-system.h"
#include "hw/sd/sd.h"
#include "system/blockdev.h"
#include "system/block-backend.h"
#include "system/memory.h"
#include "hw/sh4/mmi3g.h"

#define TYPE_MMI3G_SDC "mmi3g-sdc"
OBJECT_DECLARE_SIMPLE_TYPE(MMI3GSdc, MMI3G_SDC)

#define WINDOW 0x8000
#define FIFO_MAX 32

#define CTRL_READ (1 << 2)
#define CTRL_RST_FIFO (1 << 3)
#define CTRL_RST_CMD (1 << 6)
#define CTRL_RESET (1 << 7)
#define CTRL_GO (1 << 8)

#define STAT_IDLE 0x514
#define STAT_LOW (1 << 4)
#define STAT_HIGH (1 << 5)

#define FLAG_DONE (1 << 0)
#define FLAG_TIMEOUT (1 << 1)
#define FLAG_IDLE 0x140000

#define IFCS_POWER (1 << 0)
#define IFCS_CD_EN (1 << 5)
#define IFCS_CD (1 << 7)
#define IFCS_WP (1 << 12)
#define IFCS_EMPTY (1 << 13)

#define TYPE_RESP (1 << 1)
#define TYPE_LONG (1 << 0)
#define TYPE_DATA (1 << 5)
#define TYPE_WRITE (1 << 4)

static const uint8_t version[8] = { 0x53, 2, 1, 6, 0x08, 0x44, 0x5a };

struct MMI3GSdc {
    DeviceState parent;
    MemoryRegion iomem;
    SDBus bus;
    qemu_irq irq;
    uint32_t regs[0x60 / 4];
    uint8_t cmd[8];
    unsigned ncmd_writes;
    uint8_t resp[FIFO_MAX];
    unsigned resp_len, resp_pos;
    bool present;
};

enum {
    R_IDX = 0x3c, R_CMD = 0x04, R_RESP = 0x08, R_TYPE = 0x0c, R_CTRL = 0x10,
    R_STAT = 0x14, R_IEN = 0x18, R_FLAG = 0x1c, R_IFCS = 0x28, R_WIN = 0x58,
};

#define REG(s, r) ((s)->regs[(r) / 4])

static uint32_t sdc_stat(MMI3GSdc *s)
{
    uint32_t v = STAT_IDLE;

    if ((REG(s, R_TYPE) & TYPE_DATA) && !(REG(s, R_TYPE) & TYPE_WRITE) &&
        sdbus_data_ready(&s->bus)) {
        v |= STAT_HIGH;
    }
    return v;
}

static uint32_t sdc_ifcs(MMI3GSdc *s)
{
    uint32_t v = REG(s, R_IFCS) & ~(IFCS_WP | IFCS_EMPTY);

    if (!s->present) {
        v |= IFCS_EMPTY | IFCS_WP;
    } else if (sdbus_get_readonly(&s->bus)) {
        v |= IFCS_WP;
    }
    return v;
}

static void sdc_update(MMI3GSdc *s)
{
    uint32_t ien = REG(s, R_IEN), ifcs = REG(s, R_IFCS);
    bool level = (ien & REG(s, R_FLAG) & FLAG_DONE) ||
                 (ien & sdc_stat(s) & (STAT_LOW | STAT_HIGH)) ||
                 ((ifcs & IFCS_CD_EN) && (ifcs & IFCS_CD));

    qemu_set_irq(s->irq, level);
}

static void sdc_command(MMI3GSdc *s)
{
    uint32_t type = REG(s, R_TYPE);
    SDRequest req = {
        .cmd = s->cmd[0] & 0x3f,
        .arg = ldl_be_p(s->cmd + 1),
    };
    uint8_t r[16];
    size_t n = 0;

    s->resp_len = s->resp_pos = 0;
    if (s->present && (REG(s, R_IFCS) & IFCS_POWER)) {
        n = sdbus_do_command(&s->bus, &req, r, sizeof(r));
    }
    if ((type & TYPE_RESP) && !n) {
        REG(s, R_FLAG) |= FLAG_TIMEOUT | FLAG_DONE;
        return;
    }
    if (n == 16) {
        s->resp[0] = 0x3f;
        memcpy(s->resp + 1, r, 16);
        s->resp_len = 17;
    } else if (n) {
        s->resp[0] = (type & TYPE_LONG) ? 0x3f : req.cmd;
        memcpy(s->resp + 1, r, 4);
        s->resp[5] = 1;
        s->resp_len = 6;
    }
    REG(s, R_FLAG) |= FLAG_DONE;
}

static uint32_t window_read(MMI3GSdc *s, unsigned size)
{
    uint32_t v = 0;

    for (unsigned i = 0; i < size; i++) {
        v |= (uint32_t)sdbus_read_byte(&s->bus) << (8 * i);
    }
    return v;
}

static void window_write(MMI3GSdc *s, uint32_t v, unsigned size)
{
    for (unsigned i = 0; i < size; i++) {
        sdbus_write_byte(&s->bus, v >> (8 * i));
    }
}

static uint32_t reg_read(MMI3GSdc *s, hwaddr addr)
{
    uint32_t v;

    switch (addr) {
    case R_IDX:
        v = REG(s, R_IDX) < sizeof(version) ? version[REG(s, R_IDX)] : 0;
        break;
    case R_RESP:
        v = 0;
        for (unsigned i = 0; i < 4; i++) {
            if (s->resp_pos < s->resp_len) {
                v |= s->resp[s->resp_pos++] << (8 * i);
            }
        }
        break;
    case R_STAT:
        v = sdc_stat(s);
        break;
    case R_FLAG:
        v = REG(s, R_FLAG) | FLAG_IDLE;
        break;
    case R_IFCS:
        v = sdc_ifcs(s);
        break;
    default:
        v = addr < sizeof(s->regs) ? REG(s, addr) : 0;
    }
    return v;
}

static void reg_write(MMI3GSdc *s, hwaddr addr, uint32_t val)
{
    switch (addr) {
    case R_CMD:
        if (s->ncmd_writes++ == 0) {
            stl_le_p(s->cmd, val);
        } else {
            s->cmd[4] = val;
        }
        break;
    case R_CTRL:
        if (val & (CTRL_RST_CMD | CTRL_RST_FIFO | CTRL_RESET)) {
            s->ncmd_writes = 0;
            s->resp_len = s->resp_pos = 0;
        }
        REG(s, R_CTRL) = val & ~(CTRL_RST_CMD | CTRL_RST_FIFO | CTRL_RESET |
                                 CTRL_GO);
        if (val & CTRL_GO) {
            sdc_command(s);
            s->ncmd_writes = 0;
        }
        break;
    case R_FLAG:
        REG(s, R_FLAG) &= ~val;
        break;
    case R_IFCS:
        REG(s, R_IFCS) = (val & ~IFCS_CD) | (REG(s, R_IFCS) & IFCS_CD & ~val);
        break;
    case R_STAT:
    case R_RESP:
    case R_WIN:
        break;
    default:
        if (addr < sizeof(s->regs)) {
            REG(s, addr) = val;
        }
    }
    sdc_update(s);
}

static uint64_t sdc_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GSdc *s = opaque;
    uint32_t v;

    if (addr >= WINDOW) {
        v = s->present ? window_read(s, size) : 0;
        sdc_update(s);
        return v;
    }
    v = reg_read(s, addr & ~3) >> (8 * (addr & 3));
    return size == 4 ? v : extract32(v, 0, 8 * size);
}

static void sdc_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GSdc *s = opaque;
    hwaddr reg = addr & ~3;
    unsigned shift = 8 * (addr & 3);
    uint32_t mask = (size == 4 ? 0xffffffffu : (1u << (8 * size)) - 1) << shift;
    uint32_t keep;

    if (addr >= WINDOW) {
        if (s->present) {
            window_write(s, val, size);
        }
        sdc_update(s);
        return;
    }
    switch (reg) {
    case R_FLAG:
    case R_CMD:
        keep = 0;
        break;
    case R_IFCS:
        keep = REG(s, R_IFCS) & ~IFCS_CD;
        break;
    default:
        keep = reg < sizeof(s->regs) ? REG(s, reg) : 0;
    }
    reg_write(s, reg, (keep & ~mask) | ((val << shift) & mask));
}

static const MemoryRegionOps sdc_ops = {
    .read = sdc_read,
    .write = sdc_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
    .impl.min_access_size = 1,
    .impl.max_access_size = 4,
};

static void sdc_set_inserted(DeviceState *dev, bool inserted)
{
    MMI3GSdc *s = MMI3G_SDC(dev);

    if (s->present != inserted) {
        s->present = inserted;
        REG(s, R_IFCS) |= IFCS_CD;
        sdc_update(s);
    }
}

static void sdc_reset(DeviceState *dev)
{
    MMI3GSdc *s = MMI3G_SDC(dev);

    memset(s->regs, 0, sizeof(s->regs));
    REG(s, R_CTRL) = 1;
    REG(s, R_WIN) = ctz32(WINDOW);
    s->ncmd_writes = 0;
    s->resp_len = s->resp_pos = 0;
    s->present = sdbus_get_inserted(&s->bus);
}

static void sdc_instance_init(Object *obj)
{
    MMI3GSdc *s = MMI3G_SDC(obj);

    qbus_init(&s->bus, sizeof(s->bus), TYPE_MMI3G_SDC "-bus", DEVICE(s),
              "sd-bus");
}

static void sdc_bus_class_init(ObjectClass *klass, const void *data)
{
    SDBusClass *sbc = SD_BUS_CLASS(klass);

    sbc->set_inserted = sdc_set_inserted;
}

static void sdc_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    device_class_set_legacy_reset(dc, sdc_reset);
}

static const TypeInfo sdc_types[] = {
    {
        .name = TYPE_MMI3G_SDC,
        .parent = TYPE_DEVICE,
        .instance_size = sizeof(MMI3GSdc),
        .instance_init = sdc_instance_init,
        .class_init = sdc_class_init,
    },
    {
        .name = TYPE_MMI3G_SDC "-bus",
        .parent = TYPE_SD_BUS,
        .instance_size = sizeof(SDBus),
        .class_init = sdc_bus_class_init,
    },
};

DEFINE_TYPES(sdc_types)

void mmi3g_sdc_init(Object *owner, MemoryRegion *bar, hwaddr base,
                    qemu_irq irq, int index)
{
    DeviceState *dev = qdev_new(TYPE_MMI3G_SDC);
    MMI3GSdc *s = MMI3G_SDC(dev);
    DriveInfo *di = drive_get(IF_SD, 0, index);

    s->irq = irq;
    object_property_add_child(owner, index ? "sdc2" : "sdc1", OBJECT(dev));
    qdev_realize_and_unref(dev, NULL, &error_fatal);
    if (di) {
        DeviceState *card = qdev_new(TYPE_SD_CARD);

        qdev_prop_set_drive_err(card, "drive", blk_by_legacy_dinfo(di),
                                &error_fatal);
        qdev_realize_and_unref(card, BUS(&s->bus), &error_fatal);
    }
    device_cold_reset(dev);
    memory_region_init_io(&s->iomem, OBJECT(dev), &sdc_ops, s, "fpga-sdc",
                          2 * WINDOW);
    memory_region_add_subregion(bar, base, &s->iomem);
}
