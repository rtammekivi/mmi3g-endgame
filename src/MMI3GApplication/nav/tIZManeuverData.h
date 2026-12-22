#ifndef NAV_TIZMANEUVERDATA_H
#define NAV_TIZMANEUVERDATA_H

#include "navPoint.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CManeuverJob {
public:
    CManeuverJob(const CManeuverJob &other);

    CManeuverJob &operator=(const CManeuverJob &other) __asm__("FUN_0829da8c");

    int m_0[50];
};

struct SManeuverTwid {
    int m_id;
    int m_direction;
};

class CManeuverRoute {
public:
    CManeuverRoute();
    CManeuverRoute(const CManeuverRoute &other);

    CManeuverRoute &operator=(const CManeuverRoute &other) __asm__("FUN_0829dac0");

    int m_x;
    int m_y;
    int m_z;
    CManeuverJob m_job;
    SManeuverTwid m_212;
    SManeuverTwid m_220;
    short m_228;
    short m_230;
    short m_232;
    int m_236;
};

class CManeuverTexts {
public:
    CManeuverTexts();
    CManeuverTexts(const CManeuverTexts &other);

    int m_0[86];
};

class CManeuverKind {
public:
    CManeuverKind();

    char m_kind;
};

class CShortId {
public:
    CShortId() : m_id(0) {}

    short m_id;
};

struct SManeuverSymbols {
    SManeuverSymbols() { memset(this, 0, sizeof(*this)); }

    char m_0[288];
    short m_junctionId;
    char m_action;
    char m_291[841];
    int m_connector;
    char m_1136[12];
    int m_roundabout;
    char m_1152[8];
};

class tIZManeuverData {
public:
    tIZManeuverData();
    tIZManeuverData(const tIZManeuverData &other);

    static void calcMainSymbol(const char *name, const tIZManeuverData *first, const tIZManeuverData *second) __asm__("FUN_082be3a0");

    int hasStreetName() const __asm__("FUN_0821e930");

    CShortId m_0;
    int m_4;
    short m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    CManeuverTexts m_texts;
    SManeuverSymbols m_symbols;
    CManeuverRoute m_route;
    CManeuverKind m_kind;
};

#endif
