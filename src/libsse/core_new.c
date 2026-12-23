#include "sse.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    unsigned short u0;
    unsigned short u2;
    unsigned short u4;
    unsigned short u6;
    unsigned short u8;
    unsigned short u10;
    unsigned short u12;
    char pad14[2];
    float f16;
    float f20;
    short h24;
    char pad26[2];
    const int *f28;
    int f32;
    short h36;
    short h38;
    short h40;
    short h42;
    short h44;
    short h46;
    short h48;
    short h50;
    short h52;
    short h54;
    short h56;
    short h58;
    short h60;
    short h62;
    short h64;
    short h66;
    short h68;
    short h70;
    short h72;
    short h74;
    short h76;
    short h78;
    short h80;
    short h82;
    short h84;
    short h86;
    short h88;
    short h90;
    short h92;
    short h94;
    short h96;
    short h98;
    short h100;
    short h102;
    short h104;
    short h106;
    short h108;
    short h110;
    short h112;
    short h114;
    short h116;
    short h118;
    short h120;
    short h122;
    short h124;
    short h126;
    short h128;
    short h130;
    short h132;
    short h134;
    short h136;
    short h138;
    short h140;
    short h142;
    short h144;
    short h146;
    short h148;
    short h150;
    short h152;
    short h154;
    short h156;
    short h158;
    short h160;
    short h162;
    short h164;
    short h166;
    short h168;
    short h170;
    short h172;
    short h174;
    short h176;
    short h178;
    short h180;
    char pad182[2];
} Cfg;

typedef struct {
    float f0;
    float f4;
    float f8;
    float f12;
    float f16;
    float f20;
    float f24;
    float f28;
    float f32;
    float f36;
    float f40;
    float f44;
    int f48;
    float f52;
    float f56;
    float f60;
    float f64;
    float f68;
    float f72;
    float f76;
    float f80;
    float f84;
    float f88;
    float f92;
    int f96;
    int f100;
    float f104;
    float f108;
    float f112;
    float f116;
    float f120;
    float f124;
    int f128;
    float f132;
    float f136;
    float f140;
    float f144;
    float f148;
    float f152;
    float f156;
    float f160;
    float f164;
    float f168;
    float f172;
    float f176;
    float f180;
    float f184;
    float f188;
    float f192;
    float f196;
    float f200;
    float f204;
    float f208;
    float f212;
    float f216;
    float f220;
    float f224;
    float f228;
    float f232;
    float f236;
    float f240;
    float f244;
    float f248;
    float f252;
    float f256;
    float f260;
    float f264;
    float f268;
    float f272;
    float f276;
    float f280;
    short f284;
    char pad286[2];
    void **f288;
    void ***f292;
    void ***f296;
    void **f300;
    void *f304;
    void **f308;
    void *f312;
    void *f316;
    void ***f320;
    void ***f324;
    void *f328;
    void *f332;
    void **f336;
    void **f340;
    void *f344;
    void **f348;
    void *f352;
    void *f356;
    void *f360;
    void **f364;
    void **f368;
    void **f372;
    void **f376;
    void **f380;
    void **f384;
    void *f388;
    void **f392;
    void *f396;
    void *f400;
    void *f404;
    void *f408;
    void **f412;
    void *f416;
    void **f420;
    int *f424;
    int f428;
    char pad432[12];
    int f444;
    int f448;
    int f452;
    int f456;
    int f460;
    int f464;
    short f468;
    char pad470[2];
    int f472;
    int f476;
    int f480;
    int f484;
    void *f488;
    char pad492[4];
    void *f496;
    char pad500[12];
    float f512;
    short f516;
    char pad518[6];
    void *f524;
    char f528;
    char pad529[3];
    void *f532;
    char pad536[4];
} Core;

typedef struct {
    void **f0;
    void *f4;
    void *f8;
    void ***f12;
    char pad16[12];
} CoreWork;

extern int mem_array(SseMem *m, int n, int size, int count, void ***out);
extern int mem_array2(SseMem *m, int n, int n2, int size, int count, void ****out);
extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern float level_exp(float x);
extern float level_curve(short n, float x);
extern float db_to_gain(short n, float x);
extern short float_to_short(float x);
extern int reset_core(Core *o);

static inline short min_s(short a, short b)
{
    return a < b ? a : b;
}

int core_new(SseMem *m, const Cfg *c, Core **pa, CoreWork **pb)
{
    int ret = 0;
    Core *o = 0;
    CoreWork *w = 0;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else if (c->u6 > 1)
        ret = 0x401;
    else {
        *pb = 0;
        *pa = 0;
        ret = mem_bytes(m, sizeof(CoreWork), (void **)pb);
        w = *pb;
        if (ret == 0) {
            ret = mem_bytes(m, sizeof(Core), (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        o->f48 = (c->h24 * c->u12 * c->u8 / c->u10 + 500) / 1000 + 1;
        if (o->f48 == 0 || o->f48 > 128)
            ret = 0x402;
    }
    if (ret == 0) {
        const int last = c->u0 - 1;

        o->f444 = c->u0;
        o->f448 = c->u2;
        o->f452 = c->u4;
        o->f456 = c->u6;
        o->f512 = c->f20;
        o->f460 = (int)(c->h88 / c->f20);
        o->f460 = MIN(o->f460, last);
        o->f464 = (int)(c->h90 / c->f20);
        o->f464 = MIN(o->f464, last);
        o->f468 = c->u8;
        ret = mem_array(m, o->f48, o->f444, 8, &o->f288);
        if (ret == 0)
            ret = mem_array2(m, o->f452, o->f48, o->f444, 8, &o->f292);
        if (ret == 0) {
            if (c->f28 != 0 && c->f28[1] <= 10) {
                o->f428 = c->f28[1];
                ret = mem_alloc(m, o->f428, 4, (void **)&o->f424);
                if (ret == 0) {
                    const int *t = c->f28 + c->f28[0];
                    int over = 0;
                    int i;

                    for (i = 0; i < o->f428; i++)
                        o->f424[i] = (int)(t[i] / c->f20 + 0.5f);
                    for (i = 0; i < o->f428; i++) {
                        over += o->f424[i] > last;
                        if (i != 0 && o->f424[i] <= o->f424[i - 1])
                            ret = 0x400;
                    }
                    o->f428 -= over;
                    if (o->f428 <= 2)
                        ret = 0x400;
                }
            } else
                ret = 0x400;
        }
        if (ret == 0)
            ret = mem_array2(m, o->f452, o->f48, o->f428, 8, &o->f296);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 8, &o->f300);
        if (ret == 0)
            ret = mem_alloc(m, o->f428, 8, &o->f304);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f448, 8, &o->f308);
        if (ret == 0)
            ret = mem_alloc(m, o->f428, 8, &o->f312);
        if (ret == 0)
            ret = mem_alloc(m, o->f444, 8, &o->f316);
        if (ret == 0)
            ret = mem_alloc(m, o->f444, 4, &o->f332);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f336);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f348);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f428, 4, &o->f340);
        if (ret == 0)
            ret = mem_alloc(m, o->f444, 4, &o->f344);
        if (ret == 0)
            ret = mem_alloc(m, o->f444, 4, &o->f352);
        if (ret == 0)
            ret = mem_alloc(m, o->f444, 4, &o->f356);
        if (ret == 0)
            ret = mem_alloc(m, o->f444, 4, &o->f360);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f364);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f368);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f372);
        if (ret == 0)
            ret = mem_array2(m, o->f452, 2, o->f444, 4, &o->f320);
        if (ret == 0)
            ret = mem_array2(m, o->f452, 2, o->f444, 4, &o->f324);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f328);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f376);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f380);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f428, 4, &o->f384);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f388);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f392);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f428, 4, &o->f412);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f416);
        if (ret == 0)
            ret = mem_array(m, o->f452, o->f444, 4, &o->f420);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f396);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f400);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f404);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 2, &o->f524);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f408);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f488);
        if (ret == 0)
            ret = mem_alloc(m, o->f452, 4, &o->f496);
        if (ret == 0) {
            o->f472 = (int)(474.0f / c->f20);
            o->f472 = MIN(o->f472, last);
            o->f476 = (int)(1809.0f / c->f20);
            o->f476 = MIN(o->f476, last);
            o->f480 = (int)(259.0f / c->f20);
            o->f484 = (int)(c->u8 * 25.0f / c->f16 + 0.5f);
            o->f484 = MIN(o->f48, o->f484);
            ret = mem_scratch(m, 1, o->f444 * 12, &o->f532);
        }
        if (ret == 0) {
            float rate;
            float inv;
            float scale;

            o->f516 = (short)(int)(c->f16 + 0.5f);
            rate = c->f16 * 0.172266006f;
            inv = 1.0f / c->f20;
            scale = c->f16 * 0.153125003f;

            o->f0 = level_curve(c->h44, c->f16);
            o->f4 = level_curve(c->h46, c->f16);
            o->f8 = level_curve(c->h48, c->f16);
            o->f12 = level_curve(c->h50, c->f16);
            o->f16 = level_curve(c->h40, c->f16);
            o->f20 = level_curve(c->h42, c->f16);
            o->f24 = db_to_gain(c->h52, c->f16);
            o->f28 = level_curve(c->h54, c->f16);
            o->f32 = db_to_gain(c->h56, c->f16);
            o->f36 = level_curve(c->h58, c->f16);
            o->f40 = db_to_gain(c->h60, 5.80498886f);
            o->f44 = level_curve(c->h62, 5.80498886f);
            o->f52 = level_exp((float)c->h36);
            o->f56 = level_exp((float)c->h64);
            o->f60 = level_exp((float)c->h66);
            o->f64 = level_curve(c->h68, 5.80498886f);
            o->f68 = level_curve(c->h70, c->f16);
            o->f72 = level_curve(c->h72, c->f16);
            o->f76 = level_curve(c->h74, c->f16);
            o->f80 = level_curve(c->h76, c->f16);
            o->f84 = db_to_gain(c->h78, c->f16);
            o->f88 = db_to_gain(c->h80, c->f16);
            o->f92 = level_curve(c->h82, c->f16);
            o->f96 = (short)(int)(c->h84 * inv);
            o->f100 = min_s(float_to_short(c->h86 * inv), last);
            o->f104 = level_exp((float)c->h92 * 2.0f);
            o->f108 = level_exp((float)c->h94 * 2.0f);
            o->f112 = c->h98 * 0.0009765625f;
            o->f120 = level_curve(c->h100, c->f16);
            o->f116 = level_exp((float)c->h96);
            o->f124 = db_to_gain(c->h102, c->f16);
            o->f128 = c->f32;
            o->f132 = level_exp((float)c->h104);
            o->f136 = level_exp((float)c->h106);
            o->f140 = level_exp((float)c->h108);
            o->f144 = db_to_gain(c->h110, c->f16);
            o->f148 = db_to_gain(c->h112, c->f16);
            o->f152 = level_curve(c->h114, c->f16);
            o->f156 = level_exp((float)c->h116);
            o->f160 = level_exp((float)c->h118);
            o->f164 = level_exp((float)c->h120);
            o->f168 = level_exp((float)c->h122);
            o->f172 = level_exp((float)c->h124);
            o->f176 = level_exp((float)c->h126);
            o->f180 = level_exp((float)c->h128);
            o->f184 = level_exp((float)c->h130);
            o->f188 = level_exp((float)c->h132);
            o->f192 = level_exp((float)c->h134);
            o->f196 = level_exp((float)c->h136);
            o->f200 = level_exp((float)c->h138);
            o->f224 = level_exp((float)c->h150);
            o->f228 = level_exp((float)c->h152);
            o->f232 = level_curve(c->h158, 5.80498886f);
            o->f240 = level_curve(c->h156, c->f16);
            o->f236 = db_to_gain(c->h154, c->f16);
            o->f244 = c->h160 * 0.0009765625f;
            o->f204 = c->h140 * 0.0009765625f;
            o->f208 = c->h142 * 0.0009765625f;
            o->f212 = c->h144 * 0.0009765625f;
            o->f216 = c->h146 * 0.0009765625f;
            o->f220 = c->h148 * 0.0009765625f;
            o->f248 = level_exp((float)c->h162) * rate * scale;
            o->f252 = level_exp((float)c->h164) * rate * scale;
            o->f256 = level_exp((float)c->h166) * rate * scale;
            o->f260 = level_exp((float)c->h168) * rate * scale;
            o->f264 = level_exp((float)c->h170) * rate * scale;
            o->f268 = level_exp((float)c->h38) / rate;
            o->f272 = level_exp((float)c->h172);
            o->f528 = c->h174;
            o->f276 = level_exp((float)c->h176);
            o->f280 = level_exp((float)c->h178);
            o->f284 = (short)(int)(c->h180 / c->f16 + 0.5f);
            w->f0 = o->f308;
            w->f8 = o->f416;
            w->f12 = o->f292;
            ret = mem_alloc(m, o->f444, 4, &w->f4);
            if (ret == 0)
                ret = reset_core(o);
        }
    }
    return ret;
}
