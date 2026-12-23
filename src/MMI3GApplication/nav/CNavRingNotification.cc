/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CNavRingNotificationC1Ev=0x08e46698 _ZN22CNavRingDispatcherListC1Ei=0x08e46678 _ZN14CNavRingIdListC1Ei=0x08072908 */
#include "CNavRingNotification.h"

int hbListCheck(int code, int line) __asm__("FUN_08084858");

CNavRingNotification::CNavRingNotification()
    : m_dispatchers(16), m_rings(16), m_isStarted(0)
{
    m_rings.setDefault(invalidRingId);
}

int CNavRingNotification::removeReader(const CNavOrderTypes &orders, CNavRingReader *reader, int ring)
{
    int result = 0;
    int index = m_rings.indexOf(ring);
    if (index >= 0) {
        CNavRingDispatcher *dispatcher = m_dispatchers[index];
        if (dispatcher)
            result = dispatcher->removeReader(orders, reader);
    }
    return result;
}

int CNavRingNotification::addReader(const CNavOrderTypes &orders, CNavRingReader *reader, int ring)
{
    int result = 0;
    int index = m_rings.indexOf(ring);
    if (index >= 0) {
        CNavRingDispatcher *dispatcher = m_dispatchers[index];
        if (dispatcher)
            result = dispatcher->addReader(orders, reader);
    }
    return result;
}

void CNavRingDispatcherList::set(int index, CNavRingDispatcher *dispatcher)
{
    if ((index >= 0 && index < m_count) ? (index >= 0 && index < m_count) : hbListCheck(0, 416))
        (*this)[index] = dispatcher;
}

void CNavRingNotification::setDispatcher(CNavRingDispatcher *dispatcher, int notification)
{
    int ring = navRingId(notification);
    if (ring) {
        if (dispatcher) {
            int index = m_rings.indexOf(ring);
            if (index < 0) {
                m_dispatchers.add(dispatcher);
                m_rings.append(ring);
            } else
                m_dispatchers.set(index, dispatcher);
        }
    }
}
