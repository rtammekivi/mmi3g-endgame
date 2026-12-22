/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: longjmp=0x08049cac */
#include "scoutError.h"

extern "C" void longjmp(int *jump, int value);

extern int scoutJump[] __asm__("d_09c42608");
extern bool scoutIgnoresBlocks __asm__("d_09c43e79");
extern bool isScoutBlocked __asm__("d_09c43e7d");
extern char scoutShowsWays __asm__("d_09c43e7b");
extern short scoutIgnoresLevels __asm__("d_09c41d04");
extern int scoutLengthFactor __asm__("d_09c454b8");
extern int scoutPenalty __asm__("d_09c43f64");
extern const char s_scoutError[] __asm__("s_0942728c");
extern const char s_offroad[] __asm__("s_094272f4");

struct CWayPoint {
    int m_wayId;
    int m_segment;
    unsigned short m_offset;
    unsigned short m_length;
};

struct CScoutTarget {
    int m_values[7];
    CWayPoint m_point;
};

struct CScoutPart {
    int m_values[3];
    int m_link;
    int m_points[3];
    int m_flags;
    int m_flags2;
    int m_values2[8];
};

struct CScoutNode {
    int m_values[15];
    int m_cost;
    int m_values2[4];
    unsigned int m_unused : 9;
    unsigned int m_state : 4;
    unsigned int m_unused2 : 7;
    unsigned int m_isBackward : 1;
    unsigned int m_unused3 : 11;
    unsigned int m_unused4 : 22;
    unsigned int m_level : 2;
    unsigned int m_unused5 : 8;
    int m_values3[14];
    short m_limits[2];
};

int readScoutPart(int way, int isReverse, CScoutPart *part) __asm__("FUN_082731bc");
int getWayEnd(const void *from, const void *to, int *index, short *segment) __asm__("FUN_0827c708");
int isWayBlocked(const int *link, short segment, int isActive) __asm__("FUN_0824261c");
void markWay(int way) __asm__("FUN_082471bc");
CScoutNode *allocateNode(const CScoutPart *part, int first, int second, int third, int fourth) __asm__("FUN_08249a08");
int getLinkCost(int *cost, int *limit, const int *link, const int *other, int length, int type, short *from, short *to)
    __asm__("FUN_0823bce4");
int getPointDistance(const CScoutPart *part, const int *points, const CWayPoint *from, CWayPoint *to)
    __asm__("FUN_0827ca2c");
int getPointIndex(const CWayPoint *point, const int *points) __asm__("FUN_0827c6ac");
int getIndexCost(const int *link, int index) __asm__("FUN_082402e0");
int getPenaltyCost(int length, int time, int penalty) __asm__("FUN_0823d558");
CScoutNode *createScoutNode(int way, int isForward, const CScoutTarget *target, int isLast) __asm__("FUN_0823d654");

CScoutNode *createScoutNode(int way, int isForward, const CScoutTarget *target, int isLast)
{
    CScoutPart part;
    short segment;
    short start;
    CWayPoint point;
    int index;
    int cost;
    int id = way & 0xffff7ffe;
    int isReverse = way & 1 ? 1 : 0;
    if (isForward)
        isReverse ^= 1;
    if (readScoutPart(id, isReverse, &part))
        return 0;
    if (!scoutIgnoresBlocks && part.m_flags2) {
        if (isForward)
            getWayEnd(part.m_points, &part, &index, &segment);
        else
            getWayEnd(&part, part.m_points, &index, &segment);
        if (isWayBlocked(&part.m_link, segment, 1)) {
            isScoutBlocked = true;
            return 0;
        }
    }
    markWay(way);
    if (!isForward)
        markWay(id | (isReverse != 1));
    CScoutNode *node = allocateNode(&part, 0, 1, 0, 0);
    if (node) {
        start = 0;
        getLinkCost(&cost, &cost, &part.m_link, &part.m_link, 0, isForward, &start, node->m_limits);
        if (scoutIgnoresLevels && !(part.m_flags & 7168))
            node->m_level = 2;
        node->m_state = 2;
        if (!isForward)
            node->m_isBackward = 1;
        if (isLast) {
            if (target) {
                if (!node) {
                    SCOUT_ERROR(s_scoutError, 25, 1378);
                } else {
                    int distance = getPointDistance(&part, part.m_points, &target->m_point, &point);
                    distance += distance >> 1;
                    if (scoutShowsWays == 1)
                        navTrace(scoutOptionTrace, s_offroad, target->m_point.m_wayId, target->m_point.m_segment,
                                 target->m_point.m_length);
                    int total = getIndexCost(&part.m_link, getPointIndex(&point, part.m_points));
                    int length = scoutLengthFactor * distance;
                    int time = distance * 42;
                    int result = length;
                    if (scoutPenalty)
                        result = getPenaltyCost(length, time, scoutPenalty);
                    node->m_cost = total + result;
                }
            }
        }
    } else {
        longjmp(scoutJump, 5);
    }
    return node;
}

