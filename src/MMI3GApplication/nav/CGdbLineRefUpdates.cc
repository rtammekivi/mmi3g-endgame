/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGdbLineRefC1Ev=0x08cadd54 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbLineRefUpdates.h"
#include "gdbCheck.h"

extern const CGTraceInfo lineReferenceInfo __asm__("d_0981e030");
extern const CGTraceInfo rawReferenceInfo __asm__("d_0981e03c");
extern const CGTraceInfo endOfLineInfo __asm__("d_0981e054");
extern const CGTraceInfo compareInfo __asm__("d_0981e060");
extern const char bothCondition[] __asm__("s_0981df7c");
extern const char compareText[] __asm__("s_0981df84");
extern const char lineCondition[] __asm__("s_0981df20");
extern const char endOfLineText[] __asm__("s_0981df38");
extern const char unusedCondition[] __asm__("s_0981dcdc");
extern const char lineReferenceText[] __asm__("s_0981dce8");

void CGdbLineRef::clear()
{
    m_tile = -1;
    m_line = 0;
    m_from = -1;
    m_to = -1;
    m_state = 0;
    m_rawVector = 0;
    m_vectorCount = 0;
}

CGdbLineRef::CGdbLineRef()
{
    clear();
}

void CGdbLineRef::setGdbLineReference(int tile, short line, short from, short to)
{
    m_tile = tile;
    m_line = line;
    m_from = from;
    m_to = to;
    GDB_CHECK(!m_state, &lineReferenceInfo, 54, unusedCondition, (lineReferenceText));
    m_state &= DIRECTION_BITS;
    if (to == -1)
        m_state |= WHOLE_LINE;
}

void CGdbLineRef::setRawRouteReference(short vector, int tile, int isExact)
{
    m_line = vector;
    m_rawVector = vector;
    m_vectorCount = 1;
    m_from = 0;
    m_to = 1;
    m_tile = tile;
    GDB_CHECK(!m_state, &rawReferenceInfo, 74, unusedCondition, (lineReferenceText));
    m_state |= RAW_ROUTE;
    if (!isExact)
        m_state &= 255 - EXACT;
}

void CGdbLineRef::setToEndOfLine(int isAtEnd)
{
    GDB_CHECK(isGdbLineReference(), &endOfLineInfo, 200, lineCondition, (endOfLineText));
    if (isAtEnd)
        m_state |= WHOLE_LINE;
    else
        m_state &= 255 - WHOLE_LINE;
}

int CGdbLineRef::compare(const CGdbLineRef *first, const CGdbLineRef *second)
{
    int isMissing = !first | !second;
    if (isMissing) {
        GDB_CHECK(0, &compareInfo, 216, bothCondition, (compareText));
        return 0;
    }
    if (first->m_tile != second->m_tile)
        return first->m_tile - second->m_tile;
    if (first->m_rawVector != second->m_rawVector)
        return first->m_rawVector - second->m_rawVector;
    if (first->m_vectorCount != second->m_vectorCount)
        return first->m_vectorCount - second->m_vectorCount;
    return 0;
}

void CGdbLineRef::reverse()
{
    state().reverse();
}
