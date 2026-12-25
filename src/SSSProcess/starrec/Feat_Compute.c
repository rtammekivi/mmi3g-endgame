/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct FloatFeat {
    float *values;
    float gain;
};

struct Complex {
    float re;
    float im;
};

struct FeatBank {
    int f0[2];
    int order;
    int *first;
    int *count;
    float *weights;
};

double StarRec_PAL_log10(double x);
int Feat_Compute(struct FeatBank *bank, struct FloatFeat *feat, struct Complex *data, int shift) __asm__("FUN_0810e4fc");

int Feat_Compute(struct FeatBank *bank, struct FloatFeat *feat, struct Complex *data, int shift)
{
    float total = 0.0f;
    float *weights = bank->weights;
    int i;

    for (i = 0; i < bank->order; i++) {
        float sum = 0.0f;
        int *first = bank->first;
        int *count = bank->count;
        struct Complex *start = data + first[i];
        struct Complex *end = start + count[i];
        struct Complex *p = start;

        while (p != end) {
            float re = p->re;
            float im = p->im;
            float w = *weights++;

            p++;
            sum += re * w * re;
            sum += w * im * im;
        }
        feat->values[i + 1] = (float)StarRec_PAL_log10(sum > 8.0f ? sum : 8.0) + (float)shift * (float)StarRec_PAL_log10(4.0);
        total += sum;
    }
    feat->values[0] = (float)StarRec_PAL_log10(total > 8.0f ? total : 8.0) + (float)shift * (float)StarRec_PAL_log10(4.0);
    if (shift < 0)
        feat->gain = total / (1 << (-2 * shift));
    else
        feat->gain = total * (1 << (2 * shift));
    return 0;
}
