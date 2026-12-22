#ifndef CHBSWDLDEBUGLOG_H
#define CHBSWDLDEBUGLOG_H

void swdlDebugLog(const char *format, ...) __asm__("FUN_08f9e844");
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");
extern "C" int *__get_errno_ptr() __asm__("FUN_0804acc0");
void hbSleep(int milliseconds) __asm__("FUN_08080784");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#endif
