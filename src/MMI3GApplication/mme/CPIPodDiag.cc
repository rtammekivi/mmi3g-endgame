/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPIPodNamePairC1ERKS_=0x085e5b88 _ZN14CPIPodNamePairD1Ev=0x085e4fc4 _ZN14CPIPodDiagBigAC1ERK14CPIPodNamePair=0x085e610c _ZN14CPIPodDiagBigAD1Ev=0x085e5bc0 _ZN14CPIPodDiagBigBC1ERK14CPIPodNamePair=0x085e5f68 _ZN14CPIPodDiagBigBD1Ev=0x085e5c5c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDiagA __asm__("d_09ce1f0c");
extern const CHBTraceInfo traceDiagB __asm__("d_09ce1f48");
extern const char msgDiagA[] __asm__("s_09594a5c");
extern const char msgDiagB[] __asm__("s_09594abc");

class CPIPodDiagObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void notifySum(const int &sum, void *target);

    void clear() __asm__("FUN_085e515c");
    void notify() __asm__("FUN_085e512c");

    char m_pad4[0xbc - 4];
    char m_pad_bc[28];
    int m_a;
    int m_b;
};

void CPIPodDiagObj::notify()
{
    notifySum(m_a + m_b, &m_b);
}

void CPIPodDiagObj::clear()
{
    CHBTrace trace(&traceDiagA);
    trace.info(msgDiagA);
    m_a = 0;
    m_b = 0;
}

void ipodDiagWarn() __asm__("FUN_085e5308");

void ipodDiagWarn()
{
    CHBTrace trace(&traceDiagB);
    trace.warning(msgDiagB);
}

int ipodDiagInvoke(void *cb, void *arg, void *a) __asm__("FUN_080834e8");

struct CPIPodNamePair {
    CPIPodNamePair(const CPIPodNamePair &o);
    ~CPIPodNamePair();

    char m_d[12];
};

struct CPIPodDiagBigA {
    CPIPodDiagBigA(const CPIPodNamePair &p);
    ~CPIPodDiagBigA();

    char m_d[60];
};

struct CPIPodDiagBigB {
    CPIPodDiagBigB(const CPIPodNamePair &p);
    ~CPIPodDiagBigB();

    char m_d[52];
};

void ipodDiagSend(void *out, const void *big) __asm__("FUN_08083618");
void ipodDiagCbA(CPIPodNamePair **self, void *out) __asm__("FUN_085e5c00");
void ipodDiagCbB(CPIPodNamePair **self, void *out) __asm__("FUN_085e5c8c");

void ipodDiagCbA(CPIPodNamePair **self, void *out)
{
    CPIPodDiagBigA big((CPIPodNamePair)**self);
    ipodDiagSend(out, &big);
}

void ipodDiagCbB(CPIPodNamePair **self, void *out)
{
    CPIPodDiagBigB big((CPIPodNamePair)**self);
    ipodDiagSend(out, &big);
}
void ipodDiagForwardA(int a, int b) __asm__("FUN_085e5998");
void ipodDiagForwardB(int a, int b) __asm__("FUN_085e59c0");

void ipodDiagForwardA(int a, int b)
{
    ipodDiagInvoke((void *)ipodDiagCbA, &a, (void *)b);
}

void ipodDiagForwardB(int a, int b)
{
    ipodDiagInvoke((void *)ipodDiagCbB, &a, (void *)b);
}
