#include "server.h"

uint64_t bar_size(uint8_t bus, uint8_t devfn, unsigned reg, unsigned type, int is64)
{
	uint32_t orig_lo, orig_hi, val, hi;
	uint64_t size;

	hi = 0xffffffff;
	orig_hi = 0xffffffff;
	PCI_read_config32(bus, devfn, reg, 1, &orig_lo);
	if (is64)
		PCI_read_config32(bus, devfn, reg + 4, 1, &orig_hi);
	val = 0xffffffff;
	PCI_write_config32(bus, devfn, reg, 1, &val);
	if (is64)
		PCI_write_config32(bus, devfn, reg + 4, 1, &val);
	PCI_read_config32(bus, devfn, reg, 1, &val);
	size = val;
	if (is64) {
		PCI_read_config32(bus, devfn, reg + 4, 1, &hi);
		size |= (uint64_t)hi << 32;
	}
	switch (type) {
	case 1:
		size &= ~3ULL;
		break;
	case 2:
		size &= ~0xfULL;
		break;
	case 4:
		size &= ~1ULL;
		break;
	}
	if (size) {
		if (size <= 0xffff)
			size |= 0xffff0000ULL;
		if (size <= 0xffffffffULL)
			size |= 0xffffffff00000000ULL;
	}
	if (val && orig_lo && orig_hi == hi) {
		hi = 0;
		PCI_write_config32(bus, devfn, reg, 1, &hi);
		PCI_read_config32(bus, devfn, reg, 1, &hi);
	}
	PCI_write_config32(bus, devfn, reg, 1, &orig_lo);
	if (is64)
		PCI_write_config32(bus, devfn, reg + 4, 1, &orig_hi);
	if (hi == val)
		return 0x100;
	return ~size + 1;
}
