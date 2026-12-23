#include "sse.h"

typedef struct {
    float *f0;
    float *f4;
    float *f8;
    float *fc;
    float *f10;
    float *f14;
    float *f18;
    float *f1c;
    void *f20;
    int f24;
    long f28;
    long f2c;
    float f30;
    float f34;
    float f38;
    short f3c;
    short f3e;
    short f40;
    short f42;
    short f44;
    short f46;
    short f48;
    short f4a;
    float f4c;
    char f50;
    char f51;
    char f52;
    char f53;
    char f54;
    char f55;
    char f56;
    char f57;
    char f58;
    char f59;
    char f5a[4];
    char f5e;
} Row;

typedef struct {
    char pad0[0x1a];
    unsigned short f1a;
    char pad1c[0x84 - 0x1c];
    int f84;
    char pad88[0xe0 - 0x88];
    unsigned short fe0;
    unsigned short fe2;
    char pade4[0x10c - 0xe4];
} SseConfig;

typedef struct {
    int magic;
    SseConfig cfg;
    Row *rows;
    int f114;
    short f118;
    short f11a;
    char pad11c[8];
    int f124;
    int f128;
    char pad12c[0x214 - 0x12c];
    int f214;
} SseHandle;

extern void fill_float(float *p, float v, int n);
extern void fill_one(float *p, float v, int n);

void reset_rows(SseHandle *h)
{
    SseConfig *c = &h->cfg;
    const int n = c->f1a + 1;
    int i;

    h->f214 = -1;
    for (i = 0; i < n; i++) {
        Row *r = &h->rows[i];

        r->f28 = 0;
        r->f2c = 0;
        r->f3c = h->f11a;
        r->f40 = 0;
        r->f3e = 0;
        r->f50 = c->f84 == 2;
        r->f51 = h->f124 == 2;
        r->f52 = 0;
        r->f53 = 0;
        r->f54 = 0;
        r->f55 = 0;
        r->f56 = 0;
        r->f57 = 0;
        r->f58 = 0;
        r->f59 = h->f128 == 2;
        r->f42 = 5000;
        r->f46 = -1;
        r->f4a = 0;
        r->f48 = 0;
        r->f4c = 2500.0f;
        r->f44 = 0x7d00;
        r->f30 = 0.0f;
        r->f34 = 0.0f;
        r->f38 = 0.0f;
        StarRec_PAL_memset(r->f5a, 0, 4);
        StarRec_PAL_memset(&r->f5e, 0, 1);
    }
    for (i = 1; i < n; i++) {
        Row *r = &h->rows[i];

        fill_float(r->f0, 0.0f, c->fe0);
        fill_one(r->f4, 0.0f, c->fe2);
        fill_one(r->f8, 0.0f, c->fe2);
        fill_one(r->fc, 0.0f, c->fe2);
        fill_one(r->f10, 0.0f, c->fe2);
        fill_one(r->f14, 0.0f, c->fe2);
        fill_one(r->f18, 0.0f, c->fe2);
        StarRec_PAL_memset(r->f20, 0, 8);
        if (r->f1c != 0)
            fill_one(r->f1c, 0.0f, c->fe2);
    }
}
