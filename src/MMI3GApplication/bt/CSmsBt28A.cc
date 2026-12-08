/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo i089877cc __asm__("d_09d06978");
extern const char m1_089877cc[] __asm__("s_096fbea8");
extern const char m2_089877cc[] __asm__("s_096fbec8");

void f089877cc(char *self, int ev, long long a, const int *x) __asm__("FUN_089877cc");
void f089877cc(char *self, int ev, long long a, const int *x)
{
    CHBTrace t(&i089877cc);
    if (ev == 4) {
        if (a == 0x30000) {
            if (*x == 0)
                t.info(m1_089877cc, *x);
            else
                t.info(m2_089877cc, *x);
        }
    }
}

int trim089876cc(CHBString *) __asm__("FUN_08078b58");
void set089876cc(int, CHBString *) __asm__("FUN_08990080");

extern const CHBTraceInfo i089876cc __asm__("d_09d06990");
extern const char m1_089876cc[] __asm__("s_096fbe30");
extern const char m2_089876cc[] __asm__("s_096fbe4c");

void f089876cc(char *self, int ev, long long a, const CHBString &s0, const int *x) __asm__("FUN_089876cc");
void f089876cc(char *self, int ev, long long a, const CHBString &s0, const int *x)
{
    CHBTrace t(&i089876cc);
    if (ev == 4) {
        if (a == 0x30000) {
            if (*x == 0) {
                CHBString s(s0);
                trim089876cc(&s);
                register char *ob __asm__("r1") = *(char **)(self + 28);
                set089876cc(*(int *)(ob + 0x4e4), &s);
                t.info(m1_089876cc, s.c_str());
            } else {
                t.info(m2_089876cc, *x);
            }
        }
    }
}
