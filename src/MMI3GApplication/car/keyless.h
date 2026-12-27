#ifndef KEYLESS_H
#define KEYLESS_H

enum { EventWokeWithoutKey = 46, KeylessLimitMs = 300000 };

extern int keylessStart __asm__("keylessStart");

int startWithoutKey() __asm__("startWithoutKey");
int stayOnWithoutKey() __asm__("stayOnWithoutKey");
void onOffLogFrame(const unsigned char *d) __asm__("onOffLogFrame");
void onOffLogEvent(int event, int powerState, int lastOn) __asm__("onOffLogEvent");

#endif
