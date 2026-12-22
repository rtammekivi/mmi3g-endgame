/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZN14CNavCoordinateC1Ev=0x0820827c _ZN14CRoutePositionC1Eii=0x082083a0 _ZN14CRoutePositionC1ERKS_=0x08208230 */
#include "CHRINode.h"
#include "navTrace.h"

extern const char s_autoUnblock[] __asm__("s_0941fcbc");
extern const char s_segmentUnblock[] __asm__("s_0941fd04");
extern const char s_tripError[] __asm__("s_0941fd5c");
extern const char s_infoError[] __asm__("s_0941fdb4");
extern const char s_infoSet[] __asm__("s_0941fe04");
extern const char s_infoFailed[] __asm__("s_0941fe7c");
extern const char s_way[] __asm__("s_094204a4");
extern const char s_wayState[] __asm__("s_094204ac");

void *routeWay(int number) __asm__("FUN_08ecfe04");
void copyWay(void *to, void *from) __asm__("FUN_08ecc65c");
int readUsage(int number, unsigned *usage) __asm__("FUN_08ecc86c");
int setUsage(int number, int usage) __asm__("FUN_08ecc7f0");
int readOption(int number, int *option) __asm__("FUN_08ecca38");
int setOption(int number, int option) __asm__("FUN_08ecc9e0");
int readUnblockInfo(int number, SUnblockInfo *info) __asm__("FUN_08ecc958");
int writeUnblockInfo(int number, const SUnblockInfo *info) __asm__("FUN_08ecc8d0");
int distanceTo(const SNavPosition &position) __asm__("FUN_08201a00");
int isPositionUnset(const SNavPosition &position) __asm__("FUN_082099c4");

class CRoutePosition {
public:
    CRoutePosition(int x, int y);

    int m_x;
    int m_y;
    int m_z;
};

static inline int isNegative(int first, int second)
{
    return (first < 0) | (second < 0);
}

int CHRIBlockedRoute::isHidden()
{
    int isHidden = 0;
    unsigned usage;
    if (readUsage(m_way.number(), &usage) == 0)
        isHidden = usage > 2;
    return isHidden;
}

int CHRIBlockedRoute::isShown()
{
    int isShown = 0;
    unsigned usage;
    if (readUsage(m_way.number(), &usage) == 0)
        isShown = usage == 1 || usage == 2;
    return isShown;
}

int CHRIBlockedRoute::usage()
{
    unsigned usage = 0;
    readUsage(m_way.number(), &usage);
    return usage;
}

void CHRIBlockedRoute::update()
{
    m_way.isUsed();
    m_id.assign(&m_way);
    if (isValid()) {
        if (isHidden())
            m_isVisible = 0;
        else if (isShown())
            m_isVisible = 1;
    }
}

void CHRIBlockedRoute::checkUnblock()
{
    SUnblockInfo info;
    if (readUnblockInfo(m_way.number(), &info) == 0) {
        if ((info.m_mode == 2 || info.m_mode == 3) && info.m_distance >= 0
            && (info.m_position.m_longitude || info.m_position.m_latitude)) {
            int distance = distanceTo(info.m_position);
            if (distance >= 0 && distance <= info.m_distance) {
                ((CHRINodeWithWay *)this)->clearWay();
                navTrace(hriInfo, s_autoUnblock, m_way.number(), distance, info.m_distance);
            }
        }
        if (info.hasTrip() && info.m_trip > -1 && info.m_segment > -1
            && info.m_changeCount > -1) {
            STripInfo trip;
            if (readTrip(info.m_trip, &trip) == 0) {
                if (!trip.isActive() || info.m_changeCount != trip.m_changeCount
                    || info.m_segment > trip.m_segmentCount) {
                    ((CHRINodeWithWay *)this)->clearWay();
                    navTrace(hriInfo, s_segmentUnblock, m_way.number(), info.m_trip, info.m_segment,
                             info.m_changeCount);
                }
            } else {
                navTrace(hriError, s_tripError, m_way.number(), info.m_trip, info.m_segment, info.m_changeCount);
            }
        }
    } else {
        navTrace(hriError, s_infoError, m_way.number());
    }
}

CHRIChangeStatus CHRIBlockedRoute::changeStatus()
{
    CHRIChangeStatus status;
    if (((CHRINodeWithWay *)this)->isFree()) {
        checkUnblock();
        if (m_way.isUsed()) {
            if (m_isVisible)
                status.set(eRemoved);
            else
                isTreeChanged = 1;
            invalidate();
        }
    }
    return status;
}

void CHRIBlockedRoute::setUnblockInfo(int distance, const SNavPosition &position, int trip, int segment,
                                      int changeCount)
{
    SUnblockInfo info;
    info.m_position = position;
    if (isNegative(trip, segment) || changeCount < 0) {
        info.m_trip = -1;
        info.m_segment = -1;
        info.m_changeCount = -1;
    } else {
        info.m_trip = trip;
        info.m_segment = segment;
        info.m_changeCount = changeCount;
    }
    int current = 0;
    if (!isPositionUnset(position) && distance >= 0) {
        current = distanceTo(position);
        info.m_distance = current - distance;
        if (info.m_distance < 0)
            info.m_distance = 0;
    } else {
        info.m_distance = -1;
    }
    if (info.m_distance != -1) {
        if (info.m_trip != -1)
            info.m_mode = 3;
        else
            info.m_mode = 2;
    } else {
        if (info.m_trip != -1)
            info.m_mode = 1;
        else
            info.m_mode = 0;
    }
    if (writeUnblockInfo(m_way.number(), &info) == 0)
        navTrace(hriInfo, s_infoSet, info.m_distance, current, distance, info.m_position.m_longitude,
                 info.m_position.m_latitude, m_way.number(), info.m_trip, info.m_segment, info.m_changeCount,
                 info.m_mode);
    else
        navTrace(hriWarning, s_infoFailed, info.m_distance, current, distance, info.m_position.m_longitude,
                 info.m_position.m_latitude, m_way.number(), info.m_trip, info.m_segment, info.m_changeCount,
                 info.m_mode);
}

int CHRIBlockedRoute::adopt(int number, int usage, int option, int trip, int segment, int changeCount)
{
    int isAdopted = 0;
    void *way = routeWay(m_way.number());
    void *source = routeWay(number);
    int hasWay = way != 0;
    int hasSource = source != 0;
    if (hasWay & hasSource) {
        copyWay(way, source);
        setUsage(m_way.number(), usage);
        setOption(m_way.number(), option);
        setUnblockInfo(-1, *(const SNavPosition *)&CNavCoordinate(), trip, segment, changeCount);
        m_isVisible = isAdopted;
        isTreeChanged = 1;
        isAdopted = 1;
    }
    return isAdopted;
}

void CHRIBlockedRoute::dump()
{
    if (isValid()) {
        print(s_way);
        unsigned usage = 0;
        readUsage(m_way.number(), &usage);
        SUnblockInfo info;
        info.m_mode = 2;
        readUnblockInfo(m_way.number(), &info);
        int option = 0;
        readOption(m_way.number(), &option);
        navTrace(hriInfo, s_wayState, m_way.wayId(), m_way.state(), m_way.level(), m_way.number(), m_isVisible,
                 m_way.expansion(), m_id.nodeType(), usage, option, info.m_mode);
    }
}

int CHRIBlockedRoute::isForTrip(int trip, int segment, int changeCount)
{
    SUnblockInfo info;
    if (readUnblockInfo(m_way.number(), &info) == 0 && info.hasTrip() && info.m_trip == trip
        && info.m_segment == segment && (changeCount == -1 || info.m_changeCount == changeCount))
        return 1;
    return 0;
}

int CHRIBlockedRoute::clearWay()
{
    SUnblockInfo info;
    info.m_distance = -1;
    info.m_trip = -1;
    info.m_segment = -1;
    info.m_changeCount = -1;
    CRoutePosition position(0, 0);
    *(CRoutePosition *)&info.m_position = position;
    info.m_mode = 0;
    writeUnblockInfo(m_way.number(), &info);
    setUsage(m_way.number(), 0);
    setOption(m_way.number(), 0);
    return deleteWay();
}

CHRIChangeStatus CHRIMarkedWay::changeStatus()
{
    CHRIChangeStatus status;
    if (m_way.isUsed()) {
        if (!m_way.isAvailable()) {
            status.set(eRemoved);
            invalidate();
        } else {
            status.set(eChangedNode);
            status.set(eChangedState);
            status.set(eChangedWay);
            if (!m_way.isExpanded())
                status.set(eChangedExpansion);
        }
    }
    return status;
}
