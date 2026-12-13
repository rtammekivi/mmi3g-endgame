#include "ch5.h"

#define HDR 4
#define TRAILER 2

enum { TAG_OUTSIDE_TEMP = 8, TAG_REV_GEAR = 12 };

static unsigned le16(const uint8_t *p)
{
	return p[0] | p[1] << 8;
}

static unsigned item(struct ch5 *c, int tag, const uint8_t *msg, unsigned len)
{
	unsigned changed = 0;

	if (tag == TAG_REV_GEAR && len >= 1) {
		int rev = msg[0] != 0;

		if (!(c->have & CH5_REVERSE) || rev != c->reverse)
			changed |= CH5_REVERSE;
		c->reverse = rev;
		c->have |= CH5_REVERSE;
	} else if (tag == TAG_OUTSIDE_TEMP && len >= 1) {
		if (!(c->have & CH5_OUTSIDE_TEMP) || msg[0] != c->outside_temp_raw)
			changed |= CH5_OUTSIDE_TEMP;
		c->outside_temp_raw = msg[0];
		c->have |= CH5_OUTSIDE_TEMP;
	}
	return changed;
}

int ch5_record(struct ch5 *c, const uint8_t *rec, size_t n)
{
	const uint8_t *p = rec + HDR, *end = rec + n;
	unsigned len, total = 0, changed = 0;
	int i;

	if (n < HDR)
		return -1;
	len = le16(rec + 2);
	if (rec[0])
		return len > n - HDR ? -1 : (int)item(c, rec[0], p, len);
	for (i = 0; i < rec[1] && total < len; i++) {
		unsigned ilen;

		if (end - p < HDR)
			return -1;
		ilen = le16(p + 2);
		if ((size_t)(end - p) < HDR + ilen)
			return -1;
		changed |= item(c, p[0], p + HDR, ilen);
		p += HDR + ilen + TRAILER;
		total += HDR + ilen + TRAILER;
	}
	return (int)changed;
}
