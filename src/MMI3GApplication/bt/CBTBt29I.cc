/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrl29I {
public:
    int bthsId() const __asm__("FUN_08825314");

    char m_0[0x134];
    char *m_134;
};

class CBthsPhonebook29I {
public:
    int f0883758c(int a, int b) __asm__("FUN_0883758c");

private:
    char m_0[0x300];
    CBthsHmiCtrl29I *m_hmi;
};

extern const CHBTraceInfo trace0883758c __asm__("d_09cfd5e0");
extern const char msg0883758c[] __asm__("s_09663530");
void sub88362d8(CBthsPhonebook29I *o) __asm__("FUN_088362d8");

typedef int (*Fn29I)(char *, int, int, int, int);

int CBthsPhonebook29I::f0883758c(int a, int b)
{
    CHBTrace trace(&trace0883758c);
    if (trace.isEnabled(64))
        trace.debug(msg0883758c, m_hmi->bthsId());
    sub88362d8(this);
    register int k __asm__("r1") = 0x134;
    __asm__("" : "+r"(k));
    char *proxy = *(char **)((char *)m_hmi + k);
    if (proxy) {
        register char *vt __asm__("r0");
        k -= 88;
        ((Fn29I)*(int *)((vt = *(char **)proxy) + k))(proxy, 0, 0, 1, b);
    }
    return 1;
}
