/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/cutils.h"
#include "qapi/error.h"
#include "hw/core/irq.h"
#include "hw/core/sysbus.h"
#include "hw/ide/mmio.h"
#include "hw/ide/ide-bus.h"
#include "hw/core/qdev-properties.h"
#include "system/blockdev.h"
#include "hw/sh4/mmi3g.h"

#define XSYS_VERSION 0x08072501
#define MODULE_TABLE 0x2000
#define CD_MODEL "FUJITSU TEN DVD-ROM DV-04 FEAT1"
#define CD_FIRMWARE "1423"
#define CD_VENDOR "FJ-TEN"
#define CD_PRODUCT "DVD-ROM DV-04FT1"

struct MMI3GEide {
    MemoryRegion core;
    DeviceState *ide;
    uint32_t regs[0x10];
    const uint32_t *modules;
    qemu_irq irq;
    bool intrq;
};

static void eide_update(MMI3GEide *s)
{
    qemu_set_irq(s->irq, (s->regs[0x0c / 4] & 1) && !(s->regs[0x10 / 4] & 1));
}

static void eide_intrq(void *opaque, int n, int level)
{
    MMI3GEide *s = opaque;

    if (level && !s->intrq) {
        s->regs[0x0c / 4] |= 1;
    }
    s->intrq = level;
    eide_update(s);
}

static uint64_t core_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GEide *s = opaque;

    if (addr >= MODULE_TABLE) {
        unsigned i = (addr - MODULE_TABLE) / 4;

        for (unsigned k = 0; k <= i; k++) {
            if (s->modules[k] == 0xffffffff) {
                return 0xffffffff;
            }
        }
        return s->modules[i];
    }
    switch (addr) {
    case 0x04:
        return 0;
    case 0x14:
        return XSYS_VERSION;
    }
    if (addr < sizeof(s->regs)) {
        return s->regs[addr / 4];
    }
    qemu_log_mask(LOG_UNIMP, "eide: read 0x%04" HWADDR_PRIx "\n", addr);
    return 0;
}

static void core_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GEide *s = opaque;

    if (addr == 0x0c) {
        s->regs[0x0c / 4] &= ~val;
        eide_update(s);
        return;
    }
    if (addr < sizeof(s->regs)) {
        s->regs[addr / 4] = val;
        eide_update(s);
        return;
    }
    qemu_log_mask(LOG_UNIMP, "eide: write 0x%04" HWADDR_PRIx " = 0x%" PRIx64
                  "\n", addr, val);
}

static const MemoryRegionOps core_ops = {
    .read = core_read,
    .write = core_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

MMI3GEide *mmi3g_eide_init(Object *owner, MemoryRegion *bar, hwaddr base,
                           qemu_irq irq, const uint32_t *modules,
                           DriveInfo *master, DriveInfo *slave)
{
    MMI3GEide *s = g_new0(MMI3GEide, 1);
    SysBusDevice *sbd;

    s->modules = modules;
    s->irq = irq;
    memory_region_init_io(&s->core, owner, &core_ops, s, "fpga-eide", 0x4000);
    memory_region_add_subregion(bar, base, &s->core);

    s->ide = qdev_new(TYPE_MMIO_IDE);
    qdev_prop_set_uint32(s->ide, "shift", 2);
    sbd = SYS_BUS_DEVICE(s->ide);
    sysbus_connect_irq(sbd, 0, qemu_allocate_irq(eide_intrq, s, 0));
    sysbus_realize_and_unref(sbd, &error_fatal);
    memory_region_add_subregion_overlap(bar, base + 0x40,
                                        sysbus_mmio_get_region(sbd, 0), 1);
    memory_region_add_subregion_overlap(bar, base + 0x78,
                                        sysbus_mmio_get_region(sbd, 1), 2);
    mmio_ide_init_drives(s->ide, master, slave);
    if (master && master->media_cd) {
        IDEState *cd = &IDE_BUS(qdev_get_child_bus(s->ide, "ide.0"))->ifs[0];

        pstrcpy(cd->drive_model_str, sizeof(cd->drive_model_str), CD_MODEL);
        pstrcpy(cd->version, sizeof(cd->version), CD_FIRMWARE);
        pstrcpy(cd->inquiry_vendor, sizeof(cd->inquiry_vendor), CD_VENDOR);
        pstrcpy(cd->inquiry_product, sizeof(cd->inquiry_product), CD_PRODUCT);
    }
    return s;
}
