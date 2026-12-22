/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "zfCounterWays.h"

struct SWannCalc {
    int m_0[2];
    void *m_route;
};
struct SCrossFlags {
    int m_flags;
};

extern int s_warnTrace[] __asm__("d_09cb7b54");

extern const char zfcwannCalcRedeWannTreeError[] __asm__("s_0946839c");

void readWay(void *route, int index, int *way, signed char *isForward) __asm__("FUN_08298a90");
int readWayTree(int way, int isForward, SCrossTree *tree) __asm__("FUN_0829bb30");
int wayAtIndex(void *route, int index) __asm__("FUN_08298b18");
short headingDifference(short left, short right) __asm__("FUN_08e80cf8");

int hasLeftTurn(SWannCalc *self, int index) __asm__("FUN_082c70c8");

static inline int isTurning(short turn)
{
    return turn < -74 || turn > 74;
}
int hasLeftTurn(SWannCalc *self, int index)
{
    SCrossTree tree;
    signed char isForward;
    int way;
    readWay(self->m_route, index, &way, &isForward);
    if (readWayTree(way, isForward, &tree)) {
        rgTrace(s_warnTrace, zfcwannCalcRedeWannTreeError);
        return 0;
    }
    for (int i = 0; i < tree.m_count; i++) {
        SCrossWay *other = &tree.m_ways[i];
        if (other->m_id == way || other->m_id == wayAtIndex(self->m_route, index + 1))
            continue;
        if (((other->m_flags >> 10) & 7) > 4 || !(other->m_flags & 7168))
            continue;
        int turn = headingDifference(other->m_heading, tree.m_heading);
        if (!isTurning(turn)) {
            if ((other->m_flags & 7) > 4)
                continue;
            if (!(other->m_flags & 7))
                continue;
        }
        if (isSet(other->m_20, 8192) || (int)other->m_flags >= 0)
            continue;
        unsigned int right = (unsigned int)other->m_28 >> 8;
        if (((turn > 0) & (right & 1)) != 0)
            continue;
        if (((turn < 0) & ((right ^ 1) & 1)) == 0)
            return 1;
    }
    return 0;
}
