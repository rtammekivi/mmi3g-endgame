/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "CNavTrace.h"

extern "C" void *memset(void *data, int value, unsigned int size);

extern const char s_emptyTrail[] __asm__("s_09424748");

struct CRouteWay {
    int m_values[6];
};

class CRouteWaySource {
public:
    const CRouteWay &getCurrent() __asm__("FUN_0822f96c");
    int next() __asm__("FUN_0822ed04");
    int previous() __asm__("FUN_0822ed40");
    int getIndex() __asm__("FUN_0822ed8e");
    int getCount() __asm__("FUN_0822ed9e");
    int isAtEnd(int way) __asm__("FUN_0822ed60");
};

class CRouteWayCursor {
public:
    void initIteration(CRouteWaySource *source, int way) __asm__("FUN_0822ef54");
    void advance(CRouteWaySource *source, int way) __asm__("FUN_0822ee88");

private:
    int m_values[2];
    int m_state;
    int m_values2[2];
    CRouteWay m_previous;
    CRouteWay m_current;
    CRouteWay m_next;
    int m_index;
    int m_offset;
    int m_isFinished;
    int m_isReverse;
};

void CRouteWayCursor::advance(CRouteWaySource *source, int way)
{
    if (m_isReverse) {
        m_offset = 0;
        m_previous = m_current;
        m_current = m_next;
        m_index--;
        m_next = source->getCurrent();
        source->previous();
        if (!m_index)
            m_isFinished = 1;
    } else {
        m_offset = 0;
        m_previous = m_current;
        m_current = m_next;
        m_index++;
        m_next = source->getCurrent();
        source->next();
        if (source->isAtEnd(way))
            m_isFinished = 1;
    }
}

void CRouteWayCursor::initIteration(CRouteWaySource *source, int way)
{
    memset(&m_previous, 0, sizeof(m_previous));
    if (!source->getCount()) {
        navTrace(wayErrorTrace, s_emptyTrail);
        m_state = 2;
        return;
    }
    if (m_isReverse) {
        if (source->isAtEnd(way))
            source->previous();
        m_current = source->getCurrent();
        m_index = source->getIndex();
        m_offset = 1;
        source->previous();
        if (!m_index) {
            m_next = m_current;
            m_isFinished = 1;
        } else {
            m_index--;
            m_next = source->getCurrent();
            source->previous();
            if (!m_index)
                m_isFinished = 1;
        }
    } else {
        m_current = source->getCurrent();
        m_index = 0;
        m_offset = 1;
        source->next();
        if (source->isAtEnd(way)) {
            m_next = m_current;
            m_isFinished = 1;
        } else {
            m_index++;
            m_next = source->getCurrent();
            source->next();
            if (source->isAtEnd(way))
                m_isFinished = 1;
        }
    }
}
