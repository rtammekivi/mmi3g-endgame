#ifndef SOTTRACE_H
#define SOTTRACE_H

struct STraceChannel;

extern STraceChannel sotError __asm__("d_09d6fc08");
extern STraceChannel sotWarning __asm__("d_09d6fc18");
extern STraceChannel sotDebug __asm__("d_09d6fc28");

void sotTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");

#endif
