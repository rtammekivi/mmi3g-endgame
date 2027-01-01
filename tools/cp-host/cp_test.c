#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "avcc.h"
#include "iap2/iap2_wire.h"
#include "nav.h"
#include "nmea.h"
#include "route.h"
#include "voice.h"

static int failed;

static void check(int ok, const char *what)
{
	printf("%s %s\n", ok ? "ok  " : "FAIL", what);
	failed |= !ok;
}

static void test_avcc(void)
{
	static const uint8_t rec[] = { 1, 100, 0, 31, 0xff, 0xe1, 0, 4, 0x67, 100, 0, 31, 1, 0, 2, 0x68, 0xee };
	static const uint8_t want[] = { 0, 0, 0, 1, 0x67, 100, 0, 31, 0, 0, 0, 1, 0x68, 0xee };
	uint8_t out[64];
	size_t i, bad = 0;

	check(avcc_annexb(rec, sizeof(rec), out, sizeof(out)) == sizeof(want) && !memcmp(out, want, sizeof(want)),
	      "avcC to Annex B");
	for (i = 0; i < sizeof(rec); i++)
		bad += avcc_annexb(rec, i, out, sizeof(out)) != 0;
	check(!bad, "avcC cut short anywhere is refused");
	check(!avcc_annexb(rec, sizeof(rec), out, sizeof(want) - 1), "avcC larger than the buffer is refused");
}

static int sums_ok(const char *text)
{
	int n = 0;

	while (*text == '$') {
		const char *star = strchr(text, '*'), *p;
		unsigned sum = 0;

		if (!star || strncmp(star + 3, "\r\n", 2))
			return 0;
		for (p = text + 1; p < star; p++)
			sum ^= (unsigned char)*p;
		if (sum != strtoul(star + 1, NULL, 16) || star + 5 - text > 160)
			return 0;
		text = star + 5;
		n++;
	}
	return *text ? 0 : n;
}

static void test_nmea(void)
{
	struct aa_location loc;
	char out[320];

	memset(&loc, 0, sizeof(loc));
	check(nmea_fix(&loc, 5, out, sizeof(out)) < 0, "no position without GPS time");
	loc.time_ms = 1767225599000ULL;
	loc.lat_e7 = 595000000;
	loc.lon_e7 = -247500000;
	loc.altitude_cm = -1250;
	loc.speed_mms = 10000;
	loc.bearing_e6 = 271500000;
	loc.accuracy_mm = 5000;
	loc.has = AA_LOC_ALTITUDE | AA_LOC_SPEED | AA_LOC_BEARING | AA_LOC_ACCURACY;
	check(nmea_fix(&loc, 9, out, sizeof(out)) > 0 && sums_ok(out) == 2, "two sentences with their checksums");
	check(strstr(out, "GPGGA,235959.00,5930.0000,N,02445.0000,W,1,09,1.0,-12.5,M") != NULL, "GPGGA fields");
	check(strstr(out, "GPRMC,235959.00,A,5930.0000,N,02445.0000,W,19.4,271.5,311225,,") != NULL, "GPRMC fields");
	loc.lat_e7 = INT32_MIN;
	loc.lon_e7 = INT32_MIN;
	loc.accuracy_mm = UINT32_MAX;
	check(nmea_fix(&loc, -1, out, sizeof(out)) > 0 && sums_ok(out) == 2, "extreme values stay well formed");
	check(nmea_fix(&loc, 9, out, 40) < 0, "a small buffer is refused");
}

static void be(uint8_t *p, int v)
{
	p[0] = (uint8_t)((uint16_t)v >> 8);
	p[1] = (uint8_t)v;
}

static size_t convert(int rate, int channels, int out_rate, int out_channels, size_t packet, int *peak)
{
	static uint8_t in[8192];
	static int16_t out[65536];
	struct pcm_in p;
	size_t left = rate, total = 0, i;

	*peak = 0;
	if (pcm_in_open(&p, rate, channels, out_rate, out_channels) < 0)
		return 0;
	for (i = 0; i < packet * channels; i++)
		be(in + 2 * i, 1000);
	while (left) {
		size_t n = left < packet ? left : packet, got = pcm_in_run(&p, in, n * 2 * channels, out);

		if (got > pcm_in_max(&p, n * 2 * channels))
			return 0;
		for (i = 0; i < got * out_channels; i++)
			if (abs(out[i]) > *peak)
				*peak = abs(out[i]);
		total += got;
		left -= n;
	}
	return total;
}

static void test_pcm(void)
{
	static const int rates[] = { 8000, 16000, 24000, 32000, 44100, 48000 };
	int i, ch, to, bad = 0, peak;

	for (i = 0; i < 6; i++)
		for (ch = 1; ch <= 2; ch++)
			for (to = 0; to < 2; to++) {
				size_t want = to ? 48000 : 16000, n = convert(rates[i], ch, want, to + 1, 353, &peak);

				if (n + 3 < want || n > want + 3 || peak != 1000) {
					printf("     %d Hz %d ch to %u: %u frames, peak %d\n", rates[i], ch, (unsigned)want,
					       (unsigned)n, peak);
					bad = 1;
				}
			}
	check(!bad, "every offered rate keeps its length and level");
	{
		struct pcm_in p;
		uint8_t in[12];
		int16_t out[8];

		pcm_in_open(&p, 48000, 2, 48000, 2);
		be(in, -32768);
		be(in + 2, 32767);
		check(pcm_in_run(&p, in, 4, out) == 1 && out[0] == -32768 && out[1] == 32767, "stereo order and sign");
		check(pcm_in_open(&p, 96000, 2, 48000, 2) < 0 && pcm_in_open(&p, 48000, 6, 48000, 2) < 0,
		      "formats that are not offered are refused");
	}
}

static void test_mix(void)
{
	static struct voice_mix m;
	static int16_t in[VOICE_MIX + 10], out[4] = { 30000, -30000, 5, 7 };
	int i;

	for (i = 0; i < VOICE_MIX + 10; i++)
		in[i] = 10000;
	in[1] = -10000;
	voice_mix_put(&m, in, 3);
	voice_mix_add(&m, out, 4);
	check(out[0] == 32767 && out[1] == -32768 && out[2] == 10005 && out[3] == 7 && !m.len, "mixing clips and ends");
	voice_mix_put(&m, in, VOICE_MIX + 10);
	check(m.len == VOICE_MIX, "a full mixer drops the rest");
}

static struct route route;
static char said[600];

static void say(const char *line)
{
	strcat(said, line);
}

static int route_says(uint16_t id, struct iap2_buf *b, const char *want)
{
	struct aa_nav nav;

	said[0] = 0;
	if (route_message(&route, id, b->data, b->len, &nav))
		nav_lines(&nav, say);
	iap2_buf_free(b);
	iap2_buf_init(b);
	if (strcmp(said, want))
		printf("     said '%s', want '%s'\n", said, want);
	return !strcmp(said, want);
}

static void turn(struct iap2_buf *b, int index, int type, int side, const char *road)
{
	iap2_put_u16(b, 0, 42);
	iap2_put_u16(b, 1, index);
	iap2_put_u8(b, 3, type);
	iap2_put_string(b, 4, road);
	iap2_put_u8(b, 8, side);
}

static void test_route(void)
{
	static const uint8_t left[] = { 0, 0, 0, 0, 0, 0, 2, 88 };
	static const uint16_t list[] = { 300, 301 }, last[] = { 301 };
	struct iap2_buf b;
	struct aa_nav nav;
	char road[200];
	size_t i, bad = 0;

	iap2_buf_init(&b);
	route_reset(&route);
	turn(&b, 300, 2, 0, "Main street");
	check(route_says(ROUTE_MANEUVER, &b, ""), "a turn without a route says nothing");
	iap2_put_u8(&b, 1, 1);
	iap2_put_string(&b, 3, "Side road");
	iap2_put_bytes(&b, 6, left, sizeof(left));
	iap2_put_u32(&b, 7, 5400);
	iap2_put_u32(&b, 10, 250);
	iap2_put_u16_list(&b, 13, list, 2);
	for (i = 0; i < b.len; i++)
		route_message(&route, ROUTE_UPDATE, b.data, i, &nav);
	route.state = 0;
	check(route_says(ROUTE_UPDATE, &b, "NAVSTATUS 1\nNAVTURN 13,192 Main street\nNAVDIST 250\nNAVDEST 5400 600\n"
			 "NAVROAD Side road\n"), "a route with its turn, distances and roads");
	iap2_put_u32(&b, 10, 120);
	check(route_says(ROUTE_UPDATE, &b, "NAVDIST 120\n"), "only what changed is sent");
	iap2_put_bytes(&b, 13, NULL, 0);
	check(route_says(ROUTE_UPDATE, &b, ""), "an empty turn list keeps the turn");
	iap2_put_u32(&b, 10, 900);
	iap2_put_u16_list(&b, 13, last, 1);
	check(route_says(ROUTE_UPDATE, &b, ""), "a turn whose details are not there yet");
	turn(&b, 301, 29, 0, "");
	check(route_says(ROUTE_MANEUVER, &b, "NAVTURN 21,0,128,192 Exit 2\nNAVDIST 900\n"), "the second roundabout exit");
	turn(&b, 301, 29, 1, "");
	check(route_says(ROUTE_MANEUVER, &b, "NAVTURN 22,0,128,64 Exit 2\n"), "and on the left");
	iap2_put_u8(&b, 1, 5);
	check(route_says(ROUTE_UPDATE, &b, "NAVSTATUS 3\nNAVTURN 10,0 \n"), "rerouting");
	for (i = 0; i < sizeof(road) - 2; i += 2)
		memcpy(road + i, "\xc3\xb5", 3);
	turn(&b, 301, 1, 0, road);
	route_message(&route, ROUTE_MANEUVER, b.data, b.len, &nav);
	iap2_buf_free(&b);
	iap2_buf_init(&b);
	for (i = 0; i < ROUTE_TURNS; i++)
		bad += route.turn[i].index == 301 && strlen(route.turn[i].road) != 94;
	check(!bad, "a long road name ends at a whole letter");
	iap2_put_u8(&b, 1, 0);
	check(route_says(ROUTE_UPDATE, &b, "NAVSTATUS 2\n") && route.next < 0, "the end of the route");
}

int main(void)
{
	test_avcc();
	test_nmea();
	test_pcm();
	test_mix();
	test_route();
	return failed;
}
