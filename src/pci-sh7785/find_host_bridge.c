#include "server.h"

extern uint32_t pci_host_class __asm__("d_080520a4");
extern int pci_nhost_bridges __asm__("d_08052458");
extern int configure_bridge(uint8_t bus, uint8_t devfn, uint8_t secbus) __asm__("FUN_080443e0");
extern int scan_device(uint8_t bus, uint8_t secbus, uint8_t devfn) __asm__("FUN_080459a0");
extern int setup_pci2pci_bridges(uint8_t bus) __asm__("FUN_080464c0");

int find_host_bridge(uint32_t class)
{
	uint8_t dev, func, nfunc, devfn, bus;
	int8_t hdr;
	uint32_t cls;
	int status;
	int found;

	for (dev = 0, found = 0; dev < 32; dev++) {
		nfunc = 1;
		for (func = 0; func < nfunc; func++) {
			devfn = (dev << 3) | func;
			if (func == 0) {
				if (PCI_read_config8(0, devfn, 0xe, 1, &hdr))
					break;
				if (hdr < 0)
					nfunc = 8;
			}
			if ((status = PCI_read_config32(0, devfn, 8, 1, &cls))) {
				pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Read config status %x", __FUNCTION__, status);
				return -1;
			}
			if (cls == 0 || cls == 0xffffffff)
				continue;
			cls >>= 8;
			if ((cls & 0xffff00) == class || class == 0xffffffff) {
				if ((hdr & 0x7f) && class == 0x60000)
					continue;
				if (pci_verbose > 2)
					pci_slogf(SLOGC_PCI, _SLOG_INFO, "Found host bridge bus %x - devfn %x - class %x", 0, devfn, cls);
				if (found && (class == 0xffffffff && cls != pci_host_class))
					continue;
				if (configure_bridge(0, devfn, pci_last_bus))
					return -1;
				bus = pci_last_bus ? pci_last_bus - 1 : 0;
				if (scan_device(0, bus, devfn))
					return -1;
				setup_pci2pci_bridges(bus);
				if (pci_host_class == 0xffffffff)
					pci_host_class = cls;
				pci_nhost_bridges++;
				found = 1;
			}
		}
	}
	if (pci_verbose && found)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "No. Host bridges %d - Class %x", pci_nhost_bridges, pci_host_class);
	return found ? 0 : -1;
}
