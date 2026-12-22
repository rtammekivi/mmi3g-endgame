/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int NoiseModel_Reset(struct NoiseModel *model)
{
    int *mean = model->mean;
    int *input = model->input;
    int i;

    for (i = 0; i < model->size; i++)
        mean[i] = input[i];
    model->count = 0;
    return 0;
}
