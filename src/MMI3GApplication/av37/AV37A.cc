/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08435e8c __asm__("d_09cdbfb4");
extern const char fmt08435e8c[] __asm__("s_0951754c");
extern int flag08435e8c __asm__("d_095d00b4");
int g08435e8c(char *, int *, int) __asm__("FUN_08435c04");
int d08435e8c(int) __asm__("FUN_08430e54");

int f08435e8c(char *self, int a) __asm__("FUN_08435e8c");
int f08435e8c(char *self, int a)
{
    CHBTrace t(&ti08435e8c);
    t.info(fmt08435e8c, a);
    int k0 = 4;
    int ra = g08435e8c(self, &k0, 0);
    int k1 = 5;
    int rb = g08435e8c(self, &k1, 0);
    int k2 = 10;
    int rc = g08435e8c(self, &k2, 1);
    int k3 = 0;
    int rd = g08435e8c(self, &k3, 0);
    int k4 = 1;
    int re = g08435e8c(self, &k4, 0);
    int k5 = 2;
    int rf = g08435e8c(self, &k5, 0);
    int k6 = 3;
    int rg = g08435e8c(self, &k6, 0);
    int h = 1;
    if (a) {
        d08435e8c(*(int *)(self + 24));
        if (flag08435e8c) {
            if (rc) {
                int k7 = 8;
                h = g08435e8c(self, &k7, 1);
            }
        }
    }
    int ok = 0;
    if (ra)
        if (rb)
            if (rc)
                if (rd)
                    if (re)
                        if (rf)
                            if (rg)
                                if (h)
                                    ok = 1;
    return ok;
}
