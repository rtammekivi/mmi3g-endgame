/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern char vtbl0881e8d4[] __asm__("d_09657230");
extern const CHBTraceInfo trace0881e8d4 __asm__("d_09cfc73c");
extern const char msg0881e8d4[] __asm__("s_096572a0");
void stop8c779f8(void *o) __asm__("FUN_08c779f8");
void dtor8c779a4(void *o) __asm__("FUN_08c779a4");
void del807e414(void *o) __asm__("FUN_0807e414");
void member881e7a8(void *self) __asm__("FUN_0881e7a8");
void base881e8b4(void *self) __asm__("FUN_0881e8b4");

struct Dtor0881e8d4 {
    void *vptr;
    char pad[16];
    void *m_20;
};

void dtor0881e8d4(Dtor0881e8d4 *self) __asm__("FUN_0881e8d4");
void dtor0881e8d4(Dtor0881e8d4 *self)
{
    self->vptr = vtbl0881e8d4;
    {
        CHBTrace trace(&trace0881e8d4);
        if (self->m_20) {
            stop8c779f8(self->m_20);
            if (trace.isEnabled(64))
                trace.debug(msg0881e8d4);
            void *o = self->m_20;
            if (o) {
                dtor8c779a4(o);
                del807e414(o);
            }
        }
        member881e7a8(self);
    }
    base881e8b4(self);
    del807e414(self);
}

extern const char msg0881ea38[] __asm__("s_096572b8");
void base881ea14(void *self) __asm__("FUN_0881ea14");
void *newObj(int size) __asm__("FUN_0807e738");
void init8c77d14(void *o, int a, int b) __asm__("FUN_08c77d14");
void setup881e78c(void *self) __asm__("FUN_0881e78c");

struct Ctor0881ea38 {
    void *vptr;
    char pad[12];
    int m_10;
    void *m_14;
    void *m_18;
};

void ctor0881ea38(Ctor0881ea38 *self, int a, int b) __asm__("FUN_0881ea38");
void ctor0881ea38(Ctor0881ea38 *self, int a, int b)
{
    base881ea14(self);
    self->vptr = vtbl0881e8d4;
    self->m_14 = 0;
    self->m_18 = 0;
    self->m_10 = a;
    CHBTrace trace(&trace0881e8d4);
    if (trace.isEnabled(64))
        trace.debug(msg0881ea38, b);
    void *o = newObj(40);
    if (o)
        init8c77d14(o, b, 0);
    self->m_14 = o;
    setup881e78c(self);
}
