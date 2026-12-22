/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBTrace.h"

extern const CHBTraceInfo s_flagTrace __asm__("d_09cf5d54");
extern const char s_default[] __asm__("s_095d3334");
extern const char s_format[] __asm__("s_095d32f0");
extern const char s_read[] __asm__("s_095d335c");
extern const char s_true[] __asm__("s_095d31fc");
extern const char s_false[] __asm__("s_095d3204");
extern "C" char *getenv(const char *name) __asm__("FUN_08049494");
extern "C" int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

struct CDSIEnvironment {
    int readFlag(const char *name, int defaultValue) __asm__("FUN_086f9848");
};

int CDSIEnvironment::readFlag(const char *name, int defaultValue)
{
    CHBTrace trace(&s_flagTrace);
    int result = 0;
    const char *text = getenv(name);
    if (!text) {
        result = defaultValue;
        trace.info(s_default, name, result ? s_true : s_false);
    } else {
        int value = 0;
        sscanf(text, s_format, &value);
        result = value != 0;
        trace.info(s_read, name, result ? s_true : s_false);
    }
    return result;
}
