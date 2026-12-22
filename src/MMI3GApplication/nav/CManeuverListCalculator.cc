/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN19CManeuverRouteListsD1Ev=0x0821f566 _ZN13CHRISegmentIdC1EPK7CHRIWay=0x08213fd4 _ZN14CRouteIteratorC1EPK7CHRIWayi=0x0822ab78 _ZN14CRouteIteratorD1Ev=0x0822a778 */
#include "CManeuverListCalculator.h"
#include "navTrace.h"

extern char maneuverInfo[] __asm__("d_09b9e7d4");
extern char maneuverError[] __asm__("d_09b9e7e4");
extern const char s_noWayHandle[] __asm__("s_094228dc");
extern const char s_noManeuver[] __asm__("s_09422924");
extern const char s_finished[] __asm__("s_0942294c");

class CDestinationPool;

CDestinationPool *destinationPool() __asm__("FUN_08202fb4");
int *acquireDestination(CDestinationPool *pool) __asm__("FUN_0820ba8c");
int readDestination(int number, SManeuverDestination *destination) __asm__("FUN_08ecb728");
int writeDestination(int number, const SManeuverDestination *destination) __asm__("FUN_08ecb604");
void clearDestination(SManeuverDestination *destination) __asm__("FUN_08ecb83c");
int addTwid(SManeuverDestination *destination, int twid) __asm__("FUN_08ecb944");
int setReferenceTwid(SManeuverDestination *destination, int index) __asm__("FUN_08ecb9ec");
int twidOf(const CHRIWay *way) __asm__("FUN_08229168");
int segmentNumberOf(const CHRIWay *way) __asm__("FUN_081fd06a");
int wayNumberOf(const CHRIWay *way) __asm__("FUN_08228526");
const void *routeWay(int number) __asm__("FUN_08ecfe04");

CManeuverRouteList *CManeuverRouteLists::current()
{
    return &m_lists[m_current];
}

CManeuverRouteLists::~CManeuverRouteLists()
{
}

void CManeuverListCalculator::reset(const SRouteRequest *request)
{
    current()->clear();
    previous()->clear();
    m_resultsSent = 0;
    m_maximum = request->m_maximum;
    m_causeOfBreak = eRunning;
    m_lastIndex = -1;
    m_message.init(request->m_selection, 1);
}

int CManeuverListCalculator::send(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way,
                                  const CRouteSegmentList *list)
{
    m_message.fill(list);
    switch (listener->send(m_message.data())) {
    case -1:
        m_causeOfBreak = eListenerFull;
        break;
    case 0:
        m_resultsSent++;
        break;
    default:
        return 0;
    }
    return 0;
}

void CManeuverListCalculator::sendPrevious(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way)
{
    if (previous()->hasEntries()) {
        const CRouteSegmentList *list = previous();
        send(listener, trip, way, list);
    }
}

int CManeuverListCalculator::sendLast(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way)
{
    if (previous()->hasEntries()) {
        if (m_causeOfBreak == eFinished) {
            const CRouteSegmentList *list = previous();
            send(listener, trip, way, list);
        }
        previous()->clear();
    }
    if (current()->hasEntries()) {
        if (m_causeOfBreak == eFinished) {
            const CRouteSegmentList *list = current();
            send(listener, trip, way, list);
        }
        current()->clear();
    }
    return 1;
}

void CManeuverListCalculator::setEnd(int end, const CHRIWay *way)
{
    if (end >= 0)
        m_lastIndex = end;
    else
        m_lastIndex = vectorCount(way) - 1;
}

int CManeuverListCalculator::prepareCalculation(const SRouteRequest *request, CRouteListener *listener, STripInfo *trip)
{
    reset(request);
    m_wayHandle.assign(routeWay(wayNumberOf(request->m_way)));
    if (m_wayHandle.isInvalid()) {
        navTrace(maneuverError, s_noWayHandle);
        return 0;
    }
    listener->begin();
    listener->setKind(kindOfWay(request->m_way));
    if (readTripOfWay(request->m_way, trip)) {
        readDestination(trip->m_segments[segmentNumberOf(request->m_way)].m_destination, &m_destination);
    } else {
        m_destinationNumber = acquireDestination(destinationPool());
        if (m_destinationNumber) {
            readDestination(*m_destinationNumber, &m_destination);
            clearDestination(&m_destination);
            addTwid(&m_destination, twidOf(request->m_way));
            setReferenceTwid(&m_destination, 1);
            writeDestination(*m_destinationNumber, &m_destination);
        }
    }
    m_route.reset();
    current()->setId(CHRISegmentId(request->m_way));
    setStart(request->m_start, request->m_way);
    setEnd(request->m_end, request->m_way);
    m_causeOfBreak = eRunning;
    m_resultsSent = 0;
    return 1;
}

int CManeuverListCalculator::calculateManeuverList(const SRouteRequest *request, CRouteListener *listener)
{
    STripInfo trip;
    int isCalculated = 1;
    if (!prepareCalculation(request, listener, &trip))
        isCalculated = 0;
    const CHRIWay *way = request->m_way;
    CRouteIterator iterator(way, 0);
    while (isRunning()) {
        CManeuverRouteList *list = current();
        CManeuverRouteList *last = previous();
        CListManeuver *maneuver = &list->m_maneuver;
        CListManeuver *lastManeuver = &last->m_maneuver;
        maneuver->m_first = m_index;
        if (last->hasEntries()) {
            maneuver->m_start.m_index = maneuver->m_last = lastManeuver->m_end.m_index;
        } else {
            maneuver->m_last = m_index;
            maneuver->m_start.m_index = m_index;
        }
        int result = m_search.find(m_position, m_index, m_options, maneuver);
        if (result == eRetry)
            result = m_search.find(m_position, m_index, m_options, maneuver);
        if (result == eTooLong) {
            m_causeOfBreak = eFinished;
            list->clear();
            break;
        }
        if (result) {
            navTrace(maneuverError, s_noManeuver, result);
            isCalculated = 0;
            m_causeOfBreak = eFailed;
            break;
        }
        if (maneuver->isValid() && !maneuver->isHidden()) {
            if (maneuver->isLast()) {
                m_causeOfBreak = eFinished;
                list->setLast(0);
                list->setContinued(1);
            }
            m_index = m_search.result()->m_state.m_index;
            if (m_lastIndex < maneuver->m_end.m_index) {
                m_causeOfBreak = eFinished;
                list->clear();
            }
            updateSegment(&iterator, list);
            sendCurrent(listener, &trip, way);
        } else {
            m_index = m_search.result()->m_state.m_index;
        }
    }
    sendLast(listener, &trip, way);
    releaseDestination();
    navTrace(maneuverInfo, s_finished, m_resultsSent, m_causeOfBreak);
    return isCalculated;
}
