/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CSwdlFlashAccessC1Eiiii=0x086e2e40 _ZN16CSwdlFlashAccessD1Ev=0x086e3144 _ZN15CSwdlFileOutZipC1Ev=0x086e6200 */
#include "CASWDLString.h"

#pragma interface

extern const char s_sharedMemory[] __asm__("s_095ce870");
extern const char s_tmp[] __asm__("s_095ce87c");
extern const char s_directory[] __asm__("s_095ce890");
extern const char s_any[] __asm__("d_095ce8a8");
extern const char s_one[] __asm__("d_095ce8ac");
extern const char s_removing[] __asm__("s_095ce8b0");
extern const CASWDLString s_separator __asm__("d_09cf5894");

int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");
void normalize(CASWDLString &name) __asm__("FUN_08686554");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");

int findText(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e37c4");
CASWDLString part(const CASWDLString &text, int from, int size) __asm__("FUN_08609bb0");
int endsWith(const CASWDLString &text, const CASWDLString &end) __asm__("FUN_086e3630");
CASWDLString &appendText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609cd4");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
int printf(const char *format, ...) __asm__("FUN_08048fc4");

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
    virtual ~CSwdlFileOutZip();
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
    int removeMatching(const CASWDLString &name) __asm__("FUN_086e5d24");
    int matches(const CASWDLString &name, const CASWDLString &pattern) __asm__("FUN_086e5c54");
};

int CSwdlFileOut::removeMatching(const CASWDLString &name)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    int result = 1;
    CSwdlFileOutZip *directory = new CSwdlFileOutZip;
    CASWDLString path(name);
    normalize(path);
    CASWDLString folder;
    CASWDLString pattern;
    int isPattern;
    if ((isPattern = findText(path, CASWDLString(s_any), 0) != -1 || findText(path, CASWDLString(s_one), 0) != -1)) {
        int slash = path.find(s_separator);
        if (slash != -1) {
            assignText(folder, part(path, 0, slash));
            assignText(pattern, path.mid(slash + 1));
        } else {
            assignText(pattern, path);
        }
    } else if (directory->isDirectory(path, 0)) {
        assignText(folder, path);
    } else {
        int slash = path.find(s_separator);
        if (slash != -1) {
            assignText(folder, part(path, 0, slash));
            assignText(pattern, path.mid(slash + 1));
        } else {
            assignText(pattern, path);
        }
    }
    if (folder.isEmpty()) {
        delete directory;
        return 0;
    }
    if (!endsWith(folder, s_separator))
        appendText(folder, s_separator);
    if (pattern.isEmpty())
        assignText(pattern, CASWDLString(s_any));
    if (!directory->isDirectory(folder, 0)) {
        delete directory;
        return 0;
    }
    printf(s_removing, folder.c_str(), pattern.c_str());
    directory->openDirectory(folder);
    CASWDLString entry;
    CASWDLString type;
    while (directory->nextEntry(entry, &type) && result) {
        if (compare(type, CASWDLString(s_directory), 1)) {
            if (matches(entry, pattern))
                result = releaseFile(CASWDLString((folder + entry).c_str()));
        }
    }
    delete directory;
    return result;
}
