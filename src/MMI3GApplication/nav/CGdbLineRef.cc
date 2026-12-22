/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGdbLineRefC1Ev=0x08cadd54 */
#include "../hb/CGHydraServer.h"
#include "CGdbLineRef.h"
#include "gdbCheck.h"

extern const CGTraceInfo lineReferenceInfo __asm__("d_0981e030");
extern const char unusedCondition[] __asm__("s_0981dcdc");
extern const char lineReferenceText[] __asm__("s_0981dce8");

void CGdbLineRef::clear()
{
    m_tile = -1;
    m_line = 0;
    m_from = -1;
    m_to = -1;
    m_state = 0;
    m_firstVector = 0;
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

void CGdbLineRef::reverse()
{
    state().reverse();
}
