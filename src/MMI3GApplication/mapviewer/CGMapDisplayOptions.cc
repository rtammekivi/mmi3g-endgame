/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGMapViewerApp.h"

struct CGMapDisplayOptions {
    int operator==(const CGMapDisplayOptions &other) const __asm__("FUN_08d3189c");

    unsigned short m_id;
    int m_scale;
    unsigned short m_style;
    int m_minimum;
    int m_maximum;
    int m_isEnabled;
    int m_isVisible;
    int m_mode;
    int m_hasIcons;
    int m_hasLabels;
    int m_hasTraffic;
    int m_hasRoute;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapDisplayOptions &options) __asm__("FUN_08d31964");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapDisplayOptions &options) __asm__("FUN_08d31a30");

int CGMapDisplayOptions::operator==(const CGMapDisplayOptions &other) const
{
    return m_id == other.m_id && m_scale == other.m_scale && m_style == other.m_style && m_minimum == other.m_minimum && m_maximum == other.m_maximum && m_isEnabled == other.m_isEnabled && m_isVisible == other.m_isVisible && m_mode == other.m_mode && m_hasIcons == other.m_hasIcons && m_hasLabels == other.m_hasLabels && m_hasTraffic == other.m_hasTraffic && m_hasRoute == other.m_hasRoute;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapDisplayOptions &options)
{
    int id = options.m_id;
    stream << id;
    int scale = options.m_scale;
    stream << scale;
    int style = options.m_style;
    stream << style;
    int minimum = options.m_minimum;
    stream << minimum;
    int maximum = options.m_maximum;
    stream << maximum;
    int isEnabled = options.m_isEnabled != 0;
    stream << isEnabled;
    int isVisible = options.m_isVisible != 0;
    stream << isVisible;
    int mode = options.m_mode;
    stream << mode;
    int hasIcons = options.m_hasIcons;
    stream << hasIcons;
    int hasLabels = options.m_hasLabels;
    stream << hasLabels;
    int hasTraffic = options.m_hasTraffic;
    stream << hasTraffic;
    int hasRoute = options.m_hasRoute;
    stream << hasRoute;
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGMapDisplayOptions &options)
{
    int value = 0;
    int scale = 0;
    stream >> value;
    stream >> scale;
    options.m_id = value;
    options.m_scale = scale;
    stream >> value;
    options.m_style = value;
    stream >> value;
    options.m_minimum = value;
    stream >> value;
    options.m_maximum = value;
    stream >> value;
    options.m_isEnabled = value != 0;
    stream >> value;
    options.m_isVisible = value != 0;
    stream >> value;
    options.m_mode = value;
    stream >> value;
    options.m_hasIcons = value != 0;
    stream >> value;
    options.m_hasLabels = value != 0;
    stream >> value;
    options.m_hasTraffic = value != 0;
    stream >> value;
    options.m_hasRoute = value != 0;
    return stream;
}
