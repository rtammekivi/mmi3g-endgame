#ifndef NAV_RGTRACE_H
#define NAV_RGTRACE_H

struct STraceChannel;

extern STraceChannel traceDebug __asm__("d_09cb7b34");
extern STraceChannel traceInfo __asm__("d_09cb7b44");
extern STraceChannel traceSpeech __asm__("d_09cb7b54");
extern STraceChannel traceError __asm__("d_09cb7b74");
extern STraceChannel traceWarning __asm__("d_09cb7b84");
extern STraceChannel traceState __asm__("d_09cb7b94");

void rgTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");

#endif
