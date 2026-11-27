#include "db_cleanup.h"

int db_cleanup_stop(void)
{
    int err;

    if (!cleanup_initialized) {
        MME_LOG(2, "db_cleanup_stop", 445, 0, "Database clean-up is not initialized.");
        return -1;
    }
    if (cleanup.state == 0) {
        if (verbose > 0)
            MME_LOG(5, "db_cleanup_stop", 450, 1, "Database clean-up thread is already stopped.");
        return 0;
    } else {
        if (verbose > 1)
            MME_LOG(5, "db_cleanup_stop", 454, 2, "Database clean-up thread is being stopped.");
        if (MsgSendPulse(cleanup.thread.coid, cleanup.thread.priority, 2, 0) == -1) {
            MME_LOG(2, "db_cleanup_stop", 459, 0, "Unable to stop clean-up thread: %s (%d).", strerror(errno), errno);
            return -1;
        }
        err = pthread_join(cleanup.thread.tid, 0);
        if (err != 0 && err != ESRCH) {
            MME_LOG(2, "db_cleanup_stop", 465, 0, "Unable to join monitor thread: %s (%d).", strerror(err), err);
            errno = err;
            return -1;
        }
    }
    return 0;
}

int db_cleanup_suspend(void)
{
    if (!cleanup_initialized) {
        MME_LOG(2, "db_cleanup_suspend", 478, 0, "Database clean-up is not initialized.");
        return -1;
    }
    cleanup.suspended++;
    if (MsgSendPulse(cleanup.thread.coid, cleanup.thread.priority, 0, 0) == -1) {
        MME_LOG(2, "db_cleanup_suspend", 490, 0, "Unable to suspend clean-up thread: %s (%d).", strerror(errno), errno);
        return -1;
    }
    return 0;
}

int db_cleanup_resume(void)
{
    if (!cleanup_initialized) {
        MME_LOG(2, "db_cleanup_resume", 502, 0, "Database clean-up is not initialized.");
        return -1;
    }
    cleanup.suspended--;
    if (MsgSendPulse(cleanup.thread.coid, cleanup.thread.priority, 0, 0) == -1) {
        MME_LOG(2, "db_cleanup_resume", 514, 0, "Unable to resume clean-up thread: %s (%d).", strerror(errno), errno);
        return -1;
    }
    return 0;
}

int db_cleanup_work(void)
{
    if (!cleanup_initialized) {
        MME_LOG(2, "db_cleanup_work", 526, 0, "Database clean-up is not initialized.");
        return -1;
    }
    cleanup.work = 1;
    if (MsgSendPulse(cleanup.thread.coid, cleanup.thread.priority, 0, 0) == -1) {
        MME_LOG(2, "db_cleanup_work", 538, 0, "Unable to wake up clean-up thread: %s (%d).", strerror(errno), errno);
        return -1;
    }
    return 0;
}
