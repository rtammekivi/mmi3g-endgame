/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMost.h"

typedef enum EMostJobState { JOB_IDLE, JOB_STARTING, JOB_ACTIVE, JOB_STOPPING, JOB_WAITING } EMostJobState;
enum EMostJobEvent { JOB_STARTED = 1, JOB_DONE = 6, JOB_CANCELLED, JOB_FAILED, JOB_REMOVED = 13 };

typedef struct SMostJobLock {
    EMostJobState m_state;
    int m_lock[2];
} SMostJobLock;

extern const char s_unexpected[] __asm__("s_09a210bc");

EMostJobState getJobState(SMostJobLock *lock) __asm__("FUN_09398288");
void setJobState(SMostJobLock *lock, EMostJobState state) __asm__("FUN_09398298");
SMostJobLock *getJobLock(void) __asm__("FUN_09398410");

void mostChangeJobState(SMostJobLock *lock, int event) __asm__("FUN_093982f8");
void mostHandleJobEnd(void) __asm__("FUN_09398454");

void mostChangeJobState(SMostJobLock *lock, int event)
{
    switch (event) {
    case JOB_STARTED:
        if (lock->m_state == JOB_IDLE || lock->m_state == JOB_ACTIVE)
            setJobState(lock, JOB_WAITING);
        break;
    case JOB_DONE:
    case JOB_CANCELLED:
    case JOB_FAILED:
    case JOB_REMOVED:
        if (lock->m_state == JOB_IDLE || lock->m_state == JOB_WAITING)
            setJobState(lock, JOB_ACTIVE);
        break;
    }
}

void mostHandleJobEnd(void)
{
    SMostJobLock *lock = getJobLock();
    switch (getJobState(lock)) {
    case JOB_IDLE:
    case JOB_ACTIVE:
    case JOB_WAITING:
        navTrace(&mostError, s_unexpected, getJobState(lock));
        break;
    case JOB_STARTING:
        setJobState(lock, JOB_ACTIVE);
        break;
    case JOB_STOPPING:
        setJobState(lock, JOB_WAITING);
        break;
    }
}
