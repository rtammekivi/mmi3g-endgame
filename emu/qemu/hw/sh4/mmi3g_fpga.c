/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "hw/core/irq.h"
#include "hw/pci/pci_device.h"
#include "hw/sh4/mmi3g.h"
#include "qemu/module.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(MMI3GFPGAState, MMI3G_FPGA)

#define BAR_SIZE 0x01000000

struct MMI3GFPGAState {
    PCIDevice parent_obj;

    MemoryRegion bar, top, rest;
    qemu_irq irl;
    uint32_t pending, mask;
    uint32_t top_regs[0x400];
    uint8_t *store;
};

static void fpga_update(MMI3GFPGAState *s)
{
    uint32_t act = s->pending & ~s->mask & 0x7fff;

    qemu_set_irq(s->irl, act ? ctz32(act) : 15);
}

static void fpga_set_irq(void *opaque, int n, int level)
{
    MMI3GFPGAState *s = opaque;

    if (level) {
        s->pending |= 1u << n;
    } else {
        s->pending &= ~(1u << n);
    }
    fpga_update(s);
}

static uint64_t top_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAState *s = opaque;

    switch (addr) {
    case 0x18:
        return s->mask;
    }
    qemu_log_mask(LOG_UNIMP, "fpga: read 0x%06" HWADDR_PRIx "/%u\n",
                  addr, size);
    return s->top_regs[addr / 4];
}

static void top_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GFPGAState *s = opaque;

    switch (addr) {
    case 0x18:
        s->mask = val;
        fpga_update(s);
        return;
    }
    qemu_log_mask(LOG_UNIMP, "fpga: write 0x%06" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", addr, size, val);
    s->top_regs[addr / 4] = val;
}

static const MemoryRegionOps top_ops = {
    .read = top_read,
    .write = top_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

static uint64_t rest_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAState *s = opaque;
    uint64_t v = ldn_le_p(s->store + addr, size);

    qemu_log_mask(LOG_UNIMP, "fpga: read 0x%06" HWADDR_PRIx "/%u -> 0x%"
                  PRIx64 "\n", addr, size, v);
    return v;
}

static void rest_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GFPGAState *s = opaque;

    qemu_log_mask(LOG_UNIMP, "fpga: write 0x%06" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", addr, size, val);
    stn_le_p(s->store + addr, size, val);
}

static const MemoryRegionOps rest_ops = {
    .read = rest_read,
    .write = rest_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static void fpga_realize(PCIDevice *d, Error **errp)
{
    MMI3GFPGAState *s = MMI3G_FPGA(d);

    s->store = g_malloc0(BAR_SIZE);
    qdev_init_gpio_in(DEVICE(d), fpga_set_irq, 15);
    qdev_init_gpio_out_named(DEVICE(d), &s->irl, "irl", 1);
    memory_region_init(&s->bar, OBJECT(s), "fpga", BAR_SIZE);
    memory_region_init_io(&s->rest, OBJECT(s), &rest_ops, s, "fpga-unimp",
                          BAR_SIZE);
    memory_region_add_subregion_overlap(&s->bar, 0, &s->rest, -1);
    memory_region_init_io(&s->top, OBJECT(s), &top_ops, s, "fpga-top",
                          0x1000);
    memory_region_add_subregion(&s->bar, 0, &s->top);
    pci_register_bar(d, 0, PCI_BASE_ADDRESS_SPACE_MEMORY, &s->bar);
}

static void fpga_reset_hold(Object *obj, ResetType type)
{
    MMI3GFPGAState *s = MMI3G_FPGA(obj);

    s->mask = 0xffffffff;
    s->pending = 0;
    memset(s->top_regs, 0, sizeof(s->top_regs));
}

static void fpga_reset_exit(Object *obj, ResetType type)
{
    PCIDevice *d = PCI_DEVICE(obj);

    pci_default_write_config(d, PCI_BASE_ADDRESS_0, 0xc0000000, 4);
    pci_default_write_config(d, PCI_COMMAND,
                             PCI_COMMAND_MEMORY | PCI_COMMAND_MASTER, 2);
    fpga_update(MMI3G_FPGA(obj));
}

MemoryRegion *mmi3g_fpga_bar(PCIDevice *d)
{
    return &MMI3G_FPGA(d)->bar;
}

static void fpga_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);
    ResettableClass *rc = RESETTABLE_CLASS(klass);

    k->realize = fpga_realize;
    k->vendor_id = 0x10ee;
    k->device_id = 0x9308;
    k->class_id = PCI_CLASS_OTHERS;
    rc->phases.hold = fpga_reset_hold;
    rc->phases.exit = fpga_reset_exit;
}

static const TypeInfo fpga_types[] = {
    {
        .name           = TYPE_MMI3G_FPGA,
        .parent         = TYPE_PCI_DEVICE,
        .instance_size  = sizeof(MMI3GFPGAState),
        .class_init     = fpga_class_init,
        .interfaces = (const InterfaceInfo[]) {
            { INTERFACE_CONVENTIONAL_PCI_DEVICE },
            { },
        },
    },
};

DEFINE_TYPES(fpga_types)
