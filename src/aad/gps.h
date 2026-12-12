#ifndef AA_GPS_H
#define AA_GPS_H

#include <stddef.h>
#include <stdint.h>

#include "aa.h"

enum { GPS_REC_NMEA = 1, GPS_REC_UBX = 2 };

struct gps {
	int fix_ok;
	int num_sv;
	uint64_t utc_ms;
	uint32_t utc_itow;
	int vel_valid;
	uint32_t vel_itow;
	int32_t speed_mms;
	int32_t bearing_e6;
	struct aa_location loc;
};

int gps_record(struct gps *g, const uint8_t *rec, size_t n);
uint64_t gps_days_ms(int year, int month, int day);

#endif
