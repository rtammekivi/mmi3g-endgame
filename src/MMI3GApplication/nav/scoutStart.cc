/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: longjmp=0x08049cac */
#include "CNavTrace.h"

extern "C" void longjmp(int *jump, int value);

extern int scoutJump[] __asm__("d_09c42608");
extern bool isScoutForward __asm__("d_09c43f38");
extern unsigned char scoutShowsWays __asm__("d_09c43e7b");
extern const char s_startWay[] __asm__("s_0942730c");
extern const char s_tooManyWays[] __asm__("s_09427320");
extern const char s_targetWay[] __asm__("s_09427374");

struct CScoutTarget {
    int m_type;
    int m_values[3];
    int m_wayCount;
    int m_value;
    const int *m_ways;
};

struct CScoutNode {
    int m_values[33];
    short m_kind;
};

class CScoutTree;

class CScoutWays {
public:
    int hasForward() __asm__("FUN_0823cbb8");
    int hasBackward() __asm__("FUN_0823cb5c");
    int getForward(int index) __asm__("FUN_0823cef4");
    int getBackward(int index) __asm__("FUN_0823cb78");
};

extern CScoutWays scoutWays __asm__("d_09c4251c");

void printScout(const char *format, ...) __asm__("FUN_08e830f0");
void clearScoutTree(CScoutTree *tree) __asm__("FUN_0824593c");
void insertScoutNode(CScoutTree *tree, CScoutNode *node) __asm__("FUN_08245bcc");
CScoutNode *createScoutNode(int way, int isForward, const CScoutTarget *target, int isLast) __asm__("FUN_0823d654");
int readScoutTarget(int segment, CScoutTarget *target) __asm__("FUN_08ecb728");
int startScout(int segment, CScoutTree *tree, int isForward, CScoutTarget *target) __asm__("FUN_0823d8b8");

int startScout(int segment, CScoutTree *tree, int isForward, CScoutTarget *target)
{
    if (!tree)
        longjmp(scoutJump, 25);
    if (!target)
        longjmp(scoutJump, 25);
    isScoutForward = isForward != 0;
    clearScoutTree(tree);
    int hasWays = isForward ? scoutWays.hasForward() : scoutWays.hasBackward();
    if (hasWays) {
        for (short i = 0; i < 250; i++) {
            int way = isForward ? scoutWays.getForward(i) : scoutWays.getBackward(i);
            if (!way)
                break;
            navTrace(scoutOptionTrace, s_startWay, i, way & 0xffff7ffe, way & 1);
            CScoutNode *node = createScoutNode(way, isForward, 0, 0);
            if (node) {
                node->m_kind = 6;
                insertScoutNode(tree, node);
            }
        }
        target->m_type = 0;
        target->m_wayCount = 0;
    } else {
        if (readScoutTarget(segment, target) || target->m_wayCount <= 0)
            return 0;
        int count = target->m_wayCount;
        if (count > 250) {
            count = 250;
            printScout(s_tooManyWays, target->m_wayCount, count);
        }
        for (short i = 0; i < count; i++) {
            int way = target->m_ways[i];
            if (scoutShowsWays == 1 && (i <= 1 || i == count - 1))
                navTrace(scoutOptionTrace, s_targetWay, i, way & 0xffff7ffe, way & 1);
            CScoutNode *node = createScoutNode(way, isForward, target, target->m_type == 6);
            if (node)
                insertScoutNode(tree, node);
        }
    }
    return 1;
}
