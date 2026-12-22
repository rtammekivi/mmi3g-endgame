/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CManeuverWayC1Ev=0x08227294 _ZN16CManeuverSectionC1ERKS_=0x08213fd4 _ZN16CManeuverSectionC1Ev=0x08213d3c */
#include "CNavTrace.h"

extern const CNavTraceChannel calculatorTrace __asm__("d_09b9e804");
extern const char s_noInfo[] __asm__("s_09423088");
extern const unsigned short crossingOffset __asm__("d_09424870");

struct CRouteStartData {
    int m_values[3];
    int m_points[11];
    int m_length;
    int m_time;
};

struct CManeuverRequest {
    int m_values[1042];
    int m_start;
    int m_value;
    char m_level;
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
    bool isCurrentSegment() __asm__("FUN_08228a5c");
};

class CManeuverWay {
public:
    CManeuverWay();

private:
    int m_values[12];
};

class CManeuverIterator {
public:
    int getWay() __asm__("FUN_0821c008");
    int getExit() __asm__("FUN_0821c02c");
    int getLevel(unsigned short offset) __asm__("FUN_0821c04a");
    void seekTo(int index) __asm__("FUN_0822aa54");
    void restart() __asm__("FUN_0822a950");
};

class CManeuver {
public:
    virtual void v0();
    virtual void v1();
    virtual void setSection(CManeuverSection section);
    void setLength(int length) __asm__("FUN_0821bf7a");
    void init(char type, int way, int distance, int exit, int level, const CManeuverWay *name, int lane)
        __asm__("FUN_082229dc");
};

int readWayInfo(int way, int isReverse, const CRouteStartData *data) __asm__("FUN_082731bc");
int getWayShape(const int *points, CManeuverWay *way, int isShort, int isLong,
                const CManeuverWay &other = CManeuverWay()) __asm__("FUN_0822384c");

inline int isOptionSet(int options, int option)
{
    return (options & option) != 0;
}

class CRouteListCalculator {
public:
    void setStartingPoint(const CManeuverRequest *request, CManeuverIterator *iterator, const CRouteStartData &data,
                          CRoutePositions &positions) __asm__("FUN_08225914");
    void computeLenEtaOfStartVector(CRoutePositions *positions, const CRouteStartData &data, int *length, int *time)
        __asm__("FUN_0822583c");
    CManeuver *getCurrent() __asm__("FUN_082240b4");
    CManeuver *getFollowing() __asm__("FUN_082240cc");

private:
    int m_value;
    int m_options;
};

void CRouteListCalculator::setStartingPoint(const CManeuverRequest *request, CManeuverIterator *iterator,
                                            const CRouteStartData &data, CRoutePositions &positions)
{
    int way;
    int distance = 0;
    if (request->m_start != -1) {
        iterator->seekTo(request->m_start);
        way = iterator->getWay();
        distance = request->m_start;
    } else {
        iterator->restart();
        way = iterator->getWay();
    }
    if (!way)
        return;
    if (readWayInfo(way & 0xffff7ffe, way & 1, &data)) {
        navTrace(calculatorTrace, s_noInfo, way);
        return;
    }
    CManeuverWay name;
    getWayShape(data.m_points, &name, isOptionSet(m_options, 2048), isOptionSet(m_options, 16384));
    getCurrent()->setSection(positions);
    int length = data.m_length;
    int time = data.m_time;
    if (!distance && !positions.isCurrentSegment())
        computeLenEtaOfStartVector(&positions, data, &length, &time);
    getCurrent()->init(request->m_level, way, distance, iterator->getExit() + length,
                       iterator->getLevel(crossingOffset) + time, &name, positions.getLane());
    getCurrent()->setLength(1);
    getFollowing()->setSection(CManeuverSection());
}
