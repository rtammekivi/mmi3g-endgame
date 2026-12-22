/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN14CNavCoordinateC1Ev=0x0820827c _ZN14CNavCoordinateC1ERKS_=0x08208230 */
#include "CNavRectangle.h"

void CNavRectangle::extend(const CNavCoordinate &position)
{
    if (isEmpty()) {
        m_maximum = CNavCoordinate(position);
        m_minimum = CNavCoordinate(position);
    } else {
        if (position.longitude() < m_minimum.longitude())
            m_minimum.setLongitude(position.longitude());
        if (position.latitude() < m_minimum.latitude())
            m_minimum.setLatitude(position.latitude());
        if (position.longitude() > m_maximum.longitude())
            m_maximum.setLongitude(position.longitude());
        if (position.latitude() > m_maximum.latitude())
            m_maximum.setLatitude(position.latitude());
    }
}

SWgsRectangle CNavRectangle::toWgs() const
{
    CNavCoordinate maximum;
    CNavCoordinate minimum;
    toNavigation(*(const SNavPoint *)&m_maximum, &maximum);
    toNavigation(*(const SNavPoint *)&m_minimum, &minimum);
    SWgsRectangle rectangle;
    rectangle.m_maximum.m_longitude = maximum.m_longitude;
    rectangle.m_maximum.m_latitude = maximum.m_latitude;
    rectangle.m_minimum.m_longitude = minimum.m_longitude;
    rectangle.m_minimum.m_latitude = minimum.m_latitude;
    return rectangle;
}

bool CNavRectangle::contains(const CNavCoordinate &position) const
{
    return position.longitude() >= m_minimum.longitude() && position.longitude() <= m_maximum.longitude()
        && position.latitude() >= m_minimum.latitude() && position.latitude() <= m_maximum.latitude();
}
