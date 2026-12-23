#include "sse.h"
typedef struct {
    float f0[10];
    float f40, f44;
    char p48[16];
} Row;

typedef struct {
    int f0;
    Row *f4;
} Grid;

typedef struct {
    int f0;
    float f4;
    float f8;
    Grid *f12;
    int f16, f20, f24, f28;
    short h32, h34, h36, h38;
    int f40, f44;
    short h48, h50;
    int f52, f56, f60, f64, f68, f72;
    short h76, h78, h80, h82, h84, h86, h88, h90;
} Cfg;

typedef struct {
    int f0;
    float f4;
    int f8, f12;
    char p16[8];
    float f24, f28;
    char p32[4];
    float f36, f40;
    char p44[8];
    float f52, f56, f60;
    float f64, f68, f72, f76, f80, f84;
    int f88;
    float f92, f96, f100;
    char p104[20];
    char b124;
    float f128, f132, f136, f140, f144, f148, f152, f156, f160, f164, f168, f172, f176, f180;
    char p184[4];
    float f188;
    int f192;
    float f196, f200, f204;
    char p208[88];
    float f296;
    int f300[12];
    int f348[12];
    char p396[8];
} Obj;

typedef struct {
    float f0[7];
} Out;

static const short gap_hz[6] = { 322, 540, 757, 974, 1191, 1408 };
static const short band_hz[6] = { 434, 651, 868, 1085, 1302, 1519 };
extern float level_curve(short a, float b);
extern int init_adapt(Obj *o);
int adapt_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    int ret;
    Obj *o = 0;
    int i;
    int k = 0;
    float lim;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        *pa = 0;
        *pb = 0;
        ret = mem_bytes(m, 28, (void **)pb);
        if (ret == 0) {
            ret = mem_bytes(m, 404, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        const Grid *g = c->f12;

        o->f0 = c->f0;
        o->f4 = c->f4;
        o->f8 = 0;
        lim = 2400.0f - g->f4[0].f44 * 0.33f;
        while (lim > g->f4[o->f8].f40)
            o->f8++;
        o->f8--;
        o->f12 = g->f0 - 1;
        lim = g->f4[0].f44 * 0.33f + 2900.0f;
        while (g->f4[o->f12].f40 > lim)
            o->f12--;
        o->f12 = g->f0 - 1 <= o->f12 + 1 ? g->f0 - 1 : o->f12 + 1;
        o->f80 = c->f28;
        o->f72 = c->f28;
        o->f76 = c->f20 * 0.000244140596f;
        o->f68 = c->f24;
        o->f60 = c->f24;
        o->f64 = c->f16 * 0.000244140596f;
        o->f36 = level_curve(c->h32, c->f4);
        o->f40 = level_curve(c->h34, c->f4);
        o->f52 = o->f4 * 0.0934322029f;
        o->f52 = o->f52 > 1.0f ? o->f52 : 1.0f;
        o->f56 = o->f4 * 0.0934322029f;
        o->f56 = o->f56 > 1.0f ? o->f56 : 1.0f;
        o->f24 = level_curve(-181, c->f4);
        o->f28 = level_curve(-154, c->f4);
        o->f88 = c->h36;
        if (o->f88 != 0) {
            o->f92 = c->f40 * 0.000244140596f;
            o->f96 = c->f44 * 0.000244140596f;
            o->f100 = level_curve(c->h48, c->f4);
        }
        o->f144 = c->f52 * 0.000244140596f;
        o->f148 = c->f56 * 0.000244140596f;
        o->f152 = 1.0f / o->f148;
        o->f156 = c->f60;
        o->f160 = c->f64;
        o->f164 = o->f156 - o->f160;
        o->f168 = c->f68 * 0.000244140596f;
        o->f172 = c->f72 * 0.000244140596f;
        o->f176 = level_curve(c->h76, c->f4);
        o->f180 = level_curve(c->h78, c->f4);
        o->b124 = c->h80;
        o->f136 = c->h88;
        o->f140 = c->h84;
        o->f128 = c->h82 * 0.00390625f;
        o->f132 = c->h86 * 0.00390625f;
        o->f188 = 0.2f;
        o->f192 = -1;
        o->f196 = 0.0f;
        o->f200 = 0.0f;
        o->f204 = 300.0f;
        for (i = 0; i <= 10; i += 2, k++) {
            o->f300[i] = band_hz[k] / c->f8;
            o->f300[i + 1] = o->f300[i] + 1;
            o->f348[i] = gap_hz[k] / c->f8;
            o->f348[i + 1] = o->f348[i] + 1;
        }
        o->f296 = 1.1f;
        ret = init_adapt(o);
    }
    return ret;
}
