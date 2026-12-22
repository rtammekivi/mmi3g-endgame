/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGTimeImpl.h"

CTickRate CSGTimeClock::maxForwardRate()
{
    return CTickRate(2.0);
}

CTickRate CSGTimeClock::maxBackwardRate()
{
    return CTickRate(2.0);
}
