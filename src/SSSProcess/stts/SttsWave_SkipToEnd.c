/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsWave_SkipToEnd(struct SttsWave *wave)
{
    unsigned int pos;

    if (wave == 0)
        return 0;
    if (wave->state != 4 && wave->state != 5) {
        for (pos = 1024; pos < wave->size && wave->state != 5 && wave->state != 4; pos += 1024)
            ;
        wave->state = 5;
    }
    return 0;
}

