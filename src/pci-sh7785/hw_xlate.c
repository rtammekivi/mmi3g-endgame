#include <stdint.h>

int sh7785_xlate(void *hdl, uint64_t addr, uint64_t *out, unsigned flags)
{
	if (flags & 0x80000000) {
		if (flags & 1)
			*out = addr - 0xfe200000ULL;
		if (flags & 2)
			*out = addr;
		else if (flags & 4)
			*out = addr;
		if (flags & 8)
			*out = addr - 0xfe200000ULL;
		if (flags & 16)
			*out = addr;
	}
	if (flags & 0x40000000) {
		if (flags & 1)
			*out = addr + 0xfe200000ULL;
		if (flags & 2)
			*out = addr;
		else if (flags & 4)
			*out = addr;
		if (flags & 8)
			*out = addr + 0xfe200000ULL;
		if (flags & 16)
			*out = addr;
	}
	return 0;
}
