/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 */
#include "CASWDLString.h"

#pragma interface

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();
    int m_0[2];
};

struct CSwdlIniFile {
    int read(const CASWDLString &module, const CASWDLString &image, unsigned index, const int device, const CASWDLString &key,
        const CASWDLString &name, CASWDLString &value) __asm__("FUN_086e1a94");
    void findSection(CASWDLString &section, const CASWDLString &module, const CASWDLString &image, unsigned index, const int device,
        const CASWDLString &key) __asm__("FUN_086df554");
    CASWDLString valueOf(const CASWDLString &section, const CASWDLString &name) __asm__("FUN_086e149c");
    int m_0[6];
    void *m_mutex;
};

int CSwdlIniFile::read(const CASWDLString &module, const CASWDLString &image, unsigned index, const int device,
    const CASWDLString &key, const CASWDLString &name, CASWDLString &value)
{
    CSwdlDeviceLock lock(m_mutex);
    CASWDLString section;
    findSection(section, module, image, index, device, key);
    assignText(value, valueOf(section, name));
    return value.isEmpty() ^ 1;
}
