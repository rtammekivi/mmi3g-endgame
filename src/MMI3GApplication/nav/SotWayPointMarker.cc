/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern STraceChannel sotPlot __asm__("d_09d6fbf8");

extern const char s_nullPointer[] __asm__("s_09925a6c");
extern const char s_plotPoint[] __asm__("s_09925a54");
extern const char s_plotText[] __asm__("s_09925ae8");
extern const char s_plotLine[] __asm__("s_09925b04");

void SotWayPointMarker::markPosition(const SNavPosition *position, int color)
{
    if (!m_isActive)
        return;
    sotTrace(&sotPlot, s_plotPoint, position->m_longitude, position->m_latitude, colorName(color));
}

void SotWayPointMarker::mark(const SNavPosition *position, const char *text, int color)
{
    if (!m_isActive)
        return;
    sotTrace(&sotPlot, s_plotPoint, position->m_longitude, position->m_latitude, colorName(color));
    if (!text) {
        sotTrace(&sotError, s_nullPointer, 84);
        return;
    }
    sotTrace(&sotPlot, s_plotText, position->m_longitude, position->m_latitude, colorName(color), text);
}

void SotWayPointMarker::markMatch(const SNavPosition *from, const SNavPosition *to, int color)
{
    if (!m_isActive)
        return;
    sotTrace(&sotPlot, s_plotLine, from->m_longitude, from->m_latitude, to->m_longitude, to->m_latitude, colorName(color));
}

void SotWayPointMarker::markPoint(const SotWayPoint *point, int color)
{
    if (!m_isActive)
        return;
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 121);
        return;
    }
    sotTrace(&sotPlot, s_plotPoint, point->longitude(), point->latitude(), colorName(color));
}

void SotWayPointMarker::markText(const SotWayPoint *point, const char *text, int color)
{
    if (!m_isActive)
        return;
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 133);
        return;
    }
    if (!text) {
        sotTrace(&sotError, s_nullPointer, 134);
        return;
    }
    sotTrace(&sotPlot, s_plotPoint, point->longitude(), point->latitude(), colorName(color));
    sotTrace(&sotPlot, s_plotText, point->longitude(), point->latitude(), colorName(color), text);
}

void SotWayPointMarker::markLine(const SotWayPoint *from, const SotWayPoint *to, int color)
{
    if (!m_isActive)
        return;
    if (!from) {
        sotTrace(&sotError, s_nullPointer, 149);
        return;
    }
    if (!to) {
        sotTrace(&sotError, s_nullPointer, 150);
        return;
    }
    sotTrace(&sotPlot, s_plotLine, from->longitude(), from->latitude(), to->longitude(), to->latitude(), colorName(color));
}
