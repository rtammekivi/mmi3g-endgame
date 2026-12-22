/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CGrmMostMsg.h"

int CGrmMostMsgRouteInfo::add(int route, int number)
{
    m_length = addEntry(route, number, m_length);
    if (m_length != 0)
        writeEntryCount(++m_count);
    if (m_length != 0)
        return 0;
    return -1;
}
