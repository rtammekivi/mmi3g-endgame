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

extern ScoutLabel *s_firstLabel __asm__("d_09c89268");
extern ScoutLabel *s_secondLabel __asm__("d_09c8926c");
extern short s_firstTarget __asm__("d_09c89270");
extern int *s_target __asm__("d_09c89274");
extern int s_searched __asm__("d_09c89278");
extern ScoutLabel *s_searchedLabel __asm__("d_09c8927c");
extern short s_targetsLeft __asm__("d_09c89280");
extern const char s_errorAt[] __asm__("s_09427bc4");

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

static __inline__ short hasSearchedTarget(ScoutLabel *label)
{
    if (!label)
        return 0;
    s_searchedLabel = label;
    do {
        for (s_target = s_searchedLabel->m_links, s_targetsLeft = label->m_targets - 1; s_targetsLeft != -1;
             s_targetsLeft--, s_target++)
            if (*s_target == s_searched)
                return 1;
        s_searchedLabel = s_searchedLabel->m_parent;
    } while (s_searchedLabel);
    return 0;
}

void scoutJoinTrees(ScoutLabel *first, ScoutLabel *second)
{
    s_firstLabel = first;
    s_secondLabel = second;
    do {
        for (s_firstTarget = s_firstLabel->m_targets - 1; s_firstTarget >= 0; s_firstTarget--) {
            s_searched = s_firstLabel->m_links[s_firstTarget];
            if (hasSearchedTarget(s_secondLabel) > 0) {
                tmcTrace(&scoutTraceError, s_errorAt, 72, 88, errorText(72));
                return;
            }
            return;
        }
        s_firstLabel = s_firstLabel->m_parent;
    } while (s_firstLabel);
}
