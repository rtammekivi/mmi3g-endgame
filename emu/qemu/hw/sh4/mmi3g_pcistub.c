/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qapi/error.h"
#include "hw/pci/pci_device.h"
#include "hw/core/qdev-properties.h"
#include "hw/sh4/mmi3g.h"
#include "qemu/module.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(MMI3GPCIStub, MMI3G_PCI_STUB)

#define NR_BARS 3

typedef struct {
    MMI3GPCIStub *s;
    int n;
    uint8_t *store;
} StubBar;

struct MMI3GPCIStub {
    PCIDevice parent_obj;

    char *name;
    uint16_t vendor, device;
    uint32_t class, bar_size[NR_BARS], ram_bars, io_bars;
    MemoryRegion bar[NR_BARS];
    StubBar bars[NR_BARS];
};

static uint64_t stub_read(void *opaque, hwaddr addr, unsigned size)
{
    StubBar *b = opaque;
    uint64_t v = ldn_le_p(b->store + addr, size);

    qemu_log_mask(LOG_UNIMP, "%s: bar%d read 0x%06" HWADDR_PRIx "/%u -> 0x%"
                  PRIx64 "\n", b->s->name, b->n, addr, size, v);
    return v;
}

static void stub_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    StubBar *b = opaque;

    qemu_log_mask(LOG_UNIMP, "%s: bar%d write 0x%06" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", b->s->name, b->n, addr, size, val);
    stn_le_p(b->store + addr, size, val);
}

static const MemoryRegionOps stub_ops = {
    .read = stub_read,
    .write = stub_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static void stub_realize(PCIDevice *d, Error **errp)
{
    MMI3GPCIStub *s = MMI3G_PCI_STUB(d);

    pci_config_set_vendor_id(d->config, s->vendor);
    pci_config_set_device_id(d->config, s->device);
    pci_config_set_class(d->config, s->class >> 8);
    pci_config_set_prog_interface(d->config, s->class & 0xff);
    pci_set_byte(d->config + PCI_INTERRUPT_PIN, 1);
    for (int i = 0; i < NR_BARS; i++) {
        StubBar *b = &s->bars[i];
        bool io = s->io_bars & (1u << i);

        if (!s->bar_size[i]) {
            continue;
        }
        b->s = s;
        b->n = i;
        if (s->ram_bars & (1u << i)) {
            memory_region_init_ram(&s->bar[i], OBJECT(s), s->name,
                                   s->bar_size[i], &error_fatal);
        } else {
            b->store = g_malloc0(s->bar_size[i]);
            memory_region_init_io(&s->bar[i], OBJECT(s), &stub_ops, b,
                                  s->name, s->bar_size[i]);
        }
        pci_register_bar(d, i, io ? PCI_BASE_ADDRESS_SPACE_IO
                                  : PCI_BASE_ADDRESS_SPACE_MEMORY,
                         &s->bar[i]);
    }
}

static const Property stub_properties[] = {
    DEFINE_PROP_STRING("name", MMI3GPCIStub, name),
    DEFINE_PROP_UINT16("vendor", MMI3GPCIStub, vendor, 0),
    DEFINE_PROP_UINT16("device", MMI3GPCIStub, device, 0),
    DEFINE_PROP_UINT32("class", MMI3GPCIStub, class, 0xff0000),
    DEFINE_PROP_UINT32("bar0", MMI3GPCIStub, bar_size[0], 0),
    DEFINE_PROP_UINT32("bar1", MMI3GPCIStub, bar_size[1], 0),
    DEFINE_PROP_UINT32("bar2", MMI3GPCIStub, bar_size[2], 0),
    DEFINE_PROP_UINT32("ram-bars", MMI3GPCIStub, ram_bars, 0),
    DEFINE_PROP_UINT32("io-bars", MMI3GPCIStub, io_bars, 0),
};

static void stub_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);
    DeviceClass *dc = DEVICE_CLASS(klass);

    k->realize = stub_realize;
    device_class_set_props(dc, stub_properties);
}

static const TypeInfo stub_types[] = {
    {
        .name           = TYPE_MMI3G_PCI_STUB,
        .parent         = TYPE_PCI_DEVICE,
        .instance_size  = sizeof(MMI3GPCIStub),
        .class_init     = stub_class_init,
        .interfaces = (const InterfaceInfo[]) {
            { INTERFACE_CONVENTIONAL_PCI_DEVICE },
            { },
        },
    },
};

DEFINE_TYPES(stub_types)
