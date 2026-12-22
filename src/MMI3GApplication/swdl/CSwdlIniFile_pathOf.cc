/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 */
#include "CASWDLString.h"

#pragma interface

extern const char s_open[] __asm__("d_095cdd58");
extern const char s_backslash[] __asm__("d_095cdd5c");
extern const char s_close[] __asm__("d_095cdd60");
extern const char s_slash[] __asm__("d_095cddd8");

CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString part(const CASWDLString &text, int from, int size) __asm__("FUN_08609bb0");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString replace(const CASWDLString &text, int from, int to) __asm__("FUN_086e3844");

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();
    void *m_vtable;
    void *m_mutex;
};

struct CSwdlIniFile {
    CASWDLString pathOf(const CASWDLString &device, const CASWDLString &hardware, const CASWDLString &version,
        const CASWDLString &module, const CASWDLString &section, const CASWDLString &file) __asm__("FUN_086e0b28");
    int findLink(const CASWDLString &section, CASWDLString *link) __asm__("FUN_086e0878");
    int m_0[6];
    void *m_mutex;
};

CASWDLString CSwdlIniFile::pathOf(const CASWDLString &device, const CASWDLString &hardware, const CASWDLString &version,
    const CASWDLString &module, const CASWDLString &section, const CASWDLString &file)
{
    CSwdlDeviceLock lock(m_mutex);
    CASWDLString link;
    CASWDLString path;
    if (findLink(CASWDLString(s_open) + device + CASWDLString(s_backslash) + hardware + CASWDLString(s_backslash) + version
            + CASWDLString(s_backslash) + module + CASWDLString(s_backslash) + section + CASWDLString(s_close), &link)) {
        int position;
        int isDirectory;
        if ((isDirectory = (position = link.find(CASWDLString(s_backslash))) != -1
                || (position = link.find(CASWDLString(s_slash))) != -1))
            assignText(path, CASWDLString(s_slash) + part(link, 1, position + 1) + file);
    } else {
        assignText(path, CASWDLString(s_slash) + device + CASWDLString(s_slash) + hardware + CASWDLString(s_slash) + version
            + CASWDLString(s_slash) + module + CASWDLString(s_slash) + file);
    }
    assignText(path, replace(path, '\\', '/'));
    return path;
}
