/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1Ec=0x086e3414 */
#define CASWDLSTRING_FROM_CHARACTER
#include "CASWDLString.h"

extern const char s_empty[] __asm__("d_095ce958");

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString &appendText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609cd4");
void setNarrow(CASWDLString &text) __asm__("FUN_08686554");
void setWide(CASWDLString &text) __asm__("FUN_08651420");

class CSwdlFileIn {
public:
    virtual void v0();
    virtual void v1();
    virtual int readByte(unsigned char *value);
    virtual int readShort(short *value);
    int readText(CASWDLString &text) __asm__("FUN_086e79b0");
};

int CSwdlFileIn::readText(CASWDLString &text)
{
    unsigned char kind = 0;
    if (!readByte(&kind))
        return 0;
    assignText(text, CASWDLString(s_empty));
    if (kind == 1) {
        setNarrow(text);
        unsigned char value = 0;
        while (1) {
            if (!readByte(&value))
                return 0;
            if (!value)
                break;
            appendText(text, CASWDLString((char)value));
        }
    } else if (kind == 0) {
        setWide(text);
        short value = 0;
        while (1) {
            if (!readShort(&value))
                return 0;
            if (!value)
                break;
            appendText(text, CASWDLString((char)value));
        }
    } else {
        return 0;
    }
    return 1;
}
