/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN15CGMapScaleRangeC1ERKS_=0x08d33000 */
#include "CGMapViewerApp.h"

class CNavTrailSegmentId {
public:
    bool operator==(const CNavTrailSegmentId &other) const __asm__("FUN_081b029c");

private:
    int m_data[5];
};

struct CGMapSegmentKey {
    int m_id;
    unsigned char m_type;
    CNavTrailSegmentId m_segment;
    int m_offset;

    int operator==(const CGMapSegmentKey &other) const __asm__("FUN_08d316fc");
};

struct CGMapSegment : CGMapSegmentKey {
    int operator==(const CGMapSegment &other) const __asm__("FUN_08d3174c");

    int m_direction;
};

int CGMapSegmentKey::operator==(const CGMapSegmentKey &other) const
{
    return m_type == other.m_type && m_segment == other.m_segment && m_offset == other.m_offset;
}

int CGMapSegment::operator==(const CGMapSegment &other) const
{
    return CGMapSegmentKey::operator==(other) && m_id == other.m_id && m_direction == other.m_direction;
}

struct CGMapPointList {
    bool operator==(const CGMapPointList &other) const __asm__("FUN_08d31f20");

    int m_count;
    int m_capacity;
    CGMapPoint *m_points;
};

struct CGMapPolygon {
    int operator==(const CGMapPolygon &other) const __asm__("FUN_08d31f4c");

    int m_type;
    int m_style;
    int m_reserved;
    CGMapPointList m_points;
};

int CGMapPolygon::operator==(const CGMapPolygon &other) const
{
    return m_type == other.m_type && m_style == other.m_style && m_points == other.m_points;
}

struct CGMapScaleRange {
    CGMapScaleRange(const CGMapScaleRange &other);

    float m_minimum;
    float m_maximum;
};

CGMapScaleRange::CGMapScaleRange(const CGMapScaleRange &other) : m_minimum(other.m_minimum), m_maximum(other.m_maximum)
{
}
