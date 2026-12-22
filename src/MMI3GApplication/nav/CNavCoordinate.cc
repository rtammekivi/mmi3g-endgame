/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN14CNavCoordinateC1ERKS_=0x08208230 convertCoordinates=0x08e81000 __movstrSI12_i4=0x0804d180 _ZN14CNavCoordinateC1Ev=0x0820827c _ZN14CNavCoordinateC1ERK9SNavPoint=0x08208290 _ZN14CNavPointValueC1Eii=0x08e9d2a8 _ZN13CNavPointPairC1Eii=0x082081d8 */
#include "CNavCoordinate.h"

extern const CNavCoordinate invalidCoordinate __asm__("d_0943586c");

CNavCoordinate::CNavCoordinate(const SNavPoint &point)
{
    reset();
    convertCoordinates(eFormatWgs84, point.m_longitude, point.m_latitude, eFormatNavigation, &m_longitude, &m_latitude);
}

void toNavigation(const SNavPoint &point, CNavCoordinate *target)
{
    *target = CNavCoordinate(invalidCoordinate);
    convertCoordinates(eFormatNavigation, point.m_longitude, point.m_latitude, eFormatWgs84, &target->m_longitude,
                       &target->m_latitude);
}

CNavPointValue toNavigationPoint(const SNavPoint &point)
{
    CNavCoordinate converted;
    toNavigation(point, &converted);
    return CNavPointValue(converted.m_longitude, converted.m_latitude);
}

CNavPointPair pointPair(const SNavPoint &point)
{
    return CNavPointPair(point.m_longitude, point.m_latitude);
}
