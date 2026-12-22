#ifndef UPTIME_H
#define UPTIME_H

#include <sys/types.h>

void uptimeStart(void) __asm__("FUN_080444c0");
_Uint64t uptimeMs(void) __asm__("FUN_08044500");

#endif
