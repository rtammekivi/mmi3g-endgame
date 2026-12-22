/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBTrace.h"

extern const CHBTraceInfo s_compareTrace __asm__("d_09cf5d6c");
extern const char s_default[] __asm__("s_095d31b8");
extern const char s_yes[] __asm__("s_095d31b0");
extern const char s_no[] __asm__("s_095d31b4");
extern const char s_compared[] __asm__("s_095d320c");
extern const char s_has[] __asm__("s_095d31e8");
extern const char s_hasNot[] __asm__("s_095d31ec");
extern const char s_true[] __asm__("s_095d31fc");
extern const char s_false[] __asm__("s_095d3204");
extern "C" char *getenv(const char *name) __asm__("FUN_08049494");
int compareText(const char *a, const char *b) __asm__("FUN_0804bcd4");

struct CDSIEnvironment {
    int hasValue(const char *name, const char *value, int defaultValue) __asm__("FUN_086f95f0");
};

int CDSIEnvironment::hasValue(const char *name, const char *value, int defaultValue)
{
    CHBTrace trace(&s_compareTrace);
    const char *text = getenv(name);
    if (!text) {
        trace.info(s_default, name, defaultValue ? s_yes : s_no);
        return defaultValue;
    }
    int result = compareText(text, value) == 0;
    do {
        trace.info(s_compared, name, result ? s_has : s_hasNot, value, result ? s_true : s_false);
    } while (0);
    return result;
}
