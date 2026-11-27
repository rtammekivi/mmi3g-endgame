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
