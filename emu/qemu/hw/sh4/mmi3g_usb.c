/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "hw/pci/pci_device.h"
#include "hw/core/qdev-properties.h"
#include "hw/usb/hcd-ehci.h"
#include "hw/sh4/mmi3g.h"
#include "qapi/error.h"
#include "qemu/module.h"
#include "qemu/units.h"

#define ISP1561_PORTS 2

static void (*ohci_parent_pci_realize)(PCIDevice *, Error **);
static void (*ehci_parent_pci_realize)(PCIDevice *, Error **);

static void isp1561_ohci_realize(PCIDevice *dev, Error **errp)
{
    ERRP_GUARD();
    PCIIORegion *r = &dev->io_regions[0];

    ohci_parent_pci_realize(dev, errp);
    if (*errp) {
        return;
    }
    r->size = 4 * KiB;
    memory_region_set_size(r->memory, r->size);
    pci_set_long(dev->wmask + PCI_BASE_ADDRESS_0, ~(uint32_t)(r->size - 1));
    pci_set_byte(dev->config + PCI_MIN_GNT, 0x01);
    pci_set_byte(dev->config + PCI_MAX_LAT, 0x2a);
}

static void isp1561_ohci_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);

    k->vendor_id = 0x1131;
    k->device_id = 0x1561;
    ohci_parent_pci_realize = k->realize;
    k->realize = isp1561_ohci_realize;
}

static void isp1561_ehci_init(Object *obj)
{
    EHCIState *s = &PCI_EHCI(obj)->ehci;

    s->portnr = ISP1561_PORTS;
    s->caps[0x04] = ISP1561_PORTS;
    memory_region_set_size(&s->mem_ports, 4 * ISP1561_PORTS);
    memory_region_set_size(&s->mem, 256);
}

static void isp1561_ehci_realize(PCIDevice *dev, Error **errp)
{
    ERRP_GUARD();

    ehci_parent_pci_realize(dev, errp);
    if (*errp) {
        return;
    }
    pci_set_byte(dev->config + PCI_MIN_GNT, 0x02);
    pci_set_byte(dev->config + PCI_MAX_LAT, 0x10);
}

static void isp1561_ehci_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);

    k->vendor_id = 0x1131;
    k->device_id = 0x1562;
    ehci_parent_pci_realize = k->realize;
    k->realize = isp1561_ehci_realize;
    dc->hotpluggable = false;
}

void mmi3g_usb_init(PCIBus *bus, int slot)
{
    PCIDevice *ehci = pci_new_multifunction(PCI_DEVFN(slot, 2),
                                            TYPE_MMI3G_EHCI);
    const char *masterbus;

    pci_realize_and_unref(ehci, bus, &error_fatal);
    masterbus = QLIST_FIRST(&DEVICE(ehci)->child_bus)->name;
    for (int i = 0; i < ISP1561_PORTS; i++) {
        PCIDevice *ohci = pci_new_multifunction(PCI_DEVFN(slot, i),
                                                TYPE_MMI3G_OHCI);

        qdev_prop_set_string(DEVICE(ohci), "masterbus", masterbus);
        qdev_prop_set_uint32(DEVICE(ohci), "num-ports", 1);
        qdev_prop_set_uint32(DEVICE(ohci), "firstport", i);
        pci_realize_and_unref(ohci, bus, &error_fatal);
    }
}

static const TypeInfo usb_types[] = {
    {
        .name           = TYPE_MMI3G_OHCI,
        .parent         = "pci-ohci",
        .class_init     = isp1561_ohci_class_init,
    },
    {
        .name           = TYPE_MMI3G_EHCI,
        .parent         = "usb-ehci",
        .instance_init  = isp1561_ehci_init,
        .class_init     = isp1561_ehci_class_init,
    },
};

DEFINE_TYPES(usb_types)
