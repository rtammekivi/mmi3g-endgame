/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "xacDatabase.h"

int findXacGroups() __asm__("FUN_08eb3b24");
int getXacBlockData(unsigned int index) __asm__("FUN_08ea3da8");
int hasXacBlock(unsigned int index) __asm__("FUN_08ea3e74");
int getXacGroups(int *groups) __asm__("FUN_08ea3ecc");
int getXacGroupInfos(int *infos) __asm__("FUN_08ea3f00");
int xacGetLayerBox(int chunk, int layer, int *left, int *top, int *right, int *bottom) __asm__("FUN_08ea3f8c");
void xacGetGroupBlock(int chunk, int layer, short *first, short *count) __asm__("FUN_08ea4090");

extern const char qPlatformMostdevCollectNavsubsystemText[] __asm__("s_0987fc08");
extern const char acdbmL3gruppenInfosInfopPtrText[] __asm__("s_0987fa44");
extern const char acdbmGetBoundrectOfFeText[] __asm__("s_0987fc58");

#define XAC_ASSERT(condition, line) \
    if (__builtin_expect(condition, 0)) \
        ; \
    else \
        navAssert(0, qPlatformMostdevCollectNavsubsystemText, line)

int getXacBlockData(unsigned int index)
{
    const SXacBlock *block = &xacBlocks[index];
    if (isXacBlockLoaded(block->m_id))
        return block->m_data;
    return 0;
}

int hasXacBlock(unsigned int index)
{
    if (!isXacLoaded)
        return -1;
    if (xacHeader->m_blockCount <= index)
        return -1;
    if (isXacBlockLoaded(xacBlocks[index].m_id))
        return 1;
    return 0;
}

int getXacGroups(int *groups)
{
    int result = findXacGroups();
    if (__builtin_expect(groups && result, 1)) {
        *groups = result;
        return 0;
    }
    return -1;
}

int getXacGroupInfos(int *infos)
{
    if (!infos) {
        navTrace(xacTraceChannel, acdbmL3gruppenInfosInfopPtrText, -1, 723);
        return -1;
    }
    *infos = 0;
    if (!isXacLoaded)
        return -1;
    if (xacHeader->m_groupInfos) {
        *infos = xacHeader->m_groupInfos;
        return 0;
    }
    if (xacHeader->m_groups) {
        *infos = xacHeader->m_groups;
        return 0;
    }
    return -1;
}

int xacGetLayerBox(int chunk, int layer, int *left, int *top, int *right, int *bottom)
{
    XAC_ASSERT(left && top && right && bottom, 1293);
    XAC_ASSERT((unsigned short)(layer - 1) <= 3, 1294);
    if (__builtin_expect(!left || !top || !right || !bottom, 0)) {
        navTrace(xacTraceChannel, acdbmGetBoundrectOfFeText, -1, 1298);
        return -1;
    }
    if (!isXacLoaded) {
        *left = 0;
        *top = 0;
        *right = 0;
        *bottom = 0;
        return -1;
    }
    *left = xacChunks[chunk].m_left;
    *top = xacChunks[chunk].m_top;
    *right = xacChunks[chunk].m_right;
    *bottom = xacChunks[chunk].m_bottom;
    return 0;
}

void xacGetGroupBlock(int chunk, int layer, short *first, short *count)
{
    if (first)
        *first = 0;
    if (count)
        *count = 0;
    XAC_ASSERT(isXacLoaded, 1271);
    if (isXacLoaded) {
        XAC_ASSERT(chunk >= 0 && xacHeader->m_chunkCount > chunk, 1274);
        XAC_ASSERT((unsigned short)(layer - 1) <= 3, 1275);
        if (first)
            *first = xacChunks[chunk].m_ranges[layer].m_first;
        if (count)
            *count = xacChunks[chunk].m_ranges[layer].m_count;
    }
}
