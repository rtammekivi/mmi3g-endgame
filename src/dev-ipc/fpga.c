#include <string.h>
#include <hw/pci.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include "trace.h"
#include "fpga.h"

extern int pciHandle __asm__("d_08051f78");
extern struct pci_dev_info pciInfo __asm__("d_08051f7c");

int fpgaAttach(unsigned short vendorId, unsigned short deviceId, unsigned offset, unsigned size, unsigned bar,
               void **base)
{
    void *hdl;

    if (base != NULL) {
        if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
            TRACE_ERROR("Fpga: Can't get I/O privity");
            return 4;
        }
        pciHandle = pci_attach(0);
        if (pciHandle == -1) {
            TRACE_ERROR("Fpga: Can't initialize PCI");
            return 1;
        }
        memset(&pciInfo, 0, sizeof(pciInfo));
        pciInfo.VendorId = vendorId;
        pciInfo.DeviceId = deviceId;
        hdl = pci_attach_device(NULL, PCI_SEARCH_VENDEV | PCI_INIT_ALL | PCI_SHARE, 0, &pciInfo);
        if (hdl == NULL) {
            TRACE_ERROR("Fpga: Can't locate PCI adapter");
            if (pci_detach(pciHandle) != PCI_SUCCESS)
                TRACE_ERROR("Fpga: Unable to detach from PCI");
            return 2;
        }
        if (((volatile struct pci_dev_info *)&pciInfo)->BaseAddressSize[bar] != 0)
            *base = mmap_device_memory(NULL, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS,
                                       pciInfo.CpuBaseAddress[bar] + offset);
        if (base == MAP_FAILED) {
            TRACE_ERROR("Fpga: Can't map device memory");
            return 3;
        }
        return 0;
    }
    return 6;
}

int fpgaInterrupt(void)
{
    return pciInfo.Irq;
}
