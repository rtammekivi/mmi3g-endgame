/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 */
#pragma interface
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

void reg0877c358a(void *o, unsigned id, void *p) __asm__("FUN_08465b40");
void reg0877c358b(void *o, unsigned id, void *p) __asm__("FUN_0845be10");
void reg0877c358c(void *o, unsigned id, void *p) __asm__("FUN_08461fe4");
void reg0877c358d(void *o, unsigned id, void *p) __asm__("FUN_08455fc4");
void reg0877c358e(void *o, unsigned id) __asm__("FUN_0879d1c4");
void reg0877c358f(void *o, unsigned id, int flag) __asm__("FUN_08718b30");

void CPMMEPlayerPresCtrl::enableDevices()
{
    char *a = (char *)this + 0x260;
    reg0877c358a(*(void **)(a + 56), 0x80000001, (char *)this + 0x270);
    reg0877c358a(*(void **)(a + 56), 0xc0000001, (char *)this + 0x270);
    reg0877c358a(*(void **)(a + 56), 0xc0000003, (char *)this + 0x270);
    reg0877c358b(*(void **)((char *)this + 0x7dc), 0x80000000, (char *)this + 0x3c4);
    char *c = (char *)this + 0x8bc;
    char *d = (char *)this + 0x3d8;
    reg0877c358c(*(void **)(c + 48), 0x80000000, d);
    reg0877c358c(*(void **)(c + 48), 0x80000001, d);
    reg0877c358c(*(void **)(c + 48), 0xc0000009, d);
    reg0877c358c(*(void **)(c + 48), 0xc0000003, d);
    reg0877c358d(*(void **)(c + 52), 0x80000001, (char *)this + 0x3e8);
    char *e = (char *)this + 0x79c;
    reg0877c358e(e, 0x80000000);
    reg0877c358e(e, 0xc0000000);
    reg0877c358e(e, 0xc0000003);
    reg0877c358e(e, 0xc0000001);
    reg0877c358e(e, 0xc0000004);
    reg0877c358e(e, 0xc0000002);
    char *f = (char *)this + 0x7b8;
    reg0877c358e(f, 0x80000000);
    reg0877c358e(f, 0xc0000000);
    reg0877c358e(f, 0xc0000003);
    reg0877c358e(f, 0xc0000001);
    reg0877c358e(f, 0xc0000004);
    reg0877c358e(f, 0xc0000002);
    char *g = (char *)this + 0x30c;
    reg0877c358f(g, 0x80000001, 1);
    reg0877c358f(g, 0x80000003, 1);
}

void un0877c4a8a(void *o, void *p) __asm__("FUN_08465b68");
void un0877c4a8b(void *o, void *p) __asm__("FUN_0846200c");
void un0877c4a8c(void *o, void *p) __asm__("FUN_0845be24");
void un0877c4a8d(void *o, unsigned id) __asm__("FUN_0879d1e8");
void un0877c4a8e(void *o, void *p) __asm__("FUN_0918d6cc");
void un0877c4a8f(void *o) __asm__("FUN_0918d65c");
void un0877c4a8g(void *o, unsigned id, int flag) __asm__("FUN_08718b30");

void CPMMEPlayerPresCtrl::disableDevices()
{
    char *m = (char *)this + 0x260;
    un0877c4a8a(*(void **)(m + 56), (char *)this + 0x270);
    un0877c4a8b(*(void **)((char *)this + 0x8ec), (char *)this + 0x3d8);
    un0877c4a8c(*(void **)((char *)this + 0x7dc), (char *)this + 0x3c4);
    char *e = (char *)this + 0x79c;
    un0877c4a8d(e, 0xc0000000);
    un0877c4a8d(e, 0x80000000);
    un0877c4a8d(e, 0xc0000003);
    un0877c4a8d(e, 0xc0000001);
    un0877c4a8d(e, 0xc0000004);
    un0877c4a8d(e, 0xc0000002);
    char *f = (char *)this + 0x7b8;
    un0877c4a8d(f, 0xc0000000);
    un0877c4a8d(f, 0x80000000);
    un0877c4a8d(f, 0xc0000003);
    un0877c4a8d(f, 0xc0000004);
    un0877c4a8d(f, 0xc0000002);
    un0877c4a8e(*(void **)(m + 60), (char *)this + 0x280);
    un0877c4a8f(*(void **)(m + 60));
    un0877c4a8g((char *)this + 0x30c, 0x80000001, 0);
    un0877c4a8g((char *)this + 0x30c, 0x80000003, 0);
}
