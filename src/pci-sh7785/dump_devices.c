#include "server.h"

extern int pci_nbuses __asm__("d_08052470");

void dump_devices(void)
{
	int bus, dev, func, nfunc;
	uint32_t id;
	uint16_t vendor, device;
	int8_t hdr;

	for (bus = 0; bus < pci_nbuses; bus++) {
		for (dev = 0; dev < 32; dev++) {
			nfunc = 1;
			for (func = 0; func < nfunc; func++) {
				uint8_t devfn = (dev << 3) | func;

				if (PCI_read_config32(bus, devfn, 8, 1, &id))
					break;
				if (id == 0 || id == 0xffffffff)
					continue;
				id >>= 8;
				if (func == 0) {
					if (PCI_read_config8(bus, devfn, 0xe, 1, &hdr))
						break;
					if (hdr < 0)
						nfunc = 8;
				}
				PCI_read_config32(bus, devfn, 0, 1, &id);
				vendor = id;
				device = id >> 16;
				pci_slogf(SLOGC_PCI, _SLOG_INFO, "Bus %d - Dev %d - Func %d - Vend %x - Device %x",
				    bus, dev, func, vendor, device);
			}
		}
	}
}
