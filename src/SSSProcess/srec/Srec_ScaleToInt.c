/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

double StarRec_PAL_log(double value);
void Srec_ScaleToInt(const float *in, int *out, int count, struct SrecScale scale) __asm__("FUN_080c13a0");

void Srec_ScaleToInt(const float *in, int *out, int count, struct SrecScale scale)
{
    int i;
    float value;

    if (in && out) switch (scale.mode) {
    case 0:
        for (i = 0; i < count; i++) {
            value = in[i] * scale.factor;
            out[i] = value > 0 ? (int)(value + 0.5f) : (int)(value - 0.5f);
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            value = -(float)StarRec_PAL_log(in[i]) * scale.factor;
            out[i] = value > 0 ? (int)(value + 0.5f) : (int)(value - 0.5f);
        }
        break;
    }
}
