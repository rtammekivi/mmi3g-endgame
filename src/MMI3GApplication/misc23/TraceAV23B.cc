/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tiA[] __asm__("d_09cdbf50");
extern char sA[] __asm__("d_09513918");
void gA(char *, char *, char *, int *) __asm__("FUN_0842c2f0");
void fA(char *self, unsigned char *a, unsigned char *b, int *c) __asm__("FUN_0842f2a0");

void fA(char *self, unsigned char *a, unsigned char *b, int *c)
{
    CHBTrace t(tiA);
    t.info(sA, *a, *b, *c);
    char *o = self + 20;
    int k = 27;
    if (((int *)o)[k])
        gA(self + 0x380, (char *)a, (char *)b, c);
    else {
        char *vt = *(char **)o;
        int y = 3;
        int x = 1;
        (*(void (**)(char *, unsigned char *, unsigned char *, int *, int *))(vt + 124))(o, a, b, &y, &x);
    }
}

extern const CHBTraceInfo tiB[] __asm__("d_09cdbf38");
extern char sB[] __asm__("d_09513a18");
void gB(char *, char *, char *) __asm__("FUN_0842ba14");
void fB(char *self, char *a, char *b) __asm__("FUN_0842f478");

void fB(char *self, char *a, char *b)
{
    CHBTrace t(tiB);
    t.info(sB);
    char *o = self + 20;
    int k = 27;
    if (((int *)o)[k])
        gB(self + 0x380, a, b);
    else {
        char *vt = *(char **)o;
        (*(void (**)(char *, char *, char *, const int &, const int &, const int &, const int &))(vt + 132))(o, a, b, 3, 2, 3, 1);
    }
}
