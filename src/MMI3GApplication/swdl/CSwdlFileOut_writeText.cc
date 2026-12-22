/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"

void normalize(CASWDLString &name) __asm__("FUN_08686554");

int isWide(const CASWDLString &text) __asm__("FUN_086e47ec");
unsigned wideAt(const CASWDLString &text, unsigned index) __asm__("FUN_086e47d8");
int byteAt(const CASWDLString &text, unsigned index) __asm__("FUN_086e3694");

class CSwdlFileOut {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int writeByte(unsigned char byte);
    int writeText(const CASWDLString &text) __asm__("FUN_086e53a4");
    int m_4[10];
    CASWDLString m_name;
};

int CSwdlFileOut::writeText(const CASWDLString &text)
{
    int ok = 1;
    CASWDLString copy(text);
    normalize(copy);
    if (!m_name.isEmpty()) {
        ok = ok && writeByte(!isWide(copy));
        for (unsigned i = 0; i < copy.length(); i++) {
            if (isWide(copy)) {
                unsigned character = wideAt(copy, i);
                ok = ok && writeByte(character >> 8);
                ok = ok && writeByte(character);
            } else {
                int character = byteAt(copy, i);
                ok = ok && writeByte(character);
            }
        }
        if (isWide(copy)) {
            ok = ok && writeByte(0);
            ok = ok && writeByte(0);
        } else {
            ok = ok && writeByte(0);
        }
    }
    return ok;
}
