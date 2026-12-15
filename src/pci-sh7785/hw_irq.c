#include "sh7785.h"

extern int pci_irq[16][8] __asm__("d_080525fc");

int sh7785_irq(void *hdl, unsigned bus, unsigned devfn, int *irq, int *nirq)
{
	int i = pci_irq[(devfn >> 3) & 15][devfn & 7];

	if (i >= 0) {
		*nirq = 1;
		*irq = i;
		return 0;
	}
	*nirq = 0;
	return -1;
}

int sh7785_hook_18(void *hdl)
{
	return 0;
}

int sh7785_fast_b2b(void *hdl, unsigned bus, unsigned devfn, const uint8_t *p)
{
	struct sh7785 *h = hdl;

	if (p[3])
		*(volatile uint32_t *)(h->regs + 4) |= 0x200;
	return 0;
}

int sh7785_hook_1c(void *hdl)
{
	return 0;
}
