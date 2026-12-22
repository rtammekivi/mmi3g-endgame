/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN14CNavCoordinateC1Ev=0x0820827c */
#include "CGrmRouteCalculate.h"
#include "CGrmWayNumberPool.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern const char s_notPossible[] __asm__("s_0941ccb8");
extern const char s_acquireFailed[] __asm__("s_0941cd0c");
extern const char s_initFailed[] __asm__("s_0941cd60");

struct STripSegment {
    int m_0;
    int m_destination;
    int m_8[2];
};

struct STripDefinition {
    int m_0[4];
    STripSegment m_segments[60];
    int m_976[3];
};

struct SDestination {
    int m_type;
    int m_4[3];
    int m_locationCount;
    int m_20[15];
};

int databaseVersion() __asm__("FUN_08235cbc");
int wayOfRoute(int way) __asm__("FUN_08214868");
int tripSegmentCount(int trip) __asm__("FUN_08ed1098");
int tripDefinitionNumber(int trip) __asm__("FUN_08ed1120");
int readTripDefinition(int trip, STripDefinition *definition) __asm__("FUN_08ed0c8c");
int readDestination(int number, SDestination *destination) __asm__("FUN_08ecb728");
int resultId(SScoutResult *result) __asm__("FUN_081fd2e0");
void reportResult(void *target, CTripVisitor *visitor, int options, CGrmRouteCalculate *calculation) __asm__("FUN_08218810");

int CGrmRouteCalculate::start(CTripVisitor *visitor, int options, int deviation, unsigned short id, int way)
{
    int started = 0;
    if (initialize(visitor, options, id, deviation, 0, -1, 0, CNavCoordinate(), CNavCoordinate())) {
        started = 1;
        m_way = wayOfRoute(way);
    }
    return started;
}

int CGrmRouteCalculate::initNext()
{
    int initialized = 0;
    if (initNextCalculation()) {
        m_parameter.setResultWay(m_way, 1);
        initialized = 1;
    }
    return initialized;
}

int CGrmRouteCalculate::isLast() const
{
    if (m_current + 1 > m_last)
        return 1;
    return 0;
}

int CGrmRouteCalculate::isRoutePossible(int trip, int segment) const
{
    int possible = 0;
    STripDefinition definition;
    if (readTripDefinition(trip, &definition) == 0) {
        SDestination destination;
        if (readDestination(definition.m_segments[segment].m_8[0], &destination) == 0 && destination.m_locationCount
            && destination.m_type != 14)
            possible = 1;
    }
    return possible;
}

int CGrmRouteCalculate::initNextCalculation()
{
    int initialized;
    m_current++;
    int way = m_pool->acquire();
    if (!isRoutePossible((unsigned char)m_id - 1, m_current)) {
        navTrace(grmTrace, s_notPossible);
        m_parameter.setValid(0);
    } else {
        m_parameter.setValid(1);
    }
    if (way == -1) {
        navTrace(grmErrorTrace, s_acquireFailed);
        initialized = 0;
        m_parameter.setValid(0);
    } else if (!m_segment) {
        initialized = m_parameter.initSegment((unsigned char)m_id - 1, m_tripDefinition, m_current - 1, m_current, way);
    } else {
        initialized = m_parameter.initDeviation((unsigned char)m_id - 1, m_tripDefinition, m_segment, m_current, way);
    }
    if (!initialized) {
        navTrace(grmErrorTrace, s_initFailed);
        m_parameter.discard();
        m_pool->release(way);
        setState(eFailed);
    } else {
        m_pool->setId(way, (unsigned short)(m_id | 256));
    }
    return initialized;
}

bool CGrmRouteCalculate::isDatabaseChanged() const
{
    return m_databaseVersion != databaseVersion();
}

void CGrmRouteCalculate::cancel()
{
    if (!m_cancelled) {
        switch (m_state) {
        case eRunning:
            if (!m_parameter.result()->isFinished())
                currentScout()->cancel(resultId(m_parameter.result()));
            break;
        case eInitialized:
        case eRetry:
            finish();
            break;
        }
        m_cancelled = 1;
    }
}

void CGrmRouteCalculate::startCalculation()
{
    m_databaseVersion = databaseVersion();
    m_cancelled = 0;
    m_parameter.setRetry(m_retry);
    setState(eRunning);
    m_parameter.trace(grmTrace);
    if (!m_parameter.isValid()) {
        SScoutResult *result = m_parameter.result();
        result->m_way = -1;
        result->m_status = 1;
        result->setFinished();
        m_failed = 1;
        reportResult(m_target, m_visitor, m_options, this);
        finish();
    } else {
        currentScout()->start(m_parameter.data(), m_parameter.result(), 0);
    }
}

static inline int isRange(int first, int last)
{
    return first >= 0 && first <= last;
}

int CGrmRouteCalculate::initialize(CTripVisitor *visitor, int options, unsigned short id, int deviation, int first, int last,
                                   int segment, const CNavCoordinate &start, const CNavCoordinate &destination)
{
    m_visitor = visitor;
    m_options = options;
    int trip = (unsigned char)id - 1;
    int count = tripSegmentCount(trip);
    if (last < 0)
        last = count - 1;
    m_tripDefinition = tripDefinitionNumber(trip);
    m_segment = segment;
    m_start = start;
    m_destination = destination;
    if (isRange(first, last) && last < count) {
        setCurrent(first);
        m_last = last;
        m_id = id;
        m_deviation = deviation;
        m_retry = 0;
        m_failed = 0;
        setState(eInitialized);
        return 1;
    }
    setState(eFailed);
    return 0;
}
