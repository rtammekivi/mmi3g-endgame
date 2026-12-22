/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct FloatFeat {
    float *values;
    float gain;
};

struct IntFeat {
    int *values;
    int gain;
};

struct FeatSize {
    int f0[2];
    int order;
};

int Feat_ToInt(const struct FloatFeat *in, struct IntFeat *out, const struct FeatSize *size) __asm__("FUN_0810e760");

int Feat_ToInt(const struct FloatFeat *in, struct IntFeat *out, const struct FeatSize *size)
{
    int i;

    out->gain = in->gain + 0.5f < 2147483648.0f ? (int)(in->gain + 0.5f) : 0x7fffffff;
    for (i = 0; i < size->order + 1; i++) {
        if (in->values[i] > 0.0f)
            out->values[i] = in->values[i] * 1024.0f + 0.5f;
        else
            out->values[i] = in->values[i] * 1024.0f - 0.5f;
    }
    return 0;
}
