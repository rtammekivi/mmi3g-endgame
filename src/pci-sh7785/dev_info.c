#include "server.h"
#include <hw/pci.h>

void get_dev_info(struct pci_dev_info *info, struct pci_devinfo *d)
{
	uint8_t irq;

	info->DeviceId = d->device;
	info->VendorId = d->vendor;
	info->Class = d->class;
	info->BusNumber = d->bus;
	info->DevFunc = d->devfn;
	info->Revision = d->revision;
	info->SubsystemId = d->subdevice;
	info->SubsystemVendorId = d->subvendor;
	PCI_read_config8(d->bus, d->devfn, 0x3c, 1, &irq);
	if (irq != d->irq)
		d->irq = irq;
	info->Irq = d->irq;
}
