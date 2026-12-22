#ifndef NAV_CRGIPD_H
#define NAV_CRGIPD_H

#include "navPoint.h"

struct SPositionMessage {
    signed char m_kind;
    signed char m_source;
    signed char m_quality;
    char m_3;
    int m_counter;
    int m_8;
    short m_heading;
    short m_speed;
    int m_16;
    short m_valid;
    char m_22[22];
    SNavPoint m_position;
    char m_56[24];
    short m_accuracy;
    char m_82[7];
    signed char m_available;
    char m_90[394];
};

struct SMatchMessage {
    int m_type;
    SNavPoint m_position;
    char m_16[12];
    short m_speed;
    short m_heading;
    short m_quality;
    char m_34[58];
};

class CRGIPD {
public:
    void setExit(const SNavPoint *position) __asm__("FUN_0829b040");
    const char *setCorridorWait(const char *command) __asm__("FUN_082992a8");
    void simulateMove(const SNavPoint *target, short heading) __asm__("FUN_0829a5d0");
    void simulateStart(const SNavPoint *position) __asm__("FUN_0829a7c4");
    void initMatch() __asm__("FUN_0829a86c");
    void initPosition() __asm__("FUN_0829a8c4");

    char m_0[12];
    int m_mode;
    int m_running;
    char m_20[8];
    SNavPoint m_exit;
    char m_40[60];
    int m_corridorWait;
    int m_104;
    int m_speed;
    int m_112;
    SPositionMessage m_message;
    SMatchMessage m_match;
};

class CRGIPDLock {
public:
    CRGIPDLock(CRGIPD *ipd);
    ~CRGIPDLock();

    CRGIPD *m_ipd;
};

int hasPoint(const SNavPoint *position) __asm__("FUN_0827c2f0");

#endif
