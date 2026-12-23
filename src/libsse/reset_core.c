#include "sse.h"

typedef struct {
    char pad0[0x30 - 0x0];
    int f30;
    float f34;
    char pad38[0x120 - 0x38];
    float **f120;
    float ***f124;
    float ***f128;
    char pad12c[0x140 - 0x12c];
    float ***f140;
    float ***f144;
    int *f148;
    float *f14c;
    float **f150;
    float **f154;
    float *f158;
    float **f15c;
    char pad160[0x164 - 0x160];
    float *f164;
    float *f168;
    float **f16c;
    float **f170;
    float **f174;
    float **f178;
    float **f17c;
    float **f180;
    char pad184[0x18c - 0x184];
    float *f18c;
    float *f190;
    float *f194;
    float *f198;
    float **f19c;
    int *f1a0;
    float **f1a4;
    char pad1a8[0x1ac - 0x1a8];
    int f1ac;
    int f1b0;
    int f1b4;
    int f1b8;
    int f1bc;
    char pad1c0[0x1c4 - 0x1c0];
    int f1c4;
    char pad1c8[0x1d8 - 0x1c8];
    int f1d8;
    char pad1dc[0x1e8 - 0x1dc];
    int *f1e8;
    int f1ec;
    float *f1f0;
    float f1f4;
    int f1f8;
    float f1fc;
    char pad200[0x206 - 0x200];
    short f206;
    short f208;
    char pad20a[0x20c - 0x20a];
    short *f20c;
} Core;

void fill_float(float *p, float v, int n);
void fill_one(float *p, float v, int n);

int reset_core(Core *o)
{
    int ret = 0;
    int i;
    int j;

    if (o == 0)
        ret = 0x102;
    else {
        o->f1b0 = 0;
        o->f1b8 = 1;
        o->f1b4 = 1000;
        o->f1f8 = 0;
        o->f1ec = 1;
        o->f1fc = 0.2f;
        o->f206 = 0;
        o->f208 = 32000;
        o->f1f4 = 1.0f;
        for (i = 0; i < o->f30; i++)
            fill_float(o->f120[i], 0.0f, o->f1bc);
        for (i = 0; i < o->f1c4; i++)
            for (j = 0; j < o->f30; j++) {
                fill_float(o->f124[i][j], 0.0f, o->f1bc);
                fill_float(o->f128[i][j], 0.0f, o->f1ac);
            }
        fill_one(o->f14c, 0.0f, o->f1bc);
        fill_one(o->f158, 0.0f, o->f1bc);
        fill_one(o->f164, 0.0f, o->f1bc);
        fill_one(o->f168, 1000.0f, o->f1bc);
        fill_one(o->f18c, 0.0f, o->f1c4);
        fill_one(o->f190, 0.0f, o->f1c4);
        for (i = 0; i < o->f1c4; i++) {
            fill_one(o->f150[i], 10000.0f, o->f1bc);
            fill_one(o->f15c[i], 10000.0f, o->f1bc);
            fill_one(o->f16c[i], 10000.0f, o->f1bc);
            fill_one(o->f170[i], 10000.0f, o->f1bc);
            fill_one(o->f174[i], 0.0f, o->f1bc);
            StarRec_PAL_memset(o->f1a4[i], 0, o->f1bc * sizeof(float));
            fill_one(o->f178[i], o->f34, o->f1bc);
            fill_one(o->f17c[i], 1.0f, o->f1bc);
            for (j = 0; j < 2; j++) {
                fill_one(o->f140[i][j], 0.0f, o->f1bc);
                fill_one(o->f144[i][j], 0.0f, o->f1bc);
            }
            fill_one(o->f154[i], 10000.0f, o->f1ac);
            fill_one(o->f180[i], 1.0f, o->f1ac);
            StarRec_PAL_memset(o->f19c[i], 0, o->f1ac * sizeof(float));
            o->f1a0[i] = 0;
            o->f1e8[i] = o->f1d8;
            o->f1f0[i] = 1.0f;
            o->f148[i] = 0;
            o->f194[i] = 0.0f;
            o->f198[i] = 0.0f;
            o->f20c[i] = 32000;
        }
    }
    return ret;
}
