/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN14CNavCoordinateC1Ev=0x0820827c _ZN13CBlockMessageC1Eiiii=0x08ed6608 */
#include "CHRINode.h"
#include "CRouteHandle.h"
#include "navTrace.h"

extern const char s_noWay[] __asm__("s_0941ff00");
extern const char s_lengthNotActive[] __asm__("s_0941ff44");
extern const char s_lengthHandle[] __asm__("s_0941ff78");
extern const char s_seekDistance[] __asm__("s_0941ffb0");
extern const char s_seekFirst[] __asm__("s_0941ffe8");
extern const char s_lengthIndices[] __asm__("s_09420014");
extern const char s_blockEnd[] __asm__("s_09420054");
extern const char s_lengthDestination[] __asm__("s_0942009c");
extern const char s_blockedSegments[] __asm__("s_094200e0");
extern const char s_byDistance[] __asm__("s_09420120");
extern const char s_distanceInvalid[] __asm__("s_09420168");
extern const char s_distanceHandle[] __asm__("s_094201b4");
extern const char s_distanceEnd[] __asm__("s_094201f4");
extern const char s_distanceStart[] __asm__("s_0942023c");
extern const char s_distanceBlockEnd[] __asm__("s_09420288");
extern const char s_distanceDestination[] __asm__("s_094202d4");
extern const char s_byIndex[] __asm__("s_09420320");
extern const char s_indexInvalid[] __asm__("s_09420360");
extern const char s_indexHandle[] __asm__("s_094203a4");
extern const char s_indexStart[] __asm__("s_094203e0");
extern const char s_indexEnd[] __asm__("s_09420420");
extern const char s_indexDestination[] __asm__("s_09420460");

class CBlockMessage {
public:
    CBlockMessage(int number, int type, int usage, int option);
    int id() const __asm__("FUN_08ed6644");

private:
    int m_data[4];
};

void *routeWay(int number) __asm__("FUN_08ecfe04");
int hasFlag(int flags, int flag) __asm__("FUN_081fdbc4");
void blockSegments(void *way, int routeNumber, int start, int end) __asm__("FUN_08ecea20");
int setUsage(int number, int usage) __asm__("FUN_08ecc7f0");
int setOption(int number, int option) __asm__("FUN_08ecc9e0");
int startWay(void *way, int option, int id) __asm__("FUN_08ecbf70");
int traceLevel(int module) __asm__("FUN_08e854cc");

static inline int isNegative(int first, int second)
{
    return (first < 0) | (second < 0);
}

static inline int isInvalidRange(int start, int end)
{
    return (start > end) | (start == -1);
}

int CHRIBlockedRoute::blockSegmentsInKDV(int flags, const CRouteHandle &handle, int start, int end, int distance,
                                         const CNavCoordinate &position, int trip, int segment, int changeCount)
{
    int isBlocked = 1;
    void *way = routeWay(m_way.number());
    if (way) {
        if (isValid()) {
            sendRemoved();
            invalidate();
        }
        blockSegments(way, handle.number(), start, end);
        setUsage(m_way.number(), m_usage);
        int option = 0;
        if (hasFlag(flags, 8192))
            option = 1;
        setOption(m_way.number(), option);
        if (hasFlag(flags, 16384))
            setUnblockInfo(-1, *(const SNavPosition *)&CNavCoordinate(), -1, -1, -1);
        else
            setUnblockInfo(distance, *(const SNavPosition *)&position, trip, segment, changeCount);
        CBlockMessage message(m_way.number(), 2, m_usage, option);
        startWay(way, traceLevel(19) > 1, message.id());
    } else {
        navTrace(hriWarning, s_noWay, m_way.number(), 0);
        isBlocked = 0;
    }
    return isBlocked;
}

int CHRIBlockedRoute::blockByLength(const int flags, CHRINodeWithWay *const node, const int length)
{
    m_isVisible = 1;
    if (!node->way()->isCurrent()) {
        navTrace(hriWarning, s_lengthNotActive);
        return 0;
    }
    CRouteHandle handle;
    if (!node->way()->open(&handle)) {
        navTrace(hriWarning, s_lengthHandle);
        return 0;
    }
    int startDistance = handle.distance();
    int startIndex = handle.index();
    int blockDistance = length * 10;
    int endDistance;
    int endIndex;
    if (blockDistance > startDistance) {
        if (handle.seekDistance(0)) {
            navTrace(hriWarning, s_seekDistance);
            return 0;
        }
        endIndex = handle.index();
        endDistance = 0;
    } else {
        if (handle.advance(blockDistance)) {
            navTrace(hriWarning, s_seekFirst);
            return 0;
        }
        endDistance = handle.distance();
        endIndex = handle.index();
    }
    if (isNegative(startIndex, endIndex)) {
        navTrace(hriWarning, s_lengthIndices, startIndex, endIndex);
        return 0;
    }
    int distance = startDistance - endDistance;
    if (distance < 0) {
        navTrace(hriWarning, s_blockEnd, distance);
        return 0;
    }
    CNavCoordinate position;
    if (!node->way()->destination(&position))
        navTrace(hriError, s_lengthDestination);
    navTrace(hriInfo, s_blockedSegments, startIndex, endIndex);
    return blockSegmentsInKDV(flags, handle, startIndex, endIndex, distance, position, -1, -1, -1);
}

int CHRIBlockedRoute::blockByDistance(const int flags, CHRINodeWithWay *const node, const int start, const int end)
{
    m_isVisible = 1;
    navTrace(hriInfo, s_byDistance, start, end);
    if (isInvalidRange(end, start) || start == -1) {
        navTrace(hriWarning, s_distanceInvalid, start, end);
        return 0;
    }
    CRouteHandle handle;
    if (!node->way()->open(&handle)) {
        navTrace(hriWarning, s_distanceHandle);
        return 0;
    }
    int startDistance = handle.distance();
    if (handle.seekDistance(end) || !handle.isValid()) {
        navTrace(hriWarning, s_distanceEnd, end);
        return 0;
    }
    int endIndex = handle.index();
    if (handle.seekDistance(start) || !handle.isValid()) {
        navTrace(hriWarning, s_distanceStart, start);
        return 0;
    }
    int startIndex = handle.index();
    int distance = startDistance - end;
    if (distance < 0) {
        navTrace(hriWarning, s_distanceBlockEnd, distance);
        return 0;
    }
    CNavCoordinate position;
    if (!node->way()->destination(&position))
        navTrace(hriError, s_distanceDestination);
    return blockSegmentsInKDV(flags, handle, startIndex, endIndex, distance, position, -1, -1, -1);
}

int CHRIBlockedRoute::blockByIndex(const int flags, CHRINodeWithWay *const node, const int start, const int end)
{
    m_isVisible = 1;
    navTrace(hriInfo, s_byIndex, start, end);
    if (isInvalidRange(start, end) || end == -1) {
        navTrace(hriWarning, s_indexInvalid, start, end);
        return 0;
    }
    CRouteHandle handle;
    if (!node->way()->open(&handle)) {
        navTrace(hriWarning, s_indexHandle);
        return 0;
    }
    int startDistance = handle.distance();
    if (handle.seekIndex(start) || !handle.isValid()) {
        navTrace(hriWarning, s_indexStart, start);
        return 0;
    }
    if (handle.seekIndex(end) || !handle.isValid()) {
        navTrace(hriWarning, s_indexEnd, end);
        return 0;
    }
    int distance = startDistance - handle.distance();
    if (distance < 0) {
        navTrace(hriWarning, s_blockEnd, distance);
        return 0;
    }
    CNavCoordinate position;
    if (!node->way()->destination(&position))
        navTrace(hriError, s_indexDestination);
    return blockSegmentsInKDV(flags, handle, start, end, distance, position, -1, -1, -1);
}
