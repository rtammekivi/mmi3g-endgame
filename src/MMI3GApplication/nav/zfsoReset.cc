/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGSegInfo.h"
#include "rgTrace.h"

struct SStartVector {
    int m_way;
    int m_twid;
    int m_databaseId;
};

extern SStartVector lastVector __asm__("d_09a32d70");
extern SStartVector previousVector __asm__("d_09cafd18");
extern int positionMode __asm__("d_09cafd3c");
extern int stateError __asm__("d_09cafd38");
extern int highestElement __asm__("d_09cafe5c");
extern int startTwid __asm__("d_09cafe68");
extern char startDirection __asm__("d_09cafe64");
extern int currentElement __asm__("d_09cafe60");
extern int currentOffset __asm__("d_09cafe58");
extern int currentDistance __asm__("d_09cafe54");
extern int remainingDistance __asm__("d_09cafe50");
extern short isMainRoad __asm__("d_09cafe4c");
extern SSegmentRecord currentSegment __asm__("d_09cafd44");
extern short hasNoPosition __asm__("d_09cafd40");
extern int nextElement __asm__("d_09cafe48");
extern int nextOffset __asm__("d_09cafe44");
extern short nextLane __asm__("d_09cafe40");
extern short nextRoad __asm__("d_09cafe3e");
extern bool isTurning __asm__("d_09cafe3c");
extern bool isLeaving __asm__("d_09cafe3b");
extern bool isWaiting __asm__("d_09cafe3a");
extern bool isRepeated __asm__("d_09cafe39");
extern bool isStarted __asm__("d_09cafe38");

extern const char s_previousVector[] __asm__("s_0945db7c");

int zfso_reset() __asm__("FUN_0829c4bc");

int zfso_reset()
{
    positionMode = 0;
    stateError = 0;
    if (lastVector.m_databaseId) {
        previousVector.m_twid = lastVector.m_twid;
        previousVector.m_way = lastVector.m_way;
        previousVector.m_databaseId = lastVector.m_databaseId;
        rgTrace(&traceInfo, s_previousVector, lastVector.m_databaseId, lastVector.m_twid, lastVector.m_way);
    }
    lastVector.m_way = 0;
    highestElement = 0;
    lastVector.m_twid = 0;
    startTwid = 0;
    lastVector.m_databaseId = 0;
    startDirection = 0;
    currentElement = 0;
    currentOffset = 0;
    currentDistance = 0;
    remainingDistance = 0;
    isMainRoad = 0;
    clearRecord(&currentSegment);
    hasNoPosition = 1;
    nextElement = -1;
    nextOffset = -1;
    nextLane = -1;
    nextRoad = -1;
    isTurning = false;
    isLeaving = false;
    isWaiting = false;
    isRepeated = false;
    isStarted = false;
    return 0;
}
