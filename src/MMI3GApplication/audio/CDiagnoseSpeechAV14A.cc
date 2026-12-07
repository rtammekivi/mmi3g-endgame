/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0860a56c __asm__("d_09ce3138");
extern const char fmt0860a56c[] __asm__("s_095a59e0");
char *g08681224() __asm__("FUN_08681224");
void a086752ec(char *p, int v) __asm__("FUN_086752ec");
char *h08676d34(char *p) __asm__("FUN_08676d34");
int n08649384(char *p) __asm__("FUN_08649384");
char *k08677100(char *p) __asm__("FUN_08677100");
int m0867bf0c(char *p) __asm__("FUN_0867bf0c");

struct Vt { void (*f[32])(char *, int); };
struct Ob { Vt *vt; };

void f0860a56c(char *self, const int *p, const int *q) __asm__("FUN_0860a56c");
void f0860a56c(char *self, const int *p, const int *q)
{
    CHBTrace trace(&ti0860a56c);
    trace.info(fmt0860a56c, *p, *q);
    char *a = g08681224();
    if (*q == 2) {
        int v = *p;
        if (v)
            a086752ec(a, 1);
        else {
            a086752ec(a, 0);
            if (*(int *)(self + 0x638)) {
                char *s = self + 0x73c;
                if (*(int *)(s + 12)) {
                    n08649384(h08676d34(a));
                    Ob *o = (Ob *)k08677100(a);
                    o->vt->f[17](o ? (char *)o : 0, m0867bf0c(a));
                    *(int *)(s + 12) = v;
                }
            }
        }
    }
}
