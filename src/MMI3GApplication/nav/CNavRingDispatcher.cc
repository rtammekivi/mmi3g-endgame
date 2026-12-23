/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CNavRingNotification.h"

void CNavRingDispatcher::onTimer(const SNavTimerEvent &event)
{
    if (timerOwns(event.m_timer, &m_timer)) {
        onNotification();
        dispatch();
    }
}

int CNavRingDispatcher::removeReader(const CNavOrderTypes &orders, CNavRingReader *reader)
{
    int result = 0;
    int last = orders.count();
    int size = m_orders.count();
    if (size == 0)
        m_readers.resize(0, 0);
    else if (last == 0) {
        for (int i = size - 1; i >= 0; i--) {
            if (reader == m_readers[i]) {
                result = 1;
                m_orders.remove(i, i);
                m_readers.remove(i, i);
            }
        }
    } else {
        bool isUnknown = false;
        for (int i = last - 1; i >= 0 && !isUnknown; i--) {
            bool isFound = false;
            int order = orders[i];
            isUnknown = true;
            for (int j = m_orders.count() - 1; !isFound && j >= 0; j--) {
                if (reader == m_readers[j]) {
                    isUnknown = false;
                    if (order == m_orders.at(j)) {
                        isFound = true;
                        result = 1;
                        m_orders.remove(j, j);
                        m_readers.remove(j, j);
                    }
                }
            }
        }
    }
    return result;
}

int CNavRingDispatcher::addReader(const CNavOrderTypes &orders, CNavRingReader *reader)
{
    int result = 0;
    int count = orders.count();
    if (m_orders.count() == 0) {
        m_orders = orders;
        for (int i = 0; i < count; i++)
            m_readers.add(reader);
    } else {
        bool isKnown = false;
        for (int i = 0; i < count && !isKnown; i++) {
            bool isFound = false;
            int order = orders[i];
            int size = m_orders.count();
            for (int j = 0; !isFound && j < size; j++) {
                if (reader == m_readers[j]) {
                    if (i == 0)
                        isKnown = true;
                    if (order == m_orders.at(j))
                        isFound = true;
                }
            }
            if (!isFound && isKnown) {
                m_orders.append(order);
                m_readers.add(reader);
                result = 1;
            }
        }
        if (!isKnown) {
            for (int i = 0; i < count; i++) {
                m_orders.append(orders[i]);
                m_readers.add(reader);
                result = 1;
            }
        }
    }
    return result;
}
