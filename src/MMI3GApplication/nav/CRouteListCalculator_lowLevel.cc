/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CManeuverWayC1Ev=0x08227294 _ZN16CManeuverSectionC1ERKS_=0x08213fd4 _ZN18CWayStreamIteratorC1EPK15CRoutePositionsi=0x0822ab78 _ZN18CWayStreamIteratorD1Ev=0x0822a778 */
#include "CNavTrace.h"

extern const CNavTraceChannel calculatorTrace __asm__("d_09b9e804");
extern const CNavTraceChannel calculatorErrorTrace __asm__("d_09b9e814");
extern const char s_calculate[] __asm__("s_09422fc0");
extern const char s_cancelled[] __asm__("s_09422fec");
extern const char s_sendFailed[] __asm__("s_09423020");

struct CTripDefinition {
    int m_values[247];
};

class CManeuverSection {
public:
    CManeuverSection();
    CManeuverSection(const CManeuverSection &section);
    int getLane() const __asm__("FUN_08214716");

private:
    int m_values[7];
};

class CRoutePositions : public CManeuverSection {
public:
    int isRoute() __asm__("FUN_08228d22");
    int isTrip() __asm__("FUN_081fd09a");
    int getExit() __asm__("FUN_08224092");
    int getLevel() __asm__("FUN_082240a2");
    int getStartWay() __asm__("FUN_08229134");
    int getEndWay() __asm__("FUN_08229168");
    int getTripDefinition(CTripDefinition *trip) __asm__("FUN_0822896c");
};

class CManeuverWay {
public:
    CManeuverWay();

private:
    int m_values[12];
};

class CWayStreamIterator {
public:
    CWayStreamIterator(const CRoutePositions *positions, int mode);
    ~CWayStreamIterator();

    int isValid() __asm__("FUN_0821c06c");
    int getWay() __asm__("FUN_0821c008");
    int getExit() __asm__("FUN_0821c02c");
    int getLevel(unsigned short offset) __asm__("FUN_0821c04a");
    int getCount() __asm__("FUN_0822a9c0");
    void seekTo(int index) __asm__("FUN_0822aa54");
    void restart() __asm__("FUN_0822a950");

private:
    int m_values[1620];
};

class CManeuver {
public:
    virtual void v0();
    virtual void v1();
    virtual void setSection(CManeuverSection section);
    void setLast(int isLast) __asm__("FUN_0821bf68");
    void setFollowing(int hasFollowing) __asm__("FUN_0821bf8c");
    void clearLinks() __asm__("FUN_082226e0");
    void setTurn(int way, int distance, int exit, int level) __asm__("FUN_08222ba4");
    void init(char type, int way, int distance, int exit, int level, const CManeuverWay &name, int lane)
        __asm__("FUN_082229dc");
};

class ICalcResultReceiver;

void getLinks(int way, int *start, int *end) __asm__("FUN_08223d18");

class CRouteListCalculator {
public:
    int calculateLowLevel(ICalcResultReceiver *receiver, CRoutePositions &positions, int isLast)
        __asm__("FUN_08225560");
    void updateManeuver(CManeuver *maneuver, const CRoutePositions &positions) __asm__("FUN_08225408");
    int send(ICalcResultReceiver *receiver, const CTripDefinition *trip, CRoutePositions *positions, int isPrevious)
        __asm__("FUN_082241e8");
    CManeuver *getFollowing() __asm__("FUN_082240cc");

private:
    int m_value;
    int m_values[3510];
    int m_isCancelled;
};

int CRouteListCalculator::calculateLowLevel(ICalcResultReceiver *receiver, CRoutePositions &positions, int isLast)
{
    navTrace(calculatorTrace, s_calculate);
    if (m_isCancelled) {
        navTrace(calculatorTrace, s_cancelled);
        return 0;
    }
    int isSent = 0;
    getFollowing()->setSection(positions);
    int exit = m_value;
    int level = m_value;
    int lastExit = m_value;
    int lastLevel = m_value;
    int way = 0;
    int lastWay = 0;
    if (positions.isRoute()) {
        CWayStreamIterator iterator(&positions, 0);
        if (iterator.isValid()) {
            iterator.restart();
            way = iterator.getWay();
            int start = 0;
            int end = 0;
            getLinks(way, &start, &end);
            exit = iterator.getExit();
            exit += start;
            level = iterator.getLevel(63) + end;
            lastExit = 0;
            lastLevel = 0;
            iterator.seekTo(iterator.getCount() - 1);
            lastWay = iterator.getWay();
        }
    } else if (positions.isTrip()) {
        exit = positions.getExit();
        level = positions.getLevel();
        lastExit = 0;
        lastLevel = 0;
        way = positions.getStartWay();
        lastWay = positions.getEndWay();
    }
    updateManeuver(getFollowing(), positions);
    getFollowing()->setLast(isLast);
    getFollowing()->setFollowing(isLast ^ 1);
    getFollowing()->init(1, way, -1, exit, level, CManeuverWay(), positions.getLane());
    getFollowing()->setTurn(lastWay, -1, lastExit, lastLevel);
    CTripDefinition trip;
    positions.getTripDefinition(&trip);
    if (send(receiver, &trip, &positions, 1))
        isSent = 1;
    getFollowing()->clearLinks();
    if (!isSent) {
        navTrace(calculatorErrorTrace, s_sendFailed);
        return 0;
    }
    return 1;
}
