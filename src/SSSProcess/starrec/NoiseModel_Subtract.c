/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int NoiseModel_Subtract(struct NoiseModel *model, const int *in, int *out)
{
    int *mean = model->mean;
    int i;

    *out++ = *in++;
    for (i = 0; i < model->size; i++)
        out[i] = in[i] - mean[i] / 0x40000;
    return 0;
}
