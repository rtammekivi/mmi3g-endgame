/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CManeuverTurnC1Ev=0x08213d3c */
#pragma interface
#include "CNavTrace.h"
#include "CManeuver.h"

extern const char s_combineError[] __asm__("s_09422f84");

void traceError(int channel, const char *format, ...) __asm__("FUN_08e832b0");

class CManeuverSlots {
public:
    void reset() __asm__("FUN_0822478c");

private:
    int m_values[4];
};

class CManeuverPair {
public:
    void clearTimes() __asm__("FUN_08224150");
    bool replaceCurrent(CManeuver *next) __asm__("FUN_082247c0");
    bool appendToCurrent(CManeuver *next) __asm__("FUN_08224e88");
    bool isSameTurn(int first, CManeuver *next, int second, int distance, int time) __asm__("FUN_08224970");
    bool isSameWay(int first, CManeuver *next, int second, int distance, int time) __asm__("FUN_08224be4");
    bool combine(int first, CManeuver *next, int second, int distance, int time) __asm__("FUN_08224ee4");
    CManeuver *getCurrent() __asm__("FUN_082240b4");
    CManeuver *getFollowing() __asm__("FUN_082240cc");

private:
    int m_values[2];
    CManeuverSlots m_slots;
};

void CManeuver::setTurn(int turn, int angle, int exit, int roundabout)
{
    m_turn = turn;
    m_info.m_angle = angle;
    if (exit < 0)
        m_exit = -1;
    else
        m_exit = exit;
    m_roundabout = roundabout;
}

void CManeuverPair::clearTimes()
{
    getCurrent()->setTime(CManeuverTurn());
    getFollowing()->setTime(CManeuverTurn());
}

bool CManeuverPair::replaceCurrent(CManeuver *next)
{
    m_slots.reset();
    getCurrent()->setTurn(0, -1, -1, -1);
    getCurrent()->append(next);
    return true;
}

bool CManeuverPair::appendToCurrent(CManeuver *next)
{
    if (getCurrent()->isInvalid()) {
        traceError(0, s_combineError);
        return false;
    }
    getCurrent()->append(next);
    return true;
}

bool CManeuverPair::combine(int first, CManeuver *next, int second, int distance, int time)
{
    if (isSameTurn(first, next, second, distance, time)) {
        replaceCurrent(next);
        return true;
    }
    if (isSameWay(first, next, second, distance, time)) {
        appendToCurrent(next);
        return true;
    }
    return false;
}
