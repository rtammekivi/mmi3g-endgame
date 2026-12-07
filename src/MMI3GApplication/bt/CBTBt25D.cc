/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Item25 {
    int a;
};

struct Src25 {
    int count;
    Item25 *at(int i) __asm__("FUN_0806c590");
};

struct Dst25 {
    void add(Item25 *i) __asm__("FUN_08064d54");
    int assign(Src25 *s) __asm__("FUN_080b1208");
    char m_raw[16];
};

class C25 {
public:
    void f089881b0(Src25 *l) __asm__("FUN_089881b0");
    int done(Dst25 *d) __asm__("FUN_08836600");

private:
    char m_0[32];
    int m_20;
    Dst25 m_24;
    char m_34[52 - 52];
    Dst25 m_34b;
};

extern const CHBTraceInfo trace089881b0 __asm__("d_09d06a44");
extern const char msgA089881b0[] __asm__("s_096fc778");
extern const char msgB089881b0[] __asm__("s_096fc7a4");

void C25::f089881b0(Src25 *l)
{
    CHBTrace trace(&trace089881b0);
    if (m_20) {
        trace.info(msgA089881b0);
        for (int i = 0; i < l->count;)
            m_34b.add(l->at(i++));
    } else {
        trace.info(msgB089881b0);
        m_20 = 1;
        m_24.assign(l);
        done(&m_24);
    }
}
