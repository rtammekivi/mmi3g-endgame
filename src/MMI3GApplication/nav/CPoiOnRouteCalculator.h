#ifndef CPOIONROUTECALCULATOR_H
#define CPOIONROUTECALCULATOR_H

#pragma interface

#include "CHRISegmentId.h"
#include "STripInfo.h"

class CHRIWay;
class CRouteLink;

class CRouteText {
public:
    CRouteText();

private:
    int m_data[12];
};

class CRouteList {
public:
    CRouteList();
    virtual ~CRouteList();
    virtual void setId(const CHRISegmentId &id);

    void init(const CHRISegmentId &id) __asm__("FUN_0822c2d8");
    void clear() __asm__("FUN_082226e0");
    void setContinued(int isContinued) __asm__("FUN_0821bf68");
    void setFirst(int isFirst) __asm__("FUN_0821bf7a");
    void setLast(int isLast) __asm__("FUN_0821bf8c");
    int hasEntries() const __asm__("FUN_082229b0");
    void addLink(int type, const CRouteLink *link, int index, int distance, int time, const CRouteText *text, int road)
        __asm__("FUN_082229dc");
    void addPosition(const CRouteLink *link, int index, int distance, int time) __asm__("FUN_08222ba4");

    char *points() { return m_points; }

private:
    char m_4[4028];
    char m_points[16612];
};

class CRouteIterator {
public:
    CRouteIterator(const CHRIWay *way, int option);
    ~CRouteIterator();

    void seek(int index) __asm__("FUN_0822aa54");
    int next() __asm__("FUN_0822ac30");
    int index() const __asm__("FUN_0821bff4");
    const CRouteLink *link() const __asm__("FUN_0821c008");
    const int *segment() const __asm__("FUN_0821c01c");
    int distance() const __asm__("FUN_0821c02c");
    int time(int option) const __asm__("FUN_0821c04a");
    int isValid() const __asm__("FUN_0821c06c");

private:
    int m_data[1620];
};

class CRouteMessage {
public:
    void init(const void *selection, const int &option) __asm__("FUN_08222240");
    void fill(const CRouteList *list) __asm__("FUN_082220a8");
    const char *data() const __asm__("FUN_0821bf9e");

private:
    int m_data[1478];
};

class CRouteListener {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual int send(const char *data);

    void begin() __asm__("FUN_08222e2c");
    void setKind(int kind) __asm__("FUN_08222e48");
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

struct SPoiRequest {
    char m_0[4160];
    CHRIWay *m_way;
    int m_4164;
    int m_start;
    int m_end;
    int m_4176;
    int m_maximum;
    int m_4184;
    int m_selection[1];
};

class CPoiOnRouteCalculator {
public:
    CPoiOnRouteCalculator();
    ~CPoiOnRouteCalculator();

    CRouteList *current() __asm__("FUN_0821bfb0");
    CRouteList *previous() __asm__("FUN_0821bfd0");
    void reset(const SPoiRequest *request) __asm__("FUN_0821c0c8");
    void updateSegment(CRouteIterator *iterator, CRouteList *list) __asm__("FUN_0821c19c");
    void send(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way, const CRouteList *list)
        __asm__("FUN_0821c2c8");
    void sendPrevious(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821c338");
    void sendCurrent(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821c3b4");
    void sendLast(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821c40c");
    void setStart(int start, const CHRIWay *way) __asm__("FUN_0821c50c");
    void closeSearch() __asm__("FUN_0821c530");
    void setEnd(int end, const CHRIWay *way) __asm__("FUN_0821c558");
    void prepare(const SPoiRequest *request, CRouteListener *listener, STripInfo *trip) __asm__("FUN_0821c590");
    int calculatePoiOnRoute(const SPoiRequest *request, CRouteListener *listener) __asm__("FUN_0821c6dc");

private:
    enum { eLists = 2, ePositions = 4 };
    enum { eRunning, eFinished, eNoRoute, eFailed, eListenerFull };

    int isRunning() const { return m_resultsSent < m_maximum && m_causeOfBreak == eRunning; }

    CRouteList m_lists[eLists];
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
