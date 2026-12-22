#ifndef WATCHDOG_H
#define WATCHDOG_H

struct sigevent;

#define WATCHDOG_RX 1
#define WATCHDOG_TX 2

int watchdogCreate(struct sigevent *rxEvent, struct sigevent *txEvent) __asm__("FUN_0804dd40");
void watchdogDestroy(void) __asm__("FUN_0804dde0");
void watchdogElapsed(unsigned char which) __asm__("FUN_0804de20");
unsigned char watchdogGetElapsed(void) __asm__("FUN_0804dfa0");
void watchdogClearElapsed(void) __asm__("FUN_0804dfc0");
void watchdogStart(void) __asm__("FUN_0804dfe0");
void watchdogStop(void) __asm__("FUN_0804e120");
void watchdogRestart(unsigned char which) __asm__("FUN_0804e280");
void watchdogSend(void) __asm__("FUN_0804e400");

#endif
