/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlIntMapD1Ev=0x0865d840 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlStateManagerD2Ev=0x086cc760 _ZN20CSwdlDownloadMonitorD1Ev=0x086c8970 _ZN20IASWDLDownloadStatusD2Ev=0x086cc594 _ZN20IASWDLDownloadUnlockD2Ev=0x086cc468 _ZN21CSwdlDevicePointerMapD1Ev=0x0866d954 _ZN21CSwdlDownloadModeListD1Ev=0x086c823c _ZN22CACtrlSoftwareDownloadD0Ev=0x0866d9a8 _ZN22CACtrlSoftwareDownloadD1Ev=0x0866dbac _ZN22IASWDLDownloadExtendedD2Ev=0x086cc530 _ZN22IASWDLDownloadTimeoutsD2Ev=0x086cc404 _ZN24IASWDLDownloadProcessingD2Ev=0x086cc4cc _ZN25CSwdlStartApplicationListD1Ev=0x086cab70 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV22CACtrlSoftwareDownload=0x095b39c0 _ZThn12_N22CACtrlSoftwareDownloadD0Ev=0x0866d984 _ZThn12_N22CACtrlSoftwareDownloadD1Ev=0x0866db88 _ZThn16_N22CACtrlSoftwareDownloadD0Ev=0x0866d978 _ZThn16_N22CACtrlSoftwareDownloadD1Ev=0x0866db7c _ZThn20_N22CACtrlSoftwareDownloadD0Ev=0x0866d96c _ZThn20_N22CACtrlSoftwareDownloadD1Ev=0x0866db70 _ZThn4_N22CACtrlSoftwareDownloadD0Ev=0x0866d99c _ZThn4_N22CACtrlSoftwareDownloadD1Ev=0x0866dba0 _ZThn8_N22CACtrlSoftwareDownloadD0Ev=0x0866d990 _ZThn8_N22CACtrlSoftwareDownloadD1Ev=0x0866db94 _ZdlPv=0x0807e414 */
#include "CACtrlSoftwareDownload.h"


extern const CHBTraceInfo traceDestructor __asm__("d_09ce3c0c");
extern const char sFormat[] __asm__("s_095b3c40");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sEnter[] __asm__("s_095b48c0");
extern const char sLeave[] __asm__("s_095b48f8");

CACtrlSoftwareDownload::~CACtrlSoftwareDownload()
{
    CHBTrace trace(&traceDestructor);
    trace.info(sFormat, sPrefix, sEnter);
    m_timers->stopDeviceAborted(0xffff);
    if (m_errorFilter) {
        delete m_errorFilter;
        m_errorFilter = 0;
    }
    if (m_ownListener) {
        delete m_ownListener;
        m_ownListener = 0;
    }
    if (m_log) {
        delete m_log;
        m_log = 0;
    }
    trace.info(sFormat, sPrefix, sLeave);
}
