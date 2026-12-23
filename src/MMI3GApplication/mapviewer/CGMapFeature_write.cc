/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGMapViewerApp.h"
#include "CGMapFeature.h"

CHBOutputStream &writeFlag(CHBOutputStream &stream, const int &flag) __asm__("FUN_0805edb2");
CHBOutputStream &writeKind(CHBOutputStream &stream, const int &kind) __asm__("FUN_08d30302");
CHBOutputStream &writeRange(CHBOutputStream &stream, const void *range) __asm__("FUN_08d3079c");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGPathSection &section) __asm__("FUN_08d304bc");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapFeature &feature) __asm__("FUN_08d307c0");

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapFeature &feature)
{
    int hasRange = feature.m_hasRange;
    writeFlag(stream, hasRange);
    int hasSection = feature.m_hasSection;
    writeFlag(stream, hasSection);
    int kind = feature.m_kind;
    writeKind(stream, kind);
    int dayColor = feature.m_dayColor;
    writeEnum(stream, dayColor);
    int nightColor = feature.m_nightColor;
    writeEnum(stream, nightColor);
    int isZoomable = feature.m_isZoomable;
    writeKind(stream, isZoomable);
    if (feature.m_hasRange)
        writeRange(stream, feature.range());
    if (feature.m_hasSection)
        stream << *feature.section();
    return stream;
}
