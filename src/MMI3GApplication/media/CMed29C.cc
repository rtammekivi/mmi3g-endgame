/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 */
#include "CHBTrace.h"

class CPlayerStatus {
public:
    CPlayerStatus(const CPlayerStatus &status);
    ~CPlayerStatus();

    int m_state;
    int m_4;
};

extern const CHBTraceInfo t0877d520 __asm__("d_09cf839c");
extern const char s0877d520a[] __asm__("s_095ed314");
extern const char s0877d520b[] __asm__("s_095ed33c");
extern const char s0877d520c[] __asm__("s_095ed364");
extern const char s0877d520d[] __asm__("s_095ed38c");
extern const char s0877d520e[] __asm__("s_095ed3b8");
extern const char s0877d520f[] __asm__("s_095ed270");
extern const char s0877d520g[] __asm__("s_095ed3e4");
const char *n0877d520a(int v) __asm__("FUN_08f74d74");
const char *n0877d520b(int v) __asm__("FUN_08f74cfc");

struct V0877d520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const int &a);
};

void f0877d520(char *self, int *msg) __asm__("FUN_0877d520");
void f0877d520(char *self, int *msg)
{
    int zero = 0;
    CHBTrace trace(&t0877d520);
    switch (msg[7]) {
    case 0x80000001:
        trace.info(s0877d520a);
        {
            int *p = (int *)(*(char **)(self + 0x8f0) + 124);
            __asm__("" : "+r"(p));
            int v = *p;
            if (trace.isEnabled(64))
                trace.debug(s0877d520b, n0877d520a(v));
        }
        break;
    case 0x80000000: {
        trace.info(s0877d520c);
        char *store = *(char **)(self + 0x8f0);
        char *b = store + 64;
        __asm__("" : "+r"(b));
        int *pb = (int *)(store + 0x80);
        if (*(int *)(b + 44) == 2) {
            char *q = self + 0x2e7c;
            *(int *)(q + 8) = 1;
            int v = *pb;
            if (v == 0) {
                *(int *)(q + 12) = 1;
            } else {
                trace.warning(s0877d520d, n0877d520b(v));
                *(int *)(q + 12) = zero;
            }
        } else {
            trace.warning(s0877d520e);
            char *o = self + 0x3f8;
            char *vp = *(char **)o;
            int z = zero;
            (*(void (**)(char *, int *))(vp + 28))(o, &z);
        }
        char *s2 = *(char **)(self + 0x8ec);
        if (*(int *)(s2 + 0x124) == 2) {
            CPlayerStatus st(*(CPlayerStatus *)(s2 + 104));
            if (st.m_state == 1 || st.m_state == 2) {
                trace.info(s0877d520f);
                ((V0877d520 *)(self + 0x3f8))->v7(*(int *)(self + 0x2e88));
            }
        } else {
            trace.warning(s0877d520g);
            char *o = self + 0x3f8;
            char *vp = *(char **)o;
            int z = 0;
            (*(void (**)(char *, int *))(vp + 28))(o, &z);
        }
        break;
    }
    }
}
