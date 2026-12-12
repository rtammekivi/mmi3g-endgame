#ifndef AA_PB_H
#define AA_PB_H

#include <stddef.h>
#include <stdint.h>

enum { PB_VARINT = 0, PB_I64 = 1, PB_LEN = 2, PB_I32 = 5 };

typedef struct {
	uint8_t *buf;
	size_t cap;
	size_t len;
	int err;
} pbw;

void pbw_init(pbw *w, uint8_t *buf, size_t cap);
void pbw_raw(pbw *w, const void *p, size_t n);
void pbw_varint(pbw *w, uint64_t v);
void pbw_uint(pbw *w, int field, uint64_t v);
void pbw_int(pbw *w, int field, int64_t v);
void pbw_bool(pbw *w, int field, int v);
void pbw_bytes(pbw *w, int field, const void *p, size_t n);
void pbw_str(pbw *w, int field, const char *s);
void pbw_msg(pbw *w, int field, const pbw *sub);

typedef struct {
	const uint8_t *p;
	const uint8_t *end;
} pbr;

typedef struct {
	int field;
	int type;
	uint64_t v;
	const uint8_t *data;
	size_t len;
} pbf;

void pbr_init(pbr *r, const void *p, size_t n);
int pbr_next(pbr *r, pbf *f);
int pb_find_uint(const void *p, size_t n, int field, uint64_t *v);

#endif
