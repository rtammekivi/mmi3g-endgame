/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSwdlDownloadDeviceC1ERK11CSwdlStringiiiiih=0x086cb7b0 _ZN19CSwdlDownloadDeviceD1Ev=0x086cb7f0 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceSetInfo __asm__("d_09ce37ec");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sSetDeviceInfo[] __asm__("s_095b5c38");
extern const char sId[] __asm__("s_095b5c4c");
extern const char sName[] __asm__("s_095b5c64");
extern const char sHwInstance[] __asm__("s_095b5c7c");
extern const char sBlockSize[] __asm__("s_095b5c94");
extern const char sModuleCount[] __asm__("s_095b5cac");
extern const char sNewDevice[] __asm__("s_095b5cc4");
extern const char sSeparator[] __asm__("s_095b3bf0");
extern const char sEmpty[] __asm__("s_095b3bfc");

int CACtrlSoftwareDownload::setDeviceInfo(unsigned id, const CSwdlString &name, int hwInstance, const int busId,
                                          const int language, int blockSize, int moduleCount,
                                          const CSwdlCodeVector &data)
{
    CHBTrace trace(&traceSetInfo);
    trace.info(sSetDeviceInfo, sPrefix);
    trace.info(sId, sPrefix, id);
    trace.info(sName, sPrefix, name.c_str());
    trace.info(sHwInstance, sPrefix, hwInstance);
    trace.info(sBlockSize, sPrefix, blockSize);
    trace.info(sModuleCount, sPrefix, moduleCount);
    int isSet = 1;
    CSwdlDeviceVector &devices = m_container->deviceTable();
    CSwdlDevice *device = devices.findByName(name, hwInstance);
    if (!device) {
        trace.info(sNewDevice, sPrefix);
        if (!m_container->downloadState().isSelected()) {
            CSwdlString text(name);
            ((text += CSwdlString(sSeparator)) += hwInstance) += CSwdlString(sSeparator);
            m_container->logEvent(text, 290, CSwdlString(sEmpty), -1);
            return 0;
        }
        CSwdlDownloadDevice created(name, hwInstance, id, busId, language, blockSize, moduleCount);
        if (!created.readModules(data))
            return 0;
        devices.append(created);
    } else {
        isSet = device->setInfo(id, busId, language, blockSize, moduleCount, data);
    }
    if (isSet)
        m_container->updateSvmHistory(id);
    return isSet;
}
