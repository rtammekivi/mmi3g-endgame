#ifndef CGMAPLAYERMANAGERREPORT_H
#define CGMAPLAYERMANAGERREPORT_H

#include "CHBString.h"

extern "C" int printf(const char *format, ...);

void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_file[] __asm__("s_0983ae88");
extern const char s_returned[] __asm__("s_0983ae64");
extern const char s_line[] __asm__("s_0983aea4");

#define HB_ASSERT(condition, line) \
    if (!(condition)) \
        hbAssertFailed(line, s_file);

#define REPORT_FAILURE(line, text) \
    { \
        CHBString message; \
        message.format(s_returned, s_file, line, text); \
        hbSyslog(0, 1, message.c_str()); \
        printf(s_line, message.c_str()); \
    }

#endif
