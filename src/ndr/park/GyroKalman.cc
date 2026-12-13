/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include "../GyroKalman.h"

int GyroKalman::HeadingDeg()
{
    int d;
    if (UseGps())
        d = (int)(mHeading * 57.29578f);
    else
        d = mHeadingDeg;
    d = 90 - d;
    if (d < 0)
        d += 360;
    return d;
}

