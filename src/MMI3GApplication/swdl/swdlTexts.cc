/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ec=0x086e3414 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#define CASWDLSTRING_FROM_CHARACTER
#include "CASWDLString.h"
#include "libcImports.h"

extern const char s_ipl[] __asm__("s_095ca094");
extern const char s_fpga[] __asm__("s_095ca098");
extern const char s_emergencyFpga[] __asm__("s_095ca0a0");
extern const char s_ifsNeeded[] __asm__("s_095ca0b0");
extern const char s_emergencyIfs[] __asm__("s_095ca0c8");
extern const char s_efsNeeded[] __asm__("s_095ca0d8");
extern const char s_hexPrefix[] __asm__("d_095ce7ac");
extern const char s_zero[] __asm__("d_095ce7b0");
extern const char s_noText[] __asm__("d_095ce958");
extern const char s_noKey[] __asm__("d_095cdd80");
extern const char s_keyFormat[] __asm__("s_095cdd84");
extern const char s_cstr[] __asm__("d_095cf338");

CASWDLString lowerCase(const CASWDLString &text) __asm__("FUN_086e34c8");
int sameText(const CASWDLString &text, const char *other) __asm__("FUN_08609d2c");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString &appendText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609cd4");
CASWDLString part(const CASWDLString &text, int from, int size) __asm__("FUN_08609bb0");
CASWDLString join(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
int findName(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e3724");

int imageKind(const CASWDLString &text) __asm__("FUN_086d2648");
int imageKind(const CASWDLString &text)
{
    CASWDLString name(text);
    assignText(name, lowerCase(name));
    if (sameText(name, s_ipl))
        return 0;
    if (sameText(name, s_fpga))
        return 1;
    if (sameText(name, s_emergencyFpga))
        return 2;
    if (sameText(name, s_ifsNeeded))
        return 3;
    if (sameText(name, s_emergencyIfs))
        return 5;
    if (sameText(name, s_efsNeeded))
        return 6;
    return 8;
}

CASWDLString replaceText(const CASWDLString &text, const CASWDLString &from, const CASWDLString &to)
    __asm__("FUN_086e3924");
CASWDLString replaceText(const CASWDLString &text, const CASWDLString &from, const CASWDLString &to)
{
    unsigned position = 0;
    CASWDLString result;
    int found;
    while ((found = findName(text, from, position)) != -1) {
        appendText(result, join(part(text, position, found), CASWDLString(to)));
        position = found + from.length();
    }
    if (position < (unsigned)text.length())
        appendText(result, text.mid(position));
    return result;
}

CASWDLString replaceCharacter(const CASWDLString &text, char from, char to) __asm__("FUN_086e3844");
CASWDLString replaceCharacter(const CASWDLString &text, char from, char to)
{
    int position = 0;
    CASWDLString result;
    int found;
    while ((found = findName(text, CASWDLString(from), position)) != -1) {
        appendText(result, join(part(text, position, found), CASWDLString(to)));
        position = found + 1;
    }
    appendText(result, text.mid(position));
    return result;
}

class CSwdlLineReader {
public:
    virtual void v0();
    virtual void v1();
    virtual int next(unsigned char *value);
    int readLine(CASWDLString &line) __asm__("FUN_086e7ab4");
};

int CSwdlLineReader::readLine(CASWDLString &line)
{
    assignText(line, CASWDLString(s_noText));
    unsigned char value = 0;
    bool wasReturn = false;
    while (next(&value)) {
        int isText = value != 13;
        int isInLine = value != 10;
        if (isText & isInLine) {
            appendText(line, CASWDLString((char)value));
        } else if (value == 13) {
            next(&value);
            wasReturn = true;
            break;
        } else if (value == 10) {
            break;
        }
    }
    return !line.isEmpty() || wasReturn;
}

class CSwdlOutput {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int writePlain(const CASWDLString &text);
    virtual void v18();
    virtual int writeText(const CASWDLString &text);
    virtual int exists(const CASWDLString &name);
    int put(const CASWDLString &text) __asm__("FUN_086e44f8");
    int putNew(const CASWDLString &text) __asm__("FUN_086e4618");
};

int CSwdlOutput::put(const CASWDLString &text)
{
    int position = text.find(CASWDLString(s_hexPrefix));
    if ((unsigned)(position + 1) <= 1 || (position == 1 && sameText(part(text, 0, 1), s_zero))) {
        return writeText(text);
    } else {
        int isMissing = exists(part(text, 0, position)) ^ 1;
        if (isMissing)
            return 0;
        return writeText(text);
    }
}

int CSwdlOutput::putNew(const CASWDLString &text)
{
    int position = text.find(CASWDLString(s_hexPrefix));
    if ((unsigned)(position + 1) <= 1 || (position == 1 && sameText(part(text, 0, 1), s_zero)))
        return 1;
    else
        return exists(part(text, 0, position));
}
