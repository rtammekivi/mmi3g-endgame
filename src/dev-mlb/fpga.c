#include "fpga.h"
#include <hw/pci.h>

extern int pci_handle;
extern struct pci_dev_info pci_info;

int fpgaDetach(void)
{
	if (pci_detach(pci_handle) != PCI_SUCCESS)
		return -1;
	return 0;
}

int fpgaGetIrq(void)
{
	return pci_info.Irq;
}
