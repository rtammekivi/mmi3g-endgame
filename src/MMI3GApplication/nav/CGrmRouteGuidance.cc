/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN13CNavSemaphoreC1Ev=0x082014ac _ZN17CGrmRouteGuidanceC1EP20CGrmRoutePreparation=0x082027b0 */
#include "CGrmRouteGuidance.h"
#include "navTrace.h"

extern char guidanceTrace[] __asm__("d_09b0dac8");
extern char guidanceErrorTrace[] __asm__("d_09b0dad8");
extern const char s_requestStart[] __asm__("s_0941b380");
extern const char s_requestStop[] __asm__("s_0941b3b4");
extern const char s_positionReversed[] __asm__("s_0941b240");
extern const char s_distanceReversed[] __asm__("s_0941b280");

int releaseRoute(int route) __asm__("FUN_08ecb8b0");
void *currentWay(void *way) __asm__("FUN_08214880");
int isPositionKnown(void *way) __asm__("FUN_08228a5c");
int readPositions(int *start, int *end) __asm__("FUN_08223da8");

CGrmRouteGuidance::CGrmRouteGuidance(CGrmRoutePreparation *preparation)
    : m_request(eIdle), m_timestamp(0), m_routeHandle(0), m_orderNumber(0), m_options(0), m_preparation(preparation)
{
}

void CGrmRouteGuidance::requestStart(unsigned short routeHandle, unsigned char orderNumber, unsigned short options)
{
    if (m_semaphore.enter()) {
        m_routeHandle = routeHandle;
        m_orderNumber = orderNumber;
        m_options = options;
        m_timestamp = nextTimestamp();
        m_request = eStartRequested;
        m_semaphore.leave();
    }
    navTrace(guidanceTrace, s_requestStart, routeHandle, orderNumber, options);
}

int CGrmRouteGuidance::requestStop()
{
    int timestamp = -1;
    if (m_semaphore.enter()) {
        m_timestamp = nextTimestamp();
        if (m_timestamp == 0xffff)
            m_timestamp = nextTimestamp();
        timestamp = m_timestamp;
        m_request = eStopRequested;
        m_semaphore.leave();
    }
    navTrace(guidanceTrace, s_requestStop, timestamp);
    releaseRoute(60);
    return timestamp;
}

static inline int magnitude(int value)
{
    return value < 0 ? -value : value;
}

int CRoute::checkCurrentPosition(void *way)
{
    if (isPositionKnown(currentWay(way))) {
        int start = -1;
        int end = -1;
        if (readPositions(&start, &end)) {
            if (start < 0)
                start = 0;
            if (end < 0)
                end = 0;
            int previousEnd = m_endPosition;
            if (previousEnd != end) {
                m_startPosition = start;
                m_endPosition = end;
                if (end > start) {
                    navTrace(guidanceErrorTrace, s_positionReversed, m_tolerance, end, start);
                    return 0;
                }
                return 1;
            }
            int distance = magnitude(m_startPosition - start);
            if (m_tolerance >= 0 && distance >= m_tolerance) {
                m_startPosition = start;
                if (previousEnd > start) {
                    navTrace(guidanceErrorTrace, s_distanceReversed, m_tolerance, previousEnd, start);
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}
