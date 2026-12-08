/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08432920 __asm__("d_09cdbf90");
extern const char s0_08432920[] __asm__("s_09514b50");
extern const char s1_08432920[] __asm__("s_09514b58");
extern const char s2_08432920[] __asm__("s_09514b64");
extern const char sd_08432920[] __asm__("s_09514b2c");
extern const char fmt1_08432920[] __asm__("s_09515d70");
extern const char fmt2_08432920[] __asm__("s_09515dcc");
extern const char fmt3_08432920[] __asm__("s_09515e30");
extern int tmo08432920 __asm__("d_095d00ac");
extern int flag08432920 __asm__("d_095d00bc");

struct C08432920 {
    char pad[4];
    unsigned char m_4;
    unsigned char m_5;
};

struct D08432920 {
    int a;
    int b;
};

int g_08432920(C08432920 *) __asm__("FUN_0843352c");
int f1_08432920(char *, C08432920 *, int *, unsigned char *) __asm__("FUN_08431ca4");
int f2_08432920(char *, int *) __asm__("FUN_08431084");
int f3_08432920(char *) __asm__("FUN_08430e54");
int devctl08432920(char *, int, int *, int, int, int) __asm__("FUN_0808028c");
int errno08432920(char *) __asm__("FUN_08082e10");

int f08432920(char *self, C08432920 *a, int x) __asm__("FUN_08432920");
int f08432920(char *self, C08432920 *a, int x)
{
    CHBTrace t(&ti08432920);
    unsigned char s = a->m_4;
    unsigned char k = a->m_5;
    int ty = g_08432920(a);
    const char *str = sd_08432920;
    switch (ty) {
    case 0: str = s0_08432920; break;
    case 1: str = s1_08432920; break;
    case 2: str = s2_08432920; break;
    }
    t.info(fmt1_08432920, s, k, str, x);
    int ok = 0;
    unsigned char b = 0;
    int e = 8;
    ok = f1_08432920(self, a, &e, &b);
    if (ok) {
        D08432920 d;
        d.a = b;
        int v20 = g_08432920(a);
        d.b = f2_08432920(self, &v20);
        devctl08432920(self, 0x8008050c, &d.a, 8, 0, tmo08432920);
        int en = errno08432920(self);
        t.info(fmt2_08432920, d.b, d.a, en);
        switch (en) {
        case 0: ok = 1; break;
        case 1: ok = 0; break;
        case 2: ok = 1; break;
        case 3: ok = 0; break;
        }
    } else {
        t.error(fmt3_08432920);
    }
    if (flag08432920)
        ok = 1;
    if (ok) {
        if (x)
            ok = f3_08432920(self);
    }
    return ok;
}
