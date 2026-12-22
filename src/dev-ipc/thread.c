#include <stdlib.h>
#include <inttypes.h>
#include <unistd.h>
#include "thread.h"
#include "trace.h"

#define NOW() ((unsigned)(ClockCycles() >> CLOCKCYCLES_INCR_BIT))

extern int nextCode __asm__("d_08052724");

unsigned cyclesToMs(unsigned cycles) __asm__("FUN_0804dc20");
unsigned cyclesToUs(unsigned cycles) __asm__("FUN_0804dc80");
void *threadMain(void *arg) __asm__("FUN_0804d2a0");

thread_t *threadCreate(void)
{
    thread_t *thread = malloc(sizeof(*thread));

    if (thread != NULL) {
        thread->arg = NULL;
        thread->priority = 10;
        thread->events = NULL;
        thread->state = THREAD_NONE;
        thread->func = NULL;
        thread->id = 0;
    }
    return thread;
}

void eventDestroy(event_t *event)
{
    if (event != NULL)
        free(event);
}

int threadStart(thread_t *thread, void (*func)(thread_t *thread, void *arg), int priority, void *arg)
{
    pthread_attr_t attr;
    struct sched_param param;
    pthread_t id;

    if (thread != NULL) {
        id = 0;
        pthread_attr_init(&attr);
        pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
        pthread_attr_setschedpolicy(&attr, SCHED_RR);
        pthread_attr_getschedparam(&attr, &param);
        param.sched_priority = priority;
        pthread_attr_setschedparam(&attr, &param);
        thread->state = THREAD_STARTING;
        thread->arg = arg;
        thread->priority = priority;
        thread->func = func;
        errno = pthread_create(&id, &attr, threadMain, thread);
        if (errno != EOK) {
            TRACE_ERROR("Thread: Can't start thread");
            id = 0;
        }
        thread->id = id;
        return 0;
    }
    return -1;
}

void threadSetState(thread_t *thread, int state)
{
    if (thread != NULL)
        thread->state = state;
}

void waitUntil(unsigned start, unsigned us)
{
    unsigned elapsed;

    if (us != 0) {
        while (1) {
            elapsed = cyclesToUs(NOW() - start);
            if (us <= elapsed)
                break;
            if (usleep(us - elapsed) != 0)
                TRACE_ERROR("Thread: Unable to wait %u us", us);
        }
    }
}

int channelOpen(unsigned flags)
{
    int chid = ChannelCreate(flags);

    if (chid == -1)
        TRACE_ERROR("Thread: Can't create channel ('%s')", strerror(errno));
    return chid;
}

void channelClose(int chid)
{
    if (ChannelDestroy(chid) == -1)
        TRACE_ERROR("Thread: Can't destroy channel ('%s')", strerror(errno));
}

int channelConnect(int chid)
{
    int coid = ConnectAttach(0, 0, chid, _NTO_SIDE_CHANNEL, 0);

    if (coid == -1)
        TRACE_ERROR("Thread: Can't connect to channel ('%s')", strerror(errno));
    return coid;
}

void channelDisconnect(int coid)
{
    if (ConnectDetach(coid) == -1)
        TRACE_ERROR("Thread: Can't disconnect from channel ('%s')", strerror(errno));
}

int pulseReceive(thread_t *thread, int chid, struct _pulse *pulse, unsigned ms)
{
    struct sigevent event;
    uint64_t timeout;
    event_t *e;
    int ret = EINTR;

    if (pulse != NULL) {
        timeout = (uint64_t)ms * 1000000;
        event.sigev_notify = SIGEV_UNBLOCK;
        for (;;) {
            if (ms != 0)
                TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, &event, &timeout, NULL);
            if (MsgReceivePulse(chid, pulse, sizeof(*pulse), NULL) == -1) {
                ret = errno;
                if (ret == ETIMEDOUT) {
                } else if (ret != EINTR)
                    TRACE_ERROR("Thread: MsgReceivePulse error ('%s')", strerror(errno));
            } else {
                ret = EOK;
                if (thread != NULL) {
                    for (e = thread->events; e != NULL; e = e->next) {
                        if (pulse->code == e->sig.sigev_code) {
                            ret = EINTR;
                            break;
                        }
                    }
                }
            }
            break;
        }
    }
    return ret;
}

event_t *eventCreate(int coid, int priority)
{
    event_t *event = NULL;

    if (coid != -1) {
        event = malloc(sizeof(*event));
        if (event != NULL) {
            SIGEV_PULSE_INIT(&event->sig, coid, priority, nextCode, 0);
            event->next = NULL;
            nextCode++;
        }
    }
    return event;
}

void threadAddEvent(thread_t *thread, int coid, int priority)
{
    event_t *event;
    event_t *last;

    if (coid != -1 && thread != NULL) {
        event = eventCreate(coid, priority);
        if (event != NULL) {
            if (thread->events != NULL) {
                last = thread->events;
                while (last->next != NULL)
                    last = last->next;
                last->next = event;
            } else {
                thread->events = event;
            }
        } else {
            TRACE_ERROR("Thread: Can't create terminate event");
        }
    }
}

int pulseSend(thread_t *thread, event_t *event, int value)
{
    if (thread != NULL && event != NULL && thread->state == THREAD_RUNNING) {
        if (MsgSendPulse(event->sig.sigev_coid, event->sig.sigev_priority, event->sig.sigev_code, value) != -1)
            return 0;
        TRACE_ERROR("Thread: Can't send pulse ('%s')", strerror(errno));
    }
    return -1;
}

void threadSleep(unsigned us)
{
    unsigned seconds;
    int ret;

    if (us < 1000000) {
        ret = usleep(us);
    } else {
        seconds = us / 1000000;
        us -= seconds * 1000000;
        sleep(seconds);
        ret = usleep(us);
    }
    if (ret == -1)
        TRACE_ERROR("Thread: usleep error ('%s')", strerror(errno));
}

void threadDestroy(thread_t *thread, unsigned timeout)
{
    event_t *event;
    event_t *current;
    unsigned start;

    if (thread != NULL) {
        if (thread->state == THREAD_STARTING || thread->state == THREAD_RUNNING) {
            start = NOW();
            thread->state = THREAD_TERMINATING;
            for (event = thread->events; event != NULL; event = event->next) {
                if (MsgSendPulse(event->sig.sigev_coid, event->sig.sigev_priority, event->sig.sigev_code, 0) == -1)
                    TRACE_ERROR("Thread: Can't send termination pulse ('%s')", strerror(errno));
            }
            while (thread->state != THREAD_TERMINATED) {
                if (cyclesToMs(NOW() - start) >= timeout) {
                    TRACE_ERROR("Thread: Timeout terminating thread");
                    break;
                }
                threadSleep(1000);
            }
            if (pthread_detach(thread->id) != EOK)
                TRACE_ERROR("Thread: Can't detach thread");
            thread->id = 0;
        }
        event = thread->events;
        while (event != NULL) {
            current = event;
            event = event->next;
            eventDestroy(current);
        }
        free(thread);
    }
}

void *threadMain(void *arg)
{
    thread_t *thread = arg;

    if (thread != NULL) {
        if (thread->func != NULL)
            thread->func(thread, thread->arg);
        else
            TRACE_ERROR("Thread: No thread function available (terminated)");
        thread->state = THREAD_TERMINATED;
    }
    return NULL;
}
