/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGNavRTXBaseC2Ev=0x08075388 _ZN13CSGNavRTXStubC2Ev=0x0817f51c _ZN14CGNavComponentC2Eih=0x0811e550 _ZTV8CGNavRTX=0x093fff2c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CNavSelectionC1Ev=0x08d66e20 _ZN13CNavSelectionD1Ev=0x0815d2c8 _ZN13CNavWayCursorC1EP15CNavWaySegments=0x0815d2b4 _ZN13CNavWayCursorC1Ev=0x0815d278 _ZN13CSGNavRTXStub12setRouteModeEi=0x0817fc20 _ZN13CSGNavRTXStub12setSelectionERK13CNavSelection=0x0817fb78 _ZN13CSGNavRTXStub13setStartIndexEi=0x0817fbe4 _ZN13CSGNavRTXStub14setCurrentTypeERKi=0x0817fc5c _ZN13CSGNavRTXStub15setCurrentLevelERKi=0x0817fc9c _ZN13CSGNavRTXStub15setSegmentCardsERK16CNavSegmentCards=0x0817fcdc _ZN13CSGNavRTXStub17setSelectedLengthEi=0x0817fb3c _ZN13CSGNavRTXStub9setStatusERKi=0x0817fac8 _ZN14CNavRoadCursorC1EP16CNavRoadSegments=0x0815d2a0 _ZN14CNavRoadCursorC1Ev=0x0815d264 _ZN14CNavRoadRangesC1Ev=0x08110b6c _ZN15CNavWaySegmentsC1Ev=0x081631f0 _ZN16CNavRequestQueueC1EP8CGNavRTXi=0x0815ea48 _ZN16CNavRoadSegmentsC1Ev=0x08164f3c _ZN16CNavSegmentCardsC1Ev=0x0815d990 _ZN16CNavSegmentCardsD1Ev=0x0815d798 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN19CNavSelectionCursorC1Ev=0x0815d28c _ZN19CNavSelectionRangesC1Ev=0x08110b8c _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN8CGNavRTXC1Ev=0x0815ea9c */
#include "CGNavRTX.h"


extern const char s_09400178[] __asm__("s_09400178");
extern const char s_09400184[] __asm__("s_09400184");
extern const CHBTraceInfo traceStart __asm__("d_09a6dc44");
extern unsigned short majorVersion __asm__("d_09a6dd68");
extern unsigned short minorVersion __asm__("d_09a6dd6a");
extern unsigned short patchVersion __asm__("d_09a6dd6c");
CSGNavAppProxy *navProxy(const char *name) __asm__("FUN_08105b50");

CGNavRTX::CGNavRTX()
    : CGNavComponent(-8, 255),
      m_queue(this, 40000),
      m_proxy(navProxy(s_09400178)),
      m_isMoreAvailable(1),
      m_level(4),
      m_type(0),
      m_1200(0),
      m_road(&m_roads),
      m_way(&m_ways),
      m_selectedLength(0),
      m_3340(0),
      m_3344(0),
      m_isUpdatePending(0),
      m_isBandFixed(0),
      m_3356(0),
      m_startPosition(0),
      m_3364(-1),
      m_3368(-1),
      m_3372(-1),
      m_isSelecting(0),
      m_mode(0)
{
    CHBTrace trace(&traceStart);
    if (trace.isEnabled(64))
        trace.debug(s_09400184, majorVersion, minorVersion, patchVersion);
    setSegmentCards(CNavSegmentCards());
    setSelection(CNavSelection());
    setStatus(0);
    setRouteMode(0);
    setCurrentLevel(m_level);
    setCurrentType(m_type);
    setSelectedLength(m_selectedLength);
    setStartIndex(-1);
    m_proxy->requestNotification(0xc0000005, this);
    m_proxy->requestNotification(0xc0000000, this);
    m_proxy->requestNotification(0xc0000006, this);
}
