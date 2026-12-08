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
extern const CHBTraceInfo i0853 __asm__("d_09cdf9c0");
extern const char sOn0853[] __asm__("s_095510e4");
extern const char sOff0853[] __asm__("s_095510ec");
extern const char sFmt0853[] __asm__("s_095510f4");
int f06fb00(char *) __asm__("FUN_0806fb00");
void keyctor0853(Key0853 *k, const int *mode, int v) __asm__("FUN_08533930");
void msgctor0853(Msg0853 *m, const Key0853 *k, int kind, int p, int z1, int z2) __asm__("FUN_08533ad4");
void send0853(char *target, Msg0853 *m) __asm__("FUN_08533a14");

void f08531b44(char *self, int *b) __asm__("FUN_08531b44");
void f08531b44(char *self, int *b)
{
    CHBTrace t(&i0853);
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        int code = 5;
        (*(void (**)(char *, int *))(vt + 52))(self, &code);
        return;
    }
    {
        t.info(sFmt0853, *b == 1 ? sOn0853 : sOff0853);
        Key0853 key;
        int v = f06fb00(self);
        int mode = 2;
        keyctor0853(&key, &mode, v);
        char *tgt = *(char **)(self + 0x250);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 13, 0, *b, 0);
        send0853(tgt, m);
    }
}

void f08531c28(char *self, int *b) __asm__("FUN_08531c28");
void f08531c28(char *self, int *b)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        int code = 5;
        (*(void (**)(char *, int *))(vt + 56))(self, &code);
    } else {
        char *vt = *(char **)self + 124;
        int zero = 0;
        (*(void (**)(char *, int *))(vt + 56))(self, &zero);
        Key0853 key;
        int mode = 0;
        keyctor0853(&key, &mode, 0);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 15, 0, *b, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}
