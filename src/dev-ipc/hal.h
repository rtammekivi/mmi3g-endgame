#ifndef HAL_H
#define HAL_H

#include "thread.h"

int halInit(void) __asm__("FUN_08043100");
int halAttachInterrupt(void) __asm__("FUN_08043780");
void halDetachInterrupt(void) __asm__("FUN_08043900");
void halSetRxEvent(struct sigevent *event, thread_t *thread) __asm__("FUN_08043ac0");
void halClearRxEvent(void) __asm__("FUN_08043b00");
void halSetAckEvent(struct sigevent *event, thread_t *thread) __asm__("FUN_08043b40");
void halClearAckEvent(void) __asm__("FUN_08043b80");
void halSetNackEvent(struct sigevent *event, thread_t *thread) __asm__("FUN_08043bc0");
void halClearNackEvent(void) __asm__("FUN_08043be0");
void halSetErrorEvent(struct sigevent *event, thread_t *thread) __asm__("FUN_08043c00");
void halClearErrorEvent(void) __asm__("FUN_08043c20");
void halEnableErrorInterrupt(void) __asm__("FUN_08043dc0");
void halDisableErrorInterrupt(void) __asm__("FUN_08043de0");
void halClearErrorInterrupt(void) __asm__("FUN_08043e00");
void halResetError(void) __asm__("FUN_08043f80");
void halEnableRxInterrupt(void) __asm__("FUN_08043c40");
void halDisableRxInterrupt(void) __asm__("FUN_08043c80");
void halClearRxInterrupt(void) __asm__("FUN_08043cc0");
void halEnableAckInterrupt(void) __asm__("FUN_08043d00");
void halDisableAckInterrupt(void) __asm__("FUN_08043d40");
void halClearAckInterrupt(void) __asm__("FUN_08043d80");
void halStartRead(void) __asm__("FUN_08043e20");
void halStartWrite(unsigned repeat) __asm__("FUN_08043ea0");
void halEndRead(void) __asm__("FUN_08043f60");
void halEndWrite(void) __asm__("FUN_08043fa0");
void halDumpRegs(void) __asm__("FUN_08043fc0");
void halRead(int len, void *buf) __asm__("FUN_08043e40");
void halWrite(int len, const void *buf) __asm__("FUN_08043ec0");

#endif
