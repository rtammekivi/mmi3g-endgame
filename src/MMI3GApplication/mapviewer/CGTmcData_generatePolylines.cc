/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CGTmcEventCodeListC1Ev=0x0806244c _ZN18CGTmcEventCodeListD1Ev=0x080624a4 _ZN19CGTmcEventPointListC1Ev=0x08d12aa8 _ZN19CGTmcEventPointListD1Ev=0x08d12e04 _ZN13CGTmcRowRangeC1ERKS_=0x0923b4b4 _ZN13CGTmcRowRangeD1Ev=0x0808b128 */
#include "CGTmcData.h"
#include "CGTmcGeometry.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceGeneratePolylines __asm__("d_09d8ac8c");
extern const char tmcDataSource[] __asm__("s_09a137d0");
extern const char s_range[] __asm__("s_09a13a70");

void CGTmcData::generatePolylines(const CGTmcTile &tile, const CGTmcEvent &event, const CGTmcRowRangeTable &rows,
                                  int segment, CGTmcStreetPartList &parts) const
{
    CHBTrace trace(&traceGeneratePolylines);
    CGTmcShapePoint points[100];
    int isReversed = tile->m_geometry->hasFlag(segment, 3) != 0;
    for (unsigned direction = 0; direction < 2; direction++) {
        const CGTmcRowRangeList &ranges = rows.at(direction);
        for (int i = 0; i < ranges.count(); i++) {
            CGTmcRowRange range(ranges.at(i));
            trace.info(s_range, range.m_first, range.m_last, segment, parts.count());
            const CGTmcRowRange &current = range;
            unsigned short first = current.m_first;
            unsigned short count = current.m_last - first + 1;
            if (count < 2) {
                hbAssertFailed(1240, tmcDataSource);
            } else {
                parts.resize(parts.count() + 1, CGTmcStreetPart());
                parts.last().m_points.reserve(count);
                tile.getElement(segment, parts.last().m_element);
                parts.last().m_codes.reserve(event.m_codes.count());
                for (int j = 0; j < event.m_codes.count(); j++)
                    parts.last().m_codes.append(event.m_codes.at(j));
                for (unsigned short j = 0; j < count; j += 100) {
                    int rest = count - j;
                    if (rest > 100)
                        rest = 100;
                    unsigned short pointCount = tile.getPoints(segment, first + j, 0, rest, points);
                    for (unsigned short k = 0; k < pointCount; k++)
                        parts.last().m_points.append(CGTmcEventPoint(points[k].m_x, points[k].m_y));
                }
                if (parts.last().m_points.count() < 2)
                    hbAssertFailed(1262, tmcDataSource);
                parts.last().m_isOnRoute = event.m_isOnRoute;
                parts.last().m_direction = direction == 0 ? -1 : 1;
                parts.last().m_side = direction == 0 ? -1 : 1;
                parts.last().m_isBothDirections = event.m_isBothDirections;
                if (isReversed)
                    parts.last().m_side = -parts.last().m_side;
            }
        }
    }
}
