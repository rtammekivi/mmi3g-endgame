#include "media.h"
#include "aa.h"
#include "pb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEXT 120
#define LINE 700

enum {
	MSG_STATUS = 0x8001,
	MSG_METADATA = 0x8003,
	MSG_ROOT = 0x8001,
	MSG_SOURCE = 0x8002,
	MSG_LIST = 0x8003,
	MSG_SONG = 0x8004,
};

static void text(const uint8_t *p, size_t n, char *dst)
{
	size_t i, o = 0;

	if (n > TEXT) {
		n = TEXT;
		while (n && (p[n] & 0xc0) == 0x80)
			n--;
	}
	for (i = 0; i < n; i++)
		dst[o++] = p[i] == '\t' || p[i] == '\n' || p[i] == '\r' ? ' ' : (char)p[i];
	dst[o] = 0;
}

static void field(const uint8_t *p, size_t n, int want, char *dst)
{
	pbr r;
	pbf f;

	dst[0] = 0;
	pbr_init(&r, p, n);
	while (pbr_next(&r, &f) > 0)
		if (f.field == want && f.type == PB_LEN)
			text(f.data, f.len, dst);
}

static long num(const uint8_t *p, size_t n, int want, long def)
{
	uint64_t v;

	return pb_find_uint(p, n, want, &v) ? (long)(int32_t)v : def;
}

static void song_line(const char *head, const uint8_t *p, size_t n, media_line_fn out, void *ctx)
{
	char path[TEXT + 1], name[TEXT + 1], artist[TEXT + 1], album[TEXT + 1], line[LINE];

	field(p, n, 1, path);
	field(p, n, 2, name);
	field(p, n, 3, artist);
	field(p, n, 4, album);
	snprintf(line, sizeof(line), "%s\t%s\t%s\t%s\t%s", head, path, name, artist, album);
	out(ctx, line);
}

static void node(int id, const uint8_t *p, size_t n, media_line_fn out, void *ctx)
{
	char path[TEXT + 1], name[TEXT + 1], line[LINE];
	int item = id == MSG_ROOT ? 2 : 4;
	const uint8_t *hp = p;
	size_t hn = n;
	pbr r;
	pbf f;

	if (id == MSG_SONG) {
		pbr_init(&r, p, n);
		while (pbr_next(&r, &f) > 0)
			if (f.field == 1 && f.type == PB_LEN) {
				snprintf(line, sizeof(line), "AAB SONG %ld", num(p, n, 3, 0));
				song_line(line, f.data, f.len, out, ctx);
			}
		return;
	}
	if (id != MSG_ROOT) {
		pbr_init(&r, p, n);
		while (pbr_next(&r, &f) > 0)
			if (f.field == 1 && f.type == PB_LEN) {
				hp = f.data;
				hn = f.len;
			}
	}
	field(hp, hn, 1, path);
	if (id == MSG_ROOT) {
		snprintf(line, sizeof(line), "AAB ROOT 0 -1\t%s\t", path);
	} else {
		field(hp, hn, id == MSG_SOURCE ? 2 : 3, name);
		snprintf(line, sizeof(line), "AAB %s %ld %ld\t%s\t%s", id == MSG_SOURCE ? "SOURCE" : "LIST", num(p, n, 2, 0),
			 num(p, n, 3, -1), path, name);
	}
	out(ctx, line);
	pbr_init(&r, p, n);
	while (pbr_next(&r, &f) > 0) {
		if (f.field != item || f.type != PB_LEN)
			continue;
		if (id == MSG_LIST) {
			song_line("AAB I M", f.data, f.len, out, ctx);
			continue;
		}
		field(f.data, f.len, 1, path);
		if (id == MSG_ROOT) {
			field(f.data, f.len, 2, name);
			snprintf(line, sizeof(line), "AAB I S\t%s\t%s", path, name);
		} else {
			field(f.data, f.len, 3, name);
			snprintf(line, sizeof(line), "AAB I L\t%s\t%s\t%ld", path, name, num(f.data, f.len, 2, 0));
		}
		out(ctx, line);
	}
	out(ctx, "AAB END");
}

void media_decode(int channel, int id, const uint8_t *p, size_t n, media_line_fn out, void *ctx)
{
	char song[TEXT + 1], artist[TEXT + 1], album[TEXT + 1], playlist[TEXT + 1], source[TEXT + 1], line[LINE];

	if (channel == AA_CH_MEDIA_STATUS && id == MSG_STATUS) {
		field(p, n, 2, source);
		snprintf(line, sizeof(line), "AAM STATE %ld %ld %ld %ld %ld\t%s", num(p, n, 1, 0), num(p, n, 3, 0),
			 num(p, n, 4, 0), num(p, n, 5, 0), num(p, n, 6, 0), source);
		out(ctx, line);
	} else if (channel == AA_CH_MEDIA_STATUS && id == MSG_METADATA) {
		field(p, n, 1, song);
		field(p, n, 2, artist);
		field(p, n, 3, album);
		field(p, n, 5, playlist);
		snprintf(line, sizeof(line), "AAM META %ld\t%s\t%s\t%s\t%s", num(p, n, 6, 0), song, artist, album, playlist);
		out(ctx, line);
	} else if (channel == AA_CH_MEDIA_BROWSER && id >= MSG_ROOT && id <= MSG_SONG) {
		node(id, p, n, out, ctx);
	}
}

int media_parse_request(const char *line, int *action, int *start, char *path, size_t cap)
{
	const char *p;
	char *e;

	if (strncmp(line, "B G ", 4) && strncmp(line, "B I ", 4))
		return -1;
	p = line + 4;
	*start = 0;
	*action = 0;
	if (line[2] == 'G')
		*start = (int)strtol(p, &e, 10);
	else
		*action = (int)strtol(p, &e, 10);
	if (e == p)
		return -1;
	if (*e == ' ')
		e++;
	snprintf(path, cap, "%s", e);
	return line[2] == 'G' ? 'G' : 'I';
}
