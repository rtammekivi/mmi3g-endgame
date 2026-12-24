/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CWayStreamIteratorC1EP4CWayi=0x0822ab78 _ZN18CWayStreamIteratorD1Ev=0x0822a778 */
#include "CNavTrace.h"

extern const CNavTraceChannel maneuverTrace __asm__("d_09b9e814");
extern const CNavTraceChannel segmentTrace __asm__("d_09b9e824");
extern const char s_invalidLevel[] __asm__("s_09423220");
extern const char s_invalidWay[] __asm__("s_0942323c");
extern const char s_calculateFailed[] __asm__("s_0942325c");

struct CTripDefinition {
    int m_values[247];
};

struct CNavConfiguration {
    int m_values[6];
    int m_isGuided;
};

extern const CNavConfiguration navConfiguration __asm__("d_098749ac");

void startTripDirection() __asm__("FUN_08eac40c");
void startWayDirection() __asm__("FUN_08eac424");

class CWay {
public:
    int isTrip() const __asm__("FUN_08228d38");
    bool getTripDefinition(CTripDefinition *trip) __asm__("FUN_0822896c");
    int getSegmentCount() __asm__("FUN_08229420");

private:
    int m_values[52];
};

class CWayStreamIterator {
public:
    CWayStreamIterator(CWay *way, int mode);
    ~CWayStreamIterator();
    int isValid() __asm__("FUN_0821c06c");
    int getCount() __asm__("FUN_0822a9c0");

private:
    int m_values[1620];
};

struct CRouteListRequest {
    CWay m_ways[20];
    CWay *m_way;
    int m_wayCount;
    int m_first;
    int m_last;
    char m_level;
    int m_values[17];
    int m_isTrip;
};

class CRouteListReceiver;

class CRouteList {
public:
    int calculate(const CRouteListRequest *request, CRouteListReceiver *receiver) __asm__("FUN_08226178");
    void updateDirection(const CWay *way, const CRouteListRequest *request) __asm__("FUN_08226100");
    int calculateWay(CRouteListReceiver *receiver, const CWay *way, int isLast) __asm__("FUN_08225560");
    int calculateTrip(const CRouteListRequest *request, CRouteListReceiver *receiver, CWayStreamIterator *iterator,
                      const CTripDefinition *trip, const CWay *way) __asm__("FUN_08225b38");

private:
    void resetDirection() __asm__("FUN_08226070");
    void setTripDirection() __asm__("FUN_082260b8");

    int m_values[2019];
    int m_last;
};

inline int isInvalidLevel(int level)
{
    return (level > 4) & (level != 6);
}

int CRouteList::calculate(const CRouteListRequest *request, CRouteListReceiver *receiver)
{
    if (isInvalidLevel(request->m_level)) {
        navTrace(segmentTrace, s_invalidLevel);
        return 0;
    }
    int isCalculated = 0;
    if (request->m_level == 1) {
        for (int i = 0; i < request->m_wayCount; i++) {
            updateDirection(&request->m_ways[i], request);
            isCalculated = calculateWay(receiver, &request->m_ways[i], i == request->m_wayCount - 1);
            if (!isCalculated)
                break;
        }
    } else {
        updateDirection(request->m_way, request);
        CTripDefinition trip;
        CWayStreamIterator iterator(request->m_way, 0);
        if (!iterator.isValid()) {
            navTrace(segmentTrace, s_invalidWay);
            return 0;
        }
        if (request->m_last != -1)
            m_last = request->m_last;
        else
            m_last = iterator.getCount() - 1;
        if (request->m_isTrip) {
            int count = request->m_way->getSegmentCount();
            if (count > 0)
                m_last = count - 1;
        }
        request->m_way->getTripDefinition(&trip);
        isCalculated = calculateTrip(request, receiver, &iterator, &trip, request->m_way);
    }
    if (!isCalculated)
        navTrace(maneuverTrace, s_calculateFailed);
    return isCalculated;
}

void CRouteList::updateDirection(const CWay *way, const CRouteListRequest *request)
{
    if (navConfiguration.m_isGuided == 1) {
        if (way->isTrip())
            setTripDirection();
        else
            resetDirection();
    } else {
        resetDirection();
    }
    if (way->isTrip())
        startTripDirection();
    else
        startWayDirection();
}
