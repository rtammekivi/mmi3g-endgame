/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void PNetPath_Init(struct PNetPath *path)
{
    path->f0 = -1;
    path->f132 = 0;
    path->f128 = 1;
    path->f136 = -1;
    path->f4 = -1;
    path->f8 = -1;
    path->f32 = 0;
}
