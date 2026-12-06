/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioState __asm__("d_09cd95cc");
extern const char msgEnteringState[] __asm__("s_094e2ea0");
extern const char nameUnused[] __asm__("s_094e2e7c");
extern const char nameConnected[] __asm__("s_094e2e4c");
extern const char nameFadedOut[] __asm__("s_094e2e20");
extern const char namePendingFadeIn[] __asm__("s_094e2e0c");
extern const char nameFadedIn[] __asm__("s_094e2dfc");
extern const char namePendingFadeOut[] __asm__("s_094e2de4");
extern const char nameStopped[] __asm__("s_094e2db0");
extern const char namePendingReject[] __asm__("s_094e2d9c");

struct CStateUnused {
    void enter() __asm__("FUN_08383c04");
};
struct CStateConnected {
    void enter() __asm__("FUN_08383d0c");
};
struct CStateFadedOut {
    void enter() __asm__("FUN_08383e14");
};
struct CStatePendingFadeIn {
    void enter() __asm__("FUN_08383e98");
};
struct CStateFadedIn {
    void enter() __asm__("FUN_08383f1c");
};
struct CStatePendingFadeOut {
    void enter() __asm__("FUN_08384024");
};
struct CStateStopped {
    void enter() __asm__("FUN_083840a8");
};
struct CStatePendingReject {
    void enter() __asm__("FUN_0838412c");
};

void CStateUnused::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, nameUnused);
}

void CStateConnected::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, nameConnected);
}

void CStateFadedOut::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, nameFadedOut);
}

void CStatePendingFadeIn::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, namePendingFadeIn);
}

void CStateFadedIn::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, nameFadedIn);
}

void CStatePendingFadeOut::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, namePendingFadeOut);
}

void CStateStopped::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, nameStopped);
}

void CStatePendingReject::enter()
{
    CHBTrace trace(&traceAudioState);
    trace.info(msgEnteringState, namePendingReject);
}
