#ifndef HANDLER_H
#define HANDLER_H

#include "device.h"

int handlerInit(void);
int handlerStart(DEVICE *dev);
void handlerReset(void);
void handlerDestroy(void);
void handlerTrigger(unsigned mod);

#endif
