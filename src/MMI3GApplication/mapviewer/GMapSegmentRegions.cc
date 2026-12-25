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

int mapRegionsAboveMinimumBetween15(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256276");
int mapRegionsAboveMinimumBetween15(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeAboveMinimum(min, from, to);
}

int mapRegionsAboveMinimumBetween1D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256314");
int mapRegionsAboveMinimumBetween1D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeAboveMinimum(min, from, to);
}

int mapRegionsBelowMaximumBetween7D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256642");
int mapRegionsBelowMaximumBetween7D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(from, to, max);
}

int mapRegionsBelowMaximumBetween7E(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256690");
int mapRegionsBelowMaximumBetween7E(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(from, to, max);
}

int mapRegionsBelowMaximumBackBetweenC8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_092567d6");
int mapRegionsBelowMaximumBackBetweenC8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(to, from, max);
}

int mapRegionsBelowMaximumBackBetweenD4(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256874");
int mapRegionsBelowMaximumBackBetweenD4(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(to, from, max);
}

int mapRegionsBelowMaximumBackBetweenD8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256912");
int mapRegionsBelowMaximumBackBetweenD8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(to, from, max);
}

int mapRegionsAboveMinimum(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to) __asm__("FUN_09256228");
int mapRegionsAboveMinimum(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to)
{
    return computeAboveMinimum(min, from, to);
}

int mapRegionsBelowMaximum(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_09256410");
int mapRegionsBelowMaximum(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(from, to, max);
}
