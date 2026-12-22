/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
/* asmtree-syms: _ZN7CHBListI10CRGSSymbolEC1Ev=0x080cf5f0 _ZN11CGRGSParserC1Ev=0x080d0e08 _ZN11CRGSElementC1Ev=0x0833f99c _ZN11CGRGSParserD1Ev=0x080d0db4 _ZN11CGRGSParserD0Ev=0x080d0d58 _ZTV11CGRGSParser=0x093e1ee4 _ZN10CRGSSymbolC1Ev=0x080cf588 _ZN11CRGSElementD1Ev=0x0833fa22 _ZN7CHBListI10CRGSSymbolED1Ev=0x080d0d30 _ZdlPv=0x0807e414 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI10CRGSSymbolE6resizeEiRKS0_=0x080d1018 _ZN7CHBListI10CRGSSymbolE6insertEiiPKS0_=0x080d109c _ZN7CHBListI10CRGSSymbolE7reserveEi=0x080d0f78 _ZN7CHBListI10CRGSSymbolEixEi=0x080d0ec4 _Z10hbListCopyI10CRGSSymbolEvPT_PKS1_i=0x080d0efc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGRGSParser.h"
#include "CHBTrace.h"

extern const CHBTraceInfo createSymbolsTrace __asm__("d_09a6c720");
extern const char s_file[] __asm__("s_093e1f28");
extern const char s_symbolCount[] __asm__("s_093e2070");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <> CRGSSymbol &CHBList<CRGSSymbol>::operator[](int i);
template <> void CHBList<CRGSSymbol>::reserve(int n);
template <> CHBList<CRGSSymbol>::CHBList();
template <> CHBList<CRGSSymbol>::~CHBList();

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    bool isMissing = dst == 0 || src == 0;
    if (isMissing || n < 0) {
        hbAssertFailed(51, s_file);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy(CRGSSymbol *dst, const CRGSSymbol *src, int n);
template void CHBList<CRGSSymbol>::resize(int n, const CRGSSymbol &fill);
template void CHBList<CRGSSymbol>::insert(int index, int n, const CRGSSymbol *values);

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

CGRGSParser::CGRGSParser()
    : m_symbolCount(0), m_combinesTurns(0), m_combinesCrossings(0), m_showsAllRoads(0), m_rotatesEntry(1), m_184(0),
      m_usesLaneForks(0), m_maneuverId(0), m_symbolIndex(0)
{
    m_turnSegments[0] = m_turnSegments[1] = m_turnSegments[2] = 16;
    m_roundaboutSegments[0] = m_roundaboutSegments[1] = m_roundaboutSegments[2] = 16;
    m_crossingSegments[0] = m_crossingSegments[1] = m_crossingSegments[2] = 8;
    m_arrowSegments[0] = m_arrowSegments[1] = m_arrowSegments[2] = 16;
    m_mergeSegments[0] = m_mergeSegments[1] = m_mergeSegments[2] = 16;
    m_exitSegments[0] = m_exitSegments[1] = m_exitSegments[2] = 16;
    m_forkSegments[0] = m_forkSegments[1] = m_forkSegments[2] = 16;
    m_uTurnSegments[0] = m_uTurnSegments[1] = m_uTurnSegments[2] = 8;
    m_circleSegments[0] = m_circleSegments[1] = m_circleSegments[2] = 16;
    m_elementCount = 0;
}

CGRGSParser::~CGRGSParser()
{
}

int CGRGSParser::createRoundaboutExit(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight)
{
    if (elements) {
        symbol.m_kind = isRight ? 21 : 22;
        symbol.m_segmentCount = m_roundaboutSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        symbol.m_entryDirection = directionBit(128, symbol.m_segmentCount);
        return addRoundaboutRoads(elements, count, index, symbol, elements[index].m_direction, 128, isRight);
    }
    return 0;
}

int CGRGSParser::createRoundaboutEntry(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight)
{
    int next = 0;
    if (elements) {
        symbol.m_kind = isRight ? 28 : 29;
        symbol.m_segmentCount = m_roundaboutSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
        symbol.m_sideRoads = 0;
        symbol.m_blockedRoads = 0;
        symbol.m_roadsBefore = 0;
        symbol.m_blockedRoadsBefore = 0;
        symbol.m_entryDirection = directionBit(128, symbol.m_segmentCount);
        next = addRoundaboutRoads(elements, count, index, symbol, elements[index].m_direction, 0, isRight);
    }
    return next;
}

int CGRGSParser::createExit(const CRGSElement *elements, int, int index, CRGSSymbol &symbol, int isRight)
{
    int next = index + 1;
    if (elements) {
        unsigned char roadCount = 0;
        symbol.m_kind = isRight ? 17 : 18;
        unsigned bit = isRight ? 0x80000000 : 1;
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
        symbol.m_segmentCount = m_exitSegments[m_symbolIndex];
        symbol.m_mainDirection = directionBit(isRight ? 192 : 64, symbol.m_segmentCount);
    }
    return next;
}

int CGRGSParser::createRoundabout(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight)
{
    if (!elements)
        return 0;
    symbol.m_kind = isRight ? 23 : 24;
    symbol.m_segmentCount = m_circleSegments[m_symbolIndex];
    symbol.m_mainDirection = directionBit(elements[index].m_direction, symbol.m_segmentCount);
    symbol.m_sideRoads = 0;
    symbol.m_blockedRoads = 0;
    symbol.m_roadsBefore = 0;
    symbol.m_blockedRoadsBefore = 0;
    index++;
    symbol.m_entryDirection = directionBit(index < count ? elements[index].m_direction : 128, symbol.m_segmentCount);
    for (index++; index < count; index++) {
        if (isMainElement(&elements[index]))
            break;
        symbol.m_sideRoads |= directionBit(elements[index].m_direction, symbol.m_segmentCount);
    }
    if (m_rotatesEntry && (symbol.m_kind == 23 || symbol.m_kind == 24) && symbol.m_entryDirection == 0x400) {
        symbol.m_mainDirection = symbol.m_mainDirection >> 12 | (symbol.m_mainDirection & 0xfff) << 4;
        symbol.m_sideRoads = symbol.m_sideRoads >> 12 | (symbol.m_sideRoads & 0xfff) << 4;
    }
    return index;
}

void CGRGSParser::createSymbols(unsigned count)
{
    CHBTrace trace(&createSymbolsTrace);
    m_symbols.resize(0, CRGSSymbol());
    m_symbolCount = 0;
    for (unsigned i = 0; i < count; i++) {
        CRGSSymbol symbol;
        symbol.m_kind = 0;
        m_symbols.insert(m_symbols.count(), 1, &symbol);
    }
    if (m_elementCount) {
        unsigned start = 0;
        unsigned index = 0;
        do {
            unsigned end;
            int length;
            if (start == 0 && m_elementCount > 1 && m_elements.m_items[0].m_kind == 11 && m_elements.m_items[1].m_kind != 0) {
                end = 1;
                length = 1;
            } else {
                end = start;
                do {
                    if (m_elements.m_items[end].m_kind == 0)
                        break;
                    end++;
                } while (end < m_elementCount);
                length = end - start;
                if (end < m_elementCount) {
                    if (index == 0 && end == 0) {
                        m_elementCount = 1;
                        length = 1;
                    }
                    end++;
                }
                m_symbolIndex = index;
            }
            CRGSSymbol &symbol = m_symbols[index++];
            createSymbol(&m_elements.m_items[start], length, symbol);
            start = end;
        } while (start < m_elementCount && index < (unsigned)m_symbols.count());
        m_symbols[0].m_maneuverId = m_maneuverId;
        m_symbolCount = index;
        trace.info(s_symbolCount, index);
    }
}
