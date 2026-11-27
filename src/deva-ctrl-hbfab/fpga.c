#include <stdio.h>
#include <string.h>
#include <sys/neutrino.h>
#include <hw/pci.h>
#include "fpga.h"

int phdl;
struct pci_dev_info pci_info;
uint32_t cardBaseAddresses[6];
uint32_t PCIBaseAddress0;

int fpgaAttach(unsigned short vendor, unsigned short device)
{
    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1)
        return 4;
    phdl = pci_attach(0);
    if (phdl == -1)
        return 1;
    memset(&pci_info, 0, sizeof(pci_info));
    pci_info.VendorId = vendor;
    pci_info.DeviceId = device;
    if (pci_attach_device(NULL, PCI_SHARE | PCI_SEARCH_VENDEV | PCI_INIT_ALL, 0, &pci_info) == NULL) {
        if (pci_detach(phdl) == PCI_SUCCESS)
            printf("pci_detach() returned == PCI_SUCCESS\n");
        return 2;
    }
    return 0;
}

void fpgaDetach(void)
{
    pci_detach(phdl);
}
