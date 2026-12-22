/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGrmNotifications.h"

extern const char s_newWayGetBegin[] __asm__("s_0941b6cc");
extern const char s_newWayGetEnd[] __asm__("s_0941b700");
extern const char s_destinationInfoSetBegin[] __asm__("s_0941b76c");
extern const char s_destinationInfoSetEnd[] __asm__("s_0941b7a8");
extern const char s_destinationInfoGetBegin[] __asm__("s_0941b7e4");
extern const char s_destinationInfoGetEnd[] __asm__("s_0941b820");

int CGrmNotifications::routeGuidanceNewWayGet(SGrmNewWay *way)
{
    int available = 0;
    int state = -1;
    traceNewWay(s_newWayGetBegin, -1);
    if (m_semaphore.enter()) {
        if (m_newWaySet) {
            *way = m_newWay;
            state = 0;
            m_newWaySet = available;
            available = 1;
        }
        m_semaphore.leave();
    }
    traceNewWay(s_newWayGetEnd, state);
    return available;
}

void CGrmNotifications::routeGuidanceDestinationInfoSet(const SGrmDestinationInfo *info)
{
    int state = -1;
    traceDestinationInfo(s_destinationInfoSetBegin, -1);
    if (!info) {
        state = 0;
    } else if (m_semaphore.enter()) {
        m_destinationInfo = *info;
        m_destinationInfoSet = 1;
        state = 1;
        m_semaphore.leave();
    }
    traceDestinationInfo(s_destinationInfoSetEnd, state);
}

int CGrmNotifications::routeGuidanceDestinationInfoGet(SGrmDestinationInfo *info)
{
    int state = -1;
    traceDestinationInfo(s_destinationInfoGetBegin, -1);
    if (!m_semaphore.enterFailed()) {
        if (m_destinationInfoSet) {
            *info = m_destinationInfo;
            m_destinationInfoSet = 0;
            state = 0;
        }
        m_semaphore.leave();
    }
    traceDestinationInfo(s_destinationInfoGetEnd, state);
    return state == 0;
}

void CGrmNotifications::requestUpdate()
{
    if (m_semaphore.enter()) {
        m_updateRequested = 1;
        m_semaphore.leave();
    }
}

int CGrmNotifications::fetchUpdate()
{
    int requested = 0;
    if (!m_semaphore.enterFailed()) {
        requested = m_updateRequested;
        m_updateRequested = 0;
        m_semaphore.leave();
    }
    return requested;
}

void CGrmNotifications::setSegments(int first, int last)
{
    if (m_semaphore.enter()) {
        if (first)
            m_firstSegment = first;
        if (last)
            m_lastSegment = last;
        m_semaphore.leave();
    }
}
