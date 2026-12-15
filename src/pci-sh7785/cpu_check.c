#include <sys/slog.h>
#include "server.h"
#include "sh7785.h"

int detect_cpu(void)
{
	uint32_t pvr, prr;

	if ((sh_cpu = sh_cpu_identify(&pvr, &prr)) != NULL) {
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "CPU detected: %s", sh_cpu->name);
		return 1;
	}
	pci_slogf(SLOGC_PCI, 10, "could not determine CPU type [PVR=%x, PRR=%x]", pvr, prr);
	return 0;
}

int check_pcicr(uint32_t pcicr)
{
	int fto = !(pcicr & 0x400);

	if (fto) {
		pci_slogf(SLOGC_PCI, _SLOG_ERROR, "PCICR=0x%x violates SH778x limitation (FTO=0)", pcicr);
		return 0;
	}
	if ((pcicr & 0xe00) == 0xe00) {
		int lim = !(sh_cpu->flags & 0x800);

		if (lim) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "PCICR=0x%x violates SH778x limitation (PFCS,FTO,PFE=1,1,1)",
			    pcicr);
			return 0;
		}
	}
	return 1;
}
