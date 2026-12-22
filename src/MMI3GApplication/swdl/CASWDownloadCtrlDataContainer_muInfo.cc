/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls -fno-cse-skip-blocks */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDownloadCtrlDataContainer.h"
#include "CSwdlDataTarget.h"

extern const char sMntIfsRootUsrBinDevbEide[] __asm__("s_095b8254");
extern const char sHBpersistenceSWDL[] __asm__("s_095b827c");
extern const char sInfoMuVariantTxt[] __asm__("s_095b8294");
extern const char sInfoMuHwIndexTxt[] __asm__("s_095b82a8");
extern const char sInfoMuRegionTxt[] __asm__("s_095b82bc");
extern const char sLogSubDirsIndexTxt[] __asm__("s_095b82d0");
extern const char sITHwIndexTxt[] __asm__("s_095b82e8");
extern const char sInfoIgnoreRegionVariantTxt[] __asm__("s_095b82f8");
extern const char sLogSubDirsRestartTxt[] __asm__("s_095b8318");
extern const char sLogRepeatCoUnt[] __asm__("s_095b8330");

int CASWDownloadCtrlDataContainer::hasFpgaDriver() const
{
    CSwdlLock lock(&containerMutex);
    CAGetFFSDataTarget file;
    return file.exists(CSwdlString(sMntIfsRootUsrBinDevbEide), 0);
}

int CASWDownloadCtrlDataContainer::saveString(const char *text, const CSwdlString &name)
{
    CSwdlLock lock(&containerMutex);
    CSwdlString path = CSwdlString(sHBpersistenceSWDL) + name;
    CAGetFFSDataTarget source;
    if (source.exists(path, 0))
        return 1;
    CAWriteFFSDataTarget file;
    int isSaved = 0;
    if (file.makeDirectories(path) && file.open(path, 0)) {
        CSwdlString value(text);
        if (file.write(value))
            isSaved = 1;
    }
    return isSaved;
}

int CASWDownloadCtrlDataContainer::saveMuInfo()
{
    CSwdlLock lock(&containerMutex);
    return saveString(m_muInfo.m_variant, CSwdlString(sInfoMuVariantTxt)) &&
           saveString(m_muInfo.m_hwIndex, CSwdlString(sInfoMuHwIndexTxt)) &&
           saveString(m_muInfo.m_region, CSwdlString(sInfoMuRegionTxt)) &&
           saveValue(m_muInfo.m_subDirIndex, CSwdlString(sLogSubDirsIndexTxt), 0) &&
           saveValue(m_muInfo.m_hwNumber, CSwdlString(sITHwIndexTxt), 1) &&
           saveValue((unsigned char)m_muInfo.m_isRegionIgnored, CSwdlString(sInfoIgnoreRegionVariantTxt), 0) &&
           saveValue((unsigned char)m_muInfo.m_isRestartRequired, CSwdlString(sLogSubDirsRestartTxt), 0) &&
           saveValue(m_muInfo.m_repeatCounter, CSwdlString(sLogRepeatCoUnt), 0);
}
