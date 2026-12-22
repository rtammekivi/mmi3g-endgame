#include <string.h>
#include <sys/mman.h>

#include "videoctrl.h"

int attachFpga(void)
{
    if (fpgaMemory != NULL)
        return 0;
    if (pciServer != 0)
        return -1;
    pciServer = pci_attach(0);
    if (pciServer == -1) {
        logError("could not attach to PCI server\n");
        return -1;
    }
    memset(&pciInfo, 0, sizeof(pciInfo));
    pciInfo.VendorId = 0x10ee;
    pciHandle = pci_attach_device(NULL, 0xfd0011, 0, &pciInfo);
    if (pciHandle != NULL) {
        fpgaMemory = mmap_device_memory(NULL, ((volatile struct pci_dev_info *)&pciInfo)->BaseAddressSize[0],
                                        PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, pciInfo.CpuBaseAddress[0]);
        if (fpgaMemory == MAP_FAILED) {
            logError("could not map device memory\n");
            return -1;
        }
    } else {
        logError("no FPGA or unable to locate FPGA\n");
        return -1;
    }
    return 0;
}
