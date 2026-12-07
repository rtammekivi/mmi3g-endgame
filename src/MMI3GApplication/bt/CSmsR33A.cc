/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace8971c34 __asm__("d_09d05e80");

struct Ent8971c34 {
    int f[4];
    char sub[28];
};

typedef void (*Vf8971c34)(char *, char *);

int *at8971c34(char *l, int i) __asm__("FUN_08073230");
void ctor8971c34(Ent8971c34 *e) __asm__("FUN_08962dec");
void dtor8971c34(char *s) __asm__("FUN_08962d38");
void add8971c34(char *o, Ent8971c34 *e) __asm__("FUN_08971c18");
char **tgt8971c34(void *o) __asm__("FUN_08968046");

class CSmsR33A {
public:
    char *getSession() __asm__("FUN_089701f8");
    void f08971c34() __asm__("FUN_08971c34");

private:
    char m_pad[8];
    void *m_8;
};

void CSmsR33A::f08971c34()
{
    CHBTrace trace(&trace8971c34);
    char *s = getSession();
    if (s) {
        char *l = s + 88;
        int i = 0;
        while (i < *(int *)l) {
            Ent8971c34 e;
            ctor8971c34(&e);
            e.f[0] = *at8971c34(l, i);
            e.f[3] = *at8971c34(s + 72, i);
            e.f[2] = *at8971c34(s + 56, i++);
            add8971c34(s + 104, &e);
            dtor8971c34(e.sub);
        }
        char **t = tgt8971c34(m_8);
        register Vf8971c34 fn __asm__("r0") = *(Vf8971c34 *)*t;
        fn((char *)t, s + 104);
    }
}
