#include "server.h"
#include <hw/pci.h>

int get_translations(void *hdl, struct pci_dev_info *info)
{
	uint64_t a;

	if (pci_hw->funcs->xlate(hdl, 0, &a, 0x80000001))
		pci_slogf(SLOGC_PCI, _SLOG_WARNING, "Translate I/O failed");
	else
		info->CpuIoTranslation = -a;
	if (pci_hw->funcs->xlate(hdl, 0, &a, 0x80000002))
		pci_slogf(SLOGC_PCI, _SLOG_WARNING, "Translate Mem failed");
	else
		info->CpuMemTranslation = -a;
	if (pci_hw->funcs->xlate(hdl, 0, &a, 0x80000008))
		pci_slogf(SLOGC_PCI, _SLOG_WARNING, "Translate ISA failed");
	else
		info->CpuIsaTranslation = -a;
	if (pci_hw->funcs->xlate(hdl, 0, &a, 0x80000010))
		pci_slogf(SLOGC_PCI, _SLOG_WARNING, "Translate Bmstr failed");
	else
		info->CpuBmstrTranslation = a;
	return 0;
}
