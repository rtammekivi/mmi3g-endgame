#ifndef DBMTRACE_H
#define DBMTRACE_H

struct STraceChannel;

extern STraceChannel traceNavError __asm__("d_09a5b6a4");
extern STraceChannel traceDbm __asm__("d_09a5be28");

void dbmTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");

#endif
