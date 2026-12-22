/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN13CGMapViewRectC1Ev=0x080bbd60 _ZN13CGMapViewRectC1ERKS_=0x08121ba0 _ZN15CGMapViewLimitsC1ERKS_=0x08d31c28 _ZN15CGMapViewLimitsC1Ev=0x08d31cb4 */
#include "CGMapViewerApp.h"

struct CGMapViewRect {
    CGMapViewRect();
    CGMapViewRect(const CGMapViewRect &other);

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct CGMapLimitPosition {
    CGMapLimitPosition(double x, double y) : m_x(x), m_y(y) {}
    CGMapLimitPosition(const CGMapLimitPosition &other) : m_x(other.m_x), m_y(other.m_y) {}

    double m_x;
    double m_y;
};

struct CGMapViewLimits {
    CGMapViewLimits();
    CGMapViewLimits(const CGMapViewLimits &other);

    CGMapLimitPosition m_minimum;
    CGMapLimitPosition m_maximum;
    int m_level;
    float m_scale;
    CGMapViewRect m_rect;
    unsigned short m_flags;
    int m_first;
    int m_last;
    int m_mode;
};

CGMapViewLimits::CGMapViewLimits(const CGMapViewLimits &other) : m_minimum(other.m_minimum), m_maximum(other.m_maximum), m_level(other.m_level), m_scale(other.m_scale), m_rect(other.m_rect), m_flags(other.m_flags), m_first(other.m_first), m_last(other.m_last), m_mode(other.m_mode)
{
}

CGMapViewLimits::CGMapViewLimits() : m_minimum(0.0, 0.0), m_maximum(0.0, 0.0), m_level(0), m_scale(0.0f), m_flags(0), m_first(0), m_last(0), m_mode(5)
{
}

struct CGMapRangeInfo {
    int m_kind;
    int m_first;
    int m_last;
    int m_value;
};

CHBInputStream &operator>>(CHBInputStream &stream, CGMapRangeInfo &range) __asm__("FUN_08d31b54");

CHBInputStream &operator>>(CHBInputStream &stream, CGMapRangeInfo &range)
{
    int kind = 0;
    readEnum(stream, kind);
    readEnum(stream, range.m_first);
    readEnum(stream, range.m_last);
    stream >> range.m_value;
    range.m_kind = kind;
    return stream;
}
