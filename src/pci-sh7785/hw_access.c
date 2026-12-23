#include "sh7785.h"

static inline uint32_t pcic_read(uint8_t *regs, unsigned off)
{
	return *(volatile uint32_t *)(regs + off);
}

static inline void pcic_write(void *off, uintptr_t regs, uint32_t val)
{
	*(volatile uint32_t *)(regs + (uintptr_t)off) = val;
}

int sh7785_read(void *hdl, unsigned bus, unsigned devfn, unsigned reg, unsigned size, void *val)
{
	struct sh7785 *h = hdl;
	unsigned dev = (devfn >> 3) & 31, func = devfn & 7;
	uint32_t addr, v;

	if (bus > 0xff || dev > 15 || func > 7)
		return -1;
	addr = (bus << 16) | (dev << 11) | (func << 8) | reg | 0x80000000;
	pcic_write((void *)PCIC_PCIPAR, (uintptr_t)h->regs, addr & ~3);
	v = pcic_read(h->regs, PCIC_PCIPDR);
	switch (size) {
	case 1:
		v >>= (addr & 3) << 3;
		*(uint8_t *)val = v;
		break;
	case 2:
		v >>= (addr & 3) << 3;
		*(uint16_t *)val = v;
		break;
	case 4:
		*(uint32_t *)val = v;
		break;
	}
	return 0;
}

int sh7785_write(void *hdl, unsigned bus, unsigned devfn, unsigned reg, unsigned size, uint32_t val)
{
	struct sh7785 *h = hdl;
	unsigned dev = (devfn >> 3) & 31, func = devfn & 7;
	uint32_t addr, old, mask, data, merged;
	uint32_t *pdr;

	if (bus > 0xff || dev > 15 || func > 7)
		return -1;
	addr = (bus << 16) | (dev << 11) | (func << 8) | reg | 0x80000000;
	pcic_write((void *)PCIC_PCIPAR, (uintptr_t)h->regs, addr & ~3);
	pdr = (uint32_t *)(h->regs + PCIC_PCIPDR);
	old = *pdr;
	switch (size) {
	case 1:
		mask = 0xff << ((addr & 3) << 3);
		break;
	case 2:
		mask = 0xffff << ((addr & 3) << 3);
		break;
	default:
		mask = 0xffffffff;
		break;
	}
	data = val;
	merged = old & ~mask;
	data <<= (addr & 3) << 3;
	data &= mask;
	merged |= data;
	*pdr = merged;
	return 0;
}
