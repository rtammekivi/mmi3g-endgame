/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo ti089b83b4 __asm__("d_09d08958");
extern const char f1_089b83b4[] __asm__("s_097194dc");
extern const char f2_089b83b4[] __asm__("s_097194e8");
CHBString n1089b83b4(int v) __asm__("FUN_089b7b74");
CHBString n2089b83b4(int v) __asm__("FUN_089b7bec");
void b089b83b4(char *self, short s, int v) __asm__("FUN_089b8040");
void c089b83b4(char *self, const unsigned *p) __asm__("FUN_089b7c7c");
char *d089b83b4(int p) __asm__("FUN_0904fc98");
int e089b83b4(char *p, int v) __asm__("FUN_089b77c0");
int g089b83b4(char *p) __asm__("FUN_08c6d43a");
void h089b83b4(char *self, int v) __asm__("FUN_089b7d10");

void f089b83b4(char *self, const int *arg) __asm__("FUN_089b83b4");
void f089b83b4(char *self, const int *arg)
{
    CHBTrace trace(&ti089b83b4);
    if (trace.isEnabled(64)) {
        CHBString s = n1089b83b4(*arg);
        trace.debug(f1_089b83b4, s.c_str());
    }
    if (trace.isEnabled(64)) {
        CHBString s = n2089b83b4(*(int *)(self + 0xc4));
        trace.debug(f2_089b83b4, *(int *)(self + 124 + 60), s.c_str());
    }
    unsigned v0, a1, b1, a2, b2, c2, d2, e2, v2, v3, v4, w4, v5;
    switch (*(unsigned *)(self + 0xc4)) {
    case 0:
        v0 = 3;
        c089b83b4(self, &v0);
        break;
    case 1: {
        char *l = self + 20;
        short s = *(short *)(l + 108);
        int x = *arg;
        switch (x) {
        case 0:
            b089b83b4(self, s, 0);
            a1 = 4;
            c089b83b4(self, &a1);
            b1 = 1;
            (*(void (**)(char *, unsigned *))(*(char **)(self + 20) + 20))(l, &b1);
            break;
        case 1:
            b089b83b4(self, s, 0xffff);
            a2 = 4;
            c089b83b4(self, &a2);
            b2 = x;
            (*(void (**)(char *, unsigned *))(*(char **)(self + 20) + 20))(l, &b2);
            break;
        case 2:
            c2 = x;
            c089b83b4(self, &c2);
            {
                char *vt = *(char **)(self + 20);
                d2 = 3;
                (*(void (**)(char *, unsigned *))(vt + 20))(l, &d2);
            }
            {
                char *vt = *(char **)(self + 20);
                e2 = 0;
                (*(void (**)(char *, unsigned *))(vt + 20))(l, &e2);
            }
            break;
        default:
            break;
        }
        break;
    }
    case 2:
        v2 = 3;
        c089b83b4(self, &v2);
        break;
    case 3:
        v3 = 3;
        c089b83b4(self, &v3);
        break;
    case 4:
        switch (*arg) {
        case 0:
        case 1:
            v4 = 3;
            c089b83b4(self, &v4);
            break;
        case 2: {
            char *o = d089b83b4(*(int *)(self + 0xc0));
            e089b83b4(o, 0);
            g089b83b4(o);
            h089b83b4(self, 5);
            char *vt = *(char **)(self + 20);
            w4 = 3;
            (*(void (**)(char *, unsigned *))(vt + 20))(self + 20, &w4);
            break;
        }
        default:
            break;
        }
        break;
    case 5:
        v5 = 3;
        c089b83b4(self, &v5);
        break;
    default:
        break;
    }
}
