/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDiagA __asm__("d_09ce2e9c");
extern const CHBTraceInfo traceDiagB __asm__("d_09ce2e90");
extern const CHBTraceInfo traceDiagC __asm__("d_09ce2e78");
extern const char msgDiagA[] __asm__("s_0959ea14");
extern const char msgDiagB[] __asm__("s_0959ea44");
extern const char msgDiagC[] __asm__("s_0959ea70");

struct DiagTarget {
    void forwardA(const int &a, const int &b) __asm__("FUN_08604ba8");
    void forwardB(const int &a, const int &b) __asm__("FUN_086048b0");
    int start() __asm__("FUN_08604578");
};

typedef void (*DiagSlot)(void *self, const void *arg);

class CDiagnoseSpeech {
public:
    void requestA(const int &a, const int &b) __asm__("FUN_08601008");
    void requestB(const int &a, const int &b) __asm__("FUN_08601080");
    void requestC() __asm__("FUN_086010f8");

private:
    char m_4[0x110];
    DiagTarget *m_target;
};

void CDiagnoseSpeech::requestA(const int &a, const int &b)
{
    CHBTrace trace(&traceDiagA);
    trace.info(msgDiagA);
    if (m_target)
        m_target->forwardA(a, b);
    char *vt = *(char **)this + 64;
    int zero;
    zero = 0;
    (*(DiagSlot *)(vt + 52))(this, &zero);
}

void CDiagnoseSpeech::requestB(const int &a, const int &b)
{
    CHBTrace trace(&traceDiagB);
    trace.info(msgDiagB);
    if (m_target)
        m_target->forwardB(a, b);
    char *vt = *(char **)this + 64;
    int zero;
    zero = 0;
    (*(DiagSlot *)(vt + 56))(this, &zero);
}

void CDiagnoseSpeech::requestC()
{
    CHBTrace trace(&traceDiagC);
    trace.info(msgDiagC);
    if (m_target)
        m_target->start();
    char *vt = *(char **)this + 64;
    char one;
    one = 1;
    (*(DiagSlot *)(vt + 60))(this, &one);
}
