/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN22IASWDLDownloadTimeoutsC2Ev=0x086cc3ec _ZN20IASWDLDownloadStatusC2Ev=0x086cc57c _ZN22IASWDLDownloadExtendedC2Ev=0x086cc518 _ZN24IASWDLDownloadProcessingC2Ev=0x086cc4b4 _ZN20IASWDLDownloadUnlockC2Ev=0x086cc450 _ZN17CSwdlStateManagerC2Ev=0x086cc7d8 _ZN21CSwdlDevicePointerMapC1Ev=0x0866dda8 _ZN11CSwdlIntMapC1Ev=0x0865defc _ZN25CSwdlStartApplicationListC1Ev=0x086c9d6c _ZN16CSwdlErrorFilterC1Ev=0x086b3960 _ZN20CSwdlDownloadMonitorC1EP17CSwdlDownloadStubP16CSwdlErrorFilter=0x086c8a8c _ZN21CSwdlDownloadModeListC1Ev=0x086c7b38 _ZN21CSwdlDownloadListenerC1EP22IASWDLDownloadExtended=0x086a4454 _ZN22CACtrlSoftwareDownloadC1EP17CSwdlDownloadStubP15CSwdlMmiControlP14CSwdlDeviceIdsP19CSwdlDownloadTimers=0x0866ddc0 _ZTV22CACtrlSoftwareDownload=0x095b39c0 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 */
#include "CACtrlSoftwareDownload.h"

void *operator new(unsigned size) throw();
extern const CHBTraceInfo traceConstructor __asm__("d_09ce3c18");
extern const char sDownloadPath[] __asm__("s_095b4930");
extern const char sUploadPath[] __asm__("s_095b4934");

static inline CSwdlDownloadListener *createListener(CACtrlSoftwareDownload *download)
{
    return new CSwdlDownloadListener(download);
}

CACtrlSoftwareDownload::CACtrlSoftwareDownload(CSwdlDownloadStub *const stub, CSwdlMmiControl *mmiControl, CSwdlDeviceIds *ids, CSwdlDownloadTimers *timers)
    : m_isRebootExpected(0), m_isWaitExtended(0), m_isStartupPending(0), m_unexpectedUnlocks(0), m_processingCount(0),
      m_stub(stub), m_unlockControl((CSwdlUnlockControl *)mmiControl), m_ids(ids),
      m_container(CASWDownloadCtrlDataContainer::instance()), m_acknowledgedInstance(-1), m_isErrorShown(0),
      m_errorFilter(new CSwdlErrorFilter), m_monitor(stub, m_errorFilter), m_startedInstance(0xffffffff),
      m_currentInstance(0xffffffff), m_isAbortedByUser(0), m_1cc(0), m_1d0(0), m_isSecondError(0), m_log(0),
      m_ownListener(createListener(this)), m_listener(m_ownListener), m_timers(timers)
{
    CHBTrace trace(&traceConstructor);
    m_timers->setDownload(this);
    setNormalMode(0);
    setDownloadActiveState(1);
    m_downloadPath = CSwdlString(sDownloadPath);
    m_uploadPath = CSwdlString(sUploadPath);
}
