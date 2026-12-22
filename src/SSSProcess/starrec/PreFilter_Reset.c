/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void PreFilter_Reset(struct PreFilter *filter)
{
    int i;
    int n = filter->size;

    for (i = 0; i < n; i++)
        filter->state[i] = 0.0f;
    filter->count = 0;
    filter->first = 1;
}
