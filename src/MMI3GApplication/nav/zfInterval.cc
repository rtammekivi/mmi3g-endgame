/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navManeuvers.h"

struct SProgress {
    char m_0[112];
    short m_70;
    short m_interval;
    char m_74[92];
    int m_d0;
    char m_d4[552];
    int m_2fc;
};
struct SIntervalOwner {
    int m_0;
    SProgress *m_progress;
};
struct SGuidanceState {
    int m_0[9];
    int m_mode;
};

extern int s_passedLength __asm__("d_09cafe50");
extern const char s_isFast __asm__("d_09cb8701");
extern SGuidanceState s_guidanceState __asm__("d_09cb87c0");

const char *maneuverFlags(const SManeuver *maneuver) __asm__("FUN_0828c430");
int hasFlag(const char *flags, int flag) __asm__("FUN_0828b5a4");

void chooseInterval(SIntervalOwner *self, int *interval) __asm__("FUN_082cc75c");

void chooseInterval(SIntervalOwner *self, int *interval)
{
    int isLong = 0;
    int rest = s_passedLength - s_maneuvers[1]->m_endLength;
    if (!s_isFast && s_guidanceState.m_mode != 2)
        isLong = 1;
    *interval = 15;
    switch (s_maneuvers[1]->m_shownKind) {
    case 3:
        if (!hasFlag(maneuverFlags(s_maneuvers[1]), 2)) {
            if (rest > 500)
                *interval = 30;
            break;
        }
    case 1:
    case 2:
        if (isLong) {
            int limit = rest >> 4;
            if (limit > 1000)
                *interval = 1000;
            else if (limit > *interval)
                *interval = limit;
        } else if (rest > 500) {
            *interval = 30;
        }
        break;
    case 0:
        if (rest > 500)
            *interval = 30;
        break;
    case 4:
        *interval = 8;
        break;
    case 5:
        if (self->m_progress->m_2fc < s_maneuvers[1]->m_endIndex && self->m_progress->m_d0 >= *interval) {
            *interval = 8;
        } else {
            *interval = 20;
            self->m_progress->m_interval = 20;
            self->m_progress->m_70 = 0;
        }
        break;
    }
}
