/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CBrowserMemoryC1Ev=0x083ac78c _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZN16CBrowserHomePageC1Ev=0x083acc40 _ZN16CBrowserQueuePtrC1ERKS_=0x0839ef20 _ZN17CBrowserPanelsPtrC1ERKS_=0x0839e490 _ZN17CHBEZWorkerThreadC1ERK22CBrowserThreadSettings=0x083a8480 _ZN18CBrowserMsgHistoryC1Ei=0x083ace90 _ZN19CBrowserLastElementC1Ev=0x083a7ddc _ZN19CBrowserMessagePoolC1Ei=0x083c3eb8 _ZN21CBrowserEventHandlersC1ERKP15CBrowserHandler=0x083a7e74 _ZN22CBrowserThreadSettingsC1ERKS_=0x083a20c4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV17CHBEZWorkerThread=0x094eb554 */
#include "CHBEZWorkerThread.h"

extern const char s_lmgrFailed[] __asm__("s_094eb5f0");

int lmgrComponentConnect() __asm__("FUN_08513330");

CHBEZWorkerThread::CHBEZWorkerThread(const CBrowserThreadSettings &settings)
    : m_queue(settings.m_queue), m_panels(settings.m_panels), m_front(0), m_files(0), m_system(0), m_net(0),
      m_engine(0), m_observer(0), m_pool(new CBrowserMessagePool(16)), m_fonts(0), m_handlers(0), m_redraw(0),
      m_waitReady(0), m_width(0), m_height(0), m_depth(0), m_initialized(0), m_horizontalBar(0), m_verticalBar(0),
      m_panelCount(0), m_history(20), m_firstWindow(0), m_skinIndex(-1), m_certificateCount(0),
      m_closeConnections(0), m_settings(settings)
{
    CHBTrace trace(&traceWorker);
    if (lmgrComponentConnect())
        trace.warning(s_lmgrFailed);
    m_lastElement.m_type = 0;
    m_lastElement.m_flags = 0;
}
