/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfoLightSwitch __asm__("d_09cfeb74");
extern const char sOff1[] __asm__("d_09677894");
extern const char sOn1[] __asm__("s_09677898");
extern const char sOff2[] __asm__("s_096778a0");
extern const char sOn2[] __asm__("d_096778a8");
extern const char sOff3[] __asm__("s_096778ac");
extern const char sOn3[] __asm__("d_096778b4");
extern const char sFmt[] __asm__("s_096778b8");

void traceLightSwitch(char *self, int set, const char *where, int value) __asm__("FUN_0886ae7c");

void traceLightSwitch(char *self, int set, const char *where, int value)
{
    CHBTrace trace(&traceInfoLightSwitch);
    trace.info(sFmt, !set ? sOff1 : sOn1, where, !*(int *)(self + 20) ? sOff2 : sOn2, !value ? sOff3 : sOn3);
}

extern const CHBTraceInfo traceInfoKombiSwitch __asm__("d_09cfefd0");
extern const char sOff1KombiSwitch[] __asm__("s_0967c42c");
extern const char sOn1KombiSwitch[] __asm__("s_0967c430");
extern const char sOff2KombiSwitch[] __asm__("s_0967c438");
extern const char sOn2KombiSwitch[] __asm__("s_0967c440");
extern const char sOff3KombiSwitch[] __asm__("s_0967c444");
extern const char sOn3KombiSwitch[] __asm__("s_0967c44c");
extern const char sFmtKombiSwitch[] __asm__("s_0967c450");

void traceKombiSwitch(char *self, int set, const char *where, int value) __asm__("FUN_08872378");

void traceKombiSwitch(char *self, int set, const char *where, int value)
{
    CHBTrace trace(&traceInfoKombiSwitch);
    trace.info(sFmtKombiSwitch, !set ? sOff1KombiSwitch : sOn1KombiSwitch, where, !*(int *)(self + 20) ? sOff2KombiSwitch : sOn2KombiSwitch, !value ? sOff3KombiSwitch : sOn3KombiSwitch);
}

extern const CHBTraceInfo traceInfoTaskSwitch __asm__("d_09cff300");
extern const char sOff1TaskSwitch[] __asm__("s_096801f4");
extern const char sOn1TaskSwitch[] __asm__("s_096801f8");
extern const char sOff2TaskSwitch[] __asm__("s_09680200");
extern const char sOn2TaskSwitch[] __asm__("s_09680208");
extern const char sOff3TaskSwitch[] __asm__("s_0968020c");
extern const char sOn3TaskSwitch[] __asm__("s_09680214");
extern const char sFmtTaskSwitch[] __asm__("s_09680218");

void traceTaskSwitch(char *self, int set, const char *where, int value) __asm__("FUN_08879994");

void traceTaskSwitch(char *self, int set, const char *where, int value)
{
    CHBTrace trace(&traceInfoTaskSwitch);
    trace.info(sFmtTaskSwitch, !set ? sOff1TaskSwitch : sOn1TaskSwitch, where, !*(int *)(self + 20) ? sOff2TaskSwitch : sOn2TaskSwitch, !value ? sOff3TaskSwitch : sOn3TaskSwitch);
}
