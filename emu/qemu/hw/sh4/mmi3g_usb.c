/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "hw/pci/pci_device.h"
#include "hw/sh4/mmi3g.h"
#include "qemu/module.h"

static void isp1561_ohci_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);

    k->vendor_id = 0x1131;
    k->device_id = 0x1561;
}

static void isp1561_ehci_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);

    k->vendor_id = 0x1131;
    k->device_id = 0x1562;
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
        .class_init     = isp1561_ehci_class_init,
    },
};

DEFINE_TYPES(usb_types)
