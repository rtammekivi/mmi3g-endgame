/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo traceA8 __asm__("d_09d835a8");
extern const char se2d0[] __asm__("s_099ee2d0");
typedef int (*CheckFn)(void *self, void *a);
typedef int (*GetFn)(void *self, int *out, void *a);
typedef int (*DoneFn)(void *l, int v, int rc, void *cookie);
void f09238478(void *self, void *l, void *a, void *cookie) __asm__("FUN_09238478");
void f09238478(void *self, void *l, void *a, void *cookie)
{
    int rc = (*(CheckFn *)(*(char **)self + 0x1b4))(self, a);
    int v = 0xffff;
    CHBTrace t(&traceA8);
    if ((*(GetFn *)(*(char **)self + 0x1b8))(self, &v, a) == 0)
        rc = 5;
    if (l) {
        if ((*(DoneFn *)(*(char **)l + 72))(l, v, rc, cookie))
            t.error(se2d0);
    }
}
extern const char sea7c[] __asm__("s_099eea7c");
struct GCFStruct {
    int type;
};
int GCFStruct_GetInteger(GCFStruct *g, const char *name, int **value) __asm__("FUN_0804cd3c");
typedef int (*CheckG)(void *self, GCFStruct *g);
void f0923a00c(void *self, void *l, GCFStruct *g, void *cookie) __asm__("FUN_0923a00c");
void f0923a00c(void *self, void *l, GCFStruct *g, void *cookie)
{
    int rc = 1;
    int *s = 0;
    CHBTrace t(&traceA8);
    if (g) {
        if (g->type != 4)
            rc = (*(CheckG *)(*(char **)self + 0x1b4))(self, g);
        if (GCFStruct_GetInteger(g, sea7c, &s))
            rc = 5;
    } else
        rc = 5;
    if (l)
        (*(DoneFn *)(*(char **)l + 168))(l, s ? *s : 0, rc, cookie);
}
extern const char sea88[] __asm__("s_099eea88");
void f0923a1bc(void *self, void *l, GCFStruct *g, void *cookie) __asm__("FUN_0923a1bc");
void f0923a1bc(void *self, void *l, GCFStruct *g, void *cookie)
{
    int rc = (*(CheckG *)(*(char **)self + 0x1b4))(self, g);
    int *s = 0;
    CHBTrace t(&traceA8);
    if (g) {
        if (g->type != 4)
            rc = (*(CheckG *)(*(char **)self + 0x1b4))(self, g);
        if (GCFStruct_GetInteger(g, sea88, &s))
            rc = 5;
    } else
        rc = 5;
    if (l)
        (*(DoneFn *)(*(char **)l + 172))(l, s ? *s : 0, rc, cookie);
}
