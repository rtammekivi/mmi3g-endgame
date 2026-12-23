#ifndef AA_CH5_H
#define AA_CH5_H

#include <stddef.h>
#include <stdint.h>

#define CH5_RECORD_MAX 0x120

enum { CH5_REVERSE = 1 << 0, CH5_OUTSIDE_TEMP = 1 << 1, CH5_RAW = 1 << 2, CH5_WHEEL = 1 << 3 };

#define CH5_TAGS 32
#define CH5_RAW_MAX 16

struct ch5 {
	int reverse;
	int reverse_gear;
	int backwards;
	int outside_temp_raw;
	unsigned wheel_mask;
	uint16_t wheel[4];
	uint16_t wheel_ts;
	unsigned have;
	unsigned seen;
	unsigned raw_new;
	unsigned raw_changed;
	uint8_t raw[CH5_TAGS][CH5_RAW_MAX];
	uint8_t raw_len[CH5_TAGS];
};

int ch5_record(struct ch5 *c, const uint8_t *rec, size_t n);

#endif
