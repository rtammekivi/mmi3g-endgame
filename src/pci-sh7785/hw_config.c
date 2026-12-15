#include <sys/slog.h>
#include "server.h"
#include "sh7785.h"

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
