/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CManeuverWayC1Ev=0x08227294 memcpy=0x08049910 */
#pragma interface
#include "CNavTrace.h"

extern const CNavTraceChannel calculatorTrace __asm__("d_09b9e804");
extern const char s_calculate[] __asm__("s_094230cc");
extern const char s_noEndInfo[] __asm__("s_094230f8");
extern const char s_noInfo[] __asm__("s_09423138");
extern const char s_finished[] __asm__("s_09423180");
extern const int usesEndWay __asm__("d_09424874");

struct CTripDefinition;
class ICalcResultReceiver;

class CRoutePositions {
public:
    int isExpanded() __asm__("FUN_08228ad4");
    int isTrip() __asm__("FUN_08228d38");
    int getEndWay() __asm__("FUN_08229168");
    int getEndIndex() __asm__("FUN_08229328");
};

struct CRouteListRequest {
    int m_values[1040];
    CRoutePositions *m_positions;
};

struct CManeuverPoints {
    int m_way;
    int m_values[13];
};

struct CManeuverPosition {
    int m_values[3];
    CManeuverPoints m_points;
};

class CManeuverWay {
public:
    CManeuverWay();
    void clear() __asm__("FUN_08227304");

private:
    int m_values[12];
};

class CWayStreamIterator {
public:
    int isValid() __asm__("FUN_0821c06c");
    int isReadable() __asm__("FUN_082240e4");
    int getWay() __asm__("FUN_0821c008");
    int getIndex() __asm__("FUN_0821bff4");
    void seekTo(int index) __asm__("FUN_0822aa54");
    CWayStreamIterator &operator++() __asm__("FUN_0822ac30");
};

class CManeuverWays;

class CManeuver {
public:
    const CManeuverWay &getRoad() __asm__("FUN_0821e95c");
    void append(const CManeuverWay &road) __asm__("FUN_08224050");
    CManeuverWays &getWays() { return *(CManeuverWays *)(m_values + 61); }

private:
    int m_values[1000];
};

class CWayFlagReader {
public:
    bool read(const CManeuverPosition &source, const CManeuverWay &road, CManeuverWays &target)
        __asm__("FUN_082270cc");

private:
    int m_values[8];
};

int readManeuverWay(int way, int isReverse, const CManeuverPosition *position) __asm__("FUN_082731bc");
int getWayShape(const CManeuverPoints &points, CManeuverWay *way, int isShort, int isLong,
                const CManeuverWay &other = CManeuverWay()) __asm__("FUN_0822384c");
int isSameRoad(const CManeuverWay &road, const CManeuverWay &other) __asm__("FUN_082274c4");

inline int isOptionSet(int options, int option)
{
    return (options & option) != 0;
}

enum { CALCULATION_RUNNING, CALCULATION_DONE, CALCULATION_FAILED, CALCULATION_LAST, CALCULATION_CANCELLED };

class CRouteListCalculator {
public:
    bool calculateHighLevel(const CRouteListRequest &request, ICalcResultReceiver &receiver, CWayStreamIterator &iterator,
                            const CTripDefinition &trip, CRoutePositions &positions) __asm__("FUN_08225b38");

private:
    void setStartingPoint(const CRouteListRequest &request, CWayStreamIterator &iterator,
                          const CManeuverPosition &position, CRoutePositions *positions) __asm__("FUN_08225914");
    void clearTimes() __asm__("FUN_08224150");
    void updateAttributes(const CManeuverPosition &previous, const CManeuverPosition &next) __asm__("FUN_08225260");
    bool isSameCountry(const CManeuverPoints &previous, const CManeuverPoints &next) __asm__("FUN_082241ac");
    bool combineSameRoad(const CManeuverWay &road, const CManeuverWay &next, CWayStreamIterator &iterator,
                         const CManeuverPosition &previous, const CManeuverPosition &position) __asm__("FUN_0822511c");
    int isManeuver(const CManeuverWay &road, const CManeuverWay &next, CWayStreamIterator &iterator,
                   const CManeuverPosition &previous, const CManeuverPosition &position) __asm__("FUN_08224f68");
    bool combine(const CManeuverWay &road, const CManeuverWay &next, CWayStreamIterator &iterator,
                 const CManeuverPosition &previous, const CManeuverPosition &position) __asm__("FUN_08224ee4");
    void sendJunction(const CRouteListRequest &request, ICalcResultReceiver &receiver, CWayStreamIterator &iterator,
                      const CTripDefinition &trip, CRoutePositions &positions, const CManeuverWay &road,
                      const CManeuverWay &next, const CManeuverPosition &previous, const CManeuverPosition &position)
        __asm__("FUN_08224584");
    void startTurn(const CRouteListRequest &request, ICalcResultReceiver &receiver, CWayStreamIterator &iterator,
                   const CTripDefinition &trip, const CManeuverWay &road, const CManeuverPosition &previous,
                   const CManeuverPosition &position) __asm__("FUN_0822446c");
    CManeuver *getCurrent() __asm__("FUN_082240b4");
    int isRunning() const { return m_count < m_maximum && !m_state; }

    int m_value;
    int m_options;
    int m_values[2017];
    int m_last;
    short m_count;
    int m_state;
    int m_value2;
    int m_maximum;
    int m_values2[1487];
    int m_isCancelled;
    CWayFlagReader m_reader;
};

bool CRouteListCalculator::calculateHighLevel(const CRouteListRequest &request, ICalcResultReceiver &receiver,
                                              CWayStreamIterator &iterator, const CTripDefinition &trip,
                                              CRoutePositions &positions)
{
    int way = 0;
    navTrace(calculatorTrace, s_calculate);
    CManeuverPosition next;
    CManeuverWay name;
    CManeuverPosition previous;
    setStartingPoint(request, iterator, previous, request.m_positions);
    int index = -1;
    if (usesEndWay && positions.isExpanded() && !positions.isTrip()) {
        CManeuverPosition last;
        int way = positions.getEndWay();
        if (readManeuverWay(way & 0xffff7ffe, way & 1, &last)) {
            navTrace(calculatorTrace, s_noEndInfo, way);
            m_state = CALCULATION_FAILED;
        } else {
            CManeuverPosition end;
            end.m_points.m_way = 0;
            iterator.seekTo(positions.getEndIndex());
            startTurn(request, receiver, iterator, trip, CManeuverWay(), last, end);
            m_state = CALCULATION_DONE;
        }
        index = -1;
    }
    int steps = 0;
    while (isRunning()) {
        name.clear();
        if (index > m_last) {
            m_state = CALCULATION_DONE;
            continue;
        }
        if (m_isCancelled) {
            clearTimes();
            m_state = CALCULATION_CANCELLED;
            continue;
        }
        if (!iterator.isValid()) {
            clearTimes();
            m_state = CALCULATION_FAILED;
            continue;
        }
        steps++;
        if (!(steps & 15) && !iterator.isReadable()) {
            clearTimes();
            m_state = CALCULATION_FAILED;
            continue;
        }
        way = (++iterator).getWay();
        index = iterator.getIndex();
        next.m_points.m_way = 0;
        if (way && readManeuverWay(way & 0xffff7ffe, way & 1, &next)) {
            navTrace(calculatorTrace, s_noInfo, way);
            continue;
        }
        const CManeuverWay &road = getCurrent()->getRoad();
        updateAttributes(previous, next);
        if (way && __builtin_expect(index <= m_last, 1)) {
            if (isSameCountry(previous.m_points, next.m_points))
                getWayShape(next.m_points, &name, isOptionSet(m_options, 2048), isOptionSet(m_options, 16384), road);
            else
                getWayShape(next.m_points, &name, isOptionSet(m_options, 2048), isOptionSet(m_options, 16384));
            if (combineSameRoad(road, name, iterator, previous, next)) {
                previous = next;
                continue;
            }
            if (isManeuver(road, name, iterator, previous, next)) {
                sendJunction(request, receiver, iterator, trip, positions, road, name, previous, next);
                previous = next;
                continue;
            }
            if (isSameRoad(name, road)) {
                getCurrent()->append(name);
            } else if (combine(road, name, iterator, previous, next)) {
                previous = next;
                continue;
            } else {
                sendJunction(request, receiver, iterator, trip, positions, road, name, previous, next);
            }
        } else {
            m_reader.read(previous, getCurrent()->getRoad(), getCurrent()->getWays());
            startTurn(request, receiver, iterator, trip, road, previous, next);
            m_state = CALCULATION_DONE;
        }
        previous = next;
    }
    navTrace(calculatorTrace, s_finished, m_count, m_state);
    return (m_state == CALCULATION_DONE) | (m_state == CALCULATION_LAST);
}
