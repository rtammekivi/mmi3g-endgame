#include <string.h>

#include "ch5.h"

#define HDR 4
#define TRAILER 2

enum { TAG_WHEELS = 2, TAG_DIRECTION = 3, TAG_OUTSIDE_TEMP = 8, TAG_REV_GEAR = 12 };

static unsigned le16(const uint8_t *p)
{
	return p[0] | p[1] << 8;
}

static unsigned raw(struct ch5 *c, int tag, const uint8_t *msg, unsigned len)
{
	unsigned n = len < CH5_RAW_MAX ? len : CH5_RAW_MAX;

	if (tag < 0 || tag >= CH5_TAGS)
		return 0;
	if (!(c->seen & 1u << tag)) {
		c->seen |= 1u << tag;
		c->raw_new |= 1u << tag;
	} else if (n == c->raw_len[tag] && !memcmp(c->raw[tag], msg, n))
		return 0;
	memcpy(c->raw[tag], msg, n);
	c->raw_len[tag] = n;
	c->raw_changed |= 1u << tag;
	return CH5_RAW;
}

static unsigned set_reverse(struct ch5 *c)
{
	int rev = c->reverse_gear || c->backwards;
	unsigned changed = !(c->have & CH5_REVERSE) || rev != c->reverse ? CH5_REVERSE : 0;

	c->reverse = rev;
	c->have |= CH5_REVERSE;
	return changed;
}

static unsigned item(struct ch5 *c, int tag, unsigned sub, const uint8_t *msg, unsigned len, const uint8_t *end)
{
	unsigned changed = raw(c, tag, msg, len), i;

	if (tag == TAG_REV_GEAR && len >= 1) {
		c->reverse_gear = msg[0] != 0;
		changed |= set_reverse(c);
	} else if (tag == TAG_WHEELS && len == 8 && end - msg >= 10) {
		for (i = 0; i < 4; i++)
			c->wheel[i] = le16(msg + 2 * i);
		c->wheel_mask = sub;
		c->wheel_ts = le16(msg + len);
		changed |= CH5_WHEEL;
	} else if (tag == TAG_DIRECTION && len >= 1 && len <= 4) {
		c->backwards = memchr(msg, 2, len) != NULL;
		changed |= set_reverse(c);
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
		return len > n - HDR ? -1 : (int)item(c, rec[0], rec[1], p, len, end);
	for (i = 0; i < rec[1] && total < len; i++) {
		unsigned ilen;

		if (end - p < HDR)
			return -1;
		ilen = le16(p + 2);
		if ((size_t)(end - p) < HDR + ilen)
			return -1;
		changed |= item(c, p[0], p[1], p + HDR, ilen, end);
		p += HDR + ilen + TRAILER;
		total += HDR + ilen + TRAILER;
	}
	return (int)changed;
}
