/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i089c7898 __asm__("d_09d08c70");
extern const char sA089c7898[] __asm__("s_0971d55c");
extern const char sB089c7898[] __asm__("s_0971d590");
extern const char sC089c7898[] __asm__("s_0971d5c4");
int m089c7898(int) __asm__("FUN_0897a694");
unsigned n089c7898() __asm__("FUN_0897a682");
void g089c7898(char *) __asm__("FUN_089c7694");

void f089c7898(char *self, char *ev) __asm__("FUN_089c7898");
void f089c7898(char *self, char *ev)
{
    CHBTrace t(&i089c7898);
    char *c = self + 124;
    char *o = *(char **)(c + 36);
    register int k __asm__("r0") = 252;
    int a = *(int *)(o + k);
    k += 28;
    int b = *(int *)(o + k);
    switch (*(unsigned *)(ev + 28)) {
    case 0x80000003u:
        if (a == 2) {
            for (unsigned char i = 1; i <= n089c7898(); i++) {
                if (m089c7898(i) == b)
                    t.info(sA089c7898, b);
            }
        }
        break;
    case 0x80000000u:
        if (a == 2) {
            for (unsigned char i = 1; i <= n089c7898(); i++) {
                if (m089c7898(i) == b)
                    t.info(sB089c7898, b);
            }
        }
        break;
    case 0x80000001u:
        if (a == 2) {
            for (unsigned char i = 1; i <= n089c7898(); i++) {
                if (m089c7898(i) == b)
                    t.info(sC089c7898, b);
            }
        }
        break;
    case 0xc0000005u:
        g089c7898(self);
        break;
    }
}
