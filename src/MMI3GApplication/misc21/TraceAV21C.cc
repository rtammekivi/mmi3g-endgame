/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti[] __asm__("d_09cdbfb4");
extern int flag __asm__("d_095d00b4");
extern char s1[] __asm__("d_09517998");
extern char s2[] __asm__("d_095179f8");
int c1(int) __asm__("FUN_08434394");
int c2(char *, int) __asm__("FUN_0843641c");
struct S { int a; int p; };
void f084364f4(S *self) __asm__("FUN_084364f4");
void f084364f4(S *self)
{
    CHBTrace t(ti);
    if (flag && self->p && c1(self->p)) {
        if (c2((char *)self, 0))
            t.info(s1);
        else
            t.error(s2);
    }
}

extern const CHBTraceInfo tiB[] __asm__("d_09cdbfb4");
extern char sB[] __asm__("d_09517bc4");
int fnB(char *, char **) __asm__("FUN_0807be4c");
void fnC(char *, char **) __asm__("FUN_0807bf28");
void fnD(char *) __asm__("FUN_08433c24");
int f08436900(char *self, char *p) __asm__("FUN_08436900");
int f08436900(char *self, char *p)
{
    int ok = 0;
    CHBTrace t(tiB);
    if (p) {
        char *l = self + 8;
        char *a = p;
        if (fnB(l, &a) != -1) {
            char *b = p;
            fnC(l, &b);
            ok = 1;
            fnD(p);
        } else
            t.warning(sB, *(unsigned char *)(p + 4));
    }
    return ok;
}

extern const CHBTraceInfo tiC[] __asm__("d_09cdc23c");
extern char sC[] __asm__("d_095189fc");
char *atC(char *, int) __asm__("FUN_084381c0");
void delC(void *) __asm__("FUN_0807e414");
void remC(char *, int) __asm__("FUN_08439d5c");
struct SC {
    char m_pad[0x188];
    int m_count;
};
void f08439d84(SC *self) __asm__("FUN_08439d84");
void f08439d84(SC *self)
{
    CHBTrace t(tiC);
    t.info(sC);
    for (int i = self->m_count - 1; i >= 0; i--) {
        char *l = (char *)self + 0x188;
        delC(*(void **)(atC(l, i) + 4));
        remC(l, i);
    }
}

extern char sD1[] __asm__("d_095183d8");
extern char sD2[] __asm__("d_09518410");
extern char sD3[] __asm__("d_09518454");
extern char cfgA[] __asm__("d_09cdc1a4");
extern char cfgB[] __asm__("d_09cdc194");
extern char objD[] __asm__("d_09518394");
void rdD(char *, char *, int *) __asm__("FUN_0807c07c");
char *getD(char *) __asm__("FUN_0845116c");
void setD(char *, int) __asm__("FUN_08451338");
void goD(char *) __asm__("FUN_084511c8");
int f084378a0(void) __asm__("FUN_084378a0");
int f084378a0(void)
{
    CHBTrace t(tiC);
    t.info(sD1);
    int v = 0;
    rdD(cfgA, cfgB, &v);
    char *o = getD(objD);
    if (o) {
        setD(o, v);
        goD(o);
        t.info(sD2);
    } else
        t.info(sD3);
    return 0;
}
