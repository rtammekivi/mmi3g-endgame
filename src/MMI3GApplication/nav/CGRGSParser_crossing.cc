/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
/* asmtree-syms: _ZN10CRGSSymbolC1Ev=0x080cf588 */
#include "CGRGSParser.h"

struct CRGSDirectionRange {
    enum { RANGE_COUNT = 7 };

    unsigned char m_first;
    unsigned char m_last;
};

extern const CRGSDirectionRange lastCrossingRange __asm__("d_093e2128");

static inline unsigned crossingBit(unsigned char direction, unsigned segmentCount)
{
    if (segmentCount != 8) {
        unsigned position = direction * segmentCount;
        unsigned segment = position >> 8;
        if (position >> 7 & 1) {
            ++segment;
            if (segment == segmentCount)
                segment = 0;
        }
        return 1 << segment;
    }
    unsigned bit = 0x80;
    const CRGSDirectionRange *range = &lastCrossingRange;
    for (int i = CRGSDirectionRange::RANGE_COUNT - 1; i >= 0; i--, range--) {
        if (direction >= range->m_first && direction <= range->m_last)
            return bit;
        bit >>= 1;
    }
    return 1;
}

int CGRGSParser::createCrossing(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol)
{
    if (!elements)
        return 0;
    if (index == 0) {
        unsigned char opposite = 0;
        if (elements[0].m_direction == 64)
            opposite = 192;
        else if (elements[0].m_direction == 192)
            opposite = 64;
        if (opposite) {
            for (short i = 1; i < count; i++) {
                if (isMainElement(&elements[i])) {
                    if (elements[i].m_kind == 25 && elements[i].m_direction == opposite) {
                        symbol.m_kind = 36;
                        symbol.m_segmentCount = 8;
                        symbol.m_mainDirection = crossingBit(opposite, symbol.m_segmentCount);
                        return i + 1;
                    }
                    break;
                }
            }
        }
    }
    short next = index + 1;
    symbol.m_kind = 13;
    symbol.m_segmentCount = m_crossingSegments[m_symbolIndex];
    symbol.m_mainDirection = crossingBit(elements[index].m_direction, symbol.m_segmentCount);
    symbol.m_sideRoads = 0;
    symbol.m_blockedRoads = 0;
    symbol.m_roadsBefore = 0;
    symbol.m_blockedRoadsBefore = 0;
    for (; next < count; next++) {
        if (isMainElement(&elements[next]))
            break;
        if (elements[next].m_kind == CRGSElement::SIDE_ROAD) {
            symbol.m_sideRoads |= crossingBit(elements[next].m_direction, symbol.m_segmentCount);
            if (elements[next].m_attributes >> 1 & 1)
                symbol.m_blockedRoads |= crossingBit(elements[next].m_direction, symbol.m_segmentCount);
        } else if (elements[next].m_kind != CRGSElement::SIDE_ROAD_END) {
            break;
        }
    }
    int end = next;
    unsigned leftBit = 1;
    unsigned rightBit = 0x80000000;
    index--;
    for (next = index; next >= 0; next--) {
        if (elements[next].m_kind == CRGSElement::SIDE_ROAD) {
            symbol.m_roadsBefore |= elements[next].m_direction < 128 ? leftBit : rightBit;
            if (elements[next].m_attributes >> 1 & 1)
                symbol.m_blockedRoadsBefore |= elements[next].m_direction < 128 ? leftBit : rightBit;
        }
        if (elements[next].m_kind == CRGSElement::COUNTRY_ROAD) {
            leftBit <<= 1;
            rightBit >>= 1;
        }
    }
    if (m_combinesCrossings) {
        if (end < count) {
            elements += end;
            count -= end;
            int i = 0;
            do {
                if (isMainElement(&elements[i]) && elements[i].m_kind == CRGSElement::COUNTRY_ROAD)
                    break;
                i++;
            } while (i < count);
            if (i < count && elements[i].m_kind == CRGSElement::COUNTRY_ROAD) {
                CRGSSymbol following;
                int length = createCrossing(elements, count, i, following);
                unsigned right = crossingBit(64, m_crossingSegments[m_symbolIndex]);
                unsigned left = crossingBit(192, m_crossingSegments[m_symbolIndex]);
                if ((symbol.m_mainDirection == left && following.m_mainDirection == left)
                    || (symbol.m_mainDirection == right && following.m_mainDirection == right)) {
                    symbol.m_kind = 38;
                    return end + length;
                } else if ((symbol.m_mainDirection == left && following.m_mainDirection == right)
                    || (symbol.m_mainDirection == right && following.m_mainDirection == left)) {
                    symbol.m_kind = 39;
                    return end + length;
                }
            }
        }
    }
    return end;
}
