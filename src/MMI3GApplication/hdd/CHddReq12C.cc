/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

void *operator new(unsigned) __asm__("FUN_0807e738");
struct Key0853 {
    int m_a;
    int m_b;
};
struct Msg0853 {
    char m_pad[84];
};
extern const CHBTraceInfo i0852e884 __asm__("d_09cdf8e0");
extern const char s0852e884[] __asm__("s_0954fe44");
int c0852e884(char *, int *) __asm__("FUN_0853c654");
void keyctor0853(Key0853 *k, const int *mode, int v) __asm__("FUN_08533930");
void msgctor0853(Msg0853 *m, const Key0853 *k, int kind, int p, int z1, int z2) __asm__("FUN_08533ad4");
void send0853(char *target, Msg0853 *m) __asm__("FUN_08533a14");

void f0852e884(char *self) __asm__("FUN_0852e884");
void f0852e884(char *self)
{
    CHBTrace t(&i0852e884);
    int v;
    if (c0852e884(self + 0xd4, &v) == 1) {
        t.info(s0852e884);
        Key0853 key;
        int mode = 0;
        keyctor0853(&key, &mode, 0);
        char *tgt = self + 0xa4;
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 14, 0, v, 0);
        send0853(tgt, m);
    }
}

extern const CHBTraceInfo i0852ead4 __asm__("d_09cdf904");
extern const char s0852ead4[] __asm__("s_0954ff00");
extern int g0852ead4 __asm__("d_09a379f8");
void a0852ead4(char *) __asm__("FUN_0852e720");
void b0852ead4(int) __asm__("FUN_08094a38");
void c0852ead4(int, int, int) __asm__("FUN_08094afc");
void d0852ead4(char *, int) __asm__("FUN_0852e94c");

void f0852ead4(char *self, int *msg) __asm__("FUN_0852ead4");
void f0852ead4(char *self, int *msg)
{
    CHBTrace t(&i0852ead4);
    int id = msg[5];
    char *s = self + 0xbc;
    if (id == *(int *)(s + 20)) {
        if (g0852ead4) {
            a0852ead4(self);
            g0852ead4 = 0;
            b0852ead4(*(int *)(s + 20));
            c0852ead4(*(int *)(s + 20), 2000, -1);
        }
        d0852ead4(self, 0);
        return;
    }
    t.warning(s0852ead4);
    a0852ead4(self);
}
