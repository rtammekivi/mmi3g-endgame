/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 _ZN16CSwdlFlashAccessC1Eiiii=0x086e2e40 _ZN16CSwdlFlashAccessD1Ev=0x086e3144 */
#include "CASWDLString.h"

#pragma interface

extern const char s_memoryPath[] __asm__("s_095ce95c");
extern const char s_temporaryPath[] __asm__("s_095ce968");
extern const char s_separator[] __asm__("d_095ce978");
extern const char s_directory[] __asm__("s_095ce980");
extern const char s_file[] __asm__("s_095ce984");

CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
int operator==(const CASWDLString &a, const char *b) __asm__("FUN_08609d2c");
int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");

class CSwdlFlashAccess {
public:
    CSwdlFlashAccess(int exclusive, int flash, int lock, int watch);
    ~CSwdlFlashAccess();
    int m_0[5];
};

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    virtual ~CSwdlFileOutZip();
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
    virtual int fileSize(const CASWDLString &name);
    long long directorySize(const CASWDLString &name) __asm__("FUN_086e751c");
    void openDirectory(const CASWDLString &name) __asm__("FUN_086e6fa0");
    int nextEntry(CASWDLString &name, CASWDLString *type) __asm__("FUN_086e7100");
    int m_4[49];
};

long long CSwdlFileOutZip::directorySize(const CASWDLString &name)
{
    long long size = 0;
    int isTemporary = 0;
    int isMatch;
    if ((isMatch = startsWith(name, CASWDLString(s_memoryPath), 0) || startsWith(name, CASWDLString(s_temporaryPath), 0)))
        isTemporary = 1;
    CSwdlFlashAccess access(isTemporary, isTemporary ^ 1, 0, 0);
    CSwdlFileOutZip directory;
    CASWDLString entry;
    CASWDLString type;
    directory.openDirectory(name);
    while (directory.nextEntry(entry, &type)) {
        if (type == s_directory)
            size += directorySize(name + CASWDLString(s_separator) + entry);
        else if (type == s_file)
            size += fileSize(name + CASWDLString(s_separator) + entry);
    }
    return size;
}
