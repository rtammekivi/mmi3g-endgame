#include "server.h"

int irq_line_writable(uint8_t bus, uint8_t devfn)
{
	uint8_t orig;
	uint8_t v[2];

	if (PCI_read_config8(bus, devfn, 0x3c, 1, &orig))
		return 0;
	if ((uint8_t)(orig - 1) < 15)
		return 1;
	v[0] = 9;
	if (PCI_write_config8(bus, devfn, 0x3c, 1, &v[0]))
		return 0;
	if (PCI_read_config8(bus, devfn, 0x3c, 1, &v[1]))
		return 0;
	if (PCI_write_config8(bus, devfn, 0x3c, 1, &orig))
		return 0;
	return v[0] == v[1];
}

int same_irq_pin(uint8_t bus, uint8_t devfn)
{
	uint8_t pin, pin0;

	if (PCI_read_config8(bus, devfn, 0x3d, 1, &pin))
		return 0;
	if (PCI_read_config8(bus, devfn & 0xf8, 0x3d, 1, &pin0))
		return 0;
	return pin == pin0;
}

int not_bridge(uint8_t bus, uint8_t devfn)
{
	uint32_t class;

	if (PCI_read_config32(bus, devfn & 0xf8, 8, 1, &class))
		return -1;
	class >>= 8;
	if ((class & 0xff0000) == 0x60000)
		return 0;
	return 1;
}
