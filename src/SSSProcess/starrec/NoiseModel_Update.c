/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern const int d_0817fe30[];

int NoiseModel_Update(struct NoiseModel *model, const int *in) __asm__("FUN_0810c79c");

int NoiseModel_Update(struct NoiseModel *model, const int *in)
{
    int *mean;
    int count;
    int i;
    int low;
    int high;

    if (*in > -640) {
        mean = model->mean;
        count = ++model->count;
        if (count < 500)
            count = 500;
        else if (count > 2000)
            count = 2000;
        in++;
        for (i = 0; i < model->size; i++) {
            mean[i] += ((in[i] << 18) - mean[i]) / count;
            high = model->input[i] + d_0817fe30[i];
            low = model->input[i] - d_0817fe30[i];
            if (mean[i] > high)
                mean[i] = high;
            if (mean[i] < low)
                mean[i] = low;
        }
    }
    return 0;
}
