/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceBaseDBL __asm__("d_09cfa5f4");
extern const CHBTraceInfo traceRecorderA __asm__("d_09cf7f24");
extern const CHBTraceInfo traceRecorderB __asm__("d_09cf7f18");
extern const CHBTraceInfo traceDBL __asm__("d_09cfa624");
extern const CHBTraceInfo traceExternal __asm__("d_09ce1978");
extern const char msgRecorderA[] __asm__("s_095e8b64");
extern const char msgRecorderB[] __asm__("s_095e8b8c");
extern const char msgDBL[] __asm__("s_09627f04");
extern const char msgExternal[] __asm__("s_0958d168");

class CPMMEBaseDBLCtrl {
public:
    void stub() __asm__("FUN_087d2218");
};

class CPMMEMediaRecorderPresCtrl {
public:
    void stubA() __asm__("FUN_0877490c");
    void stubB() __asm__("FUN_08774954");
};

class CPMMEPlayerDBLCtrl {
public:
    void stub() __asm__("FUN_087d21d0");
};

class CPExternalMediaPlayer {
public:
    int stub() __asm__("FUN_085d38fc");
};

void CPMMEBaseDBLCtrl::stub()
{
    CHBTrace trace(&traceBaseDBL);
}

void CPMMEMediaRecorderPresCtrl::stubA()
{
    CHBTrace trace(&traceRecorderA);
    trace.info(msgRecorderA);
}

void CPMMEMediaRecorderPresCtrl::stubB()
{
    CHBTrace trace(&traceRecorderB);
    trace.info(msgRecorderB);
}

void CPMMEPlayerDBLCtrl::stub()
{
    CHBTrace trace(&traceDBL);
    trace.info(msgDBL);
}

int CPExternalMediaPlayer::stub()
{
    CHBTrace trace(&traceExternal);
    trace.warning(msgExternal);
    return 89;
}
