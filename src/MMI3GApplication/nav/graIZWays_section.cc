/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "cdmMutex.h"

struct SGraIZWayEnd {
    int m_way;
    int m_direction;
};

struct SGraIZWay {
    SGraIZWayEnd m_end;
    char m_8[288];
};

struct SGraIZWays {
    char m_0[3756];
    unsigned short m_count;
    SGraIZWay m_ways[1];
};

extern SCdmMutex graIZWaysMutex __asm__("d_09d66a2c");

int copyWays(const SGraIZWays *ways, int firstWay, int lastDirection, unsigned short count, SGraIZWayEnd *result) __asm__("FUN_08f302c8");
int copyWays(const SGraIZWays *ways, int firstWay, int lastDirection, unsigned short count, SGraIZWayEnd *result)
{
    int isFound = 0;
    acquireCdmMutex(&graIZWaysMutex);
    unsigned short i = 0;
    for (; i < ways->m_count; i++) {
        if (ways->m_ways[i].m_end.m_way == firstWay) {
            if (i + count <= ways->m_count && ways->m_ways[i + count - 1].m_end.m_direction == lastDirection)
                isFound = 1;
            break;
        }
    }
    if (isFound) {
        for (unsigned short j = 0; j < count; j++) {
            result[j].m_way = ways->m_ways[i + j].m_end.m_way;
            result[j].m_direction = ways->m_ways[i + j].m_end.m_direction;
        }
    }
    releaseCdmMutex(&graIZWaysMutex);
    return isFound;
}
