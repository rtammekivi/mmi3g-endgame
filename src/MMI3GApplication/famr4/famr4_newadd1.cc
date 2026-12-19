/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M0887af68C1EPci=0x08879ff4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti0887af68 __asm__("d_09cff3fc");
extern const char m0887af68[] __asm__("s_09680b5c");
struct M0887af68 {
    char m[16];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0887af68(char *owner, int a);
};
void add0887af68(char *, M0887af68 *) __asm__("FUN_08883278");
void f0887af68(char *self, const int &a) __asm__("FUN_0887af68");
void f0887af68(char *self, const int &a)
{
    CHBTrace t(&ti0887af68);
    t.info(m0887af68, a);
    add0887af68(self + 1392, new M0887af68(self, a));
}
