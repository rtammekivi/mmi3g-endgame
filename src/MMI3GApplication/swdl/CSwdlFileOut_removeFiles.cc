/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CSwdlFlashAccessC1Eiiii=0x086e2e40 _ZN16CSwdlFlashAccessD1Ev=0x086e3144 _ZN15CSwdlFileOutZipC1Ev=0x086e6200 */
#include "CASWDLString.h"

#pragma interface

extern const char s_sharedMemory[] __asm__("s_095ce870");
extern const char s_tmp[] __asm__("s_095ce87c");
extern const char s_directory[] __asm__("s_095ce890");
extern const CASWDLString s_separator __asm__("d_09cf5894");

int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");
void normalize(CASWDLString &name) __asm__("FUN_08686554");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");

class CSwdlFlashAccess {
public:
    CSwdlFlashAccess(int exclusive, int flash, int lock, int watch);
    ~CSwdlFlashAccess();
    int m_0[5];
};

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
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
    virtual void openDirectory(const CASWDLString &name);
    virtual int nextEntry(CASWDLString &name, CASWDLString *type);
    virtual void v15();
    virtual int isDirectory(const CASWDLString &name, int mode);
    virtual void v17();
    virtual void v18();
    virtual void release();
    int m_4[49];
};

class CSwdlFileOut {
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
    virtual int releaseFile(const CASWDLString &name);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int removeDirectory(const CASWDLString &name);
    int removeFiles(const CASWDLString &name) __asm__("FUN_086e4ffc");
};

int CSwdlFileOut::removeFiles(const CASWDLString &name)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    int result = 1;
    CASWDLString path(name);
    normalize(path);
    CSwdlFileOutZip *directory = new CSwdlFileOutZip;
    if (!directory->isDirectory(name, 0)) {
        directory->release();
        return 0;
    }
    directory->openDirectory(path);
    CASWDLString entry;
    CASWDLString type;
    while (directory->nextEntry(entry, &type) && result) {
        if (!compare(type, CASWDLString(s_directory), 1))
            result = removeDirectory(path + s_separator + entry);
        else
            result = releaseFile(CASWDLString((name + s_separator + entry).c_str()));
    }
    directory->release();
    return result;
}
