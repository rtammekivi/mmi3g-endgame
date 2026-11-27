#include "db_cleanup.h"

int db_cleanup_start(void)
{
    pthread_attr_t attr;
    struct sched_param param;
    int policy;
    int err;

    if (!cleanup_initialized) {
        memset(&cleanup, 0, sizeof(cleanup));
        cleanup_initialized = 1;
    }
    if (cleanup.state) {
        if (verbose > 0)
            MME_LOG(5, "db_cleanup_start", 337, 1, "Database clean-up thread is already started.");
        return 0;
    }
    if (verbose > 1)
        MME_LOG(5, "db_cleanup_start", 340, 2, "Database clean-up thread is being started.");
    err = pthread_getschedparam(pthread_self(), &policy, &param);
    if (err) {
        MME_LOG(2, "db_cleanup_start", 346, 0, "Error getting scheduling parameters: %s (%d).", strerror(err), err);
        return -1;
    }
    cleanup.thread.priority = param.sched_priority;
    pthread_attr_init(&attr);
    if (cleanup_priority) {
        cleanup.thread.priority += cleanup_priority;
        err = pthread_getschedparam(pthread_self(), &policy, &param);
        if (err) {
            MME_LOG(2, "db_cleanup_start", 367, 0, "Error getting scheduling; cannot adjust clean-up thread priority: %s (%d).", strerror(err), err);
        } else {
            param.sched_priority = cleanup.thread.priority;
            err = pthread_attr_setschedparam(&attr, &param);
            if (err) {
                MME_LOG(2, "db_cleanup_start", 374, 0, "Error setting clean-up thread priority to %d: %s (%d).", param.sched_priority, strerror(err), err);
            } else {
                err = pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
                if (err) {
                    MME_LOG(2, "db_cleanup_start", 380, 0, "Error setting clean-up thread attributes to explicit: %s (%d).", strerror(err), err);
                } else if (verbose > 1) {
                    MME_LOG(5, "db_cleanup_start", 383, 2, "Set clean-up thread priority to %d.", param.sched_priority);
                }
            }
        }
    }
    if (mmpl_connect(&cleanup, mmedb) == -1) {
        MME_LOG(1, "db_cleanup_start", 391, 0, "Could not connect to MME database.");
        return -1;
    }
    cleanup.thread.chid = ChannelCreate(0);
    if (cleanup.thread.chid == -1) {
        MME_LOG(1, "db_cleanup_start", 397, 0, "Unable to create channel: %s (%d).", strerror(errno), errno);
nochannel:
        mmpl_disconnect(&cleanup);
        return -1;
    }
    cleanup.thread.coid = ConnectAttach(0, 0, cleanup.thread.chid, _NTO_SIDE_CHANNEL, 0);
    if (cleanup.thread.coid == -1) {
        MME_LOG(1, "db_cleanup_start", 405, 0, "Unable to attach connection: %s (%d).", strerror(errno), errno);
        ChannelDestroy(cleanup.thread.chid);
        goto nochannel;
    }
    SIGEV_PULSE_INIT(&cleanup.thread.event, cleanup.thread.coid, cleanup.thread.priority, 0, 0);
    if (timer_create(CLOCK_REALTIME, &cleanup.thread.event, &cleanup.thread.timer) == -1) {
        MME_LOG(1, "db_cleanup_start", 419, 0, "Unable to create timer: %s (%d).", strerror(errno), errno);
    } else {
        err = pthread_create(&cleanup.thread.tid, &attr, cleanup_thread, &cleanup);
        if (err == 0)
            return 0;
        errno = err;
        MME_LOG(1, "db_cleanup_start", 430, 0, "Unable to start database clean-up thread: %s (%d).", strerror(err), errno);
    }
    ConnectDetach(cleanup.thread.coid);
    ChannelDestroy(cleanup.thread.chid);
    mmpl_disconnect(&cleanup);
    return -1;
}
