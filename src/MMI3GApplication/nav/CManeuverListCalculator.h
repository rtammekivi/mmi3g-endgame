#ifndef CMANEUVERLISTCALCULATOR_H
#define CMANEUVERLISTCALCULATOR_H

#pragma interface

#include "CRouteSegmentList.h"

struct SManeuverCrossing {
    const int *road() const __asm__("FUN_0821e91c");

    int m_0[66];
};

struct SManeuverPosition {
    int m_longitude;
    int m_latitude;
    int m_8;
    int m_12;
    int m_16;
};

struct SManeuverPoint {
    int m_index;
    int m_link;
    int m_segment[7];
    SManeuverPosition m_position;
    short m_56;
    char m_isReverse;
    char m_59[5];
    int m_distance;
};

class CListManeuver {
public:
    void complete() __asm__("FUN_0822062c");
    int isValid() const __asm__("FUN_0821e930");
    int isHidden() const __asm__("FUN_0828b52c");
    int isLast() const __asm__("FUN_0828b5bc");

    char m_0[660];
    short m_number;
    char m_662[806];
    SManeuverPoint m_point;
    SManeuverCrossing m_exit;
    int m_1800[4];
    SManeuverCrossing m_entry;
    char m_signTexts[1168];
    int m_first;
    int m_last;
    int m_3256;
    SManeuverPoint m_start;
    SManeuverPoint m_end;
    int m_length;
};

class CManeuverRouteList : public CRouteSegmentList {
public:
    CManeuverRouteList(const CHRISegmentId &id = CHRISegmentId());
    virtual ~CManeuverRouteList();

    void setText(const CRouteText &text) __asm__("FUN_0821f4d4");
    void setPosition(const void *position) __asm__("FUN_0821f4ec");

    CListManeuver m_maneuver;
};

class CManeuverRouteLists {
public:
    ~CManeuverRouteLists();

    CManeuverRouteList *current() __asm__("FUN_0821f508");
    CManeuverRouteList *previous() __asm__("FUN_0821f526");

private:
    enum { eLists = 2 };

    CManeuverRouteList m_lists[eLists];
    int m_current;
};

struct SManeuverState {
    int m_0[4];
    int m_index;
};

struct SManeuverResult {
    int m_0[16];
    SManeuverState m_state;
};

class CManeuverSearch {
public:
    int find(int *position, int index, int *options, CListManeuver *maneuver) __asm__("FUN_082942bc");
    SManeuverResult *result() __asm__("FUN_0821f4c0");

private:
    int m_data[758];
};

struct SManeuverDestination {
    int m_0[20];
};

class CManeuverRoute {
public:
    int reset() __asm__("FUN_08298e0c");

private:
    int m_data[20520];
};

class CRouteWayHandle {
public:
    void assign(const void *way) __asm__("FUN_08eccb5c");
    int isInvalid() __asm__("FUN_08ecce40");

private:
    int m_data[222];
};

class CManeuverListCalculator {
public:
    void reset(const SRouteRequest *request) __asm__("FUN_0821f630");
    void updateSegment(CRouteIterator *iterator, CManeuverRouteList *list) __asm__("FUN_0821f6ac");
    int send(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way, const CRouteSegmentList *list)
        __asm__("FUN_0821f9ac");
    void sendPrevious(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821fa1c");
    void sendCurrent(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821fa78");
    int sendLast(CRouteListener *listener, const STripInfo *trip, const CHRIWay *way) __asm__("FUN_0821fad0");
    void setStart(int start, const CHRIWay *way) __asm__("FUN_0821fb84");
    void releaseDestination() __asm__("FUN_0821fba4");
    void setEnd(int end, const CHRIWay *way) __asm__("FUN_0821fbdc");
    int prepareCalculation(const SRouteRequest *request, CRouteListener *listener, STripInfo *trip)
        __asm__("FUN_0821fc10");
    int calculateManeuverList(const SRouteRequest *request, CRouteListener *listener) __asm__("FUN_0821fdbc");

private:
    enum { eRunning, eFinished, eFailed = 3, eListenerFull };
    enum { eTooLong = -16, eRetry = -25 };

    int isRunning() const { return m_resultsSent < m_maximum && m_causeOfBreak == eRunning; }
    CManeuverRouteList *current() { return m_lists.current(); }
    CManeuverRouteList *previous() { return m_lists.previous(); }

    CManeuverRouteLists m_lists;
    int m_resultsSent;
    int m_maximum;
    int m_causeOfBreak;
    int m_index;
    int m_lastIndex;
    int m_8088;
    int *m_destinationNumber;
    SManeuverDestination m_destination;
    int m_position[6];
    int m_options[7];
    CRouteWayHandle m_wayHandle;
    CManeuverRoute m_route;
    CManeuverSearch m_search;
    CRouteMessage m_message;
};

#endif
