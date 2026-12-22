#ifndef TIMER_H
#define TIMER_H

#include <time.h>
#include <sys/siginfo.h>

typedef struct ipc_timer {
    timer_t id;
    struct itimerspec run;
    struct itimerspec stop;
} ipc_timer_t;

ipc_timer_t *timerCreate(struct sigevent *event) __asm__("FUN_0804d3a0");
void timerDestroy(ipc_timer_t *timer) __asm__("FUN_0804d4c0");
void timerSet(ipc_timer_t *timer, unsigned value, unsigned interval) __asm__("FUN_0804d600");
int timerStart(ipc_timer_t *timer) __asm__("FUN_0804d6a0");
int timerStop(ipc_timer_t *timer) __asm__("FUN_0804d7c0");

#endif
