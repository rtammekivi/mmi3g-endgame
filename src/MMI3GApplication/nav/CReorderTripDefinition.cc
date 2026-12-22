/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc _ZN11CScoutInOutC2Ev=0x0821d3d0 _ZN13SReorderEntryC1Ev=0x0821a680 _ZN22CReorderTripDefinitionC1Ev=0x0821a6ac _ZN15CReorderOptionsC1Eh=0x081fe5e4 _ZN14CPositionStateC1Es=0x082019a0 */
#include "CReorderTripDefinition.h"
#include "CGrmRouteCalculate.h"
#include "CGrmWayNumberPool.h"
#include "navTrace.h"

extern char reorderInfo[] __asm__("d_09b9e744");
extern char reorderError[] __asm__("d_09b9e754");
extern char reorderWarning[] __asm__("d_09b9e764");
extern const char s_noCoordinates[] __asm__("s_094206f0");
extern const char s_scoutTimeout[] __asm__("s_0942073c");
extern const char s_cancelFailed[] __asm__("s_09420870");
extern const char s_cancelled[] __asm__("s_094208bc");
extern const char s_scoutFailed[] __asm__("s_09420904");
extern const char s_handleInvalid[] __asm__("s_0942094c");
extern const char s_waitFailed[] __asm__("s_09420988");
extern const char s_seek[] __asm__("s_094209d0");
extern const char s_noSeek[] __asm__("s_09420a40");
extern const char s_startToInter[] __asm__("s_09420a9c");
extern const char s_scoutInitFailed[] __asm__("s_09420b0c");
extern const char s_realRoadExit[] __asm__("s_09420c00");
extern const char s_sortExit[] __asm__("s_09420c4c");
extern const char s_prepare[] __asm__("s_09420ce0");
extern const char s_noStart[] __asm__("s_09420d0c");
extern const char s_noStartTwid[] __asm__("s_09420d4c");
extern const char s_tripInvalid[] __asm__("s_09420d84");
extern const char s_noSegment[] __asm__("s_09420dc4");
extern const SNavPosition noPosition __asm__("d_0943586c");

extern "C" void *memset(void *data, int value, unsigned size);
void initTrip(STripInfo *info) __asm__("FUN_08ed1a48");
CGrmWayNumberPool *wayNumberPool() __asm__("FUN_082015b8");
int resultId(SScoutResult *result) __asm__("FUN_081fd2e0");
int airDistance(const SNavPosition &from, const SNavPosition &to) __asm__("FUN_0827c6ac");
int readDestination(int number, SScoutDestination *destination) __asm__("FUN_08ecb728");
int hbSleep(int milliseconds) __asm__("FUN_08e880d8");
short readCurrentPosition(int *twid, SNavPosition *position, const char *caller) __asm__("FUN_08eabf20");
int startTour(CDestinationTour *tour, int (*callback)(int, int, int), CReorderTripDefinition *definition)
    __asm__("FUN_08ebd328");
int tourCallback(int, int, int) __asm__("FUN_0821b89c");

class CPositionState {
public:
    CPositionState(short state);
    int isSet(int state) const __asm__("FUN_082019b0");

private:
    short m_state;
};

int compareEntries(const SReorderEntry *first, const SReorderEntry *second) __asm__("FUN_0821b2d0");

static inline void clear(void *data, unsigned size)
{
    memset(data, 0, size);
}

CReorderTripDefinition::CReorderTripDefinition()
    : m_tripNumber(0), m_info(), m_count(0), m_allCount(0), m_start(noPosition), m_startTwid(0), m_handle(),
      m_remaining(), m_offset(), m_routeIndex(-1), m_tour(), m_tourState(0), m_tourError(0), m_isTourFinished(0),
      m_isCancelled(0)
{
    m_tour.init();
    clear(&m_remaining, sizeof m_remaining);
    clear(&m_offset, sizeof m_offset);
    initTrip(&m_info);
    m_handle.init();
}

void CReorderTripDefinition::initEntries()
{
    for (int i = 0; i < m_allCount; i++) {
        m_entries[i].m_index = i;
        m_entries[i].m_route.m_length = -1;
        m_entries[i].m_route.m_time = -1;
        m_entries[i].m_route.m_air = -1;
        m_entries[i].m_destination.m_length = -1;
        m_entries[i].m_destination.m_time = -1;
        m_entries[i].m_destination.m_air = -1;
    }
}

int CReorderTripDefinition::computeAirDistances(const CReorderOptions &options)
{
    SNavPosition last;
    SScoutDestination destination;
    if (options.isSet(CReorderOptions::eToDestination)) {
        readDestination(m_info.m_segments[m_info.m_segmentCount - 1].m_destination, &destination);
        last = destination.m_position;
    } else {
        last = noPosition;
    }
    for (int i = 0; i < m_allCount; i++) {
        readDestination(m_info.m_segments[i].m_destination, &destination);
        if (destination.m_position.m_longitude || destination.m_position.m_latitude) {
            m_entries[i].m_route.m_air = airDistance(m_start, destination.m_position);
            if (options.isSet(CReorderOptions::eToDestination))
                m_entries[i].m_destination.m_air = airDistance(destination.m_position, last);
        } else {
            navTrace(reorderWarning, s_noCoordinates);
            return 0;
        }
    }
    return 1;
}

int CReorderTripDefinition::waitForScout()
{
    bool isCancelled = false;
    int ticks = 100;
    while (!result()->isFinished() && --ticks) {
        if (m_isCancelled && !isCancelled) {
            currentScout()->cancel(resultId(result()));
            isCancelled = true;
        } else {
            hbSleep(20);
        }
    }
    if (ticks == 0) {
        navTrace(reorderInfo, s_scoutTimeout, 20000);
        return 1;
    }
    return 0;
}

int CReorderTripDefinition::computeFullDTI(SReorderDistance *distance)
{
    enum { eStart, eWait = 2, eFinished };

    dump(reorderInfo);
    int isComputed = 1;
    int state = eStart;
    int isTimeout = 0;
    do {
        if (state == eWait)
            isTimeout = waitForDbm();
        if (m_isCancelled) {
            isComputed = 0;
            state = eFinished;
        } else {
            switch (isTimeout) {
            case 0:
                currentScout()->start(data(), result(), 0);
                switch (waitForScout()) {
                case 1:
                    currentScout()->cancel(resultId(result()));
                    switch (waitForScout()) {
                    case 1:
                        navTrace(reorderWarning, s_cancelFailed);
                        isComputed = 0;
                        state = eFinished;
                        break;
                    case 0:
                        navTrace(reorderInfo, s_cancelled);
                        isComputed = 0;
                        state = eFinished;
                        break;
                    }
                    break;
                case 0:
                    if (result()->isFailed()) {
                        isComputed = 0;
                        state = result()->m_status == 44 ? eWait : eFinished;
                        navTrace(reorderInfo, s_scoutFailed, result()->m_error);
                    } else {
                        CRouteHandle handle;
                        handle.open(result()->m_4);
                        if (handle.checkWay() == 0) {
                            isComputed = 1;
                            distance->m_length = handle.length();
                            distance->m_time = handle.timeAt(63);
                        } else {
                            navTrace(reorderInfo, s_handleInvalid);
                            isComputed = 0;
                        }
                        state = eFinished;
                    }
                    break;
                }
                break;
            case 1:
                navTrace(reorderWarning, s_waitFailed);
                isComputed = 0;
                state = eFinished;
                break;
            }
        }
    } while (state != eFinished);
    return isComputed;
}

int CReorderTripDefinition::computeFullDTIStartToInterDest(int segment, SReorderDistance *distance)
{
    int isComputed = 0;
    int way = wayNumberPool()->acquire();
    wayNumberPool()->deactivate(way);
    int twid = m_startTwid;
    SRouteDistance skipped;
    skipped.m_length = distance->m_air - 10000;
    skipped.m_time = 0;
    if ((m_handle.check() == 0 && m_routeIndex != -1) && (skipped.m_length > 0 && m_remaining.m_length > skipped.m_length)) {
        m_handle.seekIndex(m_routeIndex);
        m_handle.advance(skipped.m_length);
        skipped.m_time = m_remaining.m_time - m_handle.time();
        twid = m_handle.twid();
        navTrace(reorderInfo, s_seek, skipped.m_length, skipped.m_time, twid);
    } else {
        navTrace(reorderInfo, s_noSeek);
        skipped.m_time = 0;
        skipped.m_length = 0;
    }
    navTrace(reorderInfo, s_startToInter, m_tripNumber, twid, segment, way);
    if (initFromGivenPositionTo(m_tripNumber, m_info.m_changeCount, twid, segment, way)) {
        isComputed = computeFullDTI(distance);
        if (isComputed == 1) {
            distance->m_length += m_offset.m_length + skipped.m_length;
            distance->m_time += m_offset.m_time + skipped.m_time;
        }
    } else {
        dump(reorderWarning);
        navTrace(reorderError, s_scoutInitFailed);
    }
    discard();
    wayNumberPool()->release(way);
    return isComputed;
}

int CReorderTripDefinition::computeFullDTIInterDestToDest(int segment, SReorderDistance *distance)
{
    int isComputed = 0;
    int way = wayNumberPool()->acquire();
    wayNumberPool()->deactivate(way);
    if (initFromTo(m_tripNumber, m_info.m_changeCount, segment, m_info.m_segmentCount - 1, way))
        isComputed = computeFullDTI(distance);
    discard();
    wayNumberPool()->release(way);
    return isComputed;
}

void CReorderTripDefinition::calcRealRoadDistance(const CReorderOptions &options, const SReorderSender *sender)
{
    int i = 0;
    if (computeAirDistances(options)) {
        for (; i < m_count && !m_isCancelled; i++) {
            if (computeFullDTIStartToInterDest(m_entries[i].m_index, &m_entries[i].m_route)
                && options.isSet(CReorderOptions::eToDestination))
                computeFullDTIInterDestToDest(m_entries[i].m_index, &m_entries[i].m_destination);
            sendDTI(options, sender, m_entries[i], i);
        }
    }
    navTrace(reorderInfo, s_realRoadExit, m_isCancelled);
}

void CReorderTripDefinition::sortByRealRoadDistance(const CReorderOptions &options, const SReorderSender *sender)
{
    int i = 0;
    if (computeAirDistances(options)) {
        sortEntries(0);
        while (i < m_count && !m_isCancelled) {
            if (m_entries[i].m_route.m_length >= 0) {
                sendDTI(options, sender, m_entries[i], i);
                i++;
            } else if (computeFullDTIStartToInterDest(m_entries[i].m_index, &m_entries[i].m_route)) {
                if (options.isSet(CReorderOptions::eToDestination))
                    computeFullDTIInterDestToDest(m_entries[i].m_index, &m_entries[i].m_destination);
                sortEntries(i);
            } else {
                sendDTI(options, sender, m_entries[i], i);
                i++;
            }
        }
    }
    navTrace(reorderInfo, s_sortExit, m_isCancelled);
}

void CReorderTripDefinition::sortByAirDistance(const CReorderOptions &options, const SReorderSender *sender)
{
    if (computeAirDistances(options)) {
        sortEntries(0);
        for (int i = 0; i < m_count; i++)
            sendDTI(options, sender, m_entries[i], i);
    }
}

int compareEntries(const SReorderEntry *first, const SReorderEntry *second)
{
    if (!first)
        return 0;
    if (!second)
        return 0;
    int own = first->m_route.m_length;
    if (own < 0)
        own = first->m_route.m_air;
    int other = second->m_route.m_length;
    if (other < 0)
        other = second->m_route.m_air;
    if (own < other)
        return -1;
    if (own == other)
        return 0;
    return 1;
}

int CReorderTripDefinition::computeTour(const CReorderOptions &options)
{
    m_tour.init();
    for (int i = 0; i < m_count; i++)
        m_tour.add(m_info.m_segments[i].m_destination);
    if (options.isSet(CReorderOptions::eToDestination) && m_info.m_segmentCount > m_count)
        m_tour.add(m_info.m_segments[m_info.m_segmentCount - 1].m_destination);
    setRetry(2);
    m_isTourFinished = 0;
    int result = startTour(&m_tour, tourCallback, this);
    if (result == -2) {
        finishTour(2, -1);
    } else if (result < 0) {
        finishTour(5, -1);
    } else {
        while (!m_isTourFinished)
            hbSleep(20);
    }
    return m_isTourFinished && m_tourState == eTourFinished;
}

int CReorderTripDefinition::prepareReorder(const SReorderRequest *request)
{
    m_tripNumber = (unsigned char)request->m_trip - 1;
    m_allCount = -1;
    m_startTwid = 0;
    CPositionState state(readCurrentPosition(&m_startTwid, &m_start, s_prepare));
    if (!state.isSet(2)) {
        navTrace(reorderWarning, s_noStart);
        return 0;
    }
    m_handle.openCurrent();
    if (m_handle.check() == 0) {
        m_startTwid = m_handle.isValid();
        m_routeIndex = m_handle.index();
        m_offset = m_handle.m_offset;
        m_handle.seekIndex(m_routeIndex);
        m_remaining.m_length = m_handle.distance();
        m_remaining.m_time = m_handle.time();
    } else {
        m_routeIndex = -1;
        m_offset.m_time = 0;
        m_offset.m_length = 0;
        m_remaining.m_time = 0;
        m_remaining.m_length = 0;
    }
    if (!m_startTwid) {
        navTrace(reorderError, s_noStartTwid);
        return 0;
    }
    if (readTrip(m_tripNumber, &m_info))
        return 0;
    CReorderOptions options((unsigned char)request->m_options);
    if (m_info.isActive()) {
        if (options.isSet(CReorderOptions::eToDestination))
            m_allCount = m_info.m_segmentCount - 1;
        else
            m_allCount = m_info.m_segmentCount;
        if (request->m_count == -1 || request->m_count > m_allCount)
            m_count = m_allCount;
        else
            m_count = request->m_count;
    } else {
        navTrace(reorderWarning, s_tripInvalid, m_tripNumber);
        return 0;
    }
    if (m_allCount > 0) {
        initEntries();
        if (options.isSet(CReorderOptions::eShortestTour))
            return computeTour(options);
        return 1;
    }
    navTrace(reorderWarning, s_noSegment, m_tripNumber);
    return 0;
}
