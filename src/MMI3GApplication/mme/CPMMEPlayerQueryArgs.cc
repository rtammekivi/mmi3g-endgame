/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CPMMEPlayerQueryArgsC1EiiRK9CHBStringS2_iii=0x09077a68 */
#include "CHBString.h"

extern const char sqlQueryArgs[] __asm__("s_0960fe54");

class CPMMEPlayerQueryArgs {
public:
    CPMMEPlayerQueryArgs(int a, int b, const CHBString &c, const CHBString &d, int e, int f, int g);

    int m_raw[7];
};

CPMMEPlayerQueryArgs makeQueryArgs() __asm__("FUN_087b79d4");

CPMMEPlayerQueryArgs makeQueryArgs()
{
    return CPMMEPlayerQueryArgs(0, 0, CHBString(sqlQueryArgs), CHBString(sqlQueryArgs), 4, 0, 0);
}
