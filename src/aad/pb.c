#include "pb.h"

#include <string.h>

void pbw_init(pbw *w, uint8_t *buf, size_t cap)
{
	w->buf = buf;
	w->cap = cap;
	w->len = 0;
	w->err = 0;
}

void pbw_raw(pbw *w, const void *p, size_t n)
{
	if (w->len + n > w->cap) {
		w->err = 1;
		return;
	}
	memcpy(w->buf + w->len, p, n);
	w->len += n;
}

void pbw_varint(pbw *w, uint64_t v)
{
	uint8_t b[10];
	size_t n = 0;

	do {
		b[n] = v & 0x7f;
		v >>= 7;
		if (v)
			b[n] |= 0x80;
		n++;
	} while (v);
	pbw_raw(w, b, n);
}

static void tag(pbw *w, int field, int type)
{
	pbw_varint(w, ((uint64_t)field << 3) | type);
}

void pbw_uint(pbw *w, int field, uint64_t v)
{
	tag(w, field, PB_VARINT);
	pbw_varint(w, v);
}

void pbw_int(pbw *w, int field, int64_t v)
{
	tag(w, field, PB_VARINT);
	pbw_varint(w, (uint64_t)v);
}

void pbw_bool(pbw *w, int field, int v)
{
	pbw_uint(w, field, v ? 1 : 0);
}

void pbw_bytes(pbw *w, int field, const void *p, size_t n)
{
	tag(w, field, PB_LEN);
	pbw_varint(w, n);
	pbw_raw(w, p, n);
}

void pbw_str(pbw *w, int field, const char *s)
{
	pbw_bytes(w, field, s, strlen(s));
}

void pbw_msg(pbw *w, int field, const pbw *sub)
{
	if (sub->err)
		w->err = 1;
	pbw_bytes(w, field, sub->buf, sub->len);
}

void pbr_init(pbr *r, const void *p, size_t n)
{
	r->p = p;
	r->end = r->p + n;
}

static int varint(pbr *r, uint64_t *v)
{
	int shift = 0;

	*v = 0;
	while (r->p < r->end && shift < 64) {
		uint8_t b = *r->p++;

		*v |= (uint64_t)(b & 0x7f) << shift;
		if (!(b & 0x80))
			return 0;
		shift += 7;
	}
	return -1;
}

int pbr_next(pbr *r, pbf *f)
{
	uint64_t key;

	if (r->p >= r->end)
		return 0;
	if (varint(r, &key) < 0)
		return -1;
	f->field = (int)(key >> 3);
	f->type = (int)(key & 7);
	f->v = 0;
	f->data = NULL;
	f->len = 0;
	switch (f->type) {
	case PB_VARINT:
		return varint(r, &f->v) < 0 ? -1 : 1;
	case PB_I64:
		if (r->end - r->p < 8)
			return -1;
		f->data = r->p;
		f->len = 8;
		r->p += 8;
		return 1;
	case PB_I32:
		if (r->end - r->p < 4)
			return -1;
		f->data = r->p;
		f->len = 4;
		r->p += 4;
		return 1;
	case PB_LEN:
		if (varint(r, &f->v) < 0 || f->v > (uint64_t)(r->end - r->p))
			return -1;
		f->data = r->p;
		f->len = (size_t)f->v;
		r->p += f->len;
		return 1;
	}
	return -1;
}

int pb_find_uint(const void *p, size_t n, int field, uint64_t *v)
{
	pbr r;
	pbf f;
	int rc;

	pbr_init(&r, p, n);
	while ((rc = pbr_next(&r, &f)) > 0) {
		if (f.field == field && f.type == PB_VARINT) {
			*v = f.v;
			return 1;
		}
	}
	return 0;
}
