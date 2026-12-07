/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*VFn2)(int, int);
extern const CHBTraceInfo t09cdd180 __asm__("d_09cdd180");
extern const char m09524500[] __asm__("s_09524500");
extern const char m0952455c[] __asm__("s_0952455c");
extern const char m095245c4[] __asm__("s_095245c4");

void FUN_08491c28(int a, const int *b, const int *c, int d) __asm__("FUN_08491c28");
void FUN_08491c28(int a, const int *b, const int *c, int d)
{
    CHBTrace trace(&t09cdd180);
    if (d == 0 && *c == 0) {
        if (*b == 0) {
            trace.info(m09524500);
            (*(VFn2 *)(*(char **)(a + 20) + 16))(a + 20, 1);
        } else {
            trace.info(m0952455c);
        }
    } else {
        trace.error(m095245c4);
    }
}
