/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN6CWayIdC1Ev=0x0820827c __fpscr_values=0x09a61230 */
#include "CWayPosition.h"
#include "CNavTrace.h"

class CWayInfoTime {
public:
    void clear() __asm__("FUN_08213cfc");

private:
    int m_values[7];
};

class CRouteStart {
public:
    void clear() __asm__("FUN_0822b638");
    void setPosition(int from, int to, int type) __asm__("FUN_08228410");
    void setSegment(int from, int to, int type) __asm__("FUN_08228424");
};

class CRouteStartVector {
public:
    void init(int way, int time, int type, int to, int from) __asm__("FUN_08228bcc");
    void prepare() __asm__("FUN_0822871c");
    int isReady() __asm__("FUN_08228bac");
    void setLength(int length, int time) __asm__("FUN_08228510");
    void readWay() __asm__("FUN_082284f8");

private:
    int m_values[11];
    int m_time;
    int m_values2[4];
    int m_state;
    int m_value;
    CWayInfoTime m_first;
    CWayInfoTime m_second;
    CRouteStart m_start;
};

void CRouteStartVector::init(int way, int time, int type, int to, int from)
{
    prepare();
    isReady();
    m_time = time;
    m_state = 0;
    m_first.clear();
    m_second.clear();
    if (way != -1) {
        m_start.clear();
        m_start.setPosition(from, to, type);
        readWay();
    } else {
        m_start.setPosition(from, to, type);
        m_start.setSegment(from, to, type);
        setLength(1, 1);
    }
}

extern const CNavTraceChannel calculatorTrace __asm__("d_09b9e804");
extern const char s_computeLength[] __asm__("s_09423038");

class CWayId {
public:
    CWayId();
    int isValid() const __asm__("FUN_0820e15e");

private:
    int m_values[3];
};

struct CRouteStartData {
    int m_values[4];
    CWayPoint m_points[1];
    int m_values2[7];
    int m_length;
    int m_time;
};

int getPointIndex(const CWayId *way, const CWayPoint *points) __asm__("FUN_0827c6ac");

class CRoutePositions {
public:
    void getEnds(CWayId *start, CWayId *end) __asm__("FUN_0822925c");
};

class CRouteListCalculator {
public:
    void computeLenEtaOfStartVector(CRoutePositions *positions, const CRouteStartData &data, int *length, int *time)
        __asm__("FUN_0822583c");
};

void CRouteListCalculator::computeLenEtaOfStartVector(CRoutePositions *positions, const CRouteStartData &data,
                                                      int *length, int *time)
{
    CWayId start;
    CWayId end;
    *length = data.m_length;
    *time = data.m_time;
    positions->getEnds(&start, &end);
    if (end.isValid())
        *length = getPointIndex(&end, data.m_points);
    float factor = (float)*length / (float)data.m_length;
    *time = (int)((float)*time * factor + 0.5);
    navTrace(calculatorTrace, s_computeLength, data.m_length, data.m_time, *length, *time);
}

class CWaySource;

struct CPlotWayData {
    int getFirstWay() __asm__("FUN_08ecd0b8");
    int getNextWay() __asm__("FUN_08ecd28c");

    int m_values[222];
};

struct CWayEnds {
    CWayPoint m_start;
    int m_value;
    CWayPoint m_end;
    int m_values[10];
};

class CWayPositionList {
public:
    void append(const CWayPoint &point) __asm__("FUN_08209a70");
};

int initPlotWay(CWaySource *source, CPlotWayData *way) __asm__("FUN_0822889c");
int readScoutWay(int way, int segment, CWayEnds *ends) __asm__("FUN_082731a4");

class CWayPositionReader {
public:
    bool readPositions(CWaySource *source, CWayPositionList *positions) __asm__("FUN_08220c4c");
};

bool CWayPositionReader::readPositions(CWaySource *source, CWayPositionList *positions)
{
    bool isRead = true;
    CPlotWayData way;
    if (initPlotWay(source, &way)) {
        int id = way.getFirstWay();
        {
            CWayEnds ends;
            if (!readScoutWay(id & 0xffff7ffe, id & 1, &ends)) {
                positions->append(ends.m_start);
                positions->append(ends.m_end);
            }
        }
        while (id) {
            id = way.getNextWay();
            CWayEnds next;
            if (!readScoutWay(id & 0xffff7ffe, id & 1, &next))
                positions->append(next.m_end);
        }
    } else {
        isRead = false;
    }
    return isRead;
}
