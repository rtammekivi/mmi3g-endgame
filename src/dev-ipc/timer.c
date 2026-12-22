#include <stdlib.h>
#include "trace.h"
#include "timer.h"

ipc_timer_t *timerCreate(struct sigevent *event)
{
    ipc_timer_t *timer = NULL;

    if (event != NULL) {
        timer = calloc(1, sizeof(*timer));
        if (timer != NULL) {
            if (timer_create(CLOCK_REALTIME, event, &timer->id) == -1) {
                TRACE_ERROR("Timer: Can't create ('%s')", strerror(errno));
                free(timer);
                timer = NULL;
            }
        }
    }
    return timer;
}

void timerDestroy(ipc_timer_t *timer)
{
    if (timer == NULL)
        return;
    if (timer_delete(timer->id) == -1)
        TRACE_ERROR("Timer: Can't delete ('%s')", strerror(errno));
    free(timer);
}

void timerSet(ipc_timer_t *timer, unsigned value, unsigned interval)
{
    if (timer != NULL) {
        timer->run.it_value.tv_sec = value / 1000;
        timer->run.it_value.tv_nsec = (value - (_Uint64t)timer->run.it_value.tv_sec * 1000) * 1000000;
        timer->run.it_interval.tv_sec = interval / 1000;
        timer->run.it_interval.tv_nsec = (interval - (_Uint64t)timer->run.it_interval.tv_sec * 1000) * 1000000;
        timer->stop.it_value.tv_sec = timer->stop.it_interval.tv_sec = 0;
        timer->stop.it_value.tv_nsec = timer->stop.it_interval.tv_nsec = 0;
    }
}

int timerStart(ipc_timer_t *timer)
{
    if (timer != NULL) {
        if (timer_settime(timer->id, 0, &timer->run, NULL) != -1)
            return 0;
        TRACE_ERROR("Timer: Can't start ('%s')", strerror(errno));
    }
    return -1;
}

int timerStop(ipc_timer_t *timer)
{
    if (timer != NULL) {
        if (timer_settime(timer->id, 0, &timer->stop, NULL) != -1)
            return 0;
        TRACE_ERROR("Timer: Can't stop ('%s')", strerror(errno));
    }
    return -1;
}
