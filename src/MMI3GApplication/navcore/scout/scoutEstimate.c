/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutTraffic.h"

typedef struct LinkEnd {
    int m_reserved0[4];
} LinkEnd;

typedef struct LinkEnds {
    LinkEnd m_from;
    LinkEnd m_to;
    int m_reserved32[9];
} LinkEnds;

typedef struct ScoutVia {
    int m_reserved0[7];
} ScoutVia;

enum { SCOUT_OPTION_BACKWARD = 0x200000 };

extern int s_farPaceDriven __asm__("d_09c43f70");
extern int s_nearPaceDriven __asm__("d_09c43f78");
extern int s_farPaceRemaining __asm__("d_09c43f6c");
extern int s_nearPaceRemaining __asm__("d_09c43f74");
extern ScoutVia s_vias[] __asm__("d_09c45818");
extern ScoutVia s_startPlace __asm__("d_09c43e90");
extern ScoutVia s_targetPlace __asm__("d_09c43ee8");
extern const char s_costsFile[] __asm__("s_094276f4");
extern const char s_costsError[] __asm__("s_09427750");

int readLinkEnds(unsigned link, int isReverse, LinkEnds *ends) __asm__("FUN_082731a4");
int distanceBetween(const ScoutVia *via, const LinkEnd *end) __asm__("FUN_0827c6ac");
int scoutEstimate(const ScoutLabel *label, int base) __asm__("FUN_08240e7c");

int scoutEstimate(const ScoutLabel *label, int base)
{
    LinkEnds ends;
    int driven;
    int remaining;
    int drivenPace;
    int remainingPace;
    unsigned link;
    if (!label) {
        tmcTrace(&scoutTraceError, s_costsError, SCOUT_ERROR_ARGUMENT, 1686, errorText(SCOUT_ERROR_ARGUMENT));
        return 0;
    }
    driven = label->m_driven;
    remaining = label->m_remaining;
    link = label->m_links[label->m_targets - 1];
    if (readLinkEnds(link & 0xffff7ffe, link & 1, &ends) == 0) {
        if (hasOption(label->m_options, SCOUT_OPTION_BACKWARD)) {
            driven = distanceBetween(&s_vias[label->m_segment], &ends.m_from);
            remaining = distanceBetween(&s_startPlace, &ends.m_from);
        } else {
            driven = distanceBetween(&s_vias[label->m_segment], &ends.m_to);
            remaining = distanceBetween(&s_targetPlace, &ends.m_to);
        }
    } else {
        assertionFailed(0, s_costsFile, 1719);
    }
    drivenPace = (s_farPaceDriven * 7 + s_nearPaceDriven) >> 3;
    remainingPace = (s_farPaceRemaining * 7 + s_nearPaceRemaining) >> 3;
    return (driven - label->m_turnTime) * drivenPace - remaining * remainingPace
        + (label->m_penalty + label->m_startCost + label->m_turnCost) + base;
}
