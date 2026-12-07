/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const long long tab089006e4[] __asm__("s_096bc688");
extern const CHBTraceInfo i089006e4 __asm__("d_09d032e4");
extern const char f1_089006e4[] __asm__("s_096bb020");
extern const char f2_089006e4[] __asm__("s_096bb0d0");
extern const char m1_089006e4[] __asm__("s_096bb090");
extern const char m2_089006e4[] __asm__("s_096bb118");
int chk089006e4(char *, const char *) __asm__("FUN_08900664");

int f089006e4(char *self) __asm__("FUN_089006e4");
int f089006e4(char *self)
{
    short i = 0;
    CHBTrace t(&i089006e4);
    CHBString s;
    const long long *p = tab089006e4;
    do {
        s.format(f1_089006e4, *p);
        if (!chk089006e4(self, s.c_str())) {
            t.error(m1_089006e4);
            return 0;
        }
        s.format(f2_089006e4, (int)*p, (int)*p);
        if (!chk089006e4(self, s.c_str())) {
            t.error(m2_089006e4);
            return 0;
        }
        i++;
        p++;
    } while (i < 4);
    return 1;
}
