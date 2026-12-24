/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMost.h"

enum { JOB_IDLE, JOB_STARTED, JOB_RUNNING, JOB_CANCELED, JOB_DONE, JOB_FAILED };
enum EMostJobEvent { JOBS_FREE = 2, JOBS_BUSY = 32, JOBS_LOCKED = 128 };

extern const char s_running[] __asm__("s_09a1f410");
extern const char s_notIdle[] __asm__("s_09a1f444");
extern const char s_stopping[] __asm__("s_09a1f470");
extern const char s_notStopped[] __asm__("s_09a1f494");

int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int cancelDatabaseJob(int level) __asm__("FUN_08ebc958");
int breakDatabaseJob(void) __asm__("FUN_08ebca54");
int getDatabaseJobState(void) __asm__("FUN_08ebcc00");
int hasDatabaseEvent(int event) __asm__("FUN_093922e4");
int setDatabaseEvent(int event) __asm__("FUN_09392310");
int clearDatabaseEvent(int event) __asm__("FUN_0939233c");

int waitForJobCancel(int time, int level) __asm__("FUN_09392368");
void prepareJob(int options, void (*onWaiting)(void)) __asm__("FUN_09392440");

int waitForJobCancel(int time, int level)
{
    int waited = 0;
    if (level > 2)
        level = 2;
    else if (level < 0)
        level = 0;
    int state = getDatabaseJobState();
    while (waited < time && state != JOB_IDLE) {
        if (level > 0 && (state == JOB_STARTED || state == JOB_RUNNING)) {
            navTrace(&mostNotice, s_running);
            cancelDatabaseJob(level);
        }
        if (state == JOB_DONE || state == JOB_FAILED)
            breakDatabaseJob();
        navSleep(20);
        waited += 20;
        state = getDatabaseJobState();
    }
    if (getDatabaseJobState() != JOB_IDLE) {
        navTrace(&mostWarning, s_notIdle);
        return -1;
    }
    return 0;
}

static inline int isTraced(int options)
{
    return !(options & 2);
}

static inline int isLocking(int options)
{
    return (options & 4) != 0;
}

void prepareJob(int options, void (*onWaiting)(void))
{
    if (hasDatabaseEvent(JOBS_BUSY) || (!hasDatabaseEvent(JOBS_FREE) && !hasDatabaseEvent(JOBS_LOCKED))) {
        if (isTraced(options))
            navTrace(&mostInfo, s_stopping);
        for (int i = 0; i < 100 && hasDatabaseEvent(JOBS_BUSY); i++) {
            if (i % 10 == 0) {
                if (onWaiting)
                    onWaiting();
            }
            navSleep(10);
        }
        if (isLocking(options)) {
            setDatabaseEvent(JOBS_LOCKED);
        } else {
            clearDatabaseEvent(JOBS_LOCKED);
            setDatabaseEvent(JOBS_FREE);
        }
        if (hasDatabaseEvent(JOBS_BUSY))
            navTrace(&mostWarning, s_notStopped);
    }
    if (isLocking(options)) {
        if (!hasDatabaseEvent(JOBS_LOCKED)) {
            clearDatabaseEvent(JOBS_FREE);
            setDatabaseEvent(JOBS_LOCKED);
        }
    } else {
        if (!hasDatabaseEvent(JOBS_FREE)) {
            clearDatabaseEvent(JOBS_LOCKED);
            setDatabaseEvent(JOBS_FREE);
        }
    }
}
