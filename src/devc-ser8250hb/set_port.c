#include <stdlib.h>
#include "ser8250hb.h"

void set_port(uintptr_t port, unsigned mask, unsigned data)
{
	uint8_t c;

	if (port == 0)
		exit(1);
	c = in8(port);
	*(volatile uint8_t *)port = (c & ~mask) | (data & mask);
}
