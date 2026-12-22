/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN18CASWDLDownloadStubC1EP21CASWDLDownloadObjectsi=0x0869aa48 _ZN20CASWDLDownloadClientC1EiP17CSwdlDownloadStubP20IASWDLDownloadStatus=0x086a5028 _ZN20CASWDLDownloadTimersC1Ev=0x086a1514 _ZN20CASWDLUnlockListenerC1EP20IASWDLDownloadUnlock=0x086a3f04 _ZN21CASWDLDownloadObjectsC1EP19CSwdlDownloadTimers=0x08634c1c _ZN22CACtrlSoftwareDownloadC1EP17CSwdlDownloadStubP15CSwdlMmiControlP14CSwdlDeviceIdsP19CSwdlDownloadTimers=0x0866ddc0 _ZN24CASWDLProcessingListenerC1EP24IASWDLDownloadProcessing=0x086a4284 _ZTV21CASWDLDownloadObjects=0x095ae610 _Znwj=0x0807e738 */
#include "CASWDLDownloadObjects.h"


void *operator new(unsigned size) throw();

CASWDLDownloadObjects::CASWDLDownloadObjects(CSwdlDownloadTimers *timers)
    : m_download(0), m_stub(0), m_client(0), m_processingListener(0), m_unlockListener(0), m_timers(timers)
{
    s_instances++;
    if (!m_timers)
        m_timers = new CASWDLDownloadTimers;
    m_stub = new CASWDLDownloadStub(this, 1);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlDeviceIds *ids = container->deviceIds();
    CSwdlMmiControl *mmiControl = container->mmiControl();
    m_download = new CACtrlSoftwareDownload(m_stub, mmiControl, ids, m_timers);
    m_client = new CASWDLDownloadClient(1, m_stub, m_download);
    m_processingListener = new CASWDLProcessingListener(m_download);
    m_unlockListener = new CASWDLUnlockListener(m_download);
}
