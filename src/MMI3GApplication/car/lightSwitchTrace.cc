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
