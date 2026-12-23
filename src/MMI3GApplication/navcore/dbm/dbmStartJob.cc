/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-regmove */
#include "dbmCorridor.h"
#include "dbmTrace.h"

extern int s_navMode __asm__("d_09d2360c");
extern const char s_noJob[] __asm__("s_09896eb8");
extern const char s_illegalStatus[] __asm__("s_09896f28");

struct SNavJob {
    char m_unknown0[36];
    int m_status;
};

enum { NEXT_JOB_STARTED = 2, JOB_WAITING = 1, JOB_RUNNING = 2 };

extern SNavJob s_navJob __asm__("d_09d22b60");

int startNextJob(int mode) __asm__("FUN_08eb2664");
void finishStartJob() __asm__("FUN_08ec14d0");

void finishStartJob()
{
    enterNav();
    switch (s_navMode) {
    case 0:
        if (startNextJob(0) != NEXT_JOB_STARTED)
            dbmTrace(&traceNavError, s_noJob, -1, 2764);
        break;
    case 1: {
        SNavState *state = navState();
        switch ((unsigned)s_navJob.m_status) {
        case JOB_WAITING:
            state->m_jobStatus = JOB_RUNNING;
            break;
        case 0:
        case 4:
        case 5:
            dbmTrace(&traceNavError, s_illegalStatus, -1, 2789, state->m_jobStatus);
            break;
        default:
            break;
        }
        break;
    }
    }
    leaveNav();
}
