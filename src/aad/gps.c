#include "gps.h"

#include <string.h>

#define REC_HDR 16
#define UBX_HDR 8

static uint32_t le32(const uint8_t *p)
{
	return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static uint16_t le16(const uint8_t *p)
{
	return p[0] | p[1] << 8;
}

uint64_t gps_days_ms(int year, int month, int day)
{
	int y = month <= 2 ? year - 1 : year;
	int era = y / 400, yoe = y - era * 400;
	int doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
	int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;

	return (uint64_t)(era * 146097 + doe - 719468) * 86400000;
}

static int itow_near(uint32_t a, uint32_t b)
{
	int32_t d = (int32_t)(a - b);

	return d >= -1000 && d <= 1000;
}

static int ubx(struct gps *g, int cls, int id, const uint8_t *p, size_t n)
{
	uint32_t itow;

	if (cls != 0x01 || n < 4)
		return 0;
	itow = le32(p);
	switch (id) {
	case 0x06:
		if (n < 48)
			return 0;
		g->fix_ok = p[10] >= 2 && p[10] <= 4 && (p[11] & 1);
		g->num_sv = p[47];
		return 0;
	case 0x12:
		if (n < 36)
			return 0;
		g->vel_valid = 1;
		g->vel_itow = itow;
		g->speed_mms = (int32_t)le32(p + 20) * 10;
		g->bearing_e6 = (int32_t)le32(p + 24) * 10;
		return 0;
	case 0x21:
		if (n < 20 || !(p[19] & 4))
			return 0;
		g->utc_itow = itow;
		g->utc_ms = gps_days_ms(le16(p + 12), p[14], p[15]) +
			    ((p[16] * 60 + p[17]) * 60 + p[18]) * (uint64_t)1000 + (int32_t)le32(p + 8) / 1000000;
		return 0;
	case 0x02:
		if (n < 28 || !g->fix_ok)
			return 0;
		memset(&g->loc, 0, sizeof(g->loc));
		g->loc.lon_e7 = (int32_t)le32(p + 4);
		g->loc.lat_e7 = (int32_t)le32(p + 8);
		g->loc.altitude_cm = (int32_t)le32(p + 16) / 10;
		g->loc.accuracy_mm = le32(p + 20);
		g->loc.has = AA_LOC_ACCURACY | AA_LOC_ALTITUDE;
		if (g->vel_valid && itow_near(itow, g->vel_itow)) {
			g->loc.speed_mms = g->speed_mms;
			g->loc.bearing_e6 = g->bearing_e6;
			g->loc.has |= AA_LOC_SPEED | AA_LOC_BEARING;
		}
		if (g->utc_ms)
			g->loc.time_ms = g->utc_ms + (int32_t)(itow - g->utc_itow);
		return 1;
	}
	return 0;
}

int gps_record(struct gps *g, const uint8_t *rec, size_t n)
{
	const uint8_t *p = rec + REC_HDR;
	size_t len, ulen;

	if (n < REC_HDR)
		return -1;
	len = le32(rec);
	if (len > n - REC_HDR)
		return -1;
	if (le16(rec + 4) != GPS_REC_UBX)
		return 0;
	if (len < UBX_HDR)
		return -1;
	ulen = le16(p + 4);
	if (ulen > len - UBX_HDR)
		return -1;
	return ubx(g, p[2], p[3], p + UBX_HDR, ulen);
}
