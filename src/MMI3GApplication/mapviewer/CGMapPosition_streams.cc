/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN11CGMapCameraC1Ev=0x08d30aa4 _ZN17CGMapMeasurePointC1ERK13CGMapPosition=0x08d30bc0 _ZN17CGMapMeasurePointC1ERK10CGMapPoint=0x08d30c50 */
#include "CGMapViewerApp.h"

CHBOutputStream &operator<<(CHBOutputStream &stream, const double &value) __asm__("FUN_08d2e2ca");
CHBInputStream &operator>>(CHBInputStream &stream, double &value) __asm__("FUN_08d2e2ac");
CHBOutputStream &writePosition(CHBOutputStream &stream, const CGMapGeoPosition &position) __asm__("FUN_08d31ba8");

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapPosition &position)
{
    double x = position.m_x;
    stream << x;
    double y = position.m_y;
    stream << y;
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGMapPosition &position)
{
    double x;
    double y;
    stream >> x;
    stream >> y;
    position.m_x = x;
    position.m_y = y;
    return stream;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapArea &area)
{
    writePosition(stream, *(const CGMapGeoPosition *)&area.m_origin);
    const CGMapPoint &size = *(const CGMapPoint *)&area.m_width;
    int width = size.m_x;
    writeEnum(stream, width);
    int height = size.m_y;
    writeEnum(stream, height);
    return stream;
}

CGMapCamera::CGMapCamera() : m_center(0.0, 0.0), m_offset(0, 0), m_rotation(0), m_scale(1.0f)
{
}

CGMapCamera &CGMapCamera::operator=(const CGMapCamera &other)
{
    if (&other != this) {
        m_center = other.m_center;
        m_offset = other.m_offset;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
    }
    return *this;
}

struct CGMapScreenOffset {
    CGMapScreenOffset &operator=(const CGMapPoint &point)
    {
        m_x = point.m_x;
        m_y = point.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

class CGMapMeasurePoint {
public:
    CGMapMeasurePoint(const CGMapPosition &position);
    CGMapMeasurePoint(const CGMapPoint &point);

private:
    CGMapPosition m_position;
    CGMapScreenOffset m_point;
};

CGMapMeasurePoint::CGMapMeasurePoint(const CGMapPosition &position)
{
    m_position = position;
    m_point.m_x = (int)position.m_x;
    m_point.m_y = (int)position.m_y;
}

CGMapMeasurePoint::CGMapMeasurePoint(const CGMapPoint &point)
{
    m_point = point;
    m_position.m_x = point.m_x;
    m_position.m_y = point.m_y;
}
