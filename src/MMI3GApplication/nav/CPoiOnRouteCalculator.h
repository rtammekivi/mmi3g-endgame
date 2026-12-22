#ifndef CPOIONROUTECALCULATOR_H
#define CPOIONROUTECALCULATOR_H

#pragma interface

#include "CRouteSegmentList.h"

class CPoiRouteList : public CRouteSegmentList {
public:
    CPoiRouteList(const CHRISegmentId &id = CHRISegmentId());
    virtual ~CPoiRouteList();

    char *points() { return m_points; }

private:
    char m_632[3400];
    char m_points[16612];
};

class CPoiSearch {
public:
    CPoiSearch();

    int open(int option) __asm__("FUN_0822d73c");
    int seek(CRouteIterator *iterator, int index) __asm__("FUN_0822d58c");
    int find(int index, char *points, int isDetailed) __asm__("FUN_0822d8b0");

private:
    int m_data[3130];
};

class CPoiOnRouteCalculator {
public:
    CPoiOnRouteCalculator();
    ~CPoiOnRouteCalculator();

    CPoiRouteList *current() __asm__("FUN_0821bfb0");
    CPoiRouteList *previous() __asm__("FUN_0821bfd0");
    void reset(const SRouteRequest *request) __asm__("FUN_0821c0c8");
    void updateSegment(CRouteIterator *iterator, CRouteSegmentList *list) __asm__("FUN_0821c19c");
    void send(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way, const CRouteSegmentList *list)
        __asm__("FUN_0821c2c8");
    void sendPrevious(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821c338");
    void sendCurrent(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821c3b4");
    void sendLast(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821c40c");
    void setStart(int start, const CHRIWay *way) __asm__("FUN_0821c50c");
    void closeSearch() __asm__("FUN_0821c530");
    void setEnd(int end, const CHRIWay *way) __asm__("FUN_0821c558");
    void prepare(const SRouteRequest *request, CRouteListener *listener, STripInfo *trip) __asm__("FUN_0821c590");
    int calculatePoiOnRoute(const SRouteRequest *request, CRouteListener *listener) __asm__("FUN_0821c6dc");

private:
    enum { eLists = 2, ePositions = 4 };
    enum { eRunning, eFinished, eNoRoute, eFailed, eListenerFull };

    int isRunning() const { return m_resultsSent < m_maximum && m_causeOfBreak == eRunning; }

    CPoiRouteList m_lists[eLists];
    int m_current;
    int m_resultsSent;
    int m_maximum;
    int m_causeOfBreak;
    int m_index;
    int m_lastIndex;
    int m_isCancelled;
    CRouteMessage m_message;
    int m_47228[9];
    CPoiSearch *m_search;
    int m_options;
};

#endif
