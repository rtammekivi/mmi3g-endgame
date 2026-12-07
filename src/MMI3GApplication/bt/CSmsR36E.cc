/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace098aa1c __asm__("d_09d06b7c");
extern const char mA[] __asm__("s_096fd744");
extern const char mB[] __asm__("s_096fd5d8");
void scan098aa1c(char *o, char *l, int *k) __asm__("FUN_089894dc");
void send098aa1c(char *o, int id) __asm__("FUN_091420a4");
void fill098aa1c(char *l, int a, int b) __asm__("FUN_08988868");
void use098aa1c(char *o, char *l) __asm__("FUN_0898a928");
void end098aa1c(char *o) __asm__("FUN_08989204");

void f098aa1c(char *self, int *p, int *k) __asm__("FUN_0898aa1c");
void f098aa1c(char *self, int *p, int *k)
{
    CHBTrace t(&trace098aa1c);
    char L[8];
    t.info(mA, *k, *p);
    switch (*p) {
    case 0:
        scan098aa1c(self, self + 112, k);
        {
            char *lp = L;
            char *b = self + 0x1cc;
            send098aa1c(self, 0xc0000001);
            fill098aa1c(lp, 2, *k);
            use098aa1c(b, lp);
        }
        end098aa1c(self);
        break;
    case 1:
        scan098aa1c(self, self + 0xb8, k);
        {
            char *lp = L;
            char *b = self + 0x1cc;
            send098aa1c(self, 0xc0000003);
            fill098aa1c(lp, 4, *k);
            use098aa1c(b, lp);
        }
        end098aa1c(self);
        break;
    case 2:
        scan098aa1c(self, self + 0x100, k);
        {
            char *lp = L;
            char *b = self + 0x1cc;
            send098aa1c(self, 0xc0000006);
            fill098aa1c(lp, 3, *k);
            use098aa1c(b, lp);
        }
        end098aa1c(self);
        break;
    default:
        t.error(mB, *p);
        break;
    }
}
