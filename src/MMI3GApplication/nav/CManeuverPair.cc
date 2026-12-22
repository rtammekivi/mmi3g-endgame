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

extern const unsigned short offsetType __asm__("d_09424870");

struct CTurnWay {
    int m_values[3];
    int m_way;
};

struct CTurnRoad {
    int m_values[3];
    int m_way;
    char m_values2[50];
    char m_isReverse;
};

struct CTurnInfo {
    int m_values[3];
    int m_isRoundabout;
    int m_values2[10];
    int m_exit;
    int m_type;
};

class CManeuverRoad {
public:
    int isValid() __asm__("FUN_082274a0");
};

class CManeuverSource {
public:
    int getDistance() __asm__("FUN_0821bff4");
    int getExit() __asm__("FUN_0821c02c");
    int getType(unsigned short offset) __asm__("FUN_0821c04a");
};

int findOtherWay(int way) __asm__("FUN_08223bdc");
bool isSameRoad(const CManeuverRoad &road, CManeuver *next) __asm__("FUN_082274c4");
bool isSameRoad(const CManeuverRoad &road, const CManeuverRoad &other) __asm__("FUN_082274c4");
bool isConnected(int way, int other) __asm__("FUN_08223c9c");

class CManeuverPair {
public:
    void clearTimes() __asm__("FUN_08224150");
    bool replaceCurrent(CManeuver *next) __asm__("FUN_082247c0");
    bool appendToCurrent(CManeuver *next) __asm__("FUN_08224e88");
    bool isSameTurn(int first, CManeuver *next, int second, int distance, int time) __asm__("FUN_08224970");
    bool isSameWay(int first, CManeuver *next, int second, int distance, int time) __asm__("FUN_08224be4");
    bool combineSameRoad(const CManeuverRoad &road, CManeuver *next, int distance, int time, const CTurnWay *way)
        __asm__("FUN_0822511c");
    void startTurn(int type, int event, CManeuverSource *source, int distance, CManeuver *next, const CTurnRoad *road,
                   const CTurnInfo *info) __asm__("FUN_0822446c");
    void send(int type, int event, int distance, CManeuver *next) __asm__("FUN_0822430c");
    int hasFlag(unsigned int flag) const { return (m_flags & flag) != 0; }
    bool combine(int first, CManeuver *next, int second, int distance, int time) __asm__("FUN_08224ee4");
    CManeuver *getCurrent() __asm__("FUN_082240b4");
    CManeuver *getFollowing() __asm__("FUN_082240cc");

private:
    int m_value;
    unsigned int m_flags;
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

bool CManeuverPair::combineSameRoad(const CManeuverRoad &road, CManeuver *next, int distance, int time,
                                    const CTurnWay *way)
{
    if (hasFlag(256)) {
        if (getFollowing()->isValid() && getCurrent()->isValid()) {
            int other = findOtherWay(way->m_way);
            if (isSameRoad(road, next) && isConnected(getCurrent()->getOtherWay(), other)) {
                if (isSameRoad(road, getFollowing()->getRoad()) &&
                    isConnected(getFollowing()->getOtherWay(), getCurrent()->getOtherWay())) {
                    replaceCurrent(next);
                    return true;
                }
                appendToCurrent(next);
                return true;
            }
        }
    }
    return false;
}

void CManeuverPair::startTurn(int type, int event, CManeuverSource *source, int distance, CManeuver *next,
                              const CTurnRoad *road, const CTurnInfo *info)
{
    if (!getCurrent()->getRoad().isValid())
        getCurrent()->append(next);
    if (info->m_isRoundabout) {
        CManeuver *current = getCurrent();
        int turn = road->m_way | (road->m_isReverse == 1);
        current->setTurn(turn, source->getDistance() - 1, source->getExit() + info->m_exit,
                         source->getType(offsetType) + info->m_type);
    } else {
        CManeuver *current = getCurrent();
        int turn = road->m_way | (road->m_isReverse == 1);
        current->setTurn(turn, source->getDistance() - 1, 0, 0);
    }
    send(type, event, distance, next);
}
