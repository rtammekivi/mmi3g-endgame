#ifndef NAV_CRGIPD_H
#define NAV_CRGIPD_H

#pragma interface

#include "segmentPosition.h"

extern "C" void *memset(void *s, int c, unsigned int n);

struct SPositionCandidate {
    int m_twid;
    signed char m_direction;
    signed char m_isAvailable;
    char m_6[2];
    int m_offset;
    int m_12;
    char m_16[20];
};

struct SPositionMessage {
    SPositionMessage() { memset(this, 0, sizeof(*this)); }

    signed char m_kind;
    signed char m_source;
    signed char m_quality;
    char m_3;
    int m_counter;
    int m_8;
    short m_count;
    short m_speed;
    int m_distance;
    short m_valid;
    char m_22[18];
    int m_40;
    SNavPoint m_position;
    char m_56[14];
    short m_heading;
    char m_72[8];
    short m_accuracy;
    char m_82[2];
    SPositionCandidate m_candidates[11];
    int m_480;
};

struct SMatchMessage {
    SMatchMessage() { memset(this, 0, sizeof(*this)); }

    int m_type;
    SNavPoint m_position;
    int m_twid;
    char m_20[8];
    short m_speed;
    short m_heading;
    short m_quality;
    char m_34[58];
};

class CRGMutex {
public:
    CRGMutex();

    int m_0;
    void *m_4;
};

struct SDemoRoute {
    SDemoRoute() { memset(this, 0, sizeof(*this)); }
    void init() __asm__("FUN_08299110");

    int m_isOn;
    int m_limit;
    int m_count;
    int m_length;
};

class CRGWayPosition {
public:
    void init() __asm__("FUN_08299130");

    CNavPoint m_point;
    int m_distance;
    short m_heading;
    int m_travelled;
};

struct SWayEnds {
    SWayEnds() { memset(this, 0, sizeof(*this)); }
    void init() __asm__("FUN_0829916c");

    short m_heading;
    SNavPoint m_end;
    int m_length;
    SNavPoint m_start;
    int m_index;
};

struct SIPDPeriod {
    SIPDPeriod() { memset(this, 0, sizeof(*this)); }

    int m_maximum;
    int m_percent;
    int m_minimum;
};

class CRGIPDMonitor {
public:
    CRGIPDMonitor(class CRGIPD *ipd);
    virtual ~CRGIPDMonitor();
    virtual void adjust(int *period);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

    class CRGIPD *m_ipd;
};

class CRGIPD {
public:
    CRGIPD();

    const char *setCorridorWait(const char *command) __asm__("FUN_082992a8");
    void simulateMove(int distance, short heading) __asm__("FUN_0829a5d0");
    void simulateStart(const SNavPoint *position) __asm__("FUN_0829a7c4");
    void initMatch() __asm__("FUN_0829a86c");
    void initPosition() __asm__("FUN_0829a8c4");
    void simulateStart(int twid) __asm__("FUN_0829a940");
    void simulateStep() __asm__("FUN_0829a688");
    void selectTwid(const char *caller, int force) __asm__("FUN_08299204");
    const char *setDemo(const char *command) __asm__("FUN_08299320");
    int adjustSpeed() __asm__("FUN_08299b84");
    int waitForRoute() __asm__("FUN_08299cac");
    int deviate(int twid) __asm__("FUN_08299d84");
    void drive(int distance) __asm__("FUN_08299f18");
    void startVehicle(int offset) __asm__("FUN_08299714");
    int startAt(int twid) __asm__("FUN_08299878");
    void findStart(int database, const SNavPoint *position) __asm__("FUN_082999c8");
    void traceStart() __asm__("FUN_08299620");
    int isRouteActive() __asm__("FUN_08299644");
    int isSameRoute() __asm__("FUN_082996b4");
    void resetMonitor() __asm__("FUN_082991a0");

    CRGMutex m_mutex;
    int m_8;
    int m_mode;
    int m_running;
    int m_twid;
    SSegmentPosition m_position;
    int m_dataVersion;
    char m_isDemoDone;
    int m_corridorWait;
    int m_isReady;
    int m_speed;
    short m_pause;
    short m_lookahead;
    SPositionMessage m_message;
    SMatchMessage m_match;
    SDemoRoute m_demo;
    CRGWayPosition m_way;
    SWayEnds m_ends;
    CRGIPDMonitor *m_monitor;
    CRGIPDMonitor *m_activeMonitor;
    SIPDPeriod m_period;
};

class CRGIPDLock {
public:
    CRGIPDLock(CRGIPD *ipd);
    ~CRGIPDLock();

    CRGIPD *m_ipd;
};

class CRGIPDExit {
public:
    void setExit(const SNavPoint *position) __asm__("FUN_0829b040");

    char m_0[28];
    SNavPoint m_exit;
};

int hasPoint(const SNavPoint *position) __asm__("FUN_0827c2f0");

#endif
