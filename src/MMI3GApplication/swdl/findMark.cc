/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CSwdlFlashC1Ev=0x086de010 _ZN10CSwdlFlashD1Ev=0x086de0a0 strncmp=0x0804b0cc */
#include "CASWDLString.h"

extern "C" int strncmp(const char *a, const char *b, unsigned size);

class CSwdlFlash {
public:
    CSwdlFlash();
    ~CSwdlFlash();
    int control(int command, unsigned address, unsigned size, void *data) __asm__("FUN_086ded08");
    int m_0[2];
};

unsigned findMark(unsigned address, const CASWDLString &first, const CASWDLString &second) __asm__("FUN_086d1ce4");

unsigned findMark(unsigned address, const CASWDLString &first, const CASWDLString &second)
{
    unsigned char data[1024];
    CSwdlFlash flash;
    if (flash.control(10, address, sizeof(data) - 1, data))
        return 0;
    if (data[0] == 0xff && data[1] == data[0] && data[2] == data[1] && data[3] == data[2])
        return 0;
    unsigned short at = 0;
    unsigned short length = (unsigned)first.length() >= (unsigned)second.length() ? first.length() : second.length();
    for (; at < sizeof(data) - length; at++) {
        if (strncmp((const char *)data + at, first.c_str(), first.length()) == 0)
            return address + at;
        if (strncmp((const char *)data + at, second.c_str(), second.length()) == 0)
            return address + at;
    }
    return 0;
}
