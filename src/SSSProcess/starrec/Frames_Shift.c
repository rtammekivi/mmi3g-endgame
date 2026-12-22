/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void Frames_Shift(struct Frames *frames, int count)
{
    int i;

    if (count <= 2) {
        for (i = 0; i < 4; i++)
            frames->now[i] = frames->last[i];
        for (; i < 25; i++)
            frames->now[i] = 0;
    } else {
        StarRec_PAL_memcpy(frames->now, frames->last, sizeof(frames->now));
    }
}
