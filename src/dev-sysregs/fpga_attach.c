#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <hw/pci.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

int fpga_attach(void **handle, uint16_t vendor, uint16_t device, area_t *area)
{
    int ret = -1;
    uint32_t phys;
    void *vaddr = MAP_FAILED;

    if (handle == NULL) {
        hb_error("No place for pci handle");
        return -1;
    }
    if (vendor != 0xffff && device != 0xffff) {
        memset(&pci_info, 0, sizeof(pci_info));
        pci_info.dev.VendorId = vendor;
        pci_info.dev.DeviceId = device;
        pci_handle = pci_attach_device(NULL, PCI_INIT_ALL | PCI_SHARE | 0x20, 0, &pci_info.dev);
        if (pci_handle != NULL) {
            for (; area != NULL; area = area->next) {
                if (ret == 0)
                    break;
                phys = area->base + pci_info.dev.CpuBaseAddress[0];
                vaddr = mmap_device_memory(NULL, area->size, PROT_READ | PROT_WRITE | PROT_NOCACHE,
                                           MAP_SHARED | MAP_PHYS, phys);
                if (vaddr == MAP_FAILED)
                    break;
                area->vaddr = (uintptr_t)vaddr;
            }
            if (vaddr != MAP_FAILED)
                ret = 0;
            if (ret == 0) {
                *handle = pci_handle;
            } else {
                if (area != NULL)
                    hb_error("Can't map PCI-Device memory 0x%08X (Size 0x%08X)", area->base, area->size);
                else
                    hb_error("Can't map PCI-Device memory, no area");
                if (pci_detach_device(pci_handle) != 0)
                    hb_error("pci_detach_device failed");
            }
        } else {
            hb_error("Can't attach PCI-Device");
        }
    }
    return ret;
}
