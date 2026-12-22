/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-guess-branch-probability */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGrmNotifications.h"

extern const char s_newWaySetBegin[] __asm__("s_0941b664");
extern const char s_newWaySetEnd[] __asm__("s_0941b698");

int CGrmNotifications::routeGuidanceNewWaySet(const SGrmNewWay *way)
{
    int state = -1;
    traceNewWay(s_newWaySetBegin, -1);
    if (!way) {
        state = 0;
    } else if (m_semaphore.enter()) {
        if (m_newWay.m_wayId != way->m_wayId) {
            if (m_newWaySet) {
                int newPriority = way->m_priority;
                int priority = m_newWay.m_priority;
                m_newWay = *way;
                if (priority >= newPriority) {
                    state = 1;
                } else {
                    m_newWay.m_priority = priority;
                    state = 2;
                }
            } else {
                m_newWay = *way;
                m_newWaySet = 1;
                state = 3;
            }
        }
        m_semaphore.leave();
    }
    traceNewWay(s_newWaySetEnd, state);
    return state > 0;
}
