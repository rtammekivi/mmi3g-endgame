#ifndef HAL_H
#define HAL_H

struct sigevent;

int halInit(void) __asm__("FUN_08043100");
int halAttachInterrupt(void) __asm__("FUN_08043780");
void halDetachInterrupt(void) __asm__("FUN_08043900");
void halSetTxEvent(struct sigevent *event) __asm__("FUN_08043ac0");
void halClearTxEvent(void) __asm__("FUN_08043b00");
void halSetRxEvent(struct sigevent *event) __asm__("FUN_08043b40");
void halClearRxEvent(void) __asm__("FUN_08043b80");
void halEnableTxInterrupt(void) __asm__("FUN_08043c40");
void halDisableTxInterrupt(void) __asm__("FUN_08043c80");
void halAckTxInterrupt(void) __asm__("FUN_08043cc0");
void halEnableRxInterrupt(void) __asm__("FUN_08043d00");
void halDisableRxInterrupt(void) __asm__("FUN_08043d40");
void halAckRxInterrupt(void) __asm__("FUN_08043d80");
void halStartRead(void) __asm__("FUN_08043e20");
void halEndRead(void) __asm__("FUN_08043ea0");
void halSendAck(void) __asm__("FUN_08043f60");
void halSendNack(void) __asm__("FUN_08043fa0");
void halDumpRegs(void) __asm__("FUN_08043fc0");
void halRead(int len, void *buf) __asm__("FUN_08043e40");
void halWrite(int len, const void *buf) __asm__("FUN_08043ec0");

#endif
