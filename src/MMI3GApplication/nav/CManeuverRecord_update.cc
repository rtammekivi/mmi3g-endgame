/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN9CRouteWayC1Ev=0x08ecdb84 */
#pragma interface
#include "rgTrace.h"

struct SManeuverTwid {
    int m_id;
    int m_index;
};

struct SManeuverSymbols {
    int m_0[290];
};

class CManeuverStreets {
public:
    CManeuverStreets &operator=(const CManeuverStreets &other) __asm__("FUN_0821eb28");

    int m_0[86];
};

struct SManeuverKind {
    int m_value;
};

struct SManeuver {
    char m_0[652];
    SManeuverKind m_kind;
    short m_number;
    short m_658;
    short m_id;
    char m_662[842];
    int m_turn;
    int m_1508[77];
    int m_previous[66];
    SManeuverSymbols m_symbols;
    int m_3240[2];
    int m_first;
    int m_3252[3];
    int m_twid;
    int m_3268[10];
    int m_length;
};

struct SElementAnswer {
    int m_0[10];
    int m_40_0 : 8;
    unsigned int m_isBackward : 1;
    int m_40_9 : 23;
    int m_44[6];
};

class CRouteWay {
public:
    CRouteWay();

    int isMissing() __asm__("FUN_08ecce40");
    int length() __asm__("FUN_08ecf904");
    int cutAt(int index) __asm__("FUN_08ecccf4");

    int m_0[222];
};

class CRouteList {
public:
    int elementId(int index) __asm__("FUN_08298b58");
};

struct SManeuverInfo {
    void setIconKind(int iconKind) { m_iconKind = iconKind; }
    void setNumber(short number) { m_number = number; }
    void setElement(int element) { m_element = element; }
    int element() const { return m_element; }
    void setStreet(int street) { m_street = street; }
    void setExit(int exit) { m_exit = exit; }

    int m_0;
    int m_iconKind;
    short m_number;
    SManeuverKind m_kind;
    int m_element;
    int m_street;
    int m_exit;
};

class CManeuverRecord {
public:
    void update(int index) __asm__("FUN_082be8b0");

    int m_0;
    SManeuverInfo m_info;
    CManeuverStreets m_streets;
    SManeuverSymbols m_symbols;
    int m_1536[60];
    char m_attributes;
    const SManeuver *m_maneuver;
    const SManeuver *m_next;
    int m_isForward;
    int m_distance;
};

extern int currentDistance __asm__("d_09cb97c4");
extern const char s_opposite[] __asm__("s_09466efc");
extern const char s_distances[] __asm__("s_09466f30");
extern const char s_maneuver[] __asm__("s_09466f6c");

const SManeuverTwid *segment(const int *street) __asm__("FUN_0821e91c");
CRouteList *routeList() __asm__("FUN_0829908c");
int maneuverIconKind(const SManeuver *maneuver, const SManeuver *next, short *isNextHidden) __asm__("FUN_082be448");
const CManeuverStreets *maneuverStreets(const SManeuver *maneuver) __asm__("FUN_0821e948");
const char *laneAttributes(const SManeuver *maneuver) __asm__("FUN_082a421a");
int readElement(int id, SElementAnswer *answer) __asm__("FUN_0829bdb0");
int hasAttribute(const char *attributes, int attribute) __asm__("FUN_0828b3e2");
const int *maneuverStreet(const SManeuver *maneuver) __asm__("FUN_0828b458");
int isLast(const SManeuver *maneuver) __asm__("FUN_0828b5bc");
const SManeuverTwid *maneuverExit(const SManeuver *maneuver) __asm__("FUN_0828bd18");
SManeuverTwid roundaboutExit(const SManeuver *maneuver) __asm__("FUN_0828b3fc");
const void *crossingOf(const SManeuver *maneuver) __asm__("FUN_082a41f8");
int crossingLength(const void *crossing) __asm__("FUN_0828c400");

void CManeuverRecord::update(int index)
{
    if (!m_maneuver)
        return;
    m_info.setNumber(m_maneuver->m_number);
    int element = segment(m_maneuver->m_previous)->m_index;
    m_info.setElement(routeList()->elementId(element == -1 ? m_maneuver->m_first : element));
    m_info.setIconKind(maneuverIconKind(m_maneuver, m_next, &m_info.m_number));
    m_streets = *maneuverStreets(m_maneuver);
    m_attributes = *laneAttributes(m_maneuver);
    SElementAnswer answer;
    if (!readElement(m_info.element(), &answer)) {
        m_isForward = !answer.m_isBackward;
        if (hasAttribute(&m_attributes, 8)) {
            m_isForward ^= 1;
            rgTrace(&traceInfo, s_opposite);
        }
    }
    m_info.m_kind = m_maneuver->m_kind;
    m_info.setStreet(*maneuverStreet(m_maneuver));
    if (isLast(m_maneuver)) {
        m_info.setExit(0);
    } else {
        m_info.setExit(maneuverExit(m_maneuver)->m_id);
        if (hasAttribute(&m_attributes, 16)) {
            if (roundaboutExit(m_maneuver).m_index > maneuverExit(m_maneuver)->m_index)
                m_info.setExit(roundaboutExit(m_maneuver).m_id);
        }
    }
    int wayLength = 0;
    m_symbols = m_maneuver->m_symbols;
    if (isLast(m_maneuver) || m_maneuver->m_turn == 4) {
        m_distance = 0;
    } else {
        CRouteWay way;
        if (!way.isMissing()) {
            wayLength = way.length();
            way.cutAt(m_maneuver->m_first);
            m_distance = way.length();
            if (crossingLength(crossingOf(m_maneuver)) > 0)
                m_distance -= crossingLength(crossingOf(m_maneuver));
        }
    }
    if (index >= 0) {
        rgTrace(&traceInfo, s_distances, index, wayLength, index == 0 ? currentDistance * 10 : 0, wayLength - m_distance, m_distance);
        rgTrace(&traceInfo, s_maneuver, index, m_maneuver->m_id, m_maneuver->m_first, m_maneuver->m_twid, m_maneuver->m_length);
    }
}
