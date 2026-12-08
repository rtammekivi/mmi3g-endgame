/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
#include "CHBTrace.h"
extern const CHBTraceInfo trace08402cdc __asm__("d_09cdb3e4");
extern const char file08402cdc[] __asm__("s_09505808");
extern const char msg08402cdc[] __asm__("s_09505b04");
void g08400f88(int, char *) __asm__("FUN_08400f88");
void h08401418(char *, int) __asm__("FUN_08401418");
struct P { int pad[3]; int state; int flag; };
void f08402cdc(char *self) __asm__("FUN_08402cdc");
void f08402cdc(char *self)
{
    CHBTrace trace(&trace08402cdc);
    P *p = (P *)(self + 64);
    if (p->state != 9)
        hbAssertFailed(146, file08402cdc);
    else {
        trace.info(msg08402cdc);
        g08400f88(*(int *)(self + 32), self);
        p->flag = 1;
        h08401418(self, 0);
        p->flag = 0;
    }
}

extern const CHBTraceInfo trace08406d24 __asm__("d_09cdb400");
extern const char file08406d24[] __asm__("s_09505fc4");
extern const char msg08406d24[] __asm__("s_095063ac");
void g0840304c(int, char *) __asm__("FUN_0840304c");
void h084044b0(char *, int) __asm__("FUN_084044b0");
struct Q { int pad[13]; int state; int flag; };
void f08406d24(char *self) __asm__("FUN_08406d24");
void f08406d24(char *self)
{
    CHBTrace trace(&trace08406d24);
    Q *p = (Q *)(self + 124);
    if (p->state != 34)
        hbAssertFailed(262, file08406d24);
    else {
        trace.info(msg08406d24);
        g0840304c(*(int *)(self + 32), self);
        p->flag = 1;
        h084044b0(self, 0);
        p->flag = 0;
    }
}

extern const CHBTraceInfo trace0841a1c4 __asm__("d_09cdb51c");
extern const char file0841a1c4[] __asm__("s_0950c9d0");
extern const char msg0841a1c4[] __asm__("s_0950c9f8");
void h0841a058(char *, int) __asm__("FUN_0841a058");
struct R0841a1c4 { int pad[3]; int state; int flag; };
void f0841a1c4(char *self) __asm__("FUN_0841a1c4");
void f0841a1c4(char *self)
{
    CHBTrace trace(&trace0841a1c4);
    R0841a1c4 *p = (R0841a1c4 *)(self + 64);
    if (p->state != 16)
        hbAssertFailed(154, file0841a1c4);
    else {
        trace.info(msg0841a1c4);
        p->flag = 1;
        h0841a058(self, 0);
        p->flag = 0;
    }
}
