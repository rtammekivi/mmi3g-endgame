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

int sceneryRegionsAboveMinimumBetween15(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925aa2c");
int sceneryRegionsAboveMinimumBetween15(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeAboveMinimum(min, from, to);
}

int sceneryRegionsAboveMinimumBetween1D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925aa7a");
int sceneryRegionsAboveMinimumBetween1D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeAboveMinimum(min, from, to);
}

int sceneryRegionsAboveMinimumBetween35(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925ab18");
int sceneryRegionsAboveMinimumBetween35(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeAboveMinimum(min, from, to);
}

int sceneryRegionsBelowMaximumBetween3E(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925ac14");
int sceneryRegionsBelowMaximumBetween3E(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(from, to, max);
}

int sceneryRegionsBelowMaximumBetween7D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925ae46");
int sceneryRegionsBelowMaximumBetween7D(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(from, to, max);
}

int sceneryRegionsBelowMaximumBetween7E(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925ae94");
int sceneryRegionsBelowMaximumBetween7E(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(from, to, max);
}

int sceneryRegionsBelowMaximumBackBetweenC8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925afda");
int sceneryRegionsBelowMaximumBackBetweenC8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(to, from, max);
}

int sceneryRegionsBelowMaximumBackBetweenD4(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925b078");
int sceneryRegionsBelowMaximumBackBetweenD4(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(to, from, max);
}

int sceneryRegionsBelowMaximumBackBetweenD8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max) __asm__("FUN_0925b116");
int sceneryRegionsBelowMaximumBackBetweenD8(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return computeBelowMaximum(to, from, max);
}
