#include <stdio.h>
#include <string.h>
#include <hw/pci.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include "trace.h"
#include "fpga.h"

static int pci_handle;
static struct pci_dev_info pci_info;

int fpgaAttach(uint16_t vendor, uint16_t device, unsigned offset, unsigned size, unsigned bar, void **addr)
{
	void *hdl;

	if (addr != NULL) {
		if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
			TRACE_LOG(_SLOG_ERROR, "Fpga: Can't get I/O privity");
			return 4;
		}
		pci_handle = pci_attach(0);
		if (pci_handle == -1) {
			TRACE_LOG(_SLOG_ERROR, "Fpga: Can't initialize PCI");
			return 1;
		}
		memset(&pci_info, 0, sizeof(pci_info));
		pci_info.VendorId = vendor;
		pci_info.DeviceId = device;
		hdl = pci_attach_device(NULL, PCI_SEARCH_VENDEV | PCI_INIT_ALL | PCI_SHARE, 0, &pci_info);
		if (hdl == NULL) {
			TRACE_LOG(_SLOG_ERROR, "Fpga: Can't locate PCI adapter");
			if (pci_detach(pci_handle) != PCI_SUCCESS)
				TRACE_LOG(_SLOG_ERROR, "Fpga: Unable to detach from PCI");
			return 2;
		}
		if (((volatile struct pci_dev_info *)&pci_info)->BaseAddressSize[bar] != 0)
			*addr = mmap_device_memory(NULL, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS,
				pci_info.CpuBaseAddress[bar] + offset);
		if (addr == MAP_FAILED) {
			TRACE_LOG(_SLOG_ERROR, "Fpga: Can't map device memory");
			return 3;
		}
		return 0;
	}
	return 6;
}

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
