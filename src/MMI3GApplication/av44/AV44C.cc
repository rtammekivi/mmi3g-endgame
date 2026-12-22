/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5K3720C1Ei=0x089c3720 _ZN5K3720nwEj=0x0807e738 */
#include "CHBTrace.h"

struct K0fb0T {
    ~K0fb0T() {}
    K0fb0T &operator=(const K0fb0T &o)
    {
        m_a = o.m_a;
        m_b = o.m_b;
        return *this;
    }
    int m_a;
    int m_b;
};
struct K3720 {
    K3720(int v);
    void *operator new(unsigned n) throw();
    char m_d[40];
};
struct K0fb0M {
    K0fb0T add(K3720 *o) __asm__("FUN_08305dac");
    int has(K0fb0T *t) __asm__("FUN_08c77a40");
};

extern const K0fb0T g089bfb0c __asm__("d_09d0ad54");
extern const CHBTraceInfo ti089bfb0c __asm__("d_09d08bc8");
extern const char a_089bfb0c[] __asm__("s_0971ba9c");
extern const char b_089bfb0c[] __asm__("s_0971baa0");
extern const char c_089bfb0c[] __asm__("s_0971baa4");
extern const char FUN_089bfb0c[] __asm__("s_0971babc");
extern const char e_089bfb0c[] __asm__("s_0971bb08");

void f089bfb0c(char *self, int *key) __asm__("FUN_089bfb0c");
void f089bfb0c(char *self, int *key)
{
    CHBTrace t(&ti089bfb0c);
    int *o = (int *)(self + 0x17c);
    int w = o[13];
    if (w) {
        o[12] = *key;
        K0fb0T *cur = (K0fb0T *)(self + 0x170);
        if (g089bfb0c.m_a == cur->m_a && g089bfb0c.m_b == cur->m_b) {
            t.info(c_089bfb0c, *key ? a_089bfb0c : b_089bfb0c);
            *(K0fb0T *)(self + 0x170) = ((K0fb0M *)(self + 0x148))->add(new K3720(*(int *)(self + 0x1ac)));
        } else if (((K0fb0M *)(self + 0x148))->has((K0fb0T *)(self + 0x170))) {
            t.info(c_089bfb0c, *key ? a_089bfb0c : b_089bfb0c);
            *(K0fb0T *)(self + 0x170) = ((K0fb0M *)(self + 0x148))->add(new K3720(*(int *)(self + 0x1ac)));
        } else
            t.info(FUN_089bfb0c);
    } else {
        t.info(e_089bfb0c);
        int x = w;
        (*(void (**)(char *, int *))(*(char **)(self + 20) + 52))(self + 20, &x);
    }
}
