/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceModeA __asm__("d_09cfa1b0");
extern const char textModeA1[] __asm__("s_09613858");
extern const char textModeA2[] __asm__("s_09613868");
extern const char textModeA3[] __asm__("s_09613878");
extern const CHBTraceInfo traceModeB __asm__("d_09cfa288");
extern const char textModeB1[] __asm__("s_09614398");
extern const char textModeB2[] __asm__("s_096143a8");
extern const char textModeB3[] __asm__("s_096143b8");

struct CPMMEModeTraceA {
    void onMode(int a, int mode) __asm__("FUN_087c2b5c");
};

struct CPMMEModeTraceB {
    void onMode(int a, int mode) __asm__("FUN_087c3910");
};

void CPMMEModeTraceA::onMode(int a, int mode)
{
    CHBTrace trace(&traceModeA);
    switch (mode) {
    case 1:
        trace.info(textModeA1);
        break;
    case 2:
        trace.info(textModeA2);
        break;
    case 3:
        trace.info(textModeA3);
        break;
    }
}

void CPMMEModeTraceB::onMode(int a, int mode)
{
    CHBTrace trace(&traceModeB);
    switch (mode) {
    case 1:
        trace.info(textModeB1);
        break;
    case 2:
        trace.info(textModeB2);
        break;
    case 3:
        trace.info(textModeB3);
        break;
    }
}
