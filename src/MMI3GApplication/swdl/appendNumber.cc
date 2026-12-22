/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"

extern const char s_width[] __asm__("s_095ce6d4");
extern const char s_percent[] __asm__("d_095ce6d8");
extern const char s_hexadecimal[] __asm__("d_095ce6dc");
extern const char s_unsigned[] __asm__("d_095ce6e0");
extern const char s_signed[] __asm__("d_095ce6e8");
extern const char s_unsignedLong[] __asm__("s_095ce6e4");
extern const char s_signedLong[] __asm__("s_095ce6ec");

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString join(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString &appendNumber(CASWDLString &text, unsigned number) __asm__("FUN_086e3a00");
CASWDLString &appendNumber(CASWDLString &text, unsigned long long number) __asm__("FUN_086e3b84");
CASWDLString &appendNumber(CASWDLString &text, int number) __asm__("FUN_086e3d10");
CASWDLString &appendNumber(CASWDLString &text, long long number) __asm__("FUN_086e3e94");

CASWDLString &appendNumber(CASWDLString &text, unsigned number)
{
    CASWDLString width;
    if (text.m_8)
        width.m_text.format(s_width, text.m_8);
    CASWDLString format;
    if (!text.m_4)
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_hexadecimal)));
    else
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_unsigned)));
    CASWDLString digits;
    digits.m_text.format(format.c_str(), number);
    assignText(text, CASWDLString(text.m_text + digits.m_text));
    return text;
}

CASWDLString &appendNumber(CASWDLString &text, unsigned long long number)
{
    CASWDLString width;
    if (text.m_8)
        width.m_text.format(s_width, text.m_8);
    CASWDLString format;
    if (!text.m_4)
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_hexadecimal)));
    else
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_unsignedLong)));
    CASWDLString digits;
    digits.m_text.format(format.c_str(), number);
    assignText(text, CASWDLString(text.m_text + digits.m_text));
    return text;
}

CASWDLString &appendNumber(CASWDLString &text, int number)
{
    CASWDLString width;
    if (text.m_8)
        width.m_text.format(s_width, text.m_8);
    CASWDLString format;
    if (!text.m_4)
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_hexadecimal)));
    else
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_signed)));
    CASWDLString digits;
    digits.m_text.format(format.c_str(), number);
    assignText(text, CASWDLString(text.m_text + digits.m_text));
    return text;
}

CASWDLString &appendNumber(CASWDLString &text, long long number)
{
    CASWDLString width;
    if (text.m_8)
        width.m_text.format(s_width, text.m_8);
    CASWDLString format;
    if (!text.m_4)
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_hexadecimal)));
    else
        assignText(format, join(join(CASWDLString(s_percent), width), CASWDLString(s_signedLong)));
    CASWDLString digits;
    digits.m_text.format(format.c_str(), number);
    assignText(text, CASWDLString(text.m_text + digits.m_text));
    return text;
}
