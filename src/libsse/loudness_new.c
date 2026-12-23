#include "sse.h"
typedef struct {
    int f0, f4, f8;
    const float *f12;
    void *f16;
    const float *f20;
    void *f24;
    const float *f28;
    void *f32;
    float *f36, *f40, *f44;
    int f48, f52, f56;
    float f60, f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104, f108, f112, f116, f120, f124, f128, f132, f136, f140, f144, f148, f152, f156, f160, f164, f168, f172, f176, f180, f184, f188, f192, f196, f200, f204, f208, f212, f216, f220, f224;
} Obj;

static const float high_cut[18] = { 2, 16, 3, 0.00698176958f, -0.0115224458f, 0.00698176958f, 1.47221124f, 0.651009262f, 1, -0.474331319f, 1, 1.00474989f, 0.817777276f, 1, 0.0033188602f, 1, 0.726230145f, 0.949718714f };
static const float mid_cut[18] = { 2, 16, 3, 0.0641605258f, -0.120668232f, 0.0641605258f, 0.777402818f, 0.440692723f, 1, -1.37647903f, 1, -0.300105989f, 0.804826856f, 1, -1.11523259f, 1, -0.69254905f, 0.957131922f };
static const float low_cut[18] = { 2, 16, 3, 0.000865649141f, 0.000865649141f, 0, -0.834644258f, 0, 1, -1.59889424f, 1, -1.73577785f, 0.762263238f, 1, -1.83666885f, 1, -1.88530648f, 0.911204875f };
extern double _Sin(double x, int n);
extern float level_exp(float x);
extern int vec_new(SseMem *m, int n, void **out);
extern int reset_window(Obj *o);
int loudness_new(SseMem *m, unsigned short n, short k, short a, short b, short c, short d, short len, const float *ta, const float *tb, const float *tc, Obj **out)
{
    int ret;
    Obj *o = 0;
    float window[16];
    float step;
    const float *t;
    int i;

    if (out == 0)
        ret = 0x101;
    else if (*out != 0)
        ret = 0x104;
    else if (len < 1 || len > 16)
        ret = 0x10f;
    else {
        ret = mem_bytes(m, 228, (void **)out);
        o = *out;
    }
    if (ret == 0) {
        o->f0 = n;
        o->f48 = len;
        o->f116 = level_exp(a);
        o->f120 = level_exp(b);
        o->f208 = level_exp(c);
        o->f212 = level_exp(d);
        o->f4 = k;
        o->f72 = 0.95f;
        o->f76 = 0.99f;
        o->f80 = 0.8f;
        o->f84 = 1.05f;
        o->f88 = 0.995f;
        o->f148 = 1.00005f;
        o->f152 = 1.00005f;
        o->f156 = 0.99f;
        o->f160 = 0.99f;
        o->f188 = 0.005f;
        o->f132 = 1.0001f;
        o->f136 = 0.9999f;
        for (i = 0; i < k - 1; i++) {
            o->f88 *= 0.995f;
            o->f148 *= 1.00005f;
            o->f152 *= 1.00005f;
            o->f156 *= 0.99f;
            o->f160 *= 0.99f;
            o->f188 *= 0.005f;
            o->f132 *= 1.0001f;
            o->f136 *= 0.9999f;
        }
        o->f124 = 0.01f;
        o->f128 = 0.01f;
        o->f172 = 0.01f;
        o->f176 = 0.01f;
        o->f192 = 0.3f;
        o->f196 = 3.0f;
        o->f204 = 0.3f;
        o->f60 = 1.2f;
        o->f64 = 1.0f;
        o->f68 = 1.0f;
        ret = mem_alloc(m, o->f0, 4, (void **)&o->f40);
        if (ret == 0)
            ret = mem_alloc(m, o->f0, 4, (void **)&o->f36);
        if (ret == 0) {
            step = 6.28318548f / o->f48;
            for (i = 0; i < o->f48; i++)
                window[i] = _Sin(i * step, 1);
            if (ret == 0)
                ret = mem_alloc(m, o->f0 + o->f48, 4, (void **)&o->f44);
            if (ret == 0) {
                step = 6.28318548f / o->f48;
                for (i = 0; i < o->f48; i++)
                    window[i] = _Sin(i * step, 1);
                for (i = 0; i < o->f0 + o->f48; i++)
                    o->f44[i] = window[i % o->f48];
                if (ret == 0) {
                    t = ta != 0 ? ta : low_cut;
                    o->f12 = &t[(int)t[0]];
                    ret = vec_new(m, (int)*o->f12, &o->f16);
                    if (ret == 0) {
                        t = tb != 0 ? tb : mid_cut;
                        o->f20 = &t[(int)t[0]];
                        ret = vec_new(m, (int)*o->f20, &o->f24);
                        if (ret == 0) {
                            t = tc != 0 ? tc : high_cut;
                            o->f28 = &t[(int)t[0]];
                            ret = vec_new(m, (int)*o->f28, &o->f32);
                            if (ret == 0)
                                ret = reset_window(o);
                        }
                    }
                }
            }
        }
    }
    return ret;
}
