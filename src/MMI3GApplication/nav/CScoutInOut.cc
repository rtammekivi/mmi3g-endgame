/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 _ZN11CScoutInOut4SWayC1Ev=0x0821d3a4 _ZN11CScoutInOutC1Ev=0x0821d3d0 */
#include "CScoutInOut.h"
#include "navTrace.h"

extern char scoutWarning[] __asm__("d_09b0dae8");
extern const char s_twid[] __asm__("s_09421550");
extern const char s_start[] __asm__("s_09421578");
extern const char s_reference[] __asm__("s_094215b0");
extern const char s_destination[] __asm__("s_094215e4");
extern const char s_noWay[] __asm__("s_0942161c");
extern const char s_wayNotFree[] __asm__("s_09421644");
extern const char s_startRange[] __asm__("s_09421668");
extern const char s_destinationRange[] __asm__("s_094216a4");
extern const char s_givenAcquire[] __asm__("s_094216e4");
extern const char s_givenClear[] __asm__("s_09421740");
extern const char s_givenAdd[] __asm__("s_09421790");
extern const char s_givenReference[] __asm__("s_094217e8");
extern const char s_givenTrip[] __asm__("s_09421828");
extern const char s_currentAcquire[] __asm__("s_09421870");
extern const char s_currentStore[] __asm__("s_094218d0");
extern const char s_currentNoTrip[] __asm__("s_09421918");
extern const char s_currentTrip[] __asm__("s_09421960");
extern const char s_noTrip[] __asm__("s_094219a8");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
void *hbMemset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");

struct SScoutSegment {
    int m_0[7];
    int m_flags;
    int m_32[9];
};

class CDestinationPool;

CDestinationPool *destinationPool() __asm__("FUN_08202fb4");
int *acquireDestination(CDestinationPool *pool) __asm__("FUN_0820ba8c");
int readDestination(int number, SScoutDestination *destination) __asm__("FUN_08ecb728");
int writeDestination(int number, const SScoutDestination *destination) __asm__("FUN_08ecb604");
int clearDestination(int number) __asm__("FUN_08ecb8b0");
int readReference(int number, int *twid) __asm__("FUN_08ecb7bc");
int setReference(int number, int index) __asm__("FUN_08ecb588");
int addTwid(SScoutDestination *destination, int twid) __asm__("FUN_08ecb944");
int addTwids(int number, int count, const int *twids) __asm__("FUN_08ed3c6c");
int findTwids(const SNavPosition *position, int radius, int option, int *twids, int count,
              int (*filter)(int, int, int)) __asm__("FUN_08ed489c");
int acceptTwid(int, int, int) __asm__("FUN_0821d8c4");
int readSegment(int segment, int direction, SScoutSegment *info) __asm__("FUN_082731a4");
int linkDestinations(int from, int to, int option) __asm__("FUN_08ed099c");
int *routeWay(int number) __asm__("FUN_08ecfe04");
int isWayUsed(int *way) __asm__("FUN_08ecc760");
int storeCurrentPosition(int trip, int destination) __asm__("FUN_08201b0c");

static inline int segmentOf(int twid)
{
    return twid & ~0x8001;
}

static inline int directionOf(int twid)
{
    return twid & 1;
}

static inline int isOneWay(int flags)
{
    return ((flags & 24) == 0) | ((flags & 24) == 24);
}

CScoutInOut::CScoutInOut()
{
    hbMemset(&m_parameters, 0, sizeof m_parameters);
    m_224 = 0;
    m_trip = -1;
    m_segment = -1;
    m_changeCount = 0;
    m_acquired = 0;
    m_244 = 1;
    hbMemset(&m_parameters, 0, sizeof m_parameters);
}

int CScoutInOut::initParameters()
{
    m_parameters.m_mode = 2;
    m_parameters.m_4 = 0;
    m_parameters.m_8 = 1;
    m_parameters.m_10 = 0;
    m_parameters.m_12 = 0;
    m_parameters.m_16 = 1;
    m_parameters.m_20 = 0;
    m_224 = 0;
    for (int i = 0; i < 16; i++) {
        m_parameters.m_stages[i].m_number = -1;
        m_parameters.m_stages[i].m_time = 0;
    }
    m_parameters.m_176 = 0;
    return 1;
}

void CScoutInOut::dumpTwids(char *trace, const int *twids, int count)
{
    if (twids) {
        for (int i = 0; i < count; i++)
            navTrace(trace, s_twid, segmentOf(twids[i]), directionOf(twids[i]));
    }
}

void CScoutInOut::dump(char *trace)
{
    SScoutDestination destination;
    int twid = 0;
    if (readDestination(m_parameters.m_start, &destination) == 0) {
        navTrace(trace, s_start, m_parameters.m_start, destination.m_position.m_longitude, destination.m_position.m_latitude,
                 destination.m_type);
        dumpTwids(trace, destination.m_twids, destination.m_twidCount);
    }
    if (readReference(m_parameters.m_start, &twid) == 0)
        navTrace(trace, s_reference, m_parameters.m_start, segmentOf(twid), directionOf(twid));
    if (readDestination(m_parameters.m_destination.m_destination, &destination) == 0) {
        navTrace(trace, s_destination, m_parameters.m_destination.m_destination, destination.m_position.m_longitude,
                 destination.m_position.m_latitude, destination.m_type);
        dumpTwids(trace, destination.m_twids, destination.m_twidCount);
    }
    twid = 0;
    if (readReference(m_parameters.m_destination.m_destination, &twid) == 0)
        navTrace(trace, s_reference, m_parameters.m_destination.m_destination, segmentOf(twid), directionOf(twid));
}

int CScoutInOut::initWay(int number)
{
    int isInitialised = 1;
    int *way = routeWay(number);
    if (!way) {
        navTrace(scoutWarning, s_noWay);
        isInitialised = 0;
    } else if (isWayUsed(way)) {
        navTrace(scoutWarning, s_wayNotFree);
        isInitialised = 0;
    } else {
        m_way.m_number = number;
        m_way.m_4[0] = 0;
    }
    return isInitialised;
}

void CScoutInOut::resolveDestination(int number)
{
    SScoutDestination destination;
    if (readDestination(number, &destination) == 0 && destination.m_twidCount == 0) {
        destination.m_twidCount = findTwids(&destination.m_position, 4000, 0, destination.m_twids, 1, acceptTwid);
        if (destination.m_twidCount == 1) {
            int twid = destination.m_twids[0];
            SScoutSegment segment;
            if (readSegment(segmentOf(twid), directionOf(twid), &segment) == 0 && isOneWay(segment.m_flags))
                addTwid(&destination, twid ^ 1);
            writeDestination(m_parameters.m_destination.m_destination, &destination);
            setReference(number, 0);
        }
    }
}

int CScoutInOut::initStart(const STripInfo &info, int fromTripSegmentIndex, int isResolved)
{
    if ((info.m_segmentCount > fromTripSegmentIndex) & (fromTripSegmentIndex >= 0)) {
        m_parameters.m_start = info.m_segments[fromTripSegmentIndex].m_destination;
        if (isResolved)
            resolveDestination(m_parameters.m_start);
        return 1;
    }
    navTrace(scoutWarning, s_startRange);
    return 0;
}

int CScoutInOut::initDestination(const STripInfo &info, int toTripSegmentIndex, int isResolved)
{
    if ((info.m_segmentCount > toTripSegmentIndex) & (toTripSegmentIndex >= 0)) {
        memcpy(&m_parameters.m_destination, &info.m_segments[toTripSegmentIndex], sizeof m_parameters.m_destination);
        if (isResolved)
            resolveDestination(m_parameters.m_destination.m_destination);
        if (m_parameters.m_destination.m_trip != -1)
            linkDestinations(m_parameters.m_destination.m_trip, m_parameters.m_destination.m_destination, -1);
        return 1;
    }
    navTrace(scoutWarning, s_destinationRange);
    return 0;
}

int CScoutInOut::acquireStart()
{
    m_acquired = acquireDestination(destinationPool());
    int isAcquired = 0;
    if (m_acquired) {
        m_parameters.m_start = *m_acquired;
        isAcquired = 1;
    }
    return isAcquired;
}

int CScoutInOut::initStartWithGivenPosition(int twid)
{
    int isInitialised = 1;
    if (!acquireStart()) {
        navTrace(scoutWarning, s_givenAcquire);
        isInitialised = 0;
    } else if (clearDestination(m_parameters.m_start)) {
        navTrace(scoutWarning, s_givenClear);
        isInitialised = 0;
    } else if (addTwids(m_parameters.m_start, 1, &twid)) {
        navTrace(scoutWarning, s_givenAdd);
        isInitialised = 0;
    } else if (setReference(m_parameters.m_start, 0)) {
        navTrace(scoutWarning, s_givenReference);
        isInitialised = 0;
    }
    return isInitialised;
}

int CScoutInOut::initFromGivenPositionTo(int trip, int changeCount, int twid, int segment, int way)
{
    setTrip(trip, changeCount, segment);
    STripInfo info;
    if (readTrip(trip, &info)) {
        navTrace(scoutWarning, s_givenTrip);
        return 0;
    }
    if (changeCount != info.m_changeCount) {
        navTrace(scoutWarning, s_givenTrip);
        return 0;
    }
    int isInitialised = 0;
    if (initWay(way) && initParameters() && initDestination(info, segment, 1) && initStartWithGivenPosition(twid))
        isInitialised = 1;
    return isInitialised;
}

int CScoutInOut::initStartWithCurrentPosition()
{
    if (!acquireStart()) {
        navTrace(scoutWarning, s_currentAcquire);
        return 0;
    }
    if (!storeCurrentPosition(wayNumber(), m_parameters.m_start)) {
        navTrace(scoutWarning, s_currentStore);
        return 0;
    }
    return 1;
}

int CScoutInOut::initFromCurrentPositionTo(int trip, int changeCount, int segment, int way)
{
    setTrip(trip, changeCount, segment);
    STripInfo info;
    if (readTrip(trip, &info)) {
        navTrace(scoutWarning, s_currentNoTrip);
        return 0;
    }
    if (changeCount != info.m_changeCount) {
        navTrace(scoutWarning, s_currentTrip);
        return 0;
    }
    int isInitialised = 0;
    if (initWay(way) && initParameters() && initDestination(info, segment, 0) && initStartWithCurrentPosition())
        isInitialised = 1;
    return isInitialised;
}

int CScoutInOut::initFromTo(int trip, int changeCount, int from, int to, int way)
{
    if (from == -1)
        return initFromCurrentPositionTo(trip, changeCount, to, way);
    setTrip(trip, changeCount, to);
    STripInfo info;
    if (readTrip(trip, &info)) {
        navTrace(scoutWarning, s_noTrip);
        return 0;
    }
    if (changeCount != info.m_changeCount) {
        navTrace(scoutWarning, s_noTrip);
        return 0;
    }
    int isInitialised = 0;
    if (initWay(way) && initParameters() && initDestination(info, to, 1) && initStart(info, from, 1))
        isInitialised = 1;
    return isInitialised;
}
