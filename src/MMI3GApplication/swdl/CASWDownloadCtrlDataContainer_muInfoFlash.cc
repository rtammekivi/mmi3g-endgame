/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10CSwdlFlashC1Ev=0x086de010 _ZN10CSwdlFlashD1Ev=0x086de0a0 _ZN11CSwdlMuInfoC1Ev=0x0867bbd8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN13CSwdlTransferC1Ei=0x08c7cd80 _ZN13CSwdlTransferD1Ev=0x08c7cdc0 _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

void copyText(char *to, const char *from) __asm__("FUN_08048cd0");
int compareMemory(const void *a, const void *b, unsigned size) __asm__("FUN_0804b44c");
void *fillMemory(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");

int CASWDownloadCtrlDataContainer::writeMuInfo(int address)
{
    CSwdlLock lock(&containerMutex);
    CSwdlMmiControl *control = mmiControl();
    CSwdlString variant = control->variant();
    copyText(m_muInfo.m_variant, variant.c_str());
    m_muInfo.m_hwIndex[0] = 0;
    CSwdlString hardware = control->hardwareVersion();
    copyText(m_muInfo.m_hwIndex, hardware.c_str());
    m_muInfo.m_region[0] = 0;
    m_muInfo.m_isRegionIgnored = control->isRegionIgnored();
    CSwdlString name = region();
    copyText(m_muInfo.m_region, name.c_str());
    m_muInfo.m_subDirIndex = 0;
    CSwdlTransfer checksum(1);
    const unsigned char *data = (const unsigned char *)&m_muInfo;
    for (int i = 56; i != 0; i--)
        checksum.add(*data++);
    m_muInfo.m_checksum = checksum.checksum();
    CSwdlMuInfo stored;
    CSwdlMuInfo erased;
    fillMemory(&erased, 255, sizeof(erased));
    if (!readMuInfo(address, stored) || compareMemory(&stored, &erased, sizeof(stored)) != 0)
        return 0;
    CSwdlFlash flash;
    if (flash.rawIo(12, address, sizeof(m_muInfo), &m_muInfo))
        return 0;
    return sizeof(m_muInfo);
}
