/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CGCollectorC1EP13IGHydraClientP20IGLayerConfigurationP16CGTileStatistics=0x0925b8f0 _ZN11CGCollectorD1Ev=0x0925b730 _ZN11CGCollectorD0Ev=0x0925b550 _ZThn4_N11CGCollectorD1Ev=0x0925b724 _ZThn12_N11CGCollectorD1Ev=0x0925b718 _ZThn4_N11CGCollectorD0Ev=0x0925b544 _ZThn12_N11CGCollectorD0Ev=0x0925b538 _ZTV11CGCollector=0x099f7670 _ZTV19IGHydraClientEvents=0x0956e7e0 _ZN11IGCollectorC2Ev=0x092627d8 _ZN11IGCollectorD2Ev=0x092627f0 _ZN22IGHydraConnectListenerC2Ev=0x0925a514 _ZN22IGHydraConnectListenerD2Ev=0x0925a52c _ZN21CGLayerUpdateReceiverC2Ev=0x0925b454 _ZN21CGLayerUpdateReceiverD2Ev=0x0925b434 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiED1Ev=0x0804d504 _ZN6CGAreaC1Ev=0x09261e98 _ZN6CGAreaD1Ev=0x09261e80 _ZN7CHBListI17CGGdbTileAccessorEC1Ev=0x0925b4c4 _ZN7CHBListI17CGGdbTileAccessorED1Ev=0x0925b4e4 _ZN7CHBListI19CGRouteTileAccessorEC1Ev=0x08d35604 _ZN7CHBListI19CGRouteTileAccessorED1Ev=0x08d35624 _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ev=0x0925a714 _ZN7CHBListI11TGReferenceI11IGTileLayerEED1Ev=0x0925b2b0 _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN12CGRetryTimerC1EP13IGHydraClientP11CGCollector=0x092638d4 _ZN12CGRetryTimerD1Ev=0x092638f0 _ZdlPv=0x0807e414 */
#include "CGCollector.h"

extern const char s_099f7d70[] __asm__("s_099f7d70");
extern const CHBTraceInfo traceCreateCollector __asm__("d_09d8386c");

enum { Listener_All = 0xc0000000 };

CGCollector::CGCollector(IGHydraClient *client, IGLayerConfiguration *configuration, CGTileStatistics *const statistics)
    : m_client(client), m_mutex(1, 0), m_scale(0), m_level(0), m_centerLevel(-1), m_configuration(configuration), m_processedLayers(0),
      m_currentPendingLayers(0), m_tileStatistics(statistics), m_isScrolling(0), m_isPrefetching(1), m_restartUpdate(0),
      m_useScaledAreas(0), m_isRequestNotified(0), m_isPrefetchNotified(0), m_isScrollingFinished(0), m_notification(0),
      m_isTileRemovalDone(0), m_retryTimer(client, this), m_poiNotifications(0), m_routeNotifications(0), m_pitch(0)
{
    CHBTrace trace(&traceCreateCollector);
    m_client->addConnectListener(this);
    m_configuration->setCollector(this);
    registerReceiver();
    trace.info(s_099f7d70, this);
    m_tileStatistics->m_drawArea = &m_drawArea;
    m_tileStatistics->m_layers = m_layers;
}

CGCollector::~CGCollector()
{
    m_client->removeListener(Listener_All, this);
    unregisterReceiver();
}
