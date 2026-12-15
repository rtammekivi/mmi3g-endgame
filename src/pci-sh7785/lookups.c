#include "server.h"

struct pci_devinfo *find_class(uint32_t class, int index)
{
	struct pci_devinfo *d;
	int n = 0;

	for (d = pci_devices; d; d = d->next) {
		if (d->class == class) {
			if (n == index)
				return d;
			n++;
		}
	}
	return 0;
}

struct pci_devinfo *find_device_masked(unsigned vendor, unsigned device, unsigned vmask, unsigned dmask, unsigned r115)
{
	struct pci_devinfo *d;

	for (d = pci_devices; d; d = d->next)
		if ((d->vendor & vmask) == vendor && (d->device & dmask) == device && d->r115 == r115)
			return d;
	return 0;
}

struct pci_devinfo *find_busdev(uint8_t bus, uint8_t devfn)
{
	struct pci_devinfo *d;

	for (d = pci_devices; d; d = d->next)
		if (d->bus == bus && d->devfn == devfn)
			return d;
	return 0;
}
