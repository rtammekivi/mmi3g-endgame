/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutTree.h"

typedef struct ScoutMeeting {
    ScoutLabel *m_first;
    ScoutLabel *m_second;
    short m_firstTargets;
    unsigned short m_secondTargets;
    int m_extra;
    int m_reserved16;
} ScoutMeeting;

enum { SCOUT_MEETINGS = 32 };

extern int s_costLimit __asm__("d_09c43fac");
extern int s_isLimited __asm__("d_09c43fb0");
extern int s_bestCost __asm__("d_09c43fb8");
extern short s_meetingCount __asm__("d_09c43fbe");
extern ScoutMeeting s_meetings[SCOUT_MEETINGS] __asm__("d_09c43fc8");

void scoutJoinTrees(ScoutLabel *first, ScoutLabel *second) __asm__("FUN_08249178");
ScoutMeeting *scoutChooseMeeting(void) __asm__("FUN_08246930");

static __inline__ int meetingCost(const ScoutMeeting *const meeting)
{
    return meeting->m_extra + meeting->m_first->m_cost + meeting->m_first->m_costOffset + meeting->m_second->m_cost +
           meeting->m_second->m_costOffset;
}

ScoutMeeting *scoutChooseMeeting(void)
{
    ScoutMeeting *const first = s_meetings;
    ScoutMeeting *meeting = &s_meetings[1];
    int lowest = meetingCost(first);
    short left = s_meetingCount;
    ScoutMeeting *best = first;
    for (; --left > 0; meeting++) {
        const int cost = meetingCost(meeting);
        if (cost < lowest) {
            best = meeting;
            lowest = cost;
        }
    }
    if (s_isLimited && lowest > s_costLimit)
        return 0;
    s_bestCost = lowest;
    best->m_first->m_targets = best->m_firstTargets;
    best->m_second->m_targets = best->m_secondTargets;
    best->m_first->m_sibling = best->m_second;
    scoutJoinTrees(best->m_first, best->m_second);
    return best;
}
