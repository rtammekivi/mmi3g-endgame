#include <sys/neutrino.h>
#include <sys/slog.h>
#include "server.h"
#include "sh7785.h"

extern int pci_default_board;
extern uint8_t dev_present[16][4] __asm__("d_080525b8");
extern int pci_irq_level[16][8] __asm__("d_080527fc");

uint32_t hw_cfg_read(struct sh7785 *h, uint32_t devfn, uint32_t reg, int size)
{
	uint32_t addr = devfn | reg | 0x80000000;
	uint32_t v, ret = 0;

	if (h == NULL)
		return ret;
	PCIC_REG32(h, PCIC_PCIPAR) = addr & ~3;
	v = in32((uintptr_t)h->regs + PCIC_PCIPDR);
	if (size == 1) {
		v >>= (addr & 3) << 3;
		v &= 0xff;
	} else if (size == 2) {
		v >>= (addr & 3) << 3;
		v &= 0xffff;
	}
	ret = v;
	return ret;
}

void hw_cfg_write(struct sh7785 *h, uint32_t devfn, uint32_t reg, uint32_t val, int size)
{
	uint32_t addr = devfn | reg | 0x80000000;
	uint32_t old, mask;

	if (h == NULL)
		return;
	PCIC_REG32(h, PCIC_PCIPAR) = addr & ~3;
	old = in32((uintptr_t)h->regs + PCIC_PCIPDR);
	switch (size) {
	case 1:
		mask = 0xff << ((addr & 3) << 3);
		val <<= (addr & 3) << 3;
		break;
	case 2:
		mask = 0xffff << ((addr & 3) << 3);
		val <<= (addr & 3) << 3;
		break;
	default:
		mask = 0xffffffff;
		break;
	}
	val = (old & ~mask) | (val & mask);
	out32((uintptr_t)h->regs + PCIC_PCIPDR, val);
}

void hw_set_bar(struct sh7785 *h, uint32_t devfn, uint32_t val, int bar, int mem)
{
	uint32_t cmd = hw_cfg_read(h, devfn, 4, 2);

	if (mem) {
		hw_cfg_write(h, devfn, bar * 4 + 0x10, val, 4);
		hw_cfg_write(h, devfn, 4, cmd | 2, 2);
	} else {
		hw_cfg_write(h, devfn, bar * 4 + 0x10, val, 4);
		hw_cfg_write(h, devfn, 4, cmd | 1, 2);
	}
}

int hw_probe_device(struct sh7785 *h, uint8_t dev, uint8_t func)
{
	uint32_t devfn, vid, did;
	uintptr_t status;

	if (h == NULL)
		return 0;
	status = (uintptr_t)h->regs + 6;
	out16(status, 0xfa60);
	devfn = (dev << 11) | (func << 8);
	vid = hw_cfg_read(h, devfn, 0, 2);
	if ((in16(status) >> 13) & 1)
		return 0;
	did = hw_cfg_read(h, devfn, 2, 2);
	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d.%d vid:%04x did:%04x", dev, func, vid, did);
	return 1;
}

uint32_t hw_size_align(uint32_t size)
{
	uint32_t b = 16;

	if (size == 0)
		return 0;
	for (; !(size & b); b += b)
		;
	return b;
}

int sh7785_scan(struct sh7785 *h)
{
	uint32_t dev, top, best, best_devfn, best_bar, base;
	uint32_t func, bar, v, size, sz;
	uint32_t i, j, k, n;

	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: scan for devices");
	i = 0;
	do {
		if (hw_probe_device(h, i, 0)) {
			dev_present[i][0] = 1;
			if ((uint8_t)(hw_cfg_read(h, i << 11, 12, 4) >> 16)) {
				for (j = 1; j <= 3; j++) {
					if (hw_probe_device(h, i, j))
						dev_present[i][j] = 1;
					else
						dev_present[i][j] = 0;
				}
			}
		} else {
			for (j = 0; j <= 3; j++)
				dev_present[i][j] = 0;
		}
	} while (++i <= 15);

	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: allocate memory and I/O");
	best_devfn = 0;
	best_bar = 0;
	for (dev = (pci_default_board == 0); dev <= 15; dev++) {
		for (func = 0; func <= 3; func++) {
			if (!dev_present[dev][func])
				break;
			for (bar = 0; bar <= 5; bar++)
				hw_cfg_write(h, dev << 11 | func << 8, 16 + bar * 4, 0xffffffff, 4);
		}
	}
	top = 0x200000;
	for (;;) {
		best = 0;
		if (pci_default_board == 0)
			dev = 1;
		else
			dev = 0;
		for (; dev <= 15; dev++) {
			for (func = 0; func <= 3; func++) {
				if (!dev_present[dev][func])
					break;
				for (bar = 0; bar <= 5; bar++) {
					v = hw_cfg_read(h, dev << 11 | func << 8, 16 + bar * 4, 4);
					if (v && (v & 0xf0000001) == 0xf0000001) {
						sz = hw_size_align(v);
						if (sz > best) {
							best = sz;
							best_devfn = dev << 11 | func << 8;
							best_bar = bar;
						}
					}
				}
			}
		}
		if (best == 0)
			break;
		size = best;
		if (size <= 0xfff)
			best = 0x1000;
		top -= best;
		hw_set_bar(h, best_devfn, top, best_bar, 0);
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d:%d:%d addr:%08x size:%08x I/O",
		    (best_devfn >> 11) & 15, (best_devfn >> 8) & 7, best_bar, top, size);
	}
	if (pci_default_board) {
		size = 0;
	} else {
		InterruptDisable();
		hw_cfg_write(h, 0, 16, 0xffffffff, 4);
		size = hw_size_align(hw_cfg_read(h, 0, 16, 4));
		hw_set_bar(h, 0, 0xc0000000, 0, 1);
		InterruptEnable();
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: 0:0:0 addr:%08x size:%08x MEM", 0xc0000000, size);
	}
	top = 0xe0000000;
	base = 0xc0000000 + size;
	for (;;) {
		best = 0;
		if (pci_default_board == 0)
			dev = 1;
		else
			dev = 0;
		for (; dev <= 15; dev++) {
			for (func = 0; func <= 3; func++) {
				if (!dev_present[dev][func])
					break;
				for (bar = 0; bar <= 5; bar++) {
					v = hw_cfg_read(h, dev << 11 | func << 8, 16 + bar * 4, 4);
					if (v && (v & 0xf0000000) == 0xf0000000 && (v & 1) == 0) {
						sz = hw_size_align(v);
						if (sz > best) {
							best = sz;
							best_devfn = dev << 11 | func << 8;
							best_bar = bar;
						}
					}
				}
			}
		}
		if (best == 0)
			break;
		size = best;
		if (size <= 0xfff)
			best = 0x1000;
		if (top - best < base) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "ERROR: PCI MEM space %d:%d:%d cannot be mapped\n",
			    (best_devfn >> 11) & 15, (best_devfn >> 8) & 7, best_bar);
			break;
		}
		top -= best;
		hw_set_bar(h, best_devfn, top, best_bar, 1);
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d:%d:%d addr:%08x size:%08x MEM",
		    (best_devfn >> 11) & 15, (best_devfn >> 8) & 7, best_bar, top, size);
	}
	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: configure latency timers");
	for (k = 0; k <= 15; k++) {
		for (n = 0; n <= 3; n++) {
			if (!dev_present[k][n])
				break;
			if (pci_irq_level[k][n]) {
				hw_cfg_write(h, k << 11 | n << 8, 13, pci_irq_level[k][n], 1);
				pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d:%d lat:%d", k, n, (uint8_t)pci_irq_level[k][n]);
			}
		}
	}
	return 0;
}
