/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/units.h"
#include "qapi/error.h"
#include "hw/pci/pci_device.h"
#include "hw/sh4/mmi3g.h"
#include "qemu/module.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(MMI3GNV18, MMI3G_NV18)

#define REGS_SIZE (16 * MiB)
#define VRAM_SIZE (128 * MiB)

#define PMC_BOOT_0 0x000000
#define PTIMER_TIME_0 0x009400
#define PTIMER_TIME_1 0x009410
#define PFB_CSTATUS 0x10020c
#define NV18_BOOT_0 0x018000a2
#define FB_SIZE (32 * MiB)

static const struct {
    hwaddr index;
    unsigned bank;
} vga_ports[] = {
    { 0x0c03c4, 0 },
    { 0x0c03ce, 1 },
    { 0x6013d4, 2 },
    { 0x6033d4, 3 },
};

struct MMI3GNV18 {
    PCIDevice parent_obj;

    MemoryRegion regs, vram;
    uint8_t *store;
    uint8_t vga_index[4], vga[4][256];
};

static int vga_port(hwaddr addr, bool *data)
{
    for (unsigned i = 0; i < ARRAY_SIZE(vga_ports); i++) {
        if (addr == vga_ports[i].index || addr == vga_ports[i].index + 1) {
            *data = addr != vga_ports[i].index;
            return vga_ports[i].bank;
        }
    }
    return -1;
}

static uint64_t nv18_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GNV18 *s = opaque;
    uint64_t ns = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
    uint64_t v;
    bool data;
    int bank = size == 1 ? vga_port(addr, &data) : -1;

    if (bank >= 0) {
        v = data ? s->vga[bank][s->vga_index[bank]] : s->vga_index[bank];
        if (data) {
            qemu_log_mask(LOG_UNIMP, "nv18: vga%d[0x%02x] -> 0x%02" PRIx64
                          "\n", bank, s->vga_index[bank], v);
        }
        return v;
    }
    switch (addr) {
    case PFB_CSTATUS:
        return FB_SIZE;
    case PMC_BOOT_0:
        return NV18_BOOT_0;
    case PTIMER_TIME_0:
        return ns & 0xffffffe0;
    case PTIMER_TIME_1:
        return ns >> 32;
    }
    v = ldn_le_p(s->store + addr, size);
    qemu_log_mask(LOG_UNIMP, "nv18: read 0x%06" HWADDR_PRIx "/%u -> 0x%"
                  PRIx64 "\n", addr, size, v);
    return v;
}

static void nv18_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GNV18 *s = opaque;
    bool data;
    int bank = size == 1 ? vga_port(addr, &data) : -1;

    if (bank >= 0) {
        if (data) {
            qemu_log_mask(LOG_UNIMP, "nv18: vga%d[0x%02x] = 0x%02" PRIx64
                          "\n", bank, s->vga_index[bank], val);
            s->vga[bank][s->vga_index[bank]] = val;
        } else {
            s->vga_index[bank] = val;
        }
        return;
    }

    qemu_log_mask(LOG_UNIMP, "nv18: write 0x%06" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", addr, size, val);
    stn_le_p(s->store + addr, size, val);
}

static const MemoryRegionOps nv18_ops = {
    .read = nv18_read,
    .write = nv18_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static void nv18_realize(PCIDevice *d, Error **errp)
{
    MMI3GNV18 *s = MMI3G_NV18(d);

    pci_set_byte(d->config + PCI_INTERRUPT_PIN, 1);
    pci_set_byte(d->config + PCI_MIN_GNT, 5);
    pci_set_byte(d->config + PCI_MAX_LAT, 1);
    s->store = g_malloc0(REGS_SIZE);
    memory_region_init_io(&s->regs, OBJECT(s), &nv18_ops, s, "nv18-regs",
                          REGS_SIZE);
    memory_region_init_ram(&s->vram, OBJECT(s), "nv18-vram", VRAM_SIZE,
                           &error_fatal);
    pci_register_bar(d, 0, PCI_BASE_ADDRESS_SPACE_MEMORY, &s->regs);
    pci_register_bar(d, 1, PCI_BASE_ADDRESS_SPACE_MEMORY |
                     PCI_BASE_ADDRESS_MEM_PREFETCH, &s->vram);
}

static void nv18_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);

    k->realize = nv18_realize;
    k->vendor_id = 0x10de;
    k->device_id = 0x0187;
    k->revision = 0xa2;
    k->class_id = PCI_CLASS_DISPLAY_VGA;
}

static const TypeInfo nv18_types[] = {
    {
        .name           = TYPE_MMI3G_NV18,
        .parent         = TYPE_PCI_DEVICE,
        .instance_size  = sizeof(MMI3GNV18),
        .class_init     = nv18_class_init,
        .interfaces = (const InterfaceInfo[]) {
            { INTERFACE_CONVENTIONAL_PCI_DEVICE },
            { },
        },
    },
};

DEFINE_TYPES(nv18_types)
