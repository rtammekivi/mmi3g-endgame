#ifndef BTTIMER_H
#define BTTIMER_H
#include "dlist.h"

struct bt_timer {
    struct dl dl;
    void *owner;
    void (*cb)(struct bt_timer *t);
    unsigned int ms;
    int start;
};

extern struct dl bt_timers __asm__("d_083e9254");

int bt_os_getTime(void) __asm__("FUN_081d5bd0");
void bt_os_stopHw(void) __asm__("FUN_081d5c10");
void bt_os_resumeHw(void) __asm__("FUN_081d5c24");
#endif
