/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

extern const CHBTraceInfo i0853d0f0 __asm__("d_09cdfc20");
extern const char s0853d0f0[] __asm__("s_09553c10");
extern char mtx0853d0f0[] __asm__("d_09a37a1c");
struct E0853d0f0 { int a, b; };
extern E0853d0f0 tab0853d0f0[] __asm__("d_09cdfc04");
int lock0853d0f0(char *) __asm__("FUN_0804c770");
int unlock0853d0f0(char *) __asm__("FUN_0804bd28");
void g0853d0f0(void *, unsigned *p) __asm__("FUN_0853d0f0");
void g0853d0f0(void *, unsigned *p)
{
    if (p[1] > 1) {
        CHBTrace t(&i0853d0f0);
        t.error(s0853d0f0);
    } else {
        lock0853d0f0(mtx0853d0f0);
        tab0853d0f0[p[1]].b = 0;
        unlock0853d0f0(mtx0853d0f0);
    }
}
