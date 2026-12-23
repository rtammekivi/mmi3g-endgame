/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "GMapSegmentRegions.h"

int sceneryRegionsRising(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925a930");
int sceneryRegionsRising(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeRising(min, from, to, max);
}

int sceneryRegionsFalling(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925ab66");
int sceneryRegionsFalling(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeFalling(min, from, to, max);
}

int sceneryRegionsAtCorner(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to) __asm__("FUN_0925aee2");
int sceneryRegionsAtCorner(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to)
{
    return computeAtCorner(min, from, to);
}

int sceneryRegionsFallingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925af32");
int sceneryRegionsFallingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeFallingBack(min, from, to, max);
}

int sceneryRegionsRisingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925b164");
int sceneryRegionsRisingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeRisingBack(min, from, to, max);
}
