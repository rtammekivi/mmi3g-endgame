#include <stdlib.h>
#include "ser8250hb.h"

void set_port(volatile uint8_t *port, unsigned mask, unsigned data)
{
	uint8_t c;

	if (port == NULL)
		exit(1);
	c = in8((uintptr_t)port);
	*port = (c & ~mask) | (data & mask);
}
