/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CWPNavigationFromRGWPC1EP20CSNCWPNavigationImpl=0x081f7e0c _ZN21CWPNavigationFromRGWPD1Ev=0x081f7d7c _ZN21CWPNavigationFromRGWPD0Ev=0x081f7cfc _ZTV21CWPNavigationFromRGWP=0x09417fe8 _ZN21CWPNavigationReceiverC2Ev=0x081f7de8 _ZN21CWPNavigationReceiverD2Ev=0x081f7cd0 _ZN26CWPNavigationTimerListenerC2Ev=0x0808581c _ZN26CWPNavigationTimerListenerD2Ev=0x080857fc _ZN17CNavGuidanceTimerC1EP26CWPNavigationTimerListener=0x08094968 _ZN17CNavGuidanceTimerD1Ev=0x08094ab4 _ZdlPv=0x0807e414 _ZN21SWPTrackpointGuidanceC1Ev=0x081de51c _ZN21SWPTrackpointGuidanceD1Ev=0x081de568 _ZN11SWPDistanceC1Ev=0x081de68a _ZN11SWPDistanceD1Ev=0x081de6e0 _ZN12SWPDirectionC1Ev=0x081de6ee _ZN12SWPDirectionD1Ev=0x081de738 _ZN15SWPWaypointInfoC1Ev=0x081de748 _ZN15SWPWaypointInfoD1Ev=0x081de768 _ZN15SWPDistanceTimeC1Ev=0x081de820 _ZN15SWPDistanceTimeD1Ev=0x081de898 */
#include "CSNCWPNavigationImpl.h"

extern unsigned short guidanceThreadId __asm__("d_09a329a4");

int hbThreadId() __asm__("FUN_08083014");

enum {
    CHECK_INTERVAL = 5000,
    NO_THREAD = 32767
};

CWPNavigationFromRGWP::CWPNavigationFromRGWP(CSNCWPNavigationImpl *impl)
    : m_timer(this), m_impl(impl)
{
    traceEnter();
    guidanceThreadId = hbThreadId();
    startNotification();
    m_timer.start(CHECK_INTERVAL, -1);
    {
        SWPTrackpointGuidance guidance;
        m_impl->setTrackpointGuidance(guidance);
    }
    {
        SWPDistance distance;
        m_impl->setDistanceToNextWaypoint(distance);
        m_impl->setDistanceToBaseline(distance);
    }
    {
        SWPDirection direction;
        m_impl->setDirectionToWaypoint(direction);
    }
    {
        SWPWaypointInfo info;
        m_impl->setWaypointInfo(info);
        m_impl->setNextWaypointInfo(info);
    }
    {
        SWPDistanceTime distanceTime;
        m_impl->setDistanceTimeToNextWaypoint(distanceTime);
        m_impl->setDistanceTimeToFinalWaypoint(distanceTime);
    }
}

CWPNavigationFromRGWP::~CWPNavigationFromRGWP()
{
    guidanceThreadId = NO_THREAD;
    traceLeave();
    m_timer.stop();
}

void CWPNavigationFromRGWP::onTimer(const CNavTimerEvent &event)
{
    if (*event.m_timer == m_timer) {
        startNotification();
        checkMessages();
    }
}

inline void readDistanceTime(SWPDistanceTime &distanceTime, const SNavCoreMessage *message)
{
    const SWPDistanceTimePayload &source = ((const SWPDistanceTimeResult *)message)->m_payload;
    distanceTime.m_distance = source.m_distance;
    distanceTime.m_unit = source.m_unit;
    distanceTime.m_hours = source.m_hours;
    distanceTime.m_minutes = source.m_minutes;
    distanceTime.m_isValid = source.m_isValid;
}

void CWPNavigationFromRGWP::readDistanceTimeToNextWaypoint(const SNavCoreMessage *message)
{
    SWPDistanceTime distanceTime;
    readDistanceTime(distanceTime, message);
    m_impl->setDistanceTimeToNextWaypoint(distanceTime);
}

void CWPNavigationFromRGWP::readDistanceTimeToFinalWaypoint(const SNavCoreMessage *message)
{
    SWPDistanceTime distanceTime;
    readDistanceTime(distanceTime, message);
    m_impl->setDistanceTimeToFinalWaypoint(distanceTime);
}
