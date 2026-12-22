#ifndef HANDLER_H
#define HANDLER_H

void handlerSort(void) __asm__("FUN_08046660");
int handlerInit(void) __asm__("FUN_08046b00");
void handlerExit(void) __asm__("FUN_08046e60");
void handlerStart(void) __asm__("FUN_08046f60");
void handlerStop(void) __asm__("FUN_08046fa0");
void handlerWake(unsigned char data) __asm__("FUN_08046fc0");

#endif
