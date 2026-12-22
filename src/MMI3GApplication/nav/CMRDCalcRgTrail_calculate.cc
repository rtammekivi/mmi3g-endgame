/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 _ZN13CManeuverTurnC1Ev=0x08213d3c _ZN9CManeuverC1ERK13CManeuverTurn=0x082227f8 _ZN9CManeuverD1Ev=0x08222648 memcpy=0x08049910 */
#include "CManeuver.h"
#include "CWayPosition.h"

struct CTripDefinition {
    int m_values[247];
};

class CWay {
public:
    bool getTripDefinition(CTripDefinition *trip) __asm__("FUN_0822896c");
};

struct CTrailInput {
    int m_header[1040];
    CWay *m_way;
};

struct CTrailJob {
    int m_values[10];
};

class CTrailTarget {
public:
    void setManeuver(CManeuver *maneuver, const CTripDefinition *trip, CWay *way) __asm__("FUN_082220a8");
    void *getResult() __asm__("FUN_0821bf9e");
};

class ICalcResultReceiver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int send(void *result);
};

struct CTrailElement {
    int m_value;
    CWayPoint m_point;
    int m_values[2];
};

class CMRDCalcRgTrail {
public:
    void calculate(CTrailInput *input, ICalcResultReceiver *receiver, const CTrailJob &begin, const CTrailJob &end)
        __asm__("FUN_0822f0b0");
    void initIteration(CTrailJob &job, const CTrailJob &end) __asm__("FUN_0822ef54");
    void advance(CTrailJob &job, const CTrailJob &end) __asm__("FUN_0822ee88");

private:
    int m_values[2];
    int m_state;
    int m_maneuver;
    CTrailTarget *m_target;
    CTrailElement m_previous;
    CTrailElement m_current;
    CTrailElement m_next;
    int m_index;
    int m_isFirst;
    int m_isLast;
    int m_isReverse;
};

void CMRDCalcRgTrail::calculate(CTrailInput *input, ICalcResultReceiver *receiver, const CTrailJob &begin,
                                const CTrailJob &end)
{
    CTrailJob job = m_isReverse ? end : begin;
    if (m_isReverse)
        job = end;
    else
        job = begin;
    CTripDefinition trip;
    input->m_way->getTripDefinition(&trip);
    initIteration(job, end);
    while (!m_state) {
        CManeuver maneuver;
        if (m_isReverse) {
            maneuver.setLast(m_isFirst);
            maneuver.setLength(m_isLast);
            maneuver.setWay(5, m_index, (const CManeuverPoint &)CWayPosition(m_next.m_point),
                            (const CManeuverPoint &)CWayPosition(m_current.m_point),
                            (const CManeuverPoint &)CWayPosition(m_previous.m_point), 0, m_isReverse);
            if (m_isLast)
                m_state = 1;
        } else {
            maneuver.setLength(m_isFirst);
            maneuver.setLast(m_isLast);
            maneuver.setWay(5, m_index, (const CManeuverPoint &)CWayPosition(m_current.m_point),
                            (const CManeuverPoint &)CWayPosition(m_next.m_point),
                            (const CManeuverPoint &)CWayPosition(m_previous.m_point), 0, m_isReverse);
            if (m_isLast)
                m_state = 1;
        }
        m_target->setManeuver(&maneuver, &trip, input->m_way);
        if (receiver->send(m_target->getResult()) == -1) {
            m_state = 3;
            break;
        }
        advance(job, end);
    }
}
