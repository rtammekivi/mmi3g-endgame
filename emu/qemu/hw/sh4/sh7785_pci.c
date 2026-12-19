/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qapi/error.h"
#include "hw/core/sysbus.h"
#include "hw/core/irq.h"
#include "hw/pci/pci_device.h"
#include "hw/pci/pci_host.h"
#include "hw/sh4/sh.h"
#include "hw/sh4/sh7785.h"
#include "qemu/module.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(SH7785PCIState, SH7785_PCI)

#define NR_SLOTS 32

struct SH7785PCIState {
    PCIHostState parent_obj;

    MemoryRegion regs, regs_a7, mem, io, win[3], iowin;
    qemu_irq irq[NR_SLOTS];
    uint8_t cfg[0x100];
    uint32_t r[0x100];
};

static bool cfg_present(SH7785PCIState *s, uint32_t par)
{
    PCIHostState *phb = PCI_HOST_BRIDGE(s);

    return pci_find_device(phb->bus, (par >> 16) & 0xff,
                           (par >> 8) & 0xff) != NULL;
}

static const struct {
    hwaddr local, size, mbr;
} windows[3] = {
    { 0xfd000000, 0x01000000, 0x1e0 },
    { 0x10000000, 0x04000000, 0x1e8 },
    { 0xc0000000, 0x20000000, 0x1f0 },
};

static void pcic_update_windows(SH7785PCIState *s)
{
    for (int i = 0; i < 3; i++) {
        uint32_t base = s->r[windows[i].mbr / 4] & ~(windows[i].size - 1);

        memory_region_set_alias_offset(&s->win[i], base);
    }
}

static uint64_t pcic_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785PCIState *s = opaque;
    PCIHostState *phb = PCI_HOST_BRIDGE(s);
    uint32_t par = s->r[0x1c0 / 4];

    if (addr < 0x100) {
        return ldn_le_p(s->cfg + addr, size);
    }
    if (addr == 0x220) {
        if (!cfg_present(s, par)) {
            s->cfg[7] |= 0x20;
            return 0xffffffff;
        }
        return pci_data_read(phb->bus, par, 4);
    }
    if (addr < 0x400) {
        return s->r[addr / 4];
    }
    qemu_log_mask(LOG_UNIMP, "sh7785-pci: read 0x%" HWADDR_PRIx "\n", addr);
    return 0;
}

static void pcic_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    SH7785PCIState *s = opaque;
    PCIHostState *phb = PCI_HOST_BRIDGE(s);
    uint32_t par = s->r[0x1c0 / 4];

    if (addr < 0x100) {
        if (addr == 6 && size == 2) {
            stw_le_p(s->cfg + 6, lduw_le_p(s->cfg + 6) & ~val);
        } else {
            stn_le_p(s->cfg + addr, size, val);
        }
        return;
    }
    if (addr == 0x220) {
        if (cfg_present(s, par)) {
            pci_data_write(phb->bus, par, val, 4);
        } else {
            s->cfg[7] |= 0x20;
        }
        return;
    }
    if (addr < 0x400) {
        s->r[addr / 4] = val;
        pcic_update_windows(s);
        return;
    }
    qemu_log_mask(LOG_UNIMP, "sh7785-pci: write 0x%" HWADDR_PRIx
                  " = 0x%" PRIx64 "\n", addr, val);
}

static const MemoryRegionOps pcic_ops = {
    .read = pcic_read,
    .write = pcic_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static int pcic_map_irq(PCIDevice *d, int pin)
{
    return PCI_SLOT(d->devfn);
}

static void pcic_set_irq(void *opaque, int n, int level)
{
    SH7785PCIState *s = opaque;

    qemu_set_irq(s->irq[n], level);
}

static void pcic_realize(DeviceState *dev, Error **errp)
{
    SysBusDevice *sbd = SYS_BUS_DEVICE(dev);
    SH7785PCIState *s = SH7785_PCI(dev);
    PCIHostState *phb = PCI_HOST_BRIDGE(s);

    qdev_init_gpio_out(dev, s->irq, NR_SLOTS);
    memory_region_init(&s->mem, OBJECT(s), "pci-mem", 1ULL << 32);
    memory_region_init(&s->io, OBJECT(s), "pci-io", 0x200000);
    phb->bus = pci_register_root_bus(dev, "pci", pcic_set_irq, pcic_map_irq,
                                     s, &s->mem, &s->io, PCI_DEVFN(0, 0),
                                     NR_SLOTS, TYPE_PCI_BUS);

    memory_region_init_io(&s->regs, OBJECT(s), &pcic_ops, s, "sh7785-pci",
                          0x40000);
    memory_region_init_alias(&s->regs_a7, OBJECT(s), "sh7785-pci-a7",
                             &s->regs, 0, 0x40000);
    for (int i = 0; i < 3; i++) {
        memory_region_init_alias(&s->win[i], OBJECT(s), "pci-win", &s->mem,
                                 windows[i].local, windows[i].size);
    }
    memory_region_init_alias(&s->iowin, OBJECT(s), "pci-iowin", &s->io,
                             0, 0x200000);
    sysbus_init_mmio(sbd, &s->regs);
    sysbus_init_mmio(sbd, &s->regs_a7);
    for (int i = 0; i < 3; i++) {
        sysbus_init_mmio(sbd, &s->win[i]);
    }
    sysbus_init_mmio(sbd, &s->iowin);
}

static void pcic_reset_hold(Object *obj, ResetType type)
{
    SH7785PCIState *s = SH7785_PCI(obj);

    memset(s->cfg, 0, sizeof(s->cfg));
    memset(s->r, 0, sizeof(s->r));
    stw_le_p(s->cfg + 0, 0x1912);
    stw_le_p(s->cfg + 2, 0x0007);
    s->r[0x1e0 / 4] = 0xc0000000;
    s->r[0x1e8 / 4] = 0x10000000;
    s->r[0x1f0 / 4] = 0xc0000000;
    pcic_update_windows(s);
}

static void pcic_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);
    ResettableClass *rc = RESETTABLE_CLASS(klass);

    dc->realize = pcic_realize;
    rc->phases.hold = pcic_reset_hold;
}

static const TypeInfo pcic_types[] = {
    {
        .name           = TYPE_SH7785_PCI,
        .parent         = TYPE_PCI_HOST_BRIDGE,
        .instance_size  = sizeof(SH7785PCIState),
        .class_init     = pcic_class_init,
    },
};

DEFINE_TYPES(pcic_types)

DeviceState *sh7785_pci_init(MemoryRegion *sysmem)
{
    DeviceState *dev = qdev_new(TYPE_SH7785_PCI);
    SysBusDevice *sbd = SYS_BUS_DEVICE(dev);

    sysbus_realize_and_unref(sbd, &error_fatal);
    memory_region_add_subregion(sysmem, 0xfe040000,
                                sysbus_mmio_get_region(sbd, 0));
    memory_region_add_subregion(sysmem, A7ADDR(0xfe040000),
                                sysbus_mmio_get_region(sbd, 1));
    for (int i = 0; i < 3; i++) {
        memory_region_add_subregion(sysmem, windows[i].local,
                                    sysbus_mmio_get_region(sbd, 2 + i));
    }
    memory_region_add_subregion(sysmem, 0xfe200000,
                                sysbus_mmio_get_region(sbd, 5));
    return dev;
}
