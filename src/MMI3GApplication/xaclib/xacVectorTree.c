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
extern char g_idTreeLock[] __asm__("d_0943250c");
extern const char s_idTreeLocked[] __asm__("s_0943217c");
extern const char s_idTreeChanged[] __asm__("s_094321c8");
extern char g_treeLock[] __asm__("d_09432538");
extern const char s_treeLocked[] __asm__("s_09432300");
extern const char s_treeChanged[] __asm__("s_09432344");

int xacReadVectorTree(SXacGlobals *state, int first, int second, SXacTreeVector *vector, int a, int b,
                      int c) __asm__("FUN_0826f300");
int xacGetVectorTree(SXacTreeVector *vector, int a, int b, int c) __asm__("FUN_08270618");
int xacGetIdTree(unsigned id, int direction, void *tree, int maxClass, int mode, SXacGlobals *state) __asm__("FUN_0826ffe8");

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

int xacGetIdTree(unsigned id, int direction, void *tree, int maxClass, int mode, SXacGlobals *state)
{
    int mark;

    if (!state) {
        SXacGlobals *current = xacState();
        if (!current)
            return -1;
        state = current;
    }
    XAC_ASSERT(tree, 1142);
    xacLock(g_idTreeLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_idTreeLocked, id, direction, maxClass, mode);
    } else if (!xacReadVectorTree(state, id, direction, 0, (int)tree, maxClass, mode)) {
        if (mark != xacCheckMark()) {
            xacTrace(s_idTreeChanged, id, direction, maxClass, mode);
        } else {
            xacUnlock(g_idTreeLock, 1162);
            return 0;
        }
    }
    xacUnlock(g_idTreeLock, 1167);
    return -1;
}
