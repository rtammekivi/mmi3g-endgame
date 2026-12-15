#include "server.h"

struct pci_ocb {
	uint8_t r00[0x20];
	void *devs[20];
	uint8_t r70[0];
};

extern int detach_device(void *dev, struct pci_ocb *ocb, int force) __asm__("FUN_080474c0");

void *PCI_OcbCalloc(int *ctp)
{
	void *ocb;

	if (pci_verbose)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "io_open for id = %x", *ctp);
	ocb = calloc(1, sizeof(struct pci_ocb));
	if (ocb)
		return ocb;
	if (pci_verbose)
		pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: couldn't allocate %d bytes", __FUNCTION__, sizeof(struct pci_ocb));
	return 0;
}

void PCI_OcbFree(struct pci_ocb *ocb)
{
	int i;
	void **d;

	if (pci_verbose)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "io_close_ocb");
	d = ocb->devs;
	for (i = 20; i; i--) {
		void *dev = *d++;
		if (dev)
			detach_device(dev, ocb, 1);
	}
	free(ocb);
}
