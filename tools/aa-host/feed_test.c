#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "feed.h"

#define READ_SIZE 65536
#define FRAME_MS 33
#define STEP_MS 3

struct msg {
	const uint8_t *p;
	size_t n;
};

struct sim {
	const char *name;
	struct feed *f;
	struct feed_reader r;
	int start;
	unsigned period;
	unsigned long limit;
	int open, done;
	uint64_t off, next;
	unsigned long bytes;
	unsigned waits, wakes, reads, eof_reads;
	int waiting;
	uint8_t *buf;
	size_t len;
};

static int fails;

static void check(int ok, const char *name, const char *what)
{
	if (!ok) {
		printf("FAIL %s: %s\n", name, what);
		fails++;
	}
}

static size_t find_sc(const uint8_t *p, size_t n, size_t i)
{
	for (; i + 2 < n; i++)
		if (!p[i] && !p[i + 1] && p[i + 2] == 1)
			return i;
	return n;
}

static size_t split(const uint8_t *d, size_t n, struct msg *m, size_t max)
{
	size_t i = find_sc(d, n, 0), start = i, k = 0;

	while (i < n && k < max) {
		size_t j = find_sc(d, n, i + 3);
		int t = d[i + 3] & 0x1f, nt = j < n ? d[j + 3] & 0x1f : -1;

		if (t == 1 || t == 5 || (t == 8 && nt != 8) || j >= n) {
			size_t e = j;

			if (e < n && e > 0 && !d[e - 1])
				e--;
			m[k].p = d + start;
			m[k].n = e - start;
			k++;
			start = e;
		}
		i = j;
	}
	return k;
}

static void sim_step(struct sim *s, int frame, uint64_t ms)
{
	struct feed_iov iov[FEED_IOV];
	long n;
	int i, k;

	if (s->done)
		return;
	if (!s->open) {
		if (frame < s->start)
			return;
		feed_reader_init(&s->r);
		s->open = 1;
		s->next = ms;
	}
	if (ms < s->next)
		return;
	n = feed_read(s->f, &s->r, s->off, READ_SIZE, ms, iov, &k);
	if (n == FEED_WAIT) {
		if (!s->waiting)
			s->waits++;
		s->waiting = 1;
		return;
	}
	if (s->waiting)
		s->wakes++;
	s->waiting = 0;
	s->reads++;
	if (n < READ_SIZE)
		s->eof_reads++;
	for (i = 0; i < k; i++) {
		s->buf = realloc(s->buf, s->len + iov[i].n);
		memcpy(s->buf + s->len, iov[i].p, iov[i].n);
		s->len += iov[i].n;
	}
	s->off += n;
	s->bytes += n;
	s->next = ms + s->period;
	if (n < READ_SIZE)
		s->done = 1;
	if (s->limit && s->bytes >= s->limit) {
		uint8_t zero[128];
		long m;

		s->off = (1ULL << 40) - 128;
		feed_reader_seek(&s->r, s->off);
		m = feed_read(s->f, &s->r, s->off, 128, ms, iov, &k);
		memset(zero, 0, sizeof(zero));
		check(m == 128 && k == 1 && !memcmp(iov[0].p, zero, 128), s->name, "far read returns 128 zero bytes");
		feed_reader_seek(&s->r, 0);
		s->off = 0;
		m = feed_read(s->f, &s->r, 0, 64, ms, iov, &k);
		check(m == 64 && iov[0].p[4] == s->buf[4] && !memcmp(iov[0].p, s->buf, 16), s->name,
		      "seek to 0 restarts at the prefix");
		s->done = 1;
	}
}

static void check_stream(struct sim *s, const char *dir)
{
	size_t i = find_sc(s->buf, s->len, 0), nals = 0, fill = 0;
	int types[3] = { -1, -1, -1 }, first_vcl = -1, bad = 0;
	char path[512];
	FILE *fp;

	check(i == 0 || (i == 1 && !s->buf[0]), s->name, "stream starts with a start code");
	while (i < s->len) {
		size_t j = find_sc(s->buf, s->len, i + 3), e = j, k;
		uint8_t h = s->buf[i + 3];
		int t = h & 0x1f;

		while (e > i + 3 && !s->buf[e - 1])
			e--;
		if (h & 0x80)
			bad++;
		if (t != 1 && t != 5 && t != 6 && t != 7 && t != 8 && t != 9 && t != 12)
			bad++;
		if (t == 12) {
			for (k = i + 4; k + 1 < e; k++)
				if (s->buf[k] != 0xff)
					bad++;
			if (s->buf[e - 1] != 0x80)
				bad++;
			fill++;
		}
		if (nals < 3)
			types[nals] = t;
		if (first_vcl < 0 && (t == 1 || t == 5))
			first_vcl = t;
		nals++;
		i = j;
	}
	check(types[0] == 7 && types[1] == 8, s->name, "starts with SPS, PPS");
	check(first_vcl == 5, s->name, "first picture is an IDR");
	check(!bad, s->name, "valid Annex B NAL units");
	printf("%-6s %8lu bytes, %4u reads (%u short), %3zu NALs %4zu filler, waits %u wakes %u, sync %u overrun %u "
	       "jump %u switch %u far %u pad %u\n",
	       s->name, s->bytes, s->reads, s->eof_reads, nals - fill, fill, s->waits, s->wakes, s->r.resyncs,
	       s->r.overruns, s->r.jumps, s->r.switches, s->r.fars, s->r.pads);
	if (dir) {
		snprintf(path, sizeof(path), "%s/feed-%s.264", dir, s->name);
		fp = fopen(path, "wb");
		if (fp) {
			fwrite(s->buf, 1, s->len, fp);
			fclose(fp);
		}
	}
}

static uint8_t *synth(size_t *len)
{
	static const uint8_t sps[] = { 0, 0, 0, 1, 0x67, 0x42, 0xc0, 0x1f, 0xda, 0x01, 0x40, 0x16, 0xe8 };
	static const uint8_t pps[] = { 0, 0, 0, 1, 0x68, 0xce, 0x3c, 0x80 };
	uint8_t *d = malloc(600 * 3000 + 64), *p = d;
	int i, j, sz;

	for (i = 0; i < 600; i++) {
		if (i % 250 == 0) {
			memcpy(p, sps, sizeof(sps));
			p += sizeof(sps);
			memcpy(p, pps, sizeof(pps));
			p += sizeof(pps);
		}
		sz = i % 250 == 0 ? 2500 : 100 + (i * 37) % 900;
		*p++ = 0;
		*p++ = 0;
		*p++ = 0;
		*p++ = 1;
		*p++ = i % 250 == 0 ? 0x65 : 0x41;
		for (j = 0; j < sz; j++)
			*p++ = (uint8_t)(1 + (i + j) % 250);
	}
	*len = p - d;
	return d;
}

int main(int argc, char **argv)
{
	static struct msg m[100000];
	struct feed big, small;
	struct sim sims[] = {
		{ "probe", &big, { 0 }, 2, 0, READ_SIZE },
		{ "player", &big, { 0 }, 2, 0, 0 },
		{ "late", &big, { 0 }, 150, 0, 0 },
		{ "slow", &small, { 0 }, 2, 1500, 0 },
	};
	int nsims = sizeof(sims) / sizeof(sims[0]);
	const char *dir = argc > 2 ? argv[2] : NULL;
	uint8_t *d;
	size_t n, nm, i;
	uint64_t ms = 0;
	int s;

	if (argc > 1) {
		FILE *fp = fopen(argv[1], "rb");

		if (!fp) {
			perror(argv[1]);
			return 1;
		}
		fseek(fp, 0, SEEK_END);
		n = ftell(fp);
		fseek(fp, 0, SEEK_SET);
		d = malloc(n);
		if (fread(d, 1, n, fp) != n)
			return 1;
		fclose(fp);
	} else {
		d = synth(&n);
	}
	nm = split(d, n, m, sizeof(m) / sizeof(m[0]));
	if (feed_init(&big, 4 << 20) < 0 || feed_init(&small, 256 << 10) < 0)
		return 1;
	feed_reset(&big);
	feed_reset(&small);
	for (i = 0; i < nm; i++) {
		uint64_t t;

		feed_put(&big, m[i].p, m[i].n, ms);
		feed_put(&small, m[i].p, m[i].n, ms);
		for (t = ms; t < ms + FRAME_MS; t += STEP_MS)
			for (s = 0; s < nsims; s++)
				sim_step(&sims[s], (int)i, t);
		ms += FRAME_MS;
	}
	feed_stop(&big);
	feed_stop(&small);
	for (s = 0; s < nsims; s++)
		sim_step(&sims[s], (int)nm, ms + 5000);
	printf("%zu messages, %zu bytes\n", nm, n);
	for (s = 0; s < nsims; s++) {
		check(sims[s].done, sims[s].name, "reader finished");
		check(sims[s].bytes > 0, sims[s].name, "reader got data");
		check_stream(&sims[s], dir);
	}
	check(sims[1].wakes > 10, "player", "blocked reads woke when data arrived");
	{
		static const uint8_t pic[] = { 0, 0, 0, 1, 0x65, 0x88 }, cfg[] = { 0, 0, 0, 1, 0x67, 0x42, 0, 0, 0, 1, 0x68 };
		uint8_t sei[FEED_SEI_LEN];
		uint64_t us = 0x123456789abcdULL, v = 0;
		size_t len = feed_ts_sei(sei, us);

		for (s = 23; s < 31; s++)
			v = v << 7 | (sei[s] & 0x7f);
		check(len == FEED_SEI_LEN && v == us, "sei", "timestamp round trip");
		check((sei[4] & 0x1f) == 6 && sei[5] == 5 && sei[6] == 24 && sei[31] == 0x80, "sei", "user data SEI");
		for (s = 4; s + 2 < (int)len; s++)
			check(sei[s] || sei[s + 1] || sei[s + 2] > 3, "sei", "no start code emulation");
		check(feed_has_picture(pic, sizeof(pic)) && !feed_has_picture(cfg, sizeof(cfg)), "sei", "picture detection");
	}
	{
		static const uint8_t sps800[] = { 0, 0, 0, 1, 0x67, 0x42, 0xc0, 0x1e, 0xd9, 0x00, 0xc8, 0x3d, 0xb0, 0x11, 0, 0, 3,
						  0, 1, 0, 0, 3, 0, 0x3c, 0x0f, 0x16, 0x2e, 0x48, 0, 0, 0, 1, 0x68, 0xcb,
						  0x83, 0xcb, 0x20 };
		static const uint8_t want[] = { 0, 0, 0, 1, 0x67, 0x42, 0xc0, 0x1e, 0xd9, 0x00, 0xc8, 0x3d, 0xc2, 0xa1, 0x5f,
						0x01, 0x10, 0, 0, 3, 0, 0x10, 0, 0, 3, 3, 0xc0, 0xf1, 0x62, 0xe4, 0x80, 0,
						0, 0, 1, 0x68, 0xcb, 0x83, 0xcb, 0x20 };
		uint8_t out[sizeof(sps800) + FEED_CROP_EXTRA], again[sizeof(out) + FEED_CROP_EXTRA];
		size_t m = feed_crop(sps800, sizeof(sps800), 720, -1, out);

		check(m == sizeof(want) && !memcmp(out, want, m), "crop", "800-wide SPS gets a 40/40 crop");
		check(!feed_crop(out, m, 720, -1, again), "crop", "a cropped SPS is left alone");
		check(!feed_crop(sps800, sizeof(sps800), 800, -1, out), "crop", "no crop when the width already fits");
	}
	{
		static const uint8_t cfg[] = { 0, 0, 0, 1, 0x67, 0x42, 0, 0, 0, 1, 0x68 };
		static uint8_t pic[1000] = { 0, 0, 0, 1 };
		struct feed_iov iov[FEED_IOV];
		struct feed_reader r;
		struct feed f;
		unsigned unread, age;
		int k;

		memset(pic + 5, 0x55, sizeof(pic) - 5);
		check(!feed_init(&f, 1 << 20), "meter", "feed");
		feed_reset(&f);
		feed_reader_init(&r);
		feed_put(&f, cfg, sizeof(cfg), 0);
		pic[4] = 0x65;
		feed_put(&f, pic, sizeof(pic), 0);
		pic[4] = 0x41;
		for (s = 1; s <= 9; s++)
			feed_put(&f, pic, sizeof(pic), 33 * s);
		check(!feed_undecoded(&f, &r, 0, 330, 5000, 48, &unread, &age) && !unread && !age, "meter",
		      "nothing before the reader starts");
		check(feed_read(&f, &r, 0, 1011 + 3000, 330, iov, &k) == 4011, "meter", "reader took the prefix and 3 pictures");
		check(!feed_undecoded(&f, &r, 4011, 330, 0, 48, &unread, &age) && unread == 6 && age == 198, "meter",
		      "6 unread pictures, the oldest 198 ms old");
		check(feed_undecoded(&f, &r, 4011, 330, 1, 48, &unread, &age) == 1 && age == 231, "meter", "1 byte is 1 picture");
		check(feed_undecoded(&f, &r, 4011, 330, 2096, 48, &unread, &age) == 2 && unread == 6 && age == 264, "meter",
		      "2096 bytes are 2 pictures");
		check(feed_undecoded(&f, &r, 4011, 330, 2097, 48, &unread, &age) == 3 && age == 297, "meter",
		      "2097 bytes are 3 pictures");
		check(feed_undecoded(&f, &r, 4011, 330, 1 << 20, 48, &unread, &age) == 5 && age == 330, "meter",
		      "bounded by what the reader took");
		feed_reader_free(&r);
	}
	check(sims[3].r.overruns + sims[3].r.switches > 0, "slow", "slow reader caught up");
	if (fails) {
		printf("feed_test: %d failures\n", fails);
		return 1;
	}
	printf("feed_test: ok\n");
	return 0;
}
