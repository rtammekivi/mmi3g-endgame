/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

int get089001c0(char *, int, int *, const int *, const long long *) __asm__("FUN_088ffb8c");
int bind089001c0(int, int, const char *, int, int) __asm__("FUN_0804c738");
int step089001c0(int) __asm__("FUN_0804ad84");
int fin089001c0(int) __asm__("FUN_0804a048");

extern const CHBTraceInfo i089001c0 __asm__("d_09d0332c");
extern const char m089001c0[] __asm__("s_096bacd0");

int f089001c0(char *self, const int *a, const long long *b, const CHBString *c) __asm__("FUN_089001c0");
int f089001c0(char *self, const int *a, const long long *b, const CHBString *c)
{
    CHBTrace t(&i089001c0);
    if (t.isEnabled(64))
        t.debug(m089001c0, *b, c->c_str());
    int ok = 0;
    int h = 0;
    int r = get089001c0(self, *(int *)(self + 64 + 24), &h, a, b);
    if (r > 0)
        ok = bind089001c0(h, 1, c->c_str(), c->size() + 1, -1) == 0;
    else if (r == 0)
        ok = bind089001c0(h, 3, c->c_str(), c->size() + 1, -1) == 0;
    if (ok)
        ok = ok & -(step089001c0(h) == 101);
    if (h)
        fin089001c0(h);
    return ok;
}
