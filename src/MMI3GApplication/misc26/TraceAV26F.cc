/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08436af4 __asm__("d_09cdbfb4");
extern const char f1_08436af4[] __asm__("s_09517c0c");
extern const char f2_08436af4[] __asm__("s_09517aa4");
extern int gv08436af4 __asm__("d_095d00b0");
void ga08436af4(char *) __asm__("FUN_084364f4");
void gb08436af4(char *, char *) __asm__("FUN_08436a20");
int gc08436af4(char *, char *, char *, int *, const char &, int, int) __asm__("FUN_08432fc8");
void f08436af4(char *self) __asm__("FUN_08436af4");

void f08436af4(char *self)
{
    CHBTrace t(&ti08436af4);
    if (*(char **)(self + 4)) {
        t.info(f1_08436af4, (*(unsigned char **)(self + 4))[4], (*(unsigned char **)(self + 4))[5]);
        ga08436af4(self);
        gb08436af4(self, *(char **)(self + 4));
        int gv = gv08436af4;
        if (gv == 0 && *(char **)(self + 24)) {
            char *q = *(char **)(self + 4);
            int z = gv;
            if (gc08436af4(*(char **)(self + 24), q + 4, q + 5, &z, -1, gv, 1))
                t.error(f2_08436af4);
        }
    }
    *(char **)(self + 4) = 0;
}
