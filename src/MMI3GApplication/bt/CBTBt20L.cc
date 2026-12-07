/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct ListL {
    int m_count;
};

struct StrAcc {
    void reset() __asm__("FUN_0806e1c4");
    void append(const void *s) __asm__("FUN_08064d54");
};

struct Sink38 {
    int commit(StrAcc *acc) __asm__("FUN_08836600");
    char m_[8];
};

class CBthsL {
public:
    int f0883d3e8(ListL *list) __asm__("FUN_0883d3e8");

private:
    char m_0[56];
    Sink38 m_38;
    char m_40[0x2d4 - 64];
    StrAcc m_2d4;
    char m_2d8[0x300 - 0x2d4 - sizeof(StrAcc)];
    void *m_300;
};

int getName08825314(void *o) __asm__("FUN_08825314");
const void *at080643b4(ListL *l, int i) __asm__("FUN_080643b4");

extern const CHBTraceInfo trace0883d3e8 __asm__("d_09cfd670");
extern const char msg0883d3e8[] __asm__("s_09664aa0");

int CBthsL::f0883d3e8(ListL *list)
{
    CHBTrace trace(&trace0883d3e8);
    if (trace.isEnabled(64))
        trace.debug(msg0883d3e8, getName08825314(m_300));
    m_2d4.reset();
    for (int i = 0; i < list->m_count;)
        m_2d4.append(at080643b4(list, i++));
    m_38.commit(&m_2d4);
    return 1;
}
