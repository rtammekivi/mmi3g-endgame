#include "db_cleanup.h"

static int _timer_start(struct db_cleanup *c) __asm__("FUN_081bb960");
static int _timer_stop(struct db_cleanup *c) __asm__("FUN_081bb9e0");
static int _setstate(struct db_cleanup *c, int code) __asm__("FUN_081bba20");

static int _timer_start(struct db_cleanup *c)
{
    struct cleanup_thread *t;
    unsigned ms;

    t = &c->thread;
    ms = cleanup_interval;
    t->itime.it_value.tv_sec = ms / 1000;
    t->itime.it_value.tv_nsec = ms % 1000 * 1000000;
    t->itime.it_interval = t->itime.it_value;
    return timer_settime(t->timer, 0, &c->thread.itime, 0);
}

static int _timer_stop(struct db_cleanup *c)
{
    c->thread.itime.it_value.tv_sec = 0;
    c->thread.itime.it_value.tv_nsec = 0;
    return timer_settime(c->thread.timer, 0, &c->thread.itime, 0);
}

static int _setstate(struct db_cleanup *c, int code)
{
    int old;

    old = c->state;
    if (code == 2) {
        c->state = 0;
    } else if (c->suspended) {
        c->state = 2;
        if (old == 1) {
            if (_timer_stop(c) == -1)
                return -1;
        }
    } else if (!c->complete) {
        c->state = 1;
        if (old != 1)
            c->complete = 0;
        else if (code != 0)
            goto out;
        if (_timer_start(c) == -1)
            return -1;
    out:
        c->work = 0;
    } else if (c->work) {
        c->work = 0;
        c->complete = 0;
        c->state = 1;
        if (old != 1) {
            if (_timer_start(c) == -1)
                return -1;
        }
    } else {
        c->state = 3;
        if (old != 3) {
            if (_timer_stop(c) == -1)
                return -1;
        }
    }
    return 0;
}


void *cleanup_thread(void *arg)
{
    struct db_cleanup *c = arg;
    struct cleanup_thread *t;
    struct _pulse pulse;
    unsigned delay;
    unsigned interval;

    c->state = 1;
    t = &c->thread;
    delay = cleanup_delay;
    t->itime.it_value.tv_sec = delay / 1000;
    t->itime.it_value.tv_nsec = delay % 1000 * 1000000;
    interval = cleanup_interval;
    t->itime.it_interval.tv_sec = interval / 1000;
    t->itime.it_interval.tv_nsec = interval % 1000 * 1000000;
    if (timer_settime(t->timer, 0, &c->thread.itime, 0) == -1) {
        MME_LOG(2, "cleanup_thread", 242, 0, "Unable to set timer: %s (%d).", strerror(errno), errno);
        ConnectDetach(c->thread.coid);
        ChannelDestroy(c->thread.chid);
        mmpl_disconnect(c);
        timer_delete(c->thread.timer);
        return 0;
    }
    while (c->state) {
        if (MsgReceivePulse(c->thread.chid, &pulse, sizeof(pulse), 0) == -1) {
            MME_LOG(2, "cleanup_thread", 255, 0, "Error receiving pulse: %s (%d).", strerror(errno), errno);
            break;
        }
        if (verbose > 5)
            MME_LOG(5, "cleanup_thread", 260, 6, "Got pulse with code %d and index %d.", pulse.code, pulse.value.sival_int);
        if (pulse.code != 0 && pulse.code != 2 && pulse.code != 1) {
            if (verbose >= 0)
                MME_LOG(3, "cleanup_thread", 268, 0, "Database clean-up thread received invalid pulse with code %d.", pulse.code);
        } else {
            if (_setstate(c, pulse.code) == -1)
                break;
            switch (c->state) {
            case 0:
                if (verbose > 1)
                    MME_LOG(5, "cleanup_thread", 281, 2, "Database clean-up thread is stopping.");
                break;
            case 1:
                if (verbose > 5)
                    MME_LOG(5, "cleanup_thread", 286, 6, "Calling prune for a maximum of %u rows.", cleanup_chunk);
                if (prune_delete_chunk(c, cleanup_chunk) < cleanup_chunk) {
                    if (verbose > 2)
                        MME_LOG(5, "cleanup_thread", 289, 3, "Database clean-up is complete.");
                    c->complete = 1;
                    if (_setstate(c, pulse.code) == -1)
                        c->state = 0;
                }
                break;
            case 2:
                break;
            case 3:
                break;
            }
        }
    }
    ConnectDetach(c->thread.coid);
    ChannelDestroy(c->thread.chid);
    mmpl_disconnect(c);
    timer_delete(c->thread.timer);
    c->state = 0;
    if (verbose > 2)
        MME_LOG(5, "cleanup_thread", 310, 3, "Database clean-up thread is ended.");
    return 0;
}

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
        mmpl_disconnect(&cleanup);
        return -1;
    }
    cleanup.thread.coid = ConnectAttach(0, 0, cleanup.thread.chid, _NTO_SIDE_CHANNEL, 0);
    if (cleanup.thread.coid == -1) {
        MME_LOG(1, "db_cleanup_start", 405, 0, "Unable to attach connection: %s (%d).", strerror(errno), errno);
        ChannelDestroy(cleanup.thread.chid);
        mmpl_disconnect(&cleanup);
        return -1;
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
