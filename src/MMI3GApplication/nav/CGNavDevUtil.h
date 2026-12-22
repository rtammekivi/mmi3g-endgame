#ifndef CGNAVDEVUTIL_H
#define CGNAVDEVUTIL_H

const char *navFunctionName(int function) __asm__("FUN_08d883f8");
const char *navStateName(int state) __asm__("FUN_08d88e2c");
const char *navReasonName(int reason) __asm__("FUN_08d88318");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#endif
