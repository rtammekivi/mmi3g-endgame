/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CManeuverTurnC1Ev=0x08213d3c */
#include "CNavTrace.h"

extern const CNavTraceChannel calculationTrace __asm__("d_09b9e7a4");
extern const char s_iterate[] __asm__("s_09424540");
extern const char s_sendFailed[] __asm__("s_094245a4");

struct CManeuverTurn {
    CManeuverTurn();

    int m_values[7];
};

class CManeuverSection {
public:
    int getLane() const __asm__("FUN_08214716");
};

class CRouteManeuver {
public:
    virtual void v0();
    virtual void v1();
    virtual void setTime(const CManeuverTurn &turn);
    void setWay(char type, int way, int distance, int lane) __asm__("FUN_08222a84");
    void setFollowing(int hasFollowing) __asm__("FUN_0821bf8c");
    void setLength(int length) __asm__("FUN_0821bf7a");
    void setLast(int isLast) __asm__("FUN_0821bf68");
    void setTurn(int way, int distance, int exit, int level) __asm__("FUN_08222ba4");
};

class CWayStreamIterator {
public:
    int getWay() __asm__("FUN_0821c008");
    int isValid() __asm__("FUN_0821c06c");
    CManeuverSection *getSection() __asm__("FUN_0821c01c");
    int getDistance() __asm__("FUN_0821bff4");
    CWayStreamIterator &operator++() __asm__("FUN_0822ac30");
    CWayStreamIterator &operator--() __asm__("FUN_0822ad98");
};

struct CWayRange;
struct CWayRecord;
class CVectorInfo;
class ICalcResultReceiver;

struct CWayRequest {
    int m_values[1040];
    CVectorInfo *m_way;
    int m_values2[3];
    char m_level;
};

class CMRDCalcWay {
public:
    void calculate(const CWayRequest &request, ICalcResultReceiver *receiver, CWayStreamIterator *iterator,
                   CWayRange &range) __asm__("FUN_0822e404");
    int sendResults(ICalcResultReceiver *receiver, CWayRange &range, CVectorInfo *vectors, const CWayRecord *current)
        __asm__("FUN_0822e2c0");
    void loadRecord(int way, CWayRecord **current, CWayRecord **previous) __asm__("FUN_0822e3b8");
    void updateManeuver(CRouteManeuver *maneuver, int way, int previousWay, const CWayRecord *current,
                        const CWayRecord *previous) __asm__("FUN_0822e258");

private:
    int m_value;
    const int *m_isCancelled;
    int m_state;
    CRouteManeuver *m_maneuver;
    void *m_target;
    int m_wayCount;
    int m_count;
    int m_isForward;
};

void CMRDCalcWay::calculate(const CWayRequest &request, ICalcResultReceiver *receiver, CWayStreamIterator *iterator,
                            CWayRange &range)
{
    int isEndless = m_count == -1;
    int previousWay = 0;
    int way = iterator->getWay();
    if (!iterator->isValid() || !way)
        m_state = 2;
    navTrace(calculationTrace, s_iterate, 0, way, m_count, isEndless, m_state);
    CWayRecord *current = 0;
    CWayRecord *previous = 0;
    while ((isEndless || m_count > 0) && !m_state) {
        if (*m_isCancelled) {
            m_state = 5;
            break;
        }
        m_maneuver->setTime(CManeuverTurn());
        loadRecord(way, &current, &previous);
        int lane = iterator->getSection()->getLane();
        m_maneuver->setWay(request.m_level, way, iterator->getDistance(), lane);
        if (!iterator->isValid()) {
            m_state = 2;
            continue;
        }
        m_maneuver->setFollowing(1);
        if (previousWay)
            updateManeuver(m_maneuver, way, previousWay, current, previous);
        if (iterator->getDistance() == 0)
            m_maneuver->setLength(1);
        else
            m_maneuver->setLength(0);
        if (iterator->getDistance() == m_wayCount)
            m_maneuver->setLast(1);
        else
            m_maneuver->setLast(0);
        m_maneuver->setTurn(way, iterator->getDistance(), 0, 0);
        previousWay = way;
        if (m_isForward) {
            way = (--*iterator).getWay();
            if (iterator->getDistance() < 0) {
                m_maneuver->setFollowing(0);
                m_state = 1;
            }
        } else {
            way = (++*iterator).getWay();
            if (iterator->getDistance() > m_wayCount) {
                m_maneuver->setFollowing(0);
                m_state = 1;
            }
        }
        if (!isEndless) {
            m_count--;
            if (m_count <= 0) {
                m_state = 1;
                m_maneuver->setFollowing(0);
            }
        }
        if (!sendResults(receiver, range, request.m_way, current)) {
            navTrace(calculationTrace, s_sendFailed, m_state);
            return;
        }
    }
}

