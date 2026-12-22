/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN20CASWDLDeviceVersionsC1ERK9CHBStringS2_S2_S2_S2_S2_S2_ii=0x08640f04 _ZN20CASWDLDeviceVersionsD1Ev=0x0860cca0 _ZN24CASWDLFileCopyInfoVectorC1Ev=0x08640d80 _ZN7CHBListI20CASWDLDeviceVersionsE5clearEv=0x08647120 _ZN7CHBListI20CASWDLDeviceVersionsE6appendERKS0_=0x086473f8 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIS_I17CASWDLCheckResultEE5clearEv=0x08646f00 _ZN7CHBListIS_I9CHBStringEE5clearEv=0x08646378 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZNK7CHBListIiEixEi=0x080a0610 _Znwj=0x0807e738 */
#include "CASWDLFileCopyManager.h"

template <> void CHBList<CASWDLDeviceVersions>::clear();

void *operator new(unsigned size) throw();

extern const char sEmpty[] __asm__("s_095b0a00");
extern const char sDir[] __asm__("s_095b0b74");
extern const char sFile[] __asm__("s_095b0b78");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sText[] __asm__("s_095b1310");

void CASWDLFileCopyManager::rebuild(int isReset)
{
    if (isReset) {
        m_infos->clear();
        m_infos->squeeze();
    }
    m_selected.clear();
    const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    int section;
    metaInfo->rewind();
    while ((section = metaInfo->findNext(CSwdlString(sEmpty), CSwdlString(sEmpty), -1, CSwdlString(sEmpty),
                                         CSwdlString(sDir))) != -1)
        addSection(section);
    metaInfo->rewind();
    while ((section = metaInfo->findNext(CSwdlString(sEmpty), CSwdlString(sEmpty), -1, CSwdlString(sEmpty),
                                         CSwdlString(sFile))) != -1)
        addSection(section);
    addInstalledModules();
}

static inline void addVersions(CHBList<CASWDLDeviceVersions> &list, const CSwdlString &name, const CASWDLFileCopyInfo &info, int k)
{
    const CHBString &device = info.m_dependsDevices[k];
    const CHBString &version = info.m_dependsVersions[k];
    const CHBString &modules = info.m_40[k];
    const CHBString &m50 = info.m_50[k];
    const CHBString &m60 = info.m_60[k];
    const int &m70 = info.m_70[k];
    const int &m80 = info.m_80[k];
    list.append(CASWDLDeviceVersions(name.toHBString(), device, info.m_device, version, modules, m50, m60, m70, m80));
}

CHBList<CASWDLDeviceVersions> &CASWDLFileCopyManager::updateDeviceVersions(int isReset)
{
    if (isReset) {
        if (m_infos) {
            delete m_infos;
            m_infos = 0;
        }
        m_infos = new CASWDLFileCopyInfoVector;
        if (!m_infos)
            hbAssertFailed(177, sSourceFile);
        m_cachedDevices.clear();
        m_cachedVersions.clear();
        m_cachedResults.clear();
        rebuild(0);
    }
    m_deviceVersions.clear();
    for (int i = 0; i < m_infos->count(); i++) {
        const CASWDLFileCopyInfo &info = (*const_cast<const CASWDLFileCopyInfoVector *>(m_infos))[i];
        for (int k = 0; k < info.m_dependsDevices.count(); k++) {
            CSwdlString name(info.m_dependsDevices[k] + CHBString(sText) + info.m_dependsVersions[k]);
            if (!findDeviceVersions(name.toHBString()))
                addVersions(m_deviceVersions, name, info, k);
        }
    }
    return m_deviceVersions;
}
