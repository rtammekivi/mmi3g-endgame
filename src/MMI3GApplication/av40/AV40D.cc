/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6S3022AC1Ev=0x0842f0e8 _ZN6S3022AD1Ev=0x0842f108 */
#include "CHBTrace.h"

struct S3022A {
    S3022A();
    ~S3022A();
    unsigned char m_c;
    int m_d;
    short m_e;
    short m_f;
};

extern const CHBTraceInfo ti08430228 __asm__("d_09cdbf20");
extern const char fmt08430228[] __asm__("s_09513ec0");
extern int g08430228 __asm__("d_095d00b4");
void h08430228(char *, const unsigned char &, const unsigned char &, S3022A &) __asm__("FUN_0842b1d0");
typedef void (*Fn08430228)(char *, const unsigned char &, const unsigned char &, int *);

void f08430228(char *self, const unsigned char &a, const unsigned char &b, const unsigned char &c, const int &d, const short &e, const short &f) __asm__("FUN_08430228");
void f08430228(char *self, const unsigned char &a, const unsigned char &b, const unsigned char &c, const int &d, const short &e, const short &f)
{
    CHBTrace trace(&ti08430228);
    trace.info(fmt08430228, a, b, c, d, e, f);
    char *q = self + 20;
    const int &w = *(int *)(q + 108);
    int wv = w;
    if (wv) {
        if (g08430228) {
            S3022A s;
            s.m_c = c;
            s.m_d = d;
            s.m_e = e;
            s.m_f = f;
            h08430228(self + 0x380, a, b, s);
        } else {
            char *m = *(char **)(self + 20);
            int one = 2;
            (*(Fn08430228 *)(m + 124 + 12))(q, a, b, &one);
        }
    } else {
        char *m = *(char **)(self + 20);
        int one = 2;
        (*(Fn08430228 *)(m + 124 + 12))(q, a, b, &one);
    }
}
