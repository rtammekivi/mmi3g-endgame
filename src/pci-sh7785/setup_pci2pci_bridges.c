#include "server.h"

extern int pci_nbridges __asm__("d_08052454");
extern int pci_cur_bus __asm__("d_08052474");
extern int pci_nbuses __asm__("d_08052470");
extern uint8_t pci_cardbus_bus __asm__("d_0805246a");
extern const char s_bus_devfn_dword[] __asm__("s_0804f9e8");
extern int configure_bridge(uint8_t bus, uint8_t devfn, uint8_t secbus) __asm__("FUN_080443e0");
extern int scan_device(uint8_t bus, uint8_t secbus, uint8_t devfn) __asm__("FUN_080459a0");

static int traverse_back(void)
{
	struct pci_bus *b, *c;
	struct pci_devinfo *d;
	struct pci_bridge *br;
	uint8_t max, pdevfn, cur, pbus, hdr;
	uint32_t dword;
	int i;

	max = pci_max_bus;
	cur = pci_cur_bus;
	if ((b = find_bus(cur)) == NULL) {
		pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Bus %d not found!", __FUNCTION__, cur);
		return 0;
	}
	d = b->dev;
	pbus = d->bus;
	pdevfn = d->devfn;
	if (PCI_read_config8(pbus, pdevfn, 0xe, 1, &hdr))
		return 0;
	hdr &= 0x7f;
	if (hdr == 1) {
		PCI_read_config32(pbus, pdevfn, 0x18, 1, &dword);
		dword = (dword & ~0xff) | pbus;
		dword = (dword & ~0xff00) | (cur << 8);
		if (b->child == NULL) {
			dword = (dword & ~0xff0000) | (cur << 16);
			b->sub = cur;
		} else {
			dword = (dword & ~0xff0000) | (max << 16);
			b->sub = max;
		}
		PCI_write_config32(pbus, pdevfn, 0x18, 1, &dword);
		if (pci_verbose > 2)
			pci_slogf(SLOGC_PCI, _SLOG_INFO, s_bus_devfn_dword, __FUNCTION__, pbus, pdevfn, dword);
		for (i = 0, br = pci_bridges; i < pci_nbridges; i++) {
			if (br->pri == pbus && br->devfn == pdevfn) {
				if (br->sec != cur)
					br->sec = cur;
				if (br->sub < max)
					br->sub = max;
				break;
			}
			if ((br = br->next) == NULL)
				break;
		}
	}
	pci_cur_bus = b->pri;
	if (b->pri == 0)
		pci_max_bus = 0;
	for (c = b->parent; c; c = c->parent) {
		if ((d = c->dev) == NULL) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: dev is NULL!", __FUNCTION__);
			break;
		}
		if (d->bus != pbus && c->sub < max)
			c->sub = max;
	}
	return 1;
}

int setup_pci2pci_bridges(uint8_t bus)
{
	int8_t hdr;
	uint8_t secbus;
	uint32_t cls;
	int dev, func, nfunc, i;
	unsigned devfn;
	struct pci_bridge *br;
	int ret = 0;

	secbus = 0;
	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: %d - Lastbus = %d", __FUNCTION__, bus, pci_last_bus);
	for (dev = 0; dev < 32; dev++) {
		nfunc = 1;
		for (func = 0; func < nfunc; func++) {
			devfn = (dev << 3) | func;
			pci_cur_bus = bus;
			if (PCI_read_config32(bus, devfn, 8, 1, &cls))
				break;
			if (cls == 0 || cls == 0xffffffff)
				continue;
			cls >>= 8;
			if (PCI_read_config8(bus, devfn, 0xe, 1, &hdr))
				break;
			if (func == 0 && hdr < 0)
				nfunc = 8;
			hdr &= 0x7f;
			if ((cls & 0xff0000) != 0x60000 || (hdr != 1 && hdr != 2))
				continue;
			ret = 1;
			if (hdr == 1) {
				for (i = 0, br = pci_bridges; i < pci_nbridges; i++) {
					if (br->pri == bus && br->devfn == devfn) {
						if (br->sec)
							secbus = br->sec;
						else
							secbus = pci_last_bus;
						break;
					}
					if ((br = br->next) == NULL)
						break;
				}
				if (i >= pci_nbridges) {
					if ((br->next = calloc(1, sizeof(*br))) == NULL) {
						pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Unable to allocate bridge structure", __FUNCTION__);
						return 0;
					}
					br->next->pri = bus;
					br->next->devfn = devfn;
					br->next->class = cls;
					pci_nbridges++;
					secbus = pci_last_bus;
				}
				configure_bridge(bus, devfn, secbus);
			} else {
				if (PCI_read_config8(bus, devfn, 0x19, 1, &secbus))
					break;
				if (secbus == 0) {
					if (pci_cur_bus)
						secbus = func > 1 ? pci_cardbus_bus : pci_cur_bus;
					else
						secbus = pci_last_bus;
				}
			}
			if (scan_device(bus, secbus, devfn))
				return -1;
			if (setup_pci2pci_bridges(secbus) == 0 && !traverse_back())
				return 0;
			ret = 0;
		}
		if (pci_last_bus >= pci_nbuses)
			break;
	}
	return ret;
}
