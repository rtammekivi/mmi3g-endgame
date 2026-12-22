/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CManeuverTurnC1Ev=0x08213d3c _ZN14CManeuverPointC1ERK14CTrailPosition=0x08208290 _ZN9CManeuverC1ERK13CManeuverTurn=0x082227f8 _ZN9CManeuverD1Ev=0x08222648 memcpy=0x08049910 */
#include "CManeuver.h"
#include "CWayIterator.h"
#include "CWayPosition.h"

struct CTrailPosition {
    CWayPoint m_point;
    int m_values[4];
};

struct CTrailInput;

class CTrailTarget {
public:
    void setManeuver(CManeuver *maneuver) __asm__("FUN_082221b0");
    void *getResult() __asm__("FUN_0821bf9e");
};

class ICalcResultReceiver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int send(void *result);
};

class CMRDCalcTrail {
public:
    CWayIterator calculate(CTrailInput *input, ICalcResultReceiver *receiver, const CWayIterator &begin,
                           const CWayIterator &end) __asm__("FUN_0822ea9c");
    void initIteration(CWayIterator &iterator, const CWayIterator &end) __asm__("FUN_0822e9bc");
    void advance(CWayIterator &iterator, const CWayIterator &end) __asm__("FUN_0822e934");

private:
    int m_values[2];
    int m_state;
    int m_maneuver;
    CTrailTarget *m_target;
    CTrailPosition m_previous;
    CTrailPosition m_current;
    CTrailPosition m_next;
    int m_index;
    int m_isFirst;
    int m_isLast;
};

CWayIterator CMRDCalcTrail::calculate(CTrailInput *input, ICalcResultReceiver *receiver, const CWayIterator &begin,
                                      const CWayIterator &end)
{
    CWayIterator iterator = begin;
    initIteration(iterator, end);
    while (!m_state) {
        CManeuver maneuver;
        maneuver.setWay(5, m_index, m_current, m_next, m_previous, 0, 0);
        maneuver.setLength(m_isFirst);
        if (m_isLast) {
            maneuver.setLast(1);
            m_state = 1;
        }
        m_target->setManeuver(&maneuver);
        if (receiver->send(m_target->getResult()) == -1) {
            m_state = 3;
            break;
        }
        advance(iterator, end);
    }
    return iterator;
}
