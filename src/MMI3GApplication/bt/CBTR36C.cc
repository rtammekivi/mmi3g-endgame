/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897b18c __asm__("d_09d06030");
extern const char mA[] __asm__("s_096f3664");
extern const char mB[] __asm__("s_096f369c");
extern const char mC[] __asm__("s_096f36e4");
extern const char mD[] __asm__("s_096f3748");
extern const char mE[] __asm__("s_096f37a0");
void next0897b18c(char *o) __asm__("FUN_0897af0c");

typedef void (*Vf)(char *, int *);

void f0897b18c(char *self, int *msg) __asm__("FUN_0897b18c");
void f0897b18c(char *self, int *msg)
{
    CHBTrace t(&trace0897b18c);
    register int id __asm__("r6") = msg[6];
    register int v __asm__("r2") = msg[7];
    if (id != 0x202) {
        t.error(mA);
    } else {
        if (v == (int)0xc0000000) {
            char *q = self + 0xfc;
            int *p = (int *)(*(char **)(q + 8) + 104);
            int x = *p;
            if (x != 0) {
                *(int *)(q + 16) = 0;
                char *vt = *(char **)self;
                int l4 = 0;
                (*(Vf *)(vt + 16))(self, &l4);
                t.info(mB, *p);
            } else {
                int y = *(int *)(q + 20);
                *(int *)(q + 16) = 1;
                if (y == 1) {
                    int l8 = y;
                    (*(Vf *)(*(char **)self + 16))(self, &l8);
                    t.info(mC);
                } else {
                    int l12 = x;
                    (*(Vf *)(*(char **)self + 16))(self, &l12);
                    t.info(mD);
                }
            }
            next0897b18c(self);
        } else {
            t.info(mE, v);
        }
    }
}
