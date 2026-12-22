/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN11CGdbLineRefC1Ev=0x08cadd54 */
#include "CGdbConvRouteRefIterator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetOriginalCurrent __asm__("d_09824f10");
extern const CGnTraceContext traceSkip __asm__("d_09824f1c");
extern const CGnTraceContext traceGetPosition __asm__("d_09824f28");
extern const CGnTraceContext traceCalcPosition __asm__("d_09824f34");
extern const CGnTraceContext traceCalcCount __asm__("d_09824f40");
extern const char s_no[] __asm__("s_098248d8");
extern const char s_invalidElsePart[] __asm__("s_098248dc");
extern const char s_mSubPos0[] __asm__("s_09824934");
extern const char s_invalidPosition[] __asm__("s_09824944");
extern const char s_akt[] __asm__("s_098249a8");
extern const char s_canNotAccessSortedRoute[] __asm__("s_098249ac");
extern const char s_aktposAktposGetRawRoutePosMAktVerweis[] __asm__("s_09824a08");
extern const char s_canNotAccessRawRoutePosition[] __asm__("s_09824a50");
extern const char s_mCorrectedRawRouteCountCGdbLineRefRAWVECTORSTILL[] __asm__("s_09824a74");
extern const char s_invalidRawRouteCount[] __asm__("s_09824ab4");

int isSameLine(const CGdbLineRef &first, const CGdbLineRef &second) __asm__("FUN_08cbf524");

int isSameLine(const CGdbLineRef &first, const CGdbLineRef &second)
{
    return first.m_tileId == second.m_tileId && first.m_elementIndex == second.m_elementIndex &&
           first.isGdbLineReference() && second.isGdbLineReference();
}

void CGdbConvRouteRefIterator::setRoute(const CGdbConvRoutePointer &route, int rawVectorAmount)
{
    m_route = route;
    m_rawVectorAmount = rawVectorAmount;
    reset();
    m_pos = route.isValid() ? ((CGdbConvRoute *)route.m_object)->getTotalNumberOfReferences() : 0;
}

CGdbLineRef *CGdbConvRouteRefIterator::getOriginalCurrent() const
{
    if (m_route.isValid() && m_pos >= 0 && m_pos < getRoute()->getTotalNumberOfReferences())
        return getRoute()->getWritableSorted(m_pos);
    GN_LIGHT_ASSERT(0, &traceGetOriginalCurrent, GnError, 87, s_no, (s_invalidElsePart));
    return 0;
}

int CGdbConvRouteRefIterator::moveToRest()
{
    int end = 0;
    if (m_route.isValid())
        end = getRoute()->getEndRawPos();
    if (end < m_rawVectorAmount) {
        m_pos = 0;
        m_subPos = 0;
        m_correctedRawRouteCount = m_rawVectorAmount;
        clear();
        setRawRouteReference(end, InvalidTileId, 0);
        setRawRouteRange(end, m_rawVectorAmount - end);
        m_flags |= FlagUnknownCount;
        return 1;
    }
    return 0;
}

void CGdbConvRouteRefIterator::skipAllRawVectorsBeforePos(int rawPos)
{
    if (isRawRouteReference() && m_rawRoutePos + m_subPos < rawPos) {
        m_subPos = rawPos - m_rawRoutePos - 1;
        if (m_subPos > m_correctedRawRouteCount)
            m_subPos = m_correctedRawRouteCount;
        GN_LIGHT_ASSERT(m_subPos >= 0, &traceSkip, GnError, 494, s_mSubPos0, (s_invalidPosition));
    }
}

int CGdbConvRouteRefIterator::getCurrentUnsortedPosition() const
{
    int position = m_pos;
    if (position == getRoute()->getTotalNumberOfReferences()) {
        if (position > 0)
            position--;
        else
            return -1;
    }
    const CGdbLineRef *current = getRoute()->getSorted(position);
    if (current)
        return getRoute()->getUnsortedPosition(current);
    GN_LIGHT_ASSERT(0, &traceGetPosition, GnError, 589, s_akt, (s_canNotAccessSortedRoute));
    return -1;
}

int CGdbConvRouteRefIterator::getNextPosition() const
{
    if (isRawRouteReference())
        return m_rawRoutePos + m_subPos + 1;
    return getNextRawRoutePos();
}

void CGdbConvRouteRefIterator::calcCorrectRawRouteCount()
{
    m_correctedRawRouteCount = (unsigned short)m_rawRouteCount;
    if (isRawRouteCountUnknown() && isRawRouteReference() && m_tileId == InvalidTileId &&
        *(volatile int *)&m_correctedRawRouteCount == RawVectorsTillNext) {
        const CGdbLineRef *current = getRoute()->getWritableSorted(m_pos);
        GN_LIGHT_ASSERT(current && current->getRawRoutePos() == getRawRoutePos(), &traceCalcPosition, GnError, 1167, s_aktposAktposGetRawRoutePosMAktVerweis, (s_canNotAccessRawRoutePosition));
        if (current) {
            const CGdbLineRef *next = getRoute()->getUnsortedSuccessor(current);
            if (next) {
                m_correctedRawRouteCount = next->getRawRoutePos() - getRawRoutePos();
                GN_LIGHT_ASSERT(m_correctedRawRouteCount >= RawVectorsTillNext, &traceCalcCount, GnError, 1175, s_mCorrectedRawRouteCountCGdbLineRefRAWVECTORSTILL, (s_invalidRawRouteCount));
            }
        }
    }
}

int CGdbConvRouteRefIterator::moveToNext(int tileId)
{
    if (!m_route.isValid())
        return 0;
    if (isRawRouteReference() && m_subPos + 1 < m_correctedRawRouteCount &&
        m_subPos + 1 < m_rawVectorAmount - m_rawRoutePos) {
        m_subPos++;
        return 1;
    }
    if (m_pos + 1 >= getRoute()->getTotalNumberOfReferences())
        return 0;
    m_subPos = 0;
    const CGdbLineRef *next = getRoute()->getSorted(m_pos + 1);
    if (next->getTileId() != tileId)
        return 0;
    m_pos++;
    CGdbLineRef::operator=(*next);
    calcCorrectRawRouteCount();
    return 1;
}

int CGdbConvRouteRefIterator::findFirst(int tileId)
{
    if (!m_route.isValid())
        return 0;
    CGdbLineRef reference;
    reference.setGdbLineReference(tileId, 0, 0, -1);
    find(reference);
    return m_pos < getRoute()->getTotalNumberOfReferences() && m_tileId == tileId;
}
