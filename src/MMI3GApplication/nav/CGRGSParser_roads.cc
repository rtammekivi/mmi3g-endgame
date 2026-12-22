/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
#include "CGRGSParser.h"

extern const unsigned forkEndKinds[] __asm__("d_093e212c");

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

static inline unsigned lowSegments(unsigned count)
{
    return 0xffffffff >> (32 - count);
}

int CGRGSParser::createFork(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight)
{
    int next = index + 1;
    if (!elements)
        return next;
    unsigned char roadCount = 0;
    unsigned bit = isRight ? 0x80000000 : 1;
    symbol.m_kind = isRight ? 15 : 16;
    symbol.m_segmentCount = m_forkSegments[m_symbolIndex];
    symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
    for (unsigned short i = next; i < count; i++) {
        if (isMainElement(&elements[i])) {
            if (elements[i].m_kind == forkEndKinds[isRight ? 1 : 0]) {
                if (elements[i].m_direction == 0) {
                    next = i + 1;
                    if (m_usesLaneForks)
                        symbol.m_kind = isRight ? 40 : 41;
                    else
                        symbol.m_kind = isRight ? 15 : 16;
                    int j = i - 1;
                    unsigned sideBit = isRight ? 0x80000000 : 1;
                    for (; j >= 0 && elements[j].m_kind == CRGSElement::SIDE_ROAD; j--) {
                        if (isRight ? elements[j].m_direction >= 128 : elements[j].m_direction < 128) {
                            symbol.m_sideRoads |= sideBit;
                            if (isRight)
                                sideBit >>= 1;
                            else
                                sideBit <<= 1;
                        }
                    }
                } else {
                    next = i + 1;
                    symbol.m_kind = isRight ? 34 : 35;
                    for (i--; i != index; i--) {
                        if (elements[i].m_kind == CRGSElement::SIDE_ROAD) {
                            symbol.m_roadsBefore |= bit;
                            roadCount++;
                            if (roadCount < 2) {
                                if (isRight)
                                    bit >>= 1;
                                else
                                    bit <<= 1;
                            }
                        }
                    }
                    bit = isRight ? 0x20000000 : 4;
                }
            }
            break;
        }
    }
    roadCount = 0;
    for (index--; index >= 0; index--) {
        if (elements[index].m_kind == CRGSElement::SIDE_ROAD) {
            symbol.m_roadsBefore |= bit;
            roadCount++;
            if (roadCount < 2) {
                if (isRight)
                    bit >>= 1;
                else
                    bit <<= 1;
            }
        }
    }
    return next;
}

int CGRGSParser::addRoundaboutRoads(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, unsigned char direction, unsigned char entry, int isRight)
{
    if (!elements)
        return 0;
    unsigned used = 0;
    unsigned blocked = 0;
    unsigned segmentCount = symbol.m_segmentCount;
    unsigned all = lowSegments(segmentCount);
    unsigned entryBit = symbol.m_entryDirection;
    unsigned mainBit = symbol.m_mainDirection;
    unsigned free = ~(entryBit | mainBit) & all;
    unsigned inner;
    if (isRight) {
        if (mainBit <= entryBit) {
            inner = free;
            for (unsigned bit = entryBit; bit != mainBit; bit >>= 1)
                inner &= ~bit;
        } else {
            inner = ~lowSegments(segmentCount / 2) & free;
            for (unsigned bit = 1 << (segmentCount - 1); bit != mainBit; bit >>= 1)
                inner &= ~bit;
        }
    } else {
        if (mainBit <= entryBit) {
            if (mainBit == entryBit) {
                inner = 0xffffffff;
            } else {
                inner = lowSegments(segmentCount - segmentCount / 2) & free;
                for (unsigned bit = 1; bit != mainBit; bit <<= 1)
                    inner &= ~bit;
            }
        } else {
            inner = free;
            for (unsigned bit = entryBit; bit != mainBit; bit <<= 1)
                inner &= ~bit;
        }
    }
    unsigned outer = ~inner & free;
    for (index++; index < count; index++) {
        int isRounded = 0;
        if (elements[index].m_kind == CRGSElement::SIDE_ROAD) {
            if (isMainElement(&elements[index]))
                break;
            unsigned position = elements[index].m_direction * symbol.m_segmentCount;
            unsigned segment = position >> 8;
            if (position >> 7 & 1) {
                ++segment;
                isRounded = 1;
                if (segment == symbol.m_segmentCount)
                    segment = 0;
            }
            unsigned bit = 1 << segment;
            unsigned found = bit;
            if ((bit & used) || !(bit & (inner | outer))) {
                unsigned ring = inner;
                if (isRight) {
                    if (symbol.m_mainDirection <= symbol.m_entryDirection) {
                        if (elements[index].m_direction > direction && elements[index].m_direction < entry)
                            ring = outer;
                    } else {
                        if (elements[index].m_direction > direction || elements[index].m_direction < entry)
                            ring = outer;
                    }
                } else {
                    if (symbol.m_mainDirection <= symbol.m_entryDirection) {
                        if (elements[index].m_direction < direction || elements[index].m_direction > entry)
                            ring = outer;
                    } else {
                        if (elements[index].m_direction > entry && elements[index].m_direction < direction)
                            ring = outer;
                    }
                }
                unsigned down = bit;
                unsigned up = bit;
                do {
                    if (isRounded) {
                        down >>= 1;
                        if (!(down & all))
                            down = 1 << (symbol.m_segmentCount - 1);
                        down &= ring;
                        if (down && !(down & used)) {
                            found = down;
                            break;
                        }
                        if (up)
                            isRounded = 0;
                    } else {
                        up <<= 1;
                        if (!(up & all))
                            up = 1;
                        up &= ring;
                        if (up && !(up & used)) {
                            found = up;
                            break;
                        }
                        if (down)
                            isRounded = 1;
                    }
                } while (down | up);
            }
            used |= found;
            if (elements[index].m_attributes >> 1 & 1)
                blocked |= found;
        }
    }
    if (!m_showsAllRoads) {
        used &= inner;
        blocked &= inner;
    }
    symbol.m_sideRoads |= used;
    symbol.m_blockedRoads |= blocked;
    return index;
}
