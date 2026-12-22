/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CTrailTimerD1Ev=0x08094ab4 _ZN15CMostTrackpointC1Ev=0x08e310a8 _ZN15CMostTrackpointD1Ev=0x08e310dc _ZN16CMostTrailDeviceD1Ev=0x08e27fa0 _ZN17CGMostTrailSotComD0Ev=0x08ca5648 _ZN17CGMostTrailSotComD1Ev=0x08ca56bc _ZN19CMostTrackpointListC1Ev=0x08e30a80 _ZN19CMostTrackpointListD1Ev=0x08e30ab0 _ZN19CTrailTimerListenerD2Ev=0x080857fc _ZN20CTrailDeviceListenerD2Ev=0x080b43a4 _ZTV17CGMostTrailSotCom=0x098151c0 _ZdlPv=0x0807e414 */
#include "CGTrailController.h"

extern const CGTraceInfo destroyInfo __asm__("d_0981585c");
extern const CGTraceInfo timerInfo __asm__("d_09815868");
extern const CGTraceInfo trackInfo __asm__("d_09815880");
extern const CGTraceInfo latestInfo __asm__("d_098158a4");
extern const CGTraceInfo requestInfo __asm__("d_098158d4");
extern const char destroyText[] __asm__("s_09815268");
extern const char timerText[] __asm__("s_098152c8");

CGMostTrailSotCom::~CGMostTrailSotCom()
{
    CGHydraScope scope;
    m_244 = 0;
    m_248 = 0;
}

void CGMostTrailSotCom::destroy(CGMostTrailSotCom *trail)
{
    CGTraceScope scope(&destroyInfo);
    CGTRACE(CGTRACE_CALL, &destroyInfo, (destroyText));
    delete trail;
}

void CGMostTrailSotCom::processEvent(const void *event)
{
    CGTraceScope scope(&timerInfo);
    CGTRACE(CGTRACE_CALL, &timerInfo, (timerText));
}

void CGMostTrailSotCom::processTrackInfo()
{
    CGTraceScope scope(&trackInfo);
    CMostTrailInfo *info = m_client->info();
    unsigned size = info->size().value();
    m_controller->notifyTrackInfo(info->first().value(), size);
}

void CGMostTrailSotCom::processTrackpointLatest()
{
    CGTraceScope scope(&latestInfo);
    CMostTrackpoint trackpoint;
    if (!m_device.latestTrackpoint(trackpoint))
        return;
    m_controller->notifyNewLatestTrackpoint(trackpoint);
}

int CGMostTrailSotCom::requestTrackpoints(int first, int count)
{
    CGTraceScope scope(&requestInfo);
    CMostTrackpointList list;
    m_device.requestTrackpoints(first, count, 100, list);
    m_timer.start(2500, 1);
    return 1;
}
