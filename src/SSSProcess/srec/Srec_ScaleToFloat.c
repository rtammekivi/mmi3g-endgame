/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

double StarRec_PAL_exp(double value);
void Srec_ScaleToFloat(const int *in, float *out, int count, struct SrecScale scale) __asm__("FUN_080c1528");

void Srec_ScaleToFloat(const int *in, float *out, int count, struct SrecScale scale)
{
    int i;

    if (in && out) switch (scale.mode) {
    case 0:
        for (i = 0; i < count; i++)
            out[i] = in[i] * scale.factor;
        break;
    case 2:
        for (i = 0; i < count; i++)
            out[i] = StarRec_PAL_exp(-(double)in[i] * scale.factor);
        break;
    }
}
