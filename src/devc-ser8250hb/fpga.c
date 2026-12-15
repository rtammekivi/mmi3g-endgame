#include <stdio.h>
#include <stdlib.h>
#include "ser8250hb.h"

static const struct fpga_type fpga_types[] = {
	{ { 0x0e, { 0x02, 0x00, 0x03 }, 0x07, 0x41, 0x1a, 0xff }, 0, 4 },
	{ { 0x0e, { 0x02, 0x00, 0x01 }, 0x07, 0x03, 0x5a, 0xff }, 1, 4 },
	{ { 0x0e, { 0x02, 0x00, 0x01 }, 0x07, 0x02, 0x3a, 0xff }, 1, 3 },
	{ { 0x0e, { 0x01, 0x01, 0x01 }, 0x06, 0x46, 0x2a, 0xff }, 1, 1 },
	{ { 0x0c, { 0x00, 0x00, 0x00 }, 0x05, 0x43, 0x5a, 0xff }, 1, 0 },
	{ { 0x0c, { 0x00, 0x00, 0x00 }, 0x05, 0x39, 0x3a, 0xff }, 1, 0 },
	{ { 0x0c, { 0x00, 0x00, 0x00 }, 0x05, 0x27, 0x5a, 0xff }, 1, 0 },
	{ { 0x0c, { 0x00, 0x00, 0x00 }, 0x05, 0x15, 0x4a, 0xff }, 1, 0 },
	{ { 0x0c, { 0x00, 0x00, 0x00 }, 0x05, 0x06, 0x1a, 0xff }, 1, 0 },
	{ { 0x0c, { 0x00, 0x00, 0x00 }, 0x04, 0x32, 0x3a, 0xff }, 1, 0 },
	{ { 0 } }
};

static char *info;
static char version[80];

uint8_t fpga_reg(volatile uint8_t *port, uint8_t reg)
{
	if (port == NULL)
		exit(1);
	*port = reg;
	return *port;
}

char *fpga_info(volatile uint8_t *port)
{
	if (info == NULL) {
		info = malloc(16);
		if (info == NULL)
			return NULL;
		info[0] = fpga_reg(port, 0);
		info[1] = fpga_reg(port, 1);
		info[2] = fpga_reg(port, 2);
		info[3] = fpga_reg(port, 3);
		info[4] = fpga_reg(port, 4);
		info[5] = fpga_reg(port, 5);
		info[6] = fpga_reg(port, 6);
		info[7] = fpga_reg(port, 7);
	}
	return info;
}

char *fpga_version(volatile uint8_t *port)
{
	if (fpga_info(port) == NULL)
		return NULL;
	snprintf(version, sizeof(version) - 1, "Mod:%02X Date:%02X%02X%02X Ver:%d.%d.%d",
		(uint8_t)info[0], (uint8_t)info[4], (uint8_t)info[5], (uint8_t)info[6],
		(uint8_t)info[1], (uint8_t)info[2], (uint8_t)info[3]);
	return version;
}

const struct fpga_type *fpga_type(volatile uint8_t *port, unsigned major, unsigned minor)
{
	const struct fpga_type *t = fpga_types;
	const struct fpga_id *id;

	if (fpga_info(port) == NULL)
		return NULL;
	id = (const struct fpga_id *)info;
	for (; t->id.year; t++)
		if (id->mod == t->id.mod && id->day == t->id.day && id->month == t->id.month && id->year == t->id.year)
			return t;
	if (major && id->ver[0] == major && id->ver[1] >= minor)
		return fpga_types;
	return NULL;
}
