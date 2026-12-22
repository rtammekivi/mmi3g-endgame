/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "CNavTrace.h"
#include "CWayIterator.h"

extern "C" void *memset(void *data, int value, unsigned int size);

extern const char s_emptyTrail[] __asm__("s_09424670");

struct CTrailPosition {
    int m_values[7];
};

const CTrailPosition &getPosition(const CWayIterator &iterator) __asm__("FUN_0822a34c");
void moveNext(CWayIterator &iterator) __asm__("FUN_0822e7fc");

class CMRDCalcTrail {
public:
    void initIteration(CWayIterator &iterator, const CWayIterator &end) __asm__("FUN_0822e9bc");

private:
    int m_values[2];
    int m_state;
    int m_maneuver;
    int m_target;
    CTrailPosition m_previous;
    CTrailPosition m_current;
    CTrailPosition m_next;
    int m_index;
    int m_isFirst;
    int m_isLast;
};

void CMRDCalcTrail::initIteration(CWayIterator &iterator, const CWayIterator &end)
{
    memset(&m_previous, 0, sizeof(m_previous));
    if (iterator == end) {
        navTrace(wayErrorTrace, s_emptyTrail);
        m_state = 2;
        return;
    }
    m_current = getPosition(iterator);
    m_index = 0;
    m_isFirst = 1;
    moveNext(iterator);
    if (iterator == end) {
        m_next = m_current;
        m_isLast = 1;
    } else {
        m_index++;
        m_next = getPosition(iterator);
        moveNext(iterator);
        if (iterator == end)
            m_isLast = 1;
    }
}
