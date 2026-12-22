/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGWavePlayerDevImpl.h"

int CWaveSetUp::operator==(const CWaveSetUp &other) const
{
    bool equal = false;
    if (this != &other) {
        if (index() == other.index() && repeatCount() == other.repeatCount() && pulsTime() == other.pulsTime() &&
            pauseTime() == other.pauseTime())
            equal = true;
    } else {
        equal = true;
    }
    return equal;
}
