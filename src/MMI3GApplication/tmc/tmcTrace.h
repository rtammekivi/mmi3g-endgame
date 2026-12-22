#ifndef TMCTRACE_H
#define TMCTRACE_H

struct CTmcTraceLevel {
    int m_0[4];
};

extern CTmcTraceLevel tmcNotice __asm__("d_09c90990");
extern CTmcTraceLevel tmcWarning __asm__("d_09c90980");
extern CTmcTraceLevel tmcProblem __asm__("d_09c90970");
extern CTmcTraceLevel tmcError __asm__("d_09c90960");
extern CTmcTraceLevel tmcDump __asm__("d_09c90950");
extern CTmcTraceLevel tmcInfo __asm__("d_09c90940");
extern CTmcTraceLevel tmcDebug __asm__("d_09c90930");

void navTrace(CTmcTraceLevel *level, const char *format, ...) __asm__("FUN_08e832b0");
void tmcInitTrace(int restarted) __asm__("FUN_08261064");
void tmcTraceHex(const char *name, int nested, const void *data, int size) __asm__("FUN_082611b8");
void tmcTraceAscii85(const char *name, int nested, const void *data, int size) __asm__("FUN_082611e4");

#endif
