/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08791d20 __asm__("d_09cf8be0");
extern const char fmtInfo08791d20[] __asm__("s_095f830c");
extern const char fmtSame08791d20[] __asm__("s_095f8328");
extern const char fmtShort08791d20[] __asm__("s_095f8364");

struct Bytes08791d20 {
    int m_count;
    char *at(int i) __asm__("FUN_0832be04");
};

struct Post08791d20 {
    void post(unsigned id, int v) __asm__("FUN_08718b30");
};

struct Cls08791d20 {
    void f(int a, long long id, Bytes08791d20 *l) __asm__("FUN_08791d20");

    char m_pad0[32];
    Post08791d20 m_20;
    char m_pad24[0x80c - 32 - sizeof(Post08791d20)];
    char m_80c;
    char m_80d;
};

void Cls08791d20::f(int a, long long id, Bytes08791d20 *l)
{
    CHBTrace trace(&trace08791d20);
    if (a == 3) {
        if (id == 0x140031) {
            if (l->m_count > 1) {
                if (*l->at(0) != 90 && *l->at(1) != 90) {
                    trace.info(fmtInfo08791d20, *l->at(0), *l->at(1));
                    m_80c = *l->at(0);
                    m_80d = *l->at(1);
                } else {
                    trace.warning(fmtSame08791d20, m_80c, m_80d);
                }
            } else {
                trace.warning(fmtShort08791d20);
            }
            m_20.post(0x80000003, 0);
        }
    }
}
