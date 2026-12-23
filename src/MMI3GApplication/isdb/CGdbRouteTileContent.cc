/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN20CGdbRouteTileContentC1Ev=0x09250c70 */
#include "CGdbRouteTileContent.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceSetRawRouteRange __asm__("d_099f4f40");
extern const CGnTraceContext traceSetLineArray __asm__("d_099f4f4c");
extern const CGnTraceContext traceSetPointArray __asm__("d_099f4f58");
extern const CGnTraceContext traceGetLine __asm__("d_099f4f64");
extern const CGnTraceContext traceGetPoint __asm__("d_099f4f80");
extern const TGdbRouteContentLine s_invalidLine __asm__("d_099f4f70");
extern const char s_orderedRange[] __asm__("s_099f4c64");
extern const char s_indexOutOfRange[] __asm__("s_099f4c8c");
extern const char s_isBehind[] __asm__("s_099f4cfc");
extern const char s_expectedBehindLines[] __asm__("s_099f4d18");
extern const char s_noLines[] __asm__("s_099f4d44");
extern const char s_linesAreZero[] __asm__("s_099f4d58");
extern const char s_expectedBehindPoints[] __asm__("s_099f4dc8");
extern const char s_noPoints[] __asm__("s_099f4df4");
extern const char s_pointsAreZero[] __asm__("s_099f4e0c");
extern const char s_isValidLine[] __asm__("s_099f4e54");
extern const char s_invalidLineVariables[] __asm__("s_099f4e84");
extern const char s_isValidPoint[] __asm__("s_099f4ef4");
extern const char s_invalidPointVariables[] __asm__("s_099f4f28");

CGdbRouteTileContent::CGdbRouteTileContent()
    : m_16(0), m_isComplete(1), m_currentLine(0xffff), m_firstRawRouteIndex(0), m_lastRawRouteIndex(0), m_numberOfLines(0),
      m_offsetToLines(0), m_numberOfPoints(0), m_offsetToPoints(0)
{
    m_lowerLeft.clear();
    m_upperRight.set(0, 0);
}

void CGdbRouteTileContent::setRawRouteRange(unsigned short firstRawRouteIndex, unsigned short lastRawRouteIndex)
{
    CGnTraceScope trace(&traceSetRawRouteRange);
    if (!(firstRawRouteIndex <= lastRawRouteIndex))
        GN_ASSERT(&traceSetRawRouteRange, GnError, 47, s_orderedRange, (s_indexOutOfRange));
    m_firstRawRouteIndex = firstRawRouteIndex;
    m_lastRawRouteIndex = lastRawRouteIndex;
}

void CGdbRouteTileContent::setLineArray(TGdbRouteContentLine *lines, unsigned short numberOfLines)
{
    CGnTraceScope trace(&traceSetLineArray);
    if (lines) {
        int adiff = reinterpret_cast<char *>(lines) - reinterpret_cast<char *>(this);
        if (!(adiff > static_cast<int>(sizeof(*this))))
            GN_ASSERT(&traceSetLineArray, GnError, 62, s_isBehind, (s_expectedBehindLines));
        m_offsetToLines = adiff;
        m_numberOfLines = numberOfLines;
    } else {
        if (!(numberOfLines == 0))
            GN_ASSERT(&traceSetLineArray, GnError, 68, s_noLines, (s_linesAreZero));
        m_numberOfLines = 0;
        m_offsetToLines = 0;
    }
}

void CGdbRouteTileContent::setPointArray(int *points, unsigned numberOfPointPairs)
{
    CGnTraceScope trace(&traceSetPointArray);
    if (points) {
        int adiff = reinterpret_cast<char *>(points) - reinterpret_cast<char *>(this);
        if (!(adiff > static_cast<int>(sizeof(*this))))
            GN_ASSERT(&traceSetPointArray, GnError, 83, s_isBehind, (s_expectedBehindPoints));
        m_offsetToPoints = adiff;
        m_numberOfPoints = numberOfPointPairs;
    } else {
        if (!(numberOfPointPairs == 0))
            GN_ASSERT(&traceSetPointArray, GnError, 89, s_noPoints, (s_pointsAreZero));
        m_numberOfPoints = 0;
        m_offsetToPoints = 0;
    }
}

const TGdbRouteContentLine &CGdbRouteTileContent::getLine(unsigned lineIndex) const
{
    if (m_offsetToLines && lineIndex < m_numberOfLines)
        return reinterpret_cast<const TGdbRouteContentLine *>(reinterpret_cast<const char *>(this) + m_offsetToLines)[lineIndex];
    GN_LIGHT_ASSERT(m_offsetToLines && lineIndex < m_numberOfLines, &traceGetLine, GnError, 121, s_isValidLine,
                    (s_invalidLineVariables));
    return s_invalidLine;
}

void CGdbRouteTileContent::setCurrentPoint(unsigned pointIndex)
{
    m_currentLine = 0xffff;
    for (unsigned i = 0; i < m_numberOfLines; i++) {
        if (CGdbRouteKnotKiller::getEnd(&getLine(i)) > pointIndex) {
            m_currentLine = i;
            return;
        }
    }
}

bool CGdbRouteTileContent::getPoint(unsigned pointIndex, int &outX, int &outY) const
{
    CGnTraceScope trace(&traceGetPoint);
    if (m_offsetToPoints && pointIndex < m_numberOfPoints) {
        const int *points = getPoints();
        outX = points[pointIndex * 2];
        outY = points[pointIndex * 2 + 1];
        return true;
    }
    if (!(m_offsetToPoints && pointIndex < m_numberOfPoints))
        GN_ASSERT(&traceGetPoint, GnError, 142, s_isValidPoint, (s_invalidPointVariables));
    outX = 0;
    outY = 0;
    return false;
}
