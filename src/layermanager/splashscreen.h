#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include "layermanager.h"

void startSplashScreen(const char *filename, Chip chip) __asm__("FUN_0804db88");
void stopSplashScreen(void) __asm__("FUN_0804e434");

#endif
