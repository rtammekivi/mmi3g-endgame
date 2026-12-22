/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-cse-follow-jumps -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLDeviceInfoSummary.h"

int scanText(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");
extern const char sEmpty[] __asm__("s_095b23a8");
extern const char sText[] __asm__("s_095b23b0");
extern const char sIgnoreFileCopyHwIndex[] __asm__("s_095b23b4");
extern const char sAudiInfoFile[] __asm__("s_095b23cc");
extern const char sSlash[] __asm__("s_095b23ac");

static inline int isHardware(const unsigned char &index, const unsigned &hardware, const int &isIgnored)
{
    return index == 0 || index == hardware || isIgnored;
}

void CASWDLDeviceInfoSummary::requestGetInfoFilePath()
{
    if (m_device.isEmpty()) {
        m_info->m_stub.responseGetInfoFilePath(CHBString(sEmpty), CHBString(sEmpty));
    } else {
        CSwdlString source;
        CHBString destination;
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        CSwdlMmiControl *control = container->mmiControl();
        unsigned hardware = 0;
        scanText(control->hardwareVersion().c_str(), sText, &hardware);
        int isHardwareIgnored =
 container->metaInfo()->isSet(CSwdlString(sIgnoreFileCopyHwIndex));
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        for (int i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (isHardware(info.m_hardware, hardware, isHardwareIgnored) && m_device == info.m_device && info.m_module == CHBString(sAudiInfoFile)) {
                source << dataContainer->mediumPath() + CSwdlString(sSlash) + CSwdlString(info.m_device) + CSwdlString(sSlash) + CSwdlString(info.m_module) + CSwdlString(sSlash)
                       << info.m_hardware << CSwdlString(sSlash) << CSwdlString(info.m_14c) << CSwdlString(sSlash) << CSwdlString(info.m_150);
                destination = info.targetPath();
                break;
            }
        }
        m_info->m_stub.responseGetInfoFilePath(source.toHBString(), destination);
    }
}
