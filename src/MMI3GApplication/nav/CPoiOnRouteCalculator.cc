/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN13CPoiRouteListC1ERK13CHRISegmentId=0x0822c2d8 _ZN21CPoiOnRouteCalculatorC1Ev=0x0821c98c _ZN21CPoiOnRouteCalculatorD1Ev=0x0821c08c _ZN10CRouteTextC1Ev=0x08227294 _ZN13CHRISegmentIdC1Ev=0x08213d3c _ZN13CHRISegmentIdC1EPK7CHRIWay=0x08213fd4 _ZN10CPoiSearchC1Ev=0x0822c504 _ZN14CRouteIteratorC1EPK7CHRIWayi=0x0822ab78 _ZN14CRouteIteratorD1Ev=0x0822a778 */
#include "CPoiOnRouteCalculator.h"
#include "navTrace.h"

extern char poiInfo[] __asm__("d_09b9e774");
extern char poiError[] __asm__("d_09b9e784");
extern char poiWarning[] __asm__("d_09b9e794");
extern const char s_negativeDistance[] __asm__("s_0942114c");
extern const char s_noAccess[] __asm__("s_09421190");
extern const char s_noTrip[] __asm__("s_094211cc");
extern const char s_finished[] __asm__("s_0942120c");

struct SLinkOffset {
    int m_0[14];
    int m_distance;
    int m_time;
    int m_64;
};

int isSelected(const void *selection, int attribute) __asm__("FUN_08202600");
int linkOffset(int link, SLinkOffset *offset) __asm__("FUN_08223fb8");

static inline int isSet(int options, int option) { return (options & option) != 0; }

CPoiOnRouteCalculator::CPoiOnRouteCalculator()
{
    m_current = 0;
    current()->clear();
    previous()->clear();
}

CPoiOnRouteCalculator::~CPoiOnRouteCalculator()
{
}

CPoiRouteList *CPoiOnRouteCalculator::current()
{
    return &m_lists[m_current];
}

void CPoiOnRouteCalculator::reset(const SRouteRequest *request)
{
    m_options = 0;
    current()->clear();
    previous()->clear();
    m_resultsSent = 0;
    m_maximum = request->m_maximum;
    m_causeOfBreak = eRunning;
    m_lastIndex = -1;
    if (isSelected(request->m_selection, 44))
        m_options |= ePositions;
    m_message.init(request->m_selection, 0);
}

void CPoiOnRouteCalculator::updateSegment(CRouteIterator *iterator, CRouteSegmentList *list)
{
    int link = iterator->link();
    int index = iterator->index();
    SLinkOffset offset;
    int linkDistance = 0;
    int linkTime = 0;
    if (linkOffset(link, &offset)) {
        linkDistance = offset.m_distance;
        linkTime = offset.m_time;
    }
    int distance = iterator->distance() + linkDistance;
    if (distance < 0) {
        navTrace(poiWarning, s_negativeDistance, distance);
        distance = 0;
    }
    int time = iterator->time(63) + linkTime;
    CRouteText text;
    list->addLink(17, link, index, distance, time, text, roadOf(iterator->segment()));
    list->addPosition(link, index, distance, time);
}

void CPoiOnRouteCalculator::send(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way,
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
    }
}

void CPoiOnRouteCalculator::sendPrevious(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way)
{
    if (previous()->hasEntries()) {
        previous()->setLast(1);
        previous()->setContinued(1);
        const CRouteSegmentList *list = previous();
        send(listener, trip, way, list);
    }
}

void CPoiOnRouteCalculator::setEnd(int end, const CHRIWay *way)
{
    if (end >= 0)
        m_lastIndex = end;
    else
        m_lastIndex = vectorCount(way) - 1;
}

void CPoiOnRouteCalculator::prepare(const SRouteRequest *request, CRouteListener *listener, STripInfo *trip)
{
    if (!m_search)
        m_search = new CPoiSearch;
    if (m_search && !m_search->open(0)) {
        navTrace(poiError, s_noAccess);
        m_causeOfBreak = eFailed;
        return;
    }
    reset(request);
    if (!readTripOfWay(request->m_way, trip))
        navTrace(poiWarning, s_noTrip);
    current()->setId(CHRISegmentId(request->m_way));
    current()->setFirst(1);
    setStart(request->m_start, request->m_way);
    setEnd(request->m_end, request->m_way);
    listener->begin();
    listener->setKind(kindOfWay(request->m_way));
    m_causeOfBreak = eRunning;
    m_resultsSent = 0;
}

int CPoiOnRouteCalculator::calculatePoiOnRoute(const SRouteRequest *request, CRouteListener *listener)
{
    const CHRIWay *way = request->m_way;
    CRouteIterator iterator(way, 0);
    CRouteIterator searchIterator(way, 0);
    STripInfo trip;
    prepare(request, listener, &trip);
    iterator.seek(m_index);
    int isDetailed = isSet(m_options, ePositions);
    while (isRunning()) {
        int link = iterator.link();
        m_index = iterator.index();
        if (iterator.isValid() && link) {
            CPoiRouteList *list = current();
            int result = m_search->seek(&searchIterator, m_index);
            if (result > 0)
                result = m_search->find(m_index, list->points(), isDetailed);
            if (result < 0) {
                m_causeOfBreak = eFailed;
            } else if (result > 0) {
                updateSegment(&iterator, list);
                sendCurrent(listener, &trip, way);
            }
            iterator.next();
            if (iterator.index() > m_lastIndex || m_resultsSent >= m_maximum
                || (previous()->hasEntries() && m_resultsSent == m_maximum - 1))
                m_causeOfBreak = eFinished;
        } else {
            m_causeOfBreak = eNoRoute;
        }
    }
    sendLast(listener, &trip, way);
    closeSearch();
    navTrace(poiInfo, s_finished, m_resultsSent, m_causeOfBreak);
    return m_causeOfBreak == eFinished || m_causeOfBreak == eListenerFull;
}
