/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "scoutLabel.h"

struct ScoutPlaces {
    int m_bits;
};

struct ScoutMeeting {
    ScoutLabel *m_first;
    ScoutLabel *m_second;
    short m_firstTargets;
    unsigned short m_secondTargets;
    int m_extra;
    ScoutPlaces m_skipped;
};

enum {
    SCOUT_MEETINGS = 240,
    SCOUT_MEETINGS_FREED = 50,
    SCOUT_ERROR_MEETINGS = 6,
    SCOUT_ERROR_COST = 41,
    SCOUT_ERROR_PLACE = 74,
    SCOUT_OPTION_BACKWARD = 0x200000,
    SCOUT_OPTION_JOINED = 0x800000
};

extern int s_hasPenalty __asm__("d_09c43fa8");
extern int s_bestCost __asm__("d_09c43fb8");
extern short s_completeCount __asm__("d_09c43fbc");
extern short s_meetingCount __asm__("d_09c43fbe");
extern int s_progress __asm__("d_09c43fc0");
extern ScoutMeeting s_meetings[SCOUT_MEETINGS] __asm__("d_09c43fc8");
extern int s_repeatPenalty __asm__("d_09c45488");
extern int s_skipPenalty __asm__("d_09c45484");
extern int s_viaCount __asm__("d_09c45810");
extern const char s_appendError[] __asm__("s_09427874");

void clearPlaces(ScoutPlaces *places) __asm__("FUN_08ed09f4");
int addPlace(ScoutPlaces *places, int place) __asm__("FUN_08ed0a2c");
int scoutViaPlace(int via) __asm__("FUN_08246e44");
int scoutAddMeeting(ScoutLabel *label, ScoutLabel *other, int extra) __asm__("FUN_0824649c");

static inline int meetingCost(const ScoutMeeting *const meeting)
{
    return meeting->m_extra + meeting->m_first->m_cost + meeting->m_first->m_costOffset + meeting->m_second->m_cost +
           meeting->m_second->m_costOffset;
}

static inline ScoutMeeting *meetingAt(const int index)
{
    return &s_meetings[index];
}

static inline ScoutMeeting *lastMeeting(const int count)
{
    return &s_meetings[count - 1];
}

static inline void scoutError(const int error, const int line)
{
    tmcTrace(&scoutTraceError, s_appendError, error, line, errorText(error));
}

int scoutAddMeeting(ScoutLabel *label, ScoutLabel *other, int extra)
{
    ScoutMeeting meeting;
    int repeatPenalty = 0;
    int skipPenalty = 0;
    if (!label)
        longjmp(s_errorContext, SCOUT_ERROR_ARGUMENT);
    if (!other)
        longjmp(s_errorContext, SCOUT_ERROR_ARGUMENT);
    int joined = 0;
    for (short isFirst = 1; isFirst >= 0; isFirst--) {
        ScoutLabel *next = isFirst ? label->m_parent : other;
        while (next && !next->m_kind && !hasOption(next->m_options, SCOUT_OPTION_JOINED)) {
            next->m_isJoined = 1;
            joined++;
            next = next->m_parent;
        }
    }
    if (!s_hasPenalty && (hasOption(label->m_flags, 4) || hasOption(other->m_flags, 4)))
        s_hasPenalty = 1;
    if (joined <= 3)
        s_progress++;
    else if (joined <= 10)
        s_progress += 3;
    else if (joined <= 29)
        s_progress += 10;
    else
        s_progress += 40;
    if (s_meetingCount == SCOUT_MEETINGS) {
        int margin = s_bestCost >> 3;
        do {
            const int limit = s_bestCost + margin;
            for (int i = 0; i < s_meetingCount;) {
                ScoutMeeting *const meeting = &s_meetings[i];
                if (meetingCost(lastMeeting(s_meetingCount)) > limit) {
                    s_meetingCount--;
                } else if (meetingCost(meeting) > limit) {
                    s_meetingCount--;
                    if (i < s_meetingCount)
                        *meeting = *meetingAt(s_meetingCount);
                    i++;
                } else {
                    i++;
                }
            }
            margin >>= 1;
        } while (((SCOUT_MEETINGS - s_meetingCount < SCOUT_MEETINGS_FREED) & (margin > 0)) != 0);
    }
    if (s_meetingCount == SCOUT_MEETINGS) {
        tmcTrace(&scoutTraceError, s_appendError, SCOUT_ERROR_MEETINGS, 1325, errorText(SCOUT_ERROR_MEETINGS));
        return 1;
    } else {
        if (hasOption(label->m_options, SCOUT_OPTION_BACKWARD)) {
            meeting.m_first = other;
            meeting.m_second = label;
        } else {
            meeting.m_first = label;
            meeting.m_second = other;
        }
        const int repeated = meeting.m_second->m_segment - meeting.m_first->m_segment + 1;
        if (repeated > 0)
            repeatPenalty = repeated * s_repeatPenalty;
        if (repeated < 0)
            skipPenalty = ~repeated * s_skipPenalty;
        clearPlaces(&meeting.m_skipped);
        for (short i = 0; i < meeting.m_first->m_segment - 2; i++) {
            if (addPlace(&meeting.m_skipped, scoutViaPlace(i)) < 0)
                scoutError(SCOUT_ERROR_PLACE, 1363);
        }
        for (short i = meeting.m_second->m_segment - 1; i < s_viaCount; i++) {
            if (addPlace(&meeting.m_skipped, scoutViaPlace(i)) < 0)
                scoutError(SCOUT_ERROR_PLACE, 1368);
        }
        meeting.m_extra = extra + label->m_reserved40 + other->m_reserved44 + repeatPenalty + skipPenalty;
        if (!meeting.m_first->m_kind) {
            meeting.m_first->m_isJoined = 1;
            meeting.m_first->m_isMeeting = 1;
        }
        meeting.m_firstTargets = meeting.m_first->m_targets;
        if (hasOption(label->m_options, SCOUT_OPTION_BACKWARD))
            meeting.m_firstTargets = 1;
        if (!meeting.m_second->m_kind) {
            meeting.m_second->m_isJoined = 1;
            meeting.m_second->m_isMeeting = 1;
        }
        meeting.m_secondTargets = meeting.m_second->m_targets;
        if (!hasOption(label->m_options, SCOUT_OPTION_BACKWARD))
            meeting.m_secondTargets = 1;
        s_meetings[s_meetingCount++] = meeting;
        if (!(repeatPenalty | skipPenalty))
            s_completeCount++;
        const int cost = meetingCost(&meeting);
        if (cost < 0)
            longjmp(s_errorContext, SCOUT_ERROR_COST);
        if (s_bestCost <= 0)
            s_bestCost = cost;
        else if (cost < s_bestCost)
            s_bestCost = cost;
    }
    return 1;
}
