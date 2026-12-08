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
void keyctor0853(Key0853 *k, const int *mode, int v) __asm__("FUN_08533930");
void msgctor0853(Msg0853 *m, const Key0853 *k, int kind, int p, int z1, int z2) __asm__("FUN_08533ad4");
void send0853(char *target, Msg0853 *m) __asm__("FUN_08533a14");

extern const CHBTraceInfo i08530a04 __asm__("d_09cdf984");
extern const char s08530a04[] __asm__("s_09550ca8");

void f08530a04(char *self) __asm__("FUN_08530a04");
void f08530a04(char *self)
{
    CHBTrace t(&i08530a04);
    char *s = self + 0x1fc;
    if (*(int *)(s + 32) == 1) {
        t.warning(s08530a04);
        Key0853 key;
        int mode = 0;
        keyctor0853(&key, &mode, 0);
        char *tgt = *(char **)(self + 0x250);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 19, 0, *(int *)(s + 36), 0);
        send0853(tgt, m);
    }
}

extern const CHBTraceInfo i0852e7b4 __asm__("d_09cdf8e0");
extern const char sA0852e7b4[] __asm__("s_0954fde8");
extern const char sB0852e7b4[] __asm__("s_0954fdf8");
extern const char sC0852e7b4[] __asm__("s_0954fe00");
int c0852e7b4(char *, int *) __asm__("FUN_08532df8");

void f0852e7b4(char *self, int a) __asm__("FUN_0852e7b4");
void f0852e7b4(char *self, int a)
{
    CHBTrace t(&i0852e7b4);
    int v;
    int r = c0852e7b4(self + 0x3cc, &v);
    if (r == 0)
        v = a;
    const char *str = r == 1 ? sA0852e7b4 : sB0852e7b4;
    t.info(sC0852e7b4, str);
    Key0853 key;
    int mode = 0;
    keyctor0853(&key, &mode, 0);
    char *tgt = self + 0xa4;
    Msg0853 *m = (Msg0853 *)operator new(84);
    if (m)
        msgctor0853(m, &key, 14, 0, v, 0);
    send0853(tgt, m);
}

extern const CHBTraceInfo i08531e18 __asm__("d_09cdf9b4");
extern const char s08531e18[] __asm__("s_09551120");

void f08531e18(char *self, int *a) __asm__("FUN_08531e18");
void f08531e18(char *self, int *a)
{
    CHBTrace t(&i08531e18);
    char *s = self + 0x1fc;
    *(int *)(s + 32) = 1;
    *(int *)(s + 36) = *a;
    if (*(int *)(s + 40) == 0) {
        t.warning(s08531e18);
        return;
    }
    Key0853 key;
    int mode = 1;
    keyctor0853(&key, &mode, 0);
    char *tgt = *(char **)(self + 0x250);
    Msg0853 *m = (Msg0853 *)operator new(84);
    if (m)
        msgctor0853(m, &key, 19, 0, *a, 0);
    send0853(tgt, m);
}
