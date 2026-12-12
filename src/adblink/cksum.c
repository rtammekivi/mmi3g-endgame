#include "adb.h"

static uint32_t table[256];

void cksum_init(void)
{
	uint32_t i, j, c;

	for (i = 0; i < 256; i++) {
		c = i << 24;
		for (j = 0; j < 8; j++)
			c = c & 0x80000000 ? c << 1 ^ 0x04c11db7 : c << 1;
		table[i] = c;
	}
}

uint32_t cksum_update(uint32_t crc, const void *p, size_t n)
{
	const uint8_t *d = p;

	while (n--)
		crc = crc << 8 ^ table[(crc >> 24 ^ *d++) & 0xff];
	return crc;
}

uint32_t cksum_final(uint32_t crc, uint32_t len)
{
	for (; len; len >>= 8)
		crc = crc << 8 ^ table[(crc >> 24 ^ len) & 0xff];
	return ~crc;
}
