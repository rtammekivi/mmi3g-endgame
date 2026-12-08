/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCSend __asm__("d_09cd9580");
extern const char msgSubwooferSetGet[] __asm__("s_094e28b4");
extern const char msgSubwooferActivitySetGet[] __asm__("s_094e28d4");
extern const char msgSpeechOptimizingSetGet[] __asm__("s_094e28fc");
extern const char msgSubwooferSetGet2[] __asm__("s_094e28b4");

struct CAmpSendTargetSubwooferSetGet {
    int set(int value) __asm__("FUN_08382730");
    int update() __asm__("FUN_08371848");
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpSubSubwooferSetGet {
    char m_pad[56];
    CAmpSendTargetSubwooferSetGet *m_target;
};

struct CAmpSendTargetSubwooferActivitySetGet {
    int set(int value) __asm__("FUN_08382abc");
    int update() __asm__("FUN_083739e8");
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpSubSubwooferActivitySetGet {
    char m_pad[28];
    CAmpSendTargetSubwooferActivitySetGet *m_target;
};

struct CAmpSendTargetSpeechOptimizingSetGet {
    int set(int value) __asm__("FUN_08382a64");
    int update() __asm__("FUN_08373754");
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpSubSpeechOptimizingSetGet {
    char m_pad[32];
    CAmpSendTargetSpeechOptimizingSetGet *m_target;
};

struct CAmpSendTargetSubwooferSetGet2 {
    int set(int value) __asm__("FUN_08382788");
    int update() __asm__("FUN_08371afc");
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpSubSubwooferSetGet2 {
    char m_pad[52];
    CAmpSendTargetSubwooferSetGet2 *m_target;
};

class CAmpLC {
public:
    void sendSubwooferSetGet(int value) __asm__("FUN_08383398");
    void sendSubwooferActivitySetGet(int value) __asm__("FUN_08383404");
    void sendSpeechOptimizingSetGet(int value) __asm__("FUN_08383470");
    void sendSubwooferSetGet2(int value) __asm__("FUN_083834dc");

private:
    char m_pad[64];
    char m_rest[512];
};

void CAmpLC::sendSubwooferSetGet(int value)
{
    CHBTrace trace(&traceAmpLCSend);
    trace.info(msgSubwooferSetGet);
    CAmpSubSubwooferSetGet *s = (CAmpSubSubwooferSetGet *)((char *)this + 64);
    s->m_target->set(value);
    s->m_target->update();
    s->m_target->finish(2);
}

void CAmpLC::sendSubwooferActivitySetGet(int value)
{
    CHBTrace trace(&traceAmpLCSend);
    trace.info(msgSubwooferActivitySetGet);
    CAmpSubSubwooferActivitySetGet *s = (CAmpSubSubwooferActivitySetGet *)((char *)this + 124);
    s->m_target->set(value);
    s->m_target->update();
    s->m_target->finish(2);
}

void CAmpLC::sendSpeechOptimizingSetGet(int value)
{
    CHBTrace trace(&traceAmpLCSend);
    trace.info(msgSpeechOptimizingSetGet);
    CAmpSubSpeechOptimizingSetGet *s = (CAmpSubSpeechOptimizingSetGet *)((char *)this + 124);
    s->m_target->set(value);
    s->m_target->update();
    s->m_target->finish(2);
}

void CAmpLC::sendSubwooferSetGet2(int value)
{
    CHBTrace trace(&traceAmpLCSend);
    trace.info(msgSubwooferSetGet2);
    CAmpSubSubwooferSetGet2 *s = (CAmpSubSubwooferSetGet2 *)((char *)this + 64);
    s->m_target->set(value);
    s->m_target->update();
    s->m_target->finish(0);
}
