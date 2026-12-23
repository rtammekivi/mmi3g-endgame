/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "GMapSegmentRegions.h"

int mapRegionsRising(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925612c");
int mapRegionsRising(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeRising(min, from, to, max);
}

int mapRegionsFalling(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256362");
int mapRegionsFalling(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeFalling(min, from, to, max);
}

int mapRegionsAtCorner(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to) __asm__("FUN_092566de");
int mapRegionsAtCorner(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to)
{
    return computeAtCorner(min, from, to);
}

int mapRegionsFallingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925672e");
int mapRegionsFallingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeFallingBack(min, from, to, max);
}

int mapRegionsRisingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256960");
int mapRegionsRisingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeRisingBack(min, from, to, max);
}
