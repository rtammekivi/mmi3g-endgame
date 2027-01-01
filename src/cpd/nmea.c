#include "nmea.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

static void angle(char *out, size_t cap, int32_t e7, int digits, const char *signs)
{
	uint32_t a = e7 < 0 ? 0u - (uint32_t)e7 : (uint32_t)e7;
	uint32_t minutes = (uint32_t)((uint64_t)(a % 10000000u) * 60 / 1000);

	snprintf(out, cap, "%0*u%02u.%04u,%c", digits, (unsigned)(a / 10000000u), (unsigned)(minutes / 10000),
		 (unsigned)(minutes % 10000), signs[e7 < 0]);
}

static int sentence(char *out, size_t cap, const char *body)
{
	const char *p;
	unsigned sum = 0;
	int n;

	for (p = body; *p; p++)
		sum ^= (unsigned char)*p;
	n = snprintf(out, cap, "$%s*%02X\r\n", body, sum);
	return n > 0 && (size_t)n < cap ? n : -1;
}

int nmea_fix(const struct aa_location *loc, int satellites, char *out, size_t cap)
{
	char lat[20], lon[20], body[120], speed[16] = "", course[16] = "";
	time_t t = (time_t)(loc->time_ms / 1000);
	unsigned hdop = 10;
	struct tm tm;
	int n, m, alt = loc->has & AA_LOC_ALTITUDE ? loc->altitude_cm / 10 : 0;

	if (!loc->time_ms || !gmtime_r(&t, &tm))
		return -1;
	if (loc->has & AA_LOC_ACCURACY)
		hdop = loc->accuracy_mm / 500;
	hdop = hdop < 5 ? 5 : hdop > 500 ? 500 : hdop;
	if (loc->has & AA_LOC_SPEED) {
		unsigned knots = (unsigned)((uint64_t)(loc->speed_mms < 0 ? 0 : loc->speed_mms) * 19438 / 1000000);

		snprintf(speed, sizeof(speed), "%u.%u", knots / 10, knots % 10);
	}
	if (loc->has & AA_LOC_BEARING) {
		int deg = (int)((loc->bearing_e6 / 100000 % 3600 + 3600) % 3600);

		snprintf(course, sizeof(course), "%d.%d", deg / 10, deg % 10);
	}
	angle(lat, sizeof(lat), loc->lat_e7, 2, "NS");
	angle(lon, sizeof(lon), loc->lon_e7, 3, "EW");
	snprintf(body, sizeof(body), "GPGGA,%02d%02d%02d.00,%s,%s,1,%02d,%u.%u,%s%d.%d,M,0.0,M,,", tm.tm_hour,
		 tm.tm_min, tm.tm_sec, lat, lon, satellites < 0 ? 0 : satellites > 99 ? 99 : satellites, hdop / 10,
		 hdop % 10, alt < 0 ? "-" : "", (alt < 0 ? -alt : alt) / 10, (alt < 0 ? -alt : alt) % 10);
	n = sentence(out, cap, body);
	if (n < 0)
		return -1;
	snprintf(body, sizeof(body), "GPRMC,%02d%02d%02d.00,A,%s,%s,%s,%s,%02d%02d%02d,,", tm.tm_hour, tm.tm_min,
		 tm.tm_sec, lat, lon, speed, course, tm.tm_mday, tm.tm_mon + 1, tm.tm_year % 100);
	m = sentence(out + n, cap - n, body);
	return m < 0 ? -1 : n + m;
}
