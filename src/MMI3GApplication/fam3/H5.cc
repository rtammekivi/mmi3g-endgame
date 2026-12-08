/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char info[] __asm__("d_09ce3c30");

int s0865cc34(char *, int) __asm__("FUN_0865c868");
int c0865cc34(int, int) __asm__("FUN_08609cf4");
int f0865cc34(char *self, int key) __asm__("FUN_0865cc34");
int f0865cc34(char *self, int key)
{
    G g(*(const void **)(self + 1616));
    for (int i = 0; i < *(int *)(self + 4); i++) {
        if (c0865cc34(s0865cc34(self + 4, i), key))
            return 1;
    }
    return 0;
}

void *opnew08676dbc(unsigned) __asm__("FUN_0807e738");
void ctor08676dbc(void *) __asm__("FUN_0864b238");
extern const char str08676dbc[] __asm__("s_095b7760");
int f08676dbc(char *self) __asm__("FUN_08676dbc");
int f08676dbc(char *self)
{
    G g(info);
    char *p = self + 636;
    if (!*(int *)(p + 56)) {
        void *o = opnew08676dbc(76);
        if (o)
            ctor08676dbc(o);
        *(void **)(p + 56) = o;
    }
    char *q = self + 636;
    if (!*(int *)(q + 56))
        hbAssertFailed(7042, str08676dbc);
    return *(int *)(q + 56);
}

extern const CHBTraceInfo ti08678788 __asm__("d_09ce3e30");
int a08678788(char *) __asm__("FUN_08678118");
int b08678788(int, int) __asm__("FUN_086601d0");
void c08678788(char *, int, int) __asm__("FUN_08678260");
void f08678788(char *self, int a, int b) __asm__("FUN_08678788");
void f08678788(char *self, int a, int b)
{
    CHBTrace t(&ti08678788);
    G g(info);
    if (b08678788(a08678788(self), a))
        c08678788(self, a, b);
}
