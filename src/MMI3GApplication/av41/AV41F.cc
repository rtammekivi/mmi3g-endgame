/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct T8604 {
    unsigned short m_v;
    const unsigned short &get() const { return m_v; }
};
struct S8604 {
    int m_kind;
    short m_pad;
    T8604 m_t;
    int m_b;
    int m_c;
};
struct K8604M {
    char m_pad[20];
    S8604 m_s;
};

extern const CHBTraceInfo ti089b8604 __asm__("d_09d08928");
extern const char f11_089b8604[] __asm__("s_09719500");
extern const char f12_089b8604[] __asm__("s_0971952c");
extern const char f1_089b8604[] __asm__("s_0971955c");
extern const char f14_089b8604[] __asm__("s_09719584");
extern const char f10_089b8604[] __asm__("s_097195ac");
extern const char f8_089b8604[] __asm__("s_097195cc");
extern const char f9_089b8604[] __asm__("s_097195ec");
extern const char fd_089b8604[] __asm__("s_09719614");
extern const short g089b8604 __asm__("d_09d0885c");
char *a089b8604(int p) __asm__("FUN_0904fc84");
char *b089b8604(int p) __asm__("FUN_0904fc98");
int c089b8604(char *p) __asm__("FUN_08c5d65c");
void d089b8604(char *self, int v) __asm__("FUN_089b7d10");
void e089b8604(char *self, K8604M *m) __asm__("FUN_089b7f80");

void f089b8604(char *self, K8604M *m) __asm__("FUN_089b8604");
void f089b8604(char *self, K8604M *m)
{
    CHBTrace trace(&ti089b8604);
    unsigned z, a;
    int k = m->m_s.m_kind;
    switch (k) {
    case 11:
        trace.info(f11_089b8604, *(int *)(self + 124 + 60));
        c089b8604(a089b8604(*(int *)(self + 0xbc + 4)));
        c089b8604(b089b8604(*(int *)(self + 0xbc + 4)));
        *(int *)(self + 0x17c + 20) = 1;
        if (*(int *)(self + 0x17c + 16)) {
            d089b8604(self, 1);
            char *vt = *(char **)(self + 20);
            z = 0;
            (*(void (**)(char *, unsigned *))(vt + 20))(self + 20, &z);
        }
        break;
    case 12: {
        trace.info(f12_089b8604, *(int *)(self + 124 + 60));
        int zero = 0;
        *(int *)(self + 0x190) = zero;
        d089b8604(self, 0);
        *(short *)(self + 0xc8) = g089b8604;
        *(short *)(self + 0xca) = zero;
        char *vt = *(char **)(self + 20);
        a = 4;
        (*(void (**)(char *, unsigned *))(vt + 20))(self + 20, &a);
        break;
    }
    case 1:
    case 4:
    case 7:
        trace.info(f1_089b8604, *(int *)(self + 124 + 60));
        e089b8604(self, m);
        break;
    case 14: {
        const S8604 &s = m->m_s;
        const T8604 &t = m->m_s.m_t;
        trace.warning(f14_089b8604, t.get(), s.m_b, s.m_c, *(int *)(self + 124 + 60));
        __asm__ volatile("" : : "r"(m));
        break;
    }
    case 10:
        trace.error(f10_089b8604, m->m_s.m_t.get(), *(int *)(self + 124 + 60));
        __asm__ volatile("" : : "r"(m));
        break;
    case 8:
        trace.error(f8_089b8604, m->m_s.m_t.get(), *(int *)(self + 124 + 60));
        __asm__ volatile("" : : "r"(m));
        break;
    case 9:
        trace.error(f9_089b8604, m->m_s.m_t.get(), *(int *)(self + 124 + 60));
        __asm__ volatile("" : : "r"(m));
        break;
    case 6:
        break;
    default:
        trace.error(fd_089b8604, k);
        break;
    }
    __asm__ volatile("" : : "r"(self));
}
