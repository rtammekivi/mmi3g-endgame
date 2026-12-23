/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

struct SXacGlobals {
    char m_0[23772];
    unsigned short m_views;
};

enum EViewType { VIEW_NONE, VIEW_DEFAULT, VIEW_SCOUT, VIEW_THREE, VIEW_FOUR, VIEW_FIVE, VIEW_COUNT };

SXacGlobals *xacGlobals() __asm__("FUN_0827d720");
int getViewType(int views) __asm__("FUN_08ead284");
const char *getViewName(int type) __asm__("FUN_08ead214");
int setProcessViews(int views) __asm__("FUN_08ead2d4");
int getProcessViews(unsigned short *views) __asm__("FUN_08ead35c");
int hasViews(int views, unsigned short wanted) __asm__("FUN_08ead3b0");
void countViewChange(unsigned int views) __asm__("FUN_08ead3fc");
int removeViews(unsigned int views, unsigned short *current) __asm__("FUN_08ead470");
void removeBlockViews(int views) __asm__("FUN_08eac52c");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void dropChecksum(SMemoryBlock *block) __asm__("FUN_08eae600");
void restoreChecksum(SMemoryBlock *block) __asm__("FUN_08eae668");
int addViews(unsigned int views, unsigned short *current) __asm__("FUN_08ead4b0");
int nextViewCounter(int views) __asm__("FUN_08ead4ec");

extern volatile int viewCounters[] __asm__("d_09d229c8");
extern unsigned short lastViews __asm__("d_09a5bde0");
extern int lastViewType __asm__("d_09a5bde4");
extern const CNavTraceChannel navWarning __asm__("d_09a5be48");
extern const CNavTraceChannel navError __asm__("d_09a5be58");

extern const char removeViewsLock[] __asm__("d_098867d0");

extern const char dbmViewGetTypeFromText[] __asm__("s_09886f20");
extern const char dbmSetProcViewText[] __asm__("s_09886f54");
extern const char dbmSetProcViewText2[] __asm__("s_09886f6c");
extern const char dbmSetProcViewSetText[] __asm__("s_09886f84");
extern const char dbmViewGetCheckCounterText[] __asm__("s_09886fe8");

int getViewType(int views)
{
    int type;
    if (views == 1) {
        type = VIEW_DEFAULT;
    } else if (views == 2) {
        type = VIEW_SCOUT;
    } else if (views == 4) {
        type = VIEW_THREE;
    } else if (views == 8) {
        type = VIEW_FOUR;
    } else if (views == 16) {
        type = VIEW_FIVE;
    } else {
        type = VIEW_NONE;
        navTrace(navWarning, dbmViewGetTypeFromText, views, type);
    }
    return type;
}

int setProcessViews(int views)
{
    int type = getViewType(views);
    if (type)
        navTrace(navInfo, dbmSetProcViewText, getViewName(type));
    else
        navTrace(navInfo, dbmSetProcViewText2, views);
    SXacGlobals *globals = xacGlobals();
    if (globals) {
        globals->m_views = views;
        return 0;
    }
    navTrace(navWarning, dbmSetProcViewSetText, 1, views);
    return -1;
}

int isXacBlockLoaded(unsigned short views)
{
    unsigned short current;
    getProcessViews(&current);
    return hasViews(current, views) != 0;
}

void countViewChange(unsigned int views)
{
    if (NAV_BIT(views, 0))
        viewCounters[VIEW_DEFAULT]++;
    if (NAV_BIT(views, 1))
        viewCounters[VIEW_SCOUT]++;
    if (NAV_BIT(views, 2))
        viewCounters[VIEW_THREE]++;
    if (NAV_BIT(views, 3))
        viewCounters[VIEW_FOUR]++;
    if (NAV_BIT(views, 4))
        viewCounters[VIEW_FIVE]++;
}

int addViews(unsigned int views, unsigned short *current)
{
    if (!current)
        return 0;
    unsigned int value = *current;
    unsigned int added = ~value & views;
    *current = value | views;
    if (added)
        countViewChange(added);
    return *current;
}

int nextViewCounter(int views)
{
    if (lastViews == views)
        return viewCounters[lastViewType];
    int type = getViewType(views);
    if ((unsigned int)(type - 1) <= VIEW_COUNT - 2) {
        lastViews = views;
        lastViewType = type;
        return viewCounters[type];
    }
    navTrace(navError, dbmViewGetCheckCounterText, views, type);
    return viewCounters[0]++;
}

int removeViews(unsigned int views, unsigned short *current)
{
    if (!current)
        return 0;
    unsigned int value = *current;
    unsigned int removed = views & value;
    if (removed)
        countViewChange(removed);
    *current = value & ~views;
    return *current;
}

void removeBlockViews(int views)
{
    unsigned short first = xacHeader->m_blockCount;
    for (unsigned short block = 0; block < xacHeader->m_blockCount; block++) {
        if (hasViews(views, xacBlocks[block].m_id)) {
            first = block;
            break;
        }
    }
    if (first < xacHeader->m_blockCount) {
        lockNdl(removeViewsLock);
        dropChecksum(&navDatabase->m_restart);
        for (unsigned short block = first; block < xacHeader->m_blockCount; block++) {
            if (hasViews(views, xacBlocks[block].m_id))
                removeViews(views, &xacBlocks[block].m_id);
        }
        restoreChecksum(&navDatabase->m_restart);
        unlockNdl(removeViewsLock, 448);
    }
}
