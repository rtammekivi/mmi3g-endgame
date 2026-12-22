/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_configTrace __asm__("d_09cf5d54");
extern const char s_intFormat[] __asm__("s_095d32f0");
extern const char s_intDefault[] __asm__("s_095d32f4");
extern const char s_intRead[] __asm__("s_095d3318");
int scan(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

int environmentInt(int, const char *name, int fallback) __asm__("FUN_086f97b8");
int environmentInt(int, const char *name, int fallback)
{
    CHBTrace trace(&s_configTrace);
    int value = 0;
    const char *text = getenv(name);
    if (!text) {
        value = fallback;
        trace.info(s_intDefault, name, fallback);
    } else {
        scan(text, s_intFormat, &value);
        trace.info(s_intRead, name, value);
    }
    return value;
}
