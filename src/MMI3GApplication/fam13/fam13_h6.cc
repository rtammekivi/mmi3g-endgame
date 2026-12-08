/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08704110 __asm__("d_09cf62a4");
int g08704110(char *) __asm__("FUN_08705944");
int f08704110(char *, char *a) __asm__("FUN_08704110");
int f08704110(char *, char *a)
{
    CHBTrace trace(&ti08704110);
    return g08704110(a);
}

struct S08703df4 { char b[4]; };
S08703df4 g08703df4(char *) __asm__("FUN_086fffa8");
int a08703df4(char *, S08703df4 *) __asm__("FUN_080641d0");
void d08703df4(S08703df4 *) __asm__("FUN_08077774");
int h08703df4(char *) __asm__("FUN_086fb6d4");
extern char o08703df4[] __asm__("d_09cf5e04");
int f08703df4(char *a, char *b) __asm__("FUN_08703df4");
int f08703df4(char *a, char *b)
{
    S08703df4 t = g08703df4(a);
    a08703df4(b, &t);
    d08703df4(&t);
    return h08703df4(o08703df4);
}

void a08707118(char *) __asm__("FUN_0807dd08");
int b08707118(char *, int *) __asm__("FUN_0807d6b4");
void f08707118(char *self, int *a) __asm__("FUN_08707118");
void f08707118(char *self, int *a)
{
    a08707118(self + 4);
    *(int *)self = *a++;
    b08707118(self + 4, a);
}
