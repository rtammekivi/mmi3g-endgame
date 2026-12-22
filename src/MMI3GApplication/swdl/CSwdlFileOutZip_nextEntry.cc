/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fno-inline-functions */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "libcImports.h"

#pragma interface

struct dirent {
    int m_0[5];
    char d_name[1];
};

struct CSwdlFileStatus {
    int m_0[11];
    int m_mode;
    int m_30[6];
};

extern const char s_noName[] __asm__("d_095ce958");
extern const char s_current[] __asm__("d_095ce970");
extern const char s_error[] __asm__("s_095ce97c");
extern const char s_directory[] __asm__("s_095ce980");
extern const char s_file[] __asm__("s_095ce984");
extern const char s_parent[] __asm__("s_095ce98c");

extern "C" dirent *readdir(void *directory) __asm__("FUN_08049f4c");
extern "C" int closedir(void *directory) __asm__("FUN_0804cee0");
int fileStatus(const char *name, CSwdlFileStatus *status) __asm__("FUN_086e9a9c");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");

struct CSwdlFlashAccess {
    void close() __asm__("FUN_086e3080");
};

class CSwdlFileOutZip {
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
    virtual int next(CASWDLString &name, CASWDLString *type);
    int nextEntry(CASWDLString &name, CASWDLString *type) __asm__("FUN_086e7100");
    int m_4[13];
    CASWDLString m_target;
    void *m_directory;
    dirent *m_entry;
    int m_4c[26];
    CSwdlFlashAccess m_access;
};

int CSwdlFileOutZip::nextEntry(CASWDLString &name, CASWDLString *type)
{
    if (m_target.isEmpty()) {
        m_access.close();
        return 0;
    }
    if (m_entry) {
        assignText(name, CASWDLString(m_entry->d_name));
        if (type) {
            CSwdlFileStatus status;
            char path[400];
            strcpy(path, (m_target + name).c_str());
            if (fileStatus(path, &status))
                assignText(*type, CASWDLString(s_error));
            else if ((status.m_mode & 0xf000) == 0x4000)
                assignText(*type, CASWDLString(s_directory));
            else
                assignText(*type, CASWDLString(s_file));
        }
        m_entry = readdir(m_directory);
        int isRelative;
        if ((isRelative = !compare(name, CASWDLString(s_current), 1) || !compare(name, CASWDLString(s_parent), 1))) {
            assignText(name, CASWDLString(s_noName));
            return next(name, type);
        }
        if (!m_entry && closedir(m_directory)) {
            m_access.close();
            return 0;
        }
        return 1;
    }
    m_access.close();
    return 0;
}
