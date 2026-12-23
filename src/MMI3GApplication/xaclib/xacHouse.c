/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacHouse.h"

extern const char s_nextStale[] __asm__("s_09929b68");
extern const char s_nextChanged[] __asm__("s_09929b98");
extern char g_nextHouseMutex[] __asm__("d_09929de4");


int xacGetNextHouse(SXacHouse *house)
{
    if (!house) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 570);
        return -1;
    }
    xacLock(g_nextHouseMutex);
    if (house->m_mark != xacCheckMark()) {
        xacTrace(s_nextStale, house->m_name);
        goto failed;
    }
    if (xacRefreshHouse(house))
        goto failed;
    house->m_next = house->m_base + house->m_nextOffset;
    house->m_end = house->m_base + house->m_endOffset;
    if (xacParseHouse(house))
        goto failed;
    house->m_nextOffset = house->m_next - house->m_base;
    house->m_endOffset = house->m_end - house->m_base;
    if (house->m_mark != xacCheckMark()) {
        xacTrace(s_nextChanged, house->m_name);
        goto failed;
    }
    xacUnlock(g_nextHouseMutex, 603);
    return 0;
failed:
    xacUnlock(g_nextHouseMutex, 608);
    return -1;
}
