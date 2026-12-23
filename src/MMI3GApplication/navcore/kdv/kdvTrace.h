#ifndef KDVTRACE_H
#define KDVTRACE_H

struct STraceChannel;

extern STraceChannel traceKdvWarning __asm__("d_09a5b694");
extern STraceChannel traceKdvError __asm__("d_09a5b6a4");
extern STraceChannel traceKdv __asm__("d_09a5bfa4");
extern STraceChannel traceKdvWay __asm__("d_09a5bfc4");

void kdvTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");

#endif
