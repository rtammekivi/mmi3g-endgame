/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CRouteCalcState.h"
#include "CRoutePlanDriver.h"

extern const char startScout[] __asm__("s_0947c1b0");
extern const char startRunning[] __asm__("s_0947c1c4");
extern const char callDbm[] __asm__("s_0947c28c");
extern const char startFullDbm[] __asm__("s_0947c418");
extern const char startDetailDbm[] __asm__("s_0947c4d4");

struct SNetLoader {
    int m_0[56];
    int m_jobCount;
};

extern bool isScoutNetLoaded __asm__("d_09cb88be");

int routeCalcMode() __asm__("FUN_0829d5f4");
int isScoutIdle() __asm__("FUN_082a39c8");
int isScoutRunning() __asm__("FUN_082a2f58");
int isScoutFinished() __asm__("FUN_082a2f18");
int netLoaderState() __asm__("FUN_082b6c40");
SNetLoader &netLoader() __asm__("FUN_082b6af0");
CRouteCalcState &idleState() __asm__("FUN_082e98e0");
CRouteCalcState &scoutState() __asm__("FUN_082f10b8");
CRouteCalcState &scoutDoneState() __asm__("FUN_082f0bec");
CRouteCalcState &netLoadedState() __asm__("FUN_082f0d64");
CRouteCalcState &scoutNetWaitState() __asm__("FUN_082f1214");
CRouteCalcState &detailLoadedState() __asm__("FUN_082f1558");

void CRouteScoutIdleState::execute(CRouteCalcContext &context)
{
    if (routeCalcMode() == 12)
        change(context, scoutState());
    else
        change(context, idleState());
}

void CRouteScoutState::execute(CRouteCalcContext &context)
{
    if (isScoutIdle()) {
        if (m_progress == RUNNING)
            m_progress = FINISHED;
        else
            m_progress = STARTING;
    } else if (isScoutRunning()) {
        m_progress = RUNNING;
    } else if (isScoutFinished()) {
        m_progress = FINISHED;
    } else {
        m_progress = STARTING;
    }
    if (m_progress == STARTING)
        routeTrace.print(startScout);
    if (m_progress == RUNNING)
        routeTrace.print(startRunning);
    if (m_progress == FINISHED)
        change(context, scoutDoneState());
}

void CRouteScoutNetState::execute(CRouteCalcContext &context)
{
    if (isScoutNetLoaded) {
        change(context, netLoadedState());
    } else {
        routeTrace.print(callDbm);
        change(context, scoutNetWaitState());
    }
}

void CRouteFullNetState::execute(CRouteCalcContext &context)
{
    if (netLoaderState() == 52)
        m_progress = FINISHED;
    else if (netLoader().m_jobCount == 0)
        m_progress = STARTING;
    else
        m_progress = RUNNING;
    if (m_progress == STARTING)
        routeTrace.print(startFullDbm);
    if (m_progress == FINISHED)
        change(context, netLoadedState());
}

void CRouteDetailNetState::execute(CRouteCalcContext &context)
{
    if (netLoaderState() == 53)
        m_progress = FINISHED;
    else if (netLoader().m_jobCount == 0)
        m_progress = STARTING;
    else
        m_progress = RUNNING;
    if (m_progress == STARTING)
        routeTrace.print(startDetailDbm);
    if (m_progress == FINISHED)
        change(context, detailLoadedState());
}
