/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

typedef struct {
    char m_reserved0[12];
    unsigned m_vector;
    char m_reserved16[50];
    char m_direction;
} SXacTreeVector;

extern const char s_treeSource[] __asm__("s_09431f70");
#define XAC_SOURCE_FILE s_treeSource
extern char g_treeLock[] __asm__("d_09432538");
extern const char s_treeLocked[] __asm__("s_09432300");
extern const char s_treeChanged[] __asm__("s_09432344");

int xacReadVectorTree(SXacGlobals *state, int first, int second, SXacTreeVector *vector, int a, int b,
                      int c) __asm__("FUN_0826f300");
int xacGetVectorTree(SXacTreeVector *vector, int a, int b, int c) __asm__("FUN_08270618");

int xacGetVectorTree(SXacTreeVector *vector, int a, int b, int c)
{
    SXacGlobals *state = xacState();
    int mark;

    if (!state)
        return -1;
    if (!vector) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1741);
        return -1;
    }
    xacLock(g_treeLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_treeLocked, vector->m_vector, vector->m_direction);
        goto failed;
    }
    if (xacReadVectorTree(state, 0, 0, vector, a, b, c))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_treeChanged, vector->m_vector, vector->m_direction);
        goto failed;
    }
    xacUnlock(g_treeLock, 1763);
    return 0;
failed:
    xacUnlock(g_treeLock, 1768);
    return -1;
}
