#include "avcc.h"

#include <string.h>

static size_t sets(const uint8_t *rec, size_t len, size_t *at, unsigned count, uint8_t *out, size_t cap, size_t n)
{
	static const uint8_t start[4] = { 0, 0, 0, 1 };

	while (count--) {
		size_t k;

		if (*at + 2 > len)
			return 0;
		k = (size_t)rec[*at] << 8 | rec[*at + 1];
		*at += 2;
		if (!k || *at + k > len || n + 4 + k > cap)
			return 0;
		memcpy(out + n, start, 4);
		memcpy(out + n + 4, rec + *at, k);
		*at += k;
		n += 4 + k;
	}
	return n;
}

size_t avcc_annexb(const uint8_t *rec, size_t len, uint8_t *out, size_t cap)
{
	size_t at = 6, n;
	unsigned count;

	if (len < 7 || rec[0] != 1 || !(rec[5] & 0x1f))
		return 0;
	n = sets(rec, len, &at, rec[5] & 0x1f, out, cap, 0);
	if (!n || at >= len)
		return 0;
	count = rec[at++];
	return count ? sets(rec, len, &at, count, out, cap, n) : 0;
}
