/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBCentralResourceManager.h"

int hbListCheck(int code, int line) __asm__("FUN_08084858");

void CRPMEventList::setAt(int index, CRPMEvent *event)
{
    if ((index >= 0 && index < m_count) ? (index >= 0 && index < m_count) : hbListCheck(0, 416))
        at(index) = event;
}

void CRPMEventQueue::siftDown()
{
    int child = 0;
    CRPMEvent *event = 0;
    int hole = 1;
    if (!m_events.isEmpty()) {
        event = m_events.at(1);
        while (hole <= (int)((unsigned)m_count / 2)) {
            child = hole + hole;
            if (child < m_count) {
                if (m_compare(m_events.get(child + 1), m_events.get(child)) == 1)
                    child = child + 1;
            }
            if (m_compare(event, m_events.get(child)) == 1)
                break;
            if (hole != child)
                m_events.setAt(hole, m_events.at(child));
            hole = child;
        }
        m_events.setAt(hole, event);
    }
}

void CRPMEventQueue::removeFirst()
{
    if (m_count) {
        if ((unsigned)m_count > 1)
            m_events.setAt(1, m_events.at(m_count));
        m_events.removeLast();
        if (--m_count)
            siftDown();
    }
}

void CRPMEventQueue::siftUp()
{
    CRPMEvent *event = 0;
    int hole = m_count;
    if (hole > 0) {
        event = m_events.at(hole);
        while (m_compare(event, m_events.get(hole / 2)) == 1) {
            m_events.setAt(hole, m_events.at(hole / 2));
            hole = hole / 2;
        }
        m_events.setAt(hole, event);
    }
}
