/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
/* asmtree-syms: _ZN11CGRGSParser12createSymbolEPK11CRGSElementiR10CRGSSymbol=0x080cf77c _ZN10CRGSSymbolC1Ev=0x080cf588 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGRGSParser.h"
#include "CHBTrace.h"

extern const CHBTraceInfo createSymbolTrace __asm__("d_09a6c72c");
extern const char s_file[] __asm__("s_093e1f28");
extern const char s_unknownSymbol[] __asm__("s_093e1f5c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

static inline unsigned directionBit(unsigned char direction, unsigned segmentCount)
{
    unsigned position = direction * segmentCount;
    unsigned segment = position >> 8;
    if (position >> 7 & 1) {
        ++segment;
        if (segment == segmentCount)
            segment = 0;
    }
    return 1 << segment;
}

static inline unsigned turnBit(unsigned char direction)
{
    if (direction == 0)
        return 1;
    return direction > 128 ? 128 : 2;
}

int CGRGSParser::createSymbol(const CRGSElement *elements, int count, CRGSSymbol &symbol)
{
    CHBTrace trace(&createSymbolTrace);
    if (!elements)
        return 0;
    symbol.m_sideRoads = 0;
    symbol.m_blockedRoads = 0;
    symbol.m_roadsBefore = 0;
    symbol.m_blockedRoadsBefore = 0;
    symbol.m_entryDirection = 1;
    symbol.m_mainDirection = 1;
    symbol.m_kind = 0;
    if (count <= 0)
        hbAssertFailed(290, s_file);
    short index = 0;
    unsigned kind = 0;
    symbol.m_exitNumber = 0;
    for (; index < count; index++) {
        if (isMainElement(&elements[index])) {
            kind = elements[index].m_kind;
            symbol.m_exitNumber = elements[index].m_attributes >> 3 & 1;
            break;
        }
    }
    switch (kind) {
    case 0:
        symbol.m_kind = 0;
        return index + 1;
    case 1:
        symbol.m_kind = 1;
        symbol.m_mainDirection = 1;
        return index + 1;
    case 2:
        symbol.m_kind = 2;
        symbol.m_segmentCount = m_arrowSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 3:
        symbol.m_kind = 3;
        if (m_184 && (elements[index].m_attributes >> 4 & 1))
            symbol.m_kind = 42;
        symbol.m_segmentCount = 16;
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 4:
        symbol.m_kind = 4;
        symbol.m_segmentCount = m_arrowSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 5:
        symbol.m_kind = 5;
        symbol.m_segmentCount = m_arrowSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 6:
        symbol.m_kind = 6;
        symbol.m_segmentCount = m_arrowSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 7:
        symbol.m_kind = 7;
        symbol.m_segmentCount = m_arrowSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 8:
        symbol.m_kind = 8;
        symbol.m_segmentCount = m_arrowSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 9:
        symbol.m_kind = 9;
        symbol.m_segmentCount = m_arrowSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 10:
        symbol.m_kind = 10;
        symbol.m_mainDirection = 1;
        return index + 1;
    case 13:
    case 14:
        return createCrossing(elements, count, index, symbol);
    case 19:
        symbol.m_kind = 19;
        symbol.m_segmentCount = m_uTurnSegments[m_symbolIndex];
        symbol.m_mainDirection = turnBit(elements[index].m_direction);
        return index + 1;
    case 20:
        symbol.m_kind = 20;
        symbol.m_segmentCount = m_uTurnSegments[m_symbolIndex];
        symbol.m_mainDirection = turnBit(elements[index].m_direction);
        return index + 1;
    case 28:
        symbol.m_kind = 30;
        symbol.m_segmentCount = m_crossingSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        symbol.m_sideRoads = 0;
        symbol.m_blockedRoads = 0;
        symbol.m_roadsBefore = 0;
        symbol.m_blockedRoadsBefore = 0;
        return index + 1;
    case 11:
        symbol.m_kind = 11;
        symbol.m_segmentCount = m_turnSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 12:
        symbol.m_kind = 12;
        symbol.m_segmentCount = m_mergeSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 16:
        return createFork(elements, count, index, symbol, 0);
    case 15:
    case 32:
    case 33:
        return createFork(elements, count, index, symbol, 1);
    case 18:
        return createExit(elements, count, index, symbol, 0);
    case 17:
        return createExit(elements, count, index, symbol, 1);
    case 22:
        return createRoundaboutExit(elements, count, index, symbol, 0);
    case 21:
        return createRoundaboutExit(elements, count, index, symbol, 1);
    case 25:
        symbol.m_kind = 25;
        symbol.m_segmentCount = 8;
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        index++;
        if (m_combinesTurns && index < count) {
            CRGSSymbol next;
            unsigned segmentCount = m_crossingSegments[m_symbolIndex];
            m_crossingSegments[m_symbolIndex] = 8;
            int nextCount = createSymbol(&elements[index], count - index, next);
            m_crossingSegments[m_symbolIndex] = segmentCount;
            if (next.m_kind == 13) {
                unsigned mainMask = next.m_mainDirection & 15 ? 15 : 0xf0;
                unsigned beforeMask = next.m_mainDirection & 15 ? 15 : 0xf0000000;
                if (next.m_mainDirection & mainMask) {
                    symbol.m_kind = 37;
                    if (next.m_roadsBefore & beforeMask)
                        symbol.m_sideRoads = mainMask == 15 ? 4 : 64;
                    return index + nextCount;
                }
            }
        }
        return index;
    case 31:
        symbol.m_kind = 27;
        symbol.m_segmentCount = 8;
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 24:
        return createRoundabout(elements, count, index, symbol, 0);
    case 23:
        return createRoundabout(elements, count, index, symbol, 1);
    case 27:
        return createRoundaboutEntry(elements, count, index, symbol, 0);
    case 26:
        return createRoundaboutEntry(elements, count, index, symbol, 1);
    case 29:
        symbol.m_kind = 26;
        symbol.m_segmentCount = m_roundaboutSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    case 30:
        symbol.m_kind = 31;
        symbol.m_segmentCount = m_circleSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        return index + 1;
    default:
        trace.info(s_unknownSymbol, kind);
        return index;
    }
}
