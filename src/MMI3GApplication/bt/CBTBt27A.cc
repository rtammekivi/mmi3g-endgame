/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrl27A {
public:
    int bthsId() const __asm__("FUN_08825314");
};

class CBthsPhonebook27A {
public:
    void f088388bc(const int *a, const int *b) __asm__("FUN_088388bc");
    void g08837e18() __asm__("FUN_08837e18");

private:
    char m_0[0x300];
    CBthsHmiCtrl27A *m_hmi;
};

extern const CHBTraceInfo trace088388bc __asm__("d_09cfd574");
extern const char msgA088388bc[] __asm__("s_09663be8");
extern const char msgB088388bc[] __asm__("s_09663c14");
extern const char msgC088388bc[] __asm__("s_09663b78");
extern const char msgD088388bc[] __asm__("s_09663c30");
extern const char msgE088388bc[] __asm__("s_09663c38");

void CBthsPhonebook27A::f088388bc(const int *a, const int *b)
{
    CHBTrace trace(&trace088388bc);
    if (trace.isEnabled(64))
        trace.debug(msgA088388bc, m_hmi->bthsId(), *a);
    if (*b != 2) {
        trace.info(msgB088388bc);
    } else {
        trace.info(msgE088388bc, *a, *a == 1 ? msgC088388bc : msgD088388bc);
        if (*a == 1) {
            g08837e18();
        } else {
            int *s = (int *)(0xfc + (int)this);
            s[6] = 0;
            s[8] = 0;
            *(long long *)(s + 10) = 0;
            s[5] = 0;
        }
    }
}
