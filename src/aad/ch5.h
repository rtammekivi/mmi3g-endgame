#ifndef AA_CH5_H
#define AA_CH5_H

#include <stddef.h>
#include <stdint.h>

#define CH5_RECORD_MAX 0x120

enum { CH5_REVERSE = 1 << 0, CH5_OUTSIDE_TEMP = 1 << 1 };

struct ch5 {
	int reverse;
	int outside_temp_raw;
	unsigned have;
};

int ch5_record(struct ch5 *c, const uint8_t *rec, size_t n);

#endif
